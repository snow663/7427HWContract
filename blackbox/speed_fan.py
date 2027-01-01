"""Black Box speed-dependent TPU output, P0500 monitor, and cooling outputs."""
import argparse, hashlib
from pathlib import Path
from itertools import product
from collections import Counter
import reference as ref
from actuator_path import Replay, word
from transient_fuel import b,w,ck,reg
from idle_control import bytes_,words,longs,frame
from vehicle_accessory import CaptureReplay, VehicleBoot, read_fields, speed_state

# Capture the original peripheral write order; TPU host request completion
# remains the existing synthetic read-to-clear hardware model.
OUTPUT_FIELDS=((0x9aaf,1),(0xfe14,4),(0xff12,2),(0xff04,4),(0xfe21,1),(0x9d5e,1),(0xc002,1))
class OutputReplay(CaptureReplay):
    def __init__(self,data):
        self.output_writes=[]
        super().__init__(data)
    def on_write(self,cpu,access,address,size,value,context):
        super().on_write(cpu,access,address,size,value,context)
        a=address&65535
        if a in (0xfe14,0xfe18,0xff12,0xff04,0xfe21,0x9d5e,0xc002,0x9aaf):
            self.output_writes.append((a,size,value&((1<<(8*size))-1)))

def output_reference(d,prior,speed):
    old,seq,period,pair,status,shadow,latch=prior
    state=speed_state(old,speed);events=[]
    def put(a,n,v):events.append((a,n,v))
    if state==1:
        seq &= 0x3fffffff;put(0xfe14,4,seq)
    elif state==2 and old!=2:
        seq=(seq&0x3fffffff)|0x40000000;put(0xfe14,4,seq)
    elif state==0:
        shadow &= 0xdf;latch=shadow
        put(0x9d5e,1,shadow);put(0xc002,1,latch)
    if state!=2 or old!=2:
        period=min(32767,0x4ab333//speed) if state and speed else 0
        put(0xff12,2,period)
        if period and status&2:
            put(0xfe18,4,int.from_bytes(d[0x238e6:0x238ea],"big"))
            status &= 0xfd;put(0xfe21,1,status)
    pair=(period<<16)|((period*2)&65535);put(0xff04,4,pair)
    if old==0 and state:
        put(0xfe18,4,int.from_bytes(d[0x238e2:0x238e6],"big"))
        shadow|=32;latch=shadow;put(0x9d5e,1,shadow);put(0xc002,1,latch)
    put(0x9aaf,1,state)
    return (state,seq,period,pair,status,shadow,latch),events

def output_trials(d):
    f=OutputReplay(d);rows=[]
    for old,speed,seq,period,status,shadow in product(range(3),
      (0,128,129,140,141,149,150,255,383,384,385,1000,38400),
      (0xabcdef01,0x12345678),(123,32767),(0x80,0x82),(0x84,0xa4)):
        prior=(old,seq,period,0xdeadbeef,status,shadow,0x5a)
        for (a,n),v in zip(OUTPUT_FIELDS,prior):f.put(a,v,n)
        f.put(0x9a8e,speed,2);f.put(0xfe18,0,4);frame(f)
        f.cpu.reg_write(f.reg.UC_M68K_REG_SR,0x2300)
        f.output_writes.clear()
        expected,writes=output_reference(d,prior,speed)
        f.call(0x40da4,end=0x40e56)
        ck(read_fields(f,OUTPUT_FIELDS),expected,"speed output")
        ck(f.output_writes,writes,"speed output write order")
        ck(f.cpu.reg_read(f.reg.UC_M68K_REG_SR)&0x2700,0x2300,"TPU IPL restore")
        rows.append(dict(old=old,speed=speed,seq_before=seq,period_before=period,status_before=status,shadow_before=shadow,
            state=expected[0],seq=expected[1],period=expected[2],pair=expected[3],status=expected[4],
            shadow=expected[5],latch=expected[6],writes=" ".join(f"{a:04X}:{n}:{v:0{n*2}X}" for a,n,v in writes)))
    return rows

# Two monitor counters, and the distinct DTC manager call admission.
def diagnostic_reference(d,fail,passed,speed,map_,ect,rpm,tps,group,status):
    limit=d[0xf0ec]*16
    if group or speed>word(d,0xf0ee):passed=min(65535,passed+1)
    elif (map_<word(d,0xf0f0) and ect>=d[0xf0f2] and
          word(d,0xf0f4)<rpm<word(d,0xf0f6) and fail<limit and tps<d[0xf0f8]):
        fail=min(65535,fail+1)
    else:fail=passed=0
    action="none"
    if fail>=limit and not status&64:action="fail";fail=passed=0
    elif passed>=limit:action="pass";fail=passed=0
    return fail,passed,action

class DiagnosticReplay(Replay):
    def __init__(self,d):
        import unicorn as uc
        super().__init__(d)
        self.calls=[]
        self.cpu.hook_add(uc.UC_HOOK_CODE,self.observe,begin=0x53b4c,end=0x53b4c)
        self.cpu.hook_add(uc.UC_HOOK_CODE,self.observe,begin=0x60da8,end=0x60da8)
    def observe(self,cpu,pc,size,ctx):
        self.calls.append(("fail" if pc==0x53b4c else "pass",cpu.reg_read(self.reg.UC_M68K_REG_D0)&255))

def seed_dtc(f,status,master=1,lock=0,override=0,override_admit=0):
    bytes_(f,((0xba8a,status),(0xbc16,master),(0xa789,lock),
              (0xa9e8,override),(0xa9f3,override_admit),(0xa74f,int(bool(status&64))),(0xa751,int(bool(status&64))),
              (0xa750,0),(0xa771,int(bool(status&64))),(0xbb36,1),(0xa74e,0)))
    f.put(0xbb2e,0x80 if status&64 else 0)
    # Clear actual retained snapshot slots for independent trials.
    f.cpu.mem_write(0xffbb38,bytes(216))

def diagnostic_trials(d):
    ck(word(d,0x21fce+4*0x45),0x0500,"P0500 mapping")
    ck(d[0xa5d4+0x45],0,"P0500 ROM classification")
    f=DiagnosticReplay(d);rows=[]
    # Cross all exact threshold edges with both prior-counter cases and active status.
    profiles=[(speed,mp,ect,rpm,tps,group) for speed,mp,ect,rpm,tps,group in product(
        (0,256,257),(4095,4096),(133,134),(7168,7169,22527,22528),(7,8),(0,1))]
    for (speed,mp,ect,rpm,tps,group),(fail,passed),status in product(profiles,((0,0),(799,0),(799,799),(800,0),(65535,65535)),(0,0x64)):
        seed_dtc(f,status)
        f.put(0xbb2f,2 if group else 0)
        words(f,((0x9aa4,fail),(0x9aa6,passed),(0x9a8e,speed),(0x9ca0,mp),(0x9a94,rpm)))
        bytes_(f,((0xbe84,ect),(0x9c9c,tps)))
        expected=diagnostic_reference(d,fail,passed,speed,mp,ect,rpm,tps,group,status)
        f.calls.clear()
        f.call(0x40cd4,end=0x40da4)
        ck((w(f,0x9aa4),w(f,0x9aa6)),expected[:2],"P0500 counters")
        ck(f.calls,[] if expected[2]=="none" else [(expected[2],0x45)],"P0500 manager call")
        s=b(f,0xba8a)
        if expected[2]=="fail":ck(s&0x64,0x64,"P0500 fail and freeze-frame flag")
        elif expected[2]=="pass":ck(s,(status|1)&0xbd,"P0500 pass and active clear")
        else:ck(s,status,"P0500 retained status")
        rows.append(dict(speed=speed,map=mp,ect=ect,rpm=rpm,tps=tps,group=group,fail_before=fail,pass_before=passed,
                         status_before=status,fail=expected[0],passed=expected[1],action=expected[2],status=s))
    return rows

def diagnostic_gates(d):
    f=DiagnosticReplay(d);rows=[]
    for master,lock,override,admit,action in product((0,1),(0,1),(0,1),(0,1),("fail","pass")):
        status=0 if action=="fail" else 0x64
        seed_dtc(f,status,master,lock,override,admit)
        words(f,((0x9aa4,799 if action=="fail" else 0),(0x9aa6,799 if action=="pass" else 0),
                 (0x9a8e,0 if action=="fail" else 257),(0x9ca0,4095),(0x9a94,7169)))
        bytes_(f,((0xbe84,134),(0x9c9c,7),(0xbb2f,0)))
        f.calls.clear();f.call(0x40cd4,end=0x40da4)
        ck(f.calls,[(action,0x45)],"diagnostic gate call")
        ck((w(f,0x9aa4),w(f,0x9aa6)),(0,0),"counter resets even with blocked manager")
        admitted=int(not lock and (action=="pass" or (master and (not override or admit))))
        expected=(0x64 if action=="fail" else 0x25) if admitted else status
        ck(b(f,0xba8a),expected,"diagnostic manager gate")
        rows.append(dict(master=master,lock=lock,override=override,override_admit=admit,action=action,
                         admitted=admitted,status_before=status,status=expected,counter_fail=0,counter_pass=0))
    return rows


def diagnostic_sequence(d):
    f=DiagnosticReplay(d);rows=[]
    seed_dtc(f,0)
    words(f,((0x9aa4,0),(0x9aa6,0),(0x9a8e,0),(0x9ca0,4095),(0x9a94,7169)))
    bytes_(f,((0xbe84,134),(0x9c9c,7),(0xbb2f,0)))
    fail=passed=status=0
    for step in range(1602):
        speed=0 if step<800 else 257
        f.put(0x9a8e,speed,2)
        expected=diagnostic_reference(d,fail,passed,speed,4095,134,7169,7,0,status)
        f.calls.clear();f.call(0x40cd4,end=0x40da4)
        fail,passed,action=expected
        ck((w(f,0x9aa4),w(f,0x9aa6)),(fail,passed),"P0500 chronology")
        ck(f.calls,[] if action=="none" else [(action,0x45)],"P0500 chronology action")
        status=b(f,0xba8a)
        ck(bool(status&64),step>=799 and step<1599,"active fault interval")
        ck(b(f,0xa74f),int(bool(status&64)),"aggregate active count")
        ck(b(f,0xa771),int(bool(status&64)),"group count")
        ck(bool(b(f,0xbb2e)&128),bool(status&64),"group active bit")
        rows.append(dict(step=step+1,speed=speed,fail=fail,passed=passed,action=action,status=status,
                         active_count=b(f,0xa74f),group_count=b(f,0xa771),group_bit=int(bool(b(f,0xbb2e)&128))))
    return rows

# Stock primary external request / speed-qualified output (F0A7 = 1).
# Secondary ECT branch is disabled (F0A8 = 0); never alter ROM to enable it.
FAN_FIELDS=((0xaca2,1),(0x9bf9,1),(0x9be4,2),(0xac9a,1),(0x9bcc,1),(0xacb1,1),
            (0x9bfd,1),(0x9bec,2),(0x9bfe,1),(0x9bee,2),(0x9d5e,1),
            (0x9bcd,1),(0x9bce,1),(0x9d5f,1),(0x9bcf,1))
def fan_reference(d,prior,raw,now,running,speed):
    sample,pending,due,req,out,latch,wait,start,hold,end,shadow,second,prep,shadow2,after=prior
    if sample!=raw:
        sample=raw;delay=word(d,0xf0ac);pending=int(bool(delay));due=(now+delay)&65535
    elif not pending:req=raw
    if not running:out=0;shadow &= 0xfe
    elif out:
        if not hold and (not req or speed>word(d,0xb9fe)):out=0;shadow &= 0xfe
    elif req and speed<word(d,0xba00):
        if latch:
            if not wait:
                out=1;shadow|=1;delay=word(d,0xb9fc);end=(now+delay)&65535;hold=int(bool(delay))
        else:
            latch=1;delay=word(d,0xb9fa);start=(now+delay)&65535;wait=int(bool(delay))
    else:latch=0
    # Disabled secondary output branch is explicit high shadow, not same polarity as primary.
    ck(d[0xf0a7],1,"primary config");ck(d[0xf0a8],0,"secondary config")
    return sample,pending,due,req,out,latch,wait,start,hold,end,shadow,0,0,shadow2|32,after

def fan_trials(d):
    f=Replay(d);rows=[]
    for raw,previous,pending,req,out,latch,wait,hold,running,speed,now in product(
            (0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),
            (0,11519,11520,12800,12801),(0,65535)):
        # Shadow follows old output; seed nonzero secondary state to prove the disabled branch clears it.
        prior=(previous,pending,1234,req,out,latch,wait,2345,hold,3456,0xa4|out,1,1,0x49,1)
        for (a,n),v in zip(FAN_FIELDS,prior):f.put(a,v,n)
        f.put(0x8800,0 if raw else 2);f.put(0x9a96,running);f.put(0x9a8e,speed,2)
        f.put(0x9bd0,now,2);f.put(0xa9e8,0)
        expected=fan_reference(d,prior,raw,now,running,speed)
        f.call(0x3e71a)
        ck(read_fields(f,FAN_FIELDS),expected,"fan worker")
        rows.append(dict(raw=raw,sample_before=previous,pending_before=pending,request_before=req,output_before=out,
                         latch_before=latch,wait_before=wait,hold_before=hold,running=running,speed=speed,clock=now,
                         sample=expected[0],pending=expected[1],debounce_due=expected[2],request=expected[3],
                         output=expected[4],latch=expected[5],wait=expected[6],start_due=expected[7],
                         hold=expected[8],hold_due=expected[9],shadow=expected[10],secondary=expected[11],secondary_prepare=expected[12],secondary_shadow=expected[13]))
    return rows

# Real two-tick timer / sixteen-tick fan worker. Use an advancing real firmware
# counter; do not skip 2400-clock minimum on. Exercise wrap during the hold.
def fan_sequence(d):
    f=Replay(d);rows=[];f.put(0x9bd0,0xfff0,2)
    f.put(0x9a96,1);f.put(0x9d51,1);f.put(0xaca5,1)
    for i in range(2650):
        raw=int(i<100 or 2550<=i<2600)
        speed=0 if i<100 or i>=2500 else 12801
        # Each timer invocation advances one stock accessory clock.
        prior=read_fields(f,FAN_FIELDS);now=(w(f,0x9bd0)+1)&65535
        expected=list(prior)
        for flag,deadline,index in ((0x9bf9,0x9be4,1),(0x9bfd,0x9bec,6),(0x9bfe,0x9bee,8)):
            if now==w(f,deadline):expected[index]=0
        f.call(0x5870c)
        ck(read_fields(f,FAN_FIELDS),tuple(expected),"fan timer expiry")
        if i%8:continue
        f.put(0x8800,0 if raw else 2);f.put(0x9a8e,speed,2)
        target=fan_reference(d,tuple(expected),raw,now,1,speed)
        f.call(0x3e71a);ck(read_fields(f,FAN_FIELDS),target,"fan timed sequence")
        rows.append(dict(step=i,clock=now,raw=raw,speed=speed,request=target[3],output=target[4],
                         latch=target[5],waiting=target[6],hold=target[8],shadow=target[10]))
    ref.require(any(r["output"] for r in rows) and any(r["step"]>2400 and not r["output"] for r in rows),"minimum-on transitions")
    return rows

class FanBoot(VehicleBoot):
    def __init__(self,d):
        self.fan_raw=0;self.fan_checks=Counter()
        self.fan_pending=None;self.output_pending=None;self.monitor_pending=None
        super().__init__(d)
    def on_read(self,cpu,access,address,size,value,context):
        super().on_read(cpu,access,address,size,value,context)
        if address&0xffffff==0xff8800 and size==1:
            cpu.mem_write(address,bytes(((b(self,0x8800)&0xfd)|(0 if self.fan_raw else 2),)))
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x40cd4:
            self.monitor_pending=diagnostic_reference(self.data,w(self,0x9aa4),w(self,0x9aa6),
                w(self,0x9a8e),w(self,0x9ca0),b(self,0xbe84),w(self,0x9a94),b(self,0x9c9c),
                bool(b(self,0xbb2f)&2),b(self,0xba8a))
        elif pc==0x40da4:
            ck((w(self,0x9aa4),w(self,0x9aa6)),self.monitor_pending[:2],"scheduled P0500 monitor")
            self.monitor_pending=None;self.fan_checks["monitor"]+=1
            self.output_pending=output_reference(self.data,read_fields(self,OUTPUT_FIELDS),w(self,0x9a8e))[0]
        elif pc==0x40e56:
            ck(read_fields(self,OUTPUT_FIELDS),self.output_pending,"scheduled speed output")
            self.output_pending=None;self.fan_checks["speed_output"]+=1
        elif pc==0x3e71a:
            self.fan_pending=fan_reference(self.data,read_fields(self,FAN_FIELDS),self.fan_raw,w(self,0x9bd0),b(self,0x9a96),w(self,0x9a8e))
            ref.require(not b(self,0xa9e8),"stock fan path only")
        elif pc==0x3eada:
            ck(read_fields(self,FAN_FIELDS),self.fan_pending,"scheduled fan")
            self.fan_pending=None;self.fan_checks["fan"]+=1
        elif pc==0x6591c:
            ck(b(self,0xc002),b(self,0x9d5e),"scheduled primary output latch")
            self.fan_checks["primary_latch"]+=1
        elif pc==0x65922:
            ck(b(self,0xc004),b(self,0x9d5f),"scheduled secondary output latch")
            self.fan_checks["secondary_latch"]+=1

def scheduled_trials(d):
    f=FanBoot(d);f.boot();rows=[]
    count=stamp=clock=0
    # Begin moving before a request, then let speed decay, assert primary
    # output, return to high speed with request released, finally stop engine.
    stages=((0,72,0,0,1),(1,64,40,0,1),(2,64,40,1,1),
            (3,160,0,1,1),(4,80,40,0,1),(5,160,0,0,0))
    for stage,n,motion,request,run in stages:
        for _ in range(n):
            clock=(clock+600)&65535
            if motion:
                count=(count+1)&255;stamp=(stamp+motion)&65535;clock=stamp
            f.capture=count,stamp,clock;f.fan_raw=request
            f.tick(1500 if run and f.round>24 else 0,0,50,70,128)
            rows.append(dict(stage=stage,tick=f.round,raw_request=request,running=b(f,0x9a96),speed=w(f,0x9a8e),
                speed_state=b(f,0x9aaf),period=w(f,0xff12),period2=w(f,0xff06),
                speed_enable=int(bool(b(f,0x9d5e)&32)),fan_request=b(f,0xac9a),output=b(f,0x9bcc),
                wait=b(f,0x9bfd),hold=b(f,0x9bfe),fan_shadow=int(bool(b(f,0x9d5e)&1)),
                fan_latch=int(bool(b(f,0xc002)&1)),secondary=b(f,0x9bcd),secondary_prepare=b(f,0x9bce),
                secondary_shadow=int(bool(b(f,0x9d5f)&32)),fail=w(f,0x9aa4),passed=w(f,0x9aa6),
                monitor_checks=f.fan_checks["monitor"],speed_checks=f.fan_checks["speed_output"],fan_checks=f.fan_checks["fan"],
                primary_latch_checks=f.fan_checks["primary_latch"],secondary_latch_checks=f.fan_checks["secondary_latch"]))
    ck(bytes(f.cpu.mem_read(0,ref.SIZE)),d,"ROM immutable")
    ref.require(all(getattr(f,x) is None for x in ("fan_pending","output_pending","monitor_pending")),"unclosed scheduled transaction")
    ref.require(any(r["fan_request"] and r["speed"]>=11520 and not r["output"] for r in rows if r["stage"]==2),"high-speed inhibit absent")
    ref.require(any(r["output"] and r["fan_latch"] for r in rows if r["stage"]==3),"fan engage absent")
    ref.require(any(r["output"] and r["hold"] and not r["fan_request"] for r in rows if r["stage"]==4),"minimum-on hold absent")
    ref.require(not rows[-1]["running"] and not rows[-1]["output"] and not rows[-1]["fan_latch"],"engine-stop cleanup absent")
    return rows


TRIALS=(("output",output_trials),("diagnostic",diagnostic_trials),("diagnostic_sequence",diagnostic_sequence),("diagnostic_gates",diagnostic_gates),
        ("fan",fan_trials),("fan_sequence",fan_sequence),("scheduled",scheduled_trials))

def run(d):
    ref.require(len(d)==ref.SIZE and hashlib.sha256(d).hexdigest()==ref.SHA,"wrong donor")
    return {f"speed_fan_{name}.csv":ref.table(fn(d)) for name,fn in TRIALS}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path);a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
