"""Black Box accessory feedback, release/reengagement and stock monitor gates."""
import argparse, hashlib
from pathlib import Path
from itertools import product
from collections import Counter
import reference as ref
from actuator_path import Replay, word, table
from transient_fuel import b,w,ck,reg
from idle_control import bytes_,words,longs,frame
from airflow import s16
from vehicle_accessory import VehicleBoot, read_fields
from speed_fan import DiagnosticReplay

# Published feedback plus timing/counter state; short addresses only.
FEEDBACK=((0xaca1,1),(0x9bf8,1),(0x9be2,2),(0x9bc9,1),(0xaca8,1),
          (0xacac,2),(0xaca9,1),(0x9bf4,1),(0x9bda,2))
def feedback_reference(d,prior,raw,output,clock,output_at,count):
    sample,pending,deadline,published,seen,elapsed,processed,lock,lock_due=prior
    if raw!=sample:
        delay=word(d,0xf0ac)
        return raw,int(bool(delay)),(clock+delay)&65535,published,seen,elapsed,processed,lock,lock_due
    if pending:return prior
    published=raw
    if raw and output and not seen:
        seen=1;elapsed=(clock-output_at)&65535;processed=0
    elif not raw and seen:
        delay=min(65535,count*word(d,0xb9c8))
        lock=int(bool(delay));lock_due=(clock+delay)&65535;seen=0
    return sample,pending,deadline,published,seen,elapsed,processed,lock,lock_due

def feedback_trials(d):
    f=Replay(d);rows=[]
    for sample,pending,published,seen,raw,output,clock,count in product(
        (0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,65535),(0,1,5,255)):
        prior=(sample,pending,1234,published,seen,0xffff,1,1,54321)
        for (a,n),v in zip(FEEDBACK,prior):f.put(a,v,n)
        f.put(0xc004,raw<<7);f.put(0x9bc8,output);f.put(0x9bd0,clock,2)
        f.put(0xacae,65520,2);f.put(0xacaa,count)
        expected=feedback_reference(d,prior,raw,output,clock,65520,count)
        frame(f);f.call(0x3723e,end=0x372d4)
        ck(read_fields(f,FEEDBACK),expected,"feedback timestamp/release lock")
        rows.append(dict(sample=sample,pending=pending,published=published,seen=seen,raw=raw,output=output,clock=clock,
            count=count,next_sample=expected[0],next_pending=expected[1],deadline=expected[2],feedback=expected[3],
            next_seen=expected[4],elapsed=expected[5],processed=expected[6],lock=expected[7],lock_due=expected[8]))
    return rows

# Stock diagnostic block is skipped before counting or calling either manager.
def diagnostic_trials(d):
    ck((d[0xf0b2],d[0xf0b3]),(0,0),"accessory monitor disabled")
    for item,code in ((0x82,0x1543),(0x83,0x1544)):
        ck(word(d,0x21fce+4*item),code,"DTC mapping")
        ck(d[0xa5d4+item],3,"DTC ROM classification")
    f=DiagnosticReplay(d);rows=[]
    fields=((0xacab,1),(0xacaa,1),(0xacac,2),(0xaca9,1),(0xbea8,1),(0xbea9,1),
            (0x9bc8,1),(0x9d5c,1),(0xbb04,1),(0xbb06,1))
    for req,feedback,seen,elapsed,count,cycles,status1,status2 in product(
            (0,1),(0,1),(0,1),(0,120,121,65535),(0,4,5),(0,2,3),(0,0x44),(0,0x44)):
        prior=(9,count,elapsed,seen,cycles,40,1,8,status1,status2)
        for (a,n),v in zip(fields,prior):f.put(a,v,n)
        f.put(0xac9d,req);f.put(0x9bc9,feedback);f.put(0x9a96,0)
        f.calls.clear();f.call(0x372d4,end=0x37454)
        ck(read_fields(f,fields),prior,"stock skip preserves diagnostic state")
        ck(f.calls,[],"stock feedback diagnostic calls")
        rows.append(dict(request=req,feedback=feedback,processed=seen,elapsed=elapsed,count=count,
                         cycles=cycles,status_82=status1,status_83=status2,manager_calls=0))
    return rows

