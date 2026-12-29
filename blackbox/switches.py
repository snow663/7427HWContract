"""Reviewed CPU32 indexed jumps in the application. All end indices are inclusive."""
from collections import Counter, defaultdict
from dataclasses import dataclass
import struct

import reference as ref


@dataclass(frozen=True)
class Switch:
    base: int
    dn: int
    high: int
    source: str
    low: int = 0
    compare: int = None
    basis: str = "layout"
    an: int = 2

    def slot(self, index):
        ref.require(self.low <= index <= self.high, "selector outside reviewed span")
        return self.base + 4 * index

    def dest(self, data, index):
        return struct.unpack_from(">I", data, self.slot(index))[0]

    def indices(self):
        return range(self.low, self.high + 1)


# Only these specific sites admit extra successors. A layout range ends at a
# separate indexed table, a different code region or a different data type.
# It makes no claim about which indices a caller can produce.
SITES = {
    0x29192: Switch(0x23706, 2, 6, "D2.B", compare=0x29182, basis="upper guard"),
    0x29676: Switch(0x2371E, 0, 7, "$A4F7", 1, 0x29666, "lower guard + layout"),
    0x2B3A0: Switch(0x23346, 3, 20, "Descriptor byte +4", an=1),
    0x2E340: Switch(0x23ABC, 1, 4, "$98E0"),
    0x31B4A: Switch(0x234E6, 3, 15, "$BEA7"),
    0x331C6: Switch(0x236CE, 2, 6, "$A408"),
    0x3327C: Switch(0x236EA, 3, 6, "$A408 reloaded"),
    0x34530: Switch(0x22F80, 0, 15, "$AE2A before update", compare=0x34520, basis="upper guard"),
    0x34A7C: Switch(0x22FC0, 0, 17, "$AE2A after update"),
    0x394A2: Switch(0x23B34, 1, 4, "$A4FD"),
    0x42020: Switch(0x23B20, 5, 4, "$AEB0", compare=0x42010, basis="upper guard"),
    0x48746: Switch(0x23982, 0, 7, "D0.B argument"),
    0x490F6: Switch(0x23B0C, 3, 4, "Local byte at A6-2", compare=0x490E6, basis="upper guard"),
    0x497D8: Switch(0x23008, 3, 4, "$A380[D1] first test"),
    0x4980E: Switch(0x2301C, 3, 4, "D0.B second test"),
    0x49844: Switch(0x23030, 0, 4, "D0.B third test"),
    0x498C4: Switch(0x23044, 2, 4, "D2.B first result"),
    0x498F8: Switch(0x23058, 3, 4, "D2.B alternate result"),
    0x49930: Switch(0x2306C, 2, 4, "D2.B final result"),
    0x4C4DA: Switch(0x23566, 5, 4, "A380 group $10"),
    0x4C502: Switch(0x2357A, 2, 4, "A380 group $10"),
    0x4C556: Switch(0x2358E, 2, 4, "A380 group $10"),
    0x4CAD4: Switch(0x2361A, 2, 4, "A380 group $11"),
    0x4CAFC: Switch(0x2362E, 0, 4, "A380 group $11"),
    0x4CB50: Switch(0x23642, 0, 4, "A380 group $11"),
    0x4CC0A: Switch(0x23526, 4, 7, "D4 bit scan", compare=0x4CBFC, basis="upper guard"),
    0x4CC84: Switch(0x23546, 4, 7, "D4 bit copy", compare=0x4CC76, basis="upper guard"),
    0x4D5BA: Switch(0x23496, 3, 4, "A380 group $14", an=0),
    0x4D65C: Switch(0x234AA, 3, 4, "A380 group $13"),
    0x4D682: Switch(0x234BE, 2, 4, "A380 group $13"),
    0x4D6D6: Switch(0x234D2, 2, 4, "A380 group $13"),
    0x4DB30: Switch(0x23692, 4, 4, "$A380[D1] first test"),
    0x4DB5E: Switch(0x236A6, 4, 4, "D0.B second test"),
    0x4DB8C: Switch(0x236BA, 0, 4, "D0.B third test"),
    0x4E0E4: Switch(0x235A2, 4, 4, "A380 group $10", an=0),
    0x4E1B0: Switch(0x235B6, 2, 4, "A380 group $10"),
    0x4E1D6: Switch(0x235CA, 2, 4, "A380 group $10"),
    0x4E2B6: Switch(0x207C2, 4, 4, "A380 group $11", an=0),
    0x4E382: Switch(0x207D6, 2, 4, "A380 group $11"),
    0x4E3A8: Switch(0x207EA, 2, 4, "A380 group $11"),
    0x4E44E: Switch(0x239A2, 1, 7, "$9D55"),
    0x4EAC2: Switch(0x23922, 0, 7, "$ADC6 changed code", basis="producer"),
    0x58CF6: Switch(0x23A3E, 3, 6, "$9F93"),
    0x5A52A: Switch(0x23AF8, 1, 4, "D1.B", compare=0x5A51C, basis="upper guard"),
    0x5C45C: Switch(0x23768, 3, 15, "Packed $ADC8 through $ADCB", 3, 0x5C44E,
                    "lower guard + producer"),
    0x5C60A: Switch(0x23962, 0, 7, "D0.B argument"),
    0x5F18C: Switch(0x23A22, 3, 6, "$A359"),
    0x5F1E4: Switch(0x23A02, 0, 7, "D0.B argument"),
}


