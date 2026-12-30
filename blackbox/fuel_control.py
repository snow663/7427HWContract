"""Exact-donor offline fuel ratio, enrichment and deceleration replay."""
import argparse
import hashlib
from itertools import product
from pathlib import Path

import reference as ref
from actuator_path import Replay, word, table
from airflow import AirBoot, sat16, s16
from grids import predict

CURVES=((0xb124,0x9b98,2),(0xb162,0x9b96,2),(0xb184,0x9b9a,2),
        (0xb1a6,0x9b9e,2),(0xb232,0x9ba4,1),(0xb244,0x9baa,1),
        (0xb1c8,0x9ba8,2),(0xb1ea,0x9bac,2))
BYTE={0xbe84,0x9a96,0x9bc0,0x9ba3,0xaf88,0x9d4a,0x9d63,0x9ba2,
      0x9c9c,0xa893,0xb459,0x9d4b,0x9d76,0xae64,0xae69,0x9bc6,
      0x9bc1,0x98d0,0x98cc,0x9d49,0xa872,0xbb2e,0xbb2f,0xba8a,
      0xaf90,0xa880,0x9d44,0x9d46,0x9d4e,0xa894}
def put(f,s):
    for a,v in s.items():
        f.put(a,int(v),1 if a in BYTE else 2)

def check(f,s,tag):
    for a,v in s.items():
        actual=f.read(a,1 if a in BYTE else 2)
        ref.require(actual==v,f"{tag} {a:04X}: {actual} != {v}")

