"""Exact OS 16263425 diagnostic inventory, state manager and reporting replay."""
import argparse, hashlib, struct
from pathlib import Path
from collections import Counter
from itertools import product
import reference as ref
from actuator_path import Replay, word
from transient_fuel import b,w,ck,reg
from idle_control import bytes_,words,longs,frame

ITEMS=range(1,151)
BASE=0xba00; SNAP=0xbb38; STRIDE=36
def metadata(d,i):
    a=0x21fce+4*i
    return word(d,a),d[a+2],d[a+3],d[0xa5d4+i],d[0xa66c+i]
def status_addr(i):return BASE+2*i
def status(f):return [b(f,status_addr(i)) for i in ITEMS]
def age(f):return [b(f,status_addr(i)+1) for i in ITEMS]
def set_records(f,ss,ages=None):
    if ages is None:ages=[0]*150
    f.cpu.mem_write(0xffba02,bytes(v for pair in zip(ss,ages) for v in pair))
def block(f,a,n):return bytes(f.cpu.mem_read(0xff0000+a,n))
def putblock(f,a,v):f.cpu.mem_write(0xff0000+a,v)
def hexs(x):return x.hex()
def agg_ref(d,ss):
    active=[0]*32;ever=0;lo=hi=0
    for i,s in zip(ITEMS,ss):
        _,g,_,c,_=metadata(d,i)
        if s&64:
            active[g]+=1
            if c<=1:lo+=1
            else:hi+=1
        if s&32:ever|=1<<g
    bits=sum(1<<g for g,n in enumerate(active) if n)
    return lo+hi,hi,lo,bytes(active),bits,ever
def agg_seed(f,ss):
    n,hi,lo,groups,bits,ever=agg_ref(f.data,ss)
    bytes_(f,((0xa74f,n),(0xa750,hi),(0xa751,lo)))
    putblock(f,0xa752,groups);longs(f,((0xbb2e,bits),(0xa74a,ever)))
def agg_check(f,ss,check_ever=True):
    n,hi,lo,groups,bits,ever=agg_ref(f.data,ss)
    ck((b(f,0xa74f),b(f,0xa750),b(f,0xa751),block(f,0xa752,32),f.read(0xbb2e,4)),(n,hi,lo,groups,bits),"active summaries")
    if check_ever:ck(f.read(0xa74a,4),ever,"cycle summaries")
def clear_fixture(f):
    putblock(f,0xa74a,bytes(0x44))
    putblock(f,0xba00,bytes(0x230))
    f.put(0xbb36,1);f.put(0xaaaa,64);f.put(0xa789,0);f.put(0xa9e8,0);f.put(0xa9f3,0);f.put(0xbc16,1)
    f.put(0xad87,0);f.put(0xad86,0)
    f.put(0xa780,0,2);f.put(0xa786,0,2);f.put(0xa774,0);f.put(0xa773,0)
def inventory(d):
    return [dict(item=f"{i:02X}",code=f"{code:04X}",metadata=f"0x{0x21fce+4*i:06X}",status=f"0xFF{status_addr(i):04X}",
                 companion=f"0xFF{status_addr(i)+1:04X}",group=g,partition=p,classification=c,mil_enable=e)
            for i in ITEMS for code,g,p,c,e in [metadata(d,i)]]

# 36-byte record: preserve bytes the routine does not write, and first capture fields on refresh.
SENSORS=((0x9b8c,2),(0x9cd4,2),(0xbe86,2),(0xa967,1),(0x9ad2,2),(0x9adc,2),
         (0x9b18,2),(0x9b16,2),(0x9d08,2),(0x9d06,2),(0x9d4a,1),(0x9d76,1),
         (0x9ca8,1),(0x9a94,2),(0xae66,2),(0x9a8e,2),(0xa96c,1),(0xbc12,4))
def sensor_profile(k):
    return {a:((k*7919+j*1379+12345)&((1<<(8*n))-1)) for j,(a,n) in enumerate(SENSORS)}
def set_sensors(f,x):
    for a,n in SENSORS:f.put(a,x[a],n)
