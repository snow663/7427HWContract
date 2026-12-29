"""Reconcile the CPU32 transfer ledger with a private ROM Process Tree build.

Reads the donor and existing replay. Never writes the ROM or runs firmware.
"""
import argparse
from collections import defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct

HERE = Path(__file__).resolve().parent
ROOT = HERE / "disassembly"
REF = json.loads((HERE / "reference.json").read_text(encoding="utf-8"))
WINDOWS = [(0x399D2, 0x39F28), (0x3CB9E, 0x3CF9E)]
ISSUES = {"conditional": "unresolved jump", "dynamic": "unresolved call",
          "external": "outside mapped ROM"}


def require(truth, message):
    if not truth:
        raise ValueError(message)


def num(s):
    return int(s.replace("$", "0x"), 0) if isinstance(s, str) else s


def hx(n):
    return "" if n is None else f"0x{n:06X}"


def rows(name):
    with (ROOT / name).open(encoding="utf-8", newline="") as fp:
        return list(csv.DictReader(fp))


def load(path, name):
    with (path / (name + ".jsonl")).open(encoding="utf-8") as fp:
        yield from map(json.loads, fp)


def csv_text(header, records):
    buf = io.StringIO(newline="")
    out = csv.writer(buf, lineterminator="\n")
    out.writerow(header.split())
    out.writerows(records)
    return buf.getvalue()


def domain(s):
    values = set()
    for item in s.split():
        ends = item.split("-")
        values.update(range(int(ends[0]), int(ends[-1]) + 1))
    return values


def index(records, field):
    result = {num(v[field]): v for v in records}
    require(len(result) == len(records), f"duplicate {field}")
    return result


def donor(path):
    data = path.read_bytes()
    require(len(data) == REF["bytes"] and hashlib.sha256(data).hexdigest() == REF["sha256"],
            "wrong OS 16263425 image")
    return data


def longword(data, a):
    return struct.unpack_from(">I", data, a)[0]


def dispatch(data, pc, s, row):
    """Verify Dn.W*4, suppressed base, long displacement, An and JMP."""
    op, ext, base, jump = struct.unpack_from(">HHIH", data, pc - 8)
    dn, an = ext >> 12, jump & 7
    require(dn < 8 and ext == 0x05B0 | dn << 12 and op == 0x2070 | an << 9
            and jump == 0x4ED0 | an and base == num(row["encoded_base"]), hx(pc))
    lo, hi = int(row["first_slot"]), int(row["last_slot"])
    require(num(s["table"]) == base + 4 * lo and s["first_slot"] == lo
            and s["width"] == 4 and s["count"] == hi - lo + 1
            and domain(row["domain"]) <= set(range(lo, hi+1)), hx(pc))
    if row["basis"] in ("guards", "guard"):
        compare, upper, bhi, disp = struct.unpack_from(">HHHh", data, pc - 16)
        require((compare, upper, bhi) == (0x0C40 | dn, hi, 0x6200), hx(pc))
        if row["basis"] == "guards":
            compare, lower, bcs, offset = struct.unpack_from(">HHHh", data, pc - 24)
            require((compare, lower, bcs) == (0x0C40 | dn, lo, 0x6500)
                    and pc - 18 + offset == pc - 10 + disp, hx(pc))
    return [(i, base + i*4, longword(data, base + i*4)) for i in range(lo, hi + 1)]


def old_listing():
    found = {}
    for path in sorted((ROOT / "listing").glob("*.lst")):
        for line in path.read_text(encoding="utf-8").splitlines():
            m = re.match(r"^([0-9A-F]{6}) ([RS]) +([0-9]+) ", line)
            if m:
                pc = int(m[1], 16)
                require(pc not in found, hx(pc))
                found[pc] = (m[2], int(m[3]))
    require(len(found) == 50709 and sum(m == "R" for m, _ in found.values()) == 18290,
            "replay baseline changed")
    return found


def irq(data):
    targets = []
    for v in REF["callbacks"]:
        n, pc, addr = v["slot"], num(v["stub"]), num(v["a0"])
        shared = num(v["shared"])
        require(longword(data, 0x40000 + 4*n) == pc
                and data[pc+10:pc+12] == bytes.fromhex("207C")
                and longword(data, pc+12) == addr, f"vector {n}")
        if pc + 16 != shared:
            op, rel = struct.unpack_from(">Bb", data, pc + 16)
            require(op == 0x60 and pc + 18 + rel == shared, f"vector branch {n}")
        targets.append((n, None, addr))
    return targets


