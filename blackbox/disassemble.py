"""Build the OS 16263425 code atlas from a verified image and a quiet boot.

All PCs are file offsets. Follow local branches from observed instructions and
reviewed entries. A pointer, immediate, or call operand alone never admits code.
"""
import argparse
import csv
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
import json
from pathlib import Path
import re
import struct

import reference as ref
import replay_reset as boot
import serial_trace as serial
import frames
import grids
import input_path
import switches

ROOT = ref.ROOT / "disassembly"
ROUNDS = 512
# Periodic task entry -> (loop, first routine after the wait).
WORK = {
    0x662CC: (0x65AB2, 0x5C962), 0x662FC: (0x65B92, 0x5F0CE),
    0x662A4: (0x64ADC, 0x37800), 0x66314: (0x65B5A, 0x5E470),
    0x662C4: (0x65B06, 0x58ECC), 0x662BC: (0x65ACE, 0x4825E),
    0x6602E: (0x65B76, 0x539FA),
}
JOBS = {job for loop, job in WORK.values()}
# These spans contain structures whose bounds can be checked without
# disassembling adjacent bytes. Endpoints here are exclusive.
STRUCTURES = (
    (0, 0x400, "boot_vectors"),
    (0x23E8, 0x2408, "boot_qsm_words"),
    (0x2000C, 0x20044, "segment_bounds"),
    (0x230B8, 0x230F0, "segment_lengths"),
    (0x23B76, 0x23B82, "app_qsm_values"),
    (0x23B82, 0x23B88, "app_tag"),
    (0x40000, 0x40400, "app_vectors"),
    (0x56C10, 0x56C20, "irq_callback_list"),
) + switches.regions()
# Named interfaces stay in the index without a body. Direct-call frames
# require a reachable witness in the static walk, even if already named.
WINDOWS = ((0x800, 0x8B6), (0xA36, 0xA40), (0xA50, 0xA56),
           (0x1396, 0x1556), (0x16DC, 0x1796), (0x1AF0, 0x1B4A),
           (0x208E, 0x209C), (0x207FE, 0x20874), (0x256D4, 0x66F14))
REGS = {0x9000: "VPW status / data / control", 0x9001: "VPW data lane",
        0xFA27: "SWSR", 0xFC04: "QILR", 0xFC05: "QIVR", 0xFC08: "SCCR0",
        0xFC0A: "SCCR1", 0xFC15: "PORTQS", 0xFC16: "PQSPAR", 0xFC17: "DDRQS",
        0xFC18: "SPCR0", 0xFC1A: "SPCR1", 0xFC1C: "SPCR2",
        0xFC1E: "SPCR3", 0xFC1F: "SPSR", 0xFE18: "TPU host requests",
        0xFE20: "TPU channel interrupt status", 0xFE21: "TPU channel interrupt status",
        0xB300: "RX event", 0xB304: "RX event count", 0xB316: "TX pending byte",
        0xB317: "TX phase", 0xB318: "RX ring", 0xB35A: "RX reader",
        0xB35E: "RX boundary", 0xB362: "RX cursor", 0xB366: "RX full",
        0xACE0: "active QSPI descriptor", 0xACD8: "QSPI queue count",
        0xCE86: "scheduled task", 0xCE8A: "scheduler work flag",
        0xCE8C: "ready list head", 0xCE90: "scheduler SP", 0x9D6E: "software tick",
        0xA4BE: "last four-input report tick", 0xA4C0: "last reported input code",
        0xADC6: "decoded input code", 0xAE2A: "two-stage state byte",
        0xB37E: "four-input report byte", 0xB3B0: "pending count"}
for channel, bit in enumerate(input_path.BITS):
    REGS[0xADC8 + channel] = f"accepted C000 bit {bit} active low"
    REGS[0xADCC + channel] = f"previous C000 bit {bit} active low"


def hx(n):
    return f"${n:06X}"


