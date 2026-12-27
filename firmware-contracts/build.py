#!/usr/bin/env python3
"""Generate ISA/HAL/ABI contracts from pinned repo sources and a private R6 BIN."""
from __future__ import annotations
import argparse, collections, hashlib, importlib.util, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = Path(__file__).resolve().parent
BASE = "6eb6512afb698684d28f41c567dbe4641e4c9125"
R6_HASH = "0aa7bc219711c84ea04dca9318275425f2e16872bfab1c442df2df173a3bb066"
SOURCE_ISA = "tests/audit/hc11_isa_spec.py"
SOURCE_HAL = "hac31_romsim/romsim/profiles/gm_16197427_31.json"
SOURCE_GRAPH = "semantic-graph/indexes/hardware.json"
SOURCE_VECTOR = "pseudo-source/include/hc11_vector_map.def"
FLAGS = "SXHINZVC"
REG = {"A": 8, "B": 8, "D": 16, "X": 16, "Y": 16, "SP": 16, "PC": 16, "CCR": 8}
PREFIX = {0x18, 0x1a, 0xcd}
BRANCH = {
    "BRA": ("true", ""), "BRN": ("false", ""), "BHI": ("!C && !Z", "CZ"),
    "BLS": ("C || Z","CZ"), "BCC": ("!C","C"), "BCS": ("C","C"),
    "BNE": ("!Z","Z"), "BEQ": ("Z","Z"), "BVC": ("!V","V"), "BVS": ("V","V"),
    "BPL": ("!N","N"), "BMI": ("N","N"), "BGE": ("N == V","NV"),
    "BLT": ("N != V","NV"), "BGT": ("!Z && N == V","NZV"), "BLE": ("Z || N != V","NZV"),
}
MODES = {
    "inh": (0, "none"), "imm8": (1, "u8"), "imm16": (2, "u16be"),
    "dir": (1, "zero_extend(u8)"), "ext": (2, "u16be"),
    "x": (1, "(X + u8) & 65535"), "y": (1, "(Y + u8) & 65535"),
    "rel": (1, "(next_pc + s8) & 65535"),
    "bitdir": (2, "direct,mask8"), "bitx": (2, "X+u8,mask8"), "bity": (2, "Y+u8,mask8"),
    "bitreldir": (3, "direct,mask8,signed_rel8"), "bitrelx": (3, "X+u8,mask8,signed_rel8"),
    "bitrely": (3, "Y+u8,mask8,signed_rel8"),
}
def hx(n): return f"{n:04X}"
def load(path): return json.loads((ROOT/path).read_text())
def dump(path, obj):
    path.parent.mkdir(parents=True, exist_ok=True)
    # Deterministic and human-readable; compact rows for large arrays.
    path.write_text(json.dumps(obj, indent=2, sort_keys=True)+"\n")
def evidence(path): return {"commit": BASE, "path": path}

def manifest():
    spec = importlib.util.spec_from_file_location("manual_isa", ROOT/SOURCE_ISA)
    mod = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = mod
    spec.loader.exec_module(mod)
    return mod

