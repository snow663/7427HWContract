#!/usr/bin/env python3
"""Static three-way comparison. No assembly, ROM editing or PCM writes."""
import argparse
import csv
import hashlib
import importlib.util
import io
import re
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
D_FILE = HERE / "source" / "$0D_HACK.SRC"
D_SHA = "5f55f0be6b08e42a7c0a62df17097b872a691bcd12349285f21a0d099a2c344b"
# Check the larger comparisons in memory. Only the two small hardware
# inventories are tracked as files in this directory.
CHECKS = {
    "aldl": "ed98831318b9191efb313127255fa24023afe0fcb4f04e6979658283d5a2fa7d",
    "alignment": "6b6275caa14f8d427cb91222148bad8ce9d80335f91f04a7a25cf73a240a4433",
    "calibration": "85a489f38e33407b04aa15996e13fb05b4198400121a54800f50981989554263",
    "changed-operands": "892bbf2c40b28c8c15115bb389296f942558c8e1660d2e2536bf1ab5a1282152",
}
# Share the exact earlier evidence, ROM decoder and BJKZ alignment.
SPEC = importlib.util.spec_from_file_location("native_0e", HERE.parent / "0E" / "compare.py")
ref = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(ref)
hx, require, tokens = ref.hx, ref.require, ref.tokens


def parse_listing(lines):
    result = defaultdict(list)
    pattern = re.compile(r"L?([A-F0-9]{4}):?\s+(?:L[A-F0-9]{4}:?\s+)?([A-Z]{2,6})(?:\s+(.*))?")
    for number, line in enumerate(lines, 1):
        m = pattern.fullmatch(line.partition(";")[0].upper().strip())
        if m:
            result[int(m[1], 16)].append((number, m[2], m[3] or ""))
    return result


def logical_value(src, p):
    # Preserve listing intent for ALDL where consecutive labels and layout
    # establish a word even though some directives say FCB.
    matches = {(op, int(val[1:], 16) if val.startswith("$") else int(val))
               for _, op, val in src.get(p, []) if op in ("FCB", "FDB")
               and re.fullmatch(r"\$[A-F0-9]+|[0-9]+", val)}
    require(len(matches) == 1, f"Missing or ambiguous directive at {hx(p)}")
    return matches.pop()


def d_bytes(lines, src):
    result = defaultdict(set)
    for p, items in src.items():
        for _, op, val in items:
            if op not in ("FCB", "FDB") or not re.fullmatch(r"\$[A-F0-9]+|[0-9]+", val):
                continue
            n = 1 if op == "FCB" else 2
            value = int(val[1:], 16) if val.startswith("$") else int(val)
            if value >= 256**n:
                continue
            for j, byte in enumerate(value.to_bytes(n, "big")):
                result[p+j].add(byte)
    # Both VE blocks have unlabelled rows. Check the next ORG, size and all labels.
    body = [s.partition(";")[0].strip().upper() for s in lines]
    for start, end in [(0x49CB, 0x4A7E), (0x4A7E, 0x4AD9)]:
        pc = start
        first = next(i for i, s in enumerate(body) if s.split() == ["ORG", hx(start)])
        last = next(i for i, s in enumerate(body) if s.split() == ["ORG", hx(end)])
        for s in body[first+1:last]:
            if not s:
                continue
            m = re.fullmatch(r"(?:L([A-F0-9]{4})\s+)?FCB\s+(\d+)", s)
            require(m and (not m[1] or int(m[1], 16) == pc), f"VE label at {hx(pc)}")
            result[pc].add(int(m[2]))
            pc += 1
        require(pc == end, f"VE length at {hx(start)}")
    return {p: next(iter(v)) for p, v in result.items() if len(v) == 1}


def get_rom():
    image = ref.load_rom()
    instructions = {}
    for line in ref.rows(ref.GLOBAL):
        addr = int(line["pc"], 16)
        ins = ref.decode(lambda p, n: bytes(image[p:p+n]), addr)
        require((ins.op, ins.operand, ins.data) ==
                (line["mnemonic"], line["operand"], bytes.fromhex(line["bytes_hex"])), hx(addr))
        instructions[addr] = ins
    return image, instructions


def word(image, p):
    return int.from_bytes(image[p:p+2], "big")


