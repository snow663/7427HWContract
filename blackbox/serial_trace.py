"""Reproduce Black Box serial evidence from the identified read-only donor."""
import argparse
from pathlib import Path
import struct
import sys

import reference as ref

# This is a comparison model. No particular CPU mask or package is assumed.
QSM = {0: "QSMCR", 2: "QTEST", 4: "QILR/QIVR", 6: "reserved",
       8: "SCCR0", 10: "SCCR1", 12: "SCSR", 14: "SCDR",
       16: "reserved", 18: "reserved", 20: "reserved/PORTQS",
       22: "PQSPAR/DDRQS", 24: "SPCR0", 26: "SPCR1",
       28: "SPCR2", 30: "SPCR3/SPSR"}
APP = [(0, 16), (4, 8), (5, 8), (21, 8), (22, 8), (23, 8), (8, 16), (10, 16)]


def word(data, pc):
    return struct.unpack_from(">H", data, pc)[0]


def longword(data, pc):
    return struct.unpack_from(">I", data, pc)[0]


def expect(data, pc, signature):
    value = bytes.fromhex(signature)
    ref.require(data[pc:pc+len(value)] == value, "instruction mismatch at " + ref.addr(pc))


def hits(data, value, width=2):
    """Find aligned operands, including possible data and displacement lookalikes."""
    needle = value.to_bytes(width, "big")
    pos = data.find(needle)
    while pos >= 0:
        if not pos % 2:
            yield pos
        pos = data.find(needle, pos + 1)


def callers(data, target):
    return [p-2 for p in hits(data, target, 4) if p >= 2 and word(data, p-2) == 0x4EB9]


def qsm_init(data):
    rows = []

    def add(stage, pc, src, dest, bits, name):
        value = int.from_bytes(data[src:src+bits//8], "big")
        rows.append(dict(stage=stage, pc=ref.addr(pc), source=ref.addr(src),
                         bus24=ref.addr(dest & 0xFFFFFF), bits=bits,
                         value=f"0x{value:0{bits//4}X}", model=name))

    ref.require(callers(data, 0x16DC) == [0x900, 0xA08, 0x1A9A, 0x2024], "boot callers")
    expect(data, 0x16F6, "2479 00002460 47f9 000023e8 760f 34db 51cb fffc")
    base = longword(data, longword(data, 0x16F8))
    source = longword(data, 0x16FE)
    ref.require(base == 0xFFFC00, "boot peripheral base")
    for offset in range(0, 2*(data[0x1703]+1), 2):
        add("boot_copy", 0x1704, source+offset, base+offset, 16, QSM[offset])

    ref.require(callers(data, 0x42542) == [0x20852], "application entry")
    ref.require(callers(data, 0x63104) == [0x42652], "application QSM caller")
    for i, (offset, width) in enumerate(APP):
        pc = 0x63104 + 8*i
        opcode, src, target = struct.unpack_from(">HIh", data, pc)
        ref.require(opcode == {8: 0x11F9, 16: 0x31F9}[width], "move width")
        ref.require(target & 0xFFFFFF == base+offset, "short destination")
        name = QSM[offset & ~1]
        if width == 8:
            name = name.split("/")[offset & 1]
        add("app_init", pc, src, target, width, name)
    expect(data, 0x63144, "4e75")
    return rows


def check_sci(data):
    # No even-aligned SCSR/SCDR word or byte operands. Include the low-byte aliases.
    expected = {0xFC08: [0x240EC, 0x6313A], 0xFC0A: [0x63142]}
    for a in range(0xFC08, 0xFC10):
        ref.require(list(hits(data, a)) == expected.get(a, []), f"review SCI {a:04X}")
    expect(data, 0x240EA, "6600 fc08")
    ref.require(0x240EC + struct.unpack_from(">h", data, 0x240EC)[0] == 0x23CF4,
                "BNE displacement")
    # Covers long address constants with either high-byte convention.
    for a in range(0xFC00, 0xFC10):
        for high in (0x00FF0000, 0xFFFF0000):
            found = list(hits(data, high+a, 4))
            ref.require(found == ([0x2460] if high+a == 0xFFFC00 else []), "QSM pointer")
    ref.require(list(hits(data, 0x2460, 4)) == [0x16F8], "boot QSM pointer use")


def check_qspi(data):
    level, vector = data[0x23B78:0x23B7A]
    ref.require((level & 7, (level >> 3) & 7, vector) == (0, 1, 64), "QILR/QIVR")
    for vbr, expected in ((0, (0xA50, 0xA50)), (0x40000, (0x56C2E, 0x56BB6))):
        ref.require(struct.unpack_from(">II", data, vbr+4*(vector & ~1)) == expected,
                    "QSM vector pair")
    expect(data, 0x56C2E, "4e70 4ef9 00020800")
    expect(data, 0x56BC0, "207c 0005eb86")
    expect(data, 0x56C00, "4e90")
    expect(data, 0x5EB8A, "08b8 0007 fc1a 08b8 0007 fc1f")
    expect(data, 0x5EB96, "2878 ace0 226c 000c 222c 0008 6738 4a29 0008 6708")
    expect(data, 0x5EBAA, "207c 00fffd02 6006 207c 00fffd00")
    expect(data, 0x5EBC6, "4eb9 00066294")
    expect(data, 0x5EBD6, "4eb9 000662b6")
    expect(data, 0x66290, "3618 12c3 51c8 fffa 4e75")
    expect(data, 0x662B4, "32d8 51c8 fffc 4e75")
    expect(data, 0x5EBE2, "4eb9 00063cc6 42b8 ace0 4a78 acd8 6f16")
    expect(data, 0x5EBF8, "4eb9 00063cfe 21c8 ace0 4eb9 0005ec0e")
    expect(data, 0x5EC24, "2468 0004 47f8 fd20 760f 36da 51cb fffc")
    expect(data, 0x5EC38, "2451 47f8 fd40 7607 36da 51cb fffc")
    expect(data, 0x5EC46, "31e9 0004 fc18")
    expect(data, 0x5EC74, "11f9 00023baa fc1e 31ee fffe fc1c 31e9 0006 fc1a 08f8 0007 fc1a")


def extract(data):
    ref.extract(data)  # Enforce size, identity, startup and dispatcher invariants first.
    rows = qsm_init(data)
    check_sci(data)
    check_qspi(data)
    return {"qsm_init.csv": ref.table(rows)}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("image", type=Path)
    p.add_argument("--emit", type=Path, help="write reports into a new directory")
    args = p.parse_args()
    try:
        reports = extract(args.image.read_bytes())
        if args.emit:
            args.emit.mkdir(parents=True, exist_ok=False)
        for name, content in reports.items():
            if args.emit:
                (args.emit / name).write_bytes(content.encode())
            else:
                ref.require((ref.ROOT / name).read_text(encoding="utf-8") == content,
                            "stale " + name)
        print("Verified OS 16263425 serial paths and " + ", ".join(reports))
    except (OSError, ValueError) as exc:
        sys.exit(str(exc))


if __name__ == "__main__":
    main()
