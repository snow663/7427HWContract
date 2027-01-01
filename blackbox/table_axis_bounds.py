"""Conservative local CFG interval analysis of original-ROM table coordinates.

This is not a whole-program verifier. External entries and bounded backward
slice cuts start with arbitrary state. Calls and unsupported instructions
invalidate state. Shared-axis producer contracts are a separate conditional
pass. No inferred table allocation or modified ROM.
"""
import argparse
from collections import defaultdict, deque, Counter
import csv
from dataclasses import dataclass
import gzip
import hashlib
import json
from pathlib import Path
import re

import disassemble as atlas
import execution_coverage as cov
from table_inventory import HEX, rows, signed

ROOT=Path(__file__).resolve().parent
MASK={8:255,16:65535,32:4294967295}
WIDTH={'b':8,'w':16,'l':32}
# Existing reviewed producer contracts. The value is only available in the
# conditional pass; no assertion about arbitrary aliasing, uninitialized RAM,
# other masks, or independently called tests.
SHARED={
  0xa1ca:(3840,0x25708,'RPM min(3840,RPM_word/8)','spark_control.md'),
  0xa1ce:(3328,0x2571c,'RPM min(3328,A1CA)','spark_control.md'),
  0xa1cc:(3584,0x25758,'RPM clamp(A1CA-256,0,3584)','spark_control.md'),
  0xa1b2:(4608,0x2578c,'MAP clamp(MAP_word/4-768,0,4608)','spark_control.md'),
  0xa18c:(4080,0x366e6,'Starting ECT byte times 16','spark_control.md'),
  0x9a3a:(4080,0x36706,'Operational ECT byte times 16','spark_control.md'),
  0x9a3c:(4096,0x36758,'Nonlinear operational ECT index','spark_control.md'),
  0x993a:(4096,0x2ded0,'RPM min(4096,RPM_word/8)','idle_transient.md'),
  0x995a:(2816,0x5dcac,'Piecewise vehicle-speed index','idle_transient.md'),
  0x992a:(4608,0x5df78,'ECT: x*16 up to 176, otherwise min(4608,x*32-2816)','idle_state.md'),
  0x9956:(4080,0x5df90,'Filtered TFT byte times 16','idle_state.md'),
  0x9940:(3072,0x5dfc2,'IAT min(3072,IAT_byte*16)','idle_state.md'),
  0x9c84:(2048,0x3fd52,'MAP (clamp(MAP_word,4096,20480)-4096)/8','transient_fuel.md'),
  0x9c68:(4096,0x64f02,'ECT byte times 16, 255 maps to 4096','transient_fuel.md'),
}
AUTO_SHARED={} # populated only from checked direct-word-store summaries

@dataclass(frozen=True)
class V:
    lo:int
    hi:int
    deps:frozenset=frozenset()
    def withdeps(self,d):return V(self.lo,self.hi,self.deps|d)

def top(w,deps=frozenset()):return V(0,MASK[w],deps)
def exact(x,w,deps=frozenset()):return V(x&MASK[w],x&MASK[w],deps)
def narrow(v,w):
    m=MASK[w]
    if v.lo//(m+1)==v.hi//(m+1):return V(v.lo&m,v.hi&m,v.deps)
    return top(w,v.deps)
def mod(lo,hi,w,deps):
    if lo//(MASK[w]+1)==hi//(MASK[w]+1):return V(lo&MASK[w],hi&MASK[w],deps)
    return top(w,deps)
def hull(a,b):return V(min(a.lo,b.lo),max(a.hi,b.hi),a.deps|b.deps)
def si(v,w):
    sign=1<<(w-1)
    if v.hi<sign:return v.lo,v.hi
    if v.lo>=sign:return v.lo-(sign*2),v.hi-sign*2
    return -sign,sign-1
def signed_range(lo,hi,w,deps):
    if lo>=0 or hi<0:return mod(lo,hi,w,deps)
    return top(w,deps)
def split_args(s):
    return re.split(r',\s*(?![^()]*\))',s) if s else []

