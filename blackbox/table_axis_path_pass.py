"""Third table-axis pass: path-sensitive arithmetic, stack contracts, inductive RAM bounds."""
import argparse
from collections import Counter,deque
import json
from pathlib import Path
import re
import table_axis_bounds as a
import table_axis_shapes as sh
import table_axis_path_solver as ps
import table_call_contracts as c
import table_stack_contracts as sc
import execution_coverage as cov

def direct_writes(scan,addr):
    # Same direct overlapping store screen as the preceding writer pass.
    read_only={'cmp','cmpi','cmpa','cmpm','tst','btst','lea','pea','movea','mulu','muls','divu','divs'}
    last_writer=c.DEST|{'tas','movem','nbcd'}
    result=[]
    for p,o in scan.code.items():
        n=o.name.split('.')[0]
        if n in read_only or n.startswith('tbl') or o.flow!='next':continue
        args=list(map(a.operand,a.split_args(o.args)))
        for k in args[-1:] if n in last_writer else args:
            if k[0]!='mem':continue
            width=64 if n=='movem' else 1 if n in ('bset','bclr','bchg','tas','nbcd') else a.WIDTH.get(o.name[-1],32)//8
            if k[1]<addr+2 and addr<k[1]+width:result.append((p,k[1],width,n))
    return sorted(result)

def word(data,p):return int.from_bytes(data[p:p+2],'big')