def regions():
    return tuple((s.slot(s.low), s.slot(s.high) + 4, f"switch_{pc:06X}")
                 for pc, s in SITES.items())


def targets(data, pc):
    """Check the load, register, scale and JMP before accepting any case."""
    s = SITES[pc]
    load, extension, displacement, jump = struct.unpack_from(">HHIH", data, pc - 8)
    ref.require(load == 0x2070 | (s.an << 9) and extension == 0x05B0 | (s.dn << 12)
                and displacement == s.base and jump == 0x4ED0 | s.an,
                "unexpected indexed jump at " + ref.addr(pc))
    for i in s.indices():
        dest = s.dest(data, i)
        ref.require(pc < dest < pc + 0xC00 and dest % 2 == 0,
                    "nonlocal or odd target at " + ref.addr(s.slot(i)))
        yield dest


def validate(data, code, trace):
    for pc, s in SITES.items():
        loc = ref.addr(pc)
        load = code[pc-8]
        ref.require(load.name == "movea.l" and load.size == 8 and code[pc].name == "jmp"
                    and code[pc].args == f"(a{s.an})", "unlisted indexed transfer " + loc)
        if s.compare is not None:
            cmp = code[s.compare]
            branch = code[s.compare + cmp.size]
            limit = s.low or s.high
            ref.require(cmp.name == "cmpi.w" and cmp.args == f"#${limit:x}, d{s.dn}"
                        and branch.name.split(".")[0] == ("bcs" if s.low else "bhi")
                        and s.compare + cmp.size + branch.size == pc - 8
                        and branch.target in code and branch.target > pc, "wrong guard " + loc)
        observed = {s.dest(data, i) for i in s.indices() if trace.selectors[pc, i]}
        ref.require(observed == set(trace.next_pc.get(pc, ())), "selector trace " + loc)
        ref.require(set(targets(data, pc)) <= code.keys(), "missing switch destination " + loc)


def case_rows(data, trace, names, where):
    rows = []
    for pc, s in SITES.items():
        for i in s.indices():
            dest = s.dest(data, i)
            rows.append(dict(pc=ref.addr(pc), register=f"d{s.dn}.w", base=ref.addr(s.base),
                             selector=i, slot=ref.addr(s.slot(i)), target=ref.addr(dest),
                             label=names[dest], bounds=s.basis, visits=trace.selectors[pc, i],
                             first_round=trace.selector_first.get((pc, i), ""), listing=where[dest]))
    return rows


