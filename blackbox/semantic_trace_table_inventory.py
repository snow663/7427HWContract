"""Append table locations, candidates, source edges, shapes and modeled reads."""
import argparse
import json
from pathlib import Path
import semantic_trace_seed as b

def build(graph,rom):
    b.existing.update({r['id']:r for r in graph['records']})
    ss=json.loads((b.ROOT/'table_inventory.json').read_text())
    ds=json.loads((b.ROOT/'table_replay_inventory.json').read_text())
    assert ss['rom_sha256']==ds['rom_sha256']==b.ROM_SHA
    doc=b.evidence('table_inventory.md','Results, scope, pointer paths and next steps','Full rooted table/data reference inventory')
    baseev=b.evidence('table_bases.csv','Sorted base-address index with evidence tiers','Static base index')
    refev=b.evidence('table_references.csv','Each code-to-ROM base expression and access role','Static data cross references','disassembly')
    ste=b.evidence('table_structures.csv','Prior reviewed structure views plus explicit pointer-run candidates','Reviewed bounds and candidate pointer runs')
    pt=b.evidence('table_pointer_families.csv','Pointer cells linked to grid callsites','Pointer families','disassembly')
    dyn=b.evidence('table_access_footprints.csv','Per-consumer base/width/stride and exact intervals','Original-ROM modeled lookup footprint','trace')
    dynev=b.evidence('table_replay_observations.json.gz','Per-suite/group original-model lookup observations','Per-suite replay source','trace')
    shapeev=b.evidence('table_known_shapes.csv','Previously established nominal calibration views','Named table shapes')
    testev=b.evidence('test_table_inventory.py','Static regeneration and replay aggregate reconstruction','Inventory tests','test')
    sub=b.node('analysis:table-inventory','analysis-region','ROM tables and data cross references',doc,
        {'static':ss,'replay':{k:v for k,v in ds.items() if k!='suites'},'scope':'Table base/extent tiers, distinct from executable coverage'})
    b.edge('system:blackbox',sub,'owns',doc,'Image-specific data inventory',suffix='table-inventory')
    b.edge(sub,'analysis:executable-inventory','depends-on',doc,'Rooted executable PC map',suffix='table-inventory')
    b.edge(sub,'analysis:execution-coverage','depends-on',doc,'Prior PC membership map',suffix='table-inventory')
    eligible={}
    for i,r in b.rows('table_bases.csv'):
        if r['tier'] not in ('table_base','indexed_candidate','reviewed_structure'):continue
        a=b.address(r['base'])
        kind='table' if r['tier']=='table_base' else 'table-candidate' if r['tier']=='indexed_candidate' else 'data-structure'
        ident=b.node(f'rom:{a:06x}',kind,f'ROM {kind} {a:06X}',baseev,
            dict(r,file_offset=a,csv_row=i),'hypothesis' if kind=='table-candidate' else 'supported')
        eligible[r['base']]=ident
        b.edge(sub,ident,'indexes',baseev,'Base address evidence tier '+r['tier'],{'csv_row':i},suffix='table-inventory')
    for i,r in b.rows('table_references.csv'):
        if r['base'] not in eligible:continue
        if r['kind'] not in ('rom_curve','rom_indexed_curve','grid_base','grid_pointer_candidate','indexed_data_reference','indexed_address_origin'):continue
        a=b.code(r['pc'],refev)
        k={'grid_pointer_candidate':'candidate-target','grid_base':'uses-grid-base','indexed_address_origin':'addresses',
           'indexed_data_reference':'indexed-reference','rom_curve':'interpolates','rom_indexed_curve':'interpolates'}[r['kind']]
        b.edge(a,eligible[r['base']],k,refev,'Static '+r['kind'],dict(r,csv_row=i),
               'hypothesis' if r['kind']=='grid_pointer_candidate' else 'supported',suffix='table-static:'+str(i))
    for i,r in b.rows('table_structures.csv'):
        if not r['consumer']:continue
        a=b.code(b.address(r['consumer']),ste)
        dest=eligible[r['start']]
        b.edge(a,dest,'uses-structure',ste,r['kind'],dict(r,csv_row=i),
            'hypothesis' if r['kind']=='data_pointer_array_candidate' else 'supported',suffix='table-structure:'+str(i))
    for i,r in b.rows('table_pointer_families.csv'):
        slot=b.address(r['slot']);target=b.address(r['base'])
        raw=rom[slot:slot+4]
        assert int.from_bytes(raw,'big')==target
        ev='ev:table-pointer:'+f'{slot:06x}'
        b.records[ev]=dict(id=ev,type='evidence',label='ROM data pointer cell',status='observed',kind='rom-bytes',
            source='private exact OS 16263425 donor',locator=f'file offset 0x{slot:06X}',offset=slot,bytes_hex=raw.hex())
        parent=eligible[r['pointer_table']]
        child=eligible[r['base']]
        sn=b.node(f'rom-pointer-slot:{slot:06x}','pointer-cell',f'Pointer slot {slot:06X}',ev,
            dict(r,file_offset=slot,csv_row=i))
        b.edge(parent,sn,'contains',pt,'Pointer family slot',dict(r,csv_row=i),suffix='table-pointer:'+str(i))
        b.edge(sn,child,'points-to',ev,'Stored big-endian address',dict(r,csv_row=i),suffix='table-pointer')
    for i,r in b.rows('table_access_footprints.csv'):
        if r['kind']=='grid_row':continue
        addr=b.address(r['base'])
        dest=b.node(f'rom:{addr:06x}','effective-data-base',f'Effective ROM lookup origin {addr:06X}',dyn,
            {'file_offset':addr,'scope':'Effective address, not independently allocated table'})
        src=b.code(r['pc'],dyn)
        b.edge(src,dest,'observed-interpolates' if r['kind']=='curve' else 'observed-grid-arguments',dyn,
               r['scope'],dict(r,csv_row=i),suffix='table-replay:'+str(i))
    for i,r in b.rows('table_known_shapes.csv'):
        dest=b.table(r['base'],shapeev)
        ident='table-shape:'+r['base'][2:].lower()
        ev=b.evidence(r['source'].split('#')[0],r['source'].split('#')[1],r['name'])
        b.claim(dest,ident,r['name']+' nominal table view: '+r['columns']+' columns x '+r['rows']+' rows, '+r['element_bytes']+' bytes/element; '+r['scope'],
                ev,details=dict(r,csv_row=i))
        b.records['claim:'+ident]['evidence']=[ev,shapeev]
    b.claim(sub,'table-inventory:static','Full rooted scan indexes 440 table bases, 438 indexed candidates and 3732 distinct data/reference origins; no claim of unique allocated table counts.',doc)
    b.claim(sub,'table-inventory:replay','21 checked suites expose 333 effective curve/grid bases and 6785 modeled TBL read bytes in low directory data; effective origins and byte footprints do not establish allocation or full extent.',dyn)
    b.records['claim:table-inventory:replay']['evidence']=[dyn,dynev,testev]
    b.question('table-inventory-bounds','Resolve table allocation and nominal shape, exact indices, units and subsystem use',[sub],
        'Trace Q8 index producers for all fixed curve and grid callsites; resolve pointer-source and indexed candidates; do not use a nearest-address gap as proof of extent.',doc,'high')
    b.question('table-pointer-selector-bounds','A358 grid pointer family selector admission',[sub,eligible['0x023A74'],eligible['0x022A10']],
        'Trace A358 from 05EAF6/051074 and upstream A6B2 producers; qualify 06283E guard and selector bounds. Grid pointer layout does not establish all valid indices.',pt,'high')
    return dict(summary='Inventory all rooted ROM table/data references and 21-suite modeled lookup footprints',
        resume=['Trace curve/grid Q8 axis generators, nominal extents and semantic scaling.',
                'Resolve A358 pointer-array admission and remaining pointer/ordinary indexed candidates.',
                'Classify unclassified ROM metadata gaps; keep previous static byte partition intact.',
                'Resume startup RAM failure handler, 063EB6/06016E and unreached executable paths.'],
        records=list(b.records.values()))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args();a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()),a.rom.read_bytes())))
