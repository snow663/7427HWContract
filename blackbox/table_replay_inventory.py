"""Observe original-ROM lookup addresses/indices in existing checked fixtures.
Host TBL implementation fetches a pair even for a zero-fraction endpoint.
Recorded read footprints are not inferred allocation sizes, or hardware proof.
"""
import argparse
from collections import defaultdict, Counter
import csv
import hashlib
import importlib
import json
from pathlib import Path
import runpy
import struct
import sys

import execution_coverage as cov
from table_inventory import HEX, signed

ROOT=Path(__file__).resolve().parent
SUITES=('disassemble','airflow','fuel_control','transient_fuel','spark_control','idle_control',
        'idle_memory','idle_oxygen','idle_transient','idle_dfco','idle_adaptive','idle_state',
        'actuator_path','qspi_sensors','speed_fan','vehicle_accessory','diagnostic_manager',
        'accessory_feedback','engine_reference','trace_shutdown_retention','trace_alternate_reset')

def run(suite,rom,out):
    import unicorn as uc
    import replay_reset as boot
    import replay_serial
    from disassemble import grids
    data=cov.donor(rom)
    assert uc.__version__=='2.1.4'
    original=boot.table_instruction
    original_uc=uc.Uc
    original_init=replay_serial.Fixture.__init__
    mode='isolated'
    records={}
    fixtures=Counter()
    # Key = group, kind, callsite/instruction, base, width, stride.
    # Retain exact accessed byte runs and exact integer Q8 buckets, not raw values.
    def observe(key,spans,x=None,y=None):
        if key not in records:records[key]=[0,set(),set(),set(),None,None,None,None]
        r=records[key];r[0]+=1
        for a,z in spans:
            assert 0<=a<z<=len(data),(key,a,z)
            r[1].update(range(a,z))
        for j,n in ((2,x),(3,y)):
            if n is not None:
                r[j].add(n>>8)
                k=4+2*(j-2)
                r[k]=n if r[k] is None else min(n,r[k])
                r[k+1]=n if r[k+1] is None else max(n,r[k+1])
    def tbl(cpu,regs,raw,pc):
        op,ext=struct.unpack_from('>HH',raw,pc)
        am,source=(op>>3)&7,op&7
        w=1<<((ext>>6)&3);x=cpu.reg_read(regs.UC_M68K_REG_D0+(ext>>12))&65535
        base=None
        if am:
            base=cpu.reg_read(regs.UC_M68K_REG_A0+source)
            if am==5:base+=struct.unpack_from('>h',raw,pc+4)[0]
            elif am==6:
                index=struct.unpack_from('>H',raw,pc+4)[0]
                if not index&0x8fff:base+=signed(cpu.reg_read(regs.UC_M68K_REG_D0+(index>>12))&65535,16)
                else:base=None # original handler enforces supported forms
            elif am==7 and source==0:base=struct.unpack_from('>h',raw,pc+4)[0]
            elif am==7 and source==1:base=struct.unpack_from('>I',raw,pc+4)[0]
            elif am!=2:base=None
        # Execute the original implementation first: a failed model is not evidence.
        original(cpu,regs,raw,pc)
        if base is not None and 0<=base<len(raw):
            a=base+(x>>8)*w
            observe((cpu._table_group,'curve',pc,base,w,0),[(a,a+2*w)],x)
    # Scope each Uc fixture class, same scheme as prior coverage.
    def init(self,*args,**kwargs):
        nonlocal mode
        prev=mode;mode='boot_fixture' if any(c.__name__=='ColdBoot' for c in type(self).__mro__) else 'isolated'
        try:original_init(self,*args,**kwargs)
        finally:mode=prev
    def make(*args,**kwargs):
        m=original_uc(*args,**kwargs);group=mode
        wr=m.mem_write
        from unicorn import m68k_const as reg
        def grid_hook(cpu,pc,size,ctx):
            ret=int.from_bytes(cpu.mem_read(cpu.reg_read(reg.UC_M68K_REG_A7),4),'big')
            base=cpu.reg_read(reg.UC_M68K_REG_A0)
            x,y,stride=(cpu.reg_read(reg.UC_M68K_REG_D0+i)&65535 for i in range(3))
            _,w,_=grids.HELPERS[pc]
            if 0<=base<len(data):
                a=base+(y>>8)*stride+(x>>8)*w
                observe((group,'grid',ret-6,base,w,stride),[(a,a+2*w),(a+stride,a+stride+2*w)],x,y)
        def write(a,b):
            if 0<=a<len(data):
                assert a==0 and bytes(b)==data and not hasattr(m,'_table_group')
                m._table_group=group;fixtures[group]+=1
                for pc in grids.HELPERS:m.hook_add(uc.UC_HOOK_CODE,grid_hook,begin=pc,end=pc)
            return wr(a,b)
        m.mem_write=write
        return m

    boot.table_instruction=tbl
    replay_serial.Fixture.__init__=init
    uc.Uc=make
    try:
        if suite in cov.TRACES:
            import reference
            module=importlib.import_module(suite)
            assert reference.table(module.run(data)).splitlines()==(ROOT/cov.TRACES[suite]).read_text().splitlines()
        else:
            sys.argv=[str(ROOT/(suite+'.py')),str(rom)]
            runpy.run_path(sys.argv[0],run_name='__main__')
        assert sum(fixtures.values())>0
        result=[]
        for (group,kind,pc,base,w,stride),r in sorted(records.items()):
            count,foot,xs,ys,xmin,xmax,ymin,ymax=r
            intervals=[]
            for a in sorted(foot):
                if intervals and intervals[-1][1]==a:intervals[-1][1]+=1
                else:intervals.append([a,a+1])
            result.append(dict(suite=suite,group=group,kind=kind,pc=HEX(pc),base=HEX(base),
                element_width=w,stride=stride,visits=count,intervals=intervals,
                x_buckets=sorted(xs),y_buckets=sorted(ys),xmin=xmin,xmax=xmax,ymin=ymin,ymax=ymax))
        out.write_text(json.dumps(dict(suite=suite,fixture_counts=dict(fixtures),rows=result,
            suite_sha256=hashlib.sha256((ROOT/(suite+'.py')).read_bytes()).hexdigest()),separators=(',',':')))
        print('TABLE_REPLAY',suite,len(result),dict(fixtures),flush=True)
    finally:
        boot.table_instruction=original;replay_serial.Fixture.__init__=original_init;uc.Uc=original_uc

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('rom',type=Path);p.add_argument('--worker',choices=SUITES);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=4);p.add_argument('--suites',nargs='+',choices=SUITES,default=list(SUITES))
    a=p.parse_args()
    if a.worker:run(a.worker,a.rom,a.out);return
    a.out.mkdir(parents=True,exist_ok=True)
    from concurrent.futures import ThreadPoolExecutor
    import subprocess
    def task(s):
        dest=a.out/(s+'.json')
        with (a.out/(s+'.log')).open('w') as f:
            subprocess.run([sys.executable,__file__,str(a.rom),'--worker',s,'--out',str(dest)],stdout=f,stderr=subprocess.STDOUT,check=True)
        print(s,'complete',flush=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:list(ex.map(task,a.suites))
if __name__=='__main__':main()
