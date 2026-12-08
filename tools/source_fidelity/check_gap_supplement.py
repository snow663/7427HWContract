"""Validate reference gap accounting, not semantic equivalence."""
from pathlib import Path
import json
import re
from baseline import anchors, rows

ROOT = Path(__file__).resolve().parents[2]


def main():
    instructions = rows("maps/structure/factory_global_instructions.csv")
    by_pc = {int(row["pc"], 16): row for row in instructions}
    if len(by_pc) != len(instructions):
        raise ValueError("duplicate decoded PC")
    covered = set()
    for row in rows("pseudo-source/routine_index.csv"):
        starts, spans = anchors(row["reference"])
        covered.update(set(by_pc) & starts)
        for lo, hi in spans:
            covered.update(pc for pc in by_pc if lo <= pc <= hi)
    gaps = set(by_pc) - covered
    supplemental = rows("maps/source_fidelity/reference_gap_mapping.csv")
    pcs = [int(row["pc"], 16) for row in supplemental]
    if len(pcs) != len(set(pcs)) or set(pcs) != gaps:
        raise ValueError("gap population changed or duplicate/missing supplement")
    doc = (ROOT / "pseudo-source/reference/reference_gap_pseudocode.md").read_text()
    rendered = {}
    for line in doc.splitlines():
        match = re.match(r"^L([0-9A-F]{4}): (.*) // ROM ([0-9A-F ]+): ", line)
        if match:
            pc, pseudo, raw = match.groups()
            if pc in rendered:
                raise ValueError("duplicate rendered PC")
            rendered[pc] = (pseudo, raw)
    if set(rendered) != {row["pc"] for row in supplemental}:
        raise ValueError("rendered source population differs")
    evidence = json.loads((ROOT / "maps/structure/bmhm_global_structure_rom_evidence.json").read_text())
    ranges = [(int(item["start"], 16), bytes.fromhex(item["bytes_hex"])) for item in evidence["byte_ranges"]]
    for row in supplemental:
        pc = int(row["pc"], 16)
        raw = bytes.fromhex(row["bytes_hex"])
        if not any(start <= pc and pc + len(raw) <= start + len(data)
                   and data[pc-start:pc-start+len(raw)] == raw for start, data in ranges):
            raise ValueError("supplement differs from recorded factory bytes: " + row["pc"])
        if by_pc[int(row["pc"], 16)]["bytes_hex"] != row["bytes_hex"]:
            raise ValueError("stale bytes: " + row["pc"])
        if rendered[row["pc"]] != (row["pseudo"], row["bytes_hex"]):
            raise ValueError("source and manifest differ: " + row["pc"])
        if not row["pseudo"].strip():
            raise ValueError("empty representation")
        for path in filter(None, row["existing_c"].split(";")):
            if not (ROOT / "pseudo-source/src" / path).is_file():
                raise ValueError("missing C context: " + path)
    print(f"Index references: {len(covered)}; supplemental PCs: {len(pcs)}; "
          f"accounted rooted PCs: {len(covered | set(pcs))}/{len(by_pc)}")
    print("Address accounting only; no semantic certificate.")


if __name__ == "__main__":
    main()
