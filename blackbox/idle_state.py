"""Trace the Black Box idle bank transition, transient flags and scheduler."""
import argparse, hashlib
from itertools import product
from pathlib import Path
from collections import Counter
import reference as ref
from actuator_path import Replay, word, table
from airflow import s16, rounded_blend
from spark_control import trunc
from idle_control import words, bytes_, longs, l, frame, axis
from transient_fuel import w,b,ck,clamp,reg
from idle_memory import HOMEREGS, getregs, motor_reference
from engine_reference import ReferenceBoot

def range_trials(data):
    f=Replay(data);rows=[]
    for pattern,other in product(range(8),(0,7,0xc0,0xc7)):
        raw=(pattern<<3)|other
        f.put(0x8800,raw);f.call(0x48286,end=0x482b0)
        decoded=data[0x23b8e+pattern];normalized=3 if decoded==7 else decoded
        ck((b(f,0x9d64),b(f,0x9d63)),(decoded,normalized),"range decode")
        rows.append(dict(raw=raw,pattern=pattern,decoded=decoded,normalized=normalized,pending_mode=int(normalized>4)))
    return rows

def supply_trials(data):
    f=Replay(data);rows=[]
    for power,voltage,old in product((0,1),(0,84,85,86,104,105,106,170,171,172,255),(0,1)):
        f.put(0x99c7,voltage)
        f.call(0x4c79e,end=0x4c7ac)
        high=int(voltage>171);ck(b(f,0x9ca9),high,"high-voltage producer")
        bytes_(f,((0x9d51,power),(0x98e1,old),(0x98e2,1),(0x9cef,1)))
        f.call(0x2de7a,end=0x2deb8)
        inhibit=int(bool(power and (voltage<data[0xba21] or high)))
        low=int(bool(power and voltage<=data[0xba22]))
        retain=0 if power and voltage>data[0xba22] else old
        ck((b(f,0x9cef),b(f,0x98e2),b(f,0x98e1)),(inhibit,low,retain),"voltage gate")
        rows.append(dict(power=power,voltage=voltage,prior_start_latch=old,high=high,inhibit=inhibit,low_rate=low,start_latch=retain))
    return rows

