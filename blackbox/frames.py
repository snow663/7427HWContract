"""Reviewed direct-call destinations with a local control-flow graph and one RTS."""
from collections import deque

import reference as ref
import switches

# Entry -> (witness JSR, RTS). These are application routines with a common
# save/restore shape and a complete local walk. No search for prologue bytes.
REVIEWED = {
    0x41510: (0x55CFE, 0x4185A),
    0x41B9C: (0x3796C, 0x41ED6),
    0x4285C: (0x5F014, 0x42B74),
    0x44672: (0x55CF2, 0x4493C),
    0x44C00: (0x37C82, 0x44EBE),
    0x45428: (0x378F0, 0x456D6),
    0x456D8: (0x4DBEC, 0x45980),
    0x47392: (0x2E2BC, 0x47616),
    0x4A6AA: (0x37CD8, 0x4A8D0),
    0x4B354: (0x5F1C0, 0x4B568),
    0x4BDA0: (0x5E4DC, 0x4BFA6),
    0x4C3B2: (0x651DE, 0x4C5B2),
    0x4C7B4: (0x58F3C, 0x4C9B0),
    0x4C9B2: (0x651E4, 0x4CBAC),
    0x4CF9C: (0x2E1AC, 0x4D188),
    0x4D554: (0x651D8, 0x4D732),
    0x4E072: (0x651EA, 0x4E244),
    0x4E246: (0x651F0, 0x4E416),
    0x50BE6: (0x378FE, 0x50D6E),
    0x51812: (0x61CD2, 0x51990),
    0x52836: (0x51AFA, 0x529A0),
    0x52B0C: (0x378E2, 0x52C70),
    0x538A8: (0x3795E, 0x539F8),
    0x54580: (0x378C6, 0x546BE),
    0x54800: (0x2E182, 0x5493E),
    0x54BBE: (0x5C81A, 0x54CFA),
    0x5591A: (0x4AD16, 0x55A46),
    0x55A48: (0x3783A, 0x55B70),
    0x56D4E: (0x484AA, 0x56E62),
    0x577E4: (0x621D6, 0x578EC),
    0x58214: (0x5C974, 0x58312),
    0x58412: (0x37904, 0x5850E),
    0x58AF8: (0x58F4A, 0x58BEC),
    0x5947A: (0x37920, 0x59566),
    0x5B468: (0x656AA, 0x5B52E),
    0x5CD64: (0x5D4BC, 0x5CE0A),
    0x5CEB4: (0x621D0, 0x5CF5A),
    0x5D0A8: (0x656B0, 0x5D14C),
    0x5DD8E: (0x37DC6, 0x5DE22),
    0x5DE24: (0x49884, 0x5DEB8),
    0x5E1A0: (0x37926, 0x5E22E),
    0x5E350: (0x58CA8, 0x5E3DE),
    0x5E8DA: (0x37D9C, 0x5E962),
    0x5FC78: (0x53A9C, 0x5FCEC),
    0x5FDD8: (0x53C4A, 0x5FE4A),
    0x5FEC0: (0x514CE, 0x5FF32),
    0x600FC: (0x465B4, 0x6016C),
    0x605C2: (0x3744E, 0x6062E),
    0x6098E: (0x585E2, 0x609F6),
    0x61070: (0x53A5A, 0x610D2),
    0x615D0: (0x4AD20, 0x6162E),
    0x6283A: (0x515DA, 0x62882),
    0x62D02: (0x57A1E, 0x62D46),
    0x63814: (0x2FDE4, 0x6384C),
    0x63E4A: (0x5A018, 0x63E7E),
    0x6453A: (0x52464, 0x6456A),
    0x64F30: (0x4DEE2, 0x64F56),
    0x64FA8: (0x40DF4, 0x64FCE),
    0x65020: (0x5C1B0, 0x65046),
    0x65610: (0x40DFC, 0x65630),
    0x658D0: (0x58896, 0x658EE),
    0x65E4E: (0x44A5E, 0x65E62),
}
# In these LINK frames a pointer argument is spilled to a local. UNLK
# discards it. The MOVEM or MOVE saves below that local still match exactly.
LOCAL_POINTER = {0x54BBE: "a1", 0x5CD64: "a1", 0x63814: "a0", 0x64F30: "a1"}


def check_frame(code, pcs):
    entry = pcs[0]
    where = ref.addr(entry)
    linked = code[entry].name == "link.w"
    i = 0
    if linked:
        ref.require(code[entry].args.startswith("a6, ") and
                    (code[pcs[-2]].name, code[pcs[-2]].args) == ("unlk", "a6"),
                    "frame register at " + where)
        i += 1
    if entry in LOCAL_POINTER:
        saved = code[pcs[i]]
        ref.require(linked and saved.name == "move.l" and
                    saved.args == LOCAL_POINTER[entry] + ", -(a7)", "local pointer at " + where)
        i += 1
    j = len(pcs) - 2 - int(linked)
    pairs = []
    while code[pcs[i]].name in ("move.l", "movem.l", "move.w") and code[pcs[i]].args.endswith(", -(a7)"):
        push, pop = code[pcs[i]], code[pcs[j]]
        regs = push.args.split(", ")[0]
        ref.require(i < j and push.name == pop.name and pop.args == "(a7)+, " + regs,
                    "register restore at " + where)
        pairs.append(regs)
        i += 1
        j -= 1
    ref.require(linked or pairs, "no verified frame at " + where)
    return linked, " ".join(pairs)


def body(data, code, entry, stop, successors):
    """Explore without following nested calls. Reject holes and unlisted exits."""
    pending, seen = deque([entry]), set()
    while pending:
        pc = pending.popleft()
        if pc in seen:
            continue
        ref.require(entry <= pc <= stop and pc in code, "nonlocal branch " + ref.addr(pc))
        seen.add(pc)
        op = code[pc]
        if op.flow == "exit":
            ref.require(pc == stop and op.name == "rts", "unexpected exit " + ref.addr(pc))
        elif op.flow == "jump" and op.target is None:
            ref.require(pc in switches.SITES, "unresolved jump " + ref.addr(pc))
            pending.extend(switches.targets(data, pc))
        else:
            pending.extend(successors(pc, op))
    pcs = sorted(seen)
    ref.require(pcs[-1] == stop and code[stop].name == "rts"
                and all(a + code[a].size == b for a, b in zip(pcs, pcs[1:])),
                "discontinuous frame " + ref.addr(entry))
    return pcs


def frame_rows(data, code, names, where, successors):
    rows = []
    end = 0
    for entry, (caller, stop) in REVIEWED.items():
        witness = code[caller]
        ref.require(end <= entry and witness.name == "jsr" and witness.size == 6
                    and witness.target == entry, "call witness " + ref.addr(caller))
        pcs = body(data, code, entry, stop, successors)
        linked, registers = check_frame(code, pcs)
        end = stop + code[stop].size
        rows.append(dict(entry=ref.addr(entry), label=names[entry], caller=ref.addr(caller),
                         rts=ref.addr(stop), instructions=len(pcs), bytes=end-entry,
                         frame="LINK" if linked else "MOVEM", local_pointer=LOCAL_POINTER.get(entry, ""),
                         saved=registers, switches=sum(pc in switches.SITES for pc in pcs),
                         listing=where[entry]))
    return rows
