"""OS 16263425 fuel film, positive demand change and two-bank trim replay."""
import argparse
import hashlib
from itertools import product
from pathlib import Path

import reference as ref
from actuator_path import Replay, word, table
from airflow import sat16, s16, rounded_blend, AirBoot
from grids import predict

def w(f,a): return f.read(a,2)
def b(f,a): return f.read(a)
def pw(f,a,v): f.put(a,v,2)
def dec(f,a,v): f.put(a,v)
def q11(a,b): return a*b//2048
def clamp(a,l,h): return max(l,min(h,a))
def word_array(f,a,n=8): return [w(f,a+2*i) for i in range(n)]
def byte_array(f,a,n=8): return [b(f,a+i) for i in range(n)]
def set_words(f,a,vs):
    for i,v in enumerate(vs): pw(f,a+2*i,v)
def set_bytes(f,a,vs):
    for i,v in enumerate(vs): dec(f,a+i,v)
def reg(f,name,v): f.cpu.reg_write(getattr(f.reg,"UC_M68K_REG_"+name),v)
def ck(actual,expected,tag): ref.require(actual==expected,f"{tag}: {actual} != {expected}")

def film_inputs(data,ect,air):
    return (0x1000 if ect==255 else ect*16,
            table(data,0xb6d0,min(air,0x3ff7)*256//0x28f))

def film(data,demand,pressure,y,air_factor,gain,ref_count,delay,initialized,inventory):
    x=(clamp(pressure,0x1000,0x5000)-0x1000)//8
    if ref_count<=delay or ref_count<=word(data,0xa9ca):
        return demand,inventory,initialized,x,None,None,None,None
    # Donor: B884/B6CE/B6CF set; B704/B705 clear. All table arithmetic
    # remains independent of the CPU32 F-line implementation.
    deposit=min(2048,q11(predict(data,0xb4f2,18,x,y,2,False),air_factor))
    complement=max(1,2048-deposit)
    release=q11(predict(data,0xb886,18,x,y,2,False),air_factor)
    if not initialized:
        ref.require(release>0,"film seed divisor")
        inventory=sat16(q11(demand,deposit)*2048//release)
    effective=min(release,q11(complement,word(data,0xb4f0)))
    delivered=q11(effective,inventory)
    command=sat16(max(0,demand-delivered)*2048//complement)
    if command:
        command=max(command,predict(data,0xb752,18,x,y,2,False),gain)
    inventory=sat16(inventory-delivered+q11(command,deposit))
    return command,inventory,1,x,deposit,complement,release,effective

def film_trial(data):
    f=Replay(data);rows=[]
    ref.require([data[a] for a in (0xb884,0xb6ce,0xb6cf,0xb704,0xb705)]==[1,1,1,0,0],"donor film options")
    for ect,air,p in product((0,1,64,128,200,255),(0,4000,0x3ff7,65535),(0,0x1000,0x2355,0x5000,65535)):
        dec(f,0xbe84,ect);pw(f,0x9b66,air)
        f.call(0x64ee0);f.call(0x64eb8)
        y,factor=film_inputs(data,ect,air)
        ck((w(f,0x9c68),w(f,0x9c64)),(y,factor),"film calibration indices")
        dec(f,0x9c97,ect);dec(f,0x9c72,0);pw(f,0x9ca0,p);pw(f,0xa790,90)
        set_words(f,0x9c74,[i*301 for i in range(8)]);set_bytes(f,0x9c88,[0]*8)
        inv=word_array(f,0x9c74);flags=[0]*8
        delay=table(data,0xb730,ect*16)
        for step,(idx,demand,rc) in enumerate(((2,300,0),(2,300,delay),(2,300,delay+1),(2,1200,delay+2),
                                (5,500,delay+3),(2,1200,delay+4),(2,100,delay+5),(5,65535,65535),
                                (2,0,65535),(2,0,65535),(5,400,65535))):
            pw(f,0x9b90,rc);reg(f,"D1",idx)
            before=inv[idx]
            expected,new,init,x,dep,comp,release,eff=film(data,demand,p,y,factor,90,rc,delay,flags[idx],before)
            actual=f.call(0x3fd1c,demand)&65535
            inv[idx]=new;flags[idx]=init
            ck(actual,expected,"film return")
            ck((word_array(f,0x9c74),byte_array(f,0x9c88)),(inv,flags),"film channel state")
            ck((w(f,0x9c84),w(f,0x9c70),b(f,0x9c72)),(x,delay,1),"film setup")
            if dep is not None:
                ck(tuple(w(f,a) for a in (0x9c6c,0x9c6e,0x9c90,0x9c6a)),(dep,comp,release,eff),"film fractions")
            rows.append(dict(ect=ect,air=air,map=p,step=step,channel=idx,ref_count=rc,demand=demand,
                    previous=before,deposit=dep,complement=comp,release=release,effective=eff,
                    command=actual,inventory=new,initialized=init))
    return rows

def delta(data,ect,current,previous,old_extra,gain,init):
    diff=clamp(current-(previous if init else current),-32768,32767)
    if diff<s16(word(data,0xb4ee)): return diff,0
    if diff<s16(word(data,0xb4ec)): diff=0
    value=diff*s16(gain)
    term=0 if value<0 else sat16(value//2048)
    return diff,sat16(term+q11(table(data,0xb4a8,ect*16),old_extra))

def delta_trials(data):
    f=Replay(data);rows=[]
    for ect,old,change,init in product((0,64,128,255),(0,600,65535),(-65535,-83,-82,-1,0,32,33,200,32768,65535),(0,1)):
        cur=clamp(old+change,0,65535)
        dec(f,0xbe84,ect);dec(f,0x9c38,0)
        f.call(0x65e0c);gain=table(data,0xb486,ect*16);ck(w(f,0x9c3a),gain,"initial delta gain")
        # periodic gain decay uses its own coolant table; two calls are enough
        # to verify both inactive and active branches.
        f.call(0x6477c);ck(w(f,0x9c3a),gain,"gain held")
        dec(f,0x9c38,1);f.call(0x6477c)
        gain=q11(gain,table(data,0xb4ca,ect*16));ck(w(f,0x9c3a),gain,"gain decay")
        prev=[0x1234+i for i in range(8)];ex=[0x456+i for i in range(8)];flags=[1]*8
        idx=3;prev[idx]=old;ex[idx]=600;flags[idx]=init
        set_words(f,0x9c54,prev);set_words(f,0x9c44,ex);set_bytes(f,0x9c3c,flags)
        reg(f,"D1",idx);f.call(0x5ac6c,cur)
        diff,extra=delta(data,ect,cur,old,600,gain,init)
        prev[idx]=cur;ex[idx]=extra;flags[idx]=1
        ck((s16(w(f,0x9c36)),w(f,0x9c34)),(diff,extra),"delta")
        ck((word_array(f,0x9c54),word_array(f,0x9c44),byte_array(f,0x9c3c)),(prev,ex,flags),"delta channel state")
        rows.append(dict(ect=ect,prior=old,current=cur,initialized=init,gain=gain,delta=diff,extra=extra))
    return rows

def command_model(f,idx):
    data=f.data
    base=65535 if not w(f,0x9b8c) else sat16(w(f,0x9b54)*5120//w(f,0x9b8c))
    scaled=q11(base,w(f,0xb4ae))&65535
    hist=word_array(f,0x9ae4);hist[idx]=scaled
    delay=w(f,0x9c70) if b(f,0x9c72) else table(data,0xb730,b(f,0x9c97)*16)
    cmd,inv,flag,*_=film(data,scaled,w(f,0x9ca0),w(f,0x9c68),w(f,0x9c64),w(f,0xa790),w(f,0x9b90),delay,b(f,0x9c88+idx),w(f,0x9c74+2*idx))
    diff,extra=delta(data,b(f,0xbe84),scaled,w(f,0x9c54+2*idx),w(f,0x9c44+2*idx),w(f,0x9c3a),b(f,0x9c3c+idx))
    total=sat16(cmd+extra)
    bank=[sat16(q11(total,w(f,a))) for a in (0x9b1e,0x9b20)]
    demand=[sat16(q11(bank[data[0xb3da+i]],word(data,0xb476+2*i))) if not b(f,0x9d4a) else bank[data[0xb3da+i]] for i in range(8)]
    src=data[0xb3e4+idx];target=data[0xb3ec+src]
    supp=0
    if b(f,0x9b10)>=data[0xb3f4]:
        charge=w(f,0x9b52 if data[0xb3e2] else 0x9b50)
        v=65535 if not w(f,0x9b8c) else sat16(charge*5120//w(f,0x9b8c))
        supp=max(0,(q11(v,w(f,0xb4ae))&65535)-hist[target])
    return dict(base=base,scaled=scaled,film=cmd,inventory=inv,init=flag,delta=diff,extra=extra,total=total,
                bank=bank,demand=demand,history=hist,supplemental=supp,source=src,target=target)

def check_command(f,idx,m):
    ck([w(f,a) for a in (0x9afa,0x9af4,0x9c34,0x9afc,0x9ae2)],
       [m[k] for k in ("base","film","extra","total","supplemental")],"whole command")
    ck((word_array(f,0x9af6,2),word_array(f,0x9afe),word_array(f,0x9ae4)),
       (m["bank"],m["demand"],m["history"]),"whole command arrays")
    ck((w(f,0x9c74+2*idx),b(f,0x9c88+idx),s16(w(f,0x9c36))),
       (m["inventory"],m["init"],m["delta"]),"whole command transient")

def command_trials(data):
    f=Replay(data);rows=[]
    for idx,mode,scale,div,case in product(range(8),(0,1,2),(0,1024,2048),(0,37632),(0,1,2)):
        ect=(0,128,255)[case];y,factor=film_inputs(data,ect,8000)
        for a,v in ((0x9a96,1),(0xaec8,1),(0x9d4a,mode),(0xbe84,ect),(0x9c97,ect),(0x9c72,0),(0x9b10,(0,10,255)[case])):
            dec(f,a,v)
        for a,v in ((0xaec4,idx),(0xb4ae,scale),(0x9b8c,div),(0x9b54,(120,9000,65535)[case]),
                    (0x9b50,2000),(0x9b52,3000),(0x9ca0,0x3000),(0x9c68,y),(0x9c64,factor),
                    (0xa790,90),(0x9b90,(0,81,1000)[case]),(0x9c3a,table(data,0xb486,ect*16)),
                    (0x9b1e,1600),(0x9b20,2600)):
            pw(f,a,v)
        for a,vs in ((0x9ae4,[100*i for i in range(8)]),(0x9c74,[500*i for i in range(8)]),
                     (0x9c44,[100]*8),(0x9c54,[800]*8)):
            set_words(f,a,vs)
        set_bytes(f,0x9c88,[case==2]*8);set_bytes(f,0x9c3c,[case!=0]*8)
        m=command_model(f,idx);f.call(0x2f0f4,end=0x2f2ee);check_command(f,idx,m)
        rows.append(dict(idx=idx,mode=mode,scale=scale,divisor=div,case=case,base=m["base"],
                         scaled=m["scaled"],film=m["film"],delta=m["delta"],extra=m["extra"],
                         total=m["total"],bank0=m["bank"][0],bank1=m["bank"][1],
                         commands=" ".join(map(str,m["demand"])),supplemental=m["supplemental"]))
    return rows

def cell_model(data,old,mode,rpm,map_word,qual,aux):
    if mode==0 and data[0xaaa2]&128:
        return (16 if aux else 17) if qual>4 else (18 if aux else 19)
    row,col=divmod(old,4) if old<16 else (3,0)
    while row<3 and s16(map_word-word(data,0xaa8e))>=s16(word(data,0xaa9c+row*2)): row+=1
    while row>0 and s16(map_word)<=s16(word(data,0xaa9a+row*2)-word(data,0xaa8e)): row-=1
    while col<3 and rpm-word(data,0xaa8c)>=word(data,0xaa96+col*2): col+=1
    while col>0 and rpm<=word(data,0xaa94+col*2)-word(data,0xaa8c): col-=1
    return row*4+col

def cell_trials(data):
    f=Replay(data);rows=[]
    for old,mode,case in product(range(20),(0,1,2),range(12)):
        # Exact thresholds and hysteresis edges; MAP axis is 9CA2 in donor.
        rpm=(0,4224,4225,4991,4992,7808,8576,10880,11648,16000,32767,65535)[case]
        p=(0,5018,5019,6041,6042,9728,10752,15872,16896,25000,0x300,0x4000)[case]
        qual=5 if case&1 else 0;aux=(case//2)&1
        for a,v in ((0x9d0a,old),(0x9d4a,mode),(0x9d63,qual),(0x9bc8,aux),(0x9a96,1),(0x9d14,0)):
            dec(f,a,v)
        pw(f,0x9a94,rpm);pw(f,0x9ca2,p);pw(f,0x9ca0,0x4000)
        pw(f,0x9d12,30);pw(f,0x9b16,2000);pw(f,0x9b18,2000);set_bytes(f,0x9d10,[0,0])
        expected=cell_model(data,old,mode,rpm,p,qual,aux)
        f.call(0x5c808)
        ck(b(f,0x9d0a),expected,"cell selector")
        if expected==old: ck(w(f,0x9d12),32,"cell residence")
        else: ck(w(f,0x9d12),0,"cell change")
        special=expected!=old and expected>=16 and old>=16
        ck(b(f,0x9d0e),int(special),"cell special transition")
        ck(byte_array(f,0x9d10,2),[int(special)]*2,"cell reset")
        rows.append(dict(old=old,mode=mode,rpm=rpm,map=p,qual=qual,aux=aux,cell=expected,
                         residence=w(f,0x9d12),reset=b(f,0x9d10)))
    return rows

def lt_step(data,old,st,rich,mode):
    threshold=word(data,0xaa82 if mode else 0xaa80)
    if rich and st<max(0,2048-threshold):
        return max(word(data,0xaa86 if mode else 0xaa88),old-word(data,0xaa8a))
    if not rich and st>min(4096,2048+threshold):
        return min(word(data,0xaa84),old+word(data,0xaa8a))
    return old

def lt_ramp(data,old,target,run):
    if not run: return 2048
    if old<target: return min(target,old+word(data,0xaa90))
    return max(target,old-word(data,0xaa92))

def learn_trials(data):
    f=Replay(data);rows=[]
    for cell,mode,case in product(range(20),(0,1),(0,1,2,3,4,5)):
        values=[(2000,2096),(1999,2097),(1800,2400),(1400,3072),(2048,2048),(3072,1434)][case]
        old=[1680 if case==3 else 2048,2560 if case==3 else 2048]
        set_words(f,0xbc2e,[2048]*40);set_words(f,0xbc2e+4*cell,old)
        dec(f,0x9d0a,cell);dec(f,0x9d4a,mode);set_words(f,0x9b16,values);set_bytes(f,0x9b28,[1,0])
        f.call(0x5ceb4)
        learned=[lt_step(data,o,v,i==0,mode) for i,(o,v) in enumerate(zip(old,values))]
        ck(word_array(f,0xbc2e+4*cell,2),learned,"LTFT learner")
        expected=[2048]*40;expected[cell*2:cell*2+2]=learned
        ck(word_array(f,0xbc2e,40),expected,"LTFT cell isolation")
        set_words(f,0x9d06,[1500,3000]);applied=[1500,3000]
        for i in range(4):
            run=int(i!=3);dec(f,0x9a96,run)
            f.call(0x60250);applied=[lt_ramp(data,o,t,run) for o,t in zip(applied,learned)]
            ck(word_array(f,0x9d06,2),applied,"LTFT ramp")
            rows.append(dict(cell=cell,mode=mode,case=case,step=i,running=run,st0=values[0],st1=values[1],
                             cell0=learned[0],cell1=learned[1],applied0=applied[0],applied1=applied[1]))
    return rows

def admit_trials(data):
    f=Replay(data);rows=[]
    base={0x9a96:1,0xae64:4,0xbb2f:0,0xbe84:180,0x9d7b:0,0xae69:0,0xb458:0,0xb784:0}
    for ix in range(23):
        bv=base.copy();wv={0x9ca2:10000,0x9ca4:1000,0x9a94:10000,0x9d12:104}
        changes=({}, {0x9a96:0},{0xae64:0},{0xae64:3},{0xbb2f:2},{0xbe84:134},{0xbe84:135},
                 {0xbe84:220},{0xbe84:221},{0xae69:1},{0x9ca2:4096},{0x9ca2:4097},
                 {0x9ca2:20479},{0x9ca2:20480},{0x9ca4:614},{0x9ca4:615},{0x9a94:25599},
                 {0x9a94:25600},{0x9d12:15},{0x9d12:16},{0x9d12:103},{0x9d12:104},{0x9d7b:1})[ix]
        for a,v in changes.items():
            (wv if a in wv else bv)[a]=v
        for a,v in bv.items(): dec(f,a,v)
        for a,v in wv.items(): pw(f,a,v)
        qualified=int(bv[0x9a96] and bv[0xae64]==4 and not bv[0xbb2f]&2 and
                      word(data,0xaa76)<wv[0x9ca2]<word(data,0xaa78) and wv[0x9ca4]>word(data,0xaa7a) and
                      data[0xaa74]<bv[0xbe84]<data[0xaa75] and wv[0x9a94]<word(data,0xaa7c) and
                      wv[0x9d12]>=16 and not bv[0xae69])
        f.call(0x5647e);ck((b(f,0x9d05),bool(b(f,0xb458)&8)),(qualified,bool(qualified)),"LTFT admit")
        rows.append(dict(case=ix,running=bv[0x9a96],loop=bv[0xae64],ect=bv[0xbe84],map=wv[0x9ca2],
                         vacuum=wv[0x9ca4],rpm=wv[0x9a94],residence=wv[0x9d12],
                         admitted=qualified,update_due=int(qualified and wv[0x9d12]>=word(data,0xaa7e))))
    return rows

def pid_byte(f,pid):
    g=Replay(f.data);g.cpu.mem_write(0xff0000,bytes(f.cpu.mem_read(0xff0000,65536)))
    reg(g,"A0",0xffdfe8);reg(g,"D1",0)
    ck(g.call(0x634c4,pid)&255,0,"trim PID byte type")
    return b(g,0xdfe8)

def bank_trials(data):
    f=Replay(data);rows=[]
    for loop,mode,blend,case in product((0,1,4),(0,1,2),(0,1),range(8)):
        st=[(1434,3072),(2048,2048),(1800,2200),(3072,1434),(1434,1434),(3072,3072),(2048,2048),(2000,2100)][case]
        prop=[(-300,300),(0,0),(100,-100),(2000,-2000),(-4096,-100),(4096,100),(0,0),(32,-32)][case]
        lt=[1700,2300];disabled=[int(case==6),int(case==7)]
        for a,v in ((0xae64,loop),(0x9d4a,mode),(0x9d76,blend),(0xa65a,0),(0xa78e,0),(0x9b2e,0),
                    (0xa5b0,0),(0xa5b1,0),(0xae69,0)):
            dec(f,a,v)
        set_words(f,0x9d06,lt);set_words(f,0x9b3a,st);set_words(f,0x9b3e,[v&65535 for v in prop])
        set_bytes(f,0x9d10,[0,0])
        # 0542FA's caller-frame arguments live relative to A1. Place
        # them below the stack frame but outside the callee's stack use.
        frame=0xffd100
        dec(f,0xd100-11,0);set_bytes(f,0xd100-6,disabled)
        for i in range(2):
            reg(f,"A1",frame);f.call(0x542fa,i)
        for i in range(2):
            off=not loop or disabled[i]
            a=2048 if off else st[i];p=0 if off else prop[i]
            applied=clamp(a+p,0,4096)
            long=max(2048,lt[i]) if mode==2 or blend else lt[i]
            ck((b(f,0x9b22+i),w(f,0x9b16+2*i),s16(w(f,0x9b12+2*i)),w(f,0x9b1a+2*i),w(f,0x9b1e+2*i)),
               (int(off),a,p,applied,q11(applied,long)),"bank factor")
        pids=[pid_byte(f,p) for p in (6,7,8,9)]
        expected=[min(255,w(f,0x9b18)//16),min(255,(max(2048,lt[1]) if mode==2 or blend else lt[1])//16),
                  min(255,w(f,0x9b16)//16),min(255,(max(2048,lt[0]) if mode==2 or blend else lt[0])//16)]
        ck(pids,expected,"standard trim PIDs")
        rows.append(dict(loop=loop,mode=mode,blend=blend,case=case,st0=w(f,0x9b16),st1=w(f,0x9b18),
                         p0=s16(w(f,0x9b12)),p1=s16(w(f,0x9b14)),lt0=lt[0],lt1=lt[1],
                         factor0=w(f,0x9b1e),factor1=w(f,0x9b20),
                         pid06=pids[0],pid07=pids[1],pid08=pids[2],pid09=pids[3]))
    return rows

def normal_o2_model(data,s):
    # Non-idle, separate front sensors, no special selection/override.
    # Explicitly model the stock parent and its cell/trim callees.
    aw=s[0x9b66];i=table(data,0xaac0,min(aw,0x6666)*32//41)//8
    s[0x9b30]=i;s[0x9b2f]=0
    was_closed=s[0x9d0d]
    closed=int(s[0x9c9c]<data[0xaa94])
    changed=int(closed!=was_closed);s[0x9d0d]=closed;s[0x9d14]=changed
    for j in range(2):
        k=2*j
        raw=s[0xabd6+j]
        target=table(data,0xabaa if j==0 else 0xabbc,i)
        oldrich=s[0x9b28+j]
        rich=int(raw*256>target)
        if rich!=oldrich: s[0x9b26+j]=(s[0x9b26+j]+1)&255
        s[0x9b28+j]=rich;s[0x9b4c+j]=raw;s[0x9b24+j]=0
        s[0x9b2a+k]=target
        filtered=rounded_blend(target if s[0x9b22+j] else s[0x9b42+k],raw*256,
                                 table(data,0xac32 if j==0 else 0xac44,i))
        s[0x9b42+k]=filtered
        if filtered!=target:s[0x9b4a+j]=int(filtered>target)
        error=min(0x6000,abs(filtered-target));s[0x9b46+k]=error
        prop=min(4096,q11(table(data,0xac06,i),table(data,0xac18,error//8)))
        if s[0xae64]!=4: prop=q11(prop,word(data,0xac04))
        s[0x9b3e+k]=(-prop if rich else prop)&65535
        period=sat16(q11(table(data,0xab6c,i),table(data,0xab7e,error//8)))
        s[0x9b36+k]=period
        age=sat16((0 if s[0x9b22+j] else s[0x9b32+k])+2)
        old=s[0x9b16+k];candidate=old
        if age>=period and rich==s[0x9b4a+j]:
            age=0
            if rich: candidate=max(word(data,0xaba2),old-word(data,0xaba0))
            else: candidate=min(word(data,0xaba4),old+word(data,0xaba0))
        s[0x9b32+k]=age
        if ((not closed and changed and candidate<word(data,0xab6a)) or
            (candidate<2048 and (s[0xae64]==2 or (s[0xae64]==1 and s[0x9b8e]>word(data,0xaba6)))) or
            (candidate>2048 and s[0xae64]==1 and s[0x9b8e]<word(data,0xaba8))): candidate=2048
        s[0x9b3a+k]=candidate
    old=s[0x9d0a]
    cell=cell_model(data,old,s[0x9d4a],s[0x9a94],s[0x9ca2],s[0x9d63],s[0x9bc8])
    special=old!=cell and old>=16 and cell>=16
    reset=old!=cell and (changed or (special and all(s[a]<word(data,0xaaa6) for a in (0x9b16,0x9b18))))
    if reset:s[0x9d10]=s[0x9d11]=1
    s[0x9d0a]=cell;s[0x9d0e]=int(special)
    s[0x9d12]=(s[0x9d12]+2)&65535 if old==cell else 0
    for j in range(2):
        k=j*2
        s[0x9d06+k]=lt_ramp(data,s[0x9d06+k],s[0xbc2e+4*cell+k],1)
        off=not s[0xae64] or s[0x9d10+j]
        if s[0xae64]:s[0x9d10+j]=0
        s[0x9b22+j]=int(bool(off))
        s[0x9b16+k]=2048 if off else s[0x9b3a+k]
        s[0x9b12+k]=0 if off else s[0x9b3e+k]
        applied=clamp(s[0x9b16+k]+s16(s[0x9b12+k]),0,4096)
        s[0x9b1a+k]=applied
        l=s[0x9d06+k]
        if s[0x9d4a]==2 or s[0x9d76]:l=max(l,2048)
        s[0x9b1e+k]=q11(applied,l)
    return s

O2_BYTES={0x9b2f,0x9b24,0x9b25,0x9b26,0x9b27,0x9b28,0x9b29,0x9b4c,0x9b4d,0x9b22,0x9b23,
          0x9b4a,0x9b4b,0x9d0a,0x9d0d,0x9d14,0x9d0e,0x9d10,0x9d11,0x9c9c,0xae64,0x9d4a,
          0x9d63,0x9bc8,0x9d76,0xabd6,0xabd7}
def write_state(f,s):
    for a,v in s.items(): f.put(a,v,1 if a in O2_BYTES else 2)
def compare_state(f,s,label):
    for a,v in s.items(): ck(f.read(a,1 if a in O2_BYTES else 2),v,f"{label} {a:04X}")

def o2_trials(data):
    f=Replay(data);rows=[]
    for loop,air,case in product((0,1,2,4),(0,5000,0x6666),(0,1,2)):
        s={a:0 for a in O2_BYTES}
        for a in (0x9b30,0x9b66,0x9d12,0x9a94,0x9ca2,0x9b8e):
            s[a]=0
        for a in (0x9b2a,0x9b42,0x9b46,0x9b3e,0x9b36,0x9b16,0x9b32,0x9b3a,0x9d06,0x9b12,0x9b1a,0x9b1e):
            s[a]=s[a+2]=0
        for a in (0x9b16,0x9b1a,0x9b1e,0x9d06):s[a]=s[a+2]=2048
        s.update({0xae64:loop,0x9b66:air,0x9d4a:1,0x9a94:8000,0x9ca2:0x4000,
                  0x9b22:1,0x9b23:1,0x9b8e:4096,0x9d0a:3,0x9c9c:20})
        for i in range(40): s[0xbc2e+2*i]=1800+10*i
        write_state(f,s)
        for a,v in ((0x9a96,1),(0xa65a,0),(0xa5b0,0),(0xa5b1,0),(0xa5b3,0),(0xae69,0),
                    (0xa78e,0),(0x9d49,0),(0x9d4c,0),(0xbe84,180),(0x9b4e,0)):
            dec(f,a,v)
        for a,v in ((0x9ca0,0x4000),(0x9a8e,0x2000),(0xa286,0)):pw(f,a,v)
        for i in range(100):
            raw0=(0,255,110)[case] if i<50 else (255,0,80)[case]
            raw1=(255,0,80)[case] if i<50 else (0,255,110)[case]
            inputs={0xabd6:raw0,0xabd7:raw1,0x9c9c:0 if 70<=i<80 else 20,
                    0x9a94:8000 if i<72 else 13000}
            s.update(inputs);write_state(f,inputs)
            normal_o2_model(data,s);f.call(0x2e80c);compare_state(f,s,f"normal O2 loop={loop} air={air} case={case} step={i}")
            if i in (0,1,2,9,19,29,39,49,50,51,59,69,70,71,72,79,80,89,99):
                rows.append(dict(loop=loop,air=air,case=case,step=i,raw0=raw0,raw1=raw1,cell=s[0x9d0a],
                                 target0=s[0x9b2a],target1=s[0x9b2c],filter0=s[0x9b42],filter1=s[0x9b44],
                                 st0=s[0x9b16],st1=s[0x9b18],p0=s16(s[0x9b12]),p1=s16(s[0x9b14]),
                                 lt0=s[0x9d06],lt1=s[0x9d08],factor0=s[0x9b1e],factor1=s[0x9b20]))
    return rows

def rear_trials(data):
    f=Replay(data);rows=[]
    ref.require(data[0xb023]==data[0xb027]==1 and data[0xb028]==0 and data[0xb022]==1,"rear options")
    # Stored bias application with rear-learning admission inactive;
    # no claim that the supplied bias cells were learned in these trials.
    for ect,raw,offset in product((0,146,147,200),(0,1,100,250,255),(-17,0,17)):
        dec(f,0xae64,0);dec(f,0xbe84,ect);dec(f,0x9b2f,1);pw(f,0x9b30,0)
        dec(f,0xabec,0);dec(f,0xabed,0)
        set_bytes(f,0x99bb,[raw,255-raw,raw,255-raw])
        set_words(f,0xabda,[10000,30000]);set_bytes(f,0xabee,[0,0]);set_bytes(f,0xabf0,[0,0])
        set_words(f,0xbd58,[offset&65535]*18)
        set_words(f,0x9b16,[2048,2048]);set_bytes(f,0x9b22,[1,1])
        f.call(0x3a900)
        want=[clamp(raw-offset,0,255),clamp(255-raw-offset,0,255)] if ect>=data[0xb032] else [raw,255-raw]
        filt=[rounded_blend(10000,raw*256,word(data,0xb030)),
              rounded_blend(30000,(255-raw)*256,word(data,0xb030))]
        ck(byte_array(f,0xabd6,2),want,"upstream bias")
        ck(word_array(f,0xabda,2),filt,"rear filter")
        rows.append(dict(ect=ect,raw_B2S1=raw,raw_B1S1=255-raw,bias=offset,
                         corrected_B2S1=want[0],corrected_B1S1=want[1],rear0=filt[0],rear1=filt[1]))
    return rows

def loop_trials(data):
    f=Replay(data);rows=[]
    for run,ect,wait,ready,case in product((0,1),(0,1,128,129,253,254,255),(0,2),(0,1),range(7)):
        # Synthetic operational state, not a cold-start time model.
        # Raw O2=0 is outside the voltage window, so an existing ready
        # latch is retained and a fresh one needs more than this call.
        for a,v in ((0x9a96,run),(0xbe84,ect),(0x9d51,1),(0xae72,0),(0xae68,0),
                    (0x9d4a,0),(0x9d76,0),(0x9d4b,0),(0x9d48,0),(0xbb2f,0),
                    (0xb458,0),(0xb787,0),(0xa54e,0),(0xba20,0),(0x99bb,0),(0x99bc,0)):
            dec(f,a,v)
        set_bytes(f,0xae62,[ready,ready]);set_bytes(f,0xae6e,[0,0])
        set_words(f,0xae6a,[0,0]);set_words(f,0xbe88,[0,0])
        pw(f,0xae70,wait);f.put(0x9d20,0,4)
        changes=({}, {0x9d4a:2},{0x9d76:1},{0x9d4b:1},{0x9d48:1},{0xbb2f:2},{0xba20:32})[case]
        for a,v in changes.items():dec(f,a,v)
        if not run or not ready or case: mode=0
        elif not wait: mode=4 if ect>=data[0xb01a] else 3 if ect>=data[0xb019] else 2
        else: mode=1 if ect>=data[0xb018] else 0
        f.call(0x4493e);ck(b(f,0xae64),mode,"loop mode")
        rows.append(dict(running=run,ect=ect,wait=wait,ready=ready,case=case,mode=mode))
    return rows

def ready_trials(data):
    f=Replay(data);rows=[]
    for idx,mode,raw,old,counter,wait in product((0,1),(0,1),(0,100,255),(0,1),(0,1),(0,2)):
        dec(f,0x9d51,1);dec(f,0xae68,1);dec(f,0x9d4a,mode)
        dec(f,0x99bb+idx,raw);dec(f,0xae62+idx,old);dec(f,0xae6e+idx,counter)
        pw(f,0xbe88+2*idx,wait);pw(f,0xae6a+2*idx,0)
        x=2*mode+old
        outside=not data[0xafee+x]<=raw<=data[0xaff2+x]
        ready=old
        if outside: wait=word(data,0xafec);counter=(counter+1)&255
        elif not wait: ready=0
        else: wait=max(0,wait-2)
        if ready: counter=0
        elif counter>=data[0xb020]:ready=1
        f.call(0x56e64,idx)
        ck((b(f,0xae62+idx),b(f,0xae6e+idx),w(f,0xbe88+2*idx)),(ready,counter,wait),"O2 readiness")
        rows.append(dict(bank_index=idx,mode=mode,raw=raw,old=old,outside=int(outside),ready=ready,count=counter,wait=wait))
    return rows

class TransientBoot(AirBoot):
    def __init__(self,*args):
        super().__init__(*args);self.pending_command=None;self.checked=0;self.rows=[]
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x2f0f4 and b(self,0x9a96) and b(self,0xaec8):
            idx=w(self,0xaec4)
            self.pending_command=(idx,command_model(self,idx))
        elif pc==0x2f2ee:
            ref.require(self.pending_command is not None,"cold command entry")
            idx,m=self.pending_command
            check_command(self,idx,m)
            self.checked+=1;self.pending_command=None
            self.rows.append(dict(period=w(self,0x8082),event_count=w(self,0x9b90),channel=idx,
                scale=w(self,0xb4ae),base=m["base"],scaled=m["scaled"],film=m["film"],extra=m["extra"],
                total=m["total"],bank0=m["bank"][0],bank1=m["bank"][1],supplemental=m["supplemental"]))

def boot_trials(data):
    rows=[]
    for period,p,t,count in ((1000,128,96,30),(2000,100,80,40),(425,80,112,25)):
        f=TransientBoot(data,p,t);f.boot()
        for _ in range(18):f.advance()
        f.capture_period=period;f.capture_delta=count
        for i in range(1,19):
            f.reference_event(period,0x10+i);f.advance()
        ref.require(f.pending_command is None and f.checked==13,"stock cold command coverage")
        ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,"stock ROM unchanged")
        rows.extend(f.rows)
    return rows

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    reports=run(a.image.read_bytes())
    if a.emit: a.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if a.emit: (a.emit/name).write_text(content)
        else: ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"transient_{name}.csv":ref.table(fn(data)) for name,fn in (
        ("film",film_trial),("delta",delta_trials),("command",command_trials),
        ("cell",cell_trials),("learn",learn_trials),("admit",admit_trials),("bank",bank_trials),
        ("o2",o2_trials),("rear",rear_trials),("loop",loop_trials),("ready",ready_trials),("boot",boot_trials))}

if __name__=="__main__": main()
