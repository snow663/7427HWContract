"""Consolidate original-ROM instruction-entry evidence from existing replays.

Workers run unmodified replay scripts, check their retained reports, and record
per-suite PC membership under scheduler-capable versus isolated fixtures.
No firmware or calibration patching, no external hardware.
"""
import argparse
from collections import Counter
import csv
import hashlib
import importlib
import json
from pathlib import Path
import runpy
import sys

ROOT=Path(__file__).resolve().parent
SIZE=524288
SHA='96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc'
SUITES=('disassemble','replay_serial','replay_reset','replay_security','qspi_inventory',
        'qspi_sensors','actuator_path','engine_reference','airflow','fuel_control',
        'transient_fuel','spark_control','idle_control','idle_memory','idle_oxygen',
        'idle_transient','idle_dfco','idle_adaptive','idle_state','vehicle_accessory',
        'speed_fan','accessory_feedback','diagnostic_manager','trace_delta_latch',
        'trace_shutdown_retention','trace_alternate_reset')
TRACES={'trace_delta_latch':'delta_latch_lifecycle.csv','trace_shutdown_retention':'shutdown_retention.csv',
        'trace_alternate_reset':'alternate_reset.csv'}
# Security formatter replaces these bodies with synthetic RTS at the PC hook.
SECURITY_STUBS={0x61510,0x61bde,0x5fe4c,0x63cc6}

def sha(data):return hashlib.sha256(data).hexdigest()
def donor(path):
    data=path.read_bytes()
    assert len(data)==SIZE and sha(data)==SHA,'wrong donor'
    return data

