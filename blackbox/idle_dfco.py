"""Exact OS 16263425 offline DFCO coordination and signed idle-air replay."""
import argparse
import hashlib
from itertools import product
from pathlib import Path

import reference as ref
from actuator_path import Replay, word, table
from airflow import s16, rounded_blend
from spark_control import curve, trunc, decel_reference, DEC_FIELDS
from fuel_control import dfco, put as fuel_put, check as fuel_check
from transient_fuel import w, b, ck, clamp, reg
from idle_control import words, bytes_, longs, frame

FIELDS=(0x98e0,0x9932,0x9934,0x9960,0x9962)

def state_read(f):
    return (b(f,FIELDS[0]),s16(w(f,FIELDS[1])),s16(w(f,FIELDS[2])),
            w(f,FIELDS[3]),w(f,FIELDS[4]))

def state_put(f,s):
    bytes_(f,((FIELDS[0],s[0]),))
    words(f,zip(FIELDS[1:],s[1:]))

def prefill(data,rpm_index,speed_index,s,request,scale,latch,switch,sudden,now):
    """Independent signed arithmetic including same-call dispatch fallthrough."""
    state,air,target,decay_tick,hold_tick=s
    if state and not request:state=4
    if state==0:
        if not(request and scale==0 and latch):return tuple(s)
        target=curve(data,0xbfdc,rpm_index,signed=True)
        state=1 if target else 3
    # State 1 does not recompute its initial target.
    if state==1:
        if switch:state=3
        else:
            step=word(data,0xbfda)
            air=max(target,air-step) if air>target else min(target,air+step)
            if air!=target:return state,air,target,decay_tick,hold_tick
            if word(data,0xbffe):return 2,air,target,decay_tick,now
            state=3
    elif state==2:
        target=curve(data,0xbfdc,rpm_index,signed=True)
        if switch:state=3
        else:
            step=word(data,0xbfda)
            air=max(target,air-step) if air>target else min(target,air+step)
            if ((now-hold_tick)&65535)<word(data,0xbffe):
                return state,air,target,decay_tick,hold_tick
            state=3
    if state==3:
        # Global abort is handled above; direct entry to 3 here is in one call.
        if request:
            target=curve(data,0xc000,rpm_index,signed=True)
            air=rounded_blend(air,target,table(data,0xc022,speed_index))
            return 3,air,target,now,hold_tick
        state=4
    if state==4:
        step,period=word(data,0xc03a),word(data,0xc03c)
        if not step or not period or (sudden and air<0):
            air=0
        elif ((now-decay_tick)&65535)>=period:
            air=max(0,air-step) if air>0 else min(0,air+step)
            decay_tick=now
        if not air:state=0
    return state,air,target,decay_tick,hold_tick

def execute_state(f,s,rpm_index,speed_index,req,scale,latch,switch,sudden,now):
    # Original code does not preserve general purpose registers; frame is local.
    state_put(f,s)
    words(f,((0x993a,rpm_index),(0x995a,speed_index),(0xb4ae,scale),(0x9d6e,now)))
    bytes_(f,((0x9d49,req),(0x9a1e,latch),(0x9d29,switch),(0x9d46,sudden)))
    expected=prefill(f.data,rpm_index,speed_index,s,req,scale,latch,switch,sudden,now)
    frame(f);f.call(0x2e31e,end=0x2e576)
    actual=state_read(f)
    ck(actual,expected,f"DFCO air state {s} {rpm_index} {speed_index} {req} {scale} {latch} {switch} {sudden} {now}")
    return actual

def edges(data):
    f=Replay(data);rows=[]
    for mode,req,scale,latch,switch,sudden,air,ix in product(
        range(5),(0,1),(0,2048),(0,1),(0,1),(0,1),(-32768,-655,-1,0,655,32767),(0,512,2048,4096)):
        # At a due boundary, preset independent target (can be signed).
        now=5;hold=(now-word(data,0xbffe))&65535;decay=(now-word(data,0xc03c))&65535
        target=curve(data,0xbfdc,ix,signed=True)
        old=(mode,air,target,decay,hold)
        result=execute_state(f,old,ix,2816,req,scale,latch,switch,sudden,now)
        rows.append(dict(mode=mode,prior_air=air,prior_target=target,prior_decay=decay,prior_hold=hold,
                         rpm_index=ix,request=req,scale=scale,spark_latch=latch,switch=switch,sudden=sudden,now=now,
                         state=result[0],air=result[1],target=result[2],decay_tick=result[3],hold_tick=result[4]))
    return rows

