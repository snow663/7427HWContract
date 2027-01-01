"""Aggregate Q8 coordinate bounds as lookup views, not storage allocations."""
import argparse
from collections import defaultdict,Counter
import csv
import json
from pathlib import Path
from table_inventory import ROOT,rows,HEX
import execution_coverage as cov

OK={'local_bound','conditional_shared_bound','conditional_direct_writer_bound'}
def knot(n):return (n+255)//256+1
def pack(rs,out):
    w=csv.DictWriter(out,fieldnames=list(rs[0]),lineterminator='\n');w.writeheader();w.writerows(rs)

def collect(axis=None):
    axis=rows(ROOT/'table_axis_bounds.csv') if axis is None else axis
    inst={r['pc']:r for r in rows(ROOT/'table_instruction_sites.csv')}
    orig=defaultdict(set)
    for r in rows(ROOT/'table_pointer_families.csv'):orig[r['grid_call']].add(r['base'])
    observed=defaultdict(set)
    for r in rows(ROOT/'table_access_footprints.csv'):
        if r['kind']=='grid':observed[r['pc']].add(r['base'])
    fixed=defaultdict(list);grids=defaultdict(list)
    for r in axis:
        (fixed[r['base']] if r['kind']=='curve' else grids[r['pc']]).append(r)
    known={r['base']:r for r in rows(ROOT/'table_known_shapes.csv')}
    roles={r['ram'][2:].lower():r['role'] for r in rows(ROOT/'table_axis_producers.csv')}
    result=[]
    def describe(rs):
        sources={s.split(':')[1] for r in rs for s in r['input_sources'].split(';') if s}
        return ';'.join(k.upper()+': '+roles[k] for k in sorted(sources) if k in roles)
    def vals(rs):
        if not all(r['category'] in OK for r in rs):return None,None,None
        hi=max(int(r['axis_max']) for r in rs)
        seen=[int(r['observed_max']) for r in rs if r['observed_max']!='']
        return hi,max(seen) if seen else None,hi//256+2
    def emit(kind,base,rs,x,y,stride,width,extra,static_bases,seen_bases):
        xhi,xobs,xfetch=vals(x);yhi,yobs,yfetch=vals(y) if y else (0,None,1)
        xkn=knot(xhi) if xhi is not None else None
        ykn=knot(yhi) if yhi is not None else None
        compatible=bool(stride and width and xkn is not None and xkn<=stride//width) if kind=='grid_call' else True
        statuses={r['category'] for r in rs}
        if 'replay_conflict' in statuses:status='replay_conflict'
        elif xhi is None or yhi is None:status='unresolved_coordinate'
        elif not compatible:status='upper_bound_exceeds_stride'
        elif kind=='curve_base' and extra:status='indexed_origin_or_mixed_width'
        elif any(r['category']!='local_bound' for r in rs):status='conditional_envelope'
        else:status='local_envelope'
        eligible=status in ('local_envelope','conditional_envelope')
        logical=(xkn*width if not y else ykn*stride) if eligible else None
        fetch=(xfetch*width if not y else (yfetch-1)*stride+xfetch*width) if eligible else None
        # For alternate grid bases, equality belongs to the call envelope,
        # not necessarily each selected base.
        result.append(dict(kind=kind,base=base,consumer_pcs=';'.join(sorted({r['pc'] for r in rs})),
            static_origin_candidates=';'.join(sorted(static_bases)),observed_effective_bases=';'.join(sorted(seen_bases)),
            nominal_role=';'.join(known[b]['name'] for b in sorted(static_bases) if b in known),
            element_bytes=width or '',row_stride_bytes=stride or '',stride_elements=stride//width if stride and width else '',
            status=status,has_indexed_origin_or_mixed_width=int(extra),x_upper=xhi if xhi is not None else '',
            y_upper=yhi if y and yhi is not None else '',active_columns_upper=xkn if xkn is not None else '',
            rows_upper=ykn if ykn is not None else '',logical_view_envelope_bytes=logical if logical is not None else '',
            pair_fetch_envelope_bytes=fetch if fetch is not None else '',
            zero_weight_neighbor_can_extend_envelope=int(fetch>logical) if logical is not None else '',
            x_observed_knot_budget=knot(xobs) if xobs is not None else '',
            y_observed_knot_budget=knot(yobs) if yobs is not None else '',
            x_knot_budget_tight=int(knot(xobs)==xkn) if xobs is not None and xkn is not None else '',
            y_knot_budget_tight=int(knot(yobs)==ykn) if yobs is not None and ykn is not None else '',
            reviewed_x_sources=describe(x),reviewed_y_sources=describe(y),
            shared_assumptions=';'.join(sorted({s for r in rs for s in r['shared_assumptions'].split(';') if s})),
            scope='Fixed direct callsite union; not allocated extent' if kind=='curve_base' else 'Callsite envelope; alternate origins may differ; not allocated extent'))
    for base,rs in sorted(fixed.items()):
        widths={int(r['element_width']) for r in rs};width=next(iter(widths)) if len(widths)==1 else 0
        indexed=any(inst[r['pc']]['kind']=='rom_indexed_curve' for r in rs)
        emit('curve_base',base,rs,rs,[],0,width,indexed or not width,{base},set())
    for pc,rs in sorted(grids.items()):
        x=[r for r in rs if r['axis']=='x'];y=[r for r in rs if r['axis']=='y']
        assert len(x)==len(y)==1
        stride=int(x[0]['stride'] or 0);width=int(x[0]['element_width'])
        bases={b for b in x[0]['base'].split(';') if b}|orig[pc]
        emit('grid_call',x[0]['base'],rs,x,y,stride,width,False,bases,observed[pc])
    eligible=[r for r in result if r['status'] in ('local_envelope','conditional_envelope')]
    summary=dict(rom_sha256=cov.SHA,views=len(result),curve_base_views=len(fixed),grid_call_views=len(grids),
       curve_status=dict(Counter(r['status'] for r in result if r['kind']=='curve_base')),
       grid_status=dict(Counter(r['status'] for r in result if r['kind']=='grid_call')),
       curve_tight_replayed_knot_budgets=sum(r['kind']=='curve_base' and r['x_knot_budget_tight']==1 for r in eligible),
       grid_tight_replayed_xy_call_budgets=sum(r['kind']=='grid_call' and r['x_knot_budget_tight']==1 and r['y_knot_budget_tight']==1 for r in eligible),
       zero_weight_fetch_envelope_extensions=sum(r['zero_weight_neighbor_can_extend_envelope']==1 for r in eligible),
       scope='Coordinate-derived mathematical upper envelopes; no table allocation or editing ownership assertion.')
    return summary,result

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True);s,rs=collect()
    with (a.out/'table_axis_shapes.csv').open('w',newline='') as f:pack(rs,f)
    (a.out/'table_axis_shapes.json').write_text(json.dumps(s,indent=2)+'\n')
    print(json.dumps(s,indent=2))