def inductive(scan,direct):
    data=scan.data;rs=[]
    def expect_writers(addr,pcs):
        actual=direct_writes(scan,addr)
        assert actual==[(p,addr,2,'move') for p in pcs],actual
    def verify(pc,name,args):
        op=scan.code[pc];assert (op.name,op.args)==(name,args),(pc,op)
    # BARO: trace both MAP producers, the fallback grid, direct copies,
    # and all four predecessors of the pressure interpolation.
    expect_writers(0xffa984,[0x38c96,0x38c9c])
    expect_writers(0xff9ca0,[0x38ce4,0x38cec,0x5e65a,0x5e662])
    expect_writers(0xffbe86,[0x38d5a,0x38d80,0x4c5c2])
    # Reviewed 9 x 4 fallback grid envelope is confirmed by fresh local
    # intervals; nonzero-weight samples are the 36 original word cells.
    xstate,_,_,ok=scan.analyze(0x38c90,depth=24,paths=20);assert ok=='ok'
    assert a.get(xstate,('reg','d0'),16,data,False).hi<=2048
    assert a.get(xstate,('reg','d1'),16,data,False).hi<=768
    verify(0x38c5e,'lea.l','$86ec.l, a0')
    verify(0x38c8e,'moveq','#$12, d2')
    assert scan.code[0x38c90].target==0x6536c
    assert scan.pred[0x38c90]=={0x38c8e}
    proof=last_def(scan,0x38c90,'a0');assert proof and proof[0]==(0x38c5e,0x86ec),proof
    verify(0x38c96,'move.w','d0, $a984.w')
    verify(0x38c9c,'move.w','$8506.l, $a984.w')
    fallback=max(word(data,0x8506),*(word(data,q) for q in range(0x86ec,0x8734,2)))
    fast=next(r['max'] for r in direct if r['ram']=='0xFFA96A')
    mapmax=max(fast,fallback);assert mapmax<=0x5400
    for pc,source in [(0x38ce4,'$a984.w'),(0x38cec,'$a96a.w'),(0x5e65a,'$a984.w'),(0x5e662,'$a96a.w')]:verify(pc,'move.w',source+', $9ca0.w')
    rs.append(dict(ram='0xFFA984',max=fallback,group='pressure-fallback',direct_writer_count=2,writers='0x038C96;0x038C9C',basis='Unsigned rounded convex grid 86EC, X <= 2048 Y <= 768, stride 18; max of 36 nonzero-weight cells and ROM8506 constant',scope='Conditional after listed producers; no alias/initialization proof'))
    rs.append(dict(ram='0xFF9CA0',max=mapmax,group='pressure-selection',direct_writer_count=4,writers='0x038CE4;0x038CEC;0x05E65A;0x05E662',basis='Copies either A96A direct writer upper or A984 original fallback grid upper',scope='Conditional on both producer bounds and initializer/alias ownership'))
    for pc,n,args in [(0x38d2c,'move.w','$9ca0.w, d0'),(0x38d30,'move.w','$be86.w, d7'),
       (0x38d34,'cmp.w','d7, d0'),(0x38d36,'bhi.b',''),
       (0x38d46,'move.w','d7, -$4(a6)'),(0x38d4a,'move.w','d0, -$2(a6)'),
       (0x38d4e,'move.w','$850a.l, d0'),(0x38d54,'tblu.w','-4(a6), d0'),
       (0x38d5a,'move.w','d0, $be86.w'),(0x38d80,'move.w','$8506.l, $be86.w'),
       (0x4c5c2,'move.w','$8508.l, $be86.w'),
       (0x38e7e,'cmpi.w','#$5400, d0'),(0x38e82,'bls.w',''),
       (0x38e86,'move.w','#$5400, d0'),(0x38e8a,'bra.w','')]:verify(pc,n,args)
    for p,q in [(0x38d30,0x38d2c),(0x38d34,0x38d30),(0x38d36,0x38d34),(0x38d38,0x38d36),
                (0x38d3e,0x38d38),(0x38d40,0x38d3e),(0x38d44,0x38d40),
                (0x38d4a,0x38d46),(0x38d4e,0x38d4a),(0x38d54,0x38d4e),(0x38d5a,0x38d54),
                (0x38e82,0x38e7e),(0x38e86,0x38e82),(0x38e8a,0x38e86)]:
        assert scan.pred[p]=={q} and p not in scan.roots,(p,scan.pred[p])
    assert scan.pred[0x38d46]=={0x38d36,0x38d44,0x38e82,0x38e8a}
    assert all(scan.code[p].target==0x38d46 for p in (0x38d36,0x38e82,0x38e8a))
    assert word(data,0x850a)<256
    proof=last_def(scan,0x38d46,'d7')
    assert proof and proof[0]==(0x38d30,0xffbe86),proof
    bound=max(mapmax,0x5400,word(data,0x8506),word(data,0x8508))
    rs.append(dict(ram='0xFFBE86',max=bound,group='barometric-estimate',direct_writer_count=3,
      writers='0x038D5A;0x038D80;0x04C5C2',basis='Unsigned rounded blend of previous estimate (D7 sole reaching definition) and either bounded MAP or adjusted candidate capped at 5400; fraction ROM850A < 256; fallback ROM8506/8508',
      scope='Inductive only: initial BE86 <= bound, conditional MAP producer bounds; ordinary nonaliased stack, listed direct writes only; no startup/interrupt/alias proof'))
    # Two mutually copying temperature words. Conditional induction assumes
    # both initially in range; independent byte scaling and literal writers
    # preserve that range. Never claim this proves power-on initialization.
    expect_writers(0xffa30c,[0x2cc8e,0x2ccda,0x2ccfa,0x2cd02])
    expect_writers(0xffa38a,[0x2cc9e,0x2cd42])
    bound=max(255*128,word(data,0xf142));assert bound<32768
    for addr in (0xa30c,0xa38a):a.AUTO_SHARED[addr]={'max':bound}
    for pc,addr in [(0x2cc8e,0xa30c),(0x2ccda,0xa30c),(0x2ccfa,0xa30c),(0x2cd02,0xa30c),(0x2cc9e,0xa38a),(0x2cd42,0xa38a)]:
        o=scan.code[pc];source=a.operand(a.split_args(o.args)[0])
        vals=[]
        for depth in (12,24,48,110,250):
            st,_,_,ok=scan.analyze(pc,True,depth=depth,paths=20)
            if ok=='ok':vals.append(a.get(st,source,16,data,True).hi)
        assert vals and min(vals)<=bound,(hex(pc),vals)
    for addr,writers in [(0xa30c,'0x02CC8E;0x02CCDA;0x02CCFA;0x02CD02'),(0xa38a,'0x02CC9E;0x02CD42')]:
        rs.append(dict(ram=a.HEX(0xff0000|addr),max=bound,group='paired-temperature-words',direct_writer_count=len(writers.split(';')),
          writers=writers,basis='ROM F142 default; 9C9C byte scaled by 128; mutual copies preserve same bound; original writer path intervals verified',scope='Joint induction: both initial words <= bound, listed direct writes only; no startup/interrupt/alias proof'))
    return rs