class QuietBoot(boot.ColdBoot):
    """Observe the existing no-request model, without changing firmware state."""

    def __init__(self, data):
        self.next_pc = defaultdict(set)
        self.last = None
        self.tasks = []
        self.periods = {}
        self.runs = defaultdict(list)
        self.sums = []
        self.first = {}
        self.selectors = Counter()
        self.selector_first = {}
        self.ae2a_states = []
        self.expected_jump = None
        self.grid_reads = defaultdict(list)
        self.grid_pending = None
        self.stage_count = Counter()
        self.stage_log = []
        self.last_stage = {}
        super().__init__(data)

    def until_idle(self, entry, limit):
        # A fresh interrupt entry is not a fall-through from the idle RTS.
        self.last = None
        super().until_idle(entry, max(limit, 750000))

    def instruction(self, cpu, pc, size, context):
        if self.expected_jump is not None:
            ref.require(pc == self.expected_jump, "unexpected jump destination " + hx(pc))
            self.expected_jump = None
        if pc in switches.SITES:
            s = switches.SITES[pc]
            i = cpu.reg_read(self.reg.UC_M68K_REG_D0 + s.dn) & 65535
            self.expected_jump = s.dest(self.data, i)
            ref.require(self.last == pc - 8 and
                        cpu.reg_read(self.reg.UC_M68K_REG_A0 + s.an) == self.expected_jump,
                        "switch load at " + hx(pc))
            self.selectors[pc, i] += 1
            self.selector_first.setdefault((pc, i), self.round)
            if pc in (0x34530, 0x34A7C):
                self.ae2a_states.append((self.round, pc, i))
        if pc in grids.HELPERS or pc in grids.RETURNS:
            grids.track(self, cpu, pc)
        if pc in input_path.STAGES:
            input_path.observe_point(self, pc)
        if self.last is not None:
            self.next_pc[self.last].add(pc)
        self.first.setdefault(pc, self.round)
        self.last = pc
        if pc == 0x64E64:
            # At JSR, the stack base argument follows the return address.
            read = cpu.reg_read
            r = self.reg
            ret, base = struct.unpack(">II", cpu.mem_read(read(self.sp), 8))
            self.tasks.append((ret - 6, read(r.UC_M68K_REG_A0), read(r.UC_M68K_REG_A1),
                               read(r.UC_M68K_REG_D2) & 255, base, read(r.UC_M68K_REG_D1)))
        elif pc == 0x64E8A:
            _, obj, target, order, base, length = self.tasks[-1]
            saved = base + length - 10
            ref.require(self.read(obj & 65535, 4) == 0 and self.read((obj & 65535) + 4, 4) == saved
                        and self.read((obj & 65535) + 9) == order, "task object publication")
            ref.require(cpu.mem_read(saved, 10) == struct.pack(">HII", 1, 0, target), "task frame")
        elif pc == 0x61630:
            obj = cpu.reg_read(self.reg.UC_M68K_REG_A0)
            event = cpu.reg_read(self.reg.UC_M68K_REG_A1)
            self.periods[obj] = (event, cpu.reg_read(self.reg.UC_M68K_REG_D0) & 65535)
        elif pc in JOBS:
            self.runs[pc].append(self.round)
        elif pc == 0x5E528:
            self.sums.append((self.round, cpu.reg_read(self.reg.UC_M68K_REG_A0),
                              cpu.reg_read(self.reg.UC_M68K_REG_D0)))
        super().instruction(cpu, pc, size, context)


def observe(data):
    serial.extract(data)
    f = QuietBoot(data)
    f.boot()
    for _ in range(ROUNDS):
        f.advance()
    ref.require(f.irqs[25] == 0 and f.returns == sum(f.irqs.values()), "quiet interrupts")
    ref.require(f.passes == f.runs[0x58ECC], "four tick transmit schedule")
    ref.require(f.sent == [(7, bytes.fromhex("A8 53 10 04"))], "quiet output")
    ref.require(len(f.tasks) == 10 and len({task[1] for task in f.tasks}) == 10, "tasks")
    ref.require(f.cpu.mem_read(0, ref.SIZE) == data, "image changed")
    ref.require(f.expected_jump is None, "interrupted switch")
    return f


@dataclass(frozen=True)
class Op:
    size: int
    name: str
    args: str
    flow: str = "next"
    target: int = None


