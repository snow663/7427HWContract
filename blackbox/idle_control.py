"""OS 16263425 offline idle target, air-demand, IAC stepper and spark replay."""
import argparse, hashlib
from itertools import product
from pathlib import Path
import reference as ref
from actuator_path import Replay, word, table
from spark_control import curve, trunc, clip
from airflow import s16
from transient_fuel import w,b,pw,dec,reg,ck,clamp

def words(f, pairs):
    for a,v in pairs: pw(f,a,v&65535)
def bytes_(f,pairs):
    for a,v in pairs: dec(f,a,v)
def longs(f,pairs):
    for a,v in pairs: f.put(a,v,4)
def l(f,a): return f.read(a,4)
def axis(t): return min(4608,16*t if t<=176 else 32*t-2816)
def frame(f): reg(f,"A6",0xffdf00)

def base_reference(data,ect,start,iat,vss,tps,gear,flags,now,age,state,deadline,hold_end,prior,cold,hold,offsets,decays):
    if state<2 and flags:
        if word(data,0xc2bc):
            state,deadline=2,now+word(data,0xc2bc)
        else: state,hold_end=3,now+word(data,0xc2be)
    elif state==2:
        if not flags: state=0
        elif now>=deadline: state,hold_end=3,now+word(data,0xc2be)
    elif state==3:
        if flags: hold_end=now+word(data,0xc2be)
        elif now>=hold_end: state=1
    active=int(state>=2)
    cold=int(ect<=data[0xc266] if cold else ect<data[0xc265] and iat<data[0xc264])
    extra=table(data,0xc268 if gear else 0xc28e,axis(ect)) if cold else 0
    base=table(data,0xc1cc+0x4c*gear+0x26*active,axis(ect))
    if state==1:
        d=word(data,0xc2c0)
        if prior>base: out=max(base,prior-d)
        else: out=min(base,prior+d)
        if out==base: state=0
        base=out
    hold=int(age<=word(data,0xc340) or (hold and vss<=word(data,0xc342) and tps<=data[0xc344]))
    a,c=offsets; t1,t2=decays
    if age==0:
        a,c=table(data,0xc2d2,axis(start)),table(data,0xc2f8,axis(start))
        t1=t2=now
    elif a or c:
        if not hold: a=c=0
        else:
            if age>word(data,0xc346) and now>=t1: a,t1=max(0,a-26),now+word(data,0xc34a)
            if age>word(data,0xc348) and now>=t2: c,t2=max(0,c-26),now+word(data,0xc34c)
    return (state,deadline,hold_end,active,cold,extra,base,hold,a,c,t1,t2)

