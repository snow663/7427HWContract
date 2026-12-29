#!/usr/bin/env python3
"""Build a consolidated, address-preserving BMHM 27C512 image from HC11 assembly."""
from __future__ import annotations

import argparse
import csv
from hashlib import sha256
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_factory_scheduler import full_rom, recorded_rom
from factory_rom_decode import Instruction, decode
from factory_structure import ROOT
from verify_factory_ownership import EVIDENCE
from verify_factory_rom_structure import EXPECTED_SHA256


IMAGE_START = 0x4000
IMAGE_END = 0x10000
INSTRUCTION_MAP = ROOT / "maps/structure/factory_global_instructions.csv"
ALTERNATE_MAP = ROOT / "maps/source_fidelity/alternate_instruction_mapping.csv"
MODULE_INDEX = ROOT / "Semantically structured pseudo-source/module_index.csv"


def read_csv(path: Path) -> list[dict[str, str]]:
    with path.open(newline="", encoding="utf-8") as stream:
        return list(csv.DictReader(stream))


def gnu_instruction(ins: Instruction, labels: set[int]) -> str:
    operand = ins.operand.lower().replace("$", "0x")
    if ins.mode == "direct":
        operand = "*" + operand
    if ins.target in labels:
        numeric = f"0x{ins.target:04x}"
        operand = operand.removesuffix(numeric) + f"L{ins.target:04X}"
    return f"{ins.op.lower():<7} {operand}".rstrip()


def consolidated_source(rom) -> tuple[str, int, int]:
    instructions: dict[int, Instruction] = {}
    occupied: set[int] = set()
    primary, alternate = read_csv(INSTRUCTION_MAP), read_csv(ALTERNATE_MAP)
    for rows in (primary, alternate):
        for row in rows:
            pc = int(row["pc"], 16)
            ins = decode(rom.read, pc)
            if ins.data != bytes.fromhex(row["bytes_hex"]):
                raise ValueError(f"Instruction map byte mismatch at ${pc:04X}")
            footprint = set(range(pc, pc + len(ins.data)))
            if occupied & footprint:
                raise ValueError(f"Overlapping instruction at ${pc:04X}")
            instructions[pc] = ins
            occupied.update(footprint)

    entries: dict[int, list[str]] = {}
    for row in read_csv(MODULE_INDEX):
        pc = int(row["entry"], 16)
        name = Path(row["path"]).name.removesuffix(".pseudo.c")
        entries.setdefault(pc, []).append(name)

    lines = [
        "# Consolidated BMHM ($31) 27C512 image. Assemble for HC11 and link .text at zero.",
        "# Executable mnemonics follow the reviewed instruction maps. Other bytes are stock data.",
        "        .text",
        "        .fill 0x4000, 1, 0xff  ; Unused EPROM offsets $0000-$3FFF",
    ]
    references = {
        ins.target for ins in instructions.values()
        if ins.mode == "relative" or ins.op in ("BRSET", "BRCLR")
    }
    labels = instructions.keys() | references
    for pc in sorted(references - instructions.keys()):
        lines.append(f"        .set L{pc:04X}, .text + 0x{pc:04x}")

    boundaries = {
        IMAGE_START: "Stock calibration and ROM header",
        0x7100: "Resident startup",
        0xFFC0: "High ROM and vector area",
        0xFFD6: "SCI through reset vectors",
    }
    pc = IMAGE_START
    while pc < IMAGE_END:
        if pc in boundaries:
            lines.append(f"\n# {boundaries[pc]}")
        if pc in entries:
            lines.append("\n# " + ", ".join(entries[pc]))
        if ins := instructions.get(pc):
            lines.append(f"L{pc:04X}:  {gnu_instruction(ins, labels)}")
            pc += len(ins.data)
            continue
        if pc >= 0xFFD6:
            target = rom.word(pc)
            operand = f"L{target:04X}" if target in instructions else f"0x{target:04x}"
            lines.append(f"        .word {operand}  ; ${pc:04X}")
            pc += 2
            continue
        end = pc + 1
        while (end < min(pc + 16, IMAGE_END)
               and end not in instructions and end not in boundaries):
            end += 1
        operands = ", ".join(f"0x{byte:02x}" for byte in rom.read(pc, end - pc))
        lines.append(f"        .byte {operands}  ; ${pc:04X}")
        pc = end
    return "\n".join(lines) + "\n", len(primary), len(alternate)


