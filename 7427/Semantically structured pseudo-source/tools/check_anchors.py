"""Check declared instruction identities and literal ROM bytes, not statements."""
import csv
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
ROOT = HERE.parent
ANCHOR = re.compile(r"^[ \t]*\*[ \t]+([A-F0-9]{4})[ \t]+((?:[A-F0-9]{2}[ \t]+)+)[A-Z][A-Z0-9]*[ \t]*$", re.M)
INLINE = re.compile(r"^[ \t]*L([A-F0-9]{4}):.*?// ROM ([A-F0-9]{2}(?: [A-F0-9]{2})*)[ \t]*$", re.M)

def check_module(content, targets, image, owned):
    anchors = ANCHOR.findall(content) or INLINE.findall(content)
    expected = {t.split(":")[1] for t in targets if t.startswith(("instruction:", "alternate:"))}
    actual = {pc for pc, _ in anchors}
    if len(anchors) != len(actual) or actual != expected:
        raise ValueError(f"anchor mismatch missing={expected-actual} extra={actual-expected}")
    for pc, raw in anchors:
        addr = int(pc, 16)
        data = bytes.fromhex(raw)
        if image[addr:addr+len(data)] != data:
            raise ValueError("ROM byte mismatch at " + pc)
    for target in targets:
        if target.startswith(("instruction:", "alternate:")):
            if target in owned:
                raise ValueError("duplicate instruction ownership: " + target)
            owned.add(target)

def main():
    with (HERE / "module_index.csv").open(newline="") as stream:
        modules = {m["module_id"]: m for m in csv.DictReader(stream)}
    evidence = json.loads((ROOT / "maps/structure/bmhm_global_structure_rom_evidence.json").read_text())
    image = bytearray(65536)
    for span in evidence["byte_ranges"]:
        a, b = int(span["start"], 16), int(span["end_exclusive"], 16)
        data = bytes.fromhex(span["bytes_hex"])
        assert len(data) == b-a
        image[a:b] = data
    owned = set()
    for review in json.loads((HERE / "audit/admission_reviews.json").read_text())["reviews"]:
        m = modules[review["module_id"]]
        try:
            check_module((HERE / m["path"]).read_text(), review["targets"], image, owned)
        except ValueError as exc:
            raise ValueError(m["module_id"] + ": " + str(exc)) from exc
    print(f"Unique admitted instruction anchors checked against ROM: {len(owned)}")

if __name__ == "__main__":
    main()
