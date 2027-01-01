"""Append consolidated PC-entry evidence without promoting it to semantic coverage."""
import argparse
import json
from pathlib import Path
import semantic_trace_seed as b

def build(graph):
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    s=json.loads((b.ROOT/'execution_coverage.json').read_text())
    assert s['rom_sha256']==b.ROM_SHA and s['mapped']['bytes']==281236
    doc=b.evidence('execution_coverage.md','Results, scope and reproducibility','Consolidated original-ROM PC-entry report')
    stats=b.evidence('execution_coverage.json','Per-suite masks, counts, hashes and gap statistics','Checked replay union','trace')
    pcs=b.evidence('execution_pc_map.csv.gz','Every rooted start, width and two per-suite bitmasks','Persistent instruction-entry membership','trace')
    gaps=b.evidence('execution_unreached.csv','Contiguous unreached intervals','Dynamic coverage gap inventory','trace')
    script=b.evidence('execution_coverage.py','worker() and combine(): original replay assertions and PC membership','Reproducible coverage collector','test')
    test=b.evidence('test_execution_coverage.py','Three tests verify partition, suite bitmap hashes and gap inventory','Coverage snapshot verification','test')
    for ev in (doc,stats,pcs,gaps,script,test):
        b.records[ev]['details']['scope']='Original-ROM emulator PC-entry reach; includes modeled stops/table instructions, not instruction retirement, semantic completion or physical validation.'
    sub=b.node('analysis:execution-coverage','analysis-region','Consolidated original-ROM instruction-entry reach',doc,
        {k:s[k] for k in ('mapped','quiet_replay','boot_fixture','isolated_only','observed_union','unreached','unreached_intervals','unreached_atlas_entries')})
    b.edge('system:blackbox',sub,'owns',doc,'Image-specific observation inventory',suffix='execution-coverage')
    b.edge(sub,'analysis:executable-inventory','depends-on',stats,'Rooted static executable denominator',suffix='execution-coverage')
    for i,x in enumerate(s['suites']):
        ident='analysis:execution-suite:'+x['suite']
        b.node(ident,'analysis-run',x['suite']+' PC-entry replay',stats,dict(x,bit_index=i))
        b.edge(sub,ident,'contains',pcs,'Suite membership bit index '+str(i),suffix='execution-coverage')
    def claim(tag,statement):
        ident='execution-coverage:'+tag
        b.claim(sub,ident,statement,doc,details={'scope':'PC-entry coverage only; 281236 decoded executable-byte denominator'})
        b.records['claim:'+ident]['evidence']=[doc,stats,pcs,script,test]
    claim('union','26 checked suites reach 33,086 distinct instruction starts and 119,982 code bytes (42.6624% of rooted code); no unmatched observed starts.')
    claim('isolated','ColdBoot-derived fixtures reach 105,254 distinct bytes; isolated-only tests add 14,728 bytes. Boot-capable fixtures can contain direct isolated calls.')
    claim('remaining','44,235 decoded starts and 161,254 instruction bytes are not observed in these suites, grouped into 2,254 intervals. This is not evidence of unreachable code.')
    candidates=[]
    for x in s['priority_entry_candidates'][:10]:
        p=b.code(int(x['pc'],16),stats,'Unreached candidate '+x['pc'])
        candidates.append(p)
        b.edge(sub,p,'candidate-target',gaps,'Unreached in consolidated suite; old-atlas inbound count '+str(x['call_sites']),
               {'old_atlas_call_sites':x['call_sites'],'scope':'Not proof of runtime reachability'},suffix='execution-coverage')
    b.question('runtime-coverage-gaps','Unreached decoded executable paths in 26-suite coverage map',
       [sub]+candidates,'Trace entry contracts and nearby guards; prioritize 063EB6 and 06016E, then higher-fan-in candidates 063A58 and 0659E4. Preserve separate integrated/isolated conditions.',gaps,'high')
    # Deliberately do not assign new control-flow/semantic/validated stage intervals:
    # membership is not an observed edge, semantic contract or validation of every instruction.
    return {'summary':'Consolidate checked dynamic PC membership over wider executable inventory',
       'resume':['Trace startup RAM failure handler 065DC4 and both guarded test failures.',
                 'Trace 063EB6 / 063E80 and 06016E nearby missing guarded paths; inspect high-fan-in 063A58 / 0659E4.',
                 'Classify 37 remaining unclassified intervals separately from decoded unreached code.',
                 'Resolve individual diagnostic monitor gates and complete scheduler-driven DFCO trial.'],
       'records':list(b.records.values())}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('graph',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args();a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()))))