def freeze_ref(d,old,i,new,x):
    out=bytearray(old)
    def put(a,v,n=1):out[a:a+n]=(v&((1<<(n*8))-1)).to_bytes(n,"big")
    put(0,metadata(d,i)[0],2);put(2,x[0x9b8c],2);put(4,x[0x9cd4]*625//512,2)
    put(6,x[0xbe86]//204);put(7,max(0,(3*x[0xa967]-2)//4))
    put(16,x[0x9ad2]*64//83,2);put(18,x[0x9adc]*64//83,2)
    for off,a in ((20,0x9b18),(21,0x9b16),(22,0x9d08),(23,0x9d06)):
        v=x[a]
        if off>=22 and (x[0x9d4a]==2 or x[0x9d76]):v=max(v,2048)
        put(off,min(255,v//16))
    put(24,(94*x[0x9ca8]+2632)//255);put(26,x[0x9a94]*25//32,2)
    put(28,x[0xae66],2);put(30,min(255,x[0x9a8e]//159));put(31,x[0xa96c])
    put(12,x[0xbc12],4);put(35,i)
    if new:put(8,x[0xbc12],4);out[32:35]=b"\0"*3
    return bytes(out)
def freeze_trials(d):
    f=Replay(d);rows=[]
    for i,k,new in product(ITEMS,(0,1,2,3),(0,1)):
        x=sensor_profile(k)
        if k==2:x.update({0x9d4a:2,0x9d08:100,0x9d06:2047,0xa967:0})
        elif k==3:x.update({0x9d4a:0,0x9d76:0,0x9d08:100,0x9d06:2047,0xa967:1})
        set_sensors(f,x);prior=bytes((j*7+1)&255 for j in range(36));putblock(f,0xd800,prior)
        reg(f,"A0",0xffd800);reg(f,"D1",new);f.call(0x534a6,i)
        expected=freeze_ref(d,prior,i,new,x);ck(block(f,0xd800,36),expected,"36-byte freeze formatter")
        rows.append(dict(item=i,profile=k,new=new,record=hexs(expected)))
    return rows

def manager_trials(d):
    f=Replay(d);rows=[]
    # Cross the full item table with all manager admission inputs. Selected prior
    # states include already-active and already-captured conditions.
    for i,s,(master,lock,override,admit) in product(ITEMS,(0,1,2,0x20,0x40,0x64,0x92,0xff),product((0,1),repeat=4)):
        clear_fixture(f);ss=[0]*150;ss[i-1]=s;set_records(f,ss);agg_seed(f,ss)
        bytes_(f,((0xbc16,master),(0xa789,lock),(0xa9e8,override),(0xa9f3,admit),(0xa74e,0)))
        x=sensor_profile(1);set_sensors(f,x)
        _,g,_,c,_=metadata(d,i)
        ok=master and not lock and c!=3 and (not override or admit)
        f.call(0x53b4c,i);ss[i-1]=s|0x64 if ok else s
        ck(b(f,status_addr(i)),ss[i-1],"failure status");agg_check(f,ss,False)
        ck(b(f,0xa74e),int(bool(ok)),"failure latch")
        capture=bool(ok and not s&32)
        ck(b(f,0xbb36),2 if capture else 1,"snapshot advance")
        ck(block(f,SNAP+36,36),freeze_ref(d,bytes(36),i,1,x) if capture else bytes(36),"first cycle snapshot")
        f.call(0x60da8,i)
        if not lock:ss[i-1]=(ss[i-1]|1)&0xbd
        ck(b(f,status_addr(i)),ss[i-1],"pass status");agg_check(f,ss,False)
        # Retain one row per gate combination and prior state.
        rows.append(dict(item=i,prior=s,master=master,lock=lock,override=override,admit=admit,
                         fail=s|0x64 if ok else s,passed=ss[i-1],capture=int(capture)))
    return rows

def ring_trials(d):
    f=Replay(d);clear_fixture(f);ss=[0]*150;set_records(f,ss);agg_seed(f,ss)
    slots=[bytes(36) for _ in range(6)];cursor=1;rows=[]
    # Repeat same-cycle, then reset bit5 (simulates cycle rollover for this bounded fixture).
    for step,(i,cycle) in enumerate(((1,0),(2,0),(3,0),(4,0),(5,0),(1,0),(1,1),(6,0),(2,1),(7,0),(8,0),(9,0),(6,1),(150,0))):
        x=sensor_profile(step);set_sensors(f,x)
        if cycle:ss[i-1]&=~32;f.put(status_addr(i),ss[i-1])
        _,g,_,c,_=metadata(d,i);chosen=0;new=0
        if c!=3:
            if not ss[i-1]&32:
                chosen=next((k for k in range(1,6) if slots[k][35]==i),0)
                if not chosen:chosen=cursor;cursor=1+cursor%5;new=1
                slots[chosen]=freeze_ref(d,slots[chosen],i,new,x)
            ss[i-1]|=0x64
        f.call(0x53b4c,i)
        ck(block(f,SNAP,216),b"".join(slots),"ring records")
        ck(b(f,0xbb36),cursor,"ring cursor");agg_check(f,ss,False)
        rows.append(dict(step=step,item=i,cycle_clear=cycle,chosen_slot=chosen,new=new,cursor=cursor,
                         slots=" ".join(f"{s[35]:02X}" for s in slots),record=hexs(slots[chosen])))
    return rows

def rebuild_and_partition(d):
    f=Replay(d);rows=[]
    for seed,partition in product(range(12),(0,1,2,4,255)):
        clear_fixture(f)
        ss=[((i*37+seed*71)^(i*seed*3))&255 for i in ITEMS];ages=[(i+seed)&255 for i in ITEMS]
        set_records(f,ss,ages);f.call(0x5e2c0);agg_check(f,ss)
        f.put(0xa74e,1)
        # main snapshot is cleared only when its stored item belongs to the requested partition.
        selected=next((i for i in ITEMS if metadata(d,i)[2]==partition),1)
        f.put(SNAP,metadata(d,selected)[0],2);f.put(SNAP+35,selected)
        f.call(0x605c2,partition)
        for i in ITEMS:
            if metadata(d,i)[2]==partition:
                ss[i-1]=0 if metadata(d,i)[3]==3 else 2;ages[i-1]=0
        ck(status(f),ss,"partition status");ck(age(f),ages,"partition companion")
        agg_check(f,ss);ck(b(f,0xa789),0,"manager unlock")
        ck(w(f,SNAP),0 if metadata(d,selected)[2]==partition else metadata(d,selected)[0],"partition primary frame")
        rows.append(dict(seed=seed,partition=partition,active=b(f,0xa74f),class01=b(f,0xa751),
                         class23=b(f,0xa750),group_mask=f"{f.read(0xbb2e,4):08X}",cycle_mask=f"{f.read(0xa74a,4):08X}",
                         status=hexs(bytes(ss)),companion=hexs(bytes(ages))))
    return rows

# The 80-tick evaluator. Preserve every unrelated bit; .3 contributes to MIL/other warning.
def mature_one(d,i,s,a,bc1a,bc1b,ad86,recover_e,recover_15):
    _,g,_,c,en=metadata(d,i)
    expire=(not s&0x60 and a<=1 and s&1)
    if c==0:
        if s&8:
            if expire:s&=~8
        else:
            s=(s|8) if s&32 and en else (s&~8)
        if s&0x30:s|=16
        else:s&=~16
    elif c==1:
        if s&8:
            if expire and (g!=14 or recover_e) and (g!=21 or recover_15):s&=~8
        elif s&128 or (g==21 and (ad86 or bc1b)) or (g==14 and bc1a):
            s=(s|8) if s&32 and en else (s&~8)
            if s&0x30:s|=16
            else:s&=~16
    elif c==2:
        s=(s|8) if s&32 and (s&64 or not s&16) and en else (s&~8)
        if s&0x30:s|=16
        else:s&=~16
    else:
        s&=~8
        if s&0x30:s|=16
        else:s&=~16
    return s
def mature_reference(d,ss,ages,bc1a,bc1b,ad86,re,rm,primary):
    new=[];chosen=primary;mil=other=0;groups=0
    for i,s,a in zip(ITEMS,ss,ages):
        _,g,_,c,_=metadata(d,i)
        if s&32:groups|=1<<g
        v=mature_one(d,i,s,a,bc1a,bc1b,ad86,re,rm);new.append(v)
        if c<=1:
            if v&16 and (not chosen or (g in (14,21) and metadata(d,chosen)[1] not in (14,21))):chosen=i
            if v&8:mil=1
        elif c==2 and v&8:other=1
    return new,chosen,mil,other,groups
def mature_trials(d):
    f=Replay(d);rows=[]
    # All 256 status patterns across all 150 items, varying related flags and age uniformly.
    # Distinct 36-byte primary/secondary frames test real priority-copy selection.
    for pattern,seed in product(range(256),range(3)):
        clear_fixture(f)
        ss=[(pattern+i*seed)&255 for i in ITEMS];ages=[(i+seed)%3 for i in ITEMS]
        set_records(f,ss,ages);agg_seed(f,ss)
        bc1a,bc1b,ad86,re,rm=[(pattern>>i)&1 for i in range(5)]
        bytes_(f,((0xbc1a,bc1a),(0xbc1b,bc1b),(0xad86,8*ad86),(0xa77e,re),(0xa77f,rm)))
        # One existing freeze frame may be displaced by the prioritized groups.
        primary=0 if seed==0 else (1 if seed==1 else 0x27)
        snapshots=[bytes(35)+bytes([primary])]+[bytes([n])*35+bytes([i]) for n,i in enumerate((1,0x27,0x2c,2,3),1)]
        putblock(f,SNAP,b"".join(snapshots))
        expected,chosen,mil,other,groups=mature_reference(d,ss,ages,bc1a,bc1b,ad86,re,rm,primary)
        f.call(0x43db4)
        if expected[0x3b-1]&0x49==9:
            expected[0x3b-1]&=~0x38;ages[0x3b-1]=0
        ck(status(f),expected,f"maturation {pattern} {seed}");ck(age(f),ages,"companion preserved except item 3B")
        ck((b(f,0xa772),b(f,0xa773),b(f,0xa77a)),(mil,mil,mil),"MIL and latch")
        ck((b(f,0xa774),w(f,0xa786)),(other,0 if other else 80),"other warning")
        ck(f.read(0xa74a,4),groups,"cycle group summary")
        selected=next((s for s in snapshots[1:] if s[35]==chosen),snapshots[0]) if chosen!=primary else snapshots[0]
        if selected[35]==0x3b and not expected[0x3b-1]&8:
            temp=bytearray(selected);temp[0:2]=b"\0\0";temp[35]=0;selected=bytes(temp)
        ck(block(f,SNAP,36),selected,"primary selection")
        rows.append(dict(pattern=pattern,seed=seed,bc1a=bc1a,bc1b=bc1b,ad86=ad86,recover_e=re,recover_15=rm,
                         primary=primary,chosen=chosen,actual_primary=b(f,SNAP+35),mil=mil,other=other,
                         cycle_groups=f"{groups:08X}",status=hexs(bytes(expected))))
    return rows

READINESS={3:(0x38,),0:(0x39,0x3a),7:(0x36,0x37,0x7a,0x35),
           2:(0x3b,0x3d,0x3e,0x7d),6:(0x14,0x18,0x1c,0x21,0x25,0x26),
           5:(0x12,0x6c,0x6d,0x1f,0x70,0x71)}
def readiness_groups(d):
    g=dict(READINESS)
    if d[0xa5ca]:g[3]=(0x38,0x7b,0x7c)
    if not d[0xa5cb]:g[0]=(0x39,)
    return g
def readiness_reference(d,old,ss):
    for bit,items in readiness_groups(d).items():
        if not any(ss[i-1]&2 for i in items) or any(ss[i-1]&8 for i in items):old|=1<<bit
    return old
def pid(f,i,kind=0):
    reg(f,"A0",0xffd800);reg(f,"D1",kind)
    ret=f.call(0x634c4,i)&255
    return block(f,0xd800,(1,2,4)[ret])
def readiness_trials(d):
    f=Replay(d);rows=[]
    support=sum(bool(d[0xa5be+i])<<i for i in range(8))
    for clear,old in product((0,1),range(256)):
        f.put(0x9d53,clear);f.put(0xbb37,old);f.call(0x64de6)
        ck(b(f,0xbb37),(~support&255) if clear else old,"readiness initialization")
        rows.append(dict(test="reset",index=old,flags=clear,before=old,after=b(f,0xbb37),pid=""))
    for g,items in readiness_groups(d).items():
        # enumerate four status bit combinations for each involved item,
        # including independently seeded states, and prove no readiness bit clears.
        for flags in product((0,2,8,10),repeat=len(items)):
            ss=[2]*150
            for i,s in zip(items,flags):ss[i-1]=s
            set_records(f,ss);f.put(0xbb37,0);f.call(0x4a252)
            expected=readiness_reference(d,0,ss);ck(b(f,0xbb37),expected,"readiness group")
            rows.append(dict(test="group",index=g,flags="".join(f"{s:X}" for s in flags),before=0,after=expected,pid=""))
    for ready,mil,force in product(range(256),(0,1),(0,1)):
        ss=[16 if i%3==0 else 0 for i in ITEMS];set_records(f,ss)
        count=sum(bool(s&16) and metadata(d,i)[3]<=1 for i,s in zip(ITEMS,ss))
        bytes_(f,((0xbb37,ready),(0xa772,mil),(0xb4b2,force)))
        expected=bytes([min(count,127)|128*mil,7,support,255 if force else support&~ready])
        ck(pid(f,1),expected,"actual Mode 01 PID 01")
        rows.append(dict(test="PID01",index=ready,flags=mil|2*force,before=ready,after=ready,pid=hexs(expected)))
    return rows

def code_for(d,i,dynamic):return dynamic if i==0x2c else metadata(d,i)[0]
def code_list(d,ss,mode,dynamic):
    return [code_for(d,i,dynamic) for i,s in zip(ITEMS,ss) if metadata(d,i)[3]<=1 and s&(16 if mode==3 else 0xa0)]
def reporting_trials(d):
    f=Replay(d);rows=[]
    for seed,mode in product(range(24),(3,7)):
        clear_fixture(f)
        ss=[(i*seed+seed*29)&255 for i in ITEMS];dynamic=0x0306;f.put(0xbdb6,dynamic,2)
        set_records(f,ss);cursor,done=(0xa776,0xa777) if mode==3 else (0xa778,0xa78a)
        f.put(cursor,1);f.put(done,0);exp=code_list(d,ss,mode,dynamic);got=[]
        for j in range(len(exp)+1):
            reg(f,"A0",0xffd800);val=f.call(0x65a7a if mode==3 else 0x65b3e)&65535
            present=b(f,0xd800)
            if present:got.append(val)
            else:ck(val,0,"terminator")
            ck(present,int(j<len(exp)),"enumerator present")
        ck(got,exp,"enumeration");ck(b(f,cursor),1,"cursor restart")
        rows.append(dict(seed=seed,mode=mode,count=len(exp),codes=" ".join(f"{v:04X}" for v in got)))
        # Real formatter builds a three-code reply, padding unused pairs with zero.
        f.put(cursor,1);f.put(done,0);f.put(0xb317,0);f.writes.clear()
        frame(f);f.call(0x43262 if mode==3 else 0x433c6,end=0x432ae if mode==3 else 0x4340e)
        actual=bytes([v&255 for a,n,v in f.writes if a in (0x9000,0x9001)]+[b(f,0xb316)])
        expected=bytes([0x40+mode])+b"".join(v.to_bytes(2,"big") for v in exp[:3]).ljust(6,b"\0")
        ck(actual,expected,"actual reply bytes")
        rows[-1]["first_reply"]=hexs(actual)
    return rows

# Cycle initialization, conditional matched operating-point recovery, and freeze PID consumers.
def cycle_trials(d):
    f=Replay(d);rows=[]
    for clear,seed in product((0,1),range(16)):
        clear_fixture(f);ss=[(i*31+seed*17)&255 for i in ITEMS];ages=[(i+seed)%4 for i in ITEMS]
        set_records(f,ss,ages);f.put(0x9d53,clear);f.put(0xbc2c,1)
        # Observe the exact common entry up to its call of the summary rebuilder.
        f.call(0x53f2c,end=0x53f90)
        expected=[]
        for i,s,a in zip(ITEMS,ss,ages):
            v=s&~0x21
            if clear:
                v&=~0xd6
                if metadata(d,i)[3]!=3:v|=2
            elif a:v|=8
            expected.append(v)
        ck(status(f),expected,"cycle entry");ck(age(f),[0]*150 if clear else ages,"cycle companion")
        ck(b(f,0xbc2c),0 if clear else 1,"cycle clear marker")
        rows.append(dict(clear=clear,seed=seed,status=hexs(bytes(expected)),companion=hexs(bytes(age(f)))))
    return rows

def comparable(d,old,new):
    rpm,load,ect=new
    oldrpm,oldload,oldect=old
    return (abs(load-oldload)<=oldload*13//128 and abs(rpm-oldrpm)<=1920
            and ((oldect<=d[0xa5c9] and ect<=d[0xa5c9]) or (oldect>=d[0xa5c8] and ect>=d[0xa5c8])))
def recovery_trials(d):
    f=Replay(d);rows=[]
    for base_rpm,rpmdelta,base_load,loaddelta,oldect,ect in product((2000,10000),(-1921,-1920,0,1920,1921),
            (0,128),(-14,-13,0,13,14),(146,147,160,161,162),(146,147,160,161,162)):
        load=max(0,min(255,base_load+loaddelta));rpm=base_rpm+rpmdelta
        old=(base_rpm,base_load,oldect);new=(rpm,load,ect)
        words(f,((0xbc24,old[0]),(0xbc28,old[0]),(0x9a94,rpm),(0xdf0a,8)))
        bytes_(f,((0xbc26,old[1]),(0xbc27,old[2]),(0xbc2a,old[1]),(0xbc2b,old[2]),(0x9b6a,load),(0xbe84,ect)))
        longs(f,((0xce86,0xffdf00),))
        pred=comparable(d,old,new)
        reg(f,"A0",0xffbc24);ck(f.call(0x5fdd8)&255,int(pred),"operating point compare")
        # Same inputs for both group timers. Require threshold crossing and saturation.
        for prior in (0,31,32,39,65535):
            bytes_(f,((0xa77c,1),(0xa77d,1),(0xa77e,0),(0xa77f,0)))
            words(f,((0xa782,prior),(0xa784,prior)))
            f.call(0x5e964)
            value=min(65535,prior+8) if pred else prior
            ready=int(pred and value>=40)
            ck((w(f,0xa782),w(f,0xa784),b(f,0xa77c),b(f,0xa77d),b(f,0xa77e),b(f,0xa77f)),
               (value,value,1-ready,1-ready,ready,ready),"matched recovery accumulator")
        rows.append(dict(oldrpm=old[0],rpm=rpm,oldload=old[1],load=load,oldect=old[2],ect=ect,matched=int(pred),timer_trials=5))
    return rows

def freeze_pid_trials(d):
    f=Replay(d);rows=[]
    fields={2:(0,2),3:(28,2),5:(7,1),6:(20,1),7:(22,1),8:(21,1),9:(23,1),11:(24,1),
            12:(26,2),13:(30,1),16:(4,2),17:(31,1)}
    for k in range(24):
        snapshots=[]
        for slot in range(6):
            x=sensor_profile(k+slot*17);set_sensors(f,x);i=1+slot*2
            frame_bytes=freeze_ref(d,bytes(36),i,1,x);snapshots.append(frame_bytes)
        putblock(f,SNAP,b"".join(snapshots))
        for kind,slot in [(1,0)]+[(2,i) for i in range(6)]:
            f.put(0xafff,slot)
            for p,(off,n) in fields.items():
                expected=snapshots[slot][off:off+n];ck(pid(f,p,kind),expected,"freeze PID field")
                rows.append(dict(profile=k,kind=kind,slot=slot,pid=p,data=hexs(expected)))
    return rows

def callsite_inventory(d):
    import csv
    rows=[]
    # Use the rooted, checked-in atlas call table; verify the exact donor JSR bytes.
    with (Path(__file__).parent/"disassembly/calls.csv").open() as stream:
        for r in csv.DictReader(stream):
            target=int(r["target"],16) if r["target"] else 0
            if target not in (0x53b4c,0x60da8,0x605c2):continue
            pc=int(r["pc"],16)
            ck(d[pc:pc+6],b"\x4e\xb9"+target.to_bytes(4,"big"),"rooted direct call")
            item=None;prior=""
            if d[pc-2]==0x70:item=d[pc-1];prior="moveq"
            elif d[pc-4:pc-2] in (b"\x10\x3c",b"\x30\x3c"):item=d[pc-1];prior="move immediate"
            elif d[pc-2:pc]==b"\x42\x00":item=0;prior="clr.b"
            code=f"{metadata(d,item)[0]:04X}" if item in ITEMS and target!=0x605c2 else ""
            rows.append(dict(pc=r["pc"],target=r["target"],atlas=r["evidence"],adjacent_instruction=prior,
                             adjacent_value="" if item is None else item,code_if_item=code))
    return rows

def scheduled_trials(d):
    from vehicle_accessory import VehicleBoot
    class DiagnosticBoot(VehicleBoot):
        def __init__(self,d):
            self.diag_checks=Counter();self.manager=None;self.ready=None;self.maturing=None;self.events_log=[]
            super().__init__(d)
        def watch(self,cpu,pc,size,context):
            super().watch(cpu,pc,size,context)
            if pc in (0x53b4c,0x60da8):
                i=cpu.reg_read(self.reg.UC_M68K_REG_D0)&255
                ref.require(i in ITEMS,"valid scheduled diagnostic item")
                s=b(self,status_addr(i));_,g,_,c,_=metadata(self.data,i)
                admit=not b(self,0xa789) and (pc==0x60da8 or (b(self,0xbc16) and c!=3 and (not b(self,0xa9e8) or b(self,0xa9f3))))
                v=((s|0x64) if pc==0x53b4c else ((s|1)&0xbd)) if admit else s
                self.manager=(i,s,v,pc)
            elif pc in (0x53c94,0x60e0c) and self.manager is not None:
                i,s,v,entry=self.manager;ck(b(self,status_addr(i)),v,"scheduled status action")
                self.diag_checks["fail" if entry==0x53b4c else "pass"]+=1
                if s!=v:self.events_log.append((self.round,i,s,v))
                self.manager=None
            elif pc==0x4a252:
                self.ready=readiness_reference(self.data,b(self,0xbb37),status(self))
            elif pc==0x4a47e:
                ck(b(self,0xbb37),self.ready,"scheduled readiness");self.ready=None;self.diag_checks["readiness"]+=1
            elif pc==0x43db4:
                ss=status(self);ages=age(self)
                self.maturing=mature_reference(self.data,ss,ages,b(self,0xbc1a),b(self,0xbc1b),bool(b(self,0xad86)&8),b(self,0xa77e),b(self,0xa77f),b(self,SNAP+35))
                self.maturing=(self.maturing,bool(b(self,0xad87)&64))
            elif pc==0x4409a and self.maturing is not None:
                (expected,chosen,mil,other,groups),force=self.maturing
                if expected[0x3b-1]&0x49==9:expected[0x3b-1]&=~0x38
                ck(status(self),expected,"scheduled maturation")
                ck(b(self,0xa772),int(bool(mil or force)),"scheduled MIL")
                ck(self.read(0xa74a,4),groups,"scheduled cycle groups")
                self.maturing=None;self.diag_checks["maturation"]+=1
    f=DiagnosticBoot(d);f.boot();rows=[]
    # Three stages, only hardware-input changes. The QSPI temperature and MAP
    # excursions are synthetic sensor codes, not a claim of a physical engine.
    for stage,n,ect,tps,map_ in ((0,160,16,50,70),(1,480,255,255,255),(2,480,16,50,70)):
        for j in range(n):
            f.sensor[0x99ce]=ect
            f.capture=(0,0,(f.round*600)&65535)
            f.tick(1500 if f.round>24 else 0,0,tps,map_,128)
            ss=status(f)
            rows.append(dict(stage=stage,tick=f.round,ect_raw=b(f,0x99ce),tps_raw=b(f,0x99c5),map_raw=b(f,0x99d3),
                rpm=w(f,0x9a94),master=b(f,0xbc16),active=b(f,0xa74f),active_items=" ".join(f"{i:02X}" for i,s in zip(ITEMS,ss) if s&64),
                confirmed_items=" ".join(f"{i:02X}" for i,s in zip(ITEMS,ss) if s&16),
                group_mask=f"{f.read(0xbb2e,4):08X}",mil=b(f,0xa772),other=b(f,0xa774),readiness=f"{b(f,0xbb37):02X}",
                frame_items=" ".join(f"{b(f,SNAP+STRIDE*i+35):02X}" for i in range(6)),
                fail_checks=f.diag_checks["fail"],pass_checks=f.diag_checks["pass"],maturation_checks=f.diag_checks["maturation"],
                readiness_checks=f.diag_checks["readiness"]))
    ck(bytes(f.cpu.mem_read(0,ref.SIZE)),d,"scheduled immutable donor")
    ref.require(f.manager is None and f.ready is None and f.maturing is None,"unfinished diagnostic worker")
    ref.require(f.diag_checks["fail"] and f.diag_checks["pass"] and f.diag_checks["maturation"]>=10 and f.diag_checks["readiness"]>=7,f"scheduled diagnostic coverage {f.diag_checks}")
    return rows

def age_reference(d,ss,ages,snapshots,ect,start,run_age,re,rm,c18,c19,c10,c11):
    ss=list(ss);ages=list(ages);snapshots=[bytearray(s) for s in snapshots]
    warm=int(ect>149 and max(0,min(255,ect-start+54))>83)
    for s in snapshots[1:]:
        i=s[35]
        if i:
            v=ss[i-1]
            off=32 if v&32 else 33 if v&1 else 34
            s[off]=min(255,s[off]+1)
    blocked=False
    for i in ITEMS:
        v=ss[i-1];a=ages[i-1];_,g,_,c,_=metadata(d,i)
        if v&0x21:v=(v&127)|(128 if v&32 else 0)
        ss[i-1]=v
        if c>1:continue
        blocked|=bool(v&0x28)
        if not (v&8 or a):continue
        if v&32 and (v&8 or a>1):a=3
        elif v&1 and a and run_age and (g!=14 or re) and (g!=21 or rm):a-=1
        ages[i-1]=a
    def group_age(items,old,recovery):
        if any(ages[i-1] for i in items):return 0
        if any(ss[i-1]&32 for i in items):return 1
        if old and recovery:return 0
        if old and all(ss[i-1]&1 for i in items):return 0 if old>=80 else old+1
        return old
    c18=group_age((0x27,0x28,0x29,0x2a),c18,re)
    c19=group_age((0x2c,),c19,rm)
    def clear_slot(s):s[0:2]=b"\0\0";s[35]=0
    if blocked:c10=0
    elif warm:
        c10=min(255,c10+1)
        if c10==40:
            for i in ITEMS:
                if metadata(d,i)[3]<=1:ss[i-1]&=~0xdc;ages[i-1]=0
            for s in snapshots:
                if d[0xa5d4+s[35]]<=1:clear_slot(s)
    blocked_other=any(ss[i-1]&32 and metadata(d,i)[3]>1 for i in ITEMS)
    if blocked_other:c11=0
    elif warm:
        c11=min(255,c11+1)
        if c11==40:
            for i in ITEMS:
                if metadata(d,i)[3]>1:ss[i-1]&=~0x14
            for s in snapshots[1:]:
                if d[0xa5d4+s[35]]>1:clear_slot(s)
    return ss,ages,[bytes(s) for s in snapshots],warm,c18,c19,c10,c11
def age_trials(d):
    f=Replay(d);rows=[]
    # Warmup thresholds, group gates, current/previous-cycle states, saturating frame counters.
    for profile,warm_inputs,run_age,re,rm,count in product(range(8),((149,100),(150,121),(150,120)),
            (0,1),(0,1),(0,1),(0,39,40,255)):
        clear_fixture(f)
        ect,start=warm_inputs
        ss=[((i*17+profile*31)&255) if profile<6 else (0x94 if profile==6 else 0x15) for i in ITEMS]
        ages=[(i+profile)%5 if profile<6 else 0 for i in ITEMS]
        set_records(f,ss,ages)
        snapshots=[bytes([i])*32+bytes([254,255,0,i]) for i in (1,0x27,0x2c,0x2b,0x85,0x96)]
        putblock(f,SNAP,b"".join(snapshots))
        bytes_(f,((0xbe84,ect),(0x9c96,start),(0xa788,run_age),(0xa77e,re),(0xa77f,rm),
                 (0xbc18,count),(0xbc19,count),(0xbc10,count),(0xbc11,count)))
        expected=age_reference(d,ss,ages,snapshots,ect,start,run_age,re,rm,count,count,count,count)
        f.call(0x3f24c)
        ck(status(f),expected[0],"shutdown status");ck(age(f),expected[1],"shutdown age")
        ck(block(f,SNAP,216),b"".join(expected[2]),"shutdown snapshots")
        ck(tuple(b(f,a) for a in (0xa78c,0xbc18,0xbc19,0xbc10,0xbc11)),expected[3:],"shutdown counters")
        rows.append(dict(profile=profile,ect=ect,start=start,run_age=run_age,recover_e=re,recover_15=rm,count_before=count,
                         warm=expected[3],bc18=expected[4],bc19=expected[5],bc10=expected[6],bc11=expected[7],
                         status=hexs(bytes(expected[0])),companion=hexs(bytes(expected[1])),
                         frame_summary=" ".join(s[32:36].hex() for s in expected[2])))
    return rows
def aging_sequence(d):
    f=Replay(d);clear_fixture(f);rows=[]
    # No fault-cycle marker and completed pass, retained confirmed/history bits.
    # Use the real shutdown worker each time; this bounded fixture isolates
    # qualified warmup counting from engine/ignition hardware state.
    ss=[0x15]*150;ages=[0]*150;set_records(f,ss,ages)
    snapshots=[bytes([i])*32+bytes([0,0,0,i]) for i in (1,0x27,0x2c,0x2b,0x85,0x96)]
    putblock(f,SNAP,b"".join(snapshots));bytes_(f,((0xbe84,160),(0x9c96,100),(0xa788,1),(0xa77e,1),(0xa77f,1)))
    c18=c19=c10=c11=0
    for step in range(1,43):
        exp=age_reference(d,ss,ages,snapshots,160,100,1,1,1,c18,c19,c10,c11)
        ss,ages,snapshots,warm,c18,c19,c10,c11=exp
        f.call(0x3f24c)
        ck(status(f),ss,"warmup chronology");ck(age(f),ages,"warmup ages")
        ck(block(f,SNAP,216),b"".join(snapshots),"warmup frames")
        ck((b(f,0xbc10),b(f,0xbc11)),(c10,c11),"warmup counters")
        rows.append(dict(step=step,bc10=c10,bc11=c11,history_count=sum(bool(s&16) for s in ss),
                         frame_items=" ".join(f"{s[35]:02X}" for s in snapshots)))
    ck(rows[38]["history_count"],150,"history retained until 40");ck(rows[39]["history_count"],0,"40 warmups expire")
    return rows
def clear_and_status_trials(d):
    f=Replay(d);rows=[]
    for request,seed in product((0,1),range(8)):
        clear_fixture(f);ss=[(i*31+seed*17)&255 for i in ITEMS];set_records(f,ss,[0xff]*150);agg_seed(f,ss)
        snapshots=[bytes(35)+bytes([i]) for i in (1,0x27,0x2c,0x2b,0x85,0x96)]
        putblock(f,SNAP,b"".join(snapshots));f.put(0xbb36,5);f.put(0xbb37,255)
        f.call(0x5bfba,request)
        expected=[0 if metadata(d,i)[3]==3 else 2 for i in ITEMS]
        ck(status(f),expected,"all-item clear");ck(age(f),[0]*150,"all companion clear");agg_check(f,expected)
        ck(b(f,0xbb37),0x1a,"readiness clear")
        ck(b(f,0xbb36),1 if request else 5,"frame cursor on clear")
        ck([b(f,SNAP+i*36+35) for i in range(6)],[0]*6 if request else [s[35] for s in snapshots],"frame validity clear")
        rows.append(dict(request=request,seed=seed,readiness=b(f,0xbb37),cursor=b(f,0xbb36),frame_items=" ".join(f"{b(f,SNAP+i*36+35):02X}" for i in range(6))))
    return rows
def status_byte_trials(d):
    f=Replay(d);rows=[]
    # Factory enhanced status formatter ($0591A6) rearranges internal bits.
    for i in ITEMS:
        results=[]
        for s in range(256):
            f.put(status_addr(i),s);reg(f,"A0",0xffd800);f.call(0x591a6,i)
            expected=((s&8)<<4)|((s&32)<<1)|(0 if s&1 else 32)|(s&16)|((s&4)<<1)|((s&2)<<1)|((s&64)>>5)|int(metadata(d,i)[3]!=3)
            ck(b(f,0xd800),expected,"enhanced status byte")
            results.append(expected)
        rows.append(dict(item=i,status_bytes=bytes(results).hex()))
    return rows
def lifecycle_trials(d):
    f=Replay(d);rows=[]
    # The two MIL classes have distinct qualification. Use representative
    # ordinary items outside the special matching-condition groups.
    profiles=((1,1,(0x7e,0x9d,0x1d,0x15,0x15,0x15),(0,3,2,1,0,0),(1,1,1,0,0,0)),
              (0x0c,2,(0x66,0xfe,0x9d,0x1d,0x15,0x15),(0,0,3,2,1,0),(0,1,1,1,0,0)),
              (0x2b,1,(0x76,0x95,0x15,0x15,0x15,0x15),(0,0,0,0,0,0),(0,0,0,0,0,0)))
    for i,fail_cycles,states,ages,mils in profiles:
        clear_fixture(f);f.put(status_addr(i),2);bytes_(f,((0xbe84,160),(0x9c96,100),(0xa788,1),(0x9d53,0)))
        for cycle in range(1,7):
            if cycle>1:f.call(0x53f2c)
            f.call(0x53b4c if cycle<=fail_cycles else 0x60da8,i);f.call(0x43db4)
            ss=status(f)
            ck((b(f,status_addr(i)),b(f,status_addr(i)+1),b(f,0xa772)),(states[cycle-1],ages[cycle-1],mils[cycle-1]),"actual multi-cycle lifecycle")
            counts=[]
            for mode,cursor,done,worker in ((3,0xa776,0xa777,0x65a7a),(7,0xa778,0xa78a,0x65b3e)):
                f.put(cursor,1);f.put(done,0);reg(f,"A0",0xffd800);code=f.call(worker)&65535
                expected=code_list(d,ss,mode,0);ck((b(f,0xd800),code),(int(bool(expected)),expected[0] if expected else 0),"lifecycle report")
                counts.append(code)
            pid01=pid(f,1)
            f.call(0x3f24c)
            rows.append(dict(item=i,cycle=cycle,action="fail" if cycle<=fail_cycles else "pass",status=ss[i-1],
                recovery_before=ages[cycle-1],mil=mils[cycle-1],mode03=f"{counts[0]:04X}",mode07=f"{counts[1]:04X}",
                pid01=hexs(pid01),primary=b(f,SNAP+35),after_shutdown=b(f,status_addr(i)),recovery_after=b(f,status_addr(i)+1),
                warmup_count=b(f,0xbc10)))
    return rows

TRIALS=(("inventory",inventory),("freeze",freeze_trials),("manager",manager_trials),("ring",ring_trials),
        ("partition",rebuild_and_partition),("maturation",mature_trials),("readiness",readiness_trials),("reporting",reporting_trials),("cycle",cycle_trials),("recovery",recovery_trials),("freeze_pid",freeze_pid_trials),("callsites",callsite_inventory),("scheduled",scheduled_trials),("aging",age_trials),("aging_sequence",aging_sequence),("clear",clear_and_status_trials),("status_byte",status_byte_trials),("lifecycle",lifecycle_trials))
def run(d):
    ref.require(len(d)==ref.SIZE and hashlib.sha256(d).hexdigest()==ref.SHA,"wrong donor")
    return {f"diagnostic_{name}.csv":ref.table(fn(d)) for name,fn in TRIALS}
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    p.add_argument("--only",choices=[n for n,_ in TRIALS]);a=p.parse_args();d=a.image.read_bytes()
    ref.require(len(d)==ref.SIZE and hashlib.sha256(d).hexdigest()==ref.SHA,"wrong donor")
    for name,fn in TRIALS:
        if a.only and a.only!=name:continue
        content=ref.table(fn(d));name=f"diagnostic_{name}.csv"
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1,flush=True)
if __name__=="__main__":main()