def timers(data):
    f=Replay(data);rows=[]
    for mode,prior,elapsed,now,request,switch in product((1,2,4),(-1500,-328,0,1311,4000),
        (0,1,31,32,33,1119,1120,1121,65535),(0,65535),(0,1),(0,1)):
        tick=(now-elapsed)&65535
        old=(mode,prior,1311,tick,tick)
        new=execute_state(f,old,0,0,request,0,1,switch,0,now)
        rows.append(dict(mode=mode,prior=prior,elapsed=elapsed,now=now,prior_tick=tick,request=request,switch=switch,
                         state=new[0],air=new[1],target=new[2],decay_tick=new[3],hold_tick=new[4]))
    return rows

def debounce(data):
    f=Replay(data);rows=[]
    # C000.6 is a physical input bit, no pin/function identity assumed.
    for initial,initial_count,initial_arm,initial_fault in product((0,1),(0,1,5,76),(0,1),(0,1)):
        active,count,arm,fault=initial,initial_count,initial_arm,initial_fault
        for stage,pin in enumerate([1]*6+[0]*78+[1]*3+[0]*3+[1]*7):
            old=(active,count,arm,fault)
            bytes_(f,((0xc000,pin*64),(0x9d29,active),(0x9d32,arm),(0x9d2a,fault)))
            words(f,((0x9d2e,count),))
            if not pin:
                if active:count=76
                else:
                    count=(count-1)&65535
                    if not count:active,count=1,76
            elif not active:count=5
            else:
                count=(count-1)&65535
                if not count:active,count,arm,fault=0,5,0,0
            f.call(0x616ec)
            actual=(b(f,0x9d29),w(f,0x9d2e),b(f,0x9d32),b(f,0x9d2a))
            ck(actual,(active,count,arm,fault),"C000 input debounce")
            # Keep transition boundaries and a coarse trace of each longer interval.
            if actual!=old and (actual[0]!=old[0] or stage%8==0) or stage in (0,5,6,83,84,86,87,89,90,96):
                rows.append(dict(initial=initial,initial_count=initial_count,initial_arm=initial_arm,initial_fault=initial_fault,
                                 stage=stage,pin=pin,prior_active=old[0],prior_count=old[1],prior_arm=old[2],prior_fault=old[3],
                                 active=active,count=count,armed=arm,fault=fault))
    return rows

