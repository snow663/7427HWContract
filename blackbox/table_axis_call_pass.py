"""Second axis pass preserving verified direct leaf call contracts.

Retain the original opaque-call snapshot. The effective view combines old
bounds with independently consistent refinements; never replaces a prior
valid interval with a weaker new one or silently admits replay conflicts.
"""
import argparse
from collections import Counter
import csv
import json
from pathlib import Path
import table_axis_bounds as a
import table_axis_shapes as sh
import table_call_contracts as c
import execution_coverage as cov

def strings(rs):
    return [{k:str(v) for k,v in row.items()} for row in rs]

def run(data):
    scan=a.Scan(data)
    scan.call_summaries,contracts=c.derive(scan)
    raw,rs,producers,autos=a.report(data,scan)
    old={(r['pc'],r['axis']):r for r in a.rows(a.ROOT/'table_axis_bounds.csv')}
    result=[];changes=[];conflicts=[];candidates=[]
    deep_sites={int(r['pc'],16) for r in rs if r['category']=='unbounded' or (r['kind']=='grid' and r['axis']=='x' and r['stride'] and r['category'] in sh.OK and r['needed_knots_upper']>r['stride']//r['element_width'])}
    deep_states={}
    deep_improvements=0
    for new in strings(rs):
        key=new['pc'],new['axis'];prev=old[key]
        pc=int(new['pc'],16);deeper=False
        if pc in deep_sites and new['category']!='replay_conflict':
            if pc not in deep_states:
                deep_states[pc]=(scan.analyze(pc,limit=650,depth=250),scan.analyze(pc,True,limit=650,depth=250))
            (ss,rr,roots,ok),(cs,_,_,ck)=deep_states[pc]
            reg=('reg',new['register']);q=a.get(ss,reg,16,data,False);v=a.get(cs,reg,16,data,True)
            category='local_bound' if q.hi<65535 else 'unbounded';chosen_deep=q
            assumptions={x.split(':')[1] for x in v.deps if x.startswith('assume:')}
            if v.hi<q.hi and assumptions:
                chosen_deep=v
                category='conditional_direct_writer_bound' if any(int(x,16) in a.AUTO_SHARED for x in assumptions) else 'conditional_shared_bound'
            if (category in sh.OK and ok=='ok'
                and chosen_deep.hi<int(new['axis_max']) and chosen_deep.lo>=int(new['axis_min'])
                and (not new['observed_max'] or int(new['observed_min'])>=chosen_deep.lo and int(new['observed_max'])<=chosen_deep.hi)):
                v=chosen_deep;deeper=True;deep_improvements+=1
                new=dict(new,category=category,local_min=str(q.lo),local_max=str(q.hi),conditional_min=str(a.get(cs,reg,16,data,True).lo),conditional_max=str(a.get(cs,reg,16,data,True).hi),
                    axis_min=str(v.lo),axis_max=str(v.hi),needed_knots_upper=str(sh.knot(v.hi)),pair_fetch_knots_upper=str(v.hi//256+2),
                    observed_tight=str(int(int(new['observed_max'])==v.hi)) if new['observed_max'] else '',
                    input_sources=';'.join(sorted(x for x in v.deps if x.startswith('ram:'))),
                    shared_assumptions=';'.join(sorted(x.split(':')[1] for x in v.deps if x.startswith('assume:'))),
                    slice_nodes=str(len(rr)),slice_root_count=str(len(roots)),analysis_status=ok+'/'+ck+'/deep')

        # Prefer a strictly narrower interval, or removal of conditional
        # assumptions without increasing the bound. Do not intersect separate
        # assumptions or accept disagreement with independently checked inputs.
        oldok=prev['category'] in sh.OK;newok=new['category'] in sh.OK
        inside=int(new['axis_min'])>=int(prev['axis_min']) and int(new['axis_max'])<=int(prev['axis_max'])
        better=(not oldok or (inside and (new['axis_max']!=prev['axis_max'] or new['axis_min']!=prev['axis_min'] or (new['category']=='local_bound' and prev['category']!='local_bound'))))
        chosen=new if newok and better else prev
        if new['category']=='replay_conflict':conflicts.append(new)
        if newok and oldok and not inside and new!=prev:candidates.append(key)
        if chosen is new:
            p=int(new['pc'],16);_,region,_,_=scan.analyze(p,new['category']!='local_bound',limit=650 if new['analysis_status'].endswith('/deep') else 260,depth=250 if new['analysis_status'].endswith('/deep') else 110)
            summary_calls=[(q,scan.code[q].target) for q in sorted(region-{p}) if scan.code[q].flow=='call' and scan.code[q].target in scan.call_summaries]
            changes.append(dict(pc=new['pc'],axis=new['axis'],base=new['base'],
                previous_category=prev['category'],previous_min=prev['axis_min'],previous_max=prev['axis_max'],
                category=new['category'],axis_min=new['axis_min'],axis_max=new['axis_max'],register=new['register'],
                shared_assumptions=new['shared_assumptions'],input_sources=new['input_sources'],
                observed_min=new['observed_min'],observed_max=new['observed_max'],
                slice_budget=650 if new['analysis_status'].endswith('/deep') else 260,
                summarized_calls=';'.join(f'{a.HEX(q)}->{a.HEX(t)}' for q,t in summary_calls),
                scope='Summaries present in backward slice, not necessarily necessary on every path'))
        result.append(chosen)
    shape_summary,shapes=sh.collect(result)
    summary=dict(rom_sha256=cov.SHA,leaf_contracts=len(contracts),
         direct_calls_with_contract=sum(r['direct_call_sites'] for r in contracts),
         raw_categories=raw['categories'],effective_categories=dict(Counter(r['category'] for r in result)),
         refined_axes=len(changes),deep_slice_sites=len(deep_sites),deep_slice_improvements=deep_improvements,newly_bounded=sum(r['previous_category']=='unbounded' for r in changes),
         assumptions_removed=sum(r['previous_category'].startswith('conditional') and r['category']=='local_bound' for r in changes),
         new_replay_conflicts_excluded=len(conflicts),non_nested_candidate_intervals=len(candidates),
         coordinate_views=len(result),shape_summary=shape_summary,
         scope='Normal read-only leaf returns; effective bounds retain original opaque-call evidence; replay conflicts excluded; no allocation proof.')
    return summary,contracts,result,changes,shapes,strings(rs),producers,autos

def write(out,summary,contracts,result,changes,shapes,raw,producers,autos):
    out.mkdir(parents=True,exist_ok=True)
    for name,rs in [('table_call_contracts.csv',contracts),('table_axis_call_bounds.csv',result),
                    ('table_axis_call_changes.csv',changes),('table_axis_call_shapes.csv',shapes),
                    ('table_axis_call_raw.csv',raw),('table_axis_call_producers.csv',producers),('table_axis_call_direct_writers.csv',autos)]:
        with (out/name).open('w',newline='') as f:sh.pack(rs,f)
    (out/'table_axis_call_pass.json').write_text(json.dumps(summary,indent=2)+'\n')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('rom',type=Path);p.add_argument('--out',required=True,type=Path)
    args=p.parse_args();result=run(cov.donor(args.rom));write(args.out,*result);print(json.dumps(result[0],indent=2))
