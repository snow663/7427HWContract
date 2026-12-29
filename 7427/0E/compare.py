#!/usr/bin/env python3
"""Rebuild the BJKZ / BMHM static comparison from repository files (Python 3.10+)."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import sys
import xml.etree.ElementTree as ET
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "tools"))
from factory_rom_decode import decode

MAPS = HERE.parent / "maps" / "structure"
BJKZ = HERE / "source" / "BJKZ_HAC.src"
XDF = HERE / "definitions" / "0E_TPV5_v250.xdf"
ADX = HERE / "definitions" / "A219 $0E TP5 v250.adx"
XDF31 = HERE.parent / "definitions" / "source" / "Advanced_31_TP5_v251.xdf.gz"
GLOBAL = MAPS / "factory_global_instructions.csv"
ACCESSES = HERE.parent.parent / "7060-7427-hybrid" / "maps" / "structure" / "7060_7427_select_accesses.csv"
ROM = MAPS / "bmhm_ownership_rom_evidence.json"
PINS = {
    BJKZ: "0c249b2771eaab978d92fb11d168b10c9a85f2a974e2fb2940a070c55fe29476",
    XDF: "45b594c29c1a8e85069887ae169b956ea6cc85c2f5eb9e62a13994e6f76ce7ae",
    ADX: "47f6570f43ed44da013d7e1511973aa5d924383d11632e35886cc471c0d2e0cc",
    XDF31: "e364b0009ae9f7a8dd292cae7272ec0861d992d041b961e7f79040d47c8ee27c",
    GLOBAL: "307c10549eec1c70843782c9a953ceef5bdfbd7cde67130503185e7456697b07",
    ACCESSES: "c96befdfdad367eaf711ce803a06ca3b2c2b631963d39e6384535627d5ea970b",
}
BMHM_SHA = "6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004"

# First PC after each insertion. Query only factory instruction PCs, since
# the address intervals also contain data. End after the last RTI.
STARTS = [(0x7200, 0x7100), (0xABE4, 0xAAEF), (0xDAC5, 0xD9EF),
          (0xDAF8, 0xDA2F), (0xDB48, 0xDA83), (0xDB6D, 0xDADB)]
PC_MAP = {}
for (a, b), (end, _) in zip(STARTS, STARTS[1:] + [(0xFCD7, 0)]):
    for offset in range(end - a):
        PC_MAP[a + offset] = b + offset
INVERSE = {b: a for a, b in PC_MAP.items()}


def require(test, message):
    if not test:
        raise ValueError(message)


def hx(n):
    return "$%04X" % n if n is not None else ""


def load_rom():
    for path, sha in PINS.items():
        raw = path.read_bytes()
        if path in (GLOBAL, ACCESSES):
            raw = raw.replace(b"\r\n", b"\n")
        require(hashlib.sha256(raw).hexdigest() == sha, f"Input changed: {path}")
    evidence = json.loads(ROM.read_bytes())
    image = bytearray(b"\xff" * 65536)
    for item in evidence["byte_ranges"]:
        raw = bytes.fromhex(item["bytes_hex"])
        start, end = int(item["start"], 16), int(item["end_exclusive"], 16)
        require(len(raw) == end - start, "Bad BMHM evidence range")
        image[start:end] = raw
    require(hashlib.sha256(image).hexdigest() == evidence["rom_sha256"] == BMHM_SHA,
            "Wrong BMHM image")
    return image


def rows(path):
    with path.open(encoding="utf-8", newline="") as source:
        yield from csv.DictReader(source)


def source_lines():
    found = defaultdict(list)
    pattern = re.compile(r"L?([0-9A-F]{4}):?\s+(?:L[0-9A-F]{4}:?\s+)?([A-Z]{2,6})(?:\s+(.*))?")
    for n, line in enumerate(BJKZ.read_text("ascii").splitlines(), 1):
        code = line.partition(";")[0].strip().upper()
        m = pattern.fullmatch(code)
        if m:
            pc = int(m[1], 16)
            found[pc].append((n, m[2], m[3] or ""))
    return found


def tokens(operand):
    # Keep addressing punctuation, register, bit mask and branch target distinct.
    parts = []
    for field in operand.upper().replace(" ", "").replace("\t", "").split(","):
        if field in ("", "X", "Y"):
            parts.append(field)
            continue
        m = re.fullmatch(r"(#?)(?:([L$])([A-F0-9]{1,4})|([0-9]{1,5}))", field)
        if not m:
            return None
        parts.append((m[1], int(m[3], 16) if m[2] else int(m[4])))
    return parts


def classify(op, value, row):
    if op != row["mnemonic"]:
        return "different mnemonic"
    old, new = tokens(value), tokens(row["operand"])
    if old is None or new is None:
        return "unparsed operand"
    if old == new:
        return "same"
    if len(old) != len(new):
        return "check operand"
    diffs = [j for j, pair in enumerate(zip(old, new)) if pair[0] != pair[1]]
    if len(diffs) != 1:
        return "check operand"
    j = diffs[0]
    if not (isinstance(old[j], tuple) and isinstance(new[j], tuple) and old[j][0] == new[j][0]):
        return "check operand"
    a, b = old[j][1], new[j][1]
    if row["mode"] == "relative" or op in ("JSR", "JMP", "BRCLR", "BRSET"):
        if j == len(old) - 1 and PC_MAP.get(a) == b:
            return "control target"
    if j == 0 and (row["mode"] == "extended" or
                   (row["mode"] == "immediate" and op in ("LDX", "LDY", "CPX", "CPY", "LDD"))):
        if 0x015E <= a <= 0x032A and b == a + 1:
            return "RAM +1"
        if 0x414C <= a <= 0x51BD and b == a + 2:
            return "ROM +2"
        if PC_MAP.get(a) == b or (a in (0xFCD7, 0xFDD7, 0xFED7, 0xFEE8) and b == a - 0x92):
            return "high ROM"
    return "check operand"


MATCH = ["same", "control target", "high ROM", "RAM +1", "ROM +2"]


def context(p, q):
    if p is None:
        for start, end, note in (
            (0xAAE4, 0xAAEE, "Select second torque retard limit"),
            (0xD9D0, 0xD9EE, "Qualify entry by range, gear and threshold"),
            (0xDA22, 0xDA2E, "Arm bit 4 and load countdown"),
            (0xDA7F, 0xDA82, "Dispatch bit 4"),
            (0xDAA8, 0xDADA, "Scale request and release bit 4"),
        ):
            if start <= q <= end:
                return note
        raise ValueError(f"Unclassified insertion at {hx(q)}")
    for start, end, note in (
        (0x72B0, 0x72B0, "Immediate marker missing or different addressing"),
        (0x72E1, 0x72E1, "Mask ID compare"),
        (0x7316, 0x7328, "Startup clear length as printed"),
        (0x8A4D, 0x8A4D, "High coolant clamp as printed"),
        (0x8BFF, 0x8BFF, "BSET appears without PC"),
        (0x9647, 0x964B, "Malformed IAC branch operands"),
        (0xB422, 0xB428, "Alternate entry inside listed BRCLR"),
        (0xBA94, 0xBA99, "Entry printed as data"),
        (0xBAC5, 0xBB12, "Adaptive checksum arithmetic"),
        (0xBCFC, 0xBCFC, "Adaptive limit pointer offset"),
        (0xC53C, 0xC53C, "Include bit 4 in limit gate"),
        (0xDABF, 0xDABF, "Clear bit 4 on entry"),
        (0xDAEE, 0xDAEE, "Branch to countdown admission"),
        (0xDB74, 0xDB74, "Include bit 4 in alternate path gate"),
        (0xE7F1, 0xE812, "Listing skips start of diagnostic routine"),
        (0xEE88, 0xEE88, "DTC counter threshold offset as printed"),
        (0xF476, 0xF47E, "Alternate entry at F476 implies 3066 toggle"),
    ):
        if start <= p <= end:
            return note
    return "Inspect source text and instruction boundary"


def compare_code(image, src):
    counts, changes, refs, sites = defaultdict(Counter), [], defaultdict(list), {}
    for row in rows(GLOBAL):
        q = int(row["pc"], 16)
        raw = bytes.fromhex(row["bytes_hex"])
        ins = decode(lambda p, size: bytes(image[p:p+size]), q)
        require((ins.data, ins.op, ins.mode, ins.operand) ==
                (raw, row["mnemonic"], row["mode"], row["operand"]),
                f"BMHM instruction mismatch at {hx(q)}")
        require(q not in sites, f"Duplicate factory PC {hx(q)}")
        p = INVERSE.get(q)
        candidates = src.get(p, [])
        line, op, arg = candidates[0] if len(candidates) == 1 else ("", "", "")
        if p is None:
            status = "31 insertion"
        elif len(candidates) != 1:
            status = "ambiguous label" if candidates else "no listing row"
        else:
            status = classify(op, arg, row)
        text = " | ".join(f"{o} {v}".strip() for _, o, v in candidates)
        bmhm = (row["mnemonic"] + " " + row["operand"]).strip()
        sites[q] = (p, line, text, bmhm, status)
        group = row["reviewed_span_names"] or "(unassigned)"
        if status not in MATCH:
            changes.append([hx(p), line, text, hx(q), row["bytes_hex"], bmhm, status,
                            group, context(p, q)])
        if status in ("RAM +1", "ROM +2"):
            key = (status, tokens(arg)[0][1], tokens(row["operand"])[0][1])
            refs[key].append((p, q, row["mode"]))
        for name in ("ALL", group):
            counts[name][status if status in MATCH + ["31 insertion"] else "review"] += 1

    categories = MATCH + ["31 insertion", "review"]
    totals = [(k, sum(c.values()), *(c[s] for s in categories)) for k, c in counts.items()]
    print("PC comparison", dict(counts["ALL"]), len(sites))
    print("Observed address pairs", Counter(k[0] for k in refs))
    yield "code-coverage", ["BMHM span", "PCs"] + categories, totals
    yield "code-exceptions", ["0E PC", "source line", "0E listing", "31 PC", "31 bytes",
                              "31 instruction", "reason", "BMHM span", "review note"], changes
    pairs = []
    for (kind, a, b), uses in sorted(refs.items()):
        pairs.append((kind, hx(a), hx(b), len(uses), sum(m == "immediate" for _, _, m in uses),
                      " ".join(hx(p) for p, _, _ in uses), " ".join(hx(q) for _, q, _ in uses)))
    yield "moved-references", ["pattern", "0E operand", "31 operand", "sites", "immediate sites",
                               "0E PCs in pair order", "31 PCs in pair order"], pairs
    ports = []
    for r in rows(ACCESSES):
        if r["stock_image"] != "BMHM" or r["selected_resource"] not in (
                "CPU reset register", "CPU registers", "CSIO1", "CSIO2"):
            continue
        q = int(r["instruction_pc"], 16)
        p, line, text, bmhm, status = sites.get(q, (INVERSE.get(q), "", "", "", "outside global"))
        ports.append([hx(p), line, text, hx(q), bmhm, status, r["selected_resource"],
                      r["target_bytes_hex"], r["operand_direction"], r["evidence"]])
    print("Hardware sites", Counter(x[5] for x in ports))
    yield "hardware-sites", ["0E PC", "source line", "0E listing", "31 PC", "31 instruction",
                             "comparison", "31 resource", "31 target hex", "31 direction",
                             "31 address evidence"], ports


def declared_bytes(src):
    # A conflicting declaration makes the affected byte unknown.
    values = defaultdict(set)
    for pc, entries in src.items():
        for _, op, s in entries:
            size = {"FCB": 1, "FDB": 2}.get(op)
            if not size or not re.fullmatch(r"\$[0-9A-F]+|\d+", s):
                continue
            value = int(s[1:], 16) if s.startswith("$") else int(s)
            if value >= 1 << (size * 8):
                continue
            for j, byte in enumerate(value.to_bytes(size, "big")):
                values[pc+j].add(byte)
    # These three complete tables contain unlabelled bytes. Check every
    # explicit address and the next independent ORG or address anchor.
    lines = [s.partition(";")[0].strip().upper() for s in BJKZ.read_text("ascii").splitlines()]
    for start, end in ((0x4D2F, 0x4D83), (0x61B3, 0x62D7), (0x62D7, 0x63FB)):
        anchor = next(i for i, s in enumerate(lines) if s.split() == ["ORG", hx(start)])
        pc = start
        for line in lines[anchor+1:]:
            if not line:
                continue
            if pc == end:
                require(line.split() == ["ORG", hx(end)] or line.split()[0] == "L%04X" % end,
                        f"Missing end anchor {hx(end)}")
                break
            m = re.fullmatch(r"(?:L([A-F0-9]{4})\s+)?FCB\s+(\d+)", line)
            require(m and (not m[1] or int(m[1], 16) == pc), f"Check table at {hx(pc)}")
            values[pc].add(int(m[2]))
            pc += 1
        require(pc == end, f"Bad size at {hx(start)}")
    return {p: next(iter(v)) for p, v in values.items() if len(v) == 1}


def read_xdf(raw):
    fields = {}
    for node in ET.fromstring(raw):
        if node.tag not in ("XDFCONSTANT", "XDFTABLE", "XDFFLAG"):
            continue
        axis = node.find("XDFAXIS[@id='z']") if node.tag == "XDFTABLE" else node
        data = axis.find("EMBEDDEDDATA")
        if data.get("mmedaddress") is None:
            continue
        uid = node.get("uniqueid")
        require(uid not in fields, f"Ambiguous XDF ID {uid}")
        require(all(int(data.get(k, "0")) == 0 for k in ("mmedmajorstridebits", "mmedminorstridebits")),
                f"Check non-contiguous field {uid}")
        equation = axis.find("MATH")
        shape = (node.tag[3:], int(data.get("mmedelementsizebits")),
                 int(data.get("mmedrowcount", "1")), int(data.get("mmedcolcount", "1")),
                 int(node.findtext("mask", "0"), 0), int(data.get("mmedtypeflags", "0"), 0),
                 equation.get("equation") if equation is not None else "")
        title = " ".join(node.findtext("title").split())
        fields[uid] = (int(data.get("mmedaddress"), 16), title, shape)
    return fields


def compare_xdf(image, data):
    a, b = read_xdf(XDF.read_bytes()), read_xdf(gzip.decompress(XDF31.read_bytes()))
    require(a.keys() <= b.keys(), "Missing match for 0E field")
    result = []
    for uid in sorted(b, key=lambda k: (b[k][0], k)):
        q, name31, shape = b[uid]
        p, name0, old_shape = a.get(uid, (None, "", None))
        kind, bits, nr, nc, mask, flags, equation = shape
        require(bits in (8, 16), f"Unexpected width {uid}")
        common = diff = 0
        raw_a = raw_b = ""
        if p is not None:
            require(shape == old_shape, f"Check XDF schema {uid}")
            for i in range(nr*nc):
                width = bits // 8
                start = i * width
                right = int.from_bytes(image[q+start:q+start+width], "big")
                if mask:
                    right &= mask
                if nr * nc == 1:
                    raw_b = str(right)
                if any(p+start+j not in data for j in range(width)):
                    continue
                left = int.from_bytes(bytes(data[p+start+j] for j in range(width)), "big")
                if mask:
                    left &= mask
                if nr * nc == 1:
                    raw_a = str(left)
                common += 1
                diff += int(left != right)
        result.append([uid, kind, name0, hx(p), name31, hx(q), q-p if p is not None else "",
                       bits, nr, nc, hex(mask) if mask else "", hex(flags), equation,
                       common, diff, raw_a, raw_b])
    print("XDF 31 minus 0E", Counter(i[6] for i in result))
    yield "xdf-crosswalk", ["ID", "type", "0E name", "0E address", "31 name", "31 address",
                            "delta bytes", "bits", "rows", "columns", "mask", "type flags",
                            "value equation", "cells compared", "cells different",
                            "0E raw scalar", "31 raw scalar"], result


def compare_stream(image, data):
    adx = ET.fromstring(b"<root>" + ADX.read_bytes() + b"</root>")
    require(adx.findtext("ADXCSENDCOMMAND[@id='COMMAND0']/bytestring") == "F4570100B4", "Request")
    count = int(adx.findtext("ADXCLISTENPACKET[@id='COMMAND0RE']/packetsize"))
    require(count == 63, "Unexpected packet size")
    require(bytes(data[i] for i in range(0x51ED, 0x51F6)) == image[0x51EF:0x51F8], "F4 header")
    titles = defaultdict(list)
    for value in adx.findall("ADXVALUE"):
        titles[int(value.findtext("packetoffset"), 0)].append(value.get("title"))
    raw_lines = BJKZ.read_text("ascii").splitlines()
    result = []
    for i in range(count):
        p = 0x51F6 + 2*i
        q = 0x51F8 + 2*i
        a = (data[p] << 8) | data[p+1]
        b = int.from_bytes(image[q:q+2], "big")
        line = next(s for s in raw_lines if s.startswith("L%04X " % p))
        note = " ".join(line.partition(";")[2].split())
        result.append([i+1, "0x%02X" % i, " | ".join(titles[i]), hx(p), hx(a),
                       hx(q), hx(b), b-a, note])
    print("A219 source words", Counter(r[7] for r in result))
    yield "a219-message-0", ["byte", "ADX offset", "ADX values starting here (includes aliases)",
                             "0E location", "0E source word", "31 location", "31 source word",
                             "word delta", "BJKZ listing comment"], result


def check_tables(image, data):
    for p, size in ((0xFCD7, 256), (0xFDD7, 256), (0xFED7, 17), (0xFEE8, 74)):
        q = p - 0x92
        require(bytes(data[i] for i in range(p, p+size)) == image[q:q+size], hx(p))
    for p in range(0xFFC0, 0x10000, 2):
        target = (data[p] << 8) | data[p+1]
        require(PC_MAP[target] == int.from_bytes(image[p:p+2], "big"), f"Vector {hx(p)}")


def check_boundaries(image, src):
    # Re-encode the printed overlaps only. This is an inference about BJKZ.
    # Confirm both the misaligned text and the independent BMHM target bytes.
    overlaps = [
        (0xF475, "ADDA #$B6 TSX ROR $88,X SUBA #$B7 TSX ROR $39,X",
         "8B B6 30 66 88 80 B7 30 66 39", 0xF476, 0xF3E4, "B6 30 66 88 80 B7 30 66 39"),
        (0xB420, "BRCLR L0011,#$BD,LB3D8 BVS LB3E3 ANDA L5C39",
         "13 11 BD B4 29 BD B4 5C 39", 0xB422, 0xB32D, "BD B3 34 BD B3 67 39"),
    ]
    for first, text, encoded, entry, target, expected in overlaps:
        stream = bytes.fromhex(encoded)
        parts = [(op + " " + arg).strip() for p in range(first, first+len(stream))
                 for _, op, arg in src.get(p, ())]
        require(" ".join(parts) == text, f"Overlap changed at {hx(first)}")
        aligned = bytearray(stream[entry-first:])
        pc = first
        decoded = []
        while pc < first + len(stream):
            ins = decode(lambda addr, size: stream[addr-first:addr-first+size], pc)
            decoded.append((ins.op, tokens(ins.operand)))
            pc = ins.next_pc
        require(decoded == [(op, tokens(arg)) for p in range(first, first+len(stream))
                            for _, op, arg in src.get(p, ())], f"Check encoding at {hx(first)}")
        if entry == 0xB422:
            for j in (1, 4):
                addr = int.from_bytes(aligned[j:j+2], "big")
                aligned[j:j+2] = PC_MAP[addr].to_bytes(2, "big")
        require(aligned == bytes.fromhex(expected) == image[target:target+len(aligned)],
                f"Check alternate entry {hx(entry)}")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--check", action="store_true", help="Verify without updating CSV files")
    args = cli.parse_args()
    image, src = load_rom(), source_lines()
    data = declared_bytes(src)
    check_tables(image, data)
    check_boundaries(image, src)
    reports = [*compare_code(image, src), *compare_xdf(image, data), *compare_stream(image, data)]
    for name, fields, records in reports:
        path = HERE / (name + ".csv")
        out = io.StringIO()
        writer = csv.writer(out, lineterminator="\n")
        writer.writerow(fields)
        writer.writerows(records)
        if args.check:
            require(path.read_bytes() == out.getvalue().encode(), f"Outdated output: {path}")
        else:
            path.write_bytes(out.getvalue().encode())
    print("Verified" if args.check else "Generated", len(reports), "reports")


if __name__ == "__main__":
    main()