def table_op(data, pc):
    """Motorola M68000PRM CPU32 TBLS/TBLU. A 68020 decoder may show FPU ops."""
    op, ext = struct.unpack_from(">HH", data, pc)
    mode, reg = (op >> 3) & 7, op & 7
    width = (ext >> 6) & 3
    if (op & 0xFFC0 != 0xF800 or ext & 0x8238 or width == 3
            or bool(mode) != bool(ext & 0x100) or (mode and ext & 7)):
        return None
    name = "tbl" + ("s" if ext & 0x800 else "u") + ("n" if ext & 0x400 else "")
    name += "." + "bwl"[width]
    size = 4
    if mode == 0:
        src = f"d{reg}:d{ext & 7}"
    elif mode == 2:
        src = f"(a{reg})"
    elif mode == 5:
        src = f"{struct.unpack_from('>h', data, pc + 4)[0]}(a{reg})"
        size = 6
    elif mode == 6:
        index = serial.word(data, pc + 4)
        if index & 0x8FFF == 0:
            src = f"(a{reg},d{index >> 12}.w)"
            size = 6
        elif index & 0x8FFF == 0x09B0:
            # Long base displacement, suppressed An, Dn.L unscaled, no indirection.
            src = f"{hx(serial.longword(data, pc + 6))}.l(d{index >> 12}.l)"
            size = 10
        else:
            return None
    elif mode == 7 and reg == 0:
        src = f"${serial.word(data, pc + 4):04x}.w"
        size = 6
    elif mode == 7 and reg == 1:
        src = hx(serial.longword(data, pc + 4)) + ".l"
        size = 8
    else:
        return None
    return Op(size, name, f"{src}, d{ext >> 12}")


def decoder():
    import capstone as cs
    ref.require(cs.__version__ == "5.0.7", "use capstone==5.0.7")
    return cs.Cs(cs.CS_ARCH_M68K, cs.CS_MODE_BIG_ENDIAN | cs.CS_MODE_M68K_020)


def decode(engine, data, pc):
    word = serial.word(data, pc)
    if word >> 12 == 15:
        return table_op(data, pc)
    # Always give Capstone enough extension words, even at a branch target.
    row = next(engine.disasm_lite(data[pc:pc+24], pc, 1), None)
    if row is None:
        return None
    _, size, name, args = row
    if name.startswith(("dc.", "cp", "f")) or name in ("illegal", "bkpt"):
        return None
    if word >> 12 == 6:
        cond, disp = (word >> 8) & 15, word & 255
        bits = {0: ">h", 255: ">i"}.get(disp, "b")
        displacement = struct.unpack_from(bits, data, pc + (1 if bits == "b" else 2))[0]
        ref.require(size == {0: 4, 255: 6}.get(disp, 2), "branch width")
        return Op(size, name, "", {0: "jump", 1: "call"}.get(cond, "branch"),
                  pc + 2 + displacement)
    if word & 0xF0F8 == 0x50C8:
        rel = struct.unpack_from(">h", data, pc + 2)[0]
        return Op(4, name, f"d{word & 7}, ", "branch", pc + 2 + rel)
    if name in ("jsr", "jmp"):
        target = None
        if word & 63 == 0x39:
            target = serial.longword(data, pc + 2)
        elif word & 63 == 0x3A:
            target = pc + 2 + struct.unpack_from(">h", data, pc + 2)[0]
        return Op(size, name, args if target is None else "", "call" if name == "jsr"
                  else "jump", target)
    if name.split(".")[0] in ("rts", "rtd", "rte", "rtr", "trap"):
        return Op(size, name, args, "exit")
    return Op(size, name, args)


def code_span(pc):
    return (pc % 2 == 0 and any(lo <= pc < hi for lo, hi in WINDOWS)
            and not any(lo <= pc < hi for lo, hi, _ in STRUCTURES))


def successors(pc, op):
    if op.flow in ("next", "branch", "call"):
        yield pc + op.size
    if op.flow in ("jump", "branch") and op.target is not None:
        yield op.target


def walk(data, trace, seeds):
    engine = decoder()
    code, gaps = {}, {}
    occupied = bytearray(ref.SIZE)
    queue = deque(sorted(trace.first) + sorted(seeds))
    while queue:
        pc = queue.popleft()
        if pc in code or pc in gaps:
            continue
        if not code_span(pc):
            gaps[pc] = "boundary"
            continue
        op = decode(engine, data, pc)
        if op is None:
            gaps[pc] = "undecoded"
            continue
        end = pc + op.size
        ref.require(all(code_span(a) for a in range(pc, end, 2)), "span at " + hx(pc))
        ref.require(not any(occupied[pc:end]), "overlapping instruction at " + hx(pc))
        occupied[pc:end] = bytes([1]) * op.size
        code[pc] = op
        queue.extend(successors(pc, op))
        if pc in switches.SITES:
            queue.extend(switches.targets(data, pc))
        if op.flow == "call" and op.target in frames.REVIEWED and pc == frames.REVIEWED[op.target][0]:
            queue.append(op.target)
    return dict(sorted(code.items())), gaps