def vss_axis(vss):
    return min(2816,vss//10+1024 if vss>7680 else vss//5+256 if vss>1280 else vss*2//5)

def final_air(f,air,baro,selector,base,other,dashpot):
    """Call original barometric coefficient worker and final signed air sum."""
    data=f.data;bi=clamp(baro//4-3072,0,2304)
    words(f,((0xbe86,baro),(0x9932,air),(0x9926,base),(0x9908,other),(0x9954,dashpot)))
    bytes_(f,((0x98cc,selector),))
    f.call(0x60850)
    gains=(table(data,0xba68,bi),table(data,0xba7c,bi),table(data,0xba90,bi),
           table(data,0xbaa4 if selector else 0xbab8,bi))
    ck(tuple(w(f,a) for a in (0x98fe,0x9902,0x9904,0x9900)),gains,"barometric air coefficients")
    scaled=min(32767,base*gains[0]//2048)
    correction=clamp(trunc(air*s16(gains[1]),2048),-32768,32767)
    extra=min(32767,gains[3]*other//2048)
    total=clamp(scaled+correction+extra+dashpot,0,32767)
    # Bounded original arithmetic only; physical position is checked separately.
    f.call(0x2e5a8,end=0x2e638)
    ck((w(f,0x9928),s16(w(f,0x9930)),w(f,0x9910),w(f,0x992e)),(scaled,correction,extra,total),"DFCO signed air sum")
    return scaled,correction,extra,total

def sum_trials(data):
    f=Replay(data);rows=[]
    for air,baro,selector,base,other,dashpot in product(
        (-32768,-8192,-1311,-1,0,1311,6554,32767),(0,12288,16384,20480,30000),(0,1),
        (0,4000,20000),(0,500),(0,800)):
        scaled,correction,extra,total=final_air(f,air,baro,selector,base,other,dashpot)
        rows.append(dict(air=air,baro=baro,selector=selector,base=base,other=other,dashpot=dashpot,scaled=scaled,
                         correction=correction,extra=extra,total=total))
    return rows

def chronology(data):
    """Selected original workers in their static 2-tick ordering, no full boot."""
    f=Replay(data);rows=[]
    ck((data[0xc954],data[0x148ed],data[0xaf12],word(data,0xaf16),word(data,0xaf1a)),(0,0,0,2048,0),"stock DFCO options")
    for base_angle,rpm,early_switch,fast_exit in product((0,320,640),(8000,12000,24000),(0,1),(0,1)):
        fs={0x9d49:0,0xa872:0,0x9a94:rpm,0x9a8e:6000,0x9ca0:3000,0x9c9c:255,
            0xbe84:200,0xa888:3000,0xa886:rpm,0x9d63:0,0xbb2e:0,0xbb2f:0,0xba8a:0,
            0xaf90:0,0xa880:0,0xa882:0,0xa884:0,0x9d44:0,0x9d4e:0,0x9d46:0}
        fuel_put(f,fs)
        ss={key:0 for key in DEC_FIELDS};ss["angle"]=base_angle
        for key,(addr,n) in DEC_FIELDS.items():f.put(addr,ss[key]&((1<<(8*n))-1),n)
        air_state=(0,0,0,0,0)
        state_put(f,air_state)
        scale=2048;active=0;count=5
        words(f,((0xb4ae,scale),(0x9d2e,count)))
        bytes_(f,((0x9d32,0),(0x9d2a,0),(0x9d29,0),(0x9a96,1),(0x9d4f,0),(0xace5,0),(0xb441,0),(0xbb30,0),
                    (0x9d4c,0),(0x9a5c,0),(0x98c6,0)))
        previous=None
        # Long enough to reach the 1120-tick hold and tracking in normal mode.
        for i in range(1670):
            now=(65000+2*i)&65535;age=65000+2*i
            # Synthetic TPS/MAP/RPM stimuli; no engine dynamics assumed.
            curr_rpm=2500 if fast_exit and i>=1230 else rpm
            tps=255 if i==0 or i>=1230 else 0
            p=30000 if fast_exit and i>=1230 else 3000
            fs.update({0x9a94:curr_rpm,0x9c9c:tps,0x9ca0:p})
            fuel_put(f,{a:fs[a] for a in (0x9a94,0x9c9c,0x9ca0)})
            # The asynchronous input task is sampled here once per synthetic round;
            # the replay does not claim the real task cadence.
            pin=0 if early_switch and 270<=i<1230 else 1
            bytes_(f,((0xc000,pin*64),))
            if not pin:
                if active:count=76
                else:
                    count=(count-1)&65535
                    if not count:active,count=1,76
            elif not active:count=5
            else:
                count=(count-1)&65535
                if not count:active,count=0,5
            f.call(0x616ec)
            ck((b(f,0x9d29),w(f,0x9d2e)),(active,count),"sequence input")
            # $048280 -> $03A6E0, then $0482B6 -> $061F60, then $0482BC,
            # then $0482C2. In particular the fuel scale sees PRIOR spark latch.
            f.call(0x411c0);dfco(data,fs);fuel_check(f,fs,"sequence request")
            req,sudden=fs[0x9d49],fs[0x9d46]
            previous_latch=ss["target"]
            f.call(0x5cb66)
            scale=0 if req and previous_latch else scale if req else 2048
            ck(w(f,0xb4ae),scale,"sequence scale")
            words(f,((0xa1c4,base_angle),(0x9a3a,200*16),(0xa286,0)))
            longs(f,((0x9a98,age),))
            reg(f,"D7",ss["mode"])
            ss=decel_reference(data,ss,base_angle,age,200,tps,req,0,0,0,sudden,0)
            f.call(0x2693a,end=0x26ca2)
            observed={key:s16(f.read(addr,n)) if n==2 else f.read(addr,n) for key,(addr,n) in DEC_FIELDS.items()}
            ck(observed,ss,"sequence spark")
            ix=min(4096,curr_rpm//8);sx=vss_axis(fs[0x9a8e])
            # No rewriting of request/scale/spark latch or prior dynamic state here.
            words(f,((0x993a,ix),(0x995a,sx),(0x9d6e,now)))
            expected=prefill(data,ix,sx,air_state,req,scale,ss["target"],active,sudden,now)
            frame(f);f.call(0x2e31e,end=0x2e576)
            air_state=state_read(f)
            ck(air_state,expected,"sequence DFCO air")
            scaled,correction,extra,total=final_air(f,air_state[1],20480,0,6000,500,0)
            # Keep every mode/edge transition plus spaced chronology samples.
            status=(req,scale,ss["target"],ss["mode"],air_state[0],active,sudden)
            if previous!=status or i%32==0 or i in (1,239,240,241,242,1229,1230,1231,1669):
                rows.append(dict(base_angle=base_angle,rpm=rpm,early_switch=early_switch,fast_exit=fast_exit,step=i,
                                 tick=now,current_rpm=curr_rpm,tps=tps,map=p,request=req,entry_timer=fs[0xa882],
                                 recovery_timer=fs[0xa884],previous_spark_latch=previous_latch,scale=scale,
                                 spark_latch=ss["target"],spark_mode=ss["mode"],spark_angle=ss["angle"],
                                 switch=active,sudden=sudden,state=air_state[0],air=air_state[1],target=air_state[2],
                                 hold_tick=air_state[4],decay_tick=air_state[3],correction=correction,total=total))
            previous=status
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_dfco_{name}.csv":ref.table(fn(data)) for name,fn in (
        ("edges",edges),("timers",timers),("input",debounce),("sum",sum_trials),("sequence",chronology))}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:
            a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