def byte_curve(data,base,index):
    i,t=divmod(index,256)
    a,b=data[base+i:base+i+2]
    delta=(b-a)*t
    return a+((-1 if delta<0 else 1)*((abs(delta)+128)//256))

def curves(data,ect):
    return {a:(table if n==2 else byte_curve)(data,b,ect*16) for b,a,n in CURVES}

def base(data,ect,map_word):
    return predict(data,0xb256,18,(max(0x1000,min(0x5000,map_word))-0x1000)//8,ect*16,2,False)

def coolant_trials(data):
    f=Replay(data); rows=[]
    for ect in range(256):
        put(f,{0xbe84:ect})
        f.call(0x5f3de)
        c=curves(data,ect)
        check(f,c,"coolant")
        for p in (0,0x1000,0x1abc,0x3000,0x5000,0xffff):
            put(f,{0x9ca0:p})
            b=base(data,ect,p)
            ref.require(f.call(0x61800)&65535==b,"base mixture")
            rows.append(dict(ect=ect,map=p,base=b,**{f"{a:04X}":v for a,v in c.items()}))
    return rows

def decay(data,s):
    if not s[0x9a96]:
        s.update({0x9b9c:s[0x9b9e],0x9b94:0,0x9b92:word(data,0xb3be)})
        return
    if s[0xbe84]<data[0xb3ba]:
        if s[0x9d63]>4:
            if s[0x9b9c]<=word(data,0xb3bc): return
        elif s[0x9b92]:
            s[0x9b92]-=1
            return
    threshold=(sat16(table(data,0xb146,min(s[0x9b66],0x428f)*256//0x51f)*s[0x9b98]//2048)
               if s[0x9ba2] else s[0x9b96])
    if s[0x9b94]>=threshold:
        s.update({0x9ba2:1,0x9b94:0,0x9b9c:(s[0x9b9c]*s[0x9b9a])//2048})
    else:
        s[0x9b94]+=1

def reference_update(data,s):
    run=s[0x9a96]
    if run:
        s[0x9b90]=sat16(s[0x9b90]+1)
    else:
        s[0x9b90]=0
        s[0x9bbe]=word(data,0xb3c4) if s[0x9bc0] else sat16(s[0x9bbe]+1)
    s[0x9bc0]=run
    v=sat16(base(data,s[0xbe84],s[0x9ca0])+s[0x9b9c])
    if not run:
        s.update({0x9ba6:s[0x9ba8],0x9ba3:1})
    elif s[0x9b90]>=s[0x9ba4]:
        if s[0x9ba3]>=data[0xb3c0]:
            s.update({0x9ba3:1,0x9ba6:sat16(s[0x9ba6]-word(data,0xb3c2))})
        else: s[0x9ba3]+=1
    if run and s[0x9b90]>=s[0x9baa]:
        v=sat16(v+(1 if s[0xbe84]<=data[0xb3b6] else -1)*s[0x9ba6])
    if run and s[0xaf88]: v=sat16(v+word(data,0xb3b8))
    s[0x9ba0]=v if s[0x9d4a] else max(v,s[0x9bac])

def initial(data,ect,p):
    return {**curves(data,ect),0xbe84:ect,0x9ca0:p,0x9a96:0,0x9b90:0,
            0x9bc0:0,0x9bbe:0,0x9b9c:0,0x9ba3:0,0x9ba6:0,0xaf88:0,
            0x9d4a:0,0x9ba0:0,0x9b94:0,0x9b92:0,0x9ba2:0,0x9d63:0,0x9b66:0x1800}

def enrichment_trials(data):
    f=Replay(data); rows=[]
    for ect,p,mode in product((0,1,64,128,255),(0x1800,0x4800),(0,1)):
        s=initial(data,ect,p);s[0x9d4a]=mode
        put(f,s)
        for i in range(161):
            stimuli={0x9a96:int(0<i<150),0x9d63:5 if i%4==0 else 0,
                     0xaf88:int(30<=i<48)}
            s.update(stimuli);put(f,stimuli)
            f.call(0x5b9ce);decay(data,s);check(f,s,"decay")
            f.call(0x5be48);reference_update(data,s);check(f,s,"reference")
            if i in (0,1,2,8,16,30,47,64,80,96,128,149,150,160):
                rows.append(dict(ect=ect,map=p,mode=mode,event=i,running=s[0x9a96],
                    afterstart=s[0x9b9c],ref_count=s[0x9b90],decay_count=s[0x9b94],
                    offset=s[0x9ba6],offset_count=s[0x9ba3],base_plus=s[0x9ba0],
                    minimum=s[0x9bac],special=s[0xaf88]))
    return rows

def decay_boundaries(data):
    f=Replay(data);rows=[]
    for ect,started,air,delta in product((0,1,64,128,255),(0,1),(0,0x1800,0x428f),(-1,0,1)):
        s=initial(data,ect,0x3000)
        s.update({0x9a96:1,0x9d63:5,0x9b9c:s[0x9b9e],0x9ba2:started,0x9b66:air})
        th=(sat16(table(data,0xb146,air*256//0x51f)*s[0x9b98]//2048)
            if started else s[0x9b96])
        s[0x9b94]=sat16(th+delta)
        put(f,s);before=s[0x9b9c]
        f.call(0x5b9ce);decay(data,s);check(f,s,"decay threshold")
        rows.append(dict(worker="periodic",ect=ect,started=started,air=air,threshold=th,delta=delta,
                         before=before,after=s[0x9b9c],counter=s[0x9b94]))
    for ect,offset,delta in product((0,1,64,128,255),(0,63,64,129,65535),(-1,0,1)):
        s=initial(data,ect,0x3000)
        s.update({0x9a96:1,0x9ba3:8,0x9b90:max(0,s[0x9ba4]+delta-1),0x9ba6:offset})
        put(f,s)
        f.call(0x5be48);reference_update(data,s);check(f,s,"offset threshold")
        rows.append(dict(worker="reference",ect=ect,started="",air="",threshold=s[0x9ba4],delta=delta,
                         before=offset,after=s[0x9ba6],counter=s[0x9ba3]))
    return rows

def load_trials(data):
    f=Replay(data);rows=[]
    for case,counter in product(range(8),(0,1,10,20,255)):
        s={0x9a94:0x5000,0x9c9c:255,0xbe84:200,0x9b66:0x3500,0xa894:counter,0x9d4b:0}
        s.update(({}, {0x9a94:0x3400},{0x9c9c:230},{0xbe84:160},{0x9b66:0x251f},
                  {0x9a94:0x8000},{0x9b66:0xffff},{0x9a94:0x3401,0x9c9c:231,0xbe84:161,0x9b66:0x2520})[case])
        put(f,s)
        for i in range(4):
            if (s[0x9a94]>word(data,0xaa00) and s[0x9c9c]>data[0xaa03] and
                    s[0xbe84]>=data[0xaa04] and s[0x9b66]>word(data,0xaa06)):
                if not s[0xa894]: s[0x9d4b]=1
                else:
                    x=max(0,min(0x900,(s[0x9b66]-0x147b)*256//0x51f))
                    y=max(0,min(0x300,s[0x9a94]//16-0x300))
                    s[0xa894]=max(0,s[0xa894]-predict(data,0xaa08,10,x,y,1,False))
            else:
                s[0x9d4b]=0
                if s[0xa894]<data[0xaa02]: s[0xa894]+=1
            f.call(0x56f7a);check(f,s,"heavy load")
            rows.append(dict(case=case,initial=counter,step=i,rpm=s[0x9a94],tps=s[0x9c9c],
                ect=s[0xbe84],air=s[0x9b66],counter=s[0xa894],active=s[0x9d4b]))
    return rows

def mode_trials(data):
    f=Replay(data);rows=[]
    for run,pe,tps,vss in product((0,1),(0,1),(0,4,5,255),(0,512,513,65535)):
        s={0x9a96:run,0xa893:pe,0x9c9c:tps,0x9a8e:vss,0xb459:0x55}
        put(f,s);f.call(0x622d4)
        mode=2 if run and pe else int(tps>data[0xa9fc] or vss>word(data,0xa9fe))
        check(f,{0x9d4a:mode,0xb459:0x55|(0x80 if mode==0 else 0)},"mode")
        rows.append(dict(running=run,load_request=pe,tps=tps,vss=vss,mode=mode))
    return rows

def ramp(data,s):
    if s[0x9d4a]!=2:
        s.update({0x9bb2:0,0x9bb4:0,0x9bb0:s[0x9b8e],0x9bae:s[0x9b8e]})
        return
    x=s[0x9c9c]*128//13
    if s[0x9bb4]: s[0x9bb4]-=1
    else:
        s[0x9bb4]=word(data,0xc6f6)
        s[0x9bb2]=min(2048,s[0x9bb2]+table(data,0xc6e0,x))
    target=max(0,table(data,0xc6a0,min(0x8000,s[0x9a94])//8)-table(data,0xc6c2,x))
    ref.require(word(data,0xc6da)==0,"donor optional correction")
    s[0x9bae]=s[0x9bb0]+max(0,target-s[0x9bb0])*s[0x9bb2]//2048

def mixture(data,s):
    decay(data,s);ramp(data,s)
    if s[0x9d4b]:
        if s[0x9bba]: s[0x9bba]-=1
        else:
            s[0x9bba]=word(data,0xb3ce)
            s[0x9bbc]=min(2048,s[0x9bbc]+word(data,0xb3cc))
        target=table(data,0xb3d0,max(0,min(0x400,s[0x9a94]//16-512)))
        s[0x9bb6]=sat16(s[0x9bb8]+max(0,target-s[0x9bb8])*s[0x9bbc]//2048)
    else: s.update({0x9bba:0,0x9bbc:0,0x9bb8:s[0x9b8e],0x9bb6:s[0x9b8e]})
    if s[0x9d76]:
        if not s[0x9bc6]:
            s.update({0x9bc6:1,0x9bc2:s[0x9b8e]})
        target=max(table(data,0xb388,min(s[0x9b66],0x6666)*256//0x51f),s[0x9ba0])
        if s[0x9d4a]==2: target=max(target,s[0x9bae])
        if s[0x9d4b]: target=max(target,s[0x9bb6])
        delta=(target-s[0x9bc2])*word(data,0xb3c8)
        v=s[0x9bc2]+(-1 if delta<0 else 1)*((abs(delta)+128)//256)
        s[0x9bc2]=v
    elif s[0xae64]==4:
        s[0x9bc6]=0
        v=sat16(4096+s[0x9b9c]) if data[0xb3ca] else 4096
    else:
        s[0x9bc6]=0
        v=s[0x9ba0]
        if s[0x9d4a]==2:
            v=s[0x9bae] if s[0x9bc1]==4 else max(v,s[0x9bae])
        if s[0x9d4b]: v=max(v,s[0x9bb6])
    if s[0xae69]:
        a=s16(s[0xa942]*4)
        s[0xa554]=sat16(4096+(-1 if a<0 else 1)*(abs(a)//5))
        v=s[0xa554]
    v=max(v,word(data,0xb3b2))
    if not s[0x98d0] and not s[0x98cc] and s[0x9ba6]<word(data,0xb22e):
        s[0x9bc4]=table(data,0xb20c,s[0xbe84]*16)
    elif s[0x98cc]: s[0x9bc4]=sat16(s[0x9bc4]-word(data,0xb230))
    else: s[0x9bc4]=0
    v=sat16(v+s[0x9bc4])
    s[0x9b8e]=v
    if s[0x9d4a]!=2 and not s[0x9d76] and not s[0x9d4b]: s[0x9bc1]=s[0xae64]
    s[0x9b8c]=sat16(word(data,0xb3b4)*4096//v) if v else 65535

def mixture_trials(data):
    f=Replay(data);rows=[]
    for ect,mode,heavy,blend,ae in product((0,80,200),(0,1,2),(0,1),(0,1),(0,4)):
        s=initial(data,ect,0x3000)
        s.update({0x9a96:1,0x9d4a:mode,0x9d4b:heavy,0x9d76:blend,0xae64:ae,0xae69:0,
                  0x9b8e:4096,0x9b8c:0,0x9ba0:base(data,ect,0x3000),0x9b9c:s[0x9b9e],
                  0x9bb0:4096,0x9bb2:0,0x9bb4:0,0x9bae:4096,0x9bb8:4096,
                  0x9bb6:4096,0x9bba:0,0x9bbc:0,0x9bc1:0,0x9bc2:0,0x9bc6:0,
                  0x9bc4:0,0x98d0:0,0x98cc:0,0xa942:0,0xa554:0,0x9c9c:200,
                  0x9a94:0x5000,0x9a8e:0x2000})
        put(f,s);f.put(0x9d20,0,4)
        for i in range(12):
            stimuli={0x9c9c:(i*37)%256,0x9a94:0x2800+i*0x500,0x98cc:int(i>=5),
                     0xae69:int(i in (9,10)),0xa942:(-1200 if i==9 else 2400)&65535}
            s.update(stimuli);put(f,stimuli)
            f.call(0x48bf0);mixture(data,s);check(f,s,"mixture")
            rows.append(dict(ect=ect,mode=mode,heavy=heavy,blend=blend,AE64=ae,event=i,
                             rpm=s[0x9a94],tps=s[0x9c9c],base=s[0x9ba0],afterstart=s[0x9b9c],
                             PE=s[0x9bae],heavy_ratio=s[0x9bb6],blend_ratio=s[0x9bc2],
                             extra=s[0x9bc4],ratio=s[0x9b8e],divisor=s[0x9b8c]))
    return rows

def dfco(data,s):
    old=s[0x9d49];alt=s[0xa872];rpm=s[0x9a94];p=s[0x9ca0]
    threshold=data[0xaf24 if old else 0xaf25] if alt else byte_curve(data,0xaf00 if old else 0xaef2,min(rpm//8,0xd00))
    open_tps=s[0x9c9c]>=threshold
    transient=open_tps and not s[0xbb2e]&16
    dp=max(0,p-s[0xa888]) if transient else 0
    dr=max(0,s[0xa886]-rpm) if transient else 0
    no_map_gate=s[0xaf90]&0x28 and s[0xa880]
    bits=sum((1<<i) for i,b in enumerate((
        dp>=word(data,0xaf10) and not s[0xbb2f]&2,
        not no_map_gate and p>=word(data,(0xaf2a if alt else 0xaee8)+2*old),
        dr>=word(data,0xaf0e),rpm<=word(data,(0xaf2e if alt else 0xaeec)+2*old),
        s[0x9a8e]<=word(data,0xaee0+2*old),s[0xbe84]<=data[0xaf1c if alt else 0xaede],
        open_tps,s[0x9d63]>4)) if b)
    sudden=bool(bits&5)
    other=sudden or rpm<=word(data,0xaef0) or s[0x9d63]>4
    eligible=not(bits or other or s[0xbb2f]&2 or s[0xbb2e]&16 or s[0xba8a]&64)
    new=int(eligible and not s[0xa882] and not s[0xa884])
    if not eligible: s[0xa882]=word(data,0xaee4)
    elif not new: s[0xa882]=sat16(s[0xa882]-2)
    s[0xa884]=sat16((word(data,0xaee6) if old and not new else s[0xa884])-2)
    s.update({0x9d49:new,0xa880:int(eligible),0x9d44:bits,0x9d4e:int(sudden),
              0x9d46:int(other),0xa888:p,0xa886:rpm})

def dfco_trials(data):
    ref.require(data[0x148ed]==0 and data[0xaf12]==0,"donor DFCO options")
    f=Replay(data);rows=[]
    for old,alt,case in product((0,1),(0,1),range(15)):
        s={0x9d49:old,0xa872:alt,0x9a94:12000,0x9a8e:6000,0x9ca0:3000,0x9c9c:0,
           0xbe84:255,0xa888:3000,0xa886:12000,0x9d63:0,0xbb2e:0,0xbb2f:0,0xba8a:0,
           0xaf90:0,0xa880:0,0xa882:0,0xa884:0,0x9d44:0,0x9d4e:0,0x9d46:0}
        changes=({}, {0x9c9c:255},{0xbe84:107},{0x9a8e:3500},{0x9a94:6000},
                 {0x9ca0:7000},{0x9d63:5},{0xbb2e:16},{0xbb2f:2},{0xba8a:64},
                 {0x9c9c:255,0xa886:13000},{0x9c9c:255,0x9ca0:30000},
                 {0xaf90:8,0xa880:1,0x9ca0:7000},{0xa882:4},{0xa884:4})
        s.update(changes[case]);put(f,s)
        for i in range(4):
            f.call(0x411c0);dfco(data,s);check(f,s,"DFCO")
            rows.append(dict(old=old,alternate=alt,case=case,step=i,rpm=s[0x9a94],vss=s[0x9a8e],
                tps=s[0x9c9c],ect=s[0xbe84],map=s[0x9ca0],reasons=s[0x9d44],
                transient=s[0x9d4e],inhibit=s[0x9d46],eligible=s[0xa880],request=s[0x9d49],
                entry_timer=s[0xa882],exit_timer=s[0xa884]))
    return rows

def dfco_sequence(data):
    f=Replay(data);rows=[]
    s={0x9d49:0,0xa872:0,0x9a94:12000,0x9a8e:6000,0x9ca0:3000,0x9c9c:255,
       0xbe84:200,0xa888:3000,0xa886:12000,0x9d63:0,0xbb2e:0,0xbb2f:0,0xba8a:0,
       0xaf90:0,0xa880:0,0xa882:0,0xa884:0,0x9d44:0,0x9d4e:0,0x9d46:0}
    put(f,s)
    for i in range(650):
        tps=255 if i in (0,245) else 0
        s[0x9c9c]=tps;put(f,{0x9c9c:tps})
        f.call(0x411c0);dfco(data,s);check(f,s,"DFCO sequence")
        rows.append(dict(step=i,tps=tps,eligible=s[0xa880],request=s[0x9d49],
                         entry_timer=s[0xa882],exit_timer=s[0xa884],reasons=s[0x9d44]))
    ref.require(rows[240]["request"]==0 and rows[241]["request"]==1 and
                rows[245]["request"]==0 and rows[645]["request"]==1,"DFCO full countdown")
    return rows

class FuelBoot(AirBoot):
    def __init__(self,*args):
        import unicorn as uc
        super().__init__(*args)
        self.event=0;self.transitions=[]
        self.cpu.hook_add(uc.UC_HOOK_MEM_WRITE,self.record_fuel)
    def record_fuel(self,cpu,access,address,size,value,context):
        a=address&0xffffff
        if a in (0xfface5,0xffbea7,0xffb4ae):
            old=self.read(a&65535,size)
            if old!=value:
                self.transitions.append(dict(event=self.event,pc=f"{self.pc():06X}",address=f"{a&65535:04X}",
                    old=old,new=value,state=self.read(0xbea7),supply_gate=self.read(0x9d51)))

def boot_trials(data):
    rows=[]
    for period,p,t,count in ((1000,128,96,30),(2000,100,80,40),(425,80,112,25)):
        f=FuelBoot(data,p,t);f.boot()
        for _ in range(18): f.advance()
        f.capture_period=period;f.capture_delta=count
        for i in range(1,19):
            f.event=i;f.reference_event(period,0x10+i);f.advance()
        ref.require(any(r["pc"]=="031E9A" and r["address"]=="ACE5" and r["new"]==1 for r in f.transitions),"stock inhibit writer")
        ref.require(any(r["pc"]=="05CB98" and r["address"]=="B4AE" and r["new"]==0 for r in f.transitions),"stock scale writer")
        ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,"ROM unchanged")
        rows.extend(dict(period=period,**r) for r in f.transitions)
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"fuel_{name}.csv":ref.table(fn(data)) for name,fn in (
        ("coolant",coolant_trials),("enrichment",enrichment_trials),("decay",decay_boundaries),
        ("mode",mode_trials),("load",load_trials),
        ("mixture",mixture_trials),("dfco",dfco_trials),("dfco_sequence",dfco_sequence),("boot",boot_trials))}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    reports=run(a.image.read_bytes())
    if a.emit: a.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if a.emit: (a.emit/name).write_text(content)
        else: ref.require(content==(Path(__file__).resolve().parent/name).read_text(),name+" differs")
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
