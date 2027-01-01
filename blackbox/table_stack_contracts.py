"""Conservative normal-return summaries for direct-RAM-writing and stack-saving leaves."""
from dataclasses import dataclass
from collections import Counter
import hashlib,re
import table_axis_bounds as a
import table_call_contracts as c

def reglist(s):
    out=[]
    for token in s.split('/'):
        if token in c.REGS:out.append(token)
        elif (m:=re.fullmatch(r'([da])([0-7])-\1([0-7])',token)):
            out.extend(m[1]+str(i) for i in range(int(m[2]),int(m[3])+1))
        else:return None
    return tuple(out) if out and len(set(out))==len(out) and 'a7' not in out else None

@dataclass
class StackContract:
    entry:int
    pcs:tuple
    returns:tuple
    preserved:frozenset
    stores:tuple
    stack_bytes:int
    digest:str
    def apply(self,state,data,cond):
        # Keep nonoverlapping direct RAM cells only. Frame locals/return word
        # must be distinct from the admitted direct RAM stores and callee stack.
        vals={}
        for (loc,w),v in state.vals.items():
            kind,x=loc
            if kind=='reg' and x not in self.preserved:continue
            if kind=='frame' and 'a6' not in self.preserved:continue
            if kind=='mem' and any(x<addr+size and addr<x+w//8 for addr,size in self.stores):continue
            vals[loc,w]=v
        return a.State(vals)
    def receipt(self,count):
        return dict(entry=a.HEX(self.entry),instructions=len(self.pcs),direct_call_sites=count,
          return_pcs=';'.join(map(a.HEX,self.returns)),preserved=';'.join(sorted(self.preserved)),
          not_preserved_or_untracked=';'.join(sorted(c.REGS-self.preserved)),stack_bytes=self.stack_bytes,
          direct_ram_writes=';'.join(f'{a.HEX(x)}:{w}' for x,w in self.stores),
          instruction_pcs=';'.join(map(a.HEX,self.pcs)),instruction_bytes_sha256=self.digest,
          scope='Normal acyclic leaf return; exact matched long saves/restores; direct RAM stores only; ordinary nonaliased stack')

def inspect(scan,entry,limit=240):
    # First prove complete finite control graph; then propagate original-value
    # provenance across explicit stack save/restore and register modifications.
    colors={};effects={};returns=set();stores=set()
    def visit(pc):
        if colors.get(pc)==1:return False
        if colors.get(pc)==2:return True
        if len(colors)>=limit or pc not in scan.code:return False
        colors[pc]=1
        op=scan.code[pc];n=op.name.split('.')[0];args=a.split_args(op.args);effect=('none',())
        if op.flow=='exit':
            if n!='rts':return False
            returns.add(pc)
        elif op.flow=='branch':
            if n not in c.BRANCH or op.target is None:return False
        elif op.flow=='jump':
            if n!='bra' or op.target is None:return False
        elif op.flow=='next':
            if op.name in ('move.l','movem.l') and len(args)==2 and (args[1]=='-(a7)' or args[0]=='(a7)+'):
                push=args[1]=='-(a7)'
                regs=reglist(args[0] if push else args[1])
                if not regs or (n=='move' and len(regs)!=1):return False
                effect=('push' if push else 'pop',regs)
            else:
                if re.search(r'\(a[0-7]\)\+|-\(a[0-7]\)|\bsp\b|\ba7\b|\bpc\b|\bsr\b|\bccr\b',op.args):return False
                if n in c.DEST:
                    if not args:return False
                    dest=args[-1]
                    if dest in c.REGS:effect=('write',(dest,))
                    elif n in ('mulu','muls','divu','divs') and op.name.endswith('.l') and re.fullmatch(r'd[0-7]:d[0-7]',dest):
                        effect=('write',tuple(dest.split(':')))
                    else:
                        kind,addr=a.operand(dest)
                        width=a.WIDTH.get(op.name[-1],0)//8
                        if n in ('bset','bclr','bchg'):width=1
                        # No indirect writes, hardware, flash or stack region.
                        if kind!='mem' or width not in (1,2,4) or not 0xff9800<=addr<=0xffd800-width:return False
                        stores.add((addr,width))
                elif n not in c.READ_ONLY or n=='cmpm':return False
        else:return False
        effects[pc]=effect
        if not all(visit(q) for q in a.atlas.successors(pc,op)):return False
        colors[pc]=2;return True
    if not visit(entry) or not returns:return None
    todo=[(entry,frozenset(c.REGS-{'a7'}),())];seen=set();preserved=set(c.REGS-{'a7'});maxstack=0
    while todo:
        pc,pristine,stack=todo.pop()
        key=(pc,pristine,stack)
        if key in seen:continue
        seen.add(key)
        if len(seen)>12000:return None
        action,regs=effects[pc]
        if action=='push':
            stack=stack+((regs,pristine.intersection(regs)),)
            maxstack=max(maxstack,sum(len(rs)*4 for rs,_ in stack))
        elif action=='pop':
            if not stack or stack[-1][0]!=regs:return None
            pristine=(pristine-set(regs))|stack[-1][1];stack=stack[:-1]
        elif action=='write':pristine=pristine-set(regs)
        if pc in returns:
            if stack:return None
            preserved.intersection_update(pristine)
        else:
            todo.extend((q,frozenset(pristine),stack) for q in a.atlas.successors(pc,scan.code[pc]))
    if not stores and not maxstack:return None
    pcs=tuple(sorted(colors))
    return StackContract(entry,pcs,tuple(sorted(returns)),frozenset(preserved),tuple(sorted(stores)),maxstack,
           hashlib.sha256(b''.join(scan.data[p:p+scan.code[p].size] for p in pcs)).hexdigest())

def derive(scan):
    counts=Counter(op.target for op in scan.code.values() if op.flow=='call' and op.target is not None)
    contracts={}
    for entry in sorted(counts):
        if entry in scan.call_summaries:continue
        con=inspect(scan,entry)
        if con:contracts[entry]=con
    return contracts,[v.receipt(counts[p]) for p,v in contracts.items()]