def vector_report(d, e, image):
    labels = ["reserved"] * 11 + [
        "SCI", "SPI", "PA edge", "PA overflow", "timer overflow", "TOC5", "TOC4", "TOC3",
        "TOC2", "TOC1", "TIC3", "TIC2", "TIC1", "RTI", "IRQ", "XIRQ", "SWI",
        "illegal opcode", "COP", "clock failure", "reset"]
    result = []
    for p, name in zip(range(0xFFC0, 0x10000, 2), labels, strict=True):
        dest = [logical_value(src, p)[1] for src in (d, e)] + [word(image, p)]
        result.append([name, hx(p), *map(hx, dest)])
    return "vectors", ["function", "slot", "0D target", "0E target", "31 target"], result


def scan_report(d, e, image, dl, el):
    result = []
    for device, starts, sizes in ((0xF4, [0x51E5, 0x51ED, 0x51EF], [63, 63, 63]),
                                 (0xF5, [0x53CE, 0x53D6, 0x53D8], [66, 65, 65])):
        for src, base, count, buf in zip((d, e, None), starts, sizes, (0x36E, 0x36C, 0x36C)):
            actual = []
            for offset, width in [(0, 2), (2, 1), (3, 1), (4, 1), (5, 2), (7, 2)]:
                addr = base + offset
                actual.append(logical_value(src, addr)[1] if src is not None else
                              int.from_bytes(image[addr:addr+width], "big"))
            require(actual == [0, device, 128, count+1, buf, buf], f"Descriptor {hx(base)}")
        for i in range(max(sizes)):
            out = ["$%02X" % device, i+1, "0x%02X" % i]
            for j, (src, lines) in enumerate(((d, dl), (e, el), (None, None))):
                if i >= sizes[j]:
                    out.extend(["", ""] if j == 2 else [""] * 4)
                    continue
                loc = starts[j] + 9 + i * 2
                if j == 2:
                    out.extend([hx(loc), hx(word(image, loc))])
                else:
                    op, val = logical_value(src, loc)
                    n = src[loc][0][0]
                    comment = " ".join(lines[n-1].partition(";")[2].split())
                    out.extend([hx(loc), hx(val), op, comment])
            result.append(out)
    return "aldl", ["device", "payload byte", "zero-based offset",
                    "0D location", "0D source", "0D directive", "0D comment",
                    "0E location", "0E source", "0E directive", "0E comment",
                    "31 location", "31 source"], result


def hardware_report(d, e, stock):
    # Explicit addresses only. Do not infer an X or Y base from an offset.
    by = [defaultdict(list) for _ in range(3)]
    for j, (source, lo, hi) in enumerate(((d, 0x7200, 0xF8EE), (e, 0x7200, 0xFCD6))):
        for p, entries in sorted(source.items()):
            if not lo <= p <= hi:
                continue
            for _, op, value in entries:
                if op in ("FCB", "FDB", "JMP", "JSR") or not re.fullmatch(r"[$L]3[A-F0-9]{3}", value):
                    continue
                by[j][int(value[1:], 16)].append((p, op))
    for q, ins in stock.items():
        if ins.mode == "extended" and ins.access() and 0x3000 <= ins.value < 0x4000:
            by[2][ins.value].append((q, ins.op))
    result = []
    for addr in sorted(set().union(*by)):
        groups = [x[addr] for x in by]
        status = "same operation counts" if len({tuple(sorted(op for _, op in g))
                                                for g in groups}) == 1 else "inspect"
        row = [hx(addr), status]
        for g in groups:
            row.extend([len(g), " | ".join(f"{hx(p)} {op}" for p, op in g)])
        result.append(row)
    print("Explicit 3xxx accesses", [sum(map(len, g.values())) for g in by])
    return "hardware", ["operand", "mnemonic multiset", "0D count", "0D PCs",
                        "0E count", "0E PCs", "31 count", "31 PCs"], result


