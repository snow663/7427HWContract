"""Alternate address provenance and scoped F564 ROM-byte arithmetic replay."""
import json
from pathlib import Path
import random
import re
import sys
from baseline import rows

ROOT = Path(__file__).resolve().parents[2]


def main():
    alt = rows("maps/audit/unrooted_alternate_inventory.csv")
    mapping = rows("maps/source_fidelity/alternate_instruction_mapping.csv")
    by_pc = {int(row["pc"], 16): row for row in alt}
    assert len(by_pc) == len(alt) == 44
    assert len(mapping) == len({row["pc"] for row in mapping}) == 44
    assert {int(row["pc"], 16) for row in mapping} == set(by_pc)
    evidence = json.loads((ROOT / "maps/structure/bmhm_global_structure_rom_evidence.json").read_text())
    ranges = [(int(item["start"], 16), bytes.fromhex(item["bytes_hex"])) for item in evidence["byte_ranges"]]
    def bytes_at(pc, size):
        for start, data in ranges:
            if start <= pc and pc + size <= start + len(data):
                return data[pc-start:pc-start+size]
        raise ValueError("missing recorded byte range")
    doc = (ROOT / "pseudo-source/reference/alternate_instruction_pseudocode.md").read_text()
    rendered = {}
    for line in doc.splitlines():
        match = re.match(r"^L([0-9A-F]{4}): (.*) // ROM ([0-9A-F ]+)$", line)
        if match:
            pc, pseudo, raw = match.groups()
            assert pc not in rendered
            rendered[pc] = (pseudo, raw)
    assert set(rendered) == {row["pc"] for row in mapping}
    total = 0
    for row in mapping:
        pc = int(row["pc"], 16)
        data = bytes.fromhex(row["bytes_hex"])
        assert row["bytes_hex"] == by_pc[pc]["bytes_hex"]
        assert data == bytes_at(pc, len(data))
        assert rendered[row["pc"]] == (row["pseudo"], row["bytes_hex"])
        total += len(data)
    assert total == 74
    assert bytes_at(0x9899, 3) == bytes.fromhex("97 08 39")
    assert bytes_at(0xA5D7, 3) == bytes.fromhex("3F 20 FD")
    assert bytes_at(0xA3FA, 13) == bytes.fromhex("14 09 01 15 36 1C 4F 97 08 4A 97 07 39")
    assert bytes_at(0xF326, 13) == bytes.fromhex("CE 00 14 C6 0A 4F A0 00 09 5A 26 FA 39")
    print("Alternate address/byte accounting: 44/44 starts, 74/74 bytes")

    # Reuse flat-memory harness only; oracle is the independent scalar formula.
    sys.path.insert(0, str(ROOT / "tests/audit"))
    from test_hc11_isa import cpu_for
    code = bytes_at(0xF564, 62)
    bounds = (0, 1, 0x7F, 0x80, 0xFF, 0x100, 0x101, 0x7FFF, 0x8000, 0xFFFE, 0xFFFF)
    rng = random.Random(7427)
    pairs = [(d, x) for d in bounds for x in bounds]
    pairs += [(rng.randrange(65536), rng.randrange(65536)) for _ in range(2048)]
    for d, x in pairs:
        cpu, regs, memory = cpu_for("legacy", code, pc=0xF564)
        regs.d, regs.x, regs.y, regs.sp, regs.ccr = d, x, 0x1234, 0x03F0, 0x50
        memory.mem[0x03F1:0x03F3] = bytes.fromhex("60 00")
        visited = []
        for _ in range(45):
            if regs.pc == 0x6000:
                break
            visited.append(regs.pc)
            cpu.step()
        else:
            raise AssertionError("F564 failed to return")
        p = d*x + 128
        expected = (min(65535, p >> 8), p >> 16, 0x1234, 0x03F2, 0x6000)
        actual = (regs.d, regs.x, regs.y, regs.sp, regs.pc)
        assert actual == expected, (hex(d), hex(x), actual, expected)
        assert set(visited) <= set(by_pc), visited
        # Test arithmetic N/Z/V/C independently of the returned D.
        nzvc = 0x08 if p >> 8 > 0xFFFF else 0x04
        assert regs.ccr & 0x0F == nzvc, (hex(d), hex(x), hex(regs.ccr), nzvc)
        assert regs.ccr & 0xD0 == 0x50
    print(f"F564 recorded ROM vs scalar oracle: {len(pairs)} cases; D/X/Y/SP/PC and NZVC checked")


if __name__ == "__main__":
    main()