def base_trials(data):
    f=Replay(data); rows=[]
    for initial_ect,gear,prior_cold in product((0,32,120,175,176,177,200,255),(0,1),(0,1)):
        state=0; deadline=hold_end=0; prior=4096; cold=prior_cold; hold=0; offsets=(0,0); decays=(0,0)
        t_on=word(data,0xc2bc); t_off=word(data,0xc2be)
        for step,(now,age,flags,vss,tps) in enumerate(((0,0,0,0,0),(1,1,1,0,0),(t_on+2,100,1,0,0),
            (t_on+t_off+3,200,0,0,0),(t_on+t_off+4,1000,0,0,0),
            (t_on+t_off+2000,5000,0,9000,255),(t_on+t_off+3000,9000,0,9000,255))):
            ect=initial_ect if step<3 else (initial_ect+80)%256
            iat=ect//2; start=255-initial_ect
            bytes_(f,((0xbe84,ect),(0x9c97,start),(0x9c92,iat),(0x9c9c,tps),(0xa28d,gear),(0x9bc8,flags),(0x9bca,0),(0xa294,state),(0xa2ac,cold),(0xa28e,hold)))
            words(f,((0x9a8e,vss),(0xa2a2,prior),(0xa2ca,offsets[0]),(0xa2cc,offsets[1])))
            longs(f,((0x9d6c,now),(0x9a98,age),(0xa2d4,deadline),(0xa2d0,hold_end),(0xa2fe,decays[0]),(0xa302,decays[1])))
            expected=base_reference(data,ect,start,iat,vss,tps,gear,flags,now,age,state,deadline,hold_end,prior,cold,hold,offsets,decays)
            f.call(0x2a806,end=0x2ab44)
            actual=(b(f,0xa294),l(f,0xa2d4),l(f,0xa2d0),b(f,0xa296),b(f,0xa2ac),w(f,0xa2aa),w(f,0xa2a2),b(f,0xa28e),w(f,0xa2ca),w(f,0xa2cc),l(f,0xa2fe),l(f,0xa302))
            ck(actual,expected,f"base ect={ect} gear={gear} step={step}")
            ck((w(f,0xa2a4),w(f,0xa2a6),w(f,0xa2a8)),(axis(ect),axis(start),min(1536,vss//5)),"indices")
            state,deadline,hold_end,active,cold,extra,prior,hold,a,c,t1,t2=actual
            offsets=(a,c);decays=(t1,t2)
            rows.append(dict(initial_ect=initial_ect,ect=ect,start=start,iat=iat,gear=gear,initial_cold=prior_cold,step=step,now=now,age=age,flags=flags,vss=vss,tps=tps,state=state,active=active,cold=cold,extra=extra,base=prior,hold=hold,start_A=a,start_B=c,deadline=deadline,hold_end=hold_end,decay_A=t1,decay_B=t2))
    return rows

def target_trials(data):
    f=Replay(data); rows=[]
    for gear,base,speed,mode,override,plus,cap in product((0,1),(0,3000,5000,60000),(0,3000,6000,65535),(0,1,2),(0,1),(0,1),(0,1)):
        ca,cc=300,700
        be,c0=(0,0) if mode==0 else (300,0) if mode==1 else (300,500)
        running=int(speed>0); old=1200; prev=-1000; floors=(0,0,0) if not cap else (1,1,1)
        words(f,((0xa2c2,be if gear else 11),(0xa2c4,be if not gear else 12),(0xa2c6,c0 if gear else 13),(0xa2c8,c0 if not gear else 14),(0xa2ba,1000),(0xa2bc,1000),(0xa2a4,axis(130)),(0xa280,old),(0xa286,prev),(0xa2ca,ca),(0xa2cc,cc),(0xa2a2,base),(0xa284,250),(0xa28a,100),(0xa2a0,7000),(0x9d8c,600),(0x9a94,speed)))
        bytes_(f,((0xa28d,gear),(0x9a96,running),(0xa28c,floors[0]),(0xa293,floors[1]),(0xa292,floors[2]),(0x9d8a,override),(0x9d8b,plus),(0xb788,cap*4)))
        f.call(0x4cf9c)
        denom=1000 if c0 else table(data,0xc3ba if gear else 0xc3e0,axis(130))
        ratio=min(2048,(c0 or be)*2048//denom) if denom else 0
        start=ca if gear else cc
        target=7000 if override else clamp(((base+start+250+100)&65535)+(600 if plus else -600),0,65535)
        target=min(target,word(data,0xefa6 if cap else 0xc2ba))
        error=clamp(speed-target,-10240,10240)
        forced=max((word(data,a) if v else 0) for a,v in zip((0xc326,0xc324,0xc322),floors))
        frac=word(data,0xc320); delta=(abs(prev)-old)*frac
        filtered=word(data,0xba1a) if not running else forced or (old+(-1 if delta<0 else 1)*((abs(delta)+128)//256))
        bias=min(word(data,0xc328),(filtered*word(data,0xc31e)//2048)&65535)
        ck((w(f,0xa2be),w(f,0xa2c0),b(f,0xa290),b(f,0xa291),w(f,0xa282),w(f,0xa2ce),w(f,0xa27e),s16(w(f,0xa286)),w(f,0xa280),w(f,0xa2b8)),
           (be,c0,int(bool(be and not c0)),int(bool(c0)),ratio,start,target,error,filtered,bias),"target aggregation")
        rows.append(dict(gear=gear,base=base,speed=speed,mode=mode,override=override,plus=plus,cap=cap,be=be,c0=c0,ratio=ratio,start=start,target=target,error=error,filtered=filtered,bias=bias))
    return rows

def gate_trials(data):
    f=Replay(data); rows=[]
    for tps,vss,enabled,now,error,age,inhibit,was_high,ect in product((data[0xbbcc]-1,data[0xbbcc]),(word(data,0xbbce)-1,word(data,0xbbce)),(0,1),(99,100),(-1000,0,1000),(0,100),(0,1),(0,1),(data[0xbd06]-1,data[0xbd06])):
        bytes_(f,((0x9c9c,tps),(0x98de,enabled),(0x98c6,was_high),(0xbe84,ect),(0x98eb,0)))
        for a in (0x98f0,0x98c2,0x98d6,0x98ed,0x9cf0,0x9cef): dec(f,a,0)
        if inhibit: dec(f,0x98d6,1)
        words(f,((0x9a8e,vss),(0xa286,error),(0x9fa2,50),(0x9fa4,80),(0xa284,250)))
        longs(f,((0x9d6c,now),(0x995c,100),(0x9a98,age)))
        f.call(0x2dedc,end=0x2df3e)
        closed=int(tps<data[0xbbcc]); slow=int(vss<word(data,0xbbce)); both=closed&slow
        delayed=int(both and enabled and now>=100)
        deadline=100 if both and enabled else now+word(data,0xbbd0)
        seen=int(was_high or error>=0)
        ck((b(f,0x98ec),b(f,0x98ef),b(f,0x98c9),b(f,0x98d4),l(f,0x995c),b(f,0x98c6)),(closed,slow,both,delayed,deadline,seen),"closed throttle gate")
        f.call(0x2e1b2,end=0x2e258)
        alternate=error<=0 and seen and ect>=data[0xbd06]
        gate=50 if error>0 else 0 if alternate else 80
        admit=int(age>=gate and not inhibit and (delayed if error>0 else both or (abs(error)>250 and data[0x148ed]==0)))
        ck((w(f,0x994a),b(f,0x98d7),b(f,0x98eb)),(abs(error),admit,int(alternate and age<80)),"feedback gate")
        rows.append(dict(tps=tps,vss=vss,enabled=enabled,now=now,error=error,age=age,inhibit=inhibit,was_high=was_high,ect=ect,closed=closed,slow=slow,combined=both,delayed=delayed,seen=seen,deadline=deadline,admit=admit,alternate=int(alternate)))
    return rows

def air_trials(data):
    f=Replay(data); rows=[]
    for base,corr,gain,run,ect,override,direction,learn in product((0,2000,16000,32767),(-4000,0,4000),(512,2048,4096),(0,1),(data[0xba30]-1,data[0xba30]),(0,1,2),(0,1),(0,1)):
        terms=(base,corr,1000,250,-500,100,200,300)
        words(f,zip((0x994c,0x9952,0x9916,0x991e,0x98c0,0x98dc,0x9958,0x9922),terms))
        subtotal=clamp(sum(terms),0,32767)
        f.call(0x2e2c2,end=0x2e31e);ck(w(f,0x9926),subtotal,"air sum")
        words(f,((0x98fe,gain),(0x9902,corr),(0x9932,1024),(0x9900,600),(0x9908,1024),(0x9954,300),(0xbe6c,3500),(0x9fa0,153),(0xab14,5000),(0x98f4,20),(0xa410,500),(0x9914,0),(0x9912,0 if learn else 1),(0x991c,0)))
        bytes_(f,((0x98cc,1),(0x98d7,1),(0x9a96,run),(0xbe84,ect),(0x98f1,int(override==1)),(0xab12,int(override==2)),(0x98f2,direction)))
        reg(f,"D6",4096)
        f.call(0x2e576,end=0x2e710)
        scaled=min(32767,(gain*subtotal//2048)&65535);corr_scaled=trunc(corr*1024,2048);other=300
        total=clamp(scaled+corr_scaled+300+other,0,32767)
        demand=3500 if not run and ect<data[0xba30] else total
        pos=table(data,0xba46,min(4096,demand//8))
        position=153 if override==1 else table(data,0xba46,5000//8) if override==2 else clamp(pos+(20 if direction else -20),0,400)
        reduced=max(0,total-min(32767,500*word(data,0xc170)//512))
        difference=max(0,table(data,0xba46,total//8)-table(data,0xba46,reduced//8))
        ck((b(f,0x9f92),w(f,0x9928),s16(w(f,0x9930)),w(f,0x9910),w(f,0x992e),w(f,0x98ca),w(f,0xbe78),b(f,0x98c7),w(f,0x9f94)),
           (learn,scaled,corr_scaled,other,total,demand,position,int(demand==0),difference),"air to IAC")
        rows.append(dict(base=base,correction=corr,gain=gain,running=run,ect=ect,override=override,direction=direction,learn=learn,subtotal=subtotal,scaled=scaled,correction_scaled=corr_scaled,total=total,demand=demand,position=position,difference=difference))
    return rows

def spark_trials(data):
    f=Replay(data); rows=[]
    for error,mapindex,vss,other,enabled in product((-10240,-1280,-1279,-257,-256,-255,-1,0,1,255,256,257,1279,1280,10240),(0,1024,4608),(0,100,7680,9000),(0,1536,2000,2560,3000),(0,1)):
        words(f,((0xa286,error),(0xa1b2,mapindex),(0x9a8e,vss),(0x9a8c,other),(0x9a54,0)))
        dec(f,0x9a6d,enabled); frame(f);reg(f,"D7",320)
        f.call(0x26206,end=0x26388)
        e=clamp(error,-1280,1280)
        addr,index=(0xd8f6,(e+1280)*128//51) if e<-256 else (0xd90c,(e+256)*256//51) if e<256 else (0xd922,(e-256)*128//51)
        raw=curve(data,addr,index,signed=True) if enabled else 0
        m=table(data,0xc8d6 if raw<0 else 0xc8b0,mapindex)
        v=table(data,0xc8fc,min(3840,vss//2)) if raw<0 else 2048
        extra=curve(data,0xd8d4,clamp(4*(other-1536),0,4096),signed=True) if enabled else 0
        limit=word(data,0xc8ae)
        final=clamp(clip(clip(trunc(trunc(raw*m,2048)*v,2048))+extra),-limit,limit) if enabled else 0
        ck((s16(w(f,0xa1a2)),s16(w(f,0x9a54)),s16(w(f,0x9a1a)),s16(f.cpu.reg_read(f.reg.UC_M68K_REG_D7)&65535)),(raw,extra,final,320+final),"idle spark")
        rows.append(dict(error=error,mapindex=mapindex,vss=vss,other=other,enabled=enabled,raw=raw,map_gain=m,vss_gain=v,extra=extra,final=final,subtotal=320+final))
    return rows

def step_trials(data):
    f=Replay(data);rows=[]
    # Real periodic interrupt body; only the normal motion and inhibit paths.
    # No simulated motor voltage or assumption about absolute pintle location.
    for initial,target,phase,inhibit in product((0,1,50,399,400),(0,1,50,399,400),range(4),(0,1)):
        position=initial; p=phase; open_lock=close_lock=0; last_open=last_close=0
        words(f,((0xbe7a,initial),(0xbe78,target),(0x9d00,0),(0x9d02,0)))
        bytes_(f,((0x9cef,inhibit),(0x9cf0,0),(0x9cf2,0),(0x9cec,phase),(0x9cfe,0),(0x9cff,0),(0x9d5e,0xa3)))
        for tick,now in enumerate((65000,65001,65535,0,100,1040,1041,1042,2083)):
            # Reverse direction midstream to exercise the independent direction lock.
            want=target if tick<3 else initial
            pw(f,0xbe78,want);pw(f,0x81e2,now)
            before=position
            if not inhibit:
                if want>position:
                    if close_lock: close_lock=int(((now-last_close)&65535)<0x40d)
                    if not close_lock:
                        position+=1;p=(p+1)&3;last_open=now;open_lock=1
                elif want<position:
                    if open_lock: open_lock=int(((now-last_open)&65535)<0x40d)
                    if not open_lock:
                        position-=1;p=(p-1)&3;last_close=now;close_lock=1
            expected_port=0xa3|((data[0x23bcc+p]<<2)&12)
            f.call(0x500f2)
            ck((w(f,0xbe7a),b(f,0x9cec),b(f,0x9cfe),b(f,0x9cff),w(f,0x9d00),w(f,0x9d02),b(f,0x9d5e),b(f,0xc002)),(position,p,open_lock,close_lock,last_open,last_close,expected_port,expected_port),"stepper output")
            rows.append(dict(initial=initial,initial_target=target,initial_phase=phase,inhibit=inhibit,tick=tick,timer=now,target=want,before=before,position=position,phase=p,open_lock=open_lock,close_lock=close_lock,port_C002=expected_port))
    return rows

def spark_gate_trials(data):
    f=Replay(data);rows=[]
    age_limit=int.from_bytes(data[0xc9ea:0xc9ee],"big")
    vlim=word(data,0xc9e8);limit=word(data,0xc9b6)
    for prior,forced,age,vss,tps,ect,error,air in product((0,1),(0,4,6),(age_limit-1,age_limit),(vlim-1,vlim),(0,data[0xc9f0],data[0xc9f1]),(data[0xc939],data[0xc939]+1,data[0xc938]-1,data[0xc938]),(-1,1),(limit,limit+1)):
        bytes_(f,((0x9a6d,prior),(0xb786,forced),(0x9c9c,tps),(0xbe84,ect)))
        longs(f,((0x9a98,age),));words(f,((0x9a8e,vss),(0xa286,error),(0x98d2,air)))
        expect=int(bool(forced&2)) if forced&4 else int(age>=age_limit and vss<vlim and tps<data[0xc9f0 if prior else 0xc9f1] and data[0xc939]<ect<data[0xc938] and (error<=0 or air<=limit))
        f.call(0x26186,end=0x26206)
        ck(b(f,0x9a6d),expect,"idle spark admission")
        rows.append(dict(prior=prior,forced=forced,age=age,vss=vss,tps=tps,ect=ect,error=error,air=air,admit=expect))
    return rows

def rate_trials(data):
    f=Replay(data);rows=[]
    for inhibit,run,ign,flag1,flag2,speed,due,prior in product((0,1),(0,1),(0,1),(0,1),(0,1),(word(data,0xba2e),word(data,0xba2e)+1),(0,1),(0,100,200)):
        bytes_(f,((0x9cef,inhibit),(0x9a96,run),(0x9d51,ign),(0x98e2,flag1),(0x98e1,flag2)))
        words(f,((0x9a94,speed),(0x98ce,prior),(0xfa22,0x1234)))
        bytes_(f,((0xfa24,0xa5),(0xfa25,0x12)))
        longs(f,((0x9d6c,100),(0x9964,100 if due else 101)))
        raw=0 if inhibit else word(data,0xba24 if (run and flag1 and flag2) or (not run and ign) else 0xba28 if run and flag1 else 0xba2a if run else 0xba26)
        rate=min(raw,200) if speed>word(data,0xba2e) else raw
        rate=0 if rate<43 else rate
        change=bool(rate!=prior and due)
        period=min(255,(clamp(0x14c00//rate,8,2048)+4)//8) if change and rate else 0x12
        ctrl=word(data,0x2328e if rate else 0x2328c) if change else 0x1234
        high=0xa4 if change and rate else 0xa5
        deadline=100+word(data,0xba2c) if change else (100 if due else 101)
        f.call(0x2e730,end=0x2e804)
        ck((w(f,0x98ce),w(f,0xfa22),b(f,0xfa24),b(f,0xfa25),l(f,0x9964)),(rate if change else prior,ctrl,high,period,deadline),"IAC interrupt rate")
        rows.append(dict(inhibit=inhibit,running=run,ignition=ign,flag1=flag1,flag2=flag2,speed=speed,due=due,prior=prior,requested=rate,changed=int(change),rate=rate if change else prior,control=ctrl,period=period,deadline=deadline))
    return rows

def feedback_trials(data):
    f=Replay(data);rows=[]
    for error,gear,saturation,override in product((-10240,-2049,-2048,-1025,-1024,-257,-256,-255,-1,0,1,255,256,257,1024,1025,2048,10240),(0,1),(0,1),(0,1)):
        bytes_(f,((0x98cc,gear),(0x9a0e,override)))
        words(f,((0x992e,32767 if saturation else 1000),(0xa286,error),(0x994a,abs(error))))
        err=abs(error);index=min(2560,err//2+1280 if err>1024 else err+768 if err>256 else err*4)
        addr=(0xbcf0 if gear else 0xbcc4) if error>0 else (0xbcda if gear else 0xbcae)
        value=0 if saturation and error<=0 else word(data,0xbcaa if gear else 0xbcac) if override else table(data,addr,index)
        f.call(0x473be,end=0x47456)
        ck(w(f,0x991c),value,"IAC feedback increment")
        rows.append(dict(error=error,gear=gear,saturation=saturation,override=override,index=index,increment=value))
    return rows

def proportional_trials(data):
    f=Replay(data);rows=[]
    for error,selector,load,admit,seen,age,prior,vss in product((-10240,-1025,-257,-256,-1,0,1,256,257,1025,10240),(0,1),(0,1),(0,1),(0,1),(0,81),(0,1),(0,65535)):
        words(f,((0xa286,error),(0x994a,abs(error)),(0x9a8e,vss),(0x9fa4,80)))
        bytes_(f,((0x98cc,selector),(0x98c3,load),(0x98d7,admit),(0x98c6,seen),(0x98e9,prior)))
        longs(f,((0x9a98,age),))
        hysteresis=int(error>0 and vss>word(data,0xbd68 if prior else 0xbd66))
        effective=min(abs(error),word(data,0xbd6a)) if hysteresis else abs(error)
        index=min(2560,effective//2+1280 if effective>1024 else effective+768 if effective>256 else effective*4)
        if not selector: addr=0xbd82 if error>0 else 0xbd6c
        elif error>0: addr=0xbdda if admit else 0xbdae
        elif admit: addr=0xbdf0 if load else 0xbdc4
        else: addr=0xbd98
        # Literal table offsets decoded from $056A94 through $056B04.
        mag=table(data,addr,index) if seen or age>80 else 0
        correction=-mag if error>0 else mag
        f.call(0x56a04)
        ck((b(f,0x98e9),w(f,0x9936),w(f,0x9938),s16(w(f,0x994c))),(hysteresis,effective,mag,correction),"proportional idle air")
        rows.append(dict(error=error,selector=selector,load=load,admit=admit,seen=seen,age=age,prior=prior,vss=vss,hysteresis=hysteresis,effective=effective,index=index,table=f"{addr:04X}",magnitude=mag,correction=correction))
    return rows

def integral_trials(data):
    f=Replay(data); rows=[]
    for error,inc,old,selector,load,ect,zero_air,learned in product((-1000,1000),(1,40,100),(-60,0,60),(0,1),(0,1),(0,255),(0,1),(500,2000)):
        words(f,((0xa286,error),(0x994a,abs(error)),(0x991c,inc),(0x9952,old),(0x9916,learned),(0x9918,learned),(0x9924,3000),(0x9922,0),(0x9908,0),(0x990e,200),(0x9912,200),(0x9914,200)))
        bytes_(f,((0x98cc,selector),(0x98c3,load),(0xbe84,ect),(0x98c7,zero_air),(0x98eb,0),(0x98e4,0),(0x98e3,0)))
        underspeed_block=int(error<=0 and ect>data[0xc03e] and learned>word(data,0xc042 if load else 0xc040))
        overspeed_block=int(error>0 and abs(error)>word(data,0xc046) and zero_air)
        new_old=old; new_learned=learned
        if not (underspeed_block or overspeed_block):
            if error<=0:
                if old<0: new_old=min(0,old+inc)
                else: new_learned=min(32767,learned+inc)
            else:
                if old>0: new_old=max(0,old-inc)
                else: new_learned=max(0,learned-inc)
        f.call(0x45c26)
        ck((b(f,0x9ced),b(f,0x9cee),b(f,0x98e3),s16(w(f,0x9952)),w(f,0x9918)),(underspeed_block,overspeed_block,int(bool(underspeed_block or overspeed_block)),new_old,new_learned),"integral idle adjustment")
        rows.append(dict(error=error,increment=inc,old_offset=old,selector=selector,load=load,ect=ect,zero_air=zero_air,learned=learned,underspeed_block=underspeed_block,overspeed_block=overspeed_block,new_offset=new_old,new_learned=new_learned))
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_{name}.csv":ref.table(fn(data)) for name,fn in (
       ("base",base_trials),("target",target_trials),("gate",gate_trials),("air",air_trials),("spark",spark_trials),("step",step_trials),("spark_gate",spark_gate_trials),("rate",rate_trials),("feedback",feedback_trials),("proportional",proportional_trials),("integral",integral_trials))}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args();reports=run(a.image.read_bytes())
    if a.emit:a.emit.mkdir(parents=True,exist_ok=True)
    for name,content in reports.items():
        if a.emit:(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__": main()