# Hand-paired only where the role can be identified. Addresses refer to
# the first cell, even when code passes the three-byte header to a lookup.
# Role, BDWM, BJKZ, BMHM, bytes per cell, cell count.
FIELDS = [
    ("Air/fuel mode 1", 0x400B, 0x400B, 0x400B, 1, 1),
    ("Air/fuel mode 2", 0x400C, 0x400C, 0x400C, 1, 1),
    ("Air/fuel mode 3", 0x400D, 0x400D, 0x400D, 1, 1),
    ("Air/fuel mode 4", 0x400E, 0x400E, 0x400E, 1, 1),
    ("Digital I/O mode", 0x400F, 0x400F, 0x400F, 1, 1),
    ("Initial spark", 0x4133, 0x4132, 0x4132, 1, 1),
    ("Bypass to run REF period", 0x4134, 0x4133, 0x4133, 2, 1),
    ("Fuel to run REF period", 0x4136, 0x4135, 0x4135, 2, 1),
    ("Main spark bias", 0x413C, 0x413B, 0x413B, 1, 1),
    ("Bypass to run count", 0x4143, 0x4142, 0x4142, 1, 1),
    ("Fuel to run count", 0x4144, 0x4143, 0x4143, 1, 1),
    ("Advance limit", 0x4145, 0x4144, 0x4144, 2, 1),
    ("Normal retard limit", 0x4147, 0x4146, 0x4146, 2, 1),
    ("Fuel cut retard limit", 0x4149, 0x4148, 0x4148, 2, 1),
    ("Torque retard limit", 0x414B, 0x414A, 0x414A, 2, 1),
    ("Startup spark multiplier", 0x414D, 0x414C, 0x414E, 1, 1),
    ("Open throttle spark", 0x4168, 0x4167, 0x4169, 1, 289),
    ("Closed throttle spark", 0x428C, 0x428B, 0x428D, 1, 289),
    ("Coolant spark load selector", 0x43AD, 0x43AC, 0x43AE, 1, 1),
    ("Coolant spark correction (index scaling differs)", 0x43B1, 0x43B0, 0x43B2, 1, 135),
    ("Knock attack", 0x458A, 0x4592, 0x4594, 1, 17),
    ("Knock recovery", 0x459B, 0x45A3, 0x45A5, 1, 17),
    ("Knock speed threshold", 0x45CE, 0x45D6, 0x45D8, 1, 1),
    ("Knock RPM threshold at low speed", 0x45CF, 0x45D7, 0x45D9, 1, 1),
    ("Knock coolant threshold", 0x45D0, 0x45D8, 0x45DA, 1, 1),
    ("Knock minimum counts", 0x45D1, 0x45D9, 0x45DB, 1, 65),
    ("Knock bias", 0x4612, 0x461A, 0x461C, 1, 65),
    ("Knock delay", 0x4653, 0x465B, 0x465D, 2, 65),
    ("Open loop idle temperature", 0x48D8, 0x48E0, 0x48E2, 1, 1),
    ("Rich idle temperature lower bound", 0x48DA, 0x48E2, 0x48E4, 1, 1),
    ("Stoichiometric AFR", 0x48DD, 0x48E5, 0x48E7, 1, 1),
    ("Async to sync BPW", 0x4920, 0x4928, 0x492A, 2, 1),
    ("Sync to async BPW", 0x4922, 0x492A, 0x492C, 2, 1),
    ("Async to sync MAP", 0x4924, 0x492C, 0x492E, 1, 1),
    ("Async to sync RPM", 0x4925, 0x492D, 0x492F, 1, 1),
    ("Sync to async MAP", 0x4926, 0x492E, 0x4930, 1, 1),
    ("Sync to async RPM", 0x4927, 0x492F, 0x4931, 1, 1),
    ("Async maximum", 0x4928, 0x4930, 0x4932, 2, 1),
    ("Async minimum", 0x492A, 0x4932, 0x4934, 2, 1),
    ("Fuel pump timer threshold", 0x4958, 0x4960, 0x4962, 2, 1),
    ("Fuel cut speed", 0x4961, 0x4969, 0x496B, 1, 1),
    ("Fuel resume speed", 0x4962, 0x496A, 0x496C, 1, 1),
    ("Sync minimum", 0x4963, 0x496B, 0x496D, 2, 1),
    ("Sync replacement", 0x4965, 0x496D, 0x496F, 2, 1),
    ("Open throttle VE", 0x49CE, 0x49D6, 0x49D8, 1, 176),
    ("Idle VE", 0x4A81, 0x4A89, 0x4A8B, 1, 88),
    ("Air density temperature term", 0x4AEA, 0x4AF2, 0x4AF4, 1, 17),
    ("TBI injector flow", 0x4D88, 0x4D90, 0x4D92, 2, 1),
    ("Cylinder volume factor", 0x4D8A, 0x4D92, 0x4D94, 1, 1),
    ("IAC option word 1", 0x4E85, 0x4E8D, 0x4E8F, 1, 1),
    ("Target idle P/N AC off", 0x4F28, 0x4F30, 0x4F32, 1, 15),
    ("Target idle P/N AC on", 0x4F37, 0x4F3F, 0x4F41, 1, 15),
    ("Target idle drive AC off", 0x4F46, 0x4F4E, 0x4F50, 1, 15),
    ("Target idle drive AC on", 0x4F55, 0x4F5D, 0x4F5F, 1, 15),
]


