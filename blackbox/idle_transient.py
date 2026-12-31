"""Exact-image offline idle target and transient-air components."""
import argparse, hashlib
from itertools import product
from pathlib import Path
import reference as ref
from actuator_path import Replay, word, table
from spark_control import curve
from airflow import s16
from transient_fuel import w, b, ck, clamp
from idle_control import words, bytes_, longs, l, frame, axis

def rpm_adjust_trials(data):
    f=Replay(data); rows=[]
    step=word(data,0xc2c0); delay=word(data,0xc2c2)
    for gear,oldgear,run,floor,cold,requested,old,armed,due in product(
        (0,1),(0,1),(0,1),(0,1),(0,200),(0,500),(100,1500),(0,1),(0,1)):
        base=2048; start=200 if gear else 100; speed=100
        extra=(requested,30,40,50); alternate=80; deadline=1000
        now=deadline if due else deadline-1
        words(f,((0xa2ca,200),(0xa2cc,100),(0xa2a2,base),(0xa284,speed),(0xa2aa,cold),
                 (0xa2be,alternate),(0xa28a,old),*zip((0xa2b0,0xa2ae,0xa2b8,0xa2c0),extra)))
        bytes_(f,((0xa28d,gear),(0xa29a,oldgear),(0x9a96,run),(0xa29f,floor),(0xa299,armed)))
        longs(f,((0x9d6c,now),(0xa306,deadline)))
        minimum=word(data,0xc2b8) if floor else 0
        target=max(max(0,minimum-min(0x4600,base+start+speed)),sum(extra)+(cold or alternate))
        new,flag,end=old,armed,deadline
        if gear!=oldgear or not run: new,flag,end=target,1,now+delay
        elif target>old:
            if floor and armed:new=target
            else:new,flag,end=min(target,old+step),0,now+delay
        elif floor:new,flag=target,1
        else:
            flag=0
            if due:new=max(target,old-step)
        f.call(0x2b178,end=0x2b28c)
        ck((w(f,0xa28a),b(f,0xa299),l(f,0xa306)),(new,flag,end),"target additive ramp")
        rows.append(dict(gear=gear,old_gear=oldgear,running=run,floor=floor,cold=cold,request=requested,
                         prior=old,armed=armed,now=now,prior_deadline=deadline,target=target,output=new,
                         next_armed=flag,next_deadline=end))
    return rows