def symbols():
    with (ROOT / "symbols.csv").open(encoding="utf-8", newline="") as fp:
        records = list(csv.DictReader(fp))
    syms = {int(r["pc"], 16): r for r in records}
    ref.require(list(syms) == sorted(syms) and len(records) == len(syms), "symbol ordering")
    ref.require(len({r["label"] for r in records}) == len(records), "duplicate label")
    for r in records:
        ref.require(None not in r and re.fullmatch("[a-z][a-z0-9_]+", r["label"])
                    and r["kind"] in {"routine", "vector", "task", "block", "interface"},
                    "invalid symbol row")
    for pc, label in serial.ROUTINES.items():
        ref.require(syms[pc]["label"] == label, "serial label mismatch " + hx(pc))
    return syms


def check_flow(trace, code, gaps, syms):
    ref.require(not (trace.first.keys() - code.keys()), "unlisted executed address")
    ref.require(all(reason == "boundary" for reason in gaps.values()), "unresolved decoder")
    for pc, row in syms.items():
        ref.require((pc in code) == (row["kind"] != "interface"), "symbol body " + hx(pc))
    for pc, expected in trace.next_pc.items():
        op = code[pc]
        if op.flow == "exit":
            continue
        if op.flow in ("call", "jump") and op.target is None:
            ref.require(set(expected) <= code.keys(), "indirect destination " + hx(pc))
            continue
        allowed = {op.target} if op.flow == "call" else set(successors(pc, op))
        ref.require(set(expected) <= allowed, "decoder vs trace at " + hx(pc))
    ref.require(set(trace.next_pc[0x2086C]) == {0x6340A}, "startup indirect call")
    ref.require(set(trace.next_pc[0x56C00]) == {0x65CB4, 0x5EB86}, "quiet callbacks")


def analyze_tasks(data, trace, code, syms):
    rows, spans = [], []
    for jsr, obj, entry, order, base, length in trace.tasks:
        ref.require(code[jsr].target == 0x64E64 and syms[entry]["kind"] == "task",
                    "unlabeled task " + hx(entry))
        ref.require(entry in trace.first and length >= 10, "task did not start")
        spans.append((base, base + length))
        row = dict(create_pc=ref.addr(jsr), task=syms[entry]["label"], entry=ref.addr(entry),
                   object=ref.addr(obj), order=order, stack_base=ref.addr(base), bytes=length,
                   initial_sp=ref.addr(base + length - 10), event="", ticks="", loop="",
                   job="", first_round="", last_round="", visits="")
        if entry in WORK:
            event, ticks = trace.periods[obj]
            loop, job = WORK[entry]
            visits = trace.runs[job]
            ref.require(ticks > 0 and visits == list(range(ticks-1, ROUNDS+1, ticks)),
                        "job cadence " + hx(job))
            # Verify the wrapper calls its loop and the same object reaches
            # wait_periodic before the first job. The short wrapper at 06602E
            # has an additional initialization call.
            ref.require(any(code.get(pc) and code[pc].target == loop
                            for pc in range(entry, entry + 14, 2)), "loop call")
            sites = [pc for pc in range(loop, loop + 28, 2)
                     if pc in code and code[pc].target == 0x62CBC]
            ref.require(len(sites) == 1, "periodic wait")
            wait = sites[0]
            ref.require(data[wait-6:wait] == struct.pack(">HI", 0x207C, event)
                        and code[wait+6].target == job, "wait object or job")
            row.update(event=ref.addr(event), ticks=ticks, loop=ref.addr(loop),
                       job=ref.addr(job), first_round=visits[0], last_round=visits[-1],
                       visits=len(visits))
        rows.append(row)
    spans.sort()
    ref.require(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])), "stack overlap")
    ref.require(len(trace.periods) == len(WORK), "timer count")
    return rows


