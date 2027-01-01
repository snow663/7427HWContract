"""Opt-in path-split CFG solver; old opaque/read-only snapshots remain reproducible."""
from collections import defaultdict,deque
import re
import table_axis_bounds as a
import table_call_contracts as c
from table_stack_contracts import reglist

def reg_havoc(s,r,data,cond):
    a.setval(s,('reg',r),32,a.top(32),data,cond)

def divide(s,op,data,cond):
    n,w=op.name.split('.');w=a.WIDTH[w];args=a.split_args(op.args)
    dest=a.operand(args[-1])
    if dest[0]!='reg' or not dest[1].startswith('d'):
        if re.fullmatch(r'd[0-7]:d[0-7]',args[-1]):
            out=s.copy();out.cmp=None
            for r in args[-1].split(':'):reg_havoc(out,r,data,cond)
            return [out]
        return [a.State({})]
    x=a.get(s,dest,32,data,cond);y=a.get(s,a.operand(args[0]),w,data,cond)
    deps=x.deps|y.deps
    if n=='divu':
        if y.lo==0:return [a.transfer(s,op,data,cond)]
        lo,hi=x.lo//y.hi,x.hi//y.lo
        minq,maxq=0,a.MASK[w]
    else:
        xl,xh=a.si(x,32);yl,yh=a.si(y,w)
        if yl<=0<=yh:return [a.transfer(s,op,data,cond)]
        def trunc(z,d):return (-1 if (z<0)!=(d<0) else 1)*(abs(z)//abs(d))
        corners=[trunc(z,d) for z in (xl,xh) for d in (yl,yh)]
        lo,hi=min(corners),max(corners);minq,maxq=-(1<<(w-1)),(1<<(w-1))-1
    out=[]
    if lo<minq or hi>maxq:
        # On quotient overflow the destination is unchanged. Do not use its
        # flags for anything except the architecturally defined V bit.
        q=s.copy();q.cmp=('overflow',True);out.append(q)
    if max(lo,minq)<=min(hi,maxq):
        q=s.copy();q.cmp=('overflow',False)
        v=a.signed_range(max(lo,minq),min(hi,maxq),w,deps) if n=='divs' else a.V(max(lo,minq),min(hi,maxq),deps)
        reg_havoc(q,dest[1],data,cond)
        a.setval(q,dest,w,v,data,cond);out.append(q)
    return out or [a.State({})]

def transfer(s,o,data,cond):
    n=o.name.split('.')[0];w=a.WIDTH.get(o.name.split('.')[-1]);args=a.split_args(o.args)
    if re.search(r'\(a[0-7]\)\+|-\(a[0-7]\)',o.args):
        # Ordinary stack save does not change values of source registers.
        if o.name in ('move.l','movem.l') and len(args)==2 and args[1]=='-(a7)' and reglist(args[0]):
            q=s.copy();q.cmp=None;reg_havoc(q,'a7',data,cond);return [q]
        if o.name in ('move.l','movem.l') and len(args)==2 and args[0]=='(a7)+' and (rs:=reglist(args[1])):
            q=s.copy();q.cmp=None
            for r in (*rs,'a7'):reg_havoc(q,r,data,cond)
            return [q]
        return [a.transfer(s,o,data,cond)]
    if n in ('divs','divu') and w in (16,32) and len(args)==2:
        return divide(s,o,data,cond)
    if n in ('mulu','muls') and w==32 and args and re.fullmatch(r'd[0-7]:d[0-7]',args[-1]):
        q=s.copy();q.cmp=None
        for r in args[-1].split(':'):reg_havoc(q,r,data,cond)
        return [q]
    if n in ('add','addi','addq','sub','subi','subq') and w and len(args)==2 and re.fullmatch(r'd[0-7]',args[1]):
        d=a.operand(args[1]);v=a.get(s,d,w,data,cond);b=a.get(s,a.operand(args[0]),w,data,cond);m=a.MASK[w]+1
        isadd=n.startswith('add')
        lo,hi=(v.lo+b.lo,v.hi+b.hi) if isadd else (v.lo-b.hi,v.hi-b.lo)
        out=[]
        # Separate carry/borrow paths. The operation spans at most two
        # modulus periods with two unsigned width-sized inputs.
        for k in range(lo//m,hi//m+1):
            q=s.copy();q.cmp=('carry',k!=0)
            a.setval(q,d,w,a.V(max(lo,k*m)-k*m,min(hi,(k+1)*m-1)-k*m,v.deps|b.deps),data,cond)
            out.append(q)
        return out
    # An explicit indirect effective-address store can invalidate memory,
    # without clobbering unrelated CPU registers (no address autoupdate).
    if n in c.DEST and args and a.operand(args[-1])[0]=='unknown' and re.fullmatch(r'(?:-?\$[0-9a-f]+(?:\.[wl])?)?\(a[0-7](?:,[da][0-7](?:\.[wl])?(?: \* [1248])?)?\)',args[-1]):
        return [a.State({k:v for k,v in s.vals.items() if k[0][0]=='reg'})]
    q=a.transfer(s,o,data,cond)
    if n in ('lsl','asl','lsr','asr') and w and args and a.operand(args[-1])[0]=='reg':
        q.cmp=('negative',a.operand(args[-1]),w)
    return [q]

def branch(s,name,taken,data,cond):
    if not s.cmp:return [s.copy()]
    mark=s.cmp[0]
    if mark in ('carry','overflow'):
        names=('bcc','bhs','bcs','blo') if mark=='carry' else ('bvc','bvs')
        if name not in names:return [s.copy()]
        expect=s.cmp[1]==(name in ('bcs','blo','bvs'))
        return [s.copy()] if expect==taken else []
    if mark=='negative':
        if name not in ('bmi','bpl'):return [s.copy()]
        s=s.copy();s.cmp=(s.cmp[1],('imm',0),s.cmp[2],'test')
    k,l,w,typ=s.cmp
    # Split both signed operands at the sign discontinuity before applying
    # existing comparison projection. No signed wrap interval is collapsed
    # into its unsigned hull until the path-budget join.
    states=[s]
    if name in ('bge','blt','bgt','ble','bmi','bpl'):
        for loc in (k,l):
            nexts=[]
            for state in states:
                v=a.get(state,loc,w,data,cond);mid=1<<(w-1)
                if v.lo<mid<=v.hi and (loc[0]=='reg' or loc[0]=='frame' or loc[0]=='mem' and loc[1]>=len(data)):
                    for lo,hi in ((v.lo,mid-1),(mid,v.hi)):
                        q=state.copy();a.restrict(q,loc,w,a.V(lo,hi,v.deps),data,cond);nexts.append(q)
                else:nexts.append(state)
            states=nexts
    return [q for state in states if (q:=a.compare_branch(state,name,taken,data,cond)) is not None]

class Scan(a.Scan):
    def analyze(self,target,cond=False,limit=650,depth=250,paths=12):
        region={target};q=deque([(target,0)])
        while q and len(region)<limit:
            p,n=q.popleft()
            if n>=depth:continue
            for x in sorted(self.pred[p]):
                if x not in region and len(region)<limit:
                    region.add(x)
                    if self.code[x].flow!='call' or self.code[x].target in self.call_summaries:q.append((x,n+1))
        roots={p for p in region if p in self.roots or not self.pred[p] or self.pred[p]-region or (p!=target and self.code[p].flow=='call' and self.code[p].target not in self.call_summaries)}
        if not roots:roots={target}
        states=defaultdict(list);merged=set();merges=defaultdict(int);work=deque()
        def add(p,s):
            ls=states[p]
            if s in ls:return
            if p in merged or len(ls)>=paths:
                # Replace all variants by a union. After repeated expansions
                # widen conservatively to terminate loops.
                v=s
                for old in ls:v=a.join(old,v,self.data,cond,merges[p]>6)
                if len(ls)==1 and ls[0]==v:return
                states[p]=[v];merged.add(p);merges[p]+=1;work.append((p,v))
            else:ls.append(s);work.append((p,s))
        for root in sorted(roots):add(root,a.State({}))
        steps=0
        while work:
            p,s=work.popleft()
            if s not in states[p]:continue
            steps+=1
            if steps>22000:return a.State({}),region,roots,'budget'
            o=self.code[p]
            for dest in sorted(self.succ[p]&region):
                if o.flow=='branch' and o.name.split('.')[0].startswith('b'):
                    new=[s.copy()] if o.target==p+o.size else branch(s,o.name.split('.')[0],dest==o.target,self.data,cond)
                elif o.flow=='branch':new=[a.State({})]
                elif o.flow=='call' and o.target in self.call_summaries:new=[self.call_summaries[o.target].apply(s,self.data,cond)]
                elif o.name in ('divu.l','divs.l') and re.fullmatch(r'd[0-7]',a.split_args(o.args)[-1]) and int.from_bytes(self.data[p+2:p+4],'big')&0x400:
                    # Reject a potential 64-bit dividend encoded with identical registers.
                    q=s.copy();q.cmp=None;reg_havoc(q,a.split_args(o.args)[-1],self.data,cond);new=[q]
                else:new=transfer(s,o,self.data,cond)
                for n in new:add(dest,n)
        ls=states[target]
        if not ls:return a.State({}),region,roots,'no_path'
        v=ls[0]
        for s in ls[1:]:v=a.join(v,s,self.data,cond)
        return v,region,roots,'ok'