def cell(data, addr, width):
    try:
        return int.from_bytes(bytes(data[addr+i] for i in range(width)), "big")
    except KeyError:
        return None


def calibration_report(a, b, image):
    result = []
    for name, p, q, r, size, count in FIELDS:
        row = [name, size, count, hx(p), hx(q), hx(r)]
        blocks = [[cell(data, addr + i*size, size) for i in range(count)]
                  for data, addr in zip((a, b, image), (p, q, r))]
        row.extend([block[0] if count == 1 else "" for block in blocks])
        for j, k in [(0, 1), (0, 2), (1, 2)]:
            checks = [u != v for u, v in zip(blocks[j], blocks[k]) if None not in (u, v)]
            row.extend([len(checks), sum(checks) if checks else ""])
        result.append(row)
    return "calibration", ["role", "cell bytes", "cells", "0D start", "0E start", "31 start",
                           "0D unsigned", "0E unsigned", "31 unsigned",
                           "0D-0E compared", "0D-0E different", "0D-31 compared", "0D-31 different",
                           "0E-31 compared", "0E-31 different"], result


# Candidate spans chosen by runs of matching opcode sequences and checked
# using visible entry points. First and last 0D instruction starts, first 31 PC.
# In particular, do not extend the engine offset into transmission scheduling.
SPANS = [
    (0x7200, 0x733C, 0x7100),
    (0x7351, 0x7558, 0x7262),
    (0x7580, 0x7A02, 0x74D3),
    (0x7CF6, 0x9FD4, 0x7C13),
    (0x9FD6, 0xA812, 0x9F00),
    (0xA81A, 0xA8D5, 0xA74B),
    (0xA8D7, 0xABA7, 0xA811),
    (0xABAA, 0xAE64, 0xAAEF),
    (0xC804, 0xCD20, 0xC9F6),
    (0xCE3D, 0xD3EE, 0xCF16),
    (0xD9BB, 0xE4A3, 0xDBFB),
    (0xE50E, 0xEBB5, 0xE75F),
    (0xEEA9, 0xF200, 0xF20C),
    (0xF494, 0xF8EE, 0xF7EA),
]


def one(src, pc):
    items = src.get(pc, ())
    if len(items) == 1 and items[0][1] not in ("FDB", "FCB"):
        return items[0][1:]
    return "", ""


def compare_site(drow, erow, ins, shift_d):
    dop, darg = drow
    eop, earg = erow
    if not dop or not eop:
        return "missing or ambiguous"
    if not dop == eop == ins.op:
        return "mnemonic"
    x, y, z = map(tokens, (darg, earg, ins.operand))
    if None in (x, y, z):
        return "parse"
    if x == y == z:
        return "equal"
    if len(x) != len(z) or len(y) != len(z):
        return "syntax"
    if ins.target is not None and x[:-1] == y[:-1] == z[:-1]:
        if (shift_d.get(ins.target) == x[-1][1] and
                ref.INVERSE.get(ins.target) == y[-1][1]):
            return "mapped control"
        return "other target"
    if x[1:] == y[1:] == z[1:] and all(isinstance(v[0], tuple) for v in [x, y, z]):
        if x[0][0] == y[0][0] == z[0][0]:
            if ins.mode in ("direct", "extended"):
                return "memory"
            if ins.mode == "immediate":
                return "immediate"
    return "other operand"


# Compare selected engine operations independently of the stored calibration.
# First/last BMHM instruction starts, expected count. The first three ranges
# are consecutive. They span VE selection through the end of O2 control.
ENGINE_RUNS = [
    (0x7F86, 0x858A, 632), (0x858B, 0x8612, 67), (0x8613, 0x891D, 315),
    (0x8C88, 0x8EB3, 225), (0x989C, 0x99C4, 125), (0xA466, 0xA5E2, 156),
    (0xA84E, 0xAADB, 279), (0xCE7C, 0xCEBA, 34), (0xF420, 0xF563, 213),
]


