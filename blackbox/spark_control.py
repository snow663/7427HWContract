"""OS 16263425 spark tables, knock-count correction, and CS4 timing command replay.

Exact donor only; isolated states are synthetic, whole boots use modeled inputs.
No live ECU commands, firmware changes, or physical ignition actuation.
"""
import argparse
import hashlib
from itertools import product
from pathlib import Path

import reference as ref
from actuator_path import Replay, word, table
from airflow import s16, AirBoot
from grids import predict
from transient_fuel import w, b, pw, dec, reg, ck, clamp

LO, HI = -1440, 1439

def clip(a): return clamp(a, LO, HI)
def sw(f,a): return s16(w(f,a))
def signed_put(f,a,v): pw(f,a,v&65535)
def trunc(n,d): return (abs(n)//d)*(-1 if n<0 else 1)

def curve(data,base,index,width=2,signed=False):
    i,f=divmod(index,256)
    x=base+i*width
    a=int.from_bytes(data[x:x+width],"big",signed=signed)
    c=int.from_bytes(data[x+width:x+2*width],"big",signed=signed)
    dx=(c-a)*f
    return a+(-1 if dx<0 else 1)*((abs(dx)+128)//256)

def byte_grid(data,base,stride,x,y):
    return (predict(data,base,stride,x,y,1,False)-120)*8

def ect_indices(ect):
    return (ect*16,clamp((ect-17)*16 if ect<=177 else 2560+(ect-177)*32,0,4096))

def rpm_indices(speed):
    q=min(3840,speed//8)
    return q,min(q,3328),clamp(q-256,0,3584)

def base_lookup(data,speed,pressure,low_tps_map):
    x=clamp(pressure//4-768,0,4608)
    y=(min(3840,speed//4 if speed<=6144 else speed//8+768)
       if low_tps_map else min(3840,speed//8))
    address=0xcb5a if low_tps_map else 0xca1a
    return address,x,y,byte_grid(data,address,20,x,y)

def modifiers(data,speed,pressure,tps,ect,iat,baro,low_tps_map,mode,qual,secondary,ratio,disable_iat):
    a,b,c=rpm_indices(speed)
    ec,ec2=ect_indices(ect)
    _,x,_,base=base_lookup(data,speed,pressure,low_tps_map)
    source=pressure if ect>data[0xc936] else tps
    temp=byte_grid(data,0xce10 if low_tps_map else 0xcc9a,22,min(0x1500,source//4),ec2)
    gain=0 if disable_iat else byte_grid(data,0xd178,14,b,min(0x1c00,iat*32))
    factor=s16(predict(data,0xd30e,28,b,min(0x1400,pressure//4),2,True))
    air=trunc(gain*factor,2048)
    mixture=0
    if mode==2 or qual:
        ro=clamp((ratio-0xccd)*256//0xcd,0,0xf00)
        mixture=8*clamp(trunc((predict(data,0xd01c,16,ro,c,1,False)-120)*table(data,0xddc2,x),2048),-120,135)
    second=(curve(data,0xd10c,c,1)-120)*8 if secondary else 0
    baro_term=byte_grid(data,0xd11c,4,clamp(baro//8-0x780,0,0x300),min(0x500,tps//4))
    return base,temp,air,mixture,second,baro_term

def pid_value(angle): return clamp(trunc(angle,8)+128,0,255)

def pid_read(f,angle):
    signed_put(f,0x9a10,angle)
    reg(f,"A0",0xffdfe8);reg(f,"D1",0)
    ck(f.call(0x634c4,0x0e)&255,0,"timing PID width")
    ck(b(f,0xdfe8),pid_value(angle),"timing PID conversion")
    return b(f,0xdfe8)

def pid_trials(data):
    f=Replay(data);rows=[]
    for angle in sorted(set(range(-32768,32768,257))|set(range(-1040,-1008))|set(range(1000,1040))|set(range(-17,18))|{-32768,32767,-1440,1439}):
        value=pid_read(f,angle)
        rows.append(dict(internal=angle,pid_0E=value,display_half_degrees=value-128))
    return rows

def indices_trials(data):
    f=Replay(data);rows=[]
    # Enter the real scheduled preparation parent, stop at the ECT-index store.
    for ect in range(256):
        dec(f,0xbe84,ect);dec(f,0x9c97,255-ect);dec(f,0x9d4d,0)
        f.call(0x3658c,end=0x3675e)
        ec,ec2=ect_indices(ect)
        ck((w(f,0xa18c),w(f,0x9a3a),w(f,0x9a3c)),((255-ect)*16,ec,ec2),"ECT indices")
        rows.append(dict(ect=ect,starting_ect=255-ect,index=ec,nonlinear_index=ec2))
    return rows

def configure_base(f,speed,pressure,tps,ect,iat,baro,prior,mode,qual,secondary,ratio,disable_iat):
    ec,ec2=ect_indices(ect)
    for a,v in [(0x9a94,speed),(0x9ca0,pressure),(0x9ca4,tps),(0x9a8e,5000),
                (0x9a3a,ec),(0x9a3c,ec2),(0xbe86,baro),(0x9b8e,ratio),
                (0xa18c,ect*16),(0x9a72,HI),(0x9a40,0)]:
        pw(f,a,v)
    for a,v in [(0x9c9c,0),(0xbe84,ect),(0x9c92,iat),(0x9a96,1),
                (0x9a82,prior),(0x9d4a,mode),(0x9d76,qual),(0x9d4b,secondary),(0xaf89,disable_iat),
                (0xaff5,0),(0xa290,0),(0xa291,0),(0x9a4e,0),(0x9a16,1)]:
        dec(f,a,v)

def base_trials(data):
    f=Replay(data);rows=[]
    # Explicitly vary TPS qualifier to cross the low_tps_map/normal table selection.
    for speed,p,ect,prior,tps_gate in product((0,2047,2048,6100,6144,6145,12345,24576,30720,40000),
            (0,3072,10000,20480,65535),(0,130,225,255),(0,1),(0,20)):
        tps=1600 if tps_gate==0 else 9000
        iat=(speed+p+ect)%256;baro=15360+((p+ect)%10)*683
        mode=2 if (p+ect)%3==0 else 4
        qual=int((p+speed)%7==0);secondary=int((p+ect)%5==0)
        ratio=(2048,4096,65535)[(p+ect)%3];disable=(speed+ect)%5==0
        configure_base(f,speed,p,tps,ect,iat,baro,prior,mode,qual,secondary,ratio,disable)
        dec(f,0x9c9c,tps_gate)
        # Reset only the isolated model's start-enrichment state; real code is read only.
        signed_put(f,0x9a18,64);pw(f,0x9a28,0)
        f.call(0x256d4,end=0x26000)
        low_tps_map=int((tps_gate<=min(255,data[0xc934]+data[0xc935]) if prior else tps_gate<data[0xc934])
                 and 5000<word(data,0xc9c8))
        x0,x1,x2=rpm_indices(speed)
        bx=clamp(p//4-768,0,4608)
        ck((w(f,0xa1ca),w(f,0xa1ce),w(f,0xa1cc),w(f,0xa1b2)),(x0,x1,x2,bx),"spark axes")
        ck(b(f,0x9a7d),low_tps_map,"low_tps_map map selection")
        terms=modifiers(data,speed,p,tps,ect,iat,baro,low_tps_map,mode,qual,secondary,ratio,disable)
        addresses=(0x9a0a,0xa1ae,0xa1b4,0xa1c0,0xa1c2,0x9a2a)
        ck(tuple(sw(f,a) for a in addresses),terms,"spark table terms")
        ck(sw(f,0x9a66),s16(sum(terms)+64),"unclamped additive subtotal")
        rows.append(dict(speed=speed,map=p,tps=tps,ect=ect,iat=iat,baro=baro,prior_low_tps_map=prior,
                         tps_code=tps_gate,low_tps_map=low_tps_map,mode=mode,qualifier=qual,secondary=secondary,
                         ratio=ratio,iat_disabled=int(disable),base=terms[0],coolant=terms[1],
                         iat_term=terms[2],mixture=terms[3],secondary_term=terms[4],
                         baro_term=terms[5],adaptive_add=64,subtotal=sw(f,0x9a66)))
    return rows

def knock_reference(data,base,rpm,p,ect,monitor,low_tps_map,hold,age,armed,old_retard,timeout_retard,
                    old_counter,new_counter,learn_index,mode,qual,secondary,fault):
    ec=ect*16
    x,_,rx=rpm_indices(rpm)
    eligible=int(not hold and (monitor>=data[0xc93a] or ect>=data[0xc937]))
    active=eligible and (not low_tps_map or data[0xc955])
    if not active:
        timeout_retard=max(0,timeout_retard-word(data,0xc932)) if not hold else timeout_retard
        return dict(active=0,eligible=eligible,age=age,armed=armed,retard=0,learned=0,other_retard=timeout_retard,
                    counter=new_counter,corrected=clip(base-timeout_retard),new_activity=None)
    if old_retard>0:
        xi=clamp(rpm//8-256,0,0xe00)
        limit=min(80,curve(data,0xd89c,xi,1)*table(data,0xdc32,ec)//2048)
        armed=int(limit<=age)
        age=min(80,age+1)
    xi=clamp(p//4-0x400,0,0x1000)
    learned=trunc(table(data,0xd9bc,xi)*s16(word(data,0xd9f8+2*learn_index)),2048)
    learned=trunc(learned*table(data,0xd9de,min(0x800,rpm//16)),2048)
    count=(new_counter-old_counter)&65535
    retard=old_retard
    if count:
        increase=min(HI,count*curve(data,0xd64e,x,1)*15//0x27d7)
        retard=s16(retard+clip(trunc(increase*table(data,0xdc10,ec),2048)))
    else:
        if armed:
            retard=trunc(retard*table(data,0xd8ac,x),2048)
            age,armed=0,0
        retard=max(0,retard)
    if fault: retard=s16(word(data,0xc93c))
    max_retard=byte_grid(data,0xd65e,22,min(0x1400,p//4),rx)
    factor=table(data,0xdcc4 if mode==2 or qual or secondary else 0xdca2,ec)
    retard=min(retard,clip(trunc(max_retard*factor,2048)))
    if timeout_retard>0: timeout_retard=max(0,timeout_retard-word(data,0xc932))
    return dict(active=1,eligible=eligible,age=age,armed=armed,retard=retard,learned=learned,other_retard=timeout_retard,
                counter=new_counter,corrected=clip(base-retard-learned-timeout_retard),new_activity=int(bool(count)))

def knock_trials(data):
    from unicorn import UC_HOOK_CODE
    f=Replay(data);rows=[];visited=[]
    f.cpu.hook_add(UC_HOOK_CODE,lambda cpu,pc,size,ctx: visited.append(pc),begin=0x2640c,end=0x2640c)
    base=560
    for rpm,p,ect,learn,old,delta in product((0,7000,20000,34000),(3072,12000,20480),
                  (133,134,220),(0,8,16),(0,80,400),(0,1,100,700)):
        prior=(65530 if delta==100 else 200)
        new=(prior+delta)&65535
        if rpm==34000: monitor=187
        else: monitor=0
        age=80 if old==400 else 0;armed=0
        hold=int(p==3072 and ect==220);low_tps_map=int(ect==134 and p==12000)
        mode=2 if rpm==20000 else 4;qual=int(learn==8);secondary=int(delta==700)
        fault=int(delta==1 and old==80)
        timeout=16
        # Seed only call-local RAM and live CPU registers, not a new PCM image.
        for a,v in [(0x9a94,rpm),(0x9ca0,p),(0x9a3a,ect*16),(0xa1ca,rpm_indices(rpm)[0]),
                    (0xa1cc,rpm_indices(rpm)[2]),(0x9a0c,hold),(0x9a46,base),(0x9a1c,old),
                    (0xa14e,0),(0x9a2e,timeout),(0xa150,prior),(0x8070,new),(0x9a64,0)]:
            pw(f,a,v)
        for a,v in [(0x9c98,monitor),(0xbe84,ect),(0x9a7d,low_tps_map),(0x9a7a,age),(0x9a7b,armed),
                    (0xa1a8,learn),(0x9d4a,mode),(0x9d76,qual),(0x9d4b,secondary),
                    (0xbb30,2 if fault else 0),(0xa199,0)]:
            dec(f,a,v)
        reg(f,"A4",120);reg(f,"A6",0xffdf00)
        expected=knock_reference(data,base,rpm,p,ect,monitor,low_tps_map,hold,age,armed,old,timeout,
                                 prior,new,learn,mode,qual,secondary,fault)
        visited.clear()
        f.call(0x263d4,end=0x2674a)
        result={k:v for k,v in (
            ("active",int(bool(visited))),("eligible",f.cpu.reg_read(f.reg.UC_M68K_REG_D6)&255),
            ("age",b(f,0x9a7a)),("armed",b(f,0x9a7b)),("retard",sw(f,0x9a1c)),
            ("learned",sw(f,0xa14e)),("other_retard",sw(f,0x9a2e)),("counter",w(f,0xa150)),
            ("corrected",s16(f.cpu.reg_read(f.reg.UC_M68K_REG_D5))),
            ("new_activity",b(f,0xa199) if expected["active"] else None))}
        ck(result,expected,f"knock counter ({rpm},{p},{ect},{learn},{old},{delta})")
        rows.append(dict(rpm=rpm,map=p,ect=ect,monitor=monitor,learn_index=learn,prior_retard=old,delta=delta,
                         low_tps_map=low_tps_map,hold=hold,mode=mode,qual=qual,secondary=secondary,fault=fault,**result))
    return rows


def normal_limit(data,requested,speed,p,subtract,phase_offset):
    floor=byte_grid(data,0xda1a,8,clamp(p//12-256,0,0x600),rpm_indices(speed)[2])
    floor2=clip(s16(word(data,0xda92))+phase_offset)
    mid=clip(max(requested,floor)-subtract)
    return floor,floor2,int(mid<floor2),max(mid,floor2)

def limit_trials(data):
    f=Replay(data);rows=[]
    for speed,p,request,subtract,phase,enable in product((0,8000,32000),(0,12000,65535),
                   (-1440,-300,0,500,1439),(0,120,500),(-240,0,240),(0,1)):
        for a,v in [(0xa1cc,rpm_indices(speed)[2]),(0x9ca0,p),(0xa414,subtract),(0x9a38,phase)]:
            signed_put(f,a,v)
        for a,v in [(0x9a2c,0),(0x9a16,enable),(0xba60,0),(0x9d4c,0),(0x9d49,0),(0xb441,0),
                    (0xa18e,0),(0xa18f,0),(0x9bc8,1),(0x9a7d,0)]:
            dec(f,a,v)
        reg(f,"A6",0xffdf00);reg(f,"A4",120);reg(f,"D5",request&65535)
        floor,floor2,flag,result=normal_limit(data,request,speed,p,subtract,phase)
        f.call(0x2674a,end=0x26d88)
        ck((sw(f,0xa1e2),sw(f,0xa1e4),b(f,0x9a0f),sw(f,0x9a80),sw(f,0xa1c4),
            sw(f,0x9a52),sw(f,0x9a42)),(floor,floor2,flag,result,result,result if enable else 0,result if enable else 0),"normal spark limits")
        rows.append(dict(speed=speed,map=p,request=request,subtract=subtract,phase_offset=phase,
                         enabled=enable,grid_floor=floor,phase_floor=floor2,floor_active=flag,
                         bounded=result,final=sw(f,0x9a42)))
    return rows

def timing_input(f):
    return dict(angle=sw(f,0x9a42),rpm=w(f,0x9a94),ect_index=w(f,0x9a3a),counter=b(f,0x9a7c),
                period=w(f,0x8082),previous=w(f,0xa1c6),state=b(f,0x9a6c),offset=w(f,0x81f2),
                ref_base=w(f,0x81f0),prior_base=w(f,0x81bc),min_dwell=w(f,0x9a74),dwell=w(f,0x9a5e),
                speed_latch=b(f,0x9a63),flag=b(f,0x9d47),gate=bool(b(f,0xba62)&64),
                diag_flag=b(f,0xb788),diag_angle=sw(f,0xa9fa),adj_mode=b(f,0x9d24),
                adjustment=sw(f,0x9d26),adj_byte=b(f,0x9d25),running=b(f,0x9a96),
                previous_count=b(f,0x9a4a),flags=b(f,0x9d5c),status=b(f,0x9a22),
                group=[w(f,a) for a in (0xa1de,0xa1e0,0xa1a4,0xa180)])

def timing_reference(data,v):
    angle,rpm,ect,counter,period,prev,state,offset,ref_base,prior_base,min_dwell,dwell,speed_latch,flag,gate=(
        v[a] for a in ("angle","rpm","ect_index","counter","period","previous","state","offset","ref_base",
                       "prior_base","min_dwell","dwell","speed_latch","flag","gate"))
    # Stock angle is copied at event time. This replay intentionally uses ordinary
    # command inputs, plus capture-angle mode 1/2 and diagnostic add/replace.
    if v["diag_flag"]&128:
        angle=v["diag_angle"] if v["diag_flag"]&32 else s16(angle+v["diag_angle"])
    if v["adj_mode"]==1: angle=v["adjustment"]
    elif v["adj_mode"]==2: angle=clip(s16(angle+v["adjustment"]))
    threshold=curve(data,0xc9d0,ect,1)
    if rpm>word(data,0xc9e4): counter=min(16,counter+1)
    elif threshold>=counter or rpm<word(data,0xc9e2): counter=0
    enabled=int(threshold<=counter)
    guess=clamp(period+clamp(trunc((period-prev)*word(data,0xc844),2048),-65536,65535),0,65535)
    phase_duration=guess*171//256 # donor 8 cylinders
    # signed 16-bit subtraction, shift and signed division, followed by unsigned
    # low-word product and subtraction. Intended operating range is checked.
    scale=trunc(s16((word(data,0xc9ca)-angle+960)*4),15)&65535
    delay0=((scale*phase_duration)>>8)&65535
    delay=max(0,delay0-word(data,0xc9f2))
    ratio=(delay*256//guess)&255 if guess else v["adj_byte"]
    events=[]
    def emit(pc,a,value): events.append((pc,a,2,value&65535))
    count=min(255,v["previous_count"]+1)
    flags=v["flags"]
    if state==3: emit(0x42c26,0x8042,prior_base)
    emit(0x42d42,0x803c,min_dwell)
    emit(0x42d4c,0x801e,word(data,0xc9b8))
    emit(0x42d5c if state==3 else 0x42d64,0x801c,dwell)
    if state!=3: emit(0x42d6e,0x8042,offset+delay)
    status=v["status"]
    if enabled or (flag and gate):
        if state==1:
            emit(0x42d8e,0x81f4,offset)
            state=2
        elif speed_latch:
            emit(0x42db0,0x81f4,offset+delay-max(dwell,min_dwell))
        if not state: state=1
        if speed_latch:
            emit(0x42dc4,0x8040,word(data,0x22f5e))
            flags|=16
            if state==3: state=2
            status=0
        else:
            if state==3: emit(0x42dea,0x8042,prior_base)
            state=3
            emit(0x42e00,0x819e,ratio)
            emit(0x42e06,0x8040,word(data,0x22f60))
    else:
        state=0
        if flag or rpm>word(data,0xc96c):
            emit(0x42e26,0x8040,word(data,0x22f5c))
            flags|=16;status=2
        else:
            emit(0x42e3c,0x8040,word(data,0x22f5a))
            flags&=~16;status=1;count=0
    emit(0x42e6e,0x8072,ref_base+phase_duration)
    for pc,a,val in zip((0x42e72,0x42e76,0x42e7a,0x42e7e),(0x8074,0x8076,0x807a,0x807c),v["group"]):
        emit(pc,a,val)
    emit(0x42e82,0x8078,word(data,0xc966))
    return dict(angle=angle,threshold=threshold,counter=counter,enabled=enabled,guess=guess,phase_duration=phase_duration,
                delay0=delay0,delay=delay,ratio=ratio,state=state,flags=flags,status=status,count=count,events=events)

def timing_check(f,v,r,events):
    ck((sw(f,0x9a10),b(f,0x9a7c),b(f,0x9a16),w(f,0x9a20),w(f,0x9a78),w(f,0x9a68),w(f,0xa1c6),
        b(f,0x9a6c),b(f,0x9d5c),b(f,0x9a22),b(f,0x9a4a)),
       (r["angle"],r["counter"],r["enabled"],r["guess"],r["phase_duration"],r["delay"],v["period"],
        r["state"],r["flags"],r["status"],r["count"]),"timing RAM")
    ck(events,r["events"],"ordered timing register writes")

def timing_trials(data):
    f=Replay(data);rows=[]
    for period,prev,angle,state,latch,ect in product((0,425,1000,2000,60000),(425,2000),(-320,0,320,720),
                 (0,1,2,3),(0,1),(0,150,255)):
        rpm=(0x6000 if period==0 else min(65535,6527000//period))
        flag=int(period==60000);gate=int(prev==425)
        for a,v in [(0x9a42,angle),(0x9a94,rpm),(0x9a3a,ect*16),(0x8082,period),(0xa1c6,prev),
                    (0x81f2,0x4321),(0x81f0,0xA123),(0x81bc,0x3456),(0x9a74,130),
                    (0x9a5e,200),(0xa1de,123),(0xa1e0,234),(0xa1a4,345),(0xa180,456),
                    (0xa9fa,40),(0x9d26,-80)]:
            signed_put(f,a,v)
        for a,v in [(0x9a7c,8 if ect==150 else 16),(0x9a6c,state),(0x9a63,latch),(0x9d47,flag),
                    (0xba62,64 if gate else 0),(0x9a4a,254),(0x9a96,1),(0x9d5c,0x42),(0x9a22,7),
                    (0xb788,0x80 if period==425 else 0xA0 if period==1000 else 0),
                    (0x9d24,1 if ect==0 else 2 if ect==255 else 0),(0x9d25,6)]:
            dec(f,a,v)
        v=timing_input(f);r=timing_reference(data,v)
        f.events.clear();f.call(0x42b76)
        timing_check(f,v,r,f.events)
        rows.append(dict(period=period,previous=prev,input_angle=angle,prior_state=state,latch=latch,
                         ect=ect,rpm=rpm,flag=flag,gate=gate,adj_mode=v["adj_mode"],diag_flag=v["diag_flag"],
                         angle=r["angle"],pid_0E=pid_value(r["angle"]),predicted_period=r["guess"],
                         phase=r["phase_duration"],delay=r["delay"],qualified=r["enabled"],
                         state=r["state"],ratio=r["ratio"],writes=" ".join(f"{pc:06X}:{a:04X}:{value:04X}" for pc,a,_,value in r["events"])))
    return rows

def phase_reference(data,rpm,prior_signal,signal,latch,frac,period,edge,origin,phase_span,mid,old_phase,old_offset,old_limit):
    # The source bit is established by 0575D8; physical crank/cam function is not measured.
    falling=(signal^1)&prior_signal
    if word(data,0xc972)<rpm<word(data,0xc970):
        if falling:
            if period: frac=min(2048,((edge-origin)&65535)*2048//period)
            if not latch:
                old_phase=trunc(frac*phase_span,2048)
                old_offset=s16(old_phase-mid)
                old_limit=clip(old_offset+s16(word(data,0xc9b2)))
                latch=1
        elif not latch:
            old_phase=mid
            old_limit=clip(s16(word(data,0xc9b2))-s16(word(data,0xc9b4)))
    return signal,latch,frac,old_phase,old_offset,old_limit

def phase_trials(data):
    f=Replay(data);rows=[]
    for rpm,prior,signal,latch,period,delta in product((5119,5120,5121,9000,15359,15360),
                  (0,1),(0,1),(0,1),(0,1000),(0,190,500,1000,3000)):
        origin=65000;edge=(origin+delta)&65535
        for a,v in [(0x9a94,rpm),(0x9a36,700),(0x8082,period),(0x81f2,edge),(0x806e,origin),
                    (0x9a50,1440),(0x9a4c,720),(0x9a34,900),(0x9a38,180),(0x9a72,800)]:
            pw(f,a,v)
        for a,v in [(0x9a70,prior),(0x9d7e,signal),(0x9a26,latch)]:dec(f,a,v)
        expected=phase_reference(data,rpm,prior,signal,latch,700,period,edge,origin,1440,720,900,180,800)
        f.call(0x59af8)
        observed=(b(f,0x9a70),b(f,0x9a26),w(f,0x9a36),sw(f,0x9a34),sw(f,0x9a38),sw(f,0x9a72))
        ck(observed,expected,"phase capture")
        rows.append(dict(rpm=rpm,prior_signal=prior,signal=signal,prior_latch=latch,period=period,delta=delta,
                         latch=observed[1],fraction=observed[2],phase=observed[3],offset=observed[4],limit=observed[5]))
    return rows

def decel_reference(data,s,base,now,ect,tps,request,trans,hard,alt,clear,slow):
    """Exact donor C954=0, 148ED=0; normal C942/C948 return targets."""
    s=dict(s)
    if s["mode"]==1 or trans: mode=1
    elif request or hard: mode=2;s["entry"]=1
    elif s["entry"] or s["recover"]: mode=3
    else: mode=0
    s["mode"]=mode
    if mode==0:
        s["latched"]=0;s["angle"]=base
    elif mode==1:
        # $98C6=0 in this trial: before the time-table threshold use the curve.
        if now<curve(data,0xc868,ect*16,4): inc=curve(data,0xc846,ect*16,2,True)
        else: inc=s16(word(data,0xc9ee if tps<data[0xc8ac] else 0xc9e6))
        s["angle"]=s16(s["angle"]+inc)
        if s["angle"]>base: s["angle"]=base;s["mode"]=0
    elif mode==2:
        if s["latched"]: s["angle"]=s["saved"];s["last"]=0
        elif alt or hard:
            s["target"]=1;s["angle"]=s["saved"]=s16(word(data,0xc94e))
        else:
            s["angle"]=max(LO,s16(base-s["retard"]))
            if s["angle"]<s16(word(data,0xc948)):
                s["target"]=1;s["angle"]=s["saved"]=s16(word(data,0xc948))
            if not s["last"]: s["last"]=now
            if s["elapsed"]>=int.from_bytes(data[0xc950:0xc954],"big"):
                s["elapsed"]=0;s["retard"]=s16(s["retard"]+word(data,0xc93e))
            else: s["elapsed"]=min(0x7fffffff,(s["elapsed"]+now-s["last"])&0xffffffff)
            s["last"]=now
            if s["angle"]<=s16(word(data,0xc940)):
                s["target"]=1
                if s16(word(data,0xc942))>s16(word(data,0xc940)) or s["angle"]<=s16(word(data,0xc942)):
                    s["latched"]=1
            if s["latched"]:
                s["target"]=s["recover"]=1
                s["angle"]=s["saved"]=s16(word(data,0xc942))
    elif clear:
        s.update(angle=base,target=0,recover=0,entry=0,elapsed=0,retard=0,last=0,mode=0)
    elif s["target"] or s["entry"]:
        s["entry"]=0
        if s["target"]:
            s["target"]=0;s["angle"]=s16(word(data,0xc942))
        s["recover"]=1;s["retard"]=max(LO,s16(base-s["angle"]));s["elapsed"]=s["last"]=0
    else:
        s["step"]=word(data,0xc944 if slow else 0xc946)
        if not s["last"]: s["last"]=now
        if s["elapsed"]>int.from_bytes(data[0xc950:0xc954],"big"):
            s["elapsed"]=0;s["retard"]=max(LO,s16(s["retard"]-s["step"]))
        else: s["elapsed"]=min(0x7fffffff,(s["elapsed"]+now-s["last"])&0xffffffff)
        s["last"]=now
        s["angle"]=max(s16(word(data,0xc948)),min(HI,s16(base-s["retard"])))
        if s["angle"]>base:
            s.update(angle=base,mode=0,elapsed=0,retard=0,recover=0,last=0)
    return s

DEC_FIELDS={"mode":(0x9a2c,1),"entry":(0xa18e,1),"recover":(0xa18f,1),"latched":(0xa198,1),
            "angle":(0x9a52,2),"saved":(0x9a6a,2),"target":(0x9a1e,1),"retard":(0xa194,2),
            "elapsed":(0x9a56,4),"last":(0xa190,4),"step":(0x9a5a,2)}

def decel_trials(data):
    f=Replay(data);rows=[]
    ck((data[0xc954],data[0x148ed]),(0,0),"deceleration configuration")
    for base,ect,slow,hardcase in product((0,320,640),(0,130,255),(0,1),(0,1,2,3)):
        state={k:0 for k in DEC_FIELDS}
        state["angle"]=base
        if hardcase==3: state.update(mode=1,angle=-160)
        for k,(a,n) in DEC_FIELDS.items(): f.put(a,state[k]&((1<<(8*n))-1),n)
        for step in range(160):
            now=100*step
            req=int(5<=step<85);hard=int(hardcase==1 and 5<=step<8);alt=int(hardcase==2 and 6<=step<8)
            clear=int(step==90 and hardcase==2);trans=int(150<=step<153)
            tps=0 if step<155 else 50
            for a,v in [(0xa1c4,base),(0x9a3a,ect*16),(0xa286,0)]:pw(f,a,v)
            for a,v in [(0x9d4c,trans),(0x9d49,req),(0xb441,128 if hard else 0),(0xa872,alt),
                        (0x9d46,clear),(0x9a5c,slow),(0x98c6,0),(0x9c9c,tps)]:dec(f,a,v)
            f.put(0x9a98,now,4)
            reg(f,"D7",state["mode"])
            state=decel_reference(data,state,base,now,ect,tps,req,trans,hard,alt,clear,slow)
            f.call(0x2693a,end=0x26ca2)
            observed={k:s16(f.read(a,n)) if n==2 else f.read(a,n) for k,(a,n) in DEC_FIELDS.items()}
            ck(observed,state,f"decel spark sequence {base},{ect},{slow},{hardcase},{step}")
            if step%5==0 or step in (4,5,6,7,8,84,85,86,90,150,151,152,153,154,155,159):
                rows.append(dict(base=base,ect=ect,slow=slow,hardcase=hardcase,step_index=step,
                                 request=req,hard=hard,alt=alt,clear=clear,trans=trans,**observed))
    return rows

class SparkBoot(AirBoot):
    def __init__(self,*args):
        from unicorn import UC_HOOK_MEM_WRITE
        self.spark_pending=None
        self.spark_events=[]
        self.spark_rows=[]
        self.spark_base_checks=0
        self.spark_timing_checks=0
        super().__init__(*args)
        self.cpu.hook_add(UC_HOOK_MEM_WRITE,self.spark_write)

    def spark_write(self,cpu,access,address,size,value,context):
        a=address&0xffffff
        if self.spark_pending is not None and 0xff8000<=a<0xff8800:
            self.spark_events.append((self.pc(),a&65535,size,value&((1<<(8*size))-1)))

    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x25a7c:
            base=base_lookup(self.data,w(self,0x9a94),w(self,0x9ca0),b(self,0x9a7d))[3]
            ck(sw(self,0x9a0a),base,"scheduled base spark")
            self.spark_base_checks+=1
        elif pc==0x42b76:
            ck(self.spark_pending,None,"timing nesting")
            self.spark_events.clear()
            v=timing_input(self)
            self.spark_pending=(v,timing_reference(self.data,v))
        elif pc==0x42e86:
            ref.require(self.spark_pending is not None,"missing timing input")
            v,r=self.spark_pending
            timing_check(self,v,r,self.spark_events)
            # Run the actual PID formatter on a separate RAM copy; never insert it in
            # the scheduled task. For the boot, the captured angle is already present.
            g=Replay(self.data)
            g.cpu.mem_write(0xff0000,bytes(self.cpu.mem_read(0xff0000,65536)))
            pid=pid_read(g,r["angle"])
            self.spark_rows.append(dict(period=v["period"],reference_event=w(self,0x9a9e),
                rpm=v["rpm"],running=v["running"],base=sw(self,0x9a0a),subtotal=sw(self,0x9a66),
                regular=sw(self,0xa1c4),retard=sw(self,0x9a1c),decel_state=b(self,0x9a2c),
                requested=v["angle"],published=r["angle"],pid_0E=pid,qualified=r["enabled"],
                predicted_period=r["guess"],delay=r["delay"],state=r["state"],
                base_checks=self.spark_base_checks,
                writes=" ".join(f"{pc:06X}:{a:04X}:{value:04X}" for pc,a,_,value in self.spark_events)))
            self.spark_pending=None
            self.spark_timing_checks+=1

def boot_trials(data):
    rows=[]
    for period,p,t,count in ((1000,128,96,30),(2000,100,80,40),(425,80,112,25)):
        f=SparkBoot(data,p,t);f.boot()
        for _ in range(18):f.advance()
        f.capture_period=period;f.capture_delta=count
        for i in range(1,19):
            f.reference_event(period,0x10+i);f.advance()
        ck(f.spark_pending,None,"boot pending")
        ck(f.spark_timing_checks,18,"boot timing coverage")
        ref.require(f.spark_base_checks>0 and f.read(0x9a96)==1,"boot scheduler coverage")
        ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,"stock ROM unchanged")
        rows.extend(f.spark_rows)
    return rows

def dwell_reference(data,rpm,voltage,extra):
    denominator=max(0,voltage-17)
    compensation=max(0,0x81b0//denominator-0x110) if denominator else 0x680
    nominal=table(data,0xda94,min(0x7800,rpm)//2)
    candidate=min(0x680,nominal+extra+compensation)
    minimum=table(data,0xc9ba,min(0x600,rpm_indices(rpm)[0]))
    return nominal,compensation,candidate,minimum

def dwell_trials(data):
    f=Replay(data);rows=[]
    for rpm,voltage in product((0,2048,12345,24576,30720,65535),range(256)):
        extra=(0,123,300,65500)[(rpm+voltage)%4]
        pw(f,0x9a94,rpm);pw(f,0x9a60,extra);pw(f,0xa1ca,rpm_indices(rpm)[0])
        dec(f,0x99c7,voltage);dec(f,0x9a7e,0)
        f.call(0x258fa,end=0x25996)
        nominal,comp,cmd,minimum=dwell_reference(data,rpm,voltage,extra)
        ck((w(f,0x9a5e),w(f,0x9a74)),(cmd,minimum),"dwell candidate")
        rows.append(dict(rpm=rpm,voltage_code=voltage,extra=extra,nominal=nominal,compensation=comp,
                         command=cmd,minimum=minimum))
    return rows

def severity_reference(data,acc,index,timer,running,ect,pressure,retard,fault):
    threshold=word(data,0xd9f0)
    if not running: return acc,max(0,index-1),0
    if timer: return acc,index,timer-1
    if ect<=data[0xd9f6] or pressure<=word(data,0xd9f4): return acc,index,0
    if retard and not fault:
        acc=min(65535,acc+retard//16) if retard<=32767 else 65535
        if acc>=threshold:
            acc=threshold if index==16 else acc-threshold
            index=min(16,index+1)
    else:
        acc=max(0,acc-word(data,0xd9f2))
        if not acc and index:
            index-=1
            acc=threshold
    return acc,index,9

def severity_trials(data):
    f=Replay(data);rows=[]
    for p,ect,fault in product((12970,12971,18000),(147,148,220),(0,1)):
        acc,index,timer=0,0,0
        for a in (0xa1aa,):pw(f,a,0)
        dec(f,0xa1a8,0);dec(f,0xa1b8,0)
        for step in range(400):
            running=int(step<390)
            retard=80 if step<180 else 0
            fault_on=int(fault and 170<=step<190)
            for a,v in [(0x9a96,running),(0xbe84,ect),(0xbb30,2 if fault_on else 0)]:dec(f,a,v)
            pw(f,0x9ca0,p);pw(f,0x9a1c,retard)
            acc,index,timer=severity_reference(data,acc,index,timer,running,ect,p,retard,fault_on)
            f.call(0x367ac,end=0x3688e)
            ck((w(f,0xa1aa),b(f,0xa1a8),b(f,0xa1b8)),(acc,index,timer),"slow knock severity")
            if step%10==0 or step in (179,180,189,190,389,390,399):
                rows.append(dict(p=p,ect=ect,fault=fault,step=step,running=running,retard=retard,
                                 fault_on=fault_on,acc=acc,index=index,timer=timer))
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"spark_{name}.csv":ref.table(fn(data)) for name,fn in (
        ("pid",pid_trials),("indices",indices_trials),("base",base_trials),
        ("knock",knock_trials),("severity",severity_trials),("limits",limit_trials),("timing",timing_trials),
        ("phase",phase_trials),("decel",decel_trials),("dwell",dwell_trials),("boot",boot_trials))}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    reports=run(a.image.read_bytes())
    if a.emit:a.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if a.emit:(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)

if __name__=="__main__": main()