def segment_checks(data, trace):
    segments = ref.directory(data)
    expected = {int(row["start"], 16): row for row in segments}
    result = []
    ref.require(len(trace.sums) == len(segments), "number of application word sums")
    for slot, (when, start, size) in enumerate(trace.sums):
        at = 0x230B8 + slot * 8
        ref.require(struct.unpack_from(">II", data, at) == (start, size), "app sum arguments")
        row = expected.pop(start)
        ref.require(row["size"] == size, "segment length mismatch")
        result.append(dict(slot=slot, app_pair=ref.addr(at), directory_pair=row["pair_at"],
                           segment=row["segment"], start=ref.addr(start), bytes=size,
                           end_inclusive=row["end_inclusive"], run_round=when))
    ref.require(not expected, "segment set")
    return result


def relation(pc, trace, code):
    return "observed" if pc in trace.first else "static" if pc in code else "outside"


def refs(data, trace, code, syms):
    names = {pc: r["label"] for pc, r in syms.items()}
    calls, jumps = [], []
    routine = {pc for pc in syms if syms[pc]["kind"] != "block"}
    # Record separate evidence for the instruction, the edge and the body.
    for pc, op in code.items():
        if op.flow in ("branch", "jump") and op.target is not None:
            if op.target in code:
                names.setdefault(op.target, f"loc_{op.target:06X}")
        if op.flow == "call" or (op.flow == "jump" and op.target is None):
            targets = ([op.target] if op.target is not None
                       else sorted(trace.next_pc.get(pc, ())) or [None])
            if pc in switches.SITES:
                targets = sorted(set(switches.targets(data, pc)))
            for dest in targets:
                if dest is not None:
                    if op.flow == "call":
                        routine.add(dest)
                    else:
                        names.setdefault(dest, f"loc_{dest:06X}")
                row = dict(pc=ref.addr(pc), op=op.name, via=op.args or "absolute",
                           target=ref.addr(dest) if dest is not None else "",
                           evidence=relation(pc, trace, code))
                if op.flow == "jump":
                    row["edge"] = ("observed" if dest in trace.next_pc.get(pc, ()) else
                                   "table" if dest is not None else "unresolved")
                (calls if op.flow == "call" else jumps).append(row)
    for pc in routine - syms.keys():
        names[pc] = ("sub_" if pc in code else "ext_") + f"{pc:06X}"
    for row in calls + jumps:
        if row["target"]:
            dest = int(row["target"], 16)
            row.update(label=names[dest], body=relation(dest, trace, code))
        else:
            row.update(label="", body="unresolved")
    return names, routine, calls, jumps


def table_sites(code, trace, segments):
    rows = []
    for pc, op in code.items():
        if not op.name.startswith("tbl"):
            continue
        src, dx = op.args.rsplit(", ", 1)
        absolute = re.fullmatch(r"\$([0-9a-fA-F]+)\.l", src)
        segment = ""
        if absolute:
            address = int(absolute[1], 16)
            segment = next((r["segment"] for r in segments
                            if int(r["start"], 16) <= address <= int(r["end_inclusive"], 16)), "")
        rows.append(dict(pc=ref.addr(pc), op=op.name, source=src, result=dx,
                         fixed_base_segment=segment, evidence=relation(pc, trace, code)))
    return rows


def spans(code, trace):
    # Partition the full file, including the undisassembled space. Only
    # classified structures receive a data type. Unknown never means free.
    parts = [(lo, hi, name, 0) for lo, hi, name in STRUCTURES]
    for pc, op in code.items():
        if parts[-1][1] == pc and parts[-1][2] == "code":
            lo, _, kind, seen = parts.pop()
            parts.append((lo, pc + op.size, kind, seen + (op.size if pc in trace.first else 0)))
        else:
            parts.append((pc, pc + op.size, "code", op.size if pc in trace.first else 0))
    result = []
    def add(a, b, kind, observed):
        result.append(dict(start=ref.addr(a), end_inclusive=ref.addr(b-1),
                           kind=kind, bytes=b-a, observed_code_bytes=observed))
    cursor = 0
    for lo, hi, kind, observed in sorted(parts):
        ref.require(cursor <= lo < hi <= ref.SIZE, "overlap " + hx(lo))
        if cursor < lo:
            add(cursor, lo, "unclassified", 0)
        add(lo, hi, kind, observed)
        cursor = hi
    if cursor < ref.SIZE:
        add(cursor, ref.SIZE, "unclassified", 0)
    return result


