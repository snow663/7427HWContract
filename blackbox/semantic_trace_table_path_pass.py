"""Append path-sensitive table axis and normal-return stack/RAM receipts."""
import argparse,json
from pathlib import Path
import semantic_trace_seed as b
import table_axis_bounds as a
import table_call_contracts as c
import table_stack_contracts as sc

def build(graph,rom):
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    def revise(ident,**changes):
        old=previous[ident]
        rec={k:v for k,v in old.items() if k!='revision'}
        rec.update(changes,expect=old['revision'])
        b.records[ident]=rec
    def raw(pc,op,role):
        ident=f'ev:stack-contract:{pc:06x}:{role}'
        b.records[ident]=dict(id=ident,type='evidence',label=f'Leaf {role} original instruction',status='observed',
            kind='rom-bytes',source='private exact OS 16263425 donor',locator=f'file offset 0x{pc:06X}',offset=pc,bytes_hex=rom[pc:pc+op.size].hex())
        return ident
    summary=json.loads((b.ROOT/'table_axis_path_pass.json').read_text())
    assert summary['rom_sha256']==b.ROM_SHA
    doc=b.evidence('table_axis_path_analysis.md','Scope, producer chains, validation, remaining work','Path-sensitive table analysis')
    con=b.evidence('table_stack_contracts.csv','Acyclic ordinary RAM leaf contracts, instruction positions and byte hashes','Stack and RAM contracts','disassembly')
    bound=b.evidence('table_axis_path_bounds.csv','Effective coordinate bounds, previously stronger bounds retained','Path-sensitive Q8 bounds','disassembly')
    delta=b.evidence('table_axis_path_changes.csv','Refinement receipts with scope and input assumptions','Axis refinements')
    shape=b.evidence('table_axis_path_shapes.csv','Mathematical envelopes, not allocations','Path-sensitive shape envelopes')
    tests=b.evidence('test_table_axis_path_pass.py','Original-ROM selected replays, arithmetic and exact snapshot regeneration','Path pass regression tests','test')
    wr=b.evidence('table_axis_path_direct_writers.csv','Direct writer upper-bound receipts','Direct word stores')
    ind=b.evidence('table_axis_inductive_bounds.csv','Conditional producer and induction chains','RAM invariant receipts')
    copy=b.evidence('table_axis_path_copy_proofs.csv','All rooted predecessor paths to A4/A1 consumer copies','Fuel film structural copies')
    root=b.node('analysis:table-axis-path-pass','analysis-region','Path-sensitive table access proof refinement',doc,summary)
    b.edge('analysis:table-axis-bounds',root,'depends-on',doc,'Path-sensitive refinement of prior call-aware interval pass',suffix='path-pass')
    scan=a.Scan(rom);scan.call_summaries,_=c.derive(scan)
    contracts,_=sc.derive(scan)
    assert len(contracts)==summary['added_stack_and_ram_contracts']
    for i,r in b.rows('table_stack_contracts.csv'):
        p=b.address(r['entry']);contract=contracts[p]
        entry_ev=raw(p,scan.code[p],'entry')
        ret_evs=[raw(q,scan.code[q],'return') for q in contract.returns]
        routine=b.code(p,entry_ev)
        ident=b.node(f'call-contract:{p:06x}','calling-contract',f'Normal stack/RAM leaf return 0x{p:06X}',con,dict(r,csv_row=i))
        assert ident not in previous
        b.edge(routine,ident,'implements',con,'Acyclic normal-return matched stack and direct ordinary RAM store CFG',dict(r,csv_row=i),suffix='normal-stack-return')
        b.edge(root,ident,'owns',con,'Generated preserved-register and write-footprint contract',suffix='stack-contract')
        b.claim(ident,f'call-contract:{p:06x}',f"Normal return preserves {r['preserved']}; CCR and other registers unproven, A7 untracked. Ordinary nonaliased stack required; direct RAM store footprint in receipt.",con,details=dict(r,csv_row=i))
        b.records[f'claim:call-contract:{p:06x}']['evidence']=[con,entry_ev,*ret_evs]
        for addr,width in contract.stores:
            dest=b.ram(addr,con,'RAM store location in leaf contract')
            b.edge(ident,dest,'may-write',con,'Direct ordinary RAM store footprint',{'width_bytes':width,'address':a.HEX(addr)},suffix=f'stack-contract:{width}')
        for call,op in scan.code.items():
            if op.flow=='call' and op.target==p:
                b.edge(b.code(call,con),ident,'uses-call-contract',con,'Direct call to summarized leaf',{'callsite':a.HEX(call)},suffix='stack-contract')
    groups={}
    for fname,ev,isind in [('table_axis_path_direct_writers.csv',wr,False),('table_axis_inductive_bounds.csv',ind,True)]:
        for i,r in b.rows(fname):
            addr=b.address(r['ram']);dest=b.ram(addr,ev,'Conditional bounded RAM word')
            ident=b.node(f'ram-invariant:{addr:06x}:path-pass','ram-invariant',f'{r["ram"]} <= {r["max"]}, conditional',ev,dict(r,csv_row=i),'hypothesis')
            groups[addr]=ident
            b.edge(dest,ident,'has-conditional-bound',ev,'Conditional direct writer or induction invariant; no alias or initializer proof',dict(r,csv_row=i),'hypothesis',suffix='path-pass')
            b.claim(ident,f'axis-path-ram:{addr:06x}',f'Conditional upper {r["max"]}. {r["scope"]}',ev,'hypothesis',dict(r,csv_row=i))
            for item in r['writers'].split(';'):
                q=item.split(':')[0]
                b.edge(b.code(q,ev),dest,'writes',ev,'Listed direct word writer; conditional bound receipt',dict(r,writer_pc=q),suffix='path-pass-direct-writer')
    for src,dst in [(0xffa96a,0xff9ca0),(0xffa984,0xff9ca0),(0xff9ca0,0xffbe86),(0xffa30c,0xffa38a),(0xffa38a,0xffa30c)]:
        b.edge(groups[src],groups[dst],'conditional-producer-bound',ind,'Producer or joint invariant required; not a scheduling or initialization proof',status='hypothesis',suffix='path-pass')
    b.edge(b.table(0x86ec,ind),groups[0xffa984],'conditional-producer-bound',ind,'Bounded unsigned grid result from original donor cells',status='hypothesis',suffix='path-pass')
    deltas={(r['pc'],r['axis']):r for _,r in b.rows('table_axis_path_changes.csv')}
    for i,r in b.rows('table_axis_path_bounds.csv'):
        key=(r['pc'],r['axis'])
        if key not in deltas:continue
        d=deltas[key];pc=r['pc'][2:].lower();node=f"axis:{pc}:{r['axis']}";claim=f"claim:axis-bound:{pc}:{r['axis']}"
        revise(node,status='supported',evidence=[bound,delta,copy if d['method']=='structural-copy' else con],rationale='Original-ROM normal-path interval or structural copy under recorded conditions; not allocation.',details=dict(r,csv_row=i,refinement=d))
        statement=f"{r['category']}: Q8 upper {r['axis_max']}, nonzero-weight knot budget <= {r['needed_knots_upper']}; not allocated length."
        if claim in previous:revise(claim,label=statement,statement=statement,evidence=[bound,delta,tests],details=dict(r,csv_row=i,refinement=d))
        else:
            b.claim(node,claim[6:],statement,bound,details=dict(r,csv_row=i,refinement=d))
            b.records[claim]['evidence']=[bound,delta,tests]
        for pair in d['stack_contract_calls'].split(';'):
            if pair:
                call,target=pair.split('->')
                b.edge(f'call-contract:{b.address(target):06x}',node,'summary-in-predecessor-slice',delta,'Verified leaf return contract in predecessor slice; not necessarily executed on every path.',{'callsite':call},suffix='path-pass:'+call)
        for s in r['input_sources'].split(';'):
            if s:
                addr=int(s.split(':')[1],16)
                b.edge(b.ram(addr,bound,'Abstract axis input or predicate'),node,'candidate-influence',bound,'May affect coordinate or bounding predicate',{'csv_row':i},'hypothesis',suffix='path-pass-axis-influence')
        for s in r['shared_assumptions'].split(';'):
            if s:
                addr=0xff0000|int(s,16)
                src=groups.get(addr) or b.ram(addr,bound,'Conditional shared input')
                b.edge(src,node,'conditional-input-bound',ind if addr in groups else bound,'Required conditional input constraint, not proven initialization or reachability',{'csv_row':i},'hypothesis',suffix='path-pass')
    for i,r in b.rows('table_axis_path_copy_proofs.csv'):
        node=f"axis:{r['pc'][2:].lower()}:{r['axis']}"
        b.edge(b.code(r['load'],copy),node,'sole-reaching-definition',copy,'Structural rooted CFG register copy with helper preservation, conditional source',dict(r,csv_row=i),suffix='path-pass')
    original={(r['kind'],r['base'] if r['kind']=='curve_base' else r['consumer_pcs']):r for _,r in b.rows('table_axis_call_shapes.csv')}
    shape_revs=0
    for i,r in b.rows('table_axis_path_shapes.csv'):
        k=r['kind'],r['base'] if r['kind']=='curve_base' else r['consumer_pcs']
        if r==original[k]:continue
        ident=f"table-shape-view:{r['kind']}:{k[1][2:].lower()}"
        revise(ident,status='supported' if r['status'] in ('local_envelope','conditional_envelope') else 'unknown',evidence=[shape,bound],rationale='Path-sensitive mathematical coordinate envelope, not physical table allocation.',details=dict(r,csv_row=i))
        shape_revs+=1
    cats=summary['effective_categories'];n=summary['coordinate_views'];un=cats['unbounded'];bounded=n-un
    shared=cats['conditional_shared_bound']+cats['conditional_direct_writer_bound']
    shapes=summary['shape_summary'];curves=sum(shapes['curve_status'].get(x,0) for x in ('local_envelope','conditional_envelope'))
    grids=sum(shapes['grid_status'].get(x,0) for x in ('local_envelope','conditional_envelope'))
    for ident,statement,ev in [
        ('claim:table-axis-bounds:summary',f'{bounded} of {n} Q8 coordinate views bounded (local {cats["local_bound"]}, conditional {shared}); {un} unbounded. Prior snapshots retained.',bound),
        ('claim:table-axis-bounds:shapes',f'{curves} of 297 curve base views and {grids} of 65 grid calls have compatible mathematical envelopes; not allocation.',shape)]:
        revise(ident,label=statement,statement=statement,evidence=[doc,ev,tests],details={'summary':summary})
    revise('analysis:table-axis-bounds',details=dict(previous['analysis:table-axis-bounds']['details'],path_sensitive=summary,path_shape_revisions=shape_revs),evidence=[doc,bound,shape])
    revise('question:axis-bounds-unresolved',next_step='Five unresolved curve coordinates (0303B8,0303C4,033648,03FF38,044C76) and two FBA0 over-stride views (055420,0618E6); trace B4AA/B48C producer curves and A358 selector; prove units, allocation, initializer/alias conditions.',evidence=[doc,bound,shape])
    return dict(summary='Refine table access envelopes with path splits, verified leaf contracts and scoped producer invariants',resume=['Resolve five remaining curve inputs: 0303B8, 0303C4, 033648, 03FF38, 044C76.','Trace B4AA/B48C selected curve outputs into FBA0 calls 055420/0618E6; do not infer bounds from stride.','Resolve A358 alternate origin, physical units, backing allocation and conditional RAM initialization/alias proof.','Resume startup failure and remaining executable gaps.'],records=list(b.records.values()))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    args=p.parse_args();args.batch.write_text(json.dumps(build(json.loads(args.graph.read_text()),args.rom.read_bytes())))