def worker(suite,rom,out):
    """One process per suite. ROM hooks are installed at its initial load."""
    import unicorn as uc
    import replay_serial
    from replay_serial import Fixture
    from reference import table
    data=donor(rom)
    assert uc.__version__=='2.1.4'
    maps={'scheduler':bytearray(SIZE//2),'isolated':bytearray(SIZE//2)}
    stubbed=set(); odd=set(); instances=Counter()
    mode='isolated'
    original_init=Fixture.__init__
    original_uc=uc.Uc
    def init(self,*args,**kw):
        nonlocal mode
        before=mode
        mode='scheduler' if any(c.__name__=='ColdBoot' for c in type(self).__mro__) else 'isolated'
        try:original_init(self,*args,**kw)
        finally:mode=before
    def make_uc(*args,**kw):
        m=original_uc(*args,**kw)
        group=mode
        bitmap=maps[group]
        was_loaded=False
        wr=m.mem_write
        def visit(cpu,pc,size,ctx):
            if pc&1:
                odd.add(pc)
                return
            if suite=='replay_security' and pc in SECURITY_STUBS:
                stubbed.add(pc)
                return
            bitmap[pc>>1]=1
        def write(a,b):
            nonlocal was_loaded
            if 0<=a<SIZE:
                assert not was_loaded and a==0 and bytes(b)==data,'ROM modification or non-donor fixture'
                wr(a,b)
                was_loaded=True
                instances[group]+=1
                m.hook_add(uc.UC_HOOK_CODE,visit,begin=0,end=SIZE-1)
                return
            wr(a,b)
        m.mem_write=write
        return m
    Fixture.__init__=init
    uc.Uc=make_uc
    try:
        if suite in TRACES:
            module=importlib.import_module(suite)
            rows=module.run(data)
            expected=(ROOT/TRACES[suite]).read_text()
            assert table(rows).splitlines()==expected.splitlines(),'retained trace mismatch'
        else:
            sys.argv=[str(ROOT/(suite+'.py')),str(rom)]
            # qspi_sensors defaults to one process; otherwise hooks would not
            # aggregate its child maps in this worker.
            runpy.run_path(sys.argv[0],run_name='__main__')
        assert not odd and sum(instances.values())>0,(suite,odd,instances)
        result={'suite':suite,'fixture_counts':dict(instances),'stubbed_pcs':[f'{p:06X}' for p in sorted(stubbed)],
                'scheduler':maps['scheduler'].hex(),'isolated':maps['isolated'].hex(),
                'checks':'original replay assertions and retained CSV comparisons where supplied'}
        tmp=out.with_suffix('.tmp')
        tmp.write_text(json.dumps(result,separators=(',',':')))
        tmp.rename(out)
        print('COVERAGE',suite,dict(instances),sum(maps['scheduler']),sum(maps['isolated']),flush=True)
    finally:
        Fixture.__init__=original_init
        uc.Uc=original_uc

def combine(rom,work,out):
    """Merge checked worker PC bitmaps against exact rooted instruction starts."""
    import gzip
    import io
    import disassemble as atlas
    data=donor(rom)
    engine=atlas.decoder()
    code={}
    partition=[]
    with (ROOT/'executable_spans.csv').open() as f:
        for row in csv.DictReader(f):
            a,z=int(row['start'],16),int(row['end_exclusive'],16)
            partition.append((a,z,row['kind']))
            if row['kind']!='decoded_code':continue
            while a<z:
                op=atlas.decode(engine,data,a)
                assert op and a+op.size<=z,(a,z)
                code[a]=op.size
                a+=op.size
            assert a==z
    assert len(code)==77321 and sum(code.values())==281236
    masks={name:[0]*(SIZE//2) for name in ('scheduler','isolated')}
    suites=[]
    outside=set()
    for i,suite in enumerate(SUITES):
        r=json.loads((work/(suite+'.json')).read_text())
        assert r['suite']==suite
        item={k:r[k] for k in ('suite','fixture_counts','stubbed_pcs','checks')}
        item['source_sha256']=sha((ROOT/(suite+'.py')).read_bytes())
        item['bitmap_sha256']={mode:sha(bytes.fromhex(r[mode])) for mode in masks}
        seen=set()
        for mode in masks:
            bitmap=bytes.fromhex(r[mode])
            assert len(bitmap)==SIZE//2 and set(bitmap)<={0,1}
            pcs={a*2 for a,v in enumerate(bitmap) if v}
            item[mode+'_starts']=len(pcs)
            item[mode+'_mapped_starts']=len(pcs&code.keys())
            item[mode+'_mapped_bytes']=sum(code[a] for a in pcs&code.keys())
            seen.update(pcs)
            for a in pcs:masks[mode][a//2]|=1<<i
        item['union_mapped_starts']=len(seen&code.keys())
        item['union_mapped_bytes']=sum(code[a] for a in seen&code.keys())
        outside.update(seen-code.keys())
        suites.append(item)
    scheduled={a for a in code if masks['scheduler'][a//2]}
    isolated={a for a in code if masks['isolated'][a//2]}
    reached=scheduled|isolated
    delta=reached-{a for a,(m,n) in __import__('transfers').old_listing().items() if m=='R'}
    def stats(pcs):
        return dict(instructions=len(pcs),bytes=sum(code[a] for a in pcs))
    assert suites[0]['scheduler_starts']==18290
    assert suites[0]['scheduler_mapped_bytes']==67386
    regions=[]
    for r in json.loads((ROOT/'executable_inventory.json').read_text())['regions']:
        a,z=int(r['start'],16),int(r['end_exclusive'],16)
        group={pc for pc in code if a<=pc<z}
        regions.append(dict(label=r['label'],total=stats(group),reached=stats(group&reached),
                            boot_fixture=stats(group&scheduled),isolated_only=stats((group&isolated)-scheduled),
                            unreached=stats(group-reached)))
    gaps=[];start=end=None;n=0
    for a,w in sorted(code.items()):
        if a in reached:
            if start is not None:gaps.append((start,end,n));start=end=None;n=0
            continue
        if start is None or a!=end:
            if start is not None:gaps.append((start,end,n))
            start=a;n=0
        end=a+w;n+=1
    if start is not None:gaps.append((start,end,n))
    def hx(a):return f'0x{a:06X}'
    with (ROOT/'disassembly/entries.csv').open() as f:
        entries=list(csv.DictReader(f))
    missed=[r for r in entries if int(r['pc'],16) in code and int(r['pc'],16) not in reached]
    missed.sort(key=lambda r:(-int(r['call_sites']),int(r['pc'],16)))
    unmatched=[]
    for a in sorted(outside):
        kind=next((k for lo,hi,k in partition if lo<=a<hi),'out-of-file')
        op=atlas.decode(engine,data,a)
        unmatched.append(dict(pc=hx(a),partition=kind,decoded_width=op.size if op else None,
            boot_fixture_mask=f"{masks['scheduler'][a//2]:07X}",isolated_mask=f"{masks['isolated'][a//2]:07X}"))
    summary=dict(rom_sha256=SHA,rom_bytes=SIZE,decoder='Capstone 5.0.7 with CPU32 table decoder',
        emulator='Unicorn 2.1.4 with existing original-ROM fixtures',
        mapped=stats(code),quiet_replay=dict(instructions=18290,bytes=67386),
        boot_fixture=stats(scheduled),isolated_fixture=stats(isolated),
        isolated_only=stats(isolated-scheduled),observed_union=stats(reached),
        newly_observed_over_quiet=stats(delta),unreached=stats(code.keys()-reached),
        unmatched_observations=unmatched,unreached_intervals=len(gaps),regions=regions,
        suite_order=list(SUITES),suites=suites,unreached_atlas_entries=len(missed),
        priority_entry_candidates=[dict(pc=r['pc'],label=r['label'],call_sites=int(r['call_sites'])) for r in missed[:25]],
        scope='Instruction-entry reach only; boot-capable fixtures may include isolated direct calls. Includes host-modeled CPU32 operations and stop boundaries; excludes known simulated security stubs. Not semantic or physical validation.')
    out.mkdir(parents=True,exist_ok=False)
    (out/'execution_coverage.json').write_text(json.dumps(summary,indent=2)+'\n')
    with (out/'execution_pc_map.csv.gz').open('wb') as raw:
        with gzip.GzipFile(filename='',fileobj=raw,mode='wb',mtime=0) as zipped:
            with io.TextIOWrapper(zipped,encoding='utf-8',newline='') as f:
                w=csv.writer(f,lineterminator='\n')
                w.writerow(('pc','width','boot_fixture_mask','isolated_mask'))
                for a,n in sorted(code.items()):
                    w.writerow((hx(a),n,f"{masks['scheduler'][a//2]:07X}",f"{masks['isolated'][a//2]:07X}"))
    with (out/'execution_unreached.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow(('start','end_exclusive','instructions','bytes'))
        for a,z,n in gaps:w.writerow((hx(a),hx(z),n,z-a))
    print(json.dumps({k:summary[k] for k in ('mapped','quiet_replay','boot_fixture','isolated_fixture','isolated_only','observed_union','newly_observed_over_quiet','unreached','unmatched_observations','unreached_intervals','unreached_atlas_entries','priority_entry_candidates')},indent=2))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('rom',type=Path);p.add_argument('--worker',choices=SUITES)
    p.add_argument('--work',type=Path)
    p.add_argument('--out',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=4)
    p.add_argument('--combine-only',action='store_true',help='merge workers from the same checked run without launching missing suites')
    a=p.parse_args()
    if a.worker:
        worker(a.worker,a.rom,a.out)
        return
    if not a.work:
        p.error('--work is required for suite collection/combination')
    if a.combine_only:
        combine(a.rom,a.work,a.out)
        return
    a.work.mkdir(parents=True,exist_ok=False)
    from concurrent.futures import ThreadPoolExecutor
    import subprocess
    def run(s):
        path=a.work/(s+'.json')
        with (a.work/(s+'.log')).open('w') as f:
            subprocess.run([sys.executable,str(Path(__file__).resolve()),str(a.rom.resolve()),
                 '--worker',s,'--out',str(path.resolve())],stdout=f,stderr=subprocess.STDOUT,check=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as exe:
        list(exe.map(run,SUITES))
    combine(a.rom,a.work,a.out)
if __name__=='__main__':main()