def engine_address(n, bdwm):
    # Only valid for the operands observed inside ENGINE_RUNS. Keep numeric
    # arithmetic constants and X/Y displacements outside this mapping.
    if 0x01B2 <= n <= 0x02F4:
        return n + (0x23 if bdwm else -1)
    if 0x4132 <= n <= 0x4144:
        return n + (1 if bdwm else 0)
    if 0x414E <= n <= 0x4165:
        return n - (1 if bdwm else 2)
    if 0x44F0 <= n <= 0x5159:
        return n - (10 if bdwm else 2)
    if bdwm:
        return {0x86: 0x82, 0x99: 0x93, 0xA7: 0xA1, 0xFD: 0xF8, 0x391: 0x393}.get(n, n)
    return n


def check_engine_runs(d, e, stock, shift_d):
    count = 0
    for first, last, size in ENGINE_RUNS:
        pcs = [pc for pc in range(first, last+1) if pc in stock]
        require(len(pcs) == size and (pcs[0], pcs[-1]) == (first, last), hx(first))
        for src, targets in [(d, shift_d), (e, ref.INVERSE)]:
            for pc in pcs:
                i = stock[pc]
                fields = tokens(i.operand)
                if i.target is not None:
                    # External hook address stays fixed. Its body is out of scope.
                    dest = 0x1812 if i.target == 0x1812 else targets[i.target]
                    fields[-1] = ("", dest)
                if (i.op not in ("JSR", "JMP") and
                        (i.mode in ("direct", "extended") or
                         (i.mode == "immediate" and i.op in ("LDX", "LDY")))):
                    fields[0] = (fields[0][0], engine_address(i.value, src is d))
                op, arg = one(src, targets[pc])
                require((op, tokens(arg)) == (i.op, fields), f"Engine difference at {hx(pc)}")
        count += size
    # Check for missing and additional starts in the consecutive fuel range.
    pcs = [pc for pc in range(0x7F86, 0x891E) if pc in stock]
    require(all(stock[p].next_pc == q for p, q in zip(pcs, pcs[1:])), "Fuel gap")
    for src, targets in [(d, shift_d), (e, ref.INVERSE)]:
        starts = [p for p in sorted(src) if targets[pcs[0]] <= p <= targets[pcs[-1]]]
        require(starts == [targets[p] for p in pcs], "Listing start mismatch")
    print("Matching engine instruction sites after address translation", count)


def alignment_reports(d, e, stock):
    cols = ["equal", "mapped control", "other target", "memory", "immediate",
            "missing or ambiguous", "mnemonic", "parse", "syntax", "other operand"]
    shift_d = {}
    for lo, hi, base in SPANS:
        end = base + hi - lo
        require(base in stock and end in stock, "Span endpoint")
        for r in range(base, end+1):
            if r in stock:
                require(r in ref.INVERSE and r not in shift_d, hx(r))
                shift_d[r] = lo + r - base
    check_engine_runs(d, e, stock, shift_d)
    summary, changes = [], []
    for lo, hi, base in SPANS:
        count = Counter()
        end = base + hi - lo
        for r in range(base, end+1):
            if r not in stock:
                continue
            p, q, ins = shift_d[r], ref.INVERSE[r], stock[r]
            left, middle = one(d, p), one(e, q)
            label = compare_site(left, middle, ins, shift_d)
            count[label] += 1
            if label not in ("equal", "mapped control"):
                changes.append([label, hx(p), *left, hx(q), *middle, hx(r), ins.op, ins.operand])
        require(set(count) <= set(cols), "Unreported category")
        summary.append([hx(lo), hx(hi), hx(ref.INVERSE[base]), hx(ref.INVERSE[end]),
                        hx(base), hx(end), sum(count.values()), *[count[col] for col in cols]])
    print("Aligned factory PCs", len(shift_d), "of", len(stock), "to inspect", len(changes))
    return [
        ("alignment", ["0D first", "0D last", "0E first", "0E last", "31 first",
                       "31 last", "31 PCs", *cols], summary),
        ("changed-operands", ["category", "0D PC", "0D op", "0D operand", "0E PC",
                              "0E op", "0E operand", "31 PC", "31 op", "31 operand"], changes),
    ]


def expect(code, pc, op, operand=""):
    actual = one(code, pc)
    expected = tokens(operand)
    require(expected is not None and actual[0] == op and tokens(actual[1]) == expected,
            f"Expected {op} {operand} at {hx(pc)}, found {actual}")