def possible(data, pc, row, spec):
    if row["encoded_base"]:
        return dispatch(data, pc, spec[pc], row)
    if row["basis"] == "vectors":
        t = irq(data)
        require([(slot, None, num(addr)) for slot, addr in
                 zip(spec[pc]["slots"], spec[pc]["targets"])] == t, hx(pc))
        return t
    if row["basis"] == "pointer":
        op, cell, deref, jump = struct.unpack_from(">HIHH", data, pc-8)
        require((op, deref, jump) == (0x247C, 0x2452, 0x4ED2)
                and num(spec[pc]["table"]) == cell, hx(pc))
        return [(0, cell, longword(data, cell))]
    require(pc not in spec, hx(pc))
    if row["status"] == "external":
        addr = longword(data, pc+2)
        require(data[pc:pc+2] == bytes.fromhex("4eb9") and addr >= len(data), hx(pc))
        return [(None, None, addr)]
    require(pc == 0x2016 and data[pc-4:pc+2] == bytes.fromhex("207898364e90"), hx(pc))
    return []


def text(ins):
    return (ins["mnemonic"] + " " + ins["operand"]).rstrip()


def annotated(code, review, old, edges):
    lines = ["; OS 16263425 | CPU32 | zero-based hex addresses and decimal lengths",
             "; R = previously replayed instruction, S = static. No new execution claimed.",
             "; A case tag refers to a stored slot. The selector may be excluded by its producer.",
             "; For slot evidence see transfer-edges.csv. Addresses in labels are hexadecimal."]
    tags = defaultdict(list)
    for pc, values in edges.items():
        for i, cell, target in values:
            if any(start <= pc <= end for start, end in WINDOWS):
                tag = "case" if i in domain(review[pc]["domain"]) else "layout"
                tags[target].append(f"{tag}_{pc:06X}_{i:02d}")
    for start, end in WINDOWS:
        lines += ["", f"procedure_{start:06X}:"]
        last = start
        for pc in sorted(v for v in code if start <= v <= end):
            ins = code[pc]
            if pc != last:
                lines.append(f"; gap up to ${pc:06X}")
            if pc in tags:
                lines.extend(t + ":" for t in tags[pc])
            if pc in review:
                lines += ["; " + review[pc]["evidence"], review[pc]["name"] + ":"]
            lines.append(f"{pc:06X} {old.get(pc, ('S',))[0]} {ins['size']:2d}  {text(ins)}")
            last = pc + ins["size"]
        require(last == end+2 and code[end]["mnemonic"] == "RTS", hx(end))
    return "\n".join(lines) + "\n"


def excerpts(code, review, old):
    lines = ["; OS 16263425 | CPU32 | all reviewed sites in PC order",
             "; Noncontiguous excerpts. Hex addresses. Decimal selector domains and lengths.",
             "; R = prior replay at PC, S = static. The mark does not apply to the whole range.",
             "; A domain bounds possible indices. Full stored spans are in transfer-edges.csv."]
    for pc, row in sorted(review.items()):
        lines.extend(["", f"; {row['origin']} | {row['status']} | {row['basis']}",
                      "; " + row["evidence"]])
        if row["domain"]:
            lines.append("; selector or vector set " + row["domain"])
        start = pc
        while start > pc - 24:
            prev = next((k for k in range(start-2, start-18, -2)
                         if k in code and k + code[k]["size"] == start), None)
            if prev is None or code[prev]["mnemonic"] in ("RTS", "RTD", "RTE", "JMP"):
                break
            start = prev
        for a in range(start, pc+1, 2):
            if a in code:
                if a == pc:
                    lines.append(row["name"] + ":")
                lines.append(f"{a:06X} {old.get(a, ('S',))[0]} {code[a]['size']:2d}  {text(code[a])}")
    return "\n".join(lines) + "\n"


def check_baseline(folder, code, review):
    m = json.loads((folder / "manifest.json").read_text(encoding="utf-8"))
    require(m["sha256"] == REF["sha256"] and m["instructions"] == 67567, "wrong baseline")
    before = {v["site"] for v in load(folder, "issues")}
    require(before == {a for a, row in review.items() if row["origin"] == "original"},
            "entry issue inventory differs")
    for ins in load(folder, "records"):
        if ins["kind"] == "code":
            require(code[ins["pc"]]["raw"] == ins["raw"], hx(ins["pc"]))
    for flow in load(folder, "flow"):
        if flow["kind"] in ("jump", "call") and flow["to"] is not None:
            require(any((e.get("slot"), e["to"]) == (flow.get("slot"), flow["to"])
                        for e in code[flow["site"]]["edges"]), "prior edge lost")