def manager_trials(d):
    # Real helper independently rejects class 3; no synthetic ROM edits.
    f=DiagnosticReplay(d);rows=[]
    for item,master,inhibit,override,admit,status in product(
            (0x82,0x83),(0,1),(0,1),(0,1),(0,1),(0,0x20,0x44)):
        addr=0xba00+2*item
        bytes_(f,((addr,status),(0xbc16,master),(0xa789,inhibit),(0xa9e8,override),(0xa9f3,admit),
                  (0xa74f,7),(0xa751,4),(0xa750,3),(0xa761,2)))
        f.calls.clear();f.call(0x53b4c,item)
        ck(f.calls,[("fail",item)],"direct class-3 call")
        ck((b(f,addr),b(f,0xa74f),b(f,0xa751),b(f,0xa750),b(f,0xa761)),(status,7,4,3,2),"class3 rejected")
        rows.append(dict(item=item,code=f"P{word(d,0x21fce+4*item):04X}",classification=3,master=master,lock=inhibit,
                         override=override,admit=admit,status=status,new_status=b(f,addr),accepted=0))
    return rows

# Normal module-absent control after the diagnostic skip. Dictionary reference
# explicitly preserves fields not assigned on a given path.
CONTROL={
    "out":(0x9bc8,1),"prepare":(0x9bca,1),"release":(0x9bcb,1),"shadow":(0x9d5c,1),
    "release_latch":(0xac9e,1),"overspeed":(0xaca6,1),"rpm_pending":(0x9bf2,1),"rpm_due":(0x9bd6,2),
    "wot":(0xac9b,1),"wot_once":(0xac9f,1),"wot_pending":(0x9bf5,1),"wot_due":(0x9bdc,2),
    "prepare_pending":(0x9bf0,1),"prepare_due":(0x9bd2,2),"release_pending":(0x9bf1,1),"release_due":(0x9bd4,2),
    "cooldown":(0x9bf6,1),"cooldown_due":(0x9bde,2),"engaged_once":(0xaca4,1),"engaged_at":(0xacae,2),
    "age_seen":(0xaca7,1),"after_count":(0xa54a,2),"after_flags":(0xa54f,1)
}
def get(f,fields):return {k:f.read(a,n) for k,(a,n) in fields.items()}
def put(f,fields,values):
    for k,v in values.items():
        a,n=fields[k];f.put(a,v,n)

def set_timer(s,pending,due,clock,delay):
    s[pending]=int(bool(delay));s[due]=(clock+delay)&65535

def control_inputs(f):
    return dict(clock=w(f,0x9bd0),age=f.read(0x9a98,4),ect=b(f,0xbe84),rpm=w(f,0x9a94),
        speed=w(f,0x9a8e),tps=b(f,0x9c9c),request=b(f,0xac9d),feedback=b(f,0x9bc9),
        high=b(f,0x9ca9),running=b(f,0x9a96),power=b(f,0x9d51),starter=b(f,0x9d52),
        group=b(f,0xbb2e)&0x30,feedback_lock=b(f,0x9bf4),hold_admit=bool(b(f,0xa54e)&64),
        inhibit=bool(b(f,0xb441)&4),interval=w(f,(f.read(0xce86,4)&65535)+10))