def last_def(scan,target,reg):
    """Structural backward proof of sole word-load reaching the consumer."""
    done=set();active=set();defs=set()
    def visit(pc):
        if pc in active:return False
        if pc in done:return True
        active.add(pc)
        op=scan.code[pc];n=op.name.split('.')[0];args=a.split_args(op.args)
        if op.name in ('movea.w','move.w','lea.l') and len(args)==2 and args[1]==reg:
            k=a.operand(args[0])
            if k[0]!='mem':return False
            defs.add((pc,k[1]))
        else:
            if pc in scan.roots or not scan.pred[pc]:return False
            if op.flow=='call':
                if op.target not in scan.call_summaries or reg not in scan.call_summaries[op.target].preserved:return False
            elif op.flow in ('branch','jump'):
                if n not in c.BRANCH|{'bra'}:return False
            elif op.flow=='next':
                if re.search(r'\(a[0-7]\)\+|-\(a[0-7]\)|\bsr\b|\bccr\b',op.args):return False
                if n in c.DEST:
                    if not args or reg==args[-1] or reg in args[-1].split(':'):return False
                elif n not in c.READ_ONLY or n=='cmpm':return False
            else:return False
            if not all(visit(q) for q in scan.pred[pc]):return False
        active.remove(pc);done.add(pc);return True
    if target in scan.roots or not scan.pred[target] or not all(visit(p) for p in scan.pred[target]) or len(defs)!=1:return None
    return next(iter(defs)),tuple(sorted(done))