# Locations use register name or memory address class. 68k absolute short is
# sign extended. Frame locals are big-endian and only tracked until an opaque
# operation/call or unknown pointer write.
def operand(s):
    if re.fullmatch(r'[da][0-7]',s):return ('reg',s)
    if (m:=re.fullmatch(r'#\$([0-9a-fA-F]+)',s)):return ('imm',int(m[1],16))
    if (m:=re.fullmatch(r'#(-?\d+)',s)):return ('imm',int(m[1]))
    if (m:=re.fullmatch(r'\$([0-9a-fA-F]+)\.([wl])',s)):
        a=int(m[1],16)
        if m[2]=='w':a=signed(a,16)&0xffffff
        else:a&=0xffffff
        return ('mem',a)
    if (m:=re.fullmatch(r'(-?)\$([0-9a-fA-F]+)\(a6\)',s)):
        return ('frame',int(m[2],16)*(-1 if m[1] else 1))
    if (m:=re.fullmatch(r'(-?\d+)\(a6\)',s)):
        return ('frame',int(m[1]))
    if s=='(a6)':return ('frame',0)
    return ('unknown',s)

@dataclass
class State:
    vals:dict
    cmp:tuple|None=None
    # assumptions are conditional invariants at reads, not global proven RAM.
    def copy(self):return State(dict(self.vals),self.cmp)