NOTES = {
    0x830: "Reload the initial supervisor stack from slot 0",
    0x882: "Check the seven directory spans",
    0x16F6: "Destination pointer comes from the boot table",
    0x1704: "Sixteen QSM words, including reserved offsets",
    0x1B16: "Accumulate the low 16 bits of the word sum",
    0x1B2C: "Directory stride is eight bytes",
    0x20802: "A7 gets the longword stored at the table base",
    0x20848: "A0 gets the address of the vector table",
    0x20866: "Load the startup pointer from the ROM constant",
    0x34524: "Unsigned indices above 15 skip the first dispatch",
    0x346C2: "State 17 is a valid index for the second dispatch",
    0x34A00: "State 16 selects the second table only",
    0x34A70: "Reload the state after processing the first case",
    0x426EA: "First port initialization word",
    0x482EC: "Report previous values before this round's decode",
    0x48492: "Run the decoder when the byte at 0148ED is zero",
    0x4EAA2: "This donor uses a minimum interval of 16 software ticks",
    0x4EAEA: "Item 4 sets bit 4 at B3AD",
    0x56B24: "Publish the outgoing stack",
    0x56B26: "Adopt the incoming stack",
    0x56C00: "Callbacks depend on which stub ran",
    0x5CFB2: "Clear 30 words in the RX record area",
    0x5C44E: "Patterns 0 through 2 go directly to code zero",
    0x5C454: "The first valid longword is at 023774",
    0x5E518: "A0 gets the start from the second segment table",
    0x5E520: "D0 gets a byte count, unlike the inclusive end in the boot table",
    0x5EBE2: "Post the descriptor completion event",
    0x5EC88: "Set SPE to begin the transfer",
    0x61540: "First byte and control field",
    0x61560: "Send the previously held byte",
    0x61BFE: "Already pending items leave the count unchanged",
    0x61C28: "Clamp the byte count on overflow",
    0x627FA: "Negative count can put the current task to sleep",
    0x6313C: "Source word is zero, leaving TE and RE clear",
    0x6343A: "One direct call before the timer interrupts begin",
    0x64612: "Eight ADD.W operations per group",
    0x64628: "Remainder loop",
    0x64DAC: "Last byte with the final control field",
    0x64E6E: "Initial return PC from A1",
    0x64E70: "Initial saved frame pointer",
    0x64E72: "Select the short context restore path",
    0x64E76: "Publish the saved stack at task object +4",
    0x651D6: "The quiet run skips all five checks",
    0x6530A: "First signed row with eight fractional bits retained",
    0x65314: "Blend the two signed rows using the low byte of D1",
    0x65376: "First unsigned word row with eight fractional bits retained",
    0x65380: "Blend the two unsigned rows before rounding to a word",
    0x653D6: "Idle boundary used for the modeled interrupts",
    0x65592: "First unsigned byte row with eight fractional bits retained",
    0x6559C: "Blend the two unsigned rows before rounding to a byte",
}


# Supplement the fixed replay without promoting static transfers to replay edges.
# See disassembly/transfers.csv for bounds and descriptor provenance.
TRANSFER_NOTES = {
    0x39B3C: "static 3..12 at $0232EA",
    0x39C48: "static 1..13 at $023312, descriptor subset 1..4,6,8..10",
    0x3CBD4: "static 0..7 at $02339A",
    0x3CCA8: "static 0..12 at $0233BA, observed slot 10 in quiet replay",
}


def comments(pc, op, names, trace):
    notes = []
    if pc in NOTES:
        notes.append(NOTES[pc])
    if op.target is not None and op.target in names and names[op.target][:4] not in ("sub_", "loc_", "ext_"):
        notes.append(hx(op.target))
    if op.flow in ("call", "jump") and op.target is None:
        dests = sorted(trace.next_pc.get(pc, ()))
        if pc in switches.SITES:
            s = switches.SITES[pc]
            seen = [str(i) for i in s.indices() if trace.selectors[pc, i]]
            notes.append(f"cases {s.low}..{s.high} ({s.basis}) at {hx(s.slot(s.low))}")
            if seen:
                notes.append("seen indices " + ", ".join(seen))
        else:
            if pc in TRANSFER_NOTES:
                notes.append(TRANSFER_NOTES[pc] + " (descriptor-paths.lst)")
            if dests:
                notes.append("seen -> " + " / ".join(names[p] for p in dests))
            elif pc not in TRANSFER_NOTES:
                notes.append("indirect, open")
    if op.name == "movea.l" and op.args.startswith("#$"):
        ptr = int(op.args.split(",")[0][2:], 16)
        if ptr in names:
            notes.append("&" + names[ptr])
        elif ptr >> 16 == 255 and (ptr & 65535) in REGS:
            notes.append("&" + REGS[ptr & 65535])
    for raw, mode in re.findall(r"(?<![#\w-])\$([0-9a-fA-F]{4,8})\.([wl])(?=,|$)", op.args):
        value = int(raw, 16)
        if (mode == "w" or value >> 16 in (255, 65535)) and (value & 65535) in REGS:
            notes.append(REGS[value & 65535])
    return "  ; " + " / ".join(notes) if notes else ""


