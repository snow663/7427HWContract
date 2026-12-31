"""Black Box 16263425 IAC homing/parking and learned-air mode transfer replay."""
import hashlib, argparse
from pathlib import Path
from itertools import product
import reference as ref
from actuator_path import Replay, word, table
from airflow import s16
from transient_fuel import w,b,pw,dec,ck,clamp
from idle_control import words, bytes_, longs, l, axis

def u15(v): return clamp(v,0,32767)
def s15(v): return clamp(v,-32768,32767)
def sat_word_sum(a,b): return min(32767,(a+b)&65535)

def pressure_trials(data):
    f=Replay(data);rows=[]
    for baro,selector,ect,iat in product((0,0x2fff,0x3000,0x3001,0x39ff,0x4000,0x53ff,0x5400,0x5401,65535),(0,1),(0,176,177,255),(0,1,191,192,193,255)):
        words(f,((0xbe86,baro),))
        bytes_(f,((0x98cc,selector),(0xbe84,ect),(0x9c92,iat),(0x9cab,100)))
        f.call(0x5df50);f.call(0x60850);f.call(0x64d14)
        bi=clamp(baro//4-3072,0,2304); ti=min(3072,iat*16)
        gains=[table(data,a,bi) for a in (0xba68,0xba7c,0xba90,0xbaa4 if selector else 0xbab8)]
        learned=[table(data,a,ti) for a in (0xbd28,0xbd42)]
        parkair=table(data,0xba32,bi); park=table(data,0xba46,min(4096,parkair//8))
        expected=(bi,axis(ect),ti,*gains,*learned,parkair,park)
        actual=tuple(w(f,a) for a in (0x9906,0x992a,0x9940,0x98fe,0x9902,0x9904,0x9900,0x9fb6,0x9fb8,0xbe6c,0x9fc6))
        ck(actual,expected,"barometric park and idle gains")
        rows.append(dict(baro=baro,selector=selector,ect=ect,iat=iat,baro_index=bi,ect_index=axis(ect),iat_index=ti,air_gain=gains[0],aux_gain=gains[1],gain_9904=gains[2],gain_9900=gains[3],offset_A=learned[0],offset_B=learned[1],park_air=parkair,park_steps=park))
    return rows

def fresh_trials(data):
    f=Replay(data);rows=[]
    for cold,offset_a,offset_b,old,requested,phase in product((0,1),(0,500,32767),(0,800,32767),(0,310),(229,400),(0,3)):
        words(f,((0x9fb6,offset_a),(0x9fb8,offset_b),(0xbe7a,old)))
        bytes_(f,((0x9d53,cold),(0x9cec,phase),(0x9d5e,0xaf),(0x9f9e,1),(0x9f9d,1)))
        f.call(0x61a7a)
        a,b0=word(data,0xbace),word(data,0xbacc)
        ca,cb=sat_word_sum(a,offset_a),sat_word_sum(b0,offset_b)
        ck(tuple(w(f,x) for x in (0xbe68,0xbe6a,0xbe60,0xbe66,0x9fa6,0x9fa8,0x98c4,0x991a)),(a,b0,a,b0,ca,cb,ca,cb),"learned default initialization")
        ck((b(f,0x9f9e),b(f,0x9f9d)),(0,0),"clear learned mode admission")
        f.call(0x64c10,requested)
        pos=requested if cold else old
        ck((w(f,0xbe7a),b(f,0x9cec),b(f,0x9d5e),b(f,0xc002)),(pos,0,0xa3,0xa3),"position initialization")
        rows.append(dict(cold=cold,offset_A=offset_a,offset_B=offset_b,old=old,requested=requested,old_phase=phase,base_A=a,base_B=b0,load_A=ca,load_B=cb,position=pos,phase=0,latch=0xa3))
    return rows

def startup_trials(data):
    f=Replay(data);rows=[]
    for fresh,park,old,phase,flag_a,flag_b,base,now in product((0,1),(0,229,310),(0,200),(0,3),(0,1),(0,1),(1000,32600),(0,1000)):
        words(f,((0x9fc6,park),(0xbe7a,old),(0xbe68,base),(0xbe6a,base),(0xbe60,900),(0xbe66,800)))
        bytes_(f,((0x9d53,fresh),(0x9cec,phase),(0x9d5e,0xaf),(0xbe63,flag_a),(0xbe64,flag_b),(0x9f9d,1),(0x9f9e,1),(0xfa24,0xa5),(0xfa25,0x12)))
        longs(f,((0x9d6c,now),))
        # Execute the retained-initialization helper only on this selected branch.
        if not fresh:
            f.call(0x613ee)
            a=sat_word_sum(base,word(data,0xbfd6)) if flag_a else base
            bb=sat_word_sum(base,word(data,0xbfd8)) if flag_b else base
            ck((w(f,0xbe68),w(f,0xbe6a),w(f,0xbe60),w(f,0xbe66),b(f,0xbe63),b(f,0xbe64),b(f,0x9f9d),b(f,0x9f9e)),
               (a,bb,a if data[0xba20] else 900,bb if data[0xba20] else 800,0,0,0,0),"retained air init")
        else:a=bb=base
        f.call(0x667d6,end=0x6683e)
        rate=word(data,0xba24);period=min(255,(clamp(84992//rate,8,2048)+4)//8)
        pos=park if fresh else old
        ck((w(f,0xbe78),w(f,0xbe7a),b(f,0x9cec),b(f,0xc002),w(f,0x98ce),b(f,0xfa24),b(f,0xfa25),w(f,0xfa22),l(f,0x9964)),
           (park,pos,0,0xa3,rate,0xa4,period,word(data,0x2328e),now+word(data,0xba2c)),"startup position and IRQ")
        rows.append(dict(fresh=fresh,park=park,old=old,old_phase=phase,flag_A=flag_a,flag_B=flag_b,base=base,now=now,min_A=a,min_B=bb,position=pos,target=park,phase=0,rate=rate,period=period,deadline=now+word(data,0xba2c)))
    return rows

# All state variables deliberately mapped to the real RAM locations.
HOMEREGS=(("state",0x9f93,1),("target",0xbe78,2),("position",0xbe7a,2),
          ("phase",0x9cec,1),("homing",0x9cf0,1),("div",0x9cf1,1),
          ("fault",0x98e3,1),("park",0x9fc6,2),("park_air",0xbe6c,2),
          ("hold_until",0x9fe6,4),("open_lock",0x9cfe,1),("close_lock",0x9cff,1),
          ("open_time",0x9d00,2),("close_time",0x9d02,2),("inhibit",0x9cef,1),
          ("saved",0x9d1a,2),("adjust",0x9cf2,1),("adjust_by",0x9cf4,2))
def setregs(f,regs,s):
    for name,a,n in regs: f.put(a,s[name]&((1<<(8*n))-1),n)
def getregs(f,regs): return {name:f.read(a,n) for name,a,n in regs}

def shutdown_reference(data,s,now,rpm,baro_axis):
    state=s["state"]
    if state==1:
        if s["fault"]:
            s["position"]=word(data,0xde9c);s["fault"]=0
        s["homing"]=1;s["state"]=2;s["target"]=0
    elif state==2:
        if rpm or s["homing"]: s["target"]=0
        else: s["state"]=3;s["target"]=150
    elif state==3:
        s["target"]=150
        if s["position"]==150:
            s["state"]=4;s["hold_until"]=now+16*data[0xba31]
    elif state==4:
        if now<s["hold_until"]:s["target"]=150
        else:
            s["state"]=5
            s["park_air"]=table(data,0xba32,baro_axis)
            s["park"]=table(data,0xba46,min(4096,s["park_air"]//8))
    elif state==5:
        s["target"]=s["park"]
        if s["position"]==s["park"]:
            if not s["phase"]:s["state"]=6
            elif max(0,word(data,0xba66)-s["park"])>=3:s["park"]=(s["park"]+4-s["phase"])&65535
            else:s["park"]=max(0,s["park"]-s["phase"])

def motor_reference(s,timer):
    if s["inhibit"]:s["saved"]=s["position"];return
    if s["homing"]:
        s["div"]=(s["div"]+1)&3
        if s["div"]:
            if s["open_lock"]:s["open_lock"]=int(((timer-s["open_time"])&65535)<1037)
            if not s["open_lock"]:
                s["position"]=max(0,s["position"]-1);s["phase"]=(s["phase"]-1)&3
                s["close_time"]=timer;s["close_lock"]=1
            if s["position"]==0:s["homing"]=0
        return
    if s["adjust"]:
        s["position"]=clamp(s["position"]+s16(s["adjust_by"]),0,400);s["adjust"]=0
    if s["target"]>s["position"]:
        if s["close_lock"]:s["close_lock"]=int(((timer-s["close_time"])&65535)<1037)
        if not s["close_lock"]:
            s["position"]+=1;s["phase"]=(s["phase"]+1)&3
            s["open_time"]=timer;s["open_lock"]=1
    elif s["target"]<s["position"]:
        if s["open_lock"]:s["open_lock"]=int(((timer-s["open_time"])&65535)<1037)
        if not s["open_lock"]:
            s["position"]=max(0,s["position"]-1);s["phase"]=(s["phase"]-1)&3
            s["close_time"]=timer;s["close_lock"]=1

def home_trials(data):
    f=Replay(data);rows=[]
    for initial,phase,fault,baro_axis in product((0,32,173,400),(0,1,3),(0,1),(0,2304)):
        s={n:0 for n,a,k in HOMEREGS}
        s.update(state=1,target=initial,position=initial,phase=phase,fault=fault,park=0,open_lock=1,open_time=65500,close_time=65400)
        setregs(f,HOMEREGS,s)
        words(f,((0x9906,baro_axis),(0x9fb6,0),(0x9fb8,0)))
        dec(f,0x9d5e,0xa3)
        for tick in range(2000):
            now=tick*4;timer=(65500+tick*600)&65535;rpm=500 if tick<8 else 0
            # Deliberately keep scheduler time and capture-register counts separate.
            longs(f,((0x9d6c,now),));words(f,((0x81e2,timer),(0x9a94,rpm)))
            prev=s["state"]; old_phase=s["phase"];old_pos=s["position"]
            shutdown_reference(data,s,now,rpm,baro_axis)
            f.call(0x58ce4)
            ck(getregs(f,HOMEREGS),s,f"shutdown initial={initial} phase={phase} fault={fault} tick={tick}")
            motor_reference(s,timer);f.call(0x500f2)
            ck(getregs(f,HOMEREGS),s,"homing interrupt")
            ck(b(f,0xc002),0xa3|((data[0x23bcc+s["phase"]]<<2)&12),"homing latch")
            if tick==0 or tick%32==0 or prev!=s["state"] or (old_pos>0 and s["position"]==0) or s["state"]==6:
                rows.append(dict(initial=initial,initial_phase=phase,fault_seed=fault,baro_axis=baro_axis,tick=tick,now=now,timer=timer,rpm=rpm,previous_state=prev,**s,latch=b(f,0xc002)))
            if s["state"]==6:break
        else:raise ValueError("shutdown did not finish")
        ck((s["phase"],s["position"],s["target"]),(0,s["park"],s["park"]),"phase-aligned park")
    return rows

def home_edge_trials(data):
    f=Replay(data);rows=[]
    for state,park,phase,at_target,inhibit in product((0,5,6),(0,1,307,308,309,310,400),range(4),(0,1),(0,1)):
        s={n:0 for n,a,k in HOMEREGS};s.update(state=state,position=park if at_target else max(0,park-1),park=park,phase=phase,target=park,inhibit=inhibit)
        setregs(f,HOMEREGS,s);dec(f,0x9d5e,0xa3);longs(f,((0x9d6c,1000),));words(f,((0x81e2,5000),))
        shutdown_reference(data,s,1000,0,0);f.call(0x58ce4)
        ck(getregs(f,HOMEREGS),s,"park phase edge")
        motor_reference(s,5000);f.call(0x500f2)
        ck(getregs(f,HOMEREGS),s,"inhibited or ordinary phase edge")
        rows.append(dict(initial_state=state,initial_park=park,initial_phase=phase,at_target=at_target,**s))
    return rows

def adjust_trials(data):
    f=Replay(data); rows=[]
    for position,target,delta,flags,due in product((0,2,200,398,400),(0,200,400),(-32768,-500,-5,0,5,500,32767),(0,1,2,3),(0,1)):
        s={n:0 for n,a,k in HOMEREGS};s.update(position=position,target=target,phase=2,adjust=1,adjust_by=delta&65535)
        setregs(f,HOMEREGS,s);words(f,((0x81e2,1000),));dec(f,0x9d5e,0xa3)
        motor_reference(s,1000);f.call(0x500f2)
        ck(getregs(f,HOMEREGS),s,"signed tracked-position correction")
        # Queue correction separately; the worker never itself changes the position.
        bytes_(f,((0x9ced,flags&1),(0x9cee,(flags>>1)&1),(0x9cf2,0)))
        longs(f,((0x9d6c,1000),(0x9cf6,1000 if due else 1001),(0x9cfa,1000 if due else 1001)))
        words(f,((0x9cf4,0),))
        f.call(0x5ffa6)
        amt=word(data,0xde9e);interval=word(data,0xdea0)
        requested=int(bool(flags and due))
        request=(-amt if flags&1 else amt) if requested else 0
        t_a=1000+interval if requested and flags&1 else 1000 if not flags else 1000 if due else 1001
        t_b=1000+interval if requested and flags==2 else 1000 if not flags else 1000 if due else 1001
        ck((b(f,0x9cf2),s16(w(f,0x9cf4)),l(f,0x9cf6),l(f,0x9cfa),w(f,0xbe7a)),(requested,request,t_a,t_b,s["position"]),"resync queue")
        rows.append(dict(position=position,target=target,delta=delta,updated=s["position"],phase=s["phase"],flags=flags,due=due,request=request,queued=requested,deadline_A=t_a,deadline_B=t_b))
    return rows

MREGS=(("mode",0x98d8,1),("A_base",0xbe60,2),("B_base",0xbe66,2),("A_min",0xbe68,2),("B_min",0xbe6a,2),
       ("A_loaded",0x98c4,2),("B_loaded",0x991a,2),("A_load_min",0x9fa6,2),("B_load_min",0x9fa8,2),
       ("A_multiplier",0x990a,2),("B_multiplier",0x990c,2),("A_limit",0x9912,2),("B_limit",0x9914,2),
       ("A_offsets",0x9fb6,2),("B_offsets",0x9fb8,2),("iat",0x992c,1),
       ("A_seen",0x9f9e,1),("B_seen",0x9f9d,1),("A_delta",0x9fba,2),("B_delta",0x9fbc,2),
       ("A_current",0x9faa,2),("B_current",0x9fac,2),("A_reference",0x9fae,2),("B_reference",0x9fb0,2),
       ("A_snapshot",0x9fb2,2),("B_snapshot",0x9fb4,2),("A_iat",0x9fbe,1),("B_iat",0x9fbf,1),
       ("A_accum",0x9fc0,2),("deadline",0x9fca,4),("picked",0x9918,2),("minimum",0x9924,2),
       ("multiplier",0x9908,2),("limit",0x990e,2))
def new_memory(mode=0,seen_a=0,seen_b=0,delta_a=0,delta_b=0):
    s={n:0 for n,a,k in MREGS}
    s.update(mode=mode,A_base=1000,B_base=1200,A_min=800,B_min=900,A_loaded=1600,B_loaded=1800,
             A_load_min=1400,B_load_min=1500,A_multiplier=100,B_multiplier=200,A_limit=300,B_limit=400,
             A_offsets=250,B_offsets=500,iat=100,A_seen=seen_a,B_seen=seen_b,A_delta=delta_a&65535,B_delta=delta_b&65535,
             A_current=150,B_current=350,A_reference=100,B_reference=200,A_snapshot=1600,B_snapshot=1800,
             A_iat=80,B_iat=80,A_accum=50,deadline=900)
    return s

def select_reference(s,selector,load,now):
    a="A" if selector else "B"
    mode=selector+2*load
    s["multiplier"]=s[a+"_multiplier"];s["limit"]=s[a+"_limit"]
    if load:
        if s["mode"]!=mode:
            s["mode"]=mode
            if selector:s["deadline"]=now
            if s[a+"_seen"]:
                delta=s16(s[a+"_delta"])
                s[a+"_loaded"]=u15(s[a+"_loaded"]+delta)
                s[a+"_current"]=u15(s[a+"_current"]+delta)
                if selector:s["A_accum"]=s15(s16(s["A_accum"])+delta)&65535
            else:
                s[a+"_iat"]=s["iat"];s[a+"_current"]=s[a+"_reference"]=s[a+"_offsets"]
                s[a+"_loaded"]=sat_word_sum(s[a+"_base"],s[a+"_offsets"])
                s[a+"_load_min"]=s[a+"_snapshot"]=s[a+"_loaded"]
                if selector:s["A_accum"]=0
            s[a+"_seen"]=1;s[a+"_delta"]=0
        s["picked"]=s[a+"_loaded"];s["minimum"]=s[a+"_load_min"]
    else:
        s["mode"]=mode;s["picked"]=s[a+"_base"];s["minimum"]=s[a+"_min"]

def select_trials(data):
    f=Replay(data);rows=[]
    for mode,seen_a,seen_b,delta,selector,load in product(range(4),(0,1),(0,1),(-32768,-200,0,200,32767),(0,1),(0,1)):
        s=new_memory(mode,seen_a,seen_b,delta,-delta if delta!=-32768 else 32767)
        setregs(f,MREGS,s);bytes_(f,((0x98cc,selector),(0x98c3,load)));longs(f,((0x9d6c,1000),))
        select_reference(s,selector,load,1000)
        f.call(0x4eb2c)
        ck(getregs(f,MREGS),s,"four-mode learned air selector")
        rows.append(dict(previous_mode=mode,seen_A=seen_a,seen_B=seen_b,delta=delta,selector=selector,load=load,**s))
    return rows

def drift_reference(data,s,inhibit,admit,vss,fault_a,fault_b,now):
    if inhibit or (s["mode"]==3 and admit):
        s.update(A_delta=0,A_snapshot=s["A_loaded"],A_iat=s["iat"],A_current=s["A_offsets"],A_reference=s["A_offsets"],A_accum=0)
        if not inhibit:s["deadline"]=now
    elif s["mode"]==3:
        if not s["A_limit"] and vss>word(data,0xbd62) and not fault_a and not fault_b and now>=s["deadline"]:
            s["deadline"]=now+word(data,0xbd60)
            step=clamp(s16((s["A_offsets"]-s["A_current"])&65535),-word(data,0xbd5e),word(data,0xbd5e))
            old=s16(s["A_accum"])
            new=clamp(s15(old+step),-word(data,0xbd64),word(data,0xbd64))
            diff=s15(new-old)
            s["A_accum"]=new&65535
            s["A_current"]=u15(s["A_reference"]+new)
            s["A_loaded"]=u15(s["A_loaded"]+diff)
    else:
        delta=s16((s["A_offsets"]-s["A_reference"])&65535)
        s["A_delta"]=(s["A_reference"]+clamp(delta,-word(data,0xbd64),word(data,0xbd64))-s["A_current"])&65535 if min(255,abs(s["iat"]-s["A_iat"])+54)>data[0xbd5c] else 0
    if inhibit or (s["mode"]==2 and admit):
        s.update(B_delta=0,B_snapshot=s["B_loaded"],B_iat=s["iat"],B_current=s["B_offsets"],B_reference=s["B_offsets"])
    elif s["mode"]!=2:
        delta=s16((s["B_offsets"]-s["B_reference"])&65535)
        s["B_delta"]=(s["B_reference"]+clamp(delta,-word(data,0xbd64),word(data,0xbd64))-s["B_current"])&65535 if min(255,abs(s["iat"]-s["B_iat"])+54)>data[0xbd5c] else 0

def drift_trials(data):
    f=Replay(data);rows=[]
    for mode,inhibit,admit,vss,limit,iat,offset,now,fault in product(range(4),(0,1),(0,1),(word(data,0xbd62),word(data,0xbd62)+1),(0,50),(0,80,255),(0,1000),(899,900),(0,1)):
        s=new_memory(mode,1,1,13,-13)
        s.update(A_offsets=offset,B_offsets=offset,A_limit=limit,iat=iat)
        setregs(f,MREGS,s);words(f,((0x9a8e,vss),));bytes_(f,((0xbb33,inhibit*8),(0x98d7,admit),(0xbb32,fault*16),(0xbb2e,0)));longs(f,((0x9d6c,now),))
        drift_reference(data,s,inhibit,admit,vss,fault,0,now)
        f.call(0x2d5d4,end=0x2d808)
        ck(getregs(f,MREGS),s,"learned temperature drift")
        rows.append(dict(inhibit=inhibit,admit=admit,vss=vss,initial_limit=limit,offset=offset,now=now,fault=fault,**s))
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_memory_{name}.csv":ref.table(fn(data)) for name,fn in (("pressure",pressure_trials),("fresh",fresh_trials),("startup",startup_trials),("home",home_trials),("home_edges",home_edge_trials),("adjust",adjust_trials),("select",select_trials),("drift",drift_trials))}
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    if a.emit:a.emit.mkdir(parents=True,exist_ok=True)
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
