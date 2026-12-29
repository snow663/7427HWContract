"""Identify the grid helpers and cross-check returned words with integer arithmetic."""
from collections import defaultdict
import re

import reference as ref

# Entry -> (RTS, element bytes, signed)
HELPERS = {0x65300: (0x65322, 2, True), 0x6536C: (0x6538E, 2, False),
           0x65588: (0x655A8, 1, False)}
RETURNS = {end for end, _, _ in HELPERS.values()}


def predict(data, base, stride, x, y, width, signed):
    """Evaluate the two row blends directly, independent of the line-F handler."""
    start = base + (y >> 8) * stride + (x >> 8) * width
    ref.require(0 <= start and start + stride + width * 2 <= len(data), "grid outside ROM")

    def blend(at):
        a = int.from_bytes(data[at:at+width], "big", signed=signed)
        b = int.from_bytes(data[at+width:at+2*width], "big", signed=signed)
        return a * (256 - (x & 255)) + b * (x & 255)

    first, second = blend(start), blend(start + stride)
    delta = (second - first) * (y & 255)
    # Round a signed delta to nearest, breaking ties away from zero. The
    # helper then adds 128 and shifts the blended result right by eight.
    adjusted = (delta + 128 - int(delta < 0)) // 256
    return ((first + adjusted + 128) // 256) & 65535


def track(f, cpu, pc):
    read = cpu.reg_read
    if pc in HELPERS:
        ref.require(f.grid_pending is None, "nested grid call")
        ret = int.from_bytes(cpu.mem_read(read(f.sp), 4), "big")
        ref.require(f.last == ret - 6, "grid return address")
        base = read(f.reg.UC_M68K_REG_A0)
        x, y, stride = (read(f.reg.UC_M68K_REG_D0 + i) & 65535 for i in range(3))
        f.grid_pending = (f.last, pc, base, stride, x, y)
    else:
        caller, helper, base, stride, x, y = f.grid_pending
        end, width, signed = HELPERS[helper]
        value = predict(f.data, base, stride, x, y, width, signed)
        ref.require(end == pc and (read(f.reg.UC_M68K_REG_D0) & 65535) == value,
                    "grid result at " + ref.addr(caller))
        f.grid_reads[caller, base].append((helper, stride, x, y))
        f.grid_pending = None


def origins(code, pred, pc):
    """Stop at the first mention of A0 on each local path, or at a call/entry."""
    queue, seen, sources = [pc], set(), set()
    while queue:
        p = queue.pop()
        if p in seen:
            continue
        seen.add(p)
        if not pred[p]:
            sources.add((p, "incoming", None))
        for before in pred[p]:
            op = code[before]
            if op.flow == "call":
                sources.add((before, "call", None))
            elif re.search(r"\ba0\b", op.args):
                lea = re.fullmatch(r"\$([0-9a-f]+)\.l, a0", op.args)
                if lea and op.name == "lea.l":
                    sources.add((before, "absolute", int(lea[1], 16)))
                else:
                    ref.require(op.name == "movea.l" and op.args.endswith(", a0"), "grid A0 source")
                    sources.add((before, "indexed", None))
            else:
                queue.append(before)
    return sorted(sources)


def grid_rows(code, trace, names, segments, successors):
    pred = defaultdict(set)
    for p, op in code.items():
        for dest in successors(p, op):
            pred[dest].add(p)
    rows = []
    ref.require(trace.grid_pending is None, "unfinished interpolation")
    for pc, op in code.items():
        if op.flow != "call" or op.target not in HELPERS:
            continue
        _, width, _ = HELPERS[op.target]
        ref.require(len(pred[pc]) == 1, "grid stride predecessor")
        setup = code[next(iter(pred[pc]))]
        imm = re.fullmatch(r"#\$([0-9a-f]+), d2", setup.args)
        ref.require(imm and setup.name in ("moveq", "move.w"), "grid stride constant")
        stride = int(imm[1], 16)
        ref.require(stride > 0 and stride % width == 0, "grid stride size")
        sources = origins(code, pred, pc)
        observed = {base for caller, base in trace.grid_reads if caller == pc}
        for load, kind, base in sources:
            if base is None and observed:
                ref.require(len(sources) == 1 and len(observed) == 1, "ambiguous grid source")
                base = next(iter(observed))
            seq = trace.grid_reads.get((pc, base), ())
            ref.require(all(h == op.target and s == stride for h, s, _, _ in seq),
                        "grid arguments " + ref.addr(pc))
            segment = ""
            if base is not None:
                segment = next(r["segment"] for r in segments
                               if int(r["start"], 16) <= base <= int(r["end_inclusive"], 16))
            row = dict(caller=ref.addr(pc), helper=names[op.target], source_pc=ref.addr(load),
                       source=kind, base=ref.addr(base) if base is not None else "",
                       base_segment=segment, stride_bytes=stride, elements_per_stride=stride//width,
                       visits=len(seq), x_min="", x_max="", y_min="", y_max="")
            if seq:
                _, _, xs, ys = zip(*seq)
                row.update(x_min=min(xs), x_max=max(xs), y_min=min(ys), y_max=max(ys))
            rows.append(row)
    ref.require(sum(r["visits"] for r in rows) == sum(map(len, trace.grid_reads.values())),
                "missing or duplicate observed grid")
    return rows