def listings(code, trace, syms, names, routines):
    """Keep addresses and widths visible. No data dump or instruction byte column."""
    files, where, pages = {}, {}, []
    bank = None
    for pc, op in code.items():
        if pc >> 14 != bank:
            bank = pc >> 14
            key = f"listing/{bank << 14:06X}.lst"
            lines = ["; GM OS 16263425   |   CPU32   |   file PCs   |   big endian",
                     "; R = quiet replay   S = static only   N = instruction length in bytes",
                     "; Only instruction starts in this 16 KiB window are listed.",
                     "; PC   M  N  Instruction"]
            files[key] = lines
            page = dict(file=key, first=hx(pc), last=None, starts=0, observed=0, size=0)
            pages.append(page)
            last = pc
        if pc != last:
            lines += ["", f"; {hx(last)} through {hx(pc-1)} omitted"]
        if pc in names:
            if pc in routines or pc in syms:
                lines.append("")
            if pc in syms:
                lines.append("; " + syms[pc]["meaning"])
            where[pc] = f"{key}#L{len(lines)+1}"
            lines.append(names[pc] + ":")
        args = op.args
        if op.target is not None:
            args += names.get(op.target, hx(op.target))
        mark = "R" if pc in trace.first else "S"
        asm = f"{op.name:<9}{args}".rstrip()
        lines.append(f"{pc:06X} {mark} {op.size:2d}  {asm}" + comments(pc, op, names, trace))
        last = pc + op.size
        page["last"] = hx(pc)
        page["starts"] += 1
        page["observed"] += int(mark == "R")
        page["size"] += op.size
    return {k: "\n".join(v)+"\n" for k, v in files.items()}, where, pages


def index(syms, pages, where, trace, code):
    out = ["# OS 16263425 · listing index", "",
           "Select a symbol to open its definition. Each listing uses file addresses and shows "
           "instruction width in bytes. **R** marks an instruction reached in the 512-round quiet "
           "replay. **S** marks static decoding only. A named interface without a listing has "
           "an established role and no body in this pass.", "",
           "[Method and limits](README.md) · [All entry points](entries.csv) · [Calls](calls.csv) · "
           "[Indexed jumps](switches.md) · [Input path](inputs.md) · "
           "[Grids](grids.csv) · [Checked routines](frames.csv) · [Table instructions](tables.csv) · [Task frames](tasks.csv)", "",
           "## Listings", "", "| Window | First PC | Last PC | Instructions | Reached | Code bytes |",
           "|---|---|---|---:|---:|---:|"]
    for r in pages:
        out.append(f"| [{Path(r['file']).name}]({r['file']}) | `{r['first']}` | `{r['last']}` | "
                   f"{r['starts']:,} | {r['observed']:,} | {r['size']:,} |")
    for area in sorted(set(r["area"] for r in syms.values())):
        out.extend(["", "## " + area, "", "| Address | Name | Evidence | Role |", "|---|---|---|---|"])
        for pc, r in syms.items():
            if r["area"] != area:
                continue
            link = f"[{r['label']}]({where[pc]})" if pc in where else r["label"]
            seen = f"Round {trace.first[pc]}" if pc in trace.first else (
                "Static" if pc in code else "Interface")
            out.append(f"| `{hx(pc)}` | {link} | {seen} | {r['meaning']} |")
    return "\n".join(out)+"\n"


