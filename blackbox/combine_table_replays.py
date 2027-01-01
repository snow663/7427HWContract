"""Merge checked table replay observations without treating row addresses as table starts."""
import argparse
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
from table_inventory import ROOT, rows, HEX, partition
from table_replay_inventory import SUITES
import execution_coverage as cov

GRID_ROW_PCS={'0x06530A','0x06530E','0x065376','0x06537A','0x065592','0x065596'}

def runs(foot):
    result=[]
    for a in sorted(foot):
        if result and result[-1][1]==a:result[-1][1]+=1
        else:result.append([a,a+1])
    return result

def combine(work,out):
    records=[];suite_info=[]
    for suite in SUITES:
        d=json.loads((work/(suite+'.json')).read_text())
        assert d['suite']==suite and d['suite_sha256']==hashlib.sha256((ROOT/(suite+'.py')).read_bytes()).hexdigest()
        suite_info.append({k:d[k] for k in ('suite','fixture_counts','suite_sha256')})
        records.extend(d['rows'])
    tbl={r['pc']:r for r in rows(ROOT/'table_instruction_sites.csv')}
    grid={r['caller'] for r in rows(ROOT/'table_grid_origins.csv')}
    mask=partition()
    refs=rows(ROOT/'table_references.csv')
    static={r['base'] for r in rows(ROOT/'table_bases.csv') if r['tier']=='table_base'}
    candidate={r['base'] for r in rows(ROOT/'table_bases.csv') if r['tier']=='indexed_candidate'}
    grouped=defaultdict(list)
    for r in records:
        if r['kind']=='grid':
            assert r['pc'] in grid
        else:
            assert r['pc'] in tbl and int(tbl[r['pc']]['width'])==r['element_width']
            if r['pc'] in GRID_ROW_PCS:r['kind']='grid_row'
        assert all(0<=a<z<=cov.SIZE for a,z in r['intervals'])
        grouped[(r['kind'],r['pc'],r['base'],r['element_width'],r['stride'])].append(r)
    output=[];foot_by_kind=defaultdict(set);all_foot=set();real_curve_grid=[]
    for (kind,pc,base,w,stride),rs in sorted(grouped.items()):
        foot={i for r in rs for a,z in r['intervals'] for i in range(a,z)}
        foot_by_kind[kind].update(foot)
        if kind!='grid':all_foot.update(foot) # actual modeled TBL reads only
        x={v for r in rs for v in r['x_buckets']};y={v for r in rs for v in r['y_buckets']}
        field=lambda k,fn:fn(vs) if (vs:=[r[k] for r in rs if r[k] is not None]) else ''
        status=('static_table_base' if base in static else 'static_indexed_candidate' if base in candidate else 'new_effective_base')
        if kind=='grid_row':status='internal_row_address_not_table_base'
        row=dict(kind=kind,pc=pc,base=base,element_width=w,stride=stride or '',
                 origin_status=status,visits=sum(r['visits'] for r in rs),
                 suites=';'.join(s for s in SUITES if any(r['suite']==s for r in rs)),
                 groups=';'.join(sorted({r['group'] for r in rs})),
                 min_x=field('xmin',min),max_x=field('xmax',max),min_y=field('ymin',min),max_y=field('ymax',max),
                 distinct_x_buckets=len(x),distinct_y_buckets=len(y),
                 observed_bytes=len(foot),first_access=HEX(min(foot)),end_exclusive=HEX(max(foot)+1),
                 exact_intervals=';'.join(HEX(a)+':'+HEX(z) for a,z in runs(foot)),
                 scope='grid-entry-derived predicted pair reads' if kind=='grid' else 'successful host TBL pair fetch')
        output.append(row)
        if kind!='grid_row':real_curve_grid.append(row)
    actual_bases={r['base'] for r in real_curve_grid}
    curve=[r for r in output if r['kind']=='curve'];grid_rows=[r for r in output if r['kind']=='grid']
    assert foot_by_kind['grid']<=all_foot, 'grid entry prediction lacked corresponding TBL read anywhere in suite union'
    # Scope exact byte observation to model TBL fetch, including zero-weight neighbors.
    summary=dict(rom_sha256=cov.SHA,suites=suite_info,fixture_count=sum(sum(r['fixture_counts'].values()) for r in suite_info),
         per_suite_group_rows=len(records),unique_consumer_base_views=len(output),
         curve_sites=len({r['pc'] for r in curve}),curve_effective_bases=len({r['base'] for r in curve}),
         pointer_curve_sites=len({r['pc'] for r in curve if tbl[r['pc']]['kind']=='pointer_curve'}),
         fixed_curve_sites=len({r['pc'] for r in curve if tbl[r['pc']]['kind']=='rom_curve'}),
         grid_sites=len({r['pc'] for r in grid_rows}),grid_effective_bases=len({r['base'] for r in grid_rows}),
         curve_and_grid_effective_bases=len(actual_bases),
         extra_effective_bases_vs_static_table_bases=len(actual_bases-static),
         static_table_bases_observed=len(actual_bases&static),
         static_indexed_candidates_observed=len(actual_bases&candidate),
         modeled_tbl_bytes=len(all_foot),modeled_tbl_bytes_by_region=dict(Counter(mask[a] for a in all_foot)),
         modeled_tbl_bytes_by_kind={k:len(v) for k,v in foot_by_kind.items()},
         grid_entry_unmatched_bytes=len(foot_by_kind['grid']-all_foot),
         pointer_grid_observations={pc:sorted({r['base'] for r in grid_rows if r['pc']==pc})
                                  for pc in ('0x043BE0','0x062878','0x062538')},
         scope='Observed effective source bases and actual host line-F pair-read union; not distinct allocated tables, full bounds, semantic coverage, or hardware validation.')
    out.mkdir(parents=True,exist_ok=True)
    with (out/'table_replay_observations.json.gz').open('wb') as f:
        with gzip.GzipFile(filename='',fileobj=f,mode='wb',mtime=0) as z:
            z.write(json.dumps(dict(suites=suite_info,rows=records),separators=(',',':')).encode())
    with (out/'table_access_footprints.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(output[0]),lineterminator='\n');w.writeheader();w.writerows(output)
    (out/'table_replay_inventory.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps({k:v for k,v in summary.items() if k!='suites'},indent=2))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('work',type=Path);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();combine(a.work,a.out)
