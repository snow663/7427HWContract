"""Append the reproduced wider executable byte coverage without changing history."""
import argparse
import csv
import json
from pathlib import Path
import semantic_trace_seed as b

def build(graph):
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    doc=b.evidence('executable_inventory.md','Classification and denominator explanation','Reproduced executable inventory')
    stats=b.evidence('executable_inventory.json','Exact full-file partition and instruction totals','Wider static scan results','disassembly')
    spans=b.evidence('executable_spans.csv','All half-open nonoverlapping file-offset intervals','Rooted code and excluded region partition','disassembly')
    script=b.evidence('executable_inventory.py','inventory(): raw donor identity, rooted scan and width checks','Reproducible static decoding','test')
    test=b.evidence('test_executable_inventory.py','Partition and count tests','Snapshot verification','test')
    for ev in (doc,stats,spans,script,test):
        b.records[ev]['details']['scope']='Static reproduction of historical wider scan; no new dynamic execution or semantic claims about routines.'
    s=json.loads((b.ROOT/'executable_inventory.json').read_text())
    assert s['rom_sha256']==b.ROM_SHA and s['decoded_code_bytes']==281236
    sub=b.node('analysis:executable-inventory','analysis-region','Reproduced rooted executable inventory',doc,
               {k:s[k] for k in ('decoded_instructions','decoded_code_bytes','partition','provisional_code_denominator','unresolved_ranges')})
    b.edge('system:blackbox',sub,'owns',doc,'Image-specific executable inventory',suffix='executable-inventory')
    with (b.ROOT/'executable_spans.csv').open() as f:
        for r in csv.DictReader(f):
            a,z=int(r['start'],16),int(r['end_exclusive'],16)
            if r['kind']=='decoded_code':
                ident=f'coverage:decoded:{a:06x}:{z:06x}'
                if ident not in previous:
                    b.cov(a,z,'decoded',spans,'Reproduced wider rooted static code interval')
                    b.records[ident]['evidence']=[spans,script,stats,test]
            elif r['kind']=='unclassified':
                ident=f'region:unclassified:{a:06x}:{z:06x}'
                b.node(ident,'unclassified-region',f'Unclassified interval 0x{a:06X}–0x{z-1:06X}',spans,
                       {'start':a,'end_exclusive':z,'length':z-a,'space':'rom-file'},status='unknown')
                b.edge(sub,ident,'contains',spans,'Unclassified bytes; possible code or data',suffix='executable-inventory')
    k='executable-inventory:conditional-coverage'
    b.claim(sub,k,'77,321 rooted instructions occupy 281,236 bytes. With 9,208 unresolved bytes in the conditional denominator, static coverage is 96.8297%; not semantic coverage.',doc,
            details={'denominator':290444,'conditional_exclusion':'Low directory payloads and exact fill patterns, existing structures; no claim of free space'})
    b.records['claim:'+k]['evidence']=[doc,stats,spans,script,test]
    for key,label,status,step in [
       ('question:atlas:outside','All 133 previously outside-atlas in-image entry starts now statically decoded; five external entries remain outside the file','resolved',
        'Use the new rooted inventory for decoded boundaries; retain separate external-transfer questions and routine semantics gaps.'),
       ('question:atlas:coverage','9,208 unclassified bytes in 37 intervals remain after wider rooted decode','open',
        'Classify each interval by actual pointer/table use or independently justified additional code roots. Do not infer free space.')]:
        old=previous[key];new=dict(old);new['expect']=new.pop('revision')
        new.update(label=label,status=status,next_step=step,evidence=old['evidence']+[doc,stats,spans,script,test])
        b.records[key]=new
    return {'summary':'Reproduce wider executable map and explicit code/data/fill denominator',
            'resume':['Classify 37 unresolved intervals; first inspect candidate boot helper code and data pointer tables.',
                      'Trace startup RAM test failure handler 065DC4.',
                      'Follow FF9811 qualification sources and item 3 pending report payload.',
                      'Resolve diagnostic monitor admission upstream of fail/pass helpers.',
                      'Perform full scheduler-driven coordinated DFCO trial without forced software state.'],
            'records':list(b.records.values())}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('graph',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args();a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()))))