def speed_air_trials(data):
    f=Replay(data); rows=[]
    for speed,blocked,target,gear,enabled,ect in product(
        (0,1,127,1280,2560,5120,7680,20000),(0,1),(0,1,256,257,1024,1025,3072),(0,1),(0,1),(0,130,255)):
        index=min(1536,speed//5)
        frame(f);bytes_(f,((0xdef9,blocked),(0xa288,enabled),(0x98cc,gear)))
        words(f,((0xa2a8,index),(0xa28a,target),(0x992a,axis(ect))))
        f.call(0x2b2a6,end=0x2b2c2)
        speed_add=0 if blocked else table(data,0xc2c4,index)
        ck(w(f,0xa284),speed_add,"speed idle add")
        x=min(2560,target//2+1280) if target>1024 else target+768 if target>256 else target*4
        air=table(data,0xc048 if gear else 0xc05e,x)*table(data,0xc074,axis(ect))//2048 if enabled else 0
        f.call(0x2d920,end=0x2d992)
        ck(w(f,0x991e),air,"target-related air")
        rows.append(dict(vss=speed,index=index,blocked=blocked,speed_add=speed_add,target_add=target,
                         gear=gear,enabled=enabled,ect=ect,target_index=x,air=air))
    return rows

def start_air_trials(data):
    f=Replay(data);rows=[]
    for ect,hot,now in product((0,32,64,100,130,176,177,200,255),(0,1),(10000,)):
        index=axis(ect)
        words(f,((0x992a,index),));bytes_(f,((0x9f9b,hot),));longs(f,((0x9d6c,now),))
        add=curve(data,0xbad0,index,signed=True)+(word(data,0xc09c) if hot else 0)
        rate=table(data,0xbb0a,index)
        hold=(curve(data,0xbaf6,index,1)+(data[0xc09e] if hot else 0))*16
        f.call(0x5d5bc)
        expected=(add,rate,now+hold,now,table(data,0xbbf8,index),table(data,0xbbd2,index),0)
        ck((s16(w(f,0x9952)),w(f,0x9950),l(f,0x9ff4),l(f,0x9ff0),w(f,0x9fa2),w(f,0x9fa4),b(f,0x98eb)),expected,"startup air init")
        for sign,gate,error,closed in product((-1,1),(0,1),(-500,-384,0,384,500),(0,1)):
            old=sign*add; t=now; deadline=now+hold
            for stage,elapsed in enumerate((0,hold-1,hold,hold+16,hold+32)):
                tick=now+elapsed
                words(f,((0x9952,old),(0x9950,rate),(0xa286,error)))
                bytes_(f,((0xa28e,gate),(0x98c9,closed)))
                longs(f,((0x9d6c,tick),(0x9ff4,deadline),(0x9ff0,t)))
                new=old; next_tick=t
                if not gate:new=0
                elif old and tick>=max(t,deadline):
                    if old>0 and error>=-word(data,0xba18):new=max(0,old-rate)
                    elif old<0 and not(closed and error>word(data,0xba16)):new=min(0,old+rate)
                    next_tick=tick+16*data[0xbb09]
                f.call(0x2d518,end=0x2d5d4)
                ck((s16(w(f,0x9952)),l(f,0x9ff0)),(new,next_tick),"startup air decay")
                rows.append(dict(ect=ect,hot=hot,initial=add,rate=rate,hold=hold,sign=sign,gate=gate,error=error,
                                 closed=closed,stage=stage,now=tick,deadline=deadline,prior_tick=t,prior=old,
                                 output=new,next_tick=next_tick,feedback_on=expected[4],feedback_off=expected[5]))
                old,t=new,next_tick
    return rows

def accessory_trials(data):
    f=Replay(data);rows=[]
    for iat,selector,qual,error,closed in product((0,80,120,160,192,255),(0,1),(0,1),(-500,-384,0,384,500),(0,1)):
        # Preserve real helper calls; the two pairs of learned demand are synthetic RAM.
        state=(0,0,0,0,0,0,0,0,0,1000,1200,1600,1800)
        index=min(3072,iat*16)
        for ix,(now,run,output,request,release) in enumerate((
            (0,1,0,0,0),(1,1,0,1,0),(80,1,0,1,0),(81,1,1,1,0),
            (97,1,1,1,0),(113,1,1,1,0),(129,1,1,1,0),(273,1,1,1,0),
            (289,1,1,0,1),(385,1,1,0,1),(401,1,0,0,1),(420,1,0,0,1),
            (600,1,0,0,0),(616,0,0,0,0))):
            combined,load,active,term,lock,hold,due,end,a28c,normal,normal2,loaded,loaded2=state
            words(f,((0x98c0,term),(0xa286,error),(0x98c4,loaded),(0xbe60,normal),(0x991a,loaded2),(0xbe66,normal2),(0xa410,800)))
            bytes_(f,((0x9a96,run),(0x9c92,iat),(0x9bc8,output),(0x9bca,request),(0x9bcb,release),
                    (0x98cc,selector),(0xa41a,qual),(0x98c9,closed),(0xae40,combined),(0x98c3,load),
                    (0xae3e,active),(0x98c2,lock),(0xa28c,a28c),(0xa408,4)))
            longs(f,((0x9d6c,now),(0xae48,hold),(0xae44,due),(0xae4c,end)))
            if run:
                shape=int(not(data[0xdea2] and selector) or bool(qual or active))
                rising=request and not combined
                combined=output|request
                falling=output and release and load
                load=int(not(output and release) and combined)
                if rising:
                    if selector:loaded=clamp(loaded,min(32767,normal+word(data,0xbd1c)),min(32767,normal+word(data,0xbd1e)))
                    else:loaded2=clamp(loaded2,min(32767,normal2+word(data,0xbd18)),min(32767,normal2+word(data,0xbd1a)))
                    term=table(data,0xc192,index) if shape else max(0,min(32767,800*word(data,0xc170)//512)-max(0,loaded-normal))
                    hold=now+word(data,0xc1ac);end=hold+word(data,0xc1ae);due=now
                    if end>now:lock=1
                if falling and shape:
                    if selector:normal=clamp(normal,max(0,loaded-word(data,0xbd1e)),max(0,loaded-word(data,0xbd1c)))
                    else:normal2=clamp(normal2,max(0,loaded2-word(data,0xbd1a)),max(0,loaded2-word(data,0xbd18)))
                    term=-table(data,0xc172,index)
                    hold=now+word(data,0xc18c);end=hold+word(data,0xc18e);due=now
                    if end>now:lock=1
                decay=False
                if shape:
                    term=max(0,term) if load else min(0,term)
                    active=int(term!=0)
                    decay=bool(term and now>=max(hold,due))
                else:
                    active=0
                    if load:decay=bool(term and now>=max(hold,due))
                    else:term=max(0,loaded-normal) if release else 0
                if decay:
                    if term>0 and error>=-word(data,0xba18):term=max(0,term-table(data,0xc1b0,index))
                    elif term<0 and not(closed and error>word(data,0xba16)):term=min(0,term+word(data,0xc190))
                    due=now+word(data,0xc1ca)
                if now>=end:lock=0
                a28c=int(term!=0)
            else:
                combined=load=term=lock=0;hold=due=end=now
            expected=(combined,load,active,term,lock,hold,due,end,a28c,normal,normal2,loaded,loaded2)
            f.call(0x46be2)
            state=(b(f,0xae40),b(f,0x98c3),b(f,0xae3e),s16(w(f,0x98c0)),b(f,0x98c2),l(f,0xae48),l(f,0xae44),l(f,0xae4c),b(f,0xa28c),w(f,0xbe60),w(f,0xbe66),w(f,0x98c4),w(f,0x991a))
            ck(state,expected,f"accessory {iat} {selector} {qual} {error} {closed} step {ix}")
            rows.append(dict(iat=iat,selector=selector,qual=qual,error=error,closed=closed,stage=ix,now=now,running=run,
                         output_flag=output,request_flag=request,release_flag=release,combined=combined,load=load,active=active,
                         air=term,inhibit=lock,hold=hold,next_decay=due,end=end,nonzero=a28c,normal=normal,normal2=normal2,loaded=loaded,loaded2=loaded2))
    return rows

def auxiliary_trials(data):
    f=Replay(data);rows=[]
    for request,prior,inhibit,hold,lock,air in product((0,1),(0,1),(0,1),(0,1,33),(0,1,33),(0,500)):
        words(f,((0x9fdc,hold),(0x9fde,lock),(0x98dc,air),(0xb90a,16)))
        bytes_(f,((0x9bce,request),(0x9f98,prior),(0x98d6,inhibit)))
        longs(f,((0xce86,0xffb900),))
        expected_hold,expected_lock,expected_air,expected_inhibit=hold,lock,air,inhibit
        if request and not prior:
            expected_hold=word(data,0xbca4);expected_lock=min(4800,expected_hold+word(data,0xbca8))
            expected_air=word(data,0xbca2) if expected_hold else 0;expected_inhibit=int(bool(expected_lock))
        else:
            if inhibit:
                expected_lock=max(0,lock-16);expected_inhibit=int(bool(expected_lock))
            if hold:
                if request:expected_hold=max(0,hold-16)
                else:expected_hold=expected_air=0
            elif request:expected_air=max(0,air-word(data,0xbca6))
            else:expected_air=0
        f.call(0x2d85e,end=0x2d920)
        ck((w(f,0x9fdc),w(f,0x9fde),w(f,0x98dc),b(f,0x98d6),b(f,0x9f98)),(expected_hold,expected_lock,expected_air,expected_inhibit,request),"auxiliary load")
        rows.append(dict(request=request,prior=prior,inhibit=inhibit,hold=hold,lock=lock,air=air,
                         next_hold=expected_hold,next_lock=expected_lock,next_air=expected_air,next_inhibit=expected_inhibit))
    return rows

def dashpot_trials(data):
    f=Replay(data);rows=[]
    for ect,selector,interval,cap in product((32,130,200,255),(0,1),(16,64),(0,1)):
        state=(0,0,0,0,0,0,0)
        latch=0
        for ix,(tps,rpm,vss,running) in enumerate(
            [(0,900,0,1),(0,1300,700,1),(64,2400,2000,1)] + [(128,3200,6000,1)]*8 +
            [(0,2500,6000,1)]*30 + [(0,1300,700,1)]*24 +
            [(0,900,0,1)]*30+[(60,2500,0,1),(0,900,0,0)]):
            old,elapsed,decaying,slow_latch,speed_latch,residual,previous_idle=state
            closed=int(tps<data[0xbbcc]);idle=int(closed and vss<word(data,0xbbce))
            rpm_index=min(4096,rpm*128//200) # speed raw RPM*5.12, divided by 8
            # Supply exact integer RPM axis; no simulated engine feedback.
            ect_index=axis(ect); vss_index=min(2816,vss//10+1024 if vss>7680 else vss//5+256 if vss>1280 else vss*2//5)
            words(f,((0x993a,rpm_index),(0x992a,ect_index),(0x995a,vss_index),(0x9a8e,vss),
                     (0x993c,old),(0x9fe0,elapsed),(0x98d2,residual),(0x9904,2048),(0xb90a,interval)))
            bytes_(f,((0x9a96,running),(0x9c9c,tps),(0x98cc,selector),(0x98c9,idle),(0x98ec,closed),
                     (0x9f9c,slow_latch),(0x98df,decaying),(0x98d5,speed_latch),(0x98e7,previous_idle),
                     (0x98e5,latch),(0xaf90,0),(0xba1c,cap*64),(0xba1a,0),(0xba18,0)))
            longs(f,((0xce86,0xffb900),))
            minimum=min(32767,curve(data,0xbfb2 if selector else 0xbfc4,rpm_index,1)*table(data,0xbf8c,ect_index)//16)
            f.call(0x2d808,end=0x2d858)
            ck(w(f,0x98fa),minimum,"dashpot minimum")
            desired=0;target=0; air=0; gate=1; demand=0
            if running:
                tps_index=tps*16
                factor=word(data,0xbf52) if idle else table(data,0xbf30,tps_index)
                desired=min(32767,table(data,0xc0a2 if selector else 0xc0c4,rpm_index)*factor//2048)
                rising=desired>=old
                if rising:
                    if not selector or vss>=word(data,0xbf78):slow_latch=0
                    elif desired>data[0xbf76]*128:slow_latch=1
                if slow_latch:
                    ceiling,hold,rate=(word(data,a) for a in (0xbf7a,0xbf80,0xbf82))
                else:
                    ceiling=word(data,0xbf7c if selector else 0xbf7e)
                    hold=min(4800,table(data,0xbf00 if selector else 0xbf18,vss_index)*table(data,0xc0e6 if selector else 0xc108,rpm_index)//2048)
                    rate=min(32767,table(data,0xbed0 if selector else 0xbee8,vss_index)*table(data,0xc12a if selector else 0xc14c,rpm_index)//2048)
                if rising:
                    elapsed=decaying=0
                    target=min(desired,ceiling)
                elif elapsed>=hold or decaying:
                    decaying=1;target=max(0,old-rate)
                    if target<=desired:target=desired;slow_latch=0
                else:
                    elapsed=min(4800,elapsed+min(4800,interval));target=old
                moving=int(vss>word(data,0xbf88) or not closed)
                target=max(target,minimum) if moving else target
                if desired>=target:new=min(target,min(32767,old+table(data,0xbf54,tps_index)))
                elif moving:new=target
                else:new=old
                new=min(new,target)
                if vss>word(data,0xbf88):speed_latch=1
                elif new<=word(data,0xbf8a):speed_latch=0
                elif not speed_latch:new=word(data,0xbf8a)
                demand=max(0,new-data[0xbbcc]*128)
                gate=int(demand==0)
                air=min(32767,table(data,0xbeaa,ect_index)*demand//2048)
            else:
                slow_latch=new=0
            latch=int((previous_idle or latch) and not idle and closed)
            previous_idle=idle
            if closed:
                if air<residual or (latch and not residual):residual=air
            elif abs(air-residual)>word(data,0xbf84):residual=air
            final=residual
            if cap:final=min(final,word(data,0xbf86)) if vss>word(data,0xbf88) else 0
            elif latch:final=min(final,data[0xc16e]*128)
            f.call(0x38f10,end=0x393f0)
            actual=(w(f,0x993c),w(f,0x9fe0),b(f,0x98df),b(f,0x9f9c),b(f,0x98d5),w(f,0x98d2),b(f,0x98e7))
            state=(new,elapsed,decaying,slow_latch,speed_latch,residual,previous_idle)
            ck(actual,state,f"dashpot state {ect} {selector} {interval} {cap} {ix}")
            ck((w(f,0x98f8),b(f,0x98de),b(f,0xa292),b(f,0x98e5),w(f,0x9954)),(air,gate,1-gate,latch,final),"dashpot air")
            if running:ck(w(f,0x993e),target,"dashpot target")
            rows.append(dict(ect=ect,selector=selector,interval=interval,cap=cap,stage=ix,tps=tps,rpm=rpm,
                             vss=vss,running=running,closed=closed,idle=idle,prior=old,minimum=minimum,desired=desired,target=target,
                             accumulated=elapsed,decaying=decaying,slow_latch=slow_latch,speed_latch=speed_latch,
                             follower=new,air=air,feedback_enable=gate,departure_latch=latch,residual=residual,final=final))
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_transient_{name}.csv":ref.table(fn(data)) for name,fn in (
        ("target",rpm_adjust_trials),("speed",speed_air_trials),("start",start_air_trials),
        ("accessory",accessory_trials),("auxiliary",auxiliary_trials),("dashpot",dashpot_trials))}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:
            a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
