"""Append normal-return helper contracts and refine existing axis/shape records."""
import argparse
import json
from pathlib import Path
import semantic_trace_seed as b
import table_axis_bounds as a
import table_call_contracts as c

def build(graph,rom):
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    def revise(ident,**changes):
        old=previous[ident]
        rec={k:v for k,v in old.items() if k!='revision'}
        rec.update(changes,expect=old['revision'])
        b.records[ident]=rec
    def raw(pc,op,role):
        ident=f'ev:call-contract:{pc:06x}:{role}'
        b.records[ident]=dict(id=ident,type='evidence',label=f'Helper {role} original instruction',status='observed',
            kind='rom-bytes',source='private exact OS 16263425 donor',locator=f'file offset 0x{pc:06X}',offset=pc,bytes_hex=rom[pc:pc+op.size].hex())
        return ident
    summary=json.loads((b.ROOT/'table_axis_call_pass.json').read_text())
    assert summary['rom_sha256']==b.ROM_SHA
    doc=b.evidence('table_axis_call_analysis.md','Normal-return contract criteria, replay validation and remaining work','Call-aware Q8 analysis')
    con=b.evidence('table_call_contracts.csv','All read-only leaf call contracts with complete instruction PC list and byte digest','Leaf contracts','disassembly')
    bound=b.evidence('table_axis_call_bounds.csv','Effective interval inventory, original opaque bounds retained when stronger','Call-aware Q8 bounds','disassembly')
    delta=b.evidence('table_axis_call_changes.csv','Changed coordinate bounds and call sites summarized in slice','Axis refinement receipts')
    shape=b.evidence('table_axis_call_shapes.csv','Call-aware mathematical shape views, not allocations','Call-aware shape envelopes')
    tests=b.evidence('test_table_axis_call_pass.py','Exact regeneration, 620 direct original-ROM helper replays, fail-closed checks','Helper contract regression tests','test')
    root=b.node('analysis:table-call-contracts','analysis-region','Verified normal-return CPU32 lookup helper contracts',doc,summary)
    b.edge('analysis:table-axis-bounds',root,'depends-on',doc,'Call-aware refinement of original opaque-call analysis',suffix='call-aware')
    scan=a.Scan(rom);contracts,receipts=c.derive(scan)
    assert len(contracts)==summary['leaf_contracts']
    for i,r in b.rows('table_call_contracts.csv'):
        p=b.address(r['entry']);contract=contracts[p]
        entry_ev=raw(p,scan.code[p],'entry')
        ret_evs=[raw(q,scan.code[q],'return') for q in contract.returns]
        routine=b.code(p,entry_ev)
        ident=b.node(f'call-contract:{p:06x}','calling-contract',f'Normal read-only leaf return 0x{p:06X}',con,dict(r,csv_row=i))
        b.edge(routine,ident,'implements',con,'Complete acyclic read-only leaf CFG',dict(r,csv_row=i),suffix='normal-return')
        b.edge(root,ident,'owns',con,'Generated preserved-register contract',suffix='call-contract')
        b.claim(ident,f'call-contract:{p:06x}',f"Normal return preserves {r['preserved']}; other registers and CCR not assumed preserved. A7 untracked; no memory writes except architectural call stack.",con,details=dict(r,csv_row=i))
        b.records[f'claim:call-contract:{p:06x}']['evidence']=[con,entry_ev,*ret_evs]
        for call,op in scan.code.items():
            if op.flow=='call' and op.target==p:
                code=b.code(call,con)
                b.edge(code,ident,'uses-call-contract',con,'Direct call to summarized leaf',{'callsite':a.HEX(call),'entry':r['entry']},suffix='call-contract')
    deltas={(r['pc'],r['axis']):r for _,r in b.rows('table_axis_call_changes.csv')}
    for i,r in b.rows('table_axis_call_bounds.csv'):
        key=(r['pc'],r['axis'])
        if key not in deltas:continue
        d=deltas[key];pc=r['pc'][2:].lower();node=f"axis:{pc}:{r['axis']}";claim=f"claim:axis-bound:{pc}:{r['axis']}"
        revise(node,status='supported',evidence=[bound,delta],rationale='Call-aware original-ROM bounded CFG intervals, under the recorded scope and any shared producer conditions.',details=dict(r,csv_row=i,refinement=d))
        statement=f"{r['category']}: Q8 upper {r['axis_max']}, nonzero-weight knot budget <= {r['needed_knots_upper']}; not allocated length."
        if claim in previous:
            revise(claim,label=statement,statement=statement,evidence=[bound,delta,tests],details=dict(r,csv_row=i,refinement=d))
        else:
            b.claim(node,claim[6:],statement,bound,details=dict(r,csv_row=i,refinement=d))
            b.records[claim]['evidence']=[bound,delta,tests]
        for pair in d['summarized_calls'].split(';'):
            if pair:
                call,target=pair.split('->')
                ident=f'call-contract:{b.address(target):06x}'
                b.edge(ident,node,'summary-in-predecessor-slice',delta,'Verified summary appears in the backward slice; not necessarily required on each path.',{'callsite':call,'consumer':r['pc']},suffix='axis-call:'+call)
        for s in r['input_sources'].split(';'):
            if s:
                ram=b.ram(int(s.split(':')[1],16),bound,'Abstract axis input or predicate')
                b.edge(ram,node,'candidate-influence',bound,'May influence coordinate or its bounding condition',{'csv_row':i},'hypothesis',suffix='call-aware-axis-influence')
    original={(r['kind'],r['base'] if r['kind']=='curve_base' else r['consumer_pcs']):r for _,r in b.rows('table_axis_shapes.csv')}
    shape_revs=0
    for i,r in b.rows('table_axis_call_shapes.csv'):
        k=r['kind'],r['base'] if r['kind']=='curve_base' else r['consumer_pcs']
        if r==original[k]:continue
        ident=f"table-shape-view:{r['kind']}:{k[1][2:].lower()}"
        revise(ident,status='supported' if r['status'] in ('local_envelope','conditional_envelope') else 'unknown',
            evidence=[shape,bound],rationale='Call-aware coordinate envelope, not physical table allocation.',details=dict(r,csv_row=i))
        shape_revs+=1
    cats=summary['effective_categories'];n=summary['coordinate_views'];un=cats['unbounded'];bounded=n-un
    shared=cats['conditional_shared_bound']+cats['conditional_direct_writer_bound']
    shapes=summary['shape_summary'];curves=sum(shapes['curve_status'].get(x,0) for x in ('local_envelope','conditional_envelope'))
    grids=sum(shapes['grid_status'].get(x,0) for x in ('local_envelope','conditional_envelope'))
    summary_statement=f'{bounded} of {n} Q8 coordinate views bounded (local {cats["local_bound"]}, conditional {shared}); {un} unresolved. Normal-return leaf summary pass; prior snapshot preserved.'
    shape_statement=f'{curves} of 297 encoded curve-base views and {grids} of 65 grid calls have compatible mathematical upper envelopes, not storage allocation.'
    for ident,statement,ev in [('claim:table-axis-bounds:summary',summary_statement,bound),('claim:table-axis-bounds:shapes',shape_statement,shape)]:
        revise(ident,label=statement,statement=statement,evidence=[doc,ev,tests],details={'summary':summary})
    revise('analysis:table-axis-bounds',details=dict(previous['analysis:table-axis-bounds']['details'],call_aware=summary,shape_revisions=shape_revs),evidence=[doc,bound,shape])
    existing_ram={r['ram'] for _,r in b.rows('table_axis_direct_writers.csv')}
    wr=b.evidence('table_axis_call_direct_writers.csv','Call-aware conditional direct store upper-bound receipts','Direct RAM writer constraints')
    for i,r in b.rows('table_axis_call_direct_writers.csv'):
        if r['ram'] in existing_ram:continue
        dest=b.ram(r['ram'],wr,'RAM word with bounded direct stores')
        b.claim(dest,'axis-call-direct-store:'+r['ram'][2:].lower(),'Listed direct word stores have upper '+r['max']+'; conditional, no alias or scheduling proof.',wr,'hypothesis',dict(r,csv_row=i))
        for item in r['writers'].split(';'):
            q,v=item.split(':');code=b.code(q,wr)
            b.edge(code,dest,'writes',wr,'Direct word-store upper '+v,dict(r,writer_pc=q,writer_max=int(v)),suffix='axis-call-direct-writer')
    broad=shapes['grid_status']['upper_bound_exceeds_stride']
    revise('question:axis-bounds-unresolved',next_step=f'{un} unresolved axes and {broad} grid X bounds exceeding stride remain. Trace stack-saving or memory-writing helpers, physical input guards, B752 floor axis and A358 selector; then units and allocation.',evidence=[doc,bound,shape])
    return dict(summary='Prove read-only leaf helper preservation and refine Q8 table axes/shape envelopes',
        resume=[f'Resolve remaining {un} axes, including stack-saving and memory-writing helpers; separate inactive ROM-option paths.',
                f'Trace input-domain gates for {broad} overly broad grid X bounds; retain stride and fetch distinction.',
                'Resolve A358 alternate table base selector, physical axes/result scales and storage ownership.',
                'Resume startup failure and remaining executable gaps.'],records=list(b.records.values()))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    args=p.parse_args();args.batch.write_text(json.dumps(build(json.loads(args.graph.read_text()),args.rom.read_bytes())))
