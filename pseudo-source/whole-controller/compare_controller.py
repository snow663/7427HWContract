"""Real BMHM dispatcher vs canonical C: first persistent joined-domain probe.

No callee substitution, peer-state copying or per-pass memory reset. The
semantic boundary is before the resident RTI at 7A84, after an admitted
dispatcher pass (including pending catch-up). The next pass is independently
admitted by the fixture; no claim about native interrupt timing is made.
"""
from pathlib import Path
import argparse
import json
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'pseudo-source/tests'))
sys.path.insert(0,str(ROOT/'tools/audit'))
from slot_rom_replay import ROM, IMAGE, CPU, FixtureMemory
from dual_bin import Adapter, Snapshot, Output, Stimulus, compare
from empirical_inputs import load as load_empirical, TAGS

def device(a):
    return a==0x0f00 or 0x3000<=a<0x3070 or 0x3fc0<=a<0x4000

def allowed(a):
    return a<0x400 or 0x800<=a<0x900 or device(a) or a>=0x4000 or a in (0x1800,0x1801)

def state(raw):
    assert len(raw)==0x4b0
    return tuple((f'{a:04X}',v) for a,v in zip((*range(0x3b0),*range(0x800,0x900)),raw))

def outputs(rows):
    return tuple(Output(f'{a:04X}',f'write{width}',v,width) for a,width,v in rows)

class Memory(FixtureMemory):
    def __init__(self,initial):
        super().__init__(ROM)
        self.mem[:]=initial
        self.events=[]
        self.empirical={}
    def read8(self,a):
        a&=65535
        if not allowed(a):raise ValueError(f'unmodeled read {a:04X}')
        if self.empirical:
            control=self.mem[0x3030]&0x7f
            mux=(self.mem[0x3008]>>3)&7
            if control==0x14 and 0x3031<=a<=0x3033:
                return self.empirical[f'{0x10000+a-0x3031:X}']
            if a==0x3034 and ((control==1 and mux==2) or (control==0x11 and mux==1)):
                return self.empirical['10003']
        return super().read8(a)
    def read16(self,a):
        return self.read8(a)<<8|self.read8(a+1)
    def write8(self,a,v):
        a&=65535;v&=255
        if not allowed(a) or a>=0x4000 or a in (0x1800,0x1801):
            raise ValueError(f'unmodeled write {a:04X}')
        self.mem[a]=v
        if device(a):self.events.append((a,8,v))
    def write16(self,a,v):
        a&=65535;v&=65535
        if not allowed(a) or not allowed(a+1) or a>=0x3fff or a in (0x1800,0x1801):
            raise ValueError(f'unmodeled word write {a:04X}')
        self.mem[a:a+2]=v.to_bytes(2,'big')
        if device(a):self.events.append((a,16,v))

class Factory:
    def __init__(self,initial):
        self.memory=Memory(initial)
        self.cpu=CPU(self.memory)
        self.identity={'implementation':'actual committed BMHM HC11 instructions',
                       'checkpoint':'7A84 before RTI','device':'fixed logical register samples'}
        self.cpu.s.sp=0x3f6
        self.cpu.s.ccr=0xc0
    def mutable_state_ids(self):return {id(self.memory),id(self.memory.mem),id(self.cpu),id(self.memory.events),id(self.memory.empirical)}
    def initial(self):
        return state(self.memory.mem[:0x3b0]+self.memory.mem[0x800:0x900])
    def advance(self,stimulus,limit):
        mem,cpu=self.memory,self.cpu
        mem.events.clear()
        for key,value in stimulus.inputs:
            if key in TAGS:
                mem.empirical[key]=value
                continue
            a=int(key,16)
            if not device(a):raise ValueError('external stimuli must be device channels')
            mem.mem[a]=value
        cpu.s.pc=0x7989
        cpu.s.ccr&=~0x10
        entry_sp=cpu.s.sp
        reason='instruction budget'
        for n in range(limit):
            if cpu.s.pc==0x7a84:
                if cpu.s.sp!=entry_sp:
                    reason='unbalanced dispatcher stack';break
                return Snapshot('dispatcher_complete',True,'',outputs(mem.events),self.initial()+(('irq_masked',int(bool(cpu.s.ccr&0x10))),),
                                {'pc':f'{cpu.s.pc:04X}','instructions':n,'masked':bool(cpu.s.ccr&0x10)})
            if cpu.s.pc<0x7100:
                reason=f'external or unmapped execution {cpu.s.pc:04X}';break
            cpu.step()
        return Snapshot('',False,reason,outputs(mem.events),self.initial(),{'pc':f'{cpu.s.pc:04X}'})