def build(data, trace):
    syms = symbols()
    seeds = [p for p, r in syms.items() if r["kind"] in ("vector", "task", "routine")
             and p not in frames.REVIEWED]
    code, gaps = walk(data, trace, seeds)
    check_flow(trace, code, gaps, syms)
    switches.validate(data, code, trace)
    task_rows = analyze_tasks(data, trace, code, syms)
    segment_rows = segment_checks(data, trace)
    table_rows = table_sites(code, trace, segment_rows)
    names, routines, calls, jumps = refs(data, trace, code, syms)
    outputs, where, pages = listings(code, trace, syms, names, routines)
    frame_rows = frames.frame_rows(data, code, names, where, successors)
    grid_rows = grids.grid_rows(code, trace, names, segment_rows, successors)
    cases = switches.case_rows(data, trace, names, where)
    outputs["switches.md"] = switches.report(data, trace, code, names, where)
    hits = Counter(int(c["target"], 16) for c in calls if c["target"])
    entries = []
    for p in sorted(routines):
        entries.append(dict(pc=ref.addr(p), label=names[p], kind=syms.get(p, {}).get("kind", "call_target"),
                            body=relation(p, trace, code), first_round=trace.first.get(p, ""),
                            call_sites=hits[p], listing=where.get(p, "")))
    partition = spans(code, trace)
    for filename, rows in (("entries", entries), ("calls", calls), ("jumps", jumps),
                           ("cases", cases), ("frames", frame_rows), ("grids", grid_rows),
                           ("input_cases", input_path.exercise(data)),
                           ("input_trace", input_path.quiet_rows(trace)),
                           ("tasks", task_rows), ("segment_checks", segment_rows),
                           ("tables", table_rows), ("spans", partition)):
        outputs[filename + ".csv"] = ref.table(rows)
    outputs["index.md"] = index(syms, pages, where, trace, code)
    total = sum(op.size for op in code.values())
    observed = sum(code[pc].size for pc in trace.first)
    other = sum(r["bytes"] for r in partition if r["kind"] == "unclassified")
    summary = dict(os_id=16263425, donor_sha256=ref.SHA, image_bytes=ref.SIZE, quiet_rounds=ROUNDS,
                   instruction_starts=len(code), observed_starts=len(trace.first),
                   static_only_starts=len(code)-len(trace.first), code_bytes=total,
                   observed_code_bytes=observed, static_only_code_bytes=total-observed,
                   structure_bytes=ref.SIZE-total-other, unclassified_bytes=other,
                   named_symbols=len(syms), symbol_kinds=dict(Counter(s["kind"] for s in syms.values())),
                   entry_points=dict(Counter(row["body"] for row in entries)),
                   call_instructions=sum(op.flow == "call" for op in code.values()),
                   call_edges=len(calls), indirect_jump_sites=len({j["pc"] for j in jumps}),
                   unresolved_indirect_jumps=sum(not j["target"] for j in jumps),
                   grid_sites=len({r["caller"] for r in grid_rows}),
                   grid_executions=sum(r["visits"] for r in grid_rows),
                   checked_frames=len(frame_rows), frame_starts=sum(r["instructions"] for r in frame_rows),
                   switches=len(switches.SITES), switch_slots=len(cases),
                   observed_slots=len(trace.selectors), switch_executions=sum(trace.selectors.values()),
                   switch_edges=sum(int(j["pc"], 16) in switches.SITES for j in jumps),
                   table_sites=len(table_rows), table_executions=trace.tables,
                   tasks=len(task_rows), branches_outside_pass=[ref.addr(p) for p in sorted(gaps)])
    outputs["coverage.json"] = json.dumps(summary, indent=2) + "\n"
    return outputs


def generate(data):
    return build(data, observe(data))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    parser.add_argument("--emit", type=Path, help="emit a comparison into a new directory")
    args = parser.parse_args()
    try:
        files = generate(args.image.read_bytes())
        if args.emit:
            args.emit.mkdir(parents=True, exist_ok=False)
            for file, text in files.items():
                path = args.emit / file
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(text.encode())
        else:
            for file, text in files.items():
                ref.require((ROOT / file).read_text(encoding="utf-8") == text, "stale " + file)
            ref.require({f.name for f in (ROOT / "listing").glob("*.lst")}
                        == {Path(k).name for k in files if k.endswith(".lst")}, "listing set")
        print(files["coverage.json"], end="")
    except (OSError, ImportError, ValueError) as error:
        parser.exit(1, str(error) + "\n")


if __name__ == "__main__":
    main()