def verify_selector(code, data, start, base, bpw, load):
    # Check all instructions that justify the small decision model below.
    sync = hx(start + 0x6E)
    for off, op, arg in [
        (0, "LDX", "#$400B"), (3, "BRCLR", "0,X,#4," + hx(start + 11)),
        (7, "BRSET", "$50,#$80," + sync), (11, "LDX", "#" + hx(base)),
        (14, "BRSET", "$3E,#$10," + hx(start + 20)), (18, "INX", ""), (19, "INX", ""),
        (20, "BSET", "$3E,#$10"), (23, "LDD", "4,X"), (25, "LDX", "0,X"),
        (27, "CPX", hx(bpw)), (30, "BCC", hx(start + 41)), (32, "CMPA", hx(load)),
        (35, "BCC", sync), (37, "CMPB", "$62"), (39, "BCC", sync),
        (41, "CLRA", ""), (42, "CLRB", ""), (43, "STD", "$3FCE"),
        (0x6E, "BCLR", "$3E,#$10"),
    ]:
        expect(code, start + off, op, arg)

    def asynchronous(was_async, idle, width, map_byte, rpm_byte):
        if data[0x400B] & 4 and idle:
            return False
        p = base if was_async else base + 2
        return (cell(data, p, 2) >= width or
                (map_byte > data[p+4] and rpm_byte > data[p+5]))

    require(data[0x400B] & 5 == 4, "TBI and synchronous idle settings")
    require(not asynchronous(False, True, 1, 120, 60), "Idle override")
    for state, offset in ((False, 2), (True, 0)):
        threshold = cell(data, base + offset, 2)
        require(asynchronous(state, False, threshold, 0, 0), "BPW equality")
        require(not asynchronous(state, False, threshold + 1, 0, 0), "BPW above threshold")
    require(not asynchronous(False, False, 100, 112, 60), "MAP boundary")
    require(not asynchronous(False, False, 100, 120, 52), "RPM boundary")
    # Independently check the second decision after the packet sum has been formed.
    packet = start + 0x7B
    expect(code, packet + 6, "CPD", hx(base + 8))
    expect(code, packet + 10, "BHI", hx(packet + 0x1D))
    expect(code, packet + 12, "CPD", hx(base + 10))
    expect(code, packet + 16, "BLS", hx(packet + 0x40))
    require(cell(data, base+8, 2) == 786 and
            cell(data, base+10, 2) == (33 if start == 0x84DE else 92), "Async bounds")
    return asynchronous(False, False, 100, 120, 60)


def check_scheduler(d, e, z, image):
    # The HAC prints the dispatch table as instructions. Re-encode them and
    # check the proposed words by decoding the entire overlap, including RTS.
    table = bytes.fromhex("7C0B 7C12 7C1C 7C22 7C35 7C6B 7C7C 7C83 "
                          "7C9C 7CA0 7CAA 7CAE 7CBE 7CC2 7CCC 7CDD 39")
    start = pc = 0x7BEA
    while pc < start + len(table):
        ins = ref.decode(lambda addr, n: table[addr-start:addr-start+n], pc)
        expect(d, pc, ins.op, ins.operand)
        pc = ins.next_pc
    require(pc == 0x7C0B, "Dispatch boundary")
    for code, load, base in [(d, 0x7B80, start), (e, 0x7B48, 0x7B85), (z, 0x7A48, 0x7A85)]:
        expect(code, load, "LDX", "#" + hx(base))
        expect(code, load+7, "JSR", "0,X")
    # Slots 3, 7, 11, 15. One guarded 0D output call per slot.
    for slot, entry, call, other, site in [
        (3, 0x7C22, 0x7C31, 0x7ABD, 0x7AC3), (7, 0x7C83, 0x7C8C, 0x7B1B, 0x7B1B),
        (11, 0x7CAE, 0x7CBA, 0x7B3D, 0x7B40), (15, 0x7CDD, 0x7CE6, 0x7B5A, 0x7B5A),
    ]:
        require(word(table, slot*2) == entry, "BDWM dispatch")
        expect(d, call-9, "LDX", "#$400F")
        expect(d, call-6, "BRCLR", "0,X,#$C0," + hx(call))
        expect(d, call-2, "BRA", hx(call+3))
        expect(d, call, "JSR", "$C32A")
        require(logical_value(e, 0x7B85+slot*2)[1] == other+0x100, "BJKZ dispatch")
        require(word(image, 0x7A85+slot*2) == other, "BMHM dispatch")
        expect(e, site+0x100, "JSR", "$C609")
        expect(z, site, "JSR", "$C514")
    # Distinguish the periodic ADC write from the REF-synchronous writer.
    for code, read, adc, store, irq, result, fuel, ram in [
        (d, 0x7A41, 0x7AB3, 0xEEF3, 0x75D8, 0x7A89, 0x7F23, 0x01E9),
        (e, 0x7CAA, 0x7C97, 0xF2E8, 0x762B, 0x7CF2, 0x7F40, 0x01C5),
        (z, 0x7BAA, 0x7B97, 0xF256, 0x752B, 0x7BF2, 0x7E40, 0x01C6)
    ]:
        expect(code, read, "LDAA", "$082E")
        expect(code, adc, "JSR", hx(store-17))
        expect(code, store-6, "BRSET", "$50,#1," + hx(store+3))
        expect(code, store, "STAA", "$082E")
        expect(code, irq-16, "BRCLR", "$50,#1," + hx(irq+3))
        expect(code, irq, "STAA", "$082E")
        expect(code, result, "STAA", hx(ram))
        expect(code, fuel, "LDAB", hx(ram))
    for code, off in [(e, 0x100), (z, 0)]:
        expect(code, 0x797A+off, "JSR", hx(0x7B6D+off))
        expect(code, 0x79F2+off, "JSR", hx(0x7BA7+off))
        expect(code, 0x9EF3+off, "BRCLR", "$3B,#$10," + hx(0x9F00+off))
        expect(code, 0x9EF7+off, "LDAA", "$038F")
        expect(code, 0x9EFA+off, "BITA", "#$40")
    # Follow the two serial service choices through to the output shadow.
    for code, test, on, off in [(d, 0xA525, 0x9305, 0x931F),
                                (e, 0xA54F, 0x933C, 0x9322),
                                (z, 0xA44F, 0x923C, 0x9222)]:
        expect(code, test, "BITA", "#$40")
        expect(code, test+2, "BEQ", hx(test+13))
        expect(code, test+4, "JSR", hx(on))
        expect(code, test+7, "BSET", "$37,#4")
        expect(code, test+13, "JSR", hx(off))
        expect(code, test+16, "BCLR", "$37,#4")
        expect(code, on, "BSET" if code is d else "BCLR", "$4B,#$80")
        expect(code, off, "BCLR" if code is d else "BSET", "$4B,#$80")


