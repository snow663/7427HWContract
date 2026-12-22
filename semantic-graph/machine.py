"""Local architectural effects for the opcodes in the stock BMHM decode.

See Semantically structured pseudo-source/contracts/machine_state.md and
hac31_romsim/romsim/hc11_core.py. Control edges model PC, including call
continuations. An architectural write is not a guaranteed changed value.
"""
from collections import defaultdict, deque

# Single-character codes below are internal. Lowercase denotes CCR bits.
FLAGS = "sxhinzvc"
SYMBOLS = {**{r: r for r in "ABXY"}, "P": "SP",
           **{f: "CCR." + f.upper() for f in FLAGS}}
CONDITIONS = {
    "BCC": ("c", "!C"), "BCS": ("c", "C"),
    "BNE": ("z", "!Z"), "BEQ": ("z", "Z"),
    "BPL": ("n", "!N"), "BMI": ("n", "N"),
    "BVS": ("v", "V"), "BVC": ("v", "!V"),
    "BHI": ("cz", "!(C | Z)"), "BLS": ("cz", "C | Z"),
    "BGE": ("nv", "N == V"), "BLT": ("nv", "N != V"),
    "BGT": ("nzv", "!Z & (N == V)"), "BLE": ("nzv", "Z | (N != V)"),
    "BRCLR": ("", "all selected bits clear"),
    "BRSET": ("", "all selected bits set"),
}


def effect_table():
    rules = {}

    def put(ops, reads="", writes=""):
        for op in ops.split():
            if op in rules:
                raise ValueError("Duplicate instruction rule " + op)
            rules[op] = (reads, writes)

    for op, (flags, _) in CONDITIONS.items():
        put(op, flags)
    put("NOP BRA JMP")
    for name, reg in (("AA", "A"), ("AB", "B"), ("D", "AB"), ("X", "X"),
                      ("Y", "Y"), ("S", "P")):
        put("LD" + name, "", reg + "nzv")
        put("ST" + name, reg, "nzv")
    for reg in ("A", "B"):
        put("CMP" + reg, reg, "nzvc")
        put("BIT" + reg, reg, "nzv")
        put(" ".join(o + reg for o in ("AND", "ORA", "EOR")), reg, reg + "nzv")
        put("ADD" + reg, reg, reg + "hnzvc")
        put("ADC" + reg, reg + "c", reg + "hnzvc")
        put("SUB" + reg, reg, reg + "nzvc")
        put("SBC" + reg, reg + "c", reg + "nzvc")
    put("CBA CPD", "AB", "nzvc")
    put("CPX", "X", "nzvc")
    put("CPY", "Y", "nzvc")
    put("ABA", "AB", "Ahnzvc")
    put("SBA", "AB", "Anzvc")
    put("ADDD SUBD ASLD LSRD", "AB", "ABnzvc")
    put("BSET BCLR", "", "nzv")
    for r in ("", "A", "B"):
        put("CLR" + r, "", r + "nzvc")
        put("TST" + r, r, "nzvc")
        put("INC" + r + " DEC" + r, r, r + "nzv")
        put(" ".join(o + r for o in ("NEG", "COM", "ASL", "ASR", "LSR")), r, r + "nzvc")
        put("ROL" + r + " ROR" + r, r + "c", r + "nzvc")
    for r in ("X", "Y"):
        put("AB" + r, "B" + r, r)
        put("TS" + r, "P", r)
        put("T" + r + "S", r, "P")
        put("XGD" + r, "AB" + r, "AB" + r)
        put("IN" + r + " DE" + r, r, r + "z")
    put("TAB", "A", "Bnzv")
    put("TBA", "B", "Anzv")
    put("MUL", "AB", "ABc")
    put("FDIV IDIV", "ABX", "ABXzvc")
    for r in ("A", "B", "X", "Y"):
        put("PUL" + r, "P", "P" + r)
        put("PSH" + r, "P" + r, "P")
    put("RTS JSR BSR INS DES", "P", "P")
    put("TAP", "Ax", FLAGS)
    put("TPA", FLAGS, "A")
    put("CLI SEI", "", "i")
    put("SEC CLC", "", "c")
    put("STOP", "s")
    put("SWI", "PABXY" + FLAGS, "Pi")
    put("WAI", "PABXY" + FLAGS, "P")
    put("RTI", "Px", "PABXY" + FLAGS)
    return rules


EFFECTS = effect_table()


def effects(ins):
    reads, writes = EFFECTS[ins.op]  # No implicit rule for a new opcode.
    if ins.mode.startswith("indexed_"):
        reads += ins.mode[-1].upper()
    return {SYMBOLS[c] for c in reads}, {SYMBOLS[c] for c in writes}


def local_analysis(code, entries, arcs):
    """May-read-before-local-write and branch requirements within a module.

    Follow call continuations without assuming a callee kills any value. Do
    not include callee bodies, even if they have the same semantic owner.
    For each branch remove one outcome and recheck reachability. A missing
    path proves a necessary outcome in this graph, never a sufficient guard.
    """
    local = defaultdict(list)
    before = defaultdict(set)
    for pc, target, kind in arcs:
        if target in code and kind not in {"call", "reviewed16_word_dispatch", "software_interrupt"}:
            local[pc].append((target, kind))
            before[target].add(pc)

    def reachable(block=None):
        seen = set(entries)
        work = list(seen)
        while work:
            pc = work.pop()
            for target, kind in local[pc]:
                if (pc, kind) != block and target not in seen:
                    seen.add(target)
                    work.append(target)
        return seen

    reached = reachable()
    if reached != code.keys():
        raise ValueError(f"Unaccounted local starts: {sorted(set(code) ^ reached)}")
    required = defaultdict(list)
    branches = {}
    for pc, ins in code.items():
        if ins.op not in CONDITIONS:
            continue
        branches[pc] = {"test": ins.op + " " + ins.operand, "predicate": CONDITIONS[ins.op][1],
                        "taken": f"{ins.target:04X}", "not_taken": f"{ins.next_pc:04X}"}
        for outcome in ("taken", "not_taken"):
            for guarded in reached - reachable((pc, "branch_" + outcome)):
                required[guarded].append(pc + "." + outcome)

    rw = {pc: effects(ins) for pc, ins in code.items()}
    live = {pc: set() for pc in code}
    work = deque(reversed(code))
    while work:
        pc = work.popleft()
        reads, writes = rw[pc]
        later = set().union(*(live[target] for target, _ in local[pc]))
        needed = reads | (later - writes)
        if live[pc] != needed:
            live[pc] = needed
            work.extend(sorted(before[pc]))
    result = {
        "may_read": sorted(set().union(*(r for r, w in rw.values()))),
        "may_write": sorted(set().union(*(w for r, w in rw.values()))),
        "local_live_in": {pc: sorted(live[pc]) for pc in sorted(entries)},
        "stack_sites": {p: code[p].op for p, (r, w) in rw.items() if "SP" in r | w},
        "mask_sites": {p: code[p].op for p, (_, w) in rw.items() if {"CCR.I", "CCR.X"} & w},
        "exits_and_waits": {p: i.op for p, i in code.items()
                            if i.op in {"RTS", "RTI", "STOP", "SWI", "WAI"}},
    }
    return result, branches, required