def effects(n,m):
    """Conservative architectural dependencies, excluding instruction fetch.
    D expands to A/B for overlaps. No unspecified effect implies a resource grant.
    """
    r,w,fr,mem,flow,delta,rule = set(),set(),set(),"none","next",0,None
    width = None
    def rw(read="", write=""):
        r.update(read.split()); w.update(write.split())
    if n in BRANCH:
        flow="jump" if n=="BRA" else "branch"; fr.update(BRANCH[n][1]); rule=BRANCH[n][0]
    elif n in {"BRSET","BRCLR","BSET","BCLR"}:
        width=8; mem="read" if n.startswith("BR") else "read_modify_write"
        flow="branch" if n.startswith("BR") else "next"
        rule={"BRSET":"(M & mask) == mask","BRCLR":"(M & mask) == 0","BSET":"M := M | mask","BCLR":"M := M & ~mask"}[n]
    elif n in {"JMP","JSR","BSR"}:
        flow="jump" if n=="JMP" else "call"; rule="PC := target"
        if flow=="call": rw("SP PC","SP"); mem="stack_write"; delta=-2
    elif n in {"RTS","RTI"}:
        flow="return" if n=="RTS" else "interrupt_return"; rw("SP","SP PC")
        mem="stack_read"; delta=2 if n=="RTS" else 9
        if n=="RTI": rw("","A B X Y CCR"); fr.add("X")
        rule="pull return PC" if n=="RTS" else "restore interrupt frame; X mask clear-only"
    elif n in {"SWI","WAI","STOP"}:
        flow={"SWI":"trap","WAI":"wait","STOP":"stop"}[n]
        if n in {"SWI","WAI"}: rw("A B X Y SP PC CCR","SP"); mem="stack_write"; delta=-9
        if n=="SWI": mem="stack_write_vector_read"; rw("","PC")
        if n=="STOP": fr.add("S")
        rule={"SWI":"push interrupt frame; vector FFF6; set I","WAI":"push interrupt frame once; wait; entry fetch adds 2 E clocks","STOP":"stop if S is clear, otherwise continue"}[n]
    elif n=="NOP": rule="no data state change"
    elif n in {"CLC","SEC","CLI","SEI","CLV","SEV"}:
        rule=f"{n[-1]} := {int(n.startswith('SE'))}"
    elif n in {"TAP","TPA","TAB","TBA","TSX","TSY","TXS","TYS","XGDX","XGDY"}:
        a,b={"TAP":("A","CCR"),"TPA":("CCR","A"),"TAB":("A","B"),"TBA":("B","A"),
             "TSX":("SP","X"),"TSY":("SP","Y"),"TXS":("X","SP"),"TYS":("Y","SP"),
             "XGDX":("D","X"),"XGDY":("D","Y")}[n]
        rw(a,b)
        if n.startswith("XG"): rw(b,a); rule=f"swap {a},{b}"
        elif n=="TAP": fr.add("X"); rule="CCR := A; X mask clear-only"
        elif n in {"TSX","TSY"}: rule=f"{b} := SP + 1"
        elif n in {"TXS","TYS"}: rule=f"SP := {a} - 1"; delta=None
        else: rule=f"{b} := {a}"
    elif n in {"ABX","ABY","ABA","SBA","CBA","DAA","MUL","IDIV","FDIV"}:
        if n in {"ABX","ABY"}: rw("B "+n[-1],n[-1]); rule=f"{n[-1]} := {n[-1]} + B"
        elif n in {"ABA","SBA","CBA"}: rw("A B","" if n=="CBA" else "A"); rule={"ABA":"A := A+B","SBA":"A := A-B","CBA":"compare A-B"}[n]
        elif n=="DAA": rw("A","A"); fr.update("HC"); rule="decimal adjust A after packed BCD addition (manual rule)"
        elif n=="MUL": rw("A B","D"); rule="D := unsigned(A) * unsigned(B)"
        else: rw("D X","D X"); rule="unsigned integer divide D/X" if n=="IDIV" else "unsigned fractional divide (D<<16)/X; special cases per manual"
    elif re.fullmatch(r"(?:IN|DE)[SXY]",n):
        reg="SP" if n[-1]=="S" else n[-1]; rw(reg,reg); rule=f"{reg} := {reg} {'+' if n.startswith('IN') else '-'} 1"
        if reg=="SP": delta=1 if n=="INS" else -1
    elif n.startswith(("PSH","PUL")):
        reg=n[-1]; width=REG[reg]; rw("SP "+reg if n.startswith("PSH") else "SP","SP" if n.startswith("PSH") else "SP "+reg)
        mem="stack_write" if n.startswith("PSH") else "stack_read"; delta=(-1 if n.startswith("PSH") else 1)*(width//8)
        rule=f"{'push' if delta<0 else 'pull'} {reg}"
    elif n.startswith(("LD","ST","ADD","ADC","SUB","SBC","CMP","CP","AND","BIT","EOR","ORA")):
        reg={"LDAA":"A","LDAB":"B","STAA":"A","STAB":"B"}.get(n,n[-1])
        reg="SP" if reg=="S" else reg
        width=REG[reg]
        imm=m.startswith("imm")
        op=next(x for x in ("ADD","ADC","SUB","SBC","CMP","CP","AND","BIT","EOR","ORA","LD","ST") if n.startswith(x))
        if op=="LD":
            rw("",reg); mem="none" if imm else "read"; rule=f"{reg} := operand"
            if reg=="SP": delta=None
        elif op=="ST": rw(reg); mem="write"; rule=f"M := {reg}"
        else:
            rw(reg,"" if op in {"CMP","CP","BIT"} else reg)
            mem="none" if imm else "read"
            if op in {"ADC","SBC"}: fr.add("C")
            expr={"ADD":"+ operand","ADC":"+ operand + C","SUB":"- operand","SBC":"- operand - C","CMP":"- operand","CP":"- operand","AND":"& operand","BIT":"& operand","EOR":"^ operand","ORA":"| operand"}[op]
            rule=("test " if op in {"CMP","CP","BIT"} else f"{reg} := ")+reg+" "+expr
    else:
        unary=next((u for u in ("NEG","COM","LSR","ROR","ASR","ASL","ROL","DEC","INC","TST","CLR") if n.startswith(u)),None)
        if unary is None: raise ValueError((n,m))
        reg=n[len(unary):] or None; width=REG[reg] if reg else 8
        if reg:
            rw("" if unary=="CLR" else reg, "" if unary=="TST" else reg)
        else:
            mem="read" if unary=="TST" else "read_modify_write" # conservative bus effect, incl CLR
        if unary in {"ROR","ROL"}: fr.add("C")
        rule=f"{unary.lower()}({reg or 'M'}, width={width})"
    if m.endswith("x") or m=="x": r.add("X")
    if m.endswith("y") or m=="y": r.add("Y")
    # Architectural aliases (not independent registers). PC fetch/advance is implicit.
    def expand(rs):
        if "D" in rs: rs=rs-{"D"}|{"A","B"}
        return sorted(rs)
    return {"reads":expand(r),"writes":expand(w),"ccr_reads":sorted(fr),"memory":mem,
            "width_bits":width,"flow":flow,"stack_delta":delta,"operation":rule}

def flag_rules(name, modified):
    """Manual-derived CCR rules. Expressions name the operation's old operands
    and width-truncated result; special/undefined combinations stay explicit."""
    n=name
    rules={f:"preserve" for f in FLAGS}
    if not modified: return rules
    for f in modified: rules[f]="manual_review_required"
    if n in {"TAP","RTI"}:
        for f in modified: rules[f]="source_CCR."+f
        rules["X"]="old.X & source_CCR.X"
        return rules
    if n in {"CLC","SEC","CLI","SEI","CLV","SEV"}:
        rules[n[-1]]="1" if n.startswith("SE") else "0"
        return rules
    if n=="SWI": rules["I"]="1"; return rules
    if n=="MUL": rules["C"]="bit(result16,7)"; return rules
    if n in {"IDIV","FDIV"}:
        rules.update(Z="quotient == 0",V="0" if n=="IDIV" else "numerator >= denominator",C="denominator == 0")
        return rules
    if n=="DAA":
        rules.update(N="msb(adjusted_A)",Z="adjusted_A == 0",V="undefined",C="manual BCD adjust carry; old C participates")
        return rules
    if "N" in modified: rules["N"]="msb(result)"
    if "Z" in modified: rules["Z"]="result == 0"
    if n.startswith(("ADD","ADC","SUB","SBC","CMP","CP")) or n in {"ABA","SBA","CBA"}:
        subtract=n.startswith(("SUB","SBC","CMP","CP")) or n in {"SBA","CBA"}
        if "H" in modified: rules["H"]="carry out of low nibble"
        if "V" in modified: rules["V"]="signed overflow of operation at operand width"
        if "C" in modified: rules["C"]="unsigned borrow" if subtract else "unsigned carry out"
        return rules
    if n.startswith(("LD","ST","AND","EOR","ORA","BIT")) or n in {"TAB","TBA","BSET","BCLR"}:
        if "V" in modified: rules["V"]="0"
        return rules
    if n.startswith("NEG"): rules.update(C="operand != 0",V="operand == sign_bit")
    elif n.startswith("COM"): rules.update(C="1",V="0")
    elif n.startswith(("CLR","TST")): rules.update(C="0",V="0")
    elif n.startswith("INC") and "V" in modified: rules["V"]="operand == sign_bit-1"
    elif n.startswith("DEC") and "V" in modified: rules["V"]="operand == sign_bit"
    elif n.startswith(("ASL","ROL")): rules.update(C="msb(operand)",V="N xor C")
    elif n.startswith(("LSR","ASR","ROR")): rules.update(C="bit(operand,0)",V="N xor C")
    return rules

def make_isa(mod):
    entries={}
    for s in mod.ISA.values():
        k=s.encoding.hex().upper()
        e=effects(s.mnemonic,s.mode)
        e.update(mnemonic=s.mnemonic,mode=s.mode,length=s.size,E_cycles=s.cycles,
                 ccr_modified=s.modified_ccr,ccr_preserved="".join(f for f in FLAGS if f not in s.modified_ccr),
                 manual_page=s.page,ccr_effects=flag_rules(s.mnemonic,s.modified_ccr))
        entries[k]=e
    return {"schema":"7427.isa.v1","processor":"MC68HC11F1-family normal mode",
            "provenance":[evidence(SOURCE_ISA),evidence("tests/audit/test_hc11_isa.py"),evidence("hac31_romsim/romsim/hc11_core.py")],
            "manual":mod.SOURCE,"register_width_bits":REG,"aliases":{"D":["A","B"]},"ccr_bits":mod.CCR,
            "pc_policy":"All instructions fetch and advance PC; flow field overrides. Fetch cycles/bus reads are not itemized in data effects.",
            "addressing_modes":{k:{"operand_bytes":v[0],"effective_address":v[1]} for k,v in MODES.items()},
            "stack":{"growth":"down","push":"write [SP] then SP--","pull":"SP++ then read [SP]","push16_order":"low then high","pull16_order":"high then low","interrupt_frame_bytes":9},
            "interrupts":{"vector_byte_order":"big-endian","entry_stack":["PC low","PC high","Y low","Y high","X low","X high","A","B","CCR"],"maskable":"I=0","xirq":"X=0; X clear-only by TAP/RTI","wai":"frame pre-stacked; wait duration is unbounded","irq_deferral":"CLI or TAP clearing I defers maskable IRQ through next instruction; RTI does not; XIRQ not deferred","illegal":"vector FFF8; TEST 00 is not legal in normal mode"},
            "semantics_scope":"Encoding/length/nominal cycles/modified CCR are copied from independent manual-derived test data. Register/memory effects and operation descriptions are conservative declarative rules, not a new full execution engine; CCR rule expressions are descriptive and must be evaluated by a reviewed backend; exact bus-cycle ordering is not certified here. CCR modified includes flags with undefined/conditional results. D aliases A/B. Stack delta is local, not whole-routine cost.",
            "entries":entries}

def make_hal():
    profile=load(SOURCE_HAL)
    graph=load(SOURCE_GRAPH)
    regions=[
        (0x0000,0x03ff,"internal_ram","F1 1 KiB, INIT03; occupied by firmware, no automatic grants"),
        (0x0400,0x0dff,"external_general_select","fitted backing/aliases unproven"),
        (0x0e00,0x0fff,"conditional_eeprom_or_external","conditional CONFIG overlay; no writes granted"),
        (0x1000,0x1fff,"external_general_select","fitted backing/aliases unproven"),
        (0x2000,0x2fff,"program_select_unknown","backing unproven"),
        (0x3000,0x305f,"hc11_registers","INIT03 relocated internal register page"),
        (0x3060,0x37ff,"external_io1","CSIO1"),
        (0x3800,0x3fbf,"external_io2","CSIO2"),
        (0x3fc0,0x3fff,"asic_window","within CSIO2"),
        (0x4000,0xffff,"program_image","runtime writes prohibited"),
    ]
    regs={}
    for p in profile["registers"]:
        a=int(p["address"],16)
        # Preserve model role and width as historical, not as physical access grants.
        regs[hx(a)]={"address":hx(a),"model_name":p["name"],"model_width_bits":p.get("width",8),
            "model_access":p["access"],"model_behavior":p["behavior"],"subsystem":p["subsystem"],
            "confidence":p["evidence"],"source":SOURCE_HAL,"authorization":"deny_by_default"}
        if "notes" in p: regs[hx(a)]["model_notes"]=p["notes"]
    for a,g in graph.items():
        if 0x3000<=int(a,16)<0x4000:
            q=regs.setdefault(a,{"address":a,"confidence":"unresolved_identity","authorization":"deny_by_default"})
            q["bmhm_static_evidence"]={**g,"source":SOURCE_GRAPH}
    return {"schema":"7427.hal.v1","target":"GM 16197427 / F1-style decode","provenance":[evidence(p) for p in
        ["pseudo-source/reference/physical_bus_contract.md","docs/analysis/FACTORY_EXTENSION_MEMORY_INTERFACE.md","docs/investigations/REVB_CS_EN_ADDRESS_MAP.md","docs/ASIC_HARDWARE_REGISTER_CONTRACT.md",SOURCE_HAL,SOURCE_GRAPH]],
        "decode_configuration":{"reset_INIT_address":"103D","INIT":"03","relocated_register_base":"3000","CSSTRH":"00","CSCTL":"AC","CSGADR":"00","CSGSIZ":"CB","status":"F1 interpretation of programmed stock configuration; not proof of fitted device wiring"},
        "regions":[{"start":hx(a),"end":hx(b),"kind":k,"restriction":note,"allocation":"unproven; denied"} for a,b,k,note in regions],
        "registers":regs,"default_unknown_register_policy":"deny read/write/reuse until explicitly bound; absent entry is unknown",
        "transaction_policy":{"byte_order":"big","word":"one logical transaction, high then low; register-specific latching unresolved","non_internal_ram_write":"explicit authorization required","rom_write":"reject","bit_ownership":"explicit masks, no all-zero safe default","physical_free_IO":"not established"},
        "source_conflicts":[{"older_source":SOURCE_HAL,"issue":"older simulator ranges classify 0000-01FF as internal RAM and 0200-2FFF as external working RAM","resolution":"physical_bus_contract and F1 selection evidence take precedence; no generic external backing"}]}

def decode(b,isa,pc):
    if not 0x4000<=pc<0xffd6: return None,"outside_program_code_window"
    if b[pc:pc+8]==b"\xff"*8: return None,"erased_fill_candidate"
    k=f"{b[pc]:02X}"
    if b[pc] in PREFIX: k+=f"{b[pc+1]:02X}"
    e=isa["entries"].get(k)
    if not e: return None,"unknown_encoding"
    end=pc+e["length"]
    if end>0xffd6: return None,"overlaps_vector_table"
    ops=b[pc+len(k)//2:end]; m=e["mode"]; n=e["mnemonic"]; addr=None; target=None
    if m in {"dir","bitdir","bitreldir"}: addr=ops[0]
    if m=="ext": addr=int.from_bytes(ops,"big")
    if m in {"rel","bitreldir","bitrelx","bitrely"}: target=(end+int.from_bytes(ops[-1:],"big",signed=True))&65535
    elif e["flow"] in {"jump","call"} and addr is not None: target=addr
    return {"pc":pc,"encoding":k,"end":end,"spec":e,"addr":addr,"target":target,"operand":ops},None

def scan(b,isa,roots,limit=None,follow_calls=True):
    """Overapproximating direct control-flow walk, never follows indirect targets.
    Optional bounds are inclusive start / exclusive end, used for ABI slices.
    """
    todo=collections.deque(sorted(set(roots))); seen={}; occupied={}; blocked={}; unresolved={}
    def add(to,frompc):
        if limit and not limit[0]<=to<limit[1]: return
        if to not in seen and to not in blocked: todo.append(to)
    while todo:
        pc=todo.popleft()
        if pc in seen or pc in blocked: continue
        ins,why=decode(b,isa,pc)
        if not ins: blocked[pc]=why; continue
        if limit and ins["end"]>limit[1]: blocked[pc]="crosses_routine_bound"; continue
        conflicts=[a for a in range(pc,ins["end"]) if a in occupied]
        if conflicts: blocked[pc]="overlapping_instruction_candidate"; continue
        for a in range(pc,ins["end"]): occupied[a]=pc
        seen[pc]=ins
        e=ins["spec"]; flow=e["flow"]; target=ins["target"]; n=e["mnemonic"]
        if flow in {"return","interrupt_return","wait","stop","trap"}:
            if flow in {"wait","stop","trap"}: unresolved[pc]=flow
            # STOP may continue with S set; retain sequential path
            if flow=="stop": add(ins["end"],pc)
            continue
        if flow in {"call","jump","branch"}:
            if target is None: unresolved[pc]="indirect_control_target"
            elif n!="BRN" and (flow!="call" or follow_calls): add(target,pc)
            if flow!="jump": add(ins["end"],pc)
        else: add(ins["end"],pc)
    return seen,blocked,unresolved

def access_inventory(seen):
    fixed={}; indexed=collections.Counter()
    for pc,i in sorted(seen.items()):
        e=i["spec"]; kind=e["memory"]
        if kind not in {"read","write","read_modify_write"}: continue
        if i["addr"] is None:
            indexed[(e["mode"],kind)]+=1; continue
        a=hx(i["addr"]); row=fixed.setdefault(a,{"read_sites":[],"write_sites":[],"widths_bits":set()})
        if "read" in kind: row["read_sites"].append(hx(pc))
        if "write" in kind: row["write_sites"].append(hx(pc))
        row["widths_bits"].add(e["width_bits"])
    for row in fixed.values(): row["widths_bits"]=sorted(row["widths_bits"])
    return fixed,{f"{a}:{k}":v for (a,k),v in sorted(indexed.items())}

def make_abi(b,isa,hal):
    nv=(ROOT/SOURCE_VECTOR).read_text()
    vectors=[]
    for m in re.finditer(r"PCM_HC11_VECTOR\(0x([0-9a-f]+),\s*(\w+),\s*0x([0-9a-f]+),\s*\w+\)",nv):
        a=int(m[1],16); vectors.append({"vector":hx(a),"role":m[2],"r6_target":hx(int.from_bytes(b[a:a+2],"big")),"bmhm_target":m[3].upper()})
    ranges=[
        ("iac.request","B2B2","B30E","normal request, override and external extension",["B2AD"]),
        ("iac.stepper","A576","A60B","target/tracked count and phase shadow",["A387"]),
        ("iac.adapter","429A","42A0","call board sample then tail-jump EAC3",["A38A"]),
        ("hal.board_sample","4152","4183","shadow sample and board writer",["429A"]),
        ("hal.stage_low_shadow","41D4","41E7","write 0800 and invoke board writers",["EACD"]),
        ("hal.stage_phase","4201","420E","write 0802 then board writer",["EAD5"]),
        ("hal.output_writer","43F0","4472","board output, includes gate alternate path",["421B"]),
        ("hal.output_trampoline","421B","421E","tail-jump to shared output writer",["416F","41DF","4207"]),
        ("hal.asic_merge_trampoline","4183","4186","tail-jump to ASIC merge",["416C","41DC"]),
        ("hal.asic_commit_trampoline","428B","428E","tail-jump to ASIC commit",["43E6"]),
        ("iac.alternate_entry","B18B","B19D","alternate request path joins extension test, bypasses normal store",[]),
        ("iac.early_init_slice","B170","B180","initialization fragment, may return early or continue",[]),
        ("hal.asic_control_merge","43D0","43EA","shared ASIC control merge",["4183"]),
        ("hal.asic_control_commit","45E0","4604","shared ASIC word commit",["428B"]),
        ("iac.shadow_commit","EAC3","EAF6","update input shadow, commit phase, literal CLI",["429D"]),
        ("boot.cpu_setup","4000","4043","initialize CPU mapping / reset continuation",["A000"]),
        ("boot.register_setup","4043","40A0","CPU register and chip select initialization",["401D"]),
    ]
    # Caller witnesses only if their direct target matches this entry; other contexts explicitly unknown.
    routines={}
    for ident,start,end,role,callers in ranges:
        a,z=int(start,16),int(end,16)
        seen,blocked,unresolved=scan(b,isa,[a],(a,z),False)
        acc,idx=access_inventory(seen)
        edges=[]
        for pc,i in sorted(seen.items()):
            if i["spec"]["flow"] in {"call","jump","branch"} and (i["target"] is None or not a<=i["target"]<z or i["spec"]["flow"]=="call"):
                edges.append({"site":hx(pc),"kind":i["spec"]["flow"],"target":None if i["target"] is None else hx(i["target"])})
            if i["end"]>=z and i["spec"]["flow"] not in {"jump","return","interrupt_return","wait","trap"}:
                edges.append({"site":hx(pc),"kind":"fallthrough","target":hx(i["end"])})
        # Non-transitive may-clobbers intentionally include stack and CCR writes; no preserve inference over arbitrary calls.
        rs=set(); ws=set(); fr=set(); fw=set()
        for i in seen.values():
            e=i["spec"]; rs.update(e["reads"]); ws.update(e["writes"]); fr.update(e["ccr_reads"]); fw.update(e["ccr_modified"])
        actual_callers=[]
        for c in callers:
            d,_=decode(b,isa,int(c,16))
            if d and d["target"]==a: actual_callers.append(c)
        routines[ident]={"entry":start,"scan_limit_exclusive":end,"role":role,
            "evidence":"R6 rooted bounded direct-flow static scan; local effects only, not proof of execution or calling convention",
            "validated_direct_incoming_sites":actual_callers,"instruction_starts":len(seen),
            "may_read_registers_local":sorted(rs),"may_write_registers_local":sorted(ws),"may_read_ccr_local":sorted(fr),"may_modify_ccr_local":sorted(fw),
            "direct_data_access":acc,"unresolved_indexed_data":idx,"outgoing_edges":edges,
            "blocked":{hx(k):v for k,v in sorted(blocked.items())},"unresolved_control":{hx(k):v for k,v in sorted(unresolved.items())},
            "return_sites":[hx(p) for p,i in sorted(seen.items()) if i["spec"]["flow"] in {"return","interrupt_return"}],
            "abi_admission":"analysis_only; no relocation, clobber, schedulability, or hook grant",
            "stack_upper_bound":None,"interrupt_context":"unverified"}
    roots=[int(v["r6_target"],16) for v in vectors]+[int(r[1],16) for r in ranges]
    seen,blocked,unresolved=scan(b,isa,roots)
    fixed,idx=access_inventory(seen)
    # Cross-reference actual discovered incoming direct targets, including mid-routine joins.
    for ident, r in routines.items():
        a,z=int(r["entry"],16),int(r["scan_limit_exclusive"],16)
        r["incoming_from_rooted_scan"]=[{"site":hx(pc),"target":hx(i["target"]),"kind":i["spec"]["flow"]}
            for pc,i in sorted(seen.items()) if i["target"] is not None and a<=i["target"]<z and not a<=pc<z]
        r["entry_kind"]="internal_fragment" if ident in {"iac.request","iac.alternate_entry","iac.early_init_slice"} else "reset_tail" if ident=="boot.cpu_setup" else "call_or_tail_entry"
    # Keep only fixed locations in hardware region for this global discovery index.
    fixed_hw={a:v for a,v in fixed.items() if 0x3000<=int(a,16)<=0x3fff}
    return {"schema":"7427.abi.v1","implementation_id":"d8_7427_v6_r6","platform":"GM 16197427","family":"$D8",
            "reference":{"name":"D8_7427-v6_r6.bin","sha256":R6_HASH,"size_bytes":len(b),"address_base":"0000","binary_distribution":"not included"},
            "vectors":vectors,"routines":routines,
            "hal_bindings":{a:{"hal_record":a if a in hal["registers"] else None,"state":"observed fixed operand; no physical/reuse grant","access":v} for a,v in fixed_hw.items()},
            "board_binding_notes":{
                "3060":{"role":"R6 input/EST bypass byte","scope":"4158,4404"},
                "3062":{"role":"shared board latch","observed_width_bits":8,"phase_mask":"1C","retained_mask":"40","scope":"440A..4418, normal gate","conflict":"older simulator represents 16-bit model width; no physical width grant"},
                "3064":{"role":"board input byte","scope":"4166"},
                "3067":{"role":"board output byte","scope":"4177"},
                "306F":{"role":"pump command byte","scope":"4424/442F"},
                "3FFC":{"role":"shared ASIC control word","scope":"43D0/45FE"}},
            "allocation_policy":{"rom":"all R6 ranges remain owned or unresolved; FF fill is not free proof","ram":"all addresses remain owned or unresolved","io":"no pin or register is released from static absence","module_hooks":"explicit entry, continuation, clobber, stack, interrupt and timing evidence required before linking"},
            "semantic_state":{
                "iac.base":{"address":"0007","width_bits":8,"unit":"raw count","evidence":"read B2B2"},
                "iac.tracked":{"address":"0008","width_bits":8,"unit":"tracked count, not measured position","evidence":"stepper A576"},
                "iac.target":{"address":"0009","width_bits":8,"unit":"raw request count","evidence":"B2F2/B30B"},
                "iac.phase":{"address":"0006","width_bits":8,"evidence":"A576 stepper"},
                "iac.phase_shadow":{"address":"0070","width_bits":8,"mask":"1C","evidence":"A5FF onward"},
                "iac.phase_board_stage":{"address":"0802","width_bits":8,"mask":"1C","evidence":"EAD5 -> 4201"},
                "iac.alternate_base":{"address":"0120","width_bits":8,"evidence":"B2B8/B2BD/B2C0"},
                "iac.addends":{"addresses":["012C","0121","0123","0125","012B"],"width_bits":8,"evidence":"B2C3..B2D7; individual engineering units not established"},
                "iac.trim_applied":{"address":"012A","width_bits":8,"evidence":"B2E9..B2F2"},
                "iac.override_selector":{"address":"02B5","width_bits":8,"mask":"03","evidence":"B2FF"},
                "iac.override_value":{"address":"02B6","width_bits":8,"evidence":"B308"},
                "iac.override_gate":{"address":"0046","width_bits":8,"mask":"10","evidence":"B2FB"},
                "iac.extension_gate":{"address":"0043","width_bits":8,"mask":"40","evidence":"B2F4"},
            },
            "integration_witnesses":[
                {"site":"A387","target":"A576","kind":"call","followed_by":"A38A -> 429A"},
                {"site":"B2F8","target":"5803","kind":"unresolved_extension","image_prefix_is_ff":b[0x5803:0x580b]==b"\xff"*8,"guard":"0043 & 40 must be clear in isolated reference tests"},
                {"site":"4418","target":"3062","kind":"byte_write","value_rule":"(read8(3062) & 40) | (read8(0802) & 1C) when 4FF0.0=0","owner":"shared, not allocatable"},
                {"site":"45FE","target":"3FFC","kind":"word_write","owner":"shared, not allocatable"},
            ],
            "hooks":[{"id":"iac.normal_store_after","anchor":"B2F2","resume":"B2F4","status":"simulation_only; preserve state and ordered writes"},
                {"id":"iac.final_selection_before_rts","anchor":"B30D","resume":"B30D","status":"simulation_only; observe all paths reaching return"}],
            "global_static_inventory":{"scope":"vector roots plus declared reference entries; direct-flow overapproximation; code/data ambiguity and indirect control unresolved",
                "roots":[hx(x) for x in sorted(set(roots))],"instruction_starts":len(seen),"covered_instruction_bytes":sum(i["spec"]["length"] for i in seen.values()),
                "fixed_hardware_access":fixed_hw,"fixed_data_address_count":len(fixed),"unresolved_indexed_data":idx,
                "blocked_targets":{hx(k):v for k,v in sorted(blocked.items())},"unresolved_control_sites":{hx(k):v for k,v in sorted(unresolved.items())},
                "not_seen_is_not_free":True},
            "scope":"First reference slice: idle request, stepper, board bridge and CPU setup. Rooted global discovery is not a complete call graph. No firmware-wide register/stack liveness or electrical/interrupt scheduling proof. No ROM/RAM or IO reuse authorized."}

def main():
    p=argparse.ArgumentParser(); p.add_argument("--rom",type=Path,required=True); p.add_argument("--out",type=Path,default=OUT)
    a=p.parse_args(); b=a.rom.read_bytes()
    if len(b)!=65536 or hashlib.sha256(b).hexdigest()!=R6_HASH: raise SystemExit("R6 image identity mismatch; refusing to build")
    mod=manifest(); isa=make_isa(mod); hal=make_hal(); abi=make_abi(b,isa,hal)
    for name,obj in [("isa",isa),("hal",hal),("abi/r6",abi)]: dump(a.out/(name+".json"),obj)
    print("ISA:",len(isa["entries"]),"HAL:",len(hal["regions"]),"regions,",len(hal["registers"]),"indexed address records; ABI:",len(abi["routines"]),"reference routines")
    print("R6 global static:",abi["global_static_inventory"]["instruction_starts"],"starts,",len(abi["global_static_inventory"]["fixed_hardware_access"]),"fixed hardware data addresses")
if __name__=="__main__": main()