def check_paths(d, e, stock, a, b, image):
    # Normalized comparisons check printed operations, not unprovided ROM bytes.
    z = {pc: [(0, i.op, i.operand)] for pc, i in stock.items()}
    check_scheduler(d, e, z, image)
    for p, q, r, length in [(0x7200, 0x7200, 0x7100, 13), (0xCA8A, 0xCD71, 0xCC7C, 69)]:
        pc = r
        while pc < r + length:
            ins = stock[pc]
            for src, addr in ((d, p), (e, q)):
                expect(src, addr + pc - r, ins.op, ins.operand)
            pc = ins.next_pc
        require(pc == r + length, "Register sequence length")
    selected = [verify_selector(*args) for args in [
        (d, a, 0x84DE, 0x4920, 0x0271, 0x01E3),
        (e, b, 0x84FB, 0x4928, 0x024D, 0x01BF),
        (z, image, 0x83FB, 0x492A, 0x024E, 0x01C0)]]
    require(selected == [True, False, False], "Off-idle example")
    for code, src, init, crank, fuel, gear in [
        (d, a, 0x7583, 0x760C, 0x7F69, 0xD3),
        (e, b, 0x75D6, 0x765F, 0x7F86, 0xD9),
        (z, image, 0x74D6, 0x755F, 0x7E86, 0xD9)
    ]:
        expect(code, init, "STD", "$3FCC")
        expect(code, init+6, "LDD", "#$D000" if code is d else "#$DFFF")
        expect(code, init+9, "STD", "$3FEA")
        expect(code, init+15, "LDAA", "#2" if code is d else "#1")
        expect(code, init+17, "STAA", hx(gear))
        expect(code, crank, "LDX", "#$400C")
        expect(code, crank+3, "BRCLR", "0,X,#4," + hx(crank+26))
        expect(code, fuel, "LDX", "#$400C")
        expect(code, fuel+3, "BRSET", "0,X,#4," + hx(fuel+20))
        require(bool(src[0x400C] & 4) == (code is not d), "Crank fuel option")
    for src, pos, gear, table, tcc in [(d, 0xC32A, 0xD3, 0xB3A1, 0xC3A2),
                                       (e, 0xC609, 0xD9, 0xB40E, 0xC660),
                                       (z, 0xC514, 0xD9, 0xB319, 0xC56B)]:
        expect(src, pos, "LDAB", hx(gear))
        expect(src, pos+2, "LDX", "#" + hx(table))
        expect(src, pos+5, "ABX")
        expect(src, pos+6, "LDAA", "0,X")
        expect(src, pos+8, "LDAB", "$4C")
        expect(src, pos+11, "ANDB", "#$FC")
        expect(src, pos+13, "ABA")
        expect(src, pos+14, "STAA", "$4C")
        expect(src, tcc, "STD", "$306A")
        if src is not d:
            expect(src, tcc+3, "RTS")
    require([a[i] for i in range(0xB3A1, 0xB3A5)] == [3, 2, 0, 1], "BDWM gear table")
    require([e[i][0][1:] for i in range(0xB40E, 0xB412)] ==
            [("FCB", x) for x in ("$01", "#00", "$02", "$03")], "BJKZ gear table spelling")
    require(image[0xB319:0xB31D] == bytes([1, 0, 2, 3]), "BMHM gear table")
    require([cell(a, i, 2) for i in (0xB755, 0xB757, 0xB759)] == [0x31B, 0x31F, 0x323],
            "BDWM adaptives")
    for pc, op, arg in [
        (0x72E1, "CMPA", "#$0D"), (0x733F, "LDX", "#$0327"), (0x7342, "LDAB", "#13"),
        (0x756F, "STD", "$306C"), (0x7C0E, "JSR", "$CD23"), (0xCD5B, "CMPA", "$5E8E"),
        (0xC3B0, "LDAB", "$012E"), (0xC3B3, "LDAA", "$012F"), (0xC3B6, "STD", "$306C"),
        (0xA814, "CMPA", "#244"), (0xA816, "BLS", "$A81A"), (0xA818, "LDAA", "#244"),
        (0xA8DC, "SUBB", "$0154"), (0xABA7, "LDD", "$414B"), (0x7B6A, "JSR", "$F081")
    ]:
        expect(d, pc, op, arg)
    for data, header in [(a, 0x43AE), (b, 0x43AD), (image, 0x43AF)]:
        require([data[header+j] for j in range(3)] == [16, 0, 9], "Coolant lookup axes")
    for code, addr in [(e, 0xA83E), (z, 0xA73E)]:
        expect(code, addr, "CMPA", "#176")
        expect(code, addr+2, "BLS", hx(addr+13))
        expect(code, addr+4, "CMPA", "#208")
        expect(code, addr+6, "BLS", hx(addr+10))
        expect(code, addr+8, "LDAA", "#208")
        expect(code, addr+10, "SUBA", "#88")
        expect(code, addr+12, "ASLA")
    # The same off-by-one disassembly as the call in BJKZ.
    ref.check_boundaries(image, e)
    stream = bytes.fromhex("8B B6 30 66 88 80 B7 30 66 39")
    pc = 0
    while pc < len(stream):
        ins = ref.decode(lambda addr, n: stream[addr:addr+n], pc)
        expect(d, 0xF080 + pc, ins.op, ins.operand)
        pc = ins.next_pc
    require(stream[1:] == image[0xF3E4:0xF3ED], "Alternate $3066 entry")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--check", action="store_true", help="Compare with committed reports")
    args = cli.parse_args()
    require(hashlib.sha256(D_FILE.read_bytes()).hexdigest() == D_SHA, "BDWM source changed")
    image, stock = get_rom()
    dl = D_FILE.read_text("ascii").splitlines()
    el = ref.BJKZ.read_text("ascii").splitlines()
    d, e = parse_listing(dl), ref.source_lines()
    a, b = d_bytes(dl, d), ref.declared_bytes(e)
    check_paths(d, e, stock, a, b, image)
    reports = [vector_report(d, e, image), hardware_report(d, e, stock),
               scan_report(d, e, image, dl, el), calibration_report(a, b, image),
               *alignment_reports(d, e, stock)]
    for name, headings, rows in reports:
        path = HERE / (name + ".csv")
        out = io.StringIO()
        writer = csv.writer(out, lineterminator="\n")
        writer.writerow(headings)
        writer.writerows(rows)
        raw = out.getvalue().encode()
        if name in CHECKS:
            require(hashlib.sha256(raw).hexdigest() == CHECKS[name], f"Comparison changed: {name}")
        elif args.check:
            require(path.read_bytes() == raw, f"Outdated report {path}")
        else:
            path.write_bytes(raw)
        print(name, len(rows))
    print("Checked four comparisons and", "verified" if args.check else "wrote", "two inventories")


if __name__ == "__main__":
    main()
