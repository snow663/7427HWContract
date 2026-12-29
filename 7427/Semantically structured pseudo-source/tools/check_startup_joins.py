"""Check connectivity of previously reviewed startup anchors, not semantic fidelity."""
import csv
import re
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
MODULES = (
    "startup/7100_reset_prelude", "startup/712B_output_initialization",
    "startup/7164_working_ram_initialization", "startup/718A_sampling_factory_admission",
    "startup/71C3_retained_validation_recovery", "startup/7393_controller_seeds",
    "startup/7431_post_controller_seeds", "startup/7459_initial_timer_arm",
    "system/746C_foreground_refresh_wait", "startup/74D3_controller_baselines",
)
ANCHOR = re.compile(r"^\s*\*\s+([A-F0-9]{4})\s+((?:[A-F0-9]{2}\s+)+)([A-Z][A-Z0-9]*)\s*$", re.M)
NON_BRANCH = {"BSET", "BCLR", "BITA", "BITB"}
EXPECTED_CROSS = {
    (0x7198, 0x71C3), (0x719C, 0x71C3), (0x71A5, 0x71C3),
    (0x71AC, 0x71C3), (0x71B2, 0x71C3), (0x71C0, 0x7459),
    (0x738F, 0x7393), (0x744F, 0x7459),
}

def main():
    anchors = {}
    for module in MODULES:
        content = (HERE / "modules" / (module + ".pseudo.c")).read_text()
        matches = ANCHOR.findall(content)
        assert matches, module
        for addr, raw, op in matches:
            pc = int(addr, 16)
            assert pc not in anchors, f"duplicate {pc:04X}"
            anchors[pc] = (bytes.fromhex(raw), op, module)
    pcs = sorted(anchors)
    assert len(pcs) == 429 and pcs[0] == 0x7100
    for pc, next_pc in zip(pcs, pcs[1:]):
        assert pc + len(anchors[pc][0]) == next_pc, f"gap or overlap {pc:04X}"
    assert pcs[-1] + len(anchors[pcs[-1]][0]) == 0x74EA
    with (HERE / "module_index.csv").open(newline="") as stream:
        reviewed = {int(row["entry"], 16) for row in csv.DictReader(stream)
                    if row["status"] in ("scoped_verified", "semantic_reviewed")}
    branches = jumps = calls = 0
    targets, cross = set(), set()
    for pc, (raw, op, module) in anchors.items():
        next_pc = pc + len(raw)
        target = None
        if op.startswith("B") and op not in NON_BRANCH:
            branches += 1
            target = next_pc + int.from_bytes(raw[-1:], "big", signed=True)
            if op != "BRA":
                assert next_pc in anchors
        elif op == "JMP":
            jumps += 1
            assert raw[0] == 0x7E and len(raw) == 3
            target = int.from_bytes(raw[1:], "big")
        elif op == "JSR":
            calls += 1
            assert raw[0] == 0xBD and len(raw) == 3
            assert next_pc in anchors
            targets.add(int.from_bytes(raw[1:], "big"))
        if target is not None:
            assert target in anchors, f"{pc:04X} -> {target:04X}"
            if anchors[target][2] != module:
                cross.add((pc, target))
    assert (branches, jumps, calls, len(targets)) == (79, 1, 29, 19)
    assert targets <= reviewed, f"missing entries {targets - reviewed}"
    assert cross == EXPECTED_CROSS, cross
    print("Startup join anchors: 429; branches: 79; JMP: 1; JSR: 29; targets: 19")
    print("Recorded connectivity only; runtime semantic fidelity not certified.")

if __name__ == "__main__":
    main()
