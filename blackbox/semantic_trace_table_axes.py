"""Persist bounded lookup-coordinate and shape-view relationships."""
import argparse
import json
from pathlib import Path
import semantic_trace_seed as b
import table_axis_bounds as axes
import table_axis_shapes as shapes

def build(graph,rom):
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    s=json.loads((b.ROOT/'table_axis_bounds.json').read_text())
    f=json.loads((b.ROOT/'table_axis_shapes.json').read_text())
    assert s['rom_sha256']==f['rom_sha256']==b.ROM_SHA
    doc=b.evidence('table_axis_analysis.md','Method, bounds, explicit limitations and resume plan','Q8 coordinate and shape analysis')
    ev=b.evidence('table_axis_bounds.csv','All curve and grid coordinate views','Rooted CFG coordinate intervals','disassembly')
    sv=b.evidence('table_axis_shapes.csv','Mathematical upper envelopes distinct from fetch envelopes','Table view shapes')
    pv=b.evidence('table_axis_producers.csv','Fourteen reviewed shared-axis writer contracts and local bound results','Shared axis producers')
    av=b.evidence('table_axis_direct_writers.csv','Conditional direct word-store bound receipts','Direct writer conditional bounds')
    test=b.evidence('test_table_axis_bounds.py','Original-ROM regeneration, interval and shape checks','Axis bound test evidence','test')
    root=b.node('analysis:table-axis-bounds','analysis-region','Q8 table axis contracts and shape upper envelopes',doc,{'axes':s,'shapes':f})
    b.edge('analysis:table-inventory',root,'depends-on',doc,'Next-stage bound evidence for table inventory',suffix='axis-bounds')
    scan=axes.Scan(rom)
    for i,r in b.rows('table_axis_producers.csv'):
        addr=b.address(r['ram']);p=b.address(r['writer_pc'])
        k=b.ram(addr,pv,r['role'])
        op=scan.code[p]
        rawid='ev:axis-producer:'+f'{p:06x}'
        b.records[rawid]=dict(id=rawid,type='evidence',label='Shared axis writer instruction bytes',status='observed',kind='rom-bytes',
            source='private exact OS 16263425 donor',locator=f'file offset 0x{p:06X}',offset=p,bytes_hex=rom[p:p+op.size].hex())
        src=b.code(p,rawid)
        b.edge(src,k,'writes',rawid,'Reviewed Q8 axis writer',dict(r,csv_row=i),suffix='axis-producer')
        claim='axis-producer:'+f'{addr:06x}'
        b.claim(k,claim,r['role']+'; local writer upper '+r['local_interval_max']+'; conditional on reviewed producer and no unmodeled overwrite.',pv,details=dict(r,csv_row=i))
        b.records['claim:'+claim]['evidence']=[pv,rawid,b.evidence(r['source'],'Reviewed shared index role and scale',r['role'])]
    for i,r in b.rows('table_axis_direct_writers.csv'):
        dest=b.ram(r['ram'],av,'RAM word with bounded direct stores')
        b.claim(dest,'axis-direct-store:'+r['ram'][2:].lower(),'Direct listed stores have unsigned word upper '+r['max']+'; only conditional on those stores and no other writes.',av,'hypothesis',dict(r,csv_row=i))
        for item in r['writers'].split(';'):
            p,v=item.split(':');code=b.code(p,av)
            b.edge(code,dest,'writes',av,'Direct word-store upper '+v,dict(r,writer_pc=p,writer_max=int(v),csv_row=i),suffix='axis-direct-writer')
    for i,r in b.rows('table_axis_bounds.csv'):
        ident='axis:'+r['pc'][2:].lower()+':'+r['axis']
        node=b.node(ident,'lookup-axis',r['kind']+' Q8 '+r['axis']+' coordinate at '+r['pc'],ev,dict(r,csv_row=i),
            'supported' if r['category'] in shapes.OK else 'unknown')
        p=b.code(r['pc'],ev)
        b.edge(p,node,'consumes',ev,'Table lookup takes coordinate in '+r['register'],{'csv_row':i,'scope':'At instruction/call entry'},suffix='axis-coordinate')
        if r['category'] in shapes.OK:
            b.claim(node,'axis-bound:'+ident[5:],
                r['category']+': Q8 upper '+r['axis_max']+', nonzero-weight knot budget <= '+r['needed_knots_upper']+'; not allocated length.',
                ev,details=dict(r,csv_row=i))
        for source in r['input_sources'].split(';'):
            if not source:continue
            a=int(source.split(':')[1],16)
            src=b.ram(a,ev,'Abstract axis source or control predicate')
            b.edge(src,node,'candidate-influence',ev,'May influence axis value or a bounding predicate',{'csv_row':i,'scope':'Not necessarily a direct numerical axis input'},'hypothesis',suffix='axis-influence')
        for base in r['base'].split(';'):
            if base:
                dest=b.table(base,ev)
                b.edge(node,dest,'indexes',ev,'Coordinate for recorded lookup base view',{'csv_row':i,'scope':'One encoded or previously observed base; alternates may apply'},suffix='axis-index')
    for i,r in b.rows('table_axis_shapes.csv'):
        key=r['base'][2:].lower() if r['kind']=='curve_base' else r['consumer_pcs'][2:].lower()
        node=b.node('table-shape-view:'+r['kind']+':'+key,'lookup-view',r['kind']+' shape envelope '+key,sv,dict(r,csv_row=i),
            'supported' if r['status'] in ('local_envelope','conditional_envelope') else 'unknown')
        b.edge(root,node,'indexes',sv,'Mathematical shape envelope view',{'csv_row':i},suffix='axis-shape')
        for p in r['consumer_pcs'].split(';'):
            a=b.code(p,sv)
            b.edge(a,node,'uses-lookup-view',sv,'Lookup coordinate envelope, not allocation',{'csv_row':i},suffix='axis-shape')
    b.claim(root,'table-axis-bounds:summary','402 of 479 Q8 coordinate views are bounded more tightly than the raw 16-bit domain (308 local, 94 conditional); 77 unresolved. 284 bounded views agree with retained replay extrema.',doc)
    b.records['claim:table-axis-bounds:summary']['evidence']=[doc,ev,test]
    b.claim(root,'table-axis-bounds:shapes','250 of 297 encoded curve bases and 34 of 65 grid calls have compatible local or conditional mathematical envelopes; 111 curve and 16 grid-call views have replay-tight knot budgets. Not storage allocation.',sv)
    # Keep inherited bounds question open, with explicit remaining scope.
    b.question('axis-bounds-unresolved','Remaining Q8 coordinate and stride constraints',[root],
        '77 coordinate views still unbounded; 10 fully bounded grid calls exceed stride conservatively; trace preserved registers and source domain guards. Resolve indexed origins and prove allocation/ownership independently.',doc,'high')
    return dict(summary='Trace original Blackbox Q8 axis generators, conditional writers and mathematical table shape envelopes',
       resume=['Trace preserved registers for grid helpers and fuel-grid A4/A1 across calls.',
               'Resolve 77 unbounded coordinates and ten overly broad grid X bounds; prove actual A358 selector admission.',
               'Trace table output consumers and exact physical units/ownership; preserve allocation vs fetch envelope.',
               'Resume startup failure handler and wider executable gaps.'],records=list(b.records.values()))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args();a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()),a.rom.read_bytes())))