def get(s,k,w,data,conditioned):
    kind,a=k
    if kind=='imm':return exact(a,w)
    if kind=='reg':
        if (k,w) in s.vals:return s.vals[k,w]
        for n in (16,32):
            if n>w and (k,n) in s.vals:return narrow(s.vals[k,n],w)
        return top(w)
    if kind=='mem' and 0<=a<=len(data)-w//8:
        return exact(int.from_bytes(data[a:a+w//8],'big'),w)
    if (k,w) in s.vals:return s.vals[k,w]
    if kind=='mem':
        dep=frozenset([f'ram:{a:06x}'])
        if conditioned and w==16 and 0xff0000<=a<=0xffffff and ((a&65535) in SHARED or (a&65535) in AUTO_SHARED):
            maxval=SHARED[a&65535][0] if (a&65535) in SHARED else AUTO_SHARED[a&65535]['max']
            return V(0,maxval,dep|{f'assume:{a&65535:04x}'})
        return top(w,dep)
    return top(w)

def setval(s,k,w,v,data,cond,refine=False):
    kind,a=k
    if kind=='reg':
        if a=='a6' and not refine:
            for key in list(s.vals):
                if key[0][0]=='frame':del s.vals[key]
        old={n:get(s,k,n,data,cond) for n in (8,16,32)}
        for n in (8,16,32):
            if n<=w:r=narrow(v,n)
            else:
                r=V((old[n].lo>>w<<w)+v.lo,(old[n].hi>>w<<w)+v.hi,v.deps|old[n].deps)
                if refine: # comparison does not change upper bits
                    r=V(max(r.lo,old[n].lo),min(r.hi,old[n].hi),r.deps)
                    if r.lo>r.hi:r=old[n]
            if r==top(n):s.vals.pop((k,n),None)
            else:s.vals[k,n]=r
        return
    if kind in ('mem','frame'):
        if not refine:
            for kk,ww in list(s.vals):
                if kk[0]==kind and kk[1]<a+w//8 and a<kk[1]+ww//8:del s.vals[kk,ww]
        s.vals[k,w]=v
        return
    # Unknown destination could alias RAM/frame or involve address register
    # updates. Invalidate everything instead of silently preserving a bound.
    s.vals.clear()

def restrict(s,k,w,v,data,cond):
    if k[0] not in ('reg','mem','frame') or (k[0]=='mem' and k[1]<len(data)):return
    setval(s,k,w,v,data,cond,True)

def join(a,b,data,cond,widen=False):
    out={}
    for k,w in a.vals.keys()|b.vals.keys():
        x=get(a,k,w,data,cond);y=get(b,k,w,data,cond);v=hull(x,y)
        if widen and (v.lo<x.lo or v.hi>x.hi):v=top(w,v.deps)
        if v!=top(w):out[k,w]=v
    return State(out,a.cmp if a.cmp==b.cmp else None)

def compare_branch(state,name,taken,data,cond):
    if state.cmp is None:return state.copy()
    k,l,w,typ=state.cmp
    # k is destination/value, l is source; CMP computes k-l. A TST/MOVE
    # clears C/V, but only signed/zero predicates are modeled here.
    op={'bcc':'ge','bhs':'ge','bcs':'lt','blo':'lt','bhi':'gt','bls':'le',
        'bge':'ge','blt':'lt','bgt':'gt','ble':'le','beq':'eq','bne':'ne',
        'bpl':'ge','bmi':'lt'}.get(name)
    if not op:return state.copy()
    signed_cmp=name in ('bge','blt','bgt','ble','bpl','bmi')
    if typ=='test' and name in ('bcc','bhs','bcs','blo'):return state.copy() if taken==(name in ('bcc','bhs')) else None
    if typ=='test' and name in ('bhi','bls'): # C=0, Z condition
        op='ne' if name=='bhi' else 'eq'
    if name in ('bpl','bmi') and typ!='test':return state.copy()
    if not taken:op={'ge':'lt','lt':'ge','gt':'le','le':'gt','eq':'ne','ne':'eq'}[op]
    a,b=get(state,k,w,data,cond),get(state,l,w,data,cond)
    al,ah=si(a,w) if signed_cmp else (a.lo,a.hi)
    bl,bh=si(b,w) if signed_cmp else (b.lo,b.hi)
    if op=='ge':al=max(al,bl);bh=min(bh,ah)
    elif op=='gt':al=max(al,bl+1);bh=min(bh,ah-1)
    elif op=='le':ah=min(ah,bh);bl=max(bl,al)
    elif op=='lt':ah=min(ah,bh-1);bl=max(bl,al+1)
    elif op=='eq':al=bl=max(al,bl);ah=bh=min(ah,bh)
    elif op=='ne':
        if al==ah==bl==bh:return None
        if bl==bh:
            if al==bl:al+=1
            elif ah==bh:ah-=1
        if al==ah:
            if bl==al:bl+=1
            elif bh==ah:bh-=1
    if al>ah or bl>bh:return None
    out=state.copy()
    for loc,v,lo,hi,d in ((k,a,al,ah,b.deps),(l,b,bl,bh,a.deps)):
        if signed_cmp:new=signed_range(lo,hi,w,v.deps|d)
        else:new=V(lo,hi,v.deps|d)
        # Intersect projected interval with original; signed wrap may widen.
        new=V(max(new.lo,v.lo),min(new.hi,v.hi),new.deps)
        if new.lo>new.hi:return None
        restrict(out,loc,w,new,data,cond)
    return out

def transfer(s,o,data,cond):
    out=s.copy()
    out.cmp=None
    n=o.name.split('.')[0]
    w=WIDTH.get(o.name.split('.')[-1])
    args=list(map(operand,split_args(o.args)))
    if n not in ('move','movea') and re.search(r'\(a[0-7]\)\+|-\(a[0-7]\)',o.args):return State({})
    if o.flow=='call':return State({})
    if n in ('nop','bra'):return s.copy()
    if n.startswith('tbl'):
        # Memory TBL modifies only destination and condition flags; output
        # width is b/w/l, but unrounded operations write a longword.
        if args and args[-1][0]=='reg':
            result_width=32 if n.endswith('n') else w
            setval(out,args[-1],result_width,top(result_width),data,cond)
            return out
        return State({})
    if n in ('cmp','cmpi','cmpa') and len(args)==2 and w:
        # CMPA.W sign extends and compares long, not the low word.
        if n=='cmpa':return out
        out.cmp=(args[1],args[0],w,'compare')
        return out
    if n=='tst' and len(args)==1 and w:
        out.cmp=(args[0],('imm',0),w,'test')
        return out
    if n in ('btst','bset','bclr','bchg'):
        if n=='btst':return out
        # Memory BSET etc operate on a byte, register forms long. Refuse to
        # track bit modifications without exact semantics.
        if args:
            w=32 if args[-1][0]=='reg' else 8
            setval(out,args[-1],w,top(w),data,cond);return out
        return State({})
    if n in ('link','unlk','movem','pea','rte','stop','reset','trap'):
        return State({})
    if n in ('move','moveq','movea','clr','lea') and args:
        dest=args[-1]
        if n=='clr' and w:v=exact(0,w)
        elif n=='moveq':
            w=32;v=exact(signed(args[0][1]&255,8),32) if args[0][0]=='imm' else top(32)
        elif n=='lea':
            w=32;v=exact(args[0][1],32) if args[0][0]=='mem' and args[0][1]<len(data) else top(32)
        elif n=='movea':
            src=get(s,args[0],w,data,cond)
            if w==16:
                lo,hi=si(src,16);v=signed_range(lo,hi,32,src.deps)
            else:v=src
            w=32
        elif w and len(args)==2:v=get(s,args[0],w,data,cond)
        else:return State({})
        setval(out,dest,w,v,data,cond)
        if n in ('move','movea') and args[0][0]=='reg' and dest[0]=='reg':
            # Preserve independently tracked low subregisters on copies.
            # A wide interval cannot express a narrow low-word range across
            # multiple possible high words.
            for sub in (8,16):
                if sub<w:
                    out.vals[dest,sub]=get(s,args[0],sub,data,cond)
        # Addressing with explicit post-inc/pre-dec might also change a reg.
        # Invalidate pointer regs; data registers unaffected.
        for a in re.findall(r'\((a[0-7])\)\+|-\((a[0-7])\)',o.args):
            setval(out,('reg',a[0] or a[1]),32,top(32),data,cond)
        if n in ('move','moveq','clr') and dest[0] in ('reg','mem','frame') and not (dest[0]=='reg' and dest[1].startswith('a')):
            out.cmp=(dest,('imm',0),w,'test')
        return out
    if not args or not w:return State({})
    dest=args[-1]
    a=get(s,dest,w,data,cond)
    b=get(s,args[0],w,data,cond) if len(args)>1 else exact(0,w)
    d=a.deps|b.deps
    if n in ('and','andi','or','ori','eor','eori'):
        if b.lo==b.hi:
            c=b.lo
            if n.startswith('and'):
                if c==MASK[w]:v=a.withdeps(d)
                elif c in (255,65535) and c<MASK[w] and dest[0]=='reg':
                    vv=get(s,dest,8 if c==255 else 16,data,cond);v=V(vv.lo,vv.hi,vv.deps|d)
                else:v=V(0,min(c,a.hi),d)
            elif a.lo==a.hi:v=exact((a.lo|c) if n.startswith('or') else (a.lo^c),w,d)
            else:v=top(w,d)
        else:v=top(w,d)
    elif n in ('add','addi','addq','sub','subi','subq'):
        if dest[0]=='reg' and dest[1].startswith('a'):return State({})
        lo,hi=(a.lo+b.lo,a.hi+b.hi) if n.startswith('add') else (a.lo-b.hi,a.hi-b.lo)
        v=mod(lo,hi,w,d)
    elif n in ('lsl','asl','lsr','asr') and b.lo==b.hi:
        sh=b.lo
        if sh>63:v=top(w,d)
        elif n in ('lsl','asl'):v=mod(a.lo<<sh,a.hi<<sh,w,d)
        elif n=='lsr':v=V(a.lo>>sh,a.hi>>sh,d)
        else:
            lo,hi=si(a,w);v=signed_range(lo>>sh,hi>>sh,w,d)
    elif n=='mulu' and w==16:
        v=V(a.lo*b.lo,a.hi*b.hi,d);w=32
    elif n=='mulu' and w==32:v=mod(a.lo*b.lo,a.hi*b.hi,w,d)
    elif n=='divu' and w==16:
        dividend=get(s,dest,32,data,cond)
        if b.lo>0 and dividend.hi//b.lo<=65535:
            # Backend quotient in low word, remainder in high word.
            quotient=V(dividend.lo//b.hi,dividend.hi//b.lo,dividend.deps|b.deps)
            setval(out,dest,32,top(32),data,cond)
            setval(out,dest,16,quotient,data,cond)
            return out
        w=32;v=top(32,d|dividend.deps)
    elif n in ('neg','not'):
        v=mod(-a.hi,-a.lo,w,d) if n=='neg' else V(MASK[w]-a.hi,MASK[w]-a.lo,d)
    elif n=='ext':
        sw=8 if w==16 else 16
        aa=get(s,dest,sw,data,cond);lo,hi=si(aa,sw)
        v=signed_range(lo,hi,w,aa.deps)
    elif n in ('addx','subx','muls','divs','rol','ror','roxl','roxr','swap'):
        # Whole result width uncertain for multiply/divide/swap.
        if n in ('muls','divs','swap'):w=32
        v=top(w,d)
    elif n.startswith('s') and n in ('scc','scs','seq','sne','sge','sgt','sle','slt','spl','smi','shi','sls','sf','st','svc','svs'):
        v=top(w,d)
    else:return State({})
    setval(out,dest,w,v,data,cond)
    return out

class Scan:
    def __init__(self,data):
        self.data=data
        self.call_summaries={}
        self.code={}
        eng=atlas.decoder()
        for r in csv.DictReader(gzip.open(ROOT/'execution_pc_map.csv.gz','rt')):
            p=int(r['pc'],16);o=atlas.decode(eng,data,p);assert o and o.size==int(r['width'])
            self.code[p]=o
        self.pred=defaultdict(set)
        self.succ=defaultdict(set)
        self.roots=set()
        for p,o in self.code.items():
            for q in atlas.successors(p,o):
                if q in self.code:self.pred[q].add(p);self.succ[p].add(q)
            if o.flow=='call' and o.target in self.code:self.roots.add(o.target)
        # All reviewed indirect targets and vector/task/entry roots are
        # arbitrary initial state, not assumed to share their caller state.
        for r in rows(ROOT/'disassembly/transfer-edges.csv'):
            if r['target'] and int(r['target'],16) in self.code:self.roots.add(int(r['target'],16))
        # Known direct branch targets are NOT entries; old entries CSV
        # includes branch targets. Use only named actual entry/interface.
        for r in rows(ROOT/'disassembly/entries.csv'):
            if r['kind'] in ('vector','task','routine','interface','call_target'):
                self.roots.add(int(r['pc'],16))
        profile=json.loads((ROOT/'disassembly/16263425.json').read_text())
        for r in profile['entries']:self.roots.add(int(r['at'].replace('$',''),16))
        self.stats=Counter()

    def analyze(self,target,cond=False,limit=260,depth=110):
        # Restrict backwards to local predecessors, stopping at call boundaries.
        region={target};q=deque([(target,0)])
        while q and len(region)<limit:
            p,n=q.popleft()
            if n>=depth:continue
            for x in sorted(self.pred[p]):
                if x not in region and len(region)<limit:
                    region.add(x)
                    if self.code[x].flow!='call' or self.code[x].target in self.call_summaries:q.append((x,n+1))
        states={};visits=Counter();work=deque()
        roots={p for p in region if p in self.roots or not self.pred[p] or self.pred[p]-region or (p!=target and self.code[p].flow=='call' and self.code[p].target not in self.call_summaries)}
        if not roots:roots={target} # closed SCC without external entry: fail closed
        for p in sorted(roots):states[p]=State({});work.append(p)
        steps=0
        while work:
            p=work.popleft()
            steps+=1
            if steps>6000:return State({}),region,roots,'budget'
            s=states[p];o=self.code[p]
            for dest in sorted(self.succ[p]&region):
                if o.flow=='branch' and o.name.split('.')[0].startswith('b'):
                    new=(s.copy() if o.target==p+o.size else compare_branch(s,o.name.split('.')[0],dest==o.target,self.data,cond))
                elif o.flow=='branch':new=State({}) # DBcc conservatively havoc
                elif o.flow=='call' and o.target in self.call_summaries:
                    new=self.call_summaries[o.target].apply(s,self.data,cond)
                else:new=transfer(s,o,self.data,cond)
                if new is None:continue
                if dest in states:
                    new=join(states[dest],new,self.data,cond,visits[dest]>8)
                    if new==states[dest]:continue
                states[dest]=new;visits[dest]+=1;work.append(dest)
        return states.get(target,State({})),region,roots,'ok' if target in states else 'no_path'

def direct_writer_contracts(scan,candidates):
    """Bound ordinary direct word stores, not memory ownership/alias proof."""
    read_only={'cmp','cmpi','cmpa','cmpm','tst','btst','lea','pea','movea','mulu','muls','divu','divs'}
    last_writer={'move','clr','add','addi','addq','sub','subi','subq','and','andi','or','ori','eor','eori',
        'bset','bclr','bchg','neg','not','negx','addx','subx','asl','asr','lsl','lsr','rol','ror','roxl','roxr',
        'scc','scs','seq','sne','sge','sgt','sle','slt','spl','smi','shi','sls','sf','st','svc','svs','tas','movem','nbcd'}
    writes=defaultdict(list)
    for pc,o in scan.code.items():
        n=o.name.split('.')[0];w=WIDTH.get(o.name.split('.')[-1],0)
        if n in read_only or n.startswith('tbl') or o.flow!='next':continue
        args=list(map(operand,split_args(o.args)))
        if not args:continue
        for k in (args[-1:] if n in last_writer else args):
            if k[0]!='mem' or not 0xff0000<=k[1]<=0xffffff:continue
            span=64 if n=='movem' else 1 if n in ('bset','bclr','bchg','tas','nbcd') else w//8 or 4
            for a in range(max(0xff0000,k[1]-1),min(0x1000000,k[1]+span)):
                if a in candidates:writes[a].append((pc,k[1],span,n))
    result=[]
    for a in sorted(candidates):
        ls=writes[a]
        if not ls:continue
        detailed=[]
        for p,d,sz,n in ls:
            if d!=a or sz!=2 or n not in ('move','clr'):
                detailed.append((p,65535,'overlap_or_non_simple_store'));continue
            state,_,_,status=scan.analyze(p)
            o=scan.code[p]
            v=get(state,operand(split_args(o.args)[0]),16,scan.data,False) if n=='move' else exact(0,16)
            detailed.append((p,v.hi,status))
        upper=max(x[1] for x in detailed)
        if upper<65535:
            result.append(dict(ram=HEX(a),max=upper,direct_writer_count=len(detailed),
              writers=';'.join(HEX(p)+':'+str(v) for p,v,_ in detailed),
              scope='Conditional on listed direct word stores, no alias/interrupt/initialization proof'))
    return result

def report(data,scan=None):
    AUTO_SHARED.clear()
    scan=scan if scan is not None else Scan(data)
    assert scan.data == data
    targets=[]
    for r in rows(ROOT/'table_instruction_sites.csv'):
        if r['kind'] in ('rom_curve','rom_indexed_curve'):
            targets.append(('curve',int(r['pc'],16),r['encoded_base'],r['result'],int(r['width']),0))
    grid_by_pc=defaultdict(list)
    for r in rows(ROOT/'table_grid_origins.csv'):grid_by_pc[int(r['caller'],16)].append(r)
    for p,rs in grid_by_pc.items():
        # Every grid call has fixed element width; stride is accepted only
        # when all local rows agree (else unknown).
        widths={int(r['width']) for r in rs}
        strides={int(r['stride']) for r in rs if r['stride']}
        assert len(widths)==1
        stride=next(iter(strides)) if len(strides)==1 and all(r['stride'] for r in rs) else 0
        targets.append(('grid',p,';'.join(sorted({r['base'] for r in rs if r['base']})),'d0,d1',next(iter(widths)),stride))
    observed=defaultdict(list)
    for r in rows(ROOT/'table_access_footprints.csv'):
        if r['kind'] in ('curve','grid'):observed[r['kind'],int(r['pc'],16)].append(r)
    result=[]
    for kind,p,base,regs,w,stride in sorted(targets,key=lambda x:x[1]):
        independent,region,roots,status=scan.analyze(p)
        conditional,_,_,cs=scan.analyze(p,True)
        for axis,reg in zip(('x','y'),regs.split(',')):
            q=get(independent,('reg',reg),16,data,False);c=get(conditional,('reg',reg),16,data,True)
            vals=[int(r['max_'+axis]) for r in observed[kind,p] if r['max_'+axis]!='']
            obs=max(vals) if vals else None
            mins=[int(r['min_'+axis]) for r in observed[kind,p] if r['min_'+axis]!='']
            obsmin=min(mins) if mins else None
            chosen=q;category='local_bound' if q.hi<65535 else 'unbounded'
            if c.hi<q.hi and any(x.startswith('assume:') for x in c.deps):chosen=c;category='conditional_shared_bound'
            if obs is not None and (obs>chosen.hi or obsmin<chosen.lo):category='replay_conflict'
            # ceil(max/256)+1 nonzero contribution knots; actual TBL fetch
            # upper is floor(max/256)+2, even at an exact endpoint.
            knots=(chosen.hi+255)//256+1 if category in ('local_bound','conditional_shared_bound') else ''
            fetch=(chosen.hi//256)+2 if knots!='' else ''
            result.append(dict(pc=HEX(p),kind=kind,base=base,axis=axis,register=reg,element_width=w,stride=stride or '',
                category=category,local_min=q.lo,local_max=q.hi,conditional_min=c.lo,conditional_max=c.hi,
                axis_min=chosen.lo,axis_max=chosen.hi,needed_knots_upper=knots,pair_fetch_knots_upper=fetch,
                observed_min=obsmin if obsmin is not None else '',observed_max=obs if obs is not None else '',observed_tight=int(obs==chosen.hi) if obs is not None and knots!='' else '',
                input_sources=';'.join(sorted(x for x in chosen.deps if x.startswith('ram:'))),
                shared_assumptions=';'.join(sorted(x.split(':')[1] for x in chosen.deps if x.startswith('assume:'))),
                slice_nodes=len(region),slice_root_count=len(roots),analysis_status=status+'/'+cs))
    unresolved_sources={int(x.split(':')[1],16) for r in result if r['category']=='unbounded'
                        for x in r['input_sources'].split(';') if x}
    candidate_sources={a for a in unresolved_sources if 0xff9800<=a<0xffd800 and (a&65535) not in SHARED}
    autos=direct_writer_contracts(scan,candidate_sources)
    AUTO_SHARED.update({int(r['ram'],16)&65535:r for r in autos})
    rejected=0
    for r in result:
        if r['category']!='unbounded':continue
        p=int(r['pc'],16);reg=r['register']
        state,_,_,_=scan.analyze(p,True)
        v=get(state,('reg',reg),16,data,True)
        aa={x.split(':')[1] for x in v.deps if x.startswith('assume:')}
        if v.hi>=65535 or not any(int(x,16) in AUTO_SHARED for x in aa):continue
        if r['observed_max']!='' and (int(r['observed_max'])>v.hi or int(r['observed_min'])<v.lo):
            rejected+=1;continue
        r.update(category='conditional_direct_writer_bound',conditional_min=v.lo,conditional_max=v.hi,
            axis_min=v.lo,axis_max=v.hi,needed_knots_upper=(v.hi+255)//256+1,pair_fetch_knots_upper=v.hi//256+2,
            observed_tight=int(r['observed_max']==v.hi) if r['observed_max']!='' else '',
            input_sources=';'.join(sorted(x for x in v.deps if x.startswith('ram:'))),
            shared_assumptions=';'.join(sorted(aa)))
    # Cross-check source producer at its store PC independently of consumer.
    producers=[]
    for a,(bound,p,role,source) in SHARED.items():
        o=scan.code[p];dest=operand(split_args(o.args)[-1]);assert dest==('mem',0xff0000+a),(p,o,dest)
        s,region,roots,status=scan.analyze(p)
        v=get(s,operand(split_args(o.args)[0]),16,data,False)
        producers.append(dict(ram=HEX(0xff0000+a),writer_pc=HEX(p),reviewed_max=bound,local_interval_min=v.lo,
            local_interval_max=v.hi,local_bound_consistent=int(v.hi<=bound),role=role,source=source,
            scope='Conditional after reviewed producer; no alias or scheduling completeness claim'))
    summary=dict(rom_sha256=cov.SHA,rooted_instructions=len(scan.code),curve_call_sites=sum(t[0]=='curve' for t in targets),
        grid_call_sites=sum(t[0]=='grid' for t in targets),coordinate_views=len(result),
        categories=dict(Counter(r['category'] for r in result)),
        auto_direct_writer_contracts=len(autos),auto_conditioned_replay_conflicts=rejected,
        shared_producer_contracts=len(producers),shared_producer_local_bounds_confirmed=sum(r['local_bound_consistent'] for r in producers),
        scoped='Conservative local CFG bounds and separate reviewed producer-conditioned bounds. Upper knot budgets are not allocated dimensions or exact attainable extrema.')
    return summary,result,producers,autos

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('rom',type=Path);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();s,r,ps,autos=report(cov.donor(a.rom));a.out.mkdir(parents=True,exist_ok=True)
    for name,rs in [('table_axis_bounds.csv',r),('table_axis_producers.csv',ps),('table_axis_direct_writers.csv',autos)]:
        with (a.out/name).open('w',newline='') as f:
            w=csv.DictWriter(f,fieldnames=list(rs[0]),lineterminator='\n');w.writeheader();w.writerows(rs)
    (a.out/'table_axis_bounds.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s,indent=2))
if __name__=='__main__':main()