def selector_trials(data):
    f=Replay(data);rows=[]
    # Distinct state stores, complete branch including real $054800 helper.
    for old_mode,selected,mode,load,cold,slow,idle,profile,clock,pending,mem in product(
        (0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1),(0,1,2),(0,1,2),(0,1),(0,1)):
        if idle and not slow: continue
        if not pending and clock==1: continue
        now=1000
        # 0: both clocks in future and not within recent-selector window;
        # 1: pending timeout due; 2: recent switch window still open.
        pending_end=1000 if clock==1 else 1200
        recent=1100 if clock==2 else 900
        map_old=6000;rpm_old=4000
        map_now=8000 if profile==1 else 6000
        rpm_now=3700 if profile==2 else 4000
        initial_a=12000 if mem else 1000;initial_b=19000 if mem else 26000
        ma=1200;mb=20 if mem else 9000
        index=512
        frame(f);reg(f,"D5",slow)
        bytes_(f,((0x9d63,6 if mode else 4),(0x98d0,old_mode),(0x98cc,selected),
                  (0x98e6,pending),(0x98c3,load),(0x98ee,cold),(0x98c9,idle),(0x98ed,0)))
        words(f,((0x9942,map_old),(0x9944,rpm_old),(0x9ca0,map_now),(0x9a94,rpm_now),(0x9956,index),
                 (0x9958,100),(0x9912,1),(0x9914,1),(0x990a,ma),(0x990c,mb),
                 (0xbe60,initial_a),(0xbe66,initial_b),(0x98c4,initial_a),(0x991a,initial_b)))
        longs(f,((0x9d6c,now),(0x9fea,recent),(0x9fe2,pending_end),(0x9ff8,11),(0x9ffc,22)))
        map_f=rounded_blend(map_old,map_now,word(data,0xbc1e)) if idle else map_now
        rpm_f=rounded_blend(rpm_old,rpm_now,word(data,0xbc20)) if idle else rpm_now
        dm=max(0,map_now-map_f) if idle else 0
        dr=max(0,rpm_f-rpm_now) if idle else 0
        cap=table(data,0xbc2a,index)
        a,z=initial_a,initial_b;aa,bb=ma,mb
        air=100;inhibit=0;hold,end=11,22;sel=selected;late=pending
        action=0
        if old_mode!=mode:
            if mode:
                if sel:recent=now+word(data,0xc0a0)
                late=0
                bb=clamp(bb,max(0,aa-aa*word(data,0xbbc6)//2048),min(32767,aa+aa*word(data,0xbbc4)//2048))
                z=clamp(z,max(0,a-word(data,0xbd20)),min(32767,a+word(data,0xbd22)))
                air=table(data,0xbc72,index);sel=0;action=1
                hold=now+word(data,0xbc94)+(word(data,0xbc9e) if cold else 0)
                end=hold+word(data,0xbc96)+(word(data,0xbca0) if cold else 0)
                inhibit=1
            else:
                late=1;pending_end=now+word(data,0xbc26)
        if late:
            fast=dm>=word(data,0xbc22) or dr>=word(data,0xbc24) or not slow
            due=now>=pending_end or now<recent
            if fast or due:
                action=2 if fast else 3;late=0
                aa=clamp(aa,max(0,bb-bb*word(data,0xbbca)//2048),min(32767,bb+min(32767,bb*word(data,0xbbc8)//2048)))
                a=clamp(a,max(0,z-word(data,0xbd22)),min(32767,z+word(data,0xbd20)))
                if fast:air=table(data,0xbc4c,index)
                sel=1;inhibit=1
                hold=now+word(data,0xbc6e)+(word(data,0xbc9a) if cold else 0)
                end=hold+word(data,0xbc70)+(word(data,0xbc9c) if cold else 0)
        f.call(0x2df3e,end=0x2e1a6)
        observed=(b(f,0x98d0),b(f,0x98cc),b(f,0x98e6),w(f,0x9942),w(f,0x9944),w(f,0x9946),w(f,0x9948),w(f,0x9fc8),w(f,0x9958),b(f,0x98ed),l(f,0x9fea),l(f,0x9fe2),l(f,0x9ff8),l(f,0x9ffc),w(f,0x990a),w(f,0x990c),w(f,0x98c4 if load else 0xbe60),w(f,0x991a if load else 0xbe66))
        expected=(mode,sel,late,map_f,rpm_f,dm,dr,cap,air,inhibit,recent,pending_end,hold,end,aa,bb,a,z)
        ck(observed,expected,f"selector {old_mode,selected,mode,load,cold,slow,idle,profile,clock,pending,mem}")
        rows.append(dict(old_mode=old_mode,old_selector=selected,mode=mode,load=load,cold=cold,slow=slow,idle=idle,profile=profile,clock=clock,prior_pending=pending,memory_case=mem,action=action,selector=sel,pending=late,map_filtered=map_f,rpm_filtered=rpm_f,map_delta=dm,rpm_drop=dr,cap=cap,air=air,inhibit=inhibit,recent_deadline=recent,pending_deadline=pending_end,hold=hold,end=end,mult_A=aa,mult_B=bb,learn_A=a,learn_B=z))
    return rows

def shift_air_trials(data):
    f=Replay(data);rows=[]
    for running,pending,prior,cap,error,now,old in product(
           (0,1),(0,1),(0,100,900,32700),(0,1000,2359),(-385,-384,0,400),(999,1000,1099,1100),(0,1)):
        bytes_(f,((0x9a96,running),(0x98e6,pending),(0x98ed,old)))
        words(f,((0x9958,prior),(0x9fc8,cap),(0xa286,error)))
        longs(f,((0x9d6c,now),(0x9ff8,1000),(0x9ffc,1100)))
        air=prior;inhibit=old
        if running:
            if pending:air=min(cap,min(32767,air+word(data,0xbc28)));inhibit=int(cap>0)
            elif now<1000:inhibit=1
            else:
                if error>=-word(data,0xba18):air=0
                inhibit=int(now<1100)
        f.call(0x393f0,end=0x3946e)
        ck((w(f,0x9958),b(f,0x98ed),b(f,0xa293)),(air,inhibit,int(air!=0)),"shift air")
        rows.append(dict(running=running,pending=pending,prior=prior,cap=cap,error=error,now=now,prior_inhibit=old,air=air,inhibit=inhibit,nonzero=int(air!=0)))
    return rows

def map_gate_trials(data):
    f=Replay(data);rows=[]
    for admitted,prior,flag,map_now,old,now in product((0,1),(0,1),(0,1),(4000,5000,5716,5717,5718,6000),(5000,), (999,1000,1001)):
        bytes_(f,((0x98d7,admitted),(0x98e8,prior),(0x98e4,flag)))
        words(f,((0x9ca0,map_now),(0x9920,old)));longs(f,((0x9d6c,now),(0x9968,1000)))
        out=flag;base=old;deadline=1000
        if not admitted:out=0
        elif not prior:base=map_now;deadline=now
        else:
            out=int(max(0,map_now-old)>=word(data,0xbd08))
            if now>=deadline:base=map_now;deadline=now+word(data,0xbd0a)
        f.call(0x2e258,end=0x2e2b6)
        ck((b(f,0x98e4),b(f,0x98e8),w(f,0x9920),l(f,0x9968)),(out,admitted,base,deadline),"MAP reserve gate")
        rows.append(dict(admitted=admitted,prior_admitted=prior,prior_flag=flag,map=map_now,prior_map=old,now=now,flag=out,base=base,deadline=deadline))
    return rows

def temp_trials(data):
    f=Replay(data);rows=[]
    for ect,tft,iat in product((0,176,177,255),(0,26,27,28,255),(0,100,192,193,255)):
        bytes_(f,((0xbe84,ect),(0x9cab,tft),(0x9c92,iat)))
        f.call(0x5df50)
        idx=axis(ect);tf=tft*16;air=min(3072,iat*16)
        result=(idx,tf,int(tft<data[0xbc98]),iat,air,table(data,0xbd28,air),table(data,0xbd42,air))
        ck((w(f,0x992a),w(f,0x9956),b(f,0x98ee),b(f,0x992c),w(f,0x9940),w(f,0x9fb6),w(f,0x9fb8)),result,"temperature axes")
        rows.append(dict(ect=ect,tft=tft,iat=iat,ect_index=idx,tft_index=tf,cold_tft=result[2],iat_index=air,adjust_A=result[5],adjust_B=result[6]))
    return rows

TRIALS=(("range",range_trials),("supply",supply_trials),("selector",selector_trials),("shift_air",shift_air_trials),("map_gate",map_gate_trials),("temp",temp_trials))

def override_trials(data):
    f=Replay(data);rows=[]
    for mode,sign,force,reset,other,lock,homing,inhibit,prior_home in product(
           (0,1,2,3),(0,1),(0,1),(0,1),(0,1),(0,1,2,3),(0,1),(0,1),(0,1)):
        frame(f)
        bytes_(f,((0xb786,(lock&1)|(reset*8)),(0xb787,0x80 if lock&2 else 0),
                  (0xb788,force*8),(0xa28f,other),(0x9f9f,prior_home),(0x9cf0,homing),
                  (0x9cef,inhibit),(0x98f1,1),(0x98f0,1),(0x98f2,0),(0x98e3,1)))
        words(f,((0x98f4,22),(0x9fa0,33),(0xa9f8,123),(0xbe7a,177)))
        longs(f,((0xaed4,(mode<<24)|(sign<<16)|456),))
        absolute=33;offset=22;direct=blocked=1;plus=0;seen=prior_home;home=homing;pos=177;fault=1
        reset_bit=reset
        if force:direct=blocked=plus=1;absolute=123;offset=0
        else:
            reset_bit=0
            if reset or other or mode==1 and sign:
                if reset or not seen:home=1;pos=word(data,0xde9c);fault=0
                if not reset:seen=1
                direct=blocked=offset=0;plus=1
            elif mode==1:
                direct=blocked=plus=1;absolute=456;offset=0;seen=0
            elif mode==2:
                direct=0;blocked=data[0xba1f];plus=int(not sign);offset=456;seen=0
            elif lock&1:
                direct=0;blocked=int(not(lock&2))
                # offsets, sign and one-shot home retain in this branch.
            else:direct=blocked=offset=0;plus=1;seen=0
        normal=int(not direct and not offset and not home and not inhibit)
        f.call(0x2dcc2,end=0x2de34)
        ck((b(f,0x98f0),b(f,0x98f1),b(f,0x98f2),w(f,0x98f4),w(f,0x9fa0),
            b(f,0x9f9f),b(f,0x9cf0),w(f,0xbe7a),b(f,0x98e3),b(f,0x9f91),b(f,0x9f90),b(f,0xb786)&8),
            (blocked,direct,plus,offset,absolute,seen,home,pos,fault,int(mode in (1,2)),normal,reset_bit*8),
            f"override {mode,sign,force,reset,other,lock,homing,inhibit,prior_home}")
        rows.append(dict(mode=mode,sign=sign,force=force,reset=reset,other=other,lock=lock,prior_homing=homing,supply_inhibit=inhibit,prior_home=prior_home,blocked=blocked,direct=direct,plus=plus,offset=offset,absolute=absolute,home_latch=seen,homing=home,position=pos,fault=fault,normal=normal,reset_bit=reset_bit))
    return rows

def gate_expected(f):
    d=f.data;error=s16(w(f,0xa286));age=l(f,0x9a98)
    early=error<=0 and b(f,0x98c6) and b(f,0xbe84)>=d[0xbd06]
    limit=w(f,0x9fa2) if error>0 else 0 if early else w(f,0x9fa4)
    admit=not any(b(f,a) for a in (0x98f0,0x98c2,0x98d6,0x98ed,0x9cf0,0x9cef)) and age>=limit and (
        b(f,0x98d4) if error>0 else b(f,0x98c9) or abs(error)>w(f,0xa284) and not d[0x148ed])
    return abs(error),int(bool(admit)),b(f,0x98eb) if b(f,0x98f0) else int(bool(early and age<w(f,0x9fa4)))

def target_expected(f):
    d=f.data
    target=w(f,0xa2a0) if b(f,0x9d8a) else clamp(
        (sum(w(f,a) for a in (0xa2a2,0xa2ce,0xa284,0xa28a))&65535)+(1 if b(f,0x9d8b) else -1)*w(f,0x9d8c),0,65535)
    target=min(target,word(d,0xefa6 if b(f,0xb788)&4 else 0xc2ba))
    return target,clamp(w(f,0x9a94)-target,-10240,10240)

def air_expected(f):
    d=f.data
    scaled=min(32767,(w(f,0x98fe)*w(f,0x9926)//2048)&65535)
    correction=clamp(trunc(s16(w(f,0x9902))*s16(w(f,0x9932)),2048),-32768,32767)
    other=min(32767,(w(f,0x9900)*w(f,0x9908)//2048)&65535)
    total=clamp(scaled+correction+other+w(f,0x9954),0,32767)
    demand=w(f,0xbe6c) if not b(f,0x9a96) and b(f,0xbe84)<d[0xba30] else total
    position=table(d,0xba46,min(4096,demand//8))
    if b(f,0x98f1):position=w(f,0x9fa0)
    elif b(f,0xab12):position=table(d,0xba46,min(4096,w(f,0xab14)//8))
    else:position=clamp(position+(1 if b(f,0x98f2) else -1)*w(f,0x98f4),0,400)
    reduced=max(0,total-min(32767,w(f,0xa410)*word(d,0xc170)//512))
    diff=max(0,table(d,0xba46,total//8)-table(d,0xba46,reduced//8))
    return scaled,correction,other,total,demand,position,int(demand==0),diff

class IdleBoot(ReferenceBoot):
    """Read-only scheduler, real interrupt vectors, synthetic external input codes."""
    def __init__(self,data):
        self.sensor={0x99c5:50,0x99c7:128,0x99ce:16,0x99cf:60,0x99d0:112,0x99d3:70}
        self.order=[];self.checks=Counter();self.motor=None;self.gate=None;self.subtotal=None;self.air=None
        self.pending_gate=None;self.select_snapshot=None;self.events=Counter()
        super().__init__(data,70,50)

    def until_idle(self,entry,limit):
        # The longer running interval reaches the stock segment checksum.
        super().until_idle(entry,max(limit,750000))

    def complete_spi(self):
        base=self.read(0xace0,4);dest=n=0
        if self.round and base!=0xff99a4:
            rx=bytearray(32)
            if self.read(0xfc1c)&128 and self.read((base&65535)+12,4)==0x23a6a:
                dest=self.read((base&65535)+8,4);n=self.read((base&65535)+22)
                ref.require((dest,n) in ((0xff99bb,10),(0xff99c5,9),(0xff99ce,8)),"periodic input extent")
                for a,v in self.sensor.items():
                    a+=0xff0000
                    if dest<=a<dest+n:rx[2*(a-dest+1)+1]=v
                self.events[(dest,n)]+=1
            self.cpu.mem_write(0xfffd00,bytes(rx))
        super().complete_spi()
        # Parent supplies a fixed 128 for the periodic voltage input.
        # Replace only the modeled RX word, after the parent's completion
        # setup, before the original QSPI ISR copies it into software RAM.
        if dest and dest<=0xff99c7<dest+n:
            self.put(0xfd00+2*(0xff99c7-dest+1),self.sensor[0x99c7],2)

    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        d=self.data
        if pc in (0x500f2,0x4825e,0x58ecc,0x37800,0x2a806,0x2de72,0x38f10):
            self.order.append(pc)
        if pc==0x482b0:
            raw=b(self,0x8800);code=d[0x23b8e+((raw>>3)&7)]
            ck((b(self,0x9d64),b(self,0x9d63)),(code,3 if code==7 else code),"scheduled range")
            self.checks["range"]+=1
        elif pc==0x2de7a:
            power=b(self,0x9d51);volts=b(self,0x99c7)
            self.pending_gate=(int(bool(power and (volts<d[0xba21] or b(self,0x9ca9)))),
                int(bool(power and volts<=d[0xba22])),0 if power and volts>d[0xba22] else b(self,0x98e1))
        elif pc==0x2deb8:
            ck((b(self,0x9cef),b(self,0x98e2),b(self,0x98e1)),self.pending_gate,"scheduled motor voltage")
            self.pending_gate=None;self.checks["voltage"]+=1
        elif pc==0x2df3e:
            self.select_snapshot=(w(self,0x9942),w(self,0x9944),w(self,0x9ca0),w(self,0x9a94),b(self,0x98c9))
        elif pc==0x2e1a6:
            oldmap,oldrpm,mapnow,rpmnow,idle=self.select_snapshot
            fm=rounded_blend(oldmap,mapnow,word(d,0xbc1e)) if idle else mapnow
            fr=rounded_blend(oldrpm,rpmnow,word(d,0xbc20)) if idle else rpmnow
            ck((b(self,0x98d0),w(self,0x9942),w(self,0x9944),w(self,0x9946),w(self,0x9948)),
               (int(b(self,0x9d63)>4),fm,fr,max(0,mapnow-fm),max(0,fr-rpmnow)),"scheduled range tracking")
            self.select_snapshot=None;self.checks["selector"]+=1
        elif pc in (0x2e1b2,0x2e4c6):
            ck((w(self,0xa27e),s16(w(self,0xa286))),target_expected(self),"scheduled target")
            self.checks["target"]+=1
            if pc==0x2e1b2:self.gate=gate_expected(self)
        elif pc==0x2e258:
            ck((w(self,0x994a),b(self,0x98d7),b(self,0x98eb)),self.gate,"scheduled feedback admission")
            self.gate=None;self.checks["admit"]+=1
        elif pc==0x2e2c2:
            self.subtotal=clamp(sum(s16(w(self,a)) for a in (0x994c,0x9952,0x98c0))+sum(w(self,a) for a in (0x9916,0x991e,0x98dc,0x9958,0x9922)),0,32767)
        elif pc==0x2e31e:
            ck(w(self,0x9926),self.subtotal,"scheduled air subtotal")
            self.subtotal=None;self.checks["subtotal"]+=1
        elif pc==0x2e576:self.air=air_expected(self)
        elif pc==0x2e710:
            ck((w(self,0x9928),s16(w(self,0x9930)),w(self,0x9910),w(self,0x992e),w(self,0x98ca),w(self,0xbe78),b(self,0x98c7),w(self,0x9f94)),self.air,"scheduled IAC demand")
            self.air=None;self.checks["air"]+=1
        elif pc==0x500f2:
            s=getregs(self,HOMEREGS)
            motor_reference(s,w(self,0x81e2))
            port=(b(self,0x9d5e)&0xf3)|((d[0x23bcc+s["phase"]]<<2)&12)
            self.motor=(s,port)
        elif pc==0x50282:
            s,port=self.motor
            actual=getregs(self,HOMEREGS)
            for key in ("position","phase","homing","div","open_lock","close_lock","open_time","close_time","adjust"):
                ck(actual[key],s[key],f"scheduled motor {key}")
            ck((b(self,0x9d5e),b(self,0xc002)),(port,port),"scheduled physical-boundary shadow")
            self.motor=None;self.checks["motor"]+=1

    def tick(self,period,rawgear,tps,map_,voltage):
        self.sensor.update({0x99c5:tps,0x99c7:voltage,0x99d3:map_})
        self.throttle=tps;self.pressure=map_
        # External bus input register and synthetic timer count only.
        self.put(0x8800,rawgear<<3)
        self.put(0x81e2,(w(self,0x81e2)+1400)&65535,2)
        if period and self.round%4==0:
            self.reference_event(period,(w(self,0x9a9e)+17)&255)
        self.order.clear()
        # The ROM actively sets FA22 to level zero at voltage inhibition.
        # A disabled interrupt must not be injected; TPU7 still clocks tasks.
        self.round+=1
        level=b(self,0xfa22)&7
        if level:
            ref.require(b(self,0xfa25)!=0,"enabled motor timer without period")
            self.interrupt(b(self,0xfa23),level);self.drain_spi()
        else:ck(w(self,0xfa22),word(self.data,0x2328c),"disabled motor timer config")
        ref.require(b(self,0xfe0b)&128,"TPU7 disabled")
        self.put(0xfe21,b(self,0xfe21)|128)
        self.interrupt((b(self,0xfe09)&0xf0)|7,b(self,0xfe08)&7);self.drain_spi()
        ck((b(self,0xfe21)&128,w(self,0x9d6e)),(0,self.round+1),"scheduler tick")
        expected=[0x500f2] if level else []
        if (self.round+1)%2==0:expected += [0x4825e,0x2de72]
        if (self.round+1)%4==0:expected += [0x58ecc,0x38f10]
        if (self.round+1)%16==0:expected += [0x37800,0x2a806]
        ck(self.order,expected,f"real scheduled order tick {self.round}")

# Separate speed/throttle/pressure/voltage stimuli; no vehicle/engine plant.
SCENARIO=((0,24,0,0,50,70,128),(1,72,1500,0,50,70,128),
          (2,64,1500,5,50,70,128),(3,80,2300,4,50,110,128),
          (4,44,900,4,110,120,128),(5,208,1600,4,50,70,128),
          (6,16,1600,4,50,70,100),(7,16,1600,4,50,70,180),
          (8,40,1600,4,50,70,128))

def boot_trials(data):
    f=IdleBoot(data);f.boot();rows=[]
    for stage,n,period,gear,tps,map_,voltage in SCENARIO:
        for _ in range(n):
            f.tick(period,gear,tps,map_,voltage)
            rows.append(dict(stage=stage,tick=f.round,period=period,raw_gear=gear,raw_tps=tps,raw_map=map_,raw_voltage=voltage,
                running=b(f,0x9a96),age=l(f,0x9a98),rpm=w(f,0x9a94),ect=b(f,0xbe84),tps=b(f,0x9c9c),
                decoded=b(f,0x9d63),selector=b(f,0x98cc),pending=b(f,0x98e6),shift_air=w(f,0x9958),
                inhibit=b(f,0x98ed),closed=b(f,0x98ec),admit=b(f,0x98d7),map_gate=b(f,0x98e4),
                target=w(f,0xa27e),error=s16(w(f,0xa286)),subtotal=w(f,0x9926),total=w(f,0x992e),
                desired=w(f,0xbe78),position=w(f,0xbe7a),phase=b(f,0x9cec),latch=b(f,0xc002),
                supply_inhibit=b(f,0x9cef),low_rate=b(f,0x98e2),rate=w(f,0x98ce),
                fuel_scale=w(f,0xb4ae),motor_checks=f.checks["motor"],target_checks=f.checks["target"],
                air_checks=f.checks["air"],admission_checks=f.checks["admit"],
                order=" ".join(f"{pc:06X}" for pc in f.order)))
    ck(bytes(f.cpu.mem_read(0,ref.SIZE)),data,"ROM immutable")
    ref.require(all(getattr(f,a) is None for a in ("motor","gate","subtotal","air","pending_gate","select_snapshot")),"unfinished instruction checks")
    ref.require(f.checks["motor"]>f.round-60 and f.checks["admit"]>100 and f.checks["air"]>100,"scheduler coverage")
    ref.require({r["selector"] for r in rows if r["running"]}=={0,1},"bank transition absent")
    ref.require(any(r["admit"] for r in rows) and any(r["inhibit"] for r in rows),"missing feedback transition")
    ref.require(any(r["supply_inhibit"] for r in rows) and any(r["low_rate"] for r in rows),"voltage boundary not exercised")
    return rows

TRIALS=TRIALS+(("override",override_trials),("boot",boot_trials))

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_state_{name}.csv":ref.table(fn(data)) for name,fn in TRIALS}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path);a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
