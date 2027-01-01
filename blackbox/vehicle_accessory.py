"""Black Box VSS capture, accessory input debounce, and real scheduler replay."""
import argparse, hashlib
from itertools import product
from pathlib import Path
from collections import Counter
import reference as ref
from actuator_path import Replay, word, table
from airflow import rounded_blend, s16
from transient_fuel import b,w,ck,reg
from idle_control import bytes_,words,longs,l,frame
from idle_state import IdleBoot

# All speed values raw. FE18 is the modeled TPU host-completion handshake.
CAPTURE=((0x9aac,1),(0x9aaa,2),(0x9aa8,2),(0x9aad,1),(0x9aae,1),(0x9a92,2),(0x9a90,2),(0x9aa2,2),(0x9a8e,2))
def read_fields(f,fields):
    return tuple(f.read(a,n) for a,n in fields)

def capture_reference(data,prior,count,stamp,clock,alternate=False):
    oldcount,oldstamp,elapsed,seen,valid,_,_,_,filtered=prior
    delta=(count-oldcount)&255
    if delta:
        elapsed=(stamp-oldstamp)&65535
        if seen:valid=1
        seen=1
    else:
        age=(clock-oldstamp)&65535
        elapsed=max(elapsed,age)
        if not seen or age>=0xfbd9:seen=valid=0
    rate=min(65535,0x9f5c2*(delta or 1)//elapsed) if valid and elapsed else 0
    rate92=rate if rate>=0x133 else 0
    alt=min(65535,rate*68//25) if alternate else rate
    rate90=alt if alt>=0x133 else 0
    if valid and elapsed:
        intermediate=min(65535,0x1200000*(delta or 1)//word(data,0xf0de))
        raw=min(65535,(intermediate*0x14c0//5)//elapsed)
    else:raw=0
    raw=0 if raw<64 else min(0x9600,raw)
    speed=rounded_blend(filtered,raw,word(data,0xf0ea)//2)
    return count,stamp,elapsed,seen,valid,rate92,rate90,raw,speed if speed>64 else 0

class CaptureReplay(Replay):
    def on_read(self,cpu,access,address,size,value,context):
        if 0xfffe18<=address&0xffffff<0xfffe1c:
            cpu.mem_write(address,bytes(size))
        else:super().on_read(cpu,access,address,size,value,context)

def capture_trials(data):
    f=CaptureReplay(data);rows=[]
    for seen,valid,oldcount,oldstamp,elapsed,delta,span,oldfilter,alternate in product(
            (0,1),(0,1),(0,255),(0,65500),(0,500),(0,1,5,255),(0,40,600,0xfbd8,0xfbd9),(0,65,16000),(0,1)):
        if valid and not seen:continue
        count=(oldcount+delta)&255;stamp=(oldstamp+span)&65535 if delta else oldstamp
        clock=(oldstamp+span)&65535
        prior=(oldcount,oldstamp,elapsed,seen,valid,0,0,0,oldfilter)
        for (a,n),x in zip(CAPTURE,prior):f.put(a,x,n)
        f.put(0xff60,count,2);f.put(0xff62,stamp,2);f.put(0xff80,clock,2)
        f.put(0xa35c,16 if alternate else 0);f.put(0xbb1e,0)
        expected=capture_reference(data,prior,count,stamp,clock,alternate)
        f.call(0x40af6,end=0x40cd4)
        ck(read_fields(f,CAPTURE),expected,f"capture {prior,count,stamp,clock,alternate}")
        rows.append(dict(seen=seen,valid=valid,old_count=oldcount,old_stamp=oldstamp,old_elapsed=elapsed,
            delta=delta,span=span,old_speed=oldfilter,alternate=alternate,count=count,stamp=stamp,
            elapsed=expected[2],new_seen=expected[3],new_valid=expected[4],rate_92=expected[5],
            rate_90=expected[6],unfiltered=expected[7],speed=expected[8]))
    return rows

def speed_state(old,speed):
    if old==0:return 2 if speed>0x180 else int(speed>=0x8d)
    if speed<=0x80:return 0
    if old==1:return 2 if speed>0x180 else 1
    return 2 if speed>=0x180 else 1

def state_trials(data):
    f=Replay(data);rows=[]
    for old,speed in product(range(3),(0,0x7f,0x80,0x81,0x8c,0x8d,0x8e,0x17f,0x180,0x181,0x9600)):
        f.put(0x9aaf,old);f.put(0x9a8e,speed,2)
        f.call(0x40da4,end=0x40de6)
        predicted=speed_state(old,speed)
        ck(f.cpu.reg_read(f.reg.UC_M68K_REG_D1)&255,predicted,"speed state")
        rows.append(dict(old=old,speed=speed,state=predicted))
    return rows

def pid_trials(data):
    f=Replay(data);rows=[]
    for speed in sorted({0,65535,0x9600}|{159*k+delta for k in range(1,257) for delta in (-1,0,1)}):
        f.put(0x9a8e,speed,2)
        reg(f,"A0",0xffdfe8);reg(f,"D1",0)
        kind=f.call(0x634c4,13)&255
        expected=min(255,speed//159)
        ck((kind,b(f,0xdfe8)),(0,expected),"Mode 01 PID 0D")
        rows.append(dict(speed=speed,pid_0d=expected))
    return rows


# Input samples are separate from published request. Retained latch update
# requires a subsequent invocation even when a calibrated deadline is zero.
def request_reference(d,prior,raw,now,feedback=False):
    previous,flag,deadline,published,ever=prior
    if previous!=raw:return raw,int(bool(d)),(now+d)&65535,published,ever
    if flag:return prior
    return previous,flag,deadline,raw,(ever if feedback else int(bool(ever or raw)))

def debounce_trials(data):
    f=Replay(data);rows=[]
    for previous,flag,published,ever,raw,now in product((0,1),(0,1),(0,1),(0,1),(0,1),(0,65535)):
        f.put(0xc004,raw)
        bytes_(f,((0xaca0,previous),(0x9bf7,flag),(0xac9d,published),(0xaca3,ever)))
        words(f,((0x9bd0,now),(0x9be0,1234)))
        prior=(previous,flag,1234,published,ever)
        frame(f)
        f.call(0x371fc,end=0x3723e)
        expected=request_reference(word(data,0xb9e0),prior,raw,now)
        fields=((0xaca0,1),(0x9bf7,1),(0x9be0,2),(0xac9d,1),(0xaca3,1))
        ck(read_fields(f,fields),expected,"request debounce")
        rows.append(dict(previous=previous,pending=flag,published=published,ever=ever,raw=raw,now=now,
                  sample=expected[0],timer=expected[1],deadline=expected[2],request=expected[3],seen_request=expected[4]))
    return rows

def deadline_trials(data):
    f=Replay(data);rows=[]
    # The timer worker's exact-equality compare (not >=) covers all 15 slots.
    for now,offset in product((0,100,65535),(0,1,2,3,14,15)):
        f.put(0x9bd0,now,2)
        for i in range(15):
            f.put(0x9bd2+2*i,(now+1+(i-offset))&65535,2)
            f.put(0x9bf0+i,1)
        f.call(0x5870c,end=0x58736)
        ck(w(f,0x9bd0),(now+1)&65535,"accessory clock")
        mask=sum(b(f,0x9bf0+i)<<i for i in range(15))
        expected=0x7fff^(1<<offset) if offset<15 else 0x7fff
        ck(mask,expected,"deadline slots")
        rows.append(dict(now=now,matching_slot=offset,next_clock=w(f,0x9bd0),flags=mask))
    return rows

def feedback_trials(data):
    f=Replay(data);rows=[]
    for previous,flag,published,raw,now in product((0,1),(0,1),(0,1),(0,1),(0,65535)):
        f.put(0xc004,raw<<7)
        bytes_(f,((0xaca1,previous),(0x9bf8,flag),(0x9bc9,published),(0x9bc8,0),(0xaca8,0)))
        words(f,((0x9bd0,now),(0x9be2,1234)))
        frame(f);f.call(0x3723e,end=0x372d4)
        expected=request_reference(word(data,0xf0ac),(previous,flag,1234,published,0),raw,now,True)[:4]
        ck(read_fields(f,((0xaca1,1),(0x9bf8,1),(0x9be2,2),(0x9bc9,1))),expected,"feedback debounce")
        rows.append(dict(previous=previous,pending=flag,published=published,raw=raw,now=now,
            sample=expected[0],timer=expected[1],deadline=expected[2],feedback=expected[3]))
    return rows

def engagement_trials(data):
    rows=[]
    # Original 2-tick clock, 8-tick control and airflow workers in order.
    # Only this bounded sequence seeds the run/temperature/RPM interlocks.
    for scenario,ect,rpm,age_case,high in (
            ("normal",100,3000,1,0),("age_equal",100,3000,0,0),
            ("ect_limit",216,3000,1,0),("ect_over",217,3000,1,0),
            ("rpm_limit",100,25600,1,0),("rpm_over",100,25601,1,0),
            ("high_voltage",100,3000,1,1)):
        f=Replay(data)
        threshold=2*table(data,0xb9e2,min(0xb00,ect*64//5))
        age=threshold+age_case
        bytes_(f,((0x9a96,1),(0x9d51,1),(0xbe84,ect),(0x99c7,128),(0xaca5,1),
                  (0xa54e,0),(0x9c92,50),(0x9ca9,high)))
        words(f,((0x9a94,rpm),(0x9bd0,0)))
        longs(f,((0x9a98,age),(0xce86,0xffdf00)))
        f.put(0xdf0a,8,2)
        request=(0,0,0,0,0);prepare=output=release=0;on_due=off_due=None
        for i in range(140):
            now=i+1;raw=int(i<80)
            f.call(0x5870c)
            if request[1] and now==request[2]:
                request=request[0],0,*request[2:]
            if high:output=0
            if i%4:continue
            f.put(0xc004,raw);f.put(0x9d6c,i*2,4)
            request=request_reference(word(data,0xb9e0),request,raw,now)
            allowed=bool(request[3] and age>threshold and ect<=data[0xb9bd] and rpm<=word(data,0xf0aa) and not high)
            previous_load=b(f,0x98c3)
            if output:
                if not request[3] or ect>=data[0xb9bc] or high:
                    if not release:
                        release=1;prepare=0;off_due=now+word(data,0xb9b8)
                    elif now>=off_due:output=0
            elif allowed:
                if prepare:
                    if now>=on_due:output=1
                else:
                    release=0;prepare=1;on_due=now+word(data,0xb9ba)
            else:prepare=0
            f.call(0x371f4)
            ck((b(f,0xac9d),b(f,0x9bca),b(f,0x9bc8),b(f,0x9bcb),int(bool(b(f,0x9d5c)&8))),
               (request[3],prepare,output,release,output),f"engagement {scenario} {i}")
            f.call(0x46be2)
            load=int(bool((prepare or output) and not(output and release)))
            ck(b(f,0x98c3),load,"coordinated accessory load")
            if load and not previous_load:
                ck(s16(w(f,0x98c0)),table(data,0xc192,800),"pre-engage airflow")
            if previous_load and not load:
                ck(s16(w(f,0x98c0)),-table(data,0xc172,800),"release airflow")
            rows.append(dict(scenario=scenario,clock=now,raw=raw,age=age,age_threshold=threshold,ect=ect,rpm=rpm,
                high_voltage=high,request=request[3],prepare=prepare,output=output,release=release,
                load=load,accessory_air=s16(w(f,0x98c0)),inhibit=b(f,0x98c2)))
    ref.require(any(r["output"] for r in rows if r["scenario"]=="normal"),"engage absent")
    return rows


class VehicleBoot(IdleBoot):
    def __init__(self,data):
        self.capture=(0,0,0);self.raw_request=0;self.raw_feedback=0
        self.capture_prediction=None;self.request_prediction=None;self.state_prediction=None
        self.vehicle_checks=Counter()
        super().__init__(data)
    def on_read(self,cpu,access,address,size,value,context):
        super().on_read(cpu,access,address,size,value,context)
        a=address&0xffffff
        if self.pc()==0x40b12 and a==0xffff80:
            ck(size,2,"capture clock width")
            cpu.mem_write(address,self.capture[2].to_bytes(2,"big"))
        elif self.pc()==0x40b1a and a==0xffff60:
            ck(size,4,"capture counter and timestamp width")
            cpu.mem_write(address,bytes((0,self.capture[0]))+self.capture[1].to_bytes(2,"big"))
        elif a==0xffc004 and size==1:
            # Only model two read lanes; leave the other latch bits as written.
            cpu.mem_write(address,bytes(((b(self,0xc004)&0x7e)|self.raw_request|(self.raw_feedback<<7),)))
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x40af6:
            self.capture_prediction=capture_reference(self.data,read_fields(self,CAPTURE),*self.capture,bool(b(self,0xa35c)&16))
        elif pc==0x40cd4:
            ck(read_fields(self,CAPTURE),self.capture_prediction,"scheduled capture")
            self.capture_prediction=None;self.vehicle_checks["capture"]+=1
        elif pc==0x65916:
            ck(b(self,0x8802),b(self,0x9d5c),"accessory output latch publication")
            self.vehicle_checks["latch"]+=1
        elif pc==0x40da4:
            self.state_prediction=speed_state(b(self,0x9aaf),w(self,0x9a8e))
        elif pc==0x40de6:
            ck(cpu.reg_read(self.reg.UC_M68K_REG_D1)&255,self.state_prediction,"scheduled speed class")
            self.vehicle_checks["state"]+=1;self.state_prediction=None
        elif pc==0x371fc:
            prior=read_fields(self,((0xaca0,1),(0x9bf7,1),(0x9be0,2),(0xac9d,1),(0xaca3,1)))
            self.request_prediction=request_reference(word(self.data,0xb9e0),prior,self.raw_request,w(self,0x9bd0))
        elif pc==0x3723e:
            ck(read_fields(self,((0xaca0,1),(0x9bf7,1),(0x9be0,2),(0xac9d,1),(0xaca3,1))),self.request_prediction,"scheduled request")
            self.request_prediction=None;self.vehicle_checks["request"]+=1

def boot_trials(data):
    f=VehicleBoot(data);f.boot();rows=[]
    count=stamp=clock=0
    for stage,n,motion,request in ((0,600,0,0),(1,100,0,1),(2,100,400,1),(3,100,400,0),(4,120,0,0)):
        for _ in range(n):
            clock=(clock+600)&65535
            if motion:
                count=(count+1)&255;stamp=(stamp+motion)&65535;clock=stamp
            f.capture=count,stamp,clock;f.raw_request=request
            f.tick(1500 if f.round>24 else 0,0,50,70,128)
            rows.append(dict(stage=stage,tick=f.round,count=count,stamp=stamp,clock=clock,raw_request=request,
                age=l(f,0x9a98),ect=b(f,0xbe84),rpm=w(f,0x9a94),detected=b(f,0x9aad),valid=b(f,0x9aae),raw_speed=w(f,0x9aa2),speed=w(f,0x9a8e),
                speed_state=b(f,0x9aaf),input=b(f,0xac9d),feedback=b(f,0x9bc9),prepare=b(f,0x9bca),
                output=b(f,0x9bc8),release=b(f,0x9bcb),load=b(f,0x98c3),accessory_air=s16(w(f,0x98c0)),
                target=w(f,0xa27e),air=w(f,0x992e),admission=b(f,0x98d7),fuel_scale=w(f,0xb4ae),
                capture_checks=f.vehicle_checks["capture"],request_checks=f.vehicle_checks["request"],state_checks=f.vehicle_checks["state"],
                output_shadow=int(bool(b(f,0x9d5c)&8)),output_latch=int(bool(b(f,0x8802)&8)),
                latch_checks=f.vehicle_checks["latch"]))
    ck(bytes(f.cpu.mem_read(0,ref.SIZE)),data,"ROM immutable")
    ref.require(all(x is None for x in (f.capture_prediction,f.request_prediction,f.state_prediction)),"unfinished vehicle checks")
    ck(f.vehicle_checks["state"],f.vehicle_checks["capture"],"speed class coverage")
    ref.require(f.vehicle_checks["capture"]>=f.round and f.vehicle_checks["request"]>=60,"schedule coverage")
    ref.require(any(r["speed"] for r in rows) and rows[-1]["speed"]==0,"motion/timeout absent")
    ref.require(any(r["input"] for r in rows) and rows[-1]["input"]==0,"request transition absent")
    # These are observed software transitions with no internal force. Durations
    # are calibrated counts on the 2-tick clock, expressed in scheduler rounds.
    pre=next(r for r in rows if r["prepare"])
    engaged=next(r for r in rows if r["tick"]>pre["tick"] and r["output"])
    released=next(r for r in rows if r["release"])
    stopped=next(r for r in rows if r["tick"]>released["tick"] and not r["output"])
    ck((engaged["tick"]-pre["tick"],stopped["tick"]-released["tick"]),
       (2*word(data,0xb9ba),2*word(data,0xb9b8)),"scheduled engagement/release")
    ref.require(pre["load"] and not pre["output"] and pre["accessory_air"]>0,"preemptive idle load absent")
    ref.require(not released["load"] and released["output"] and released["accessory_air"]<0,"release air absent")
    ref.require(any(r["output_latch"] for r in rows if r["output"]) and not rows[-1]["output_latch"],"output latch transition absent")
    return rows

TRIALS=(("capture",capture_trials),("state",state_trials),("pid",pid_trials),("debounce",debounce_trials),("deadline",deadline_trials),("feedback",feedback_trials),("engagement",engagement_trials),("boot",boot_trials))
def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"vehicle_accessory_{name}.csv":ref.table(fn(data)) for name,fn in TRIALS}
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path);a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
