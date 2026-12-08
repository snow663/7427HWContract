"""REF contiguous code and direct control-flow checks; not execution."""
import csv
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
PAT = re.compile(r"^[ \t]*\*[ \t]+([A-F0-9]{4})[ \t]+((?:[A-F0-9]{2}[ \t]+)+)([A-Z][A-Z0-9]*)[ \t]*$", re.M)
BRANCH = {"BRA","BRCLR","BRSET","BEQ","BCC","BCS","BPL","BLS","BNE","BHI"}

def main():
    with (HERE / "module_index.csv").open(newline="") as stream:
        modules = list(csv.DictReader(stream))
    reviews = json.loads((HERE / "audit/admission_reviews.json").read_text())["reviews"]
    admitted = {int(t.split(":")[1],16) for r in reviews for t in r["targets"] if t.startswith("instruction:")}
    anchors = {}
    for m in modules:
        for pc, raw, op in PAT.findall((HERE / m["path"]).read_text()):
            p = int(pc,16)
            if 0x74EA <= p < 0x7875:
                assert p not in anchors
                anchors[p] = (bytes.fromhex(raw),op,m["module_id"])
    pcs = sorted(anchors)
    assert len(pcs) == 357 and pcs[0] == 0x74EA and pcs[-1] == 0x7874
    edges, calls, cross = [], [], []
    for i,p in enumerate(pcs):
        raw,op,owner = anchors[p]
        n = p+len(raw)
        assert n == (pcs[i+1] if i+1<len(pcs) else 0x7875)
        if op in BRANCH:
            d = n+int.from_bytes(raw[-1:],"big",signed=True)
            assert d in anchors
        elif op in {"JSR","JMP"}:
            d = int.from_bytes(raw[1:],"big")
            assert d in admitted
            if op == "JSR":
                assert n in anchors
                calls.append((p,d,n))
                continue
        else:
            continue
        edges.append((p,d))
        if d not in anchors or anchors[d][2] != owner:
            cross.append((p,d))
    assert len(edges) == 89
    assert calls == [(0x7557,0xF4C1,0x755A),(0x7569,0x7827,0x756C),(0x75B2,0xF550,0x75B5),(0x75D1,0x785A,0x75D4),(0x762D,0x8548,0x7630),(0x7663,0xF4C1,0x7666),(0x7673,0xF4C1,0x7676),(0x773B,0x77F7,0x773E),(0x774C,0x785A,0x774F),(0x7754,0x77C7,0x7757),(0x7789,0xF479,0x778C),(0x77BB,0x77C7,0x77BE),(0x77BE,0x77F7,0x77C1),(0x784F,0xF550,0x7852)]
    assert cross == [(0x74EE,0xFC11),(0x752E,0x7535),(0x7532,0x7650),(0x754F,0x77C6),(0x75F5,0x7630),(0x7628,0x7630),(0x764D,0x77C6),(0x7653,0x7696),(0x767A,0x7696),(0x7685,0x7696),(0x76D9,0x7765),(0x76F1,0x7765),(0x76F6,0x7765),(0x773E,0x7765),(0x7757,0x7765)]
    print(f"REF joins: {len(pcs)} starts, {len(edges)} branch/jump edges, {len(calls)} JSR continuations; static only")

if __name__ == "__main__":
    main()