def assemble(source: Path, prefix: str, work: Path) -> bytes:
    obj = work / "bmhm.o"
    elf = work / "bmhm.elf"
    out = work / "bmhm.bin"
    subprocess.run([prefix + "as", "-m68hc11", "--short-branches", "--fatal-warnings",
                    "-o", obj, source], check=True)
    subprocess.run([prefix + "ld", "-Ttext=0", "-e", "0", "-o", elf, obj], check=True)
    subprocess.run([prefix + "objcopy", "-O", "binary", "-j", ".text", elf, out], check=True)
    return out.read_bytes()


def verify(image: bytes, expected: bytes) -> None:
    if len(image) != IMAGE_END:
        raise ValueError(f"Expected 65,536 assembler bytes, got {len(image):,}")
    mismatches = [address for address, (actual, stock) in enumerate(zip(image, expected))
                  if actual != stock]
    if mismatches:
        first = mismatches[0]
        raise ValueError(f"{len(mismatches):,} assembly byte mismatches; first at ${first:04X}: "
                         f"got {image[first]:02X}, expected {expected[first]:02X}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    operation = parser.add_mutually_exclusive_group(required=True)
    operation.add_argument("--out-dir", type=Path)
    operation.add_argument("--check-source", type=Path,
                           help="Check this assembly against the audited maps without binutils")
    parser.add_argument("--rom", type=Path, help="Optional original, hash-identified BMHM.BIN")
    parser.add_argument("--source", type=Path,
                        help="Assemble this existing source instead of generating it from the ROM maps")
    parser.add_argument("--tool-prefix", default="m68hc11-",
                        help="Prefix for GNU as, ld and objcopy, optionally including a directory")
    args = parser.parse_args()
    if args.check_source and args.source:
        parser.error("--source is only used with --out-dir")

    try:
        rom = full_rom(args.rom) if args.rom else recorded_rom(json.loads(EVIDENCE.read_text()))
        expected = b"\xff" * IMAGE_START + rom.read(IMAGE_START, IMAGE_END - IMAGE_START)
        if sha256(expected).hexdigest() != EXPECTED_SHA256:
            raise ValueError("Stock build inputs do not match the known BMHM SHA-256")
        if args.source is None:
            assembly, main_count, alternate_count = consolidated_source(rom)
        if args.check_source:
            if args.check_source.read_text(encoding="ascii") != assembly:
                raise ValueError(f"Assembly source differs from the audited maps: {args.check_source}")
            print(f"Assembly source matches {main_count:,} rooted and {alternate_count:,} alternate instructions.")
            return
        with TemporaryDirectory() as temp:
            work = Path(temp)
            source = args.source
            if source is None:
                source = work / "bmhm-stock.s"
                source.write_text(assembly, encoding="ascii")
            image = assemble(source, args.tool_prefix, work)
        verify(image, expected)
    except (ValueError, OSError, subprocess.CalledProcessError) as exc:
        parser.exit(1, f"{exc}\n")

    args.out_dir.mkdir(parents=True, exist_ok=True)
    if args.source is None:
        (args.out_dir / "bmhm-stock.s").write_text(assembly, encoding="ascii")
        print(f"Assembled {main_count:,} rooted and {alternate_count:,} alternate instructions.")
    (args.out_dir / "bmhm-stock.bin").write_bytes(image)
    print(f"All {len(image):,} bytes match BMHM SHA-256 {sha256(image).hexdigest()}.")


if __name__ == "__main__":
    main()