def build(data, folder, baseline=None):
    profile = json.loads((ROOT / "16263425.json").read_text(encoding="utf-8"))
    require(profile == json.loads((folder / "profile.json").read_text(encoding="utf-8"))
            and profile["sha256"] == REF["sha256"], "analysis profile mismatch")
    spec = index(profile["dispatch"], "site")
    review = index(rows("transfers.csv"), "site")
    code = {x["pc"]: x for x in load(folder, "records") if x["kind"] == "code"}
    require(len(code) == 77321 and sum(i["size"] for i in code.values()) == 281236,
            "unexpected static coverage")
    for addr, ins in code.items():
        require(data[addr:addr+ins["size"]].hex().upper() == ins["raw"], hx(addr))
    old = old_listing()
    require(all(code[k]["size"] == size for k, (_, size) in old.items()), "listing width")
    if baseline:
        check_baseline(baseline, code, review)
    reasons = index(list(load(folder, "issues")), "site")
    require({k: v["reason"] for k, v in reasons.items()} ==
            {k: ISSUES[v["status"]] for k, v in review.items() if v["status"] != "closed"},
            "open transfer set changed")
    seen = {(num(c["pc"]), int(c["selector"])): num(c["target"])
            for c in rows("cases.csv") if int(c["visits"])}
    seen[0x3CCA8, 10] = 0x3CEEC
    calls = {(num(c["pc"]), num(c["target"])) for c in rows("calls.csv") if c["evidence"] == "observed"}
    maps, records = {}, []
    for a, row in sorted(review.items()):
        require(text(code[a]) == row["instruction"], hx(a))
        if a in spec:
            require(spec[a]["complete"] == (row["status"] == "closed")
                    and spec[a]["source"] == row["evidence"], hx(a))
        values = maps[a] = possible(data, a, row, spec)
        kind = "call" if code[a]["mnemonic"] == "JSR" else "jump"
        links = [e for e in code[a]["edges"] if e["kind"] == kind]
        require([(e.get("slot"), e.get("via"), e["to"]) for e in links if e["to"] is not None]
                == values, f"flow mismatch {hx(a)}")
        unknown = row["status"] in ("conditional", "dynamic")
        require(sum(e["to"] is None for e in links) == int(unknown), hx(a))
        resume = a + code[a]["size"] if kind == "call" else None
        require([e["to"] for e in code[a]["edges"] if e["kind"] == "resume"] ==
                ([] if resume is None else [resume]), f"resume {hx(a)}")
        require(len({v[2] for v in values}) == int(row["distinct_targets"]), hx(a))
        for slot, via, target in values + ([(None, None, None)] if unknown else []):
            if target is None:
                basis = "unknown"
            elif row["status"] == "external":
                basis = "external"
            else:
                require(target in code and target % 2 == 0, hx(a))
                basis = "fixed" if row["basis"] == "pointer" else (
                    "domain" if slot in domain(row["domain"]) else "layout")
            replay = (a, slot) in seen or (a, target) in calls
            if (a, slot) in seen:
                require(target == seen[a, slot] and basis == "domain", f"replay mismatch {hx(a)}")
            records.append((hx(a), kind, slot, hx(via), hx(target), basis, int(replay), hx(resume)))
    return {"transfer-edges.csv": csv_text("site kind slot cell target support replay resume", records),
            "descriptor-paths.lst": annotated(code, review, old, maps),
            "transfer-sites.lst": excerpts(code, review, old)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("analysis", type=Path)
    parser.add_argument("--baseline", type=Path, help="optional original 66-site build")
    parser.add_argument("--emit", type=Path, help="write a fresh comparison directory")
    args = parser.parse_args()
    result = build(donor(args.rom), args.analysis, args.baseline)
    if args.emit:
        args.emit.mkdir(parents=True, exist_ok=False)
    for name, content in result.items():
        if args.emit:
            (args.emit / name).write_bytes(content.encode("utf-8"))
        else:
            require((ROOT / name).read_text(encoding="utf-8") == content, f"stale {name}")
    print("Verified the transfer map and prior listing widths for OS 16263425.")


if __name__ == "__main__":
    main()
