"""Normal-return, read-only leaf call contracts for exact CPU32 donor.

No calling-convention assumptions. Only finite, complete, acyclic paths ending
in RTS; only whitelisted instructions with explicit register destinations and
no address autoupdate, stack mutation, memory writes, nested calls, or opaque
effects. Ordinary stack, fixed ROM and stable memory assumptions still apply.
"""
from dataclasses import dataclass
from collections import Counter
import hashlib
import re
import table_axis_bounds as a

REGS=frozenset(f'{r}{i}' for r in 'da' for i in range(8))
READ_ONLY={'cmp','cmpi','cmpa','cmpm','tst','btst','nop'}
# Explicit final destination is the sole modified register for these forms.
# Multi-destination, status/control-register, or unknown forms fail closed.
DEST={'move','movea','moveq','lea','clr','addi','add','addq','adda','subi','sub','subq','suba',
      'and','andi','or','ori','eor','eori','lsl','lsr','asr','asl','rol','ror','roxl','roxr',
      'mulu','muls','divu','divs','ext','extb','neg','negx','not','swap','bset','bclr','bchg',
      'addx','subx','scc','scs','seq','sne','sge','sgt','sle','slt','spl','smi','shi','sls',
      'sf','st','svc','svs','tblu','tblun','tbls','tblsn'}
BRANCH={'bcc','bhs','bcs','blo','bhi','bls','bge','blt','bgt','ble','beq','bne','bpl','bmi','bvc','bvs'}

@dataclass
class Contract:
    entry:int
    pcs:tuple
    returns:tuple
    preserved:frozenset
    bounded:dict
    digest:str

    def apply(self,state,data,cond):
        # A normal read-only call can retain register and ordinary frame/RAM
        # facts. The architectural push for JSR is outside allocated frame
        # locals under the existing ordinary-stack assumption. CCR is lost.
        vals={k:v for k,v in state.vals.items() if (k[0][0]!='reg' or k[0][1] in self.preserved)
              and (k[0][0]!='frame' or 'a6' in self.preserved)}
        vals.update({(('reg',reg),width):v for (reg,width),v in self.bounded.items()})
        return a.State(vals)

    def receipt(self,call_count):
        return dict(entry=a.HEX(self.entry),instructions=len(self.pcs),direct_call_sites=call_count,
                    return_pcs=';'.join(map(a.HEX,self.returns)),preserved=';'.join(sorted(self.preserved)),
                    clobbered=';'.join(sorted(REGS-self.preserved)),
                    return_bounds=';'.join(f'{r}:{w}:{v.lo}:{v.hi}' for (r,w),v in sorted(self.bounded.items())),
                    instruction_pcs=';'.join(map(a.HEX,self.pcs)),instruction_bytes_sha256=self.digest,
                    scope='Complete acyclic read-only leaf CFG; normal RTS; ordinary stack; no exceptions/interrupt ownership proof')

def inspect(scan,entry,limit=120):
    colors={};written=set();returns=set()
    # Use decoder successors, not the filtered rooted graph: any missing
    # target rejects the contract rather than dropping a possible path.
    def visit(pc):
        if colors.get(pc)==1:return False
        if colors.get(pc)==2:return True
        if len(colors)>=limit or pc not in scan.code:return False
        colors[pc]=1
        op=scan.code[pc];n=op.name.split('.')[0];args=a.split_args(op.args)
        if re.search(r'\(a[0-7]\)\+|-\(a[0-7]\)|\bsp\b|\bpc\b|\bsr\b|\bccr\b',op.args):
            # PC-relative reads could be admitted, but reject ambiguity.
            return False
        if op.flow=='exit':
            if n!='rts':return False
            returns.add(pc)
        elif op.flow=='branch':
            if n not in BRANCH or op.target is None:return False
        elif op.flow=='jump':
            if n!='bra' or op.target is None:return False
        elif op.flow=='next':
            if n in DEST:
                if not args or args[-1] not in REGS or args[-1]=='a7':return False
                # Extended MUL/DIV paired destinations cannot appear as a
                # single register; redundant safety for decoder variants.
                if n in ('mulu','muls','divu','divs') and op.name.endswith('.l'):return False
                written.add(args[-1])
            elif n not in READ_ONLY:return False
            # CMPM has implicit increment even if decoder spelling varies.
            if n=='cmpm':return False
        else:return False
        if not all(visit(q) for q in a.atlas.successors(pc,op)):return False
        colors[pc]=2
        return True
    if not visit(entry) or not returns:return None
    pcs=tuple(sorted(colors));rets=tuple(sorted(returns))
    # Compute independent result intervals at each RTS via the existing
    # arbitrary-entry analysis, without summaries or shared producer facts.
    # A conservative join neutralizes any absent bound on another exit.
    bounded={}
    for reg in sorted(written):
        for width in (8,16,32):
            vs=[a.get(s,('reg',reg),width,scan.data,False) for s in return_states(scan,rets)]
            v=vs[0]
            for vv in vs[1:]:v=a.hull(v,vv)
            if (v.lo,v.hi)!=(0,a.MASK[width]):bounded[reg,width]=v
    return Contract(entry,pcs,rets,REGS-written-{'a7'},bounded,
                    hashlib.sha256(b''.join(scan.data[p:p+scan.code[p].size] for p in pcs)).hexdigest())

# One analyze per return, rather than per register. Local per-scan memo.
def return_states(scan,rets):
    if not hasattr(scan,'_return_states'):scan._return_states={}
    for pc in rets:
        if pc not in scan._return_states:scan._return_states[pc]=scan.analyze(pc)[0]
        yield scan._return_states[pc]

def derive(scan):
    assert not scan.call_summaries
    counts=Counter(op.target for op in scan.code.values() if op.flow=='call' and op.target is not None)
    contracts={}
    for entry in sorted(counts):
        c=inspect(scan,entry)
        if c is not None:contracts[entry]=c
    return contracts,[c.receipt(counts[p]) for p,c in contracts.items()]