def control_reference(d,prior,x):
    s=dict(prior);now=x["clock"]
    if d[0x95b0]:
        if s["out"]:s["after_flags"]=(s["after_flags"]&~8)|16;s["after_count"]=0
        elif s["after_flags"]&16 and x["hold_admit"] and s["after_count"]<word(d,0x95b2):
            s["after_flags"]|=8;s["after_count"]=min(65535,s["after_count"]+x["interval"])
        else:s["after_flags"]&=~24
    if x["inhibit"]:
        s["out"]=0;s["shadow"]&=~8;return s
    if x["running"]:
        limit=2*table(d,0xb9e2,min(0xb00,x["ect"]*64//5))
        if x["age"]>=limit:s["age_seen"]=1
        if s["wot"]:
            if x["tps"]<=d[0xf0b7]:s["wot"]=s["wot_once"]=0
        elif not x["group"] and x["speed"]>=word(d,0xf0b4) and x["tps"]>=d[0xf0b6]:
            s["wot"]=1
            if not s["wot_once"]:
                set_timer(s,"wot_pending","wot_due",now,word(d,0xf0ba));s["wot_once"]=1
        # Donor has F0B8=1: WOT latch itself is the inhibit, independent of timer.
        ck(d[0xf0b8],1,"WOT option")
        wot=s["wot"]
        if s["out"]:
            rpm_cut=0
            if x["rpm"]>=word(d,0xf0ae):
                if s["overspeed"]:rpm_cut=int(not s["rpm_pending"])
                else:
                    s["overspeed"]=1;set_timer(s,"rpm_pending","rpm_due",now,word(d,0xf0b0))
            else:s["overspeed"]=0
            if (wot or rpm_cut or x["ect"]>=d[0xb9bc] or s["release_latch"] or not x["request"]
                or x["feedback"] or x["high"]):
                if s["release"]:
                    if not s["release_pending"]:
                        s["out"]=0;s["shadow"]&=~8;s["release_latch"]=0
                        delay=table(d,0xb9ce,min(0x700,x["rpm"]//16))
                        set_timer(s,"cooldown","cooldown_due",now,delay)
                else:
                    s["release_latch"]=s["release"]=1;s["prepare"]=0
                    set_timer(s,"release_pending","release_due",now,word(d,0xb9b8))
        else:
            allowed=(x["request"] and not s["after_flags"]&8 and x["age"]>limit
                     and x["ect"]<=d[0xb9bd] and x["rpm"]<=word(d,0xf0aa)
                     and not s["cooldown"] and not x["feedback_lock"] and not wot and not x["feedback"] and not x["high"])
            # Already-active DTC bits do not inhibit when F0B2/F0B3 <2.
            if allowed:
                if s["prepare"]:
                    if not s["prepare_pending"]:
                        s["out"]=s["engaged_once"]=1;s["engaged_at"]=now;s["shadow"]|=8
                else:
                    s["release"]=0;s["prepare"]=1
                    set_timer(s,"prepare_pending","prepare_due",now,word(d,0xb9ba))
            else:s["prepare"]=0
    if not x["power"] or (not x["running"] and x["starter"]):
        s["out"]=s["prepare"]=s["release"]=0;s["shadow"]&=~8
    return s

def seed_control(f,x,prior):
    put(f,CONTROL,prior)
    bytes_(f,((0xbe84,x["ect"]),(0x9c9c,x["tps"]),(0xac9d,x["request"]),(0x9bc9,x["feedback"]),
        (0x9ca9,x["high"]),(0x9a96,x["running"]),(0x9d51,x["power"]),(0x9d52,x["starter"]),
        (0xbb2e,x["group"]),(0x9bf4,x["feedback_lock"]),(0xa54e,64 if x["hold_admit"] else 0),
        (0xb441,4 if x["inhibit"] else 0),(0xa9e8,0),(0xbb04,64),(0xbb06,64)))
    words(f,((0x9bd0,x["clock"]),(0x9a94,x["rpm"]),(0x9a8e,x["speed"]),(0xdf0a,x["interval"])))
    longs(f,((0xce86,0xffdf00),(0x9a98,x["age"])))

def default_input(d):
    return dict(clock=65520,age=10000,ect=100,rpm=3000,speed=0,tps=0,request=1,feedback=0,
        high=0,running=1,power=1,starter=0,group=0,feedback_lock=0,hold_admit=0,inhibit=0,interval=8)

def default_state():
    s=dict.fromkeys(CONTROL,0)
    s.update(shadow=0xa4,rpm_due=1234,wot_due=2345,prepare_due=3456,release_due=4567,cooldown_due=5678)
    return s

def control_trials(d):
    f=Replay(d);rows=[]
    base=default_input(d)
    profiles=[("normal",{})]
    for k,values in (("rpm",(25599,25600,25601,30719,30720,30721,65535)),("ect",(215,216,217,219,220,221)),
          ("request",(0,)),("feedback",(1,)),("high",(1,)),("running",(0,)),("power",(0,)),
          ("feedback_lock",(1,)),("inhibit",(1,)),("hold_admit",(1,)),("clock",(0,65535))):
        profiles += [(k+str(v),{k:v}) for v in values]
    profiles += [("starter_stop",{"running":0,"starter":1}),("age_equal",{"age":2*table(d,0xb9e2,100*64//5)}),
          ("age_below",{"age":2*table(d,0xb9e2,100*64//5)-1}),
          ("wot_edge",{"speed":65280,"tps":248}),("wot_speed_below",{"speed":65279,"tps":248}),
          ("wot_tps_below",{"speed":65280,"tps":247}),("wot_exit",{"tps":218}),
          ("wot_retain",{"tps":219}),("wot_group",{"speed":65280,"tps":248,"group":16})]
    states=[("off",{}),("prepare_wait",{"prepare":1,"prepare_pending":1}),("prepare_ready",{"prepare":1}),
       ("engaged",{"out":1,"prepare":1,"shadow":0xac}),("rpm_wait",{"out":1,"shadow":0xac,"overspeed":1,"rpm_pending":1}),
       ("rpm_ready",{"out":1,"shadow":0xac,"overspeed":1}),("releasing",{"out":1,"shadow":0xac,"release":1,"release_latch":1,"release_pending":1}),
       ("release_ready",{"out":1,"shadow":0xac,"release":1,"release_latch":1}),("cooldown",{"release":1,"cooldown":1}),
       ("wot_held",{"out":1,"shadow":0xac,"wot":1,"wot_once":1,"wot_pending":1}),
       ("after_hold",{"after_flags":16,"after_count":3999}),("after_equal",{"after_flags":24,"after_count":4000}),
       ("after_saturate",{"after_flags":16,"after_count":3999})]
    for (profile,updates),(state,state_updates) in product(profiles,states):
        x=base|updates;prior=default_state()|state_updates
        if state=="after_saturate":x=x|{"hold_admit":1,"interval":65535}
        seed_control(f,x,prior)
        predicted=control_reference(d,prior,x)
        frame(f);reg(f,"D1",1);f.call(0x37454,end=0x377f8)
        ck(get(f,CONTROL),predicted,f"control {profile} {state}")
        rows.append(dict(profile=profile,state=state,**x,**{k+"_before":v for k,v in prior.items()},**predicted))
    return rows

# Startup pulse entry/exit side of the shared two-tick timer.
STARTUP={"out":(0x9bc8,1),"shadow":(0x9d5c,1),"startup":(0xac9c,1),
         "one_shot":(0xaca5,1),"pending":(0x9bf3,1),"due":(0x9bd8,2)}
def startup_reference(d,prior,x):
    s=dict(prior);now=(x["clock"]+1)&65535
    if now==s["due"]:s["pending"]=0
    if x["high"]:s["out"]=0;s["shadow"]&=~8
    elif x["starter"]:
        if s["startup"]:s["startup"]=0;s["out"]=0;s["shadow"]&=~8
        # Non-startup asserted starter skips the one-shot path.
    elif s["startup"]:
        if x["count"]>=word(d,0xb9c2) or x["rpm"]>=word(d,0xb9c4) or not s["pending"] or x["feedback"]:
            s["startup"]=0;s["out"]=0;s["shadow"]&=~8
    elif not s["one_shot"] and x["ect"]<d[0xb9be] and x["iat"]>d[0xb9bf] and x["voltage"]>d[0xb9c6] and not x["feedback"]:
        s["startup"]=s["one_shot"]=s["out"]=1;s["shadow"]|=8
        set_timer(s,"pending","due",now,word(d,0xb9c0))
    return s

def startup_trials(d):
    f=Replay(d);rows=[]
    base=dict(clock=65535,high=0,starter=0,count=0,rpm=0,feedback=0,ect=133,iat=46,voltage=76)
    profiles=[("normal",{})]
    for k,values in (("high",(1,)),("starter",(1,)),("count",(11,12,13)),("rpm",(1791,1792,1793)),
                     ("feedback",(1,)),("ect",(134,135)),("iat",(44,45)),("voltage",(74,75)),("clock",(0,65534))):
        profiles += [(k+str(v),{k:v}) for v in values]
    for (profile,updates),startup,one,pending,due in product(profiles,(0,1),(0,1),(0,1),(0,1)):
        x=base|updates;prior=dict(out=startup,shadow=0xa4|8*startup,startup=startup,one_shot=one,pending=pending,due=due)
        put(f,STARTUP,prior)
        bytes_(f,((0x9ca9,x["high"]),(0x9d52,x["starter"]),(0xbe84,x["ect"]),(0x9c92,x["iat"]),
            (0x99c7,x["voltage"]),(0xc004,x["feedback"]<<7)))
        words(f,((0x9bd0,x["clock"]),(0x80be,x["count"]),(0x9a94,x["rpm"])))
        expected=startup_reference(d,prior,x)
        f.call(0x5870c)
        ck(get(f,STARTUP),expected,f"startup {profile} {prior}")
        rows.append(dict(profile=profile,**x,**{k+"_before":v for k,v in prior.items()},**expected))
    return rows

def hold_admission_reference(d,prior,flags,x):
    value=prior;flag=flags
    if x["rpm"]>=word(d,0x95da):
        flag&=~64;value=min(65535,value+x["interval"])
    elif x["speed"]<=word(d,0x95d0):
        if value>=word(d,0x95d8):
            if min(65535,x["age"]//160)>=word(d,0x95c6):flag|=64
            else:flag&=~64
        value=0
    # Separate diagnostic/readiness gates clear both after the first evaluation.
    if (x["a5b0"] or x["ac67"] not in (0,5) or x["a4f7"]!=7 or x["ab12"] or x["a9c0"]
        or x["a55e"]>=d[0x95ba] or x["all_ready"]):
        flag&=~64;value=0
    return value,flag

def hold_admission_trials(d):
    f=Replay(d);rows=[]
    normal=dict(interval=16,a5b0=0,ac67=0,a4f7=7,ab12=0,a9c0=0,a55e=5,all_ready=0)
    profiles=[("normal",{}),("alternate_ac67",{"ac67":5}),("ac67_fail",{"ac67":4}),
        ("a5b0",{"a5b0":1}),("state",{"a4f7":6}),("ab12",{"ab12":1}),("a9c0",{"a9c0":1}),
        ("counter_limit",{"a55e":6}),("all_ready",{"all_ready":1})]
    for (name,opts),rpm,speed,age,prior,flag in product(profiles,(4607,4608),(256,257),
            (57599,57600,160*65536),(0,5119,5120,65535),(0x25,0x65)):
        x=normal|opts|dict(rpm=rpm,speed=speed,age=age)
        words(f,((0x9a94,rpm),(0x9a8e,speed),(0xa55a,prior),(0xdf0a,x["interval"])))
        longs(f,((0x9a98,age),(0xce86,0xffdf00)))
        bytes_(f,((0xa54e,flag),(0xa54f,64*x["all_ready"]),(0xa5b0,x["a5b0"]),(0xac67,x["ac67"]),
            (0xa4f7,x["a4f7"]),(0xab12,x["ab12"]),(0xa9c0,x["a9c0"]),(0xa55e,x["a55e"])))
        predicted=hold_admission_reference(d,prior,flag,x)
        f.call(0x42f0c,end=0x42fba)
        ck((w(f,0xa55a),b(f,0xa54e)),predicted,"post-output diagnostic hold producer")
        rows.append(dict(profile=name,**x,count_before=prior,flags_before=flag,count=predicted[0],flags=predicted[1]))
    return rows

def rpm_sequences(d):
    rows=[]
    for scenario,high_length in (("short_spike",24),("drop_during_release",44),("high_through_release",80)):
        f=Replay(d);x=default_input(d);s=default_state()|dict(out=1,prepare=1,shadow=0xac,engaged_once=1)
        x.update(clock=65520,rpm=30720)
        seed_control(f,x,s)
        bytes_(f,((0xaca0,1),(0xaca5,1),(0xc004,1)))
        for i in range(780):
            f.put(0x9a94,30720 if i<high_length else 3000,2)
            f.call(0x5870c)
            if i%4:continue
            prior=get(f,CONTROL);inp=control_inputs(f);predicted=control_reference(d,prior,inp)
            f.call(0x371f4)
            ck(get(f,CONTROL),predicted,"timed overspeed sequence")
            rows.append(dict(scenario=scenario,step=i,clock=inp["clock"],rpm=inp["rpm"],
                output=predicted["out"],overspeed=predicted["overspeed"],rpm_pending=predicted["rpm_pending"],
                release=predicted["release"],release_pending=predicted["release_pending"],
                cooldown=predicted["cooldown"],cooldown_due=predicted["cooldown_due"],prepare=predicted["prepare"]))
        own=[r for r in rows if r["scenario"]==scenario]
        if high_length==24:ref.require(all(r["output"] and not r["release"] for r in own),"spike must not release")
        else:
            first=next(r for r in own if r["release"])
            off=next(r for r in own if not r["output"])
            again=next(r for r in own if r["step"]>off["step"] and r["prepare"])
            last=next(r for r in own if r["step"]>again["step"] and r["output"])
            ck(first["step"],word(d,0xf0b0),"overspeed qualification")
            ck(off["step"]-first["step"],word(d,0xb9b8),"irrevocable release")
            ck(again["step"]-off["step"],table(d,0xb9ce,min(0x700,off["rpm"]//16)),"speed sampled at output-off")
            ck(last["step"]-again["step"],word(d,0xb9ba),"prepare after cooldown")
    return rows


class AccessoryBoot(VehicleBoot):
    def __init__(self,d):
        self.extra=Counter();self.feedback_expect=None;self.control_expect=None
        super().__init__(d)
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x3723e:
            self.feedback_expect=feedback_reference(self.data,read_fields(self,FEEDBACK),self.raw_feedback,
                b(self,0x9bc8),w(self,0x9bd0),w(self,0xacae),b(self,0xacaa))
        elif pc==0x372d4:
            ck(read_fields(self,FEEDBACK),self.feedback_expect,"scheduled feedback")
            self.feedback_expect=None;self.extra["feedback"]+=1
        elif pc==0x37454:
            self.control_expect=control_reference(self.data,get(self,CONTROL),control_inputs(self))
            self.extra["monitor_skip"]+=1
        elif pc==0x377f8:
            ck(get(self,CONTROL),self.control_expect,"scheduled control")
            self.control_expect=None;self.extra["control"]+=1
        elif pc in (0x372ea,0x373fe):
            raise AssertionError("disabled monitor unexpectedly entered")

def scheduled_trials(d):
    f=AccessoryBoot(d);f.boot();rows=[]
    # Same hardware-boundary QSPI/REF setup as the previous accessory replay.
    # Request stays high; external feedback requests release, then clears.
    stages=((0,600,0,0),(1,100,1,0),(2,80,1,1),(3,1050,1,0))
    for stage,n,request,feedback in stages:
        for _ in range(n):
            f.raw_request=request;f.raw_feedback=feedback
            f.capture=(0,0,(f.round*600)&65535)
            f.tick(1500 if f.round>24 else 0,0,50,70,128)
            s=get(f,CONTROL)
            rows.append(dict(stage=stage,tick=f.round,clock=w(f,0x9bd0),raw_request=request,raw_feedback=feedback,
                running=b(f,0x9a96),rpm=w(f,0x9a94),request=b(f,0xac9d),feedback=b(f,0x9bc9),
                output=s["out"],prepare=s["prepare"],release=s["release"],release_latch=s["release_latch"],
                timer=s["release_pending"],cooldown=s["cooldown"],cooldown_due=s["cooldown_due"],
                feedback_lock=b(f,0x9bf4),feedback_seen=b(f,0xaca8),feedback_elapsed=w(f,0xacac),
                feedback_count=b(f,0xacaa),output_shadow=int(bool(b(f,0x9d5c)&8)),output_latch=int(bool(b(f,0x8802)&8)),
                air=s16(w(f,0x98c0)),load=b(f,0x98c3),status_82=b(f,0xbb04),status_83=b(f,0xbb06),
                feedback_checks=f.extra["feedback"],control_checks=f.extra["control"]))
    ck(bytes(f.cpu.mem_read(0,ref.SIZE)),d,"ROM immutable")
    ref.require(f.feedback_expect is None and f.control_expect is None,"unfinished original worker")
    first=next(r for r in rows if r["stage"]==1 and r["output"])
    release=next(r for r in rows if r["stage"]==2 and r["release"] and r["output"])
    off=next(r for r in rows if r["tick"]>release["tick"] and not r["output"])
    reprepare=next(r for r in rows if r["tick"]>off["tick"] and r["prepare"])
    on=next(r for r in rows if r["tick"]>reprepare["tick"] and r["output"])
    ck(off["tick"]-release["tick"],2*word(d,0xb9b8),"real release duration")
    ck(reprepare["tick"]-off["tick"],2*table(d,0xb9ce,min(0x700,off["rpm"]//16)),"real cooldown duration")
    ck(on["tick"]-reprepare["tick"],2*word(d,0xb9ba),"real reengage duration")
    ref.require(release["request"] and release["feedback"] and release["load"]==0,"feedback-induced release")
    ref.require(all(not r["feedback_lock"] for r in rows if r["tick"]>=off["tick"]),"zero stock feedback counter")
    ref.require(all(not (r["status_82"]&64 or r["status_83"]&64) for r in rows),"disabled DTC activated")
    return rows

TRIALS=(("feedback",feedback_trials),("diagnostic",diagnostic_trials),("manager",manager_trials),
        ("control",control_trials),("startup",startup_trials),("hold_admission",hold_admission_trials),("rpm_sequences",rpm_sequences),("scheduled",scheduled_trials))
def run(d):
    ref.require(len(d)==ref.SIZE and hashlib.sha256(d).hexdigest()==ref.SHA,"wrong donor")
    return {f"accessory_feedback_{name}.csv":ref.table(fn(d)) for name,fn in TRIALS}
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path);a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