def report(data, trace, code, names, where):
    out = ["# Indexed jumps in OS 16263425", "",
           "[All selector values and targets](cases.csv) · [Unique jump edges](jumps.csv) · "
           "[Input path](inputs.md) · [Symbol index](index.md)", "",
           "Each link opens the jump instruction. The preceding MOVEA.L reads a big-endian "
           "longword at the encoded base plus four times the selected word. The range is decimal "
           "and inclusive. The replay column lists the exact indices used in 512 timer rounds "
           "and startup. A dash means the jump did not run.", "",
           "| Jump | Source | Base | Range | Bounds | Targets | Replay |",
           "|---|---|---|---|---|---:|---|"]
    for pc, s in SITES.items():
        seen = ", ".join(str(i) for i in s.indices() if trace.selectors[pc, i]) or "–"
        evidence = s.basis
        if s.compare is not None:
            evidence += f" at `${s.compare:06X}`"
        out.append(f"| [{names[pc]}]({where[pc]}) | {s.source} | `${s.base:06X}` | "
                   f"{s.low}–{s.high} | {evidence} | {len(set(targets(data, pc)))} | {seen} |")
    out += ["", "## Five-way selections", "",
            "Twenty-five local jump tables reuse four sets of MOVEQ constants. "
            "The group name is the hexadecimal constant for index zero. Each column "
            "shows the first immediate loaded on that path. The enclosing checks "
            "read a selector from the A380 array. Its physical meaning is open.", "",
            "| Group | Index 0 | 1 | 2 | 3 | 4 | Sites |",
            "|---|---|---|---|---|---|---|"]
    groups = defaultdict(list)
    for pc, s in SITES.items():
        if s.high != 4:
            continue
        ops = [code[t] for t in targets(data, pc)]
        if all(op.name == "moveq" for op in ops):
            key = tuple(int(op.args.split(",")[0][2:], 16) for op in ops)
            groups[key].append(f"[`{pc:06X}`]({where[pc]})")
    for key, sites in sorted(groups.items()):
        cells = " | ".join(f"`${i:02X}`" for i in key)
        out.append(f"| `${key[0]:02X}` | {cells} | " + ", ".join(sites) + " |")
    ref.require(len(groups) == 4 and sum(map(len, groups.values())) == 25, "five-way selections")
    out += ["", "## State byte AE2A", "",
            "The first switch accepts indices 0 through 15. It can change the state "
            "before the second switch reloads it. Stores at `$034A00` and `$0346C2` "
            "write 16 and 17. These fit the second table. Both instructions were static "
            "in this replay.", "",
            "Each row pairs the two selectors within one invocation. The function may "
            "also change the state before the first jump.", "",
            "| First index | Second index | Visits |", "|---:|---:|---:|"]
    pairs = Counter()
    ref.require(len(trace.ae2a_states) == 256, "AE2A visits")
    for a, b in zip(trace.ae2a_states[::2], trace.ae2a_states[1::2]):
        ref.require(a[0] == b[0] and (a[1], b[1]) == (0x34530, 0x34A7C), "AE2A pairing")
        pairs[a[2], b[2]] += 1
    for (first, second), count in sorted(pairs.items()):
        out.append(f"| {first} | {second} | {count} |")
    out += ["", "## Reading the evidence", "",
            "An upper guard uses an unsigned comparison and BHI. A lower guard uses BCS. "
            "A producer limit comes from the four-bit packer or the eight codes it returns. "
            "Layout means the run of local case pointers ends at another table, unrelated data "
            "or another routine's targets. Layout boundaries are provisional. They do not prove "
            "a runtime limit or the reachability of every case.", "",
            "The load at `$02966E` uses base `$02371E`, which is the last slot of the "
            "preceding switch. Index 1 starts at `$023722`. At `$05C454` the first index "
            "is 3, so the slots start at `$023774`. The earlier bytes are excluded from "
            "that switch. The two groups starting at `$023008` and `$023692` split into "
            "six and three five-slot tables respectively. Each has its own load and jump.", "",
            "A single case body can serve several indices. Counts come from the selected "
            "register at the jump, checked against the loaded address register and next PC. "
            "A recorded target by itself would overstate the number of observed indices.", ""]
    return "\n".join(out)