def run(data):
    base=a.Scan(data);base.call_summaries,_=c.derive(base)
    new,contracts=sc.derive(base)
    scan=ps.Scan(data);scan.call_summaries={**base.call_summaries,**new}
    a.AUTO_SHARED.clear()
    for r in a.rows(a.ROOT/'table_axis_call_direct_writers.csv'):a.AUTO_SHARED[int(r['ram'],16)&65535]=dict(r,max=int(r['max']))
    # Direct AFE0 store interval is checked independently of any shared input.
    direct=a.direct_writer_contracts(scan,{0xffafe0,0xffa96a})
    for r in direct:a.AUTO_SHARED[int(r['ram'],16)&65535]=r
    groups=inductive(scan,direct)
    for r in groups:a.AUTO_SHARED[int(r['ram'],16)&65535]=r
    previous=a.rows(a.ROOT/'table_axis_call_bounds.csv');changes=[];result=[];structural=[];cache={};conflicts=set()
    targets={int(r['pc'],16) for r in previous if r['category']=='unbounded' or (r['kind']=='grid' and r['axis']=='x' and r['stride'] and int(r['needed_knots_upper'] or 0)>int(r['stride'])//int(r['element_width']))}
    for old in previous:
        p=int(old['pc'],16);chosen=old;receipt=None;reg=('reg',old['register'])
        def candidate(v,category,method,depth,region,roots,extra=''):
            nonlocal chosen,receipt
            if v.hi>=65535 or v.lo<int(old['axis_min']) or v.hi>=int(old['axis_max']):return
            if old['observed_max'] and (int(old['observed_min'])<v.lo or int(old['observed_max'])>v.hi):
                conflicts.add((old['pc'],old['axis'],v.lo,v.hi));return
            if v.hi>int(chosen['axis_max']) or (v.hi==int(chosen['axis_max']) and chosen['category']=='local_bound'):return
            chosen=dict(old,category=category,axis_min=str(v.lo),axis_max=str(v.hi),needed_knots_upper=str(sh.knot(v.hi)),
                        pair_fetch_knots_upper=str(v.hi//256+2),observed_tight=str(int(v.hi==int(old['observed_max']))) if old['observed_max'] else '',
                        input_sources=';'.join(sorted(x for x in v.deps if x.startswith('ram:'))),
                        shared_assumptions=';'.join(sorted(x.split(':')[1] for x in v.deps if x.startswith('assume:'))),
                        slice_nodes=str(len(region)),slice_root_count=str(len(roots)),analysis_status=method)
            # Column bounds remain accurately separated by scope; previous
            # local/conditional values retained unless the matching pass improves.
            if category=='local_bound':chosen.update(local_min=str(v.lo),local_max=str(v.hi),conditional_min=str(v.lo),conditional_max=str(v.hi))
            else:chosen.update(conditional_min=str(v.lo),conditional_max=str(v.hi))
            calls=';'.join(f'{a.HEX(q)}->{a.HEX(scan.code[q].target)}' for q in sorted(set(region)-{p}) if scan.code[q].flow=='call' and scan.code[q].target in new)
            receipt=dict(pc=old['pc'],base=old['base'],axis=old['axis'],register=old['register'],previous_category=old['category'],
              previous_min=old['axis_min'],previous_max=old['axis_max'],category=category,axis_min=v.lo,axis_max=v.hi,
              shared_assumptions=chosen['shared_assumptions'],input_sources=chosen['input_sources'],observed_min=old['observed_min'],
              observed_max=old['observed_max'],method=method,depth=depth,slice_nodes=len(region),slice_roots=';'.join(map(a.HEX,sorted(roots))),
              stack_contract_calls=calls,extra=extra,scope='Local original-ROM normal-path bound; for conditional rows specified RAM producer/inductive invariants required')
        if p in targets:
            for depth in (12,24,48,110,250):
                for cond in (False,True):
                    key=p,depth,cond
                    if key not in cache:cache[key]=scan.analyze(p,cond,depth=depth,paths=20)
                    st,region,roots,ok=cache[key]
                    if ok!='ok':continue
                    v=a.get(st,reg,16,data,cond)
                    ass={x.split(':')[1] for x in v.deps if x.startswith('assume:')}
                    category='local_bound' if not ass else ('conditional_direct_writer_bound' if any(int(x,16) in a.AUTO_SHARED for x in ass) else 'conditional_shared_bound')
                    candidate(v,category,'path-split',depth,region,roots)
            # Independently trace the A4/A1 copies in the two otherwise
            # unresolved fuel-film option/floor calls, including inactive branch.
            if p in (0x3fe40,0x3ff8c):
                target=p-6 if old['axis']=='x' else p-4
                register='a4' if old['axis']=='x' else 'a1'
                op=scan.code[target];assert op.name=='move.l' and op.args==f'{register}, {old["register"]}'
                proof=last_def(scan,target,register)
                if proof:
                    (writer,addr),pcs=proof;ram=addr&65535
                    assert ram in (0x9c84,0x9c68)
                    v=a.V(0,a.SHARED[ram][0],frozenset({f'ram:{addr:06x}',f'assume:{ram:04x}'}))
                    candidate(v,'conditional_shared_bound','structural-copy',0,pcs,{writer},f'{a.HEX(writer)} -> {a.HEX(target)}')
                    structural.append(dict(pc=old['pc'],axis=old['axis'],source=a.HEX(addr),load=a.HEX(writer),copy=a.HEX(target),
                        path_pcs=';'.join(map(a.HEX,pcs)),upper=v.hi,scope='All rooted predecessor paths to consumer copy, fixed read-only helper summaries; conditional source; no assertion path executes'))
        if receipt:changes.append(receipt)
        result.append(chosen)
    summary,shapes=sh.collect(result)
    counts=Counter(r['category'] for r in result)
    stats=dict(rom_sha256=cov.SHA,added_stack_and_ram_contracts=len(contracts),added_direct_calls=sum(r['direct_call_sites'] for r in contracts),
       total_call_contracts=len(scan.call_summaries),target_sites=len(targets),coordinate_views=len(result),effective_categories=dict(counts),
       newly_bounded=sum(r['previous_category']=='unbounded' for r in changes),refined_axes=len(changes),
       rejected_replay_conflict_candidates=len(conflicts),bounded_views_with_observation=sum(r['category'] in sh.OK and bool(r['observed_max']) for r in result),
       shape_summary=summary,scope='Path-split arithmetic, verified leaf save/restore and direct store contracts, inductive RAM assumptions separated; no storage allocation proof')
    return stats,contracts,direct,groups,result,changes,shapes,structural

def write(out,stats,contracts,direct,groups,result,changes,shapes,structural):
    out.mkdir(parents=True,exist_ok=True)
    for name,rs in [('table_stack_contracts.csv',contracts),('table_axis_path_direct_writers.csv',direct),('table_axis_inductive_bounds.csv',groups),
                   ('table_axis_path_bounds.csv',result),('table_axis_path_changes.csv',changes),('table_axis_path_shapes.csv',shapes),('table_axis_path_copy_proofs.csv',structural)]:
        if rs:
            with (out/name).open('w',newline='') as f:sh.pack(rs,f)
    (out/'table_axis_path_pass.json').write_text(json.dumps(stats,indent=2)+'\n')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('rom',type=Path);p.add_argument('--out',type=Path,required=True)
    args=p.parse_args();output=run(cov.donor(args.rom));write(args.out,*output);print(json.dumps(output[0],indent=2))