class Host:
    def __init__(self,executable,image):
        self.proc=subprocess.Popen([executable,str(image)],stdin=subprocess.PIPE,
                                   stdout=subprocess.PIPE,text=True)
        self.first=self.read()
        self.identity={'implementation':'canonical host C pcm_dispatcher',
                       'checkpoint':'successful dispatcher return',
                       'device':'fixed logical register samples',
                       'owner_map':'union of existing fixture maps, not fully qualified'}
    def mutable_state_ids(self):return {id(self.proc),id(self.first)}
    def read(self):
        line=self.proc.stdout.readline()
        if not line:raise RuntimeError(f'host stopped; return={self.proc.poll()}')
        return json.loads(line)
    def initial(self):return state(bytes.fromhex(self.first['state']))
    def advance(self,stimulus,limit):
        # Host steps are bounded by subprocess timeout in the parent CI;
        # nonreturn cannot count as completion. No target cycle claim.
        fields=[str(len(stimulus.inputs))]
        for key,value in stimulus.inputs:fields.extend((str(int(key,16)),str(value)))
        self.proc.stdin.write(' '.join(fields)+'\n');self.proc.stdin.flush()
        row=self.read()
        ok=row['status']==0
        return Snapshot('dispatcher_complete' if ok else '',ok,
                        '' if ok else f"C status {row['status']}; task {row['unresolved']}",
                        outputs(row['events']),state(bytes.fromhex(row['state']))+(('irq_masked',int(bool(row['masked']))),),
                        {'status':row['status'],'unresolved':row['unresolved'],'masked':bool(row['masked'])})
    def close(self):
        if self.proc.poll() is None:
            self.proc.terminate()
        try:self.proc.wait(timeout=2)
        except subprocess.TimeoutExpired:self.proc.kill();self.proc.wait()

def run(binary,scenario,epochs,directory,empirical=None):
    initial=bytearray(IMAGE)
    # Explicit fixture post-boot starting state, not a simulated reset.
    # 1800 signature absent, no optional code or callbacks.
    initial[2]=0x0f
    initial[0x1a]=0x20 if scenario=='alternate' else 0
    initial[0x303f]=0x0b
    initial[0x3034]=128
    initial[0x3031]=96
    initial[0x3032]=96
    initial[0x3033]=96
    initial[0x5f:0x61]=(0x4000).to_bytes(2,'big')
    path=directory/'initial.bin';path.write_bytes(initial)
    left=Factory(initial);right=Host(binary,path)
    try:
        a,b=left.initial(),right.initial()
        if a!=b:
            diffs=[(x,y,z) for (x,y),(_,z) in zip(a,b) if y!=z]
            return {'verdict':'INCONCLUSIVE','completed_epochs':0,'scenario':scenario,
                    'reason':'initial canonical owner projection differs before execution',
                    'initial_differences':diffs}
        stream=tuple(Stimulus(i,i,(('3034',(128+i)%256),('3031',(96+i)%256))) for i in range(epochs))
        if empirical is not None:stream,meta=empirical
        result=compare(left,right,stream,instruction_limit=100000)
        if empirical is not None:result['empirical']=meta
        result['scenario']=scenario
        result['scope_limits']=['post-boot dispatcher only','no asynchronous arrivals',
                                'fixed logical device responses','owner and calibration fixture not fully qualified']
        return result
    finally:right.close()

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('binary')
    parser.add_argument('--epochs',type=int,default=160)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--empirical',type=Path,action='append',default=[])
    parser.add_argument('--start-sample',type=int)
    parser.add_argument('--period-us',type=int,default=10000)
    args=parser.parse_args()
    if not 1<=args.epochs<=1000:parser.error('epochs must be 1..1000')
    args.out.mkdir(parents=True,exist_ok=True)
    reports=[]
    jobs=[(s,None,s) for s in ('alternate','ordinary')] if not args.empirical else [
        ('ordinary',load_empirical(path,args.period_us,args.epochs,args.start_sample),path.stem)
        for path in args.empirical]
    for scenario,empirical,label in jobs:
        with tempfile.TemporaryDirectory() as tmp:
            result=run(args.binary,scenario,args.epochs,Path(tmp),empirical)
        (args.out/f'{label}.json').write_text(json.dumps(result,indent=2)+'\n')
        print(label,result['verdict'],result['completed_epochs'],flush=True)
        if result.get('first_divergence'):
            failure=result['first_divergence']
            print('first divergence:',failure['category'],'epoch',failure['epoch'],flush=True)
            left,right=failure['evidence']['left'],failure['evidence']['right']
            ls,rs=dict(left['state']),dict(right['state'])
            print('retained differences:',[(k,v,rs.get(k)) for k,v in ls.items() if rs.get(k)!=v][:40],flush=True)
            for side in ('left','right'):
                print(side,'diagnostics',failure['evidence'][side]['diagnostics'],flush=True)
            if left['outputs']!=right['outputs']:
                print('ROM ordered outputs:',left['outputs'][:30],flush=True)
                print('C ordered outputs:',right['outputs'][:30],flush=True)
        if result.get('reason'):print(result['reason'],flush=True)
        reports.append(result)
    # Red on missing or differing behavior. Never infer whole equivalence from
    # a match in this bounded initial dispatcher domain.
    return 0 if all(x['verdict']=='MATCHED_SCENARIOS' for x in reports) else 1
if __name__=='__main__':sys.exit(main())
