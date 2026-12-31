"""Stock idle O2 classification and complete upstream worker replay."""
import argparse,hashlib
from pathlib import Path
from itertools import product
import reference as ref
from actuator_path import Replay,word,table
from transient_fuel import O2_BYTES,write_state,compare_state,normal_o2_model,w,b,pw,dec,reg,ck
from idle_control import frame,words,bytes_,longs,l
from airflow import s16

def speed_class(data,error,change):
    if error>word(data,0xab64):
        return 1 if -change>word(data,0xab66) else 2
    if -error>word(data,0xab68):
        return 1 if change>word(data,0xab62) else 0
    if change>word(data,0xab62):return 2
    if -change>word(data,0xab66):return 0
    return 1

def bank_class(speed,rich):
    return 1 if speed==1 else 2 if (speed==2)==bool(rich) else 0

def speed_trials(data):
    f=Replay(data);rows=[]
    for old,prev,actual in product((0,4000,65535),(0,5000,65535),(0,3999,4000,4001,65535)):
        words(f,((0x9ab8,old),(0x9ab6,prev)))
        reg(f,"D1",actual)
        f.call(0x5c156,end=0x5c170)
        expect=(actual-old)&0xffffffff
        ck((l(f,0x9a86),w(f,0x9ab8),w(f,0x9ab6)),(expect,prev,actual),"two-sample speed difference")
        rows.append(dict(two_back=old,one_back=prev,current=actual,change=actual-old,new_two_back=prev,new_one_back=actual))
    return rows

def class_trials(data):
    f=Replay(data);rows=[]
    for error,change,rich_a,rich_b in product((-1000,-129,-128,-127,0,127,128,129,1000),(-65535,-129,-128,-127,0,127,128,129,65535),(0,1),(0,1)):
        words(f,((0xa286,error),));longs(f,((0x9a86,change&0xffffffff),));bytes_(f,((0x9b28,rich_a),(0x9b29,rich_b)))
        frame(f)
        f.call(0x2ea28,end=0x2eb22)
        sc=speed_class(data,error,change);a=bank_class(sc,rich_a);bb=bank_class(sc,rich_b)
        # A6 is the caller's frame at FFDF00: speed and per-bank bytes -A/-8/-7.
        ck((b(f,0xdef6),b(f,0xdef8),b(f,0xdef9)),(sc,a,bb),"idle O2 class")
        rows.append(dict(error=error,change=change,rich_A=rich_a,rich_B=rich_b,speed_class=sc,class_A=a,class_B=bb))
    return rows

def full_trials(data):
    f=Replay(data);rows=[]
    # No patched calibration or branch forcing. Donor special P disabled;
    # all idle integration additions zero and both integral steps equal.
    ck(data[0xabce],0,"stock idle P switch")
    ck(tuple(word(data,a) for a in (0xab98,0xab9a,0xab9c)),(0,0,0),"idle delays")
    ck(word(data,0xab9e),word(data,0xaba0),"idle step")
    ck(table(data,0xaac0,0)//8,0,"zero airflow index")
    for loop,air,map_,vss,case in product((0,1,2,4),(0,5000,0x6666),(word(data,0xaab2)-1,word(data,0xaab2)),(word(data,0xaab4)-1,word(data,0xaab4)),(0,1)):
        s={a:0 for a in O2_BYTES}
        for a in (0x9b30,0x9b66,0x9d12,0x9a94,0x9ca2,0x9b8e):s[a]=0
        for a in (0x9b2a,0x9b42,0x9b46,0x9b3e,0x9b36,0x9b16,0x9b32,0x9b3a,0x9d06,0x9b12,0x9b1a,0x9b1e):s[a]=s[a+2]=0
        for a in (0x9b16,0x9b1a,0x9b1e,0x9d06):s[a]=s[a+2]=2048
        s.update({0xae64:loop,0x9b66:air,0x9d4a:1,0x9a94:4000,0x9ca2:map_,
                  0x9b22:1,0x9b23:1,0x9b8e:4096,0x9d0a:3,0x9c9c:0})
        for i in range(40):s[0xbc2e+2*i]=1800+10*i
        write_state(f,s)
        bytes_(f,((0x9a96,1),(0xa65a,0),(0xa5b0,0),(0xa5b1,0),(0xa5b3,0),(0xae69,0),
                 (0xa78e,0),(0x9d49,0),(0x9d4c,0),(0xbe84,180),(0x9b4e,0)))
        words(f,((0x9ca0,map_),(0x9a8e,vss)))
        idle=int(map_<word(data,0xaab2) and vss<word(data,0xaab4))
        for i in range(40):
            raw0=(0 if case==0 else 255) if i<20 else (255 if case==0 else 0)
            raw1=255-raw0
            error=(-500,0,500)[(i//5)%3];change=(-1000,0,1000)[(i//3)%3]
            inputs={0xabd6:raw0,0xabd7:raw1,0x9c9c:0}
            s.update(inputs);write_state(f,inputs)
            words(f,((0xa286,error),));longs(f,((0x9a86,change&0xffffffff),))
            # Existing separately verified stock ordinary path evaluated at the
            # idle branch's forced zero axis. The donor's special gain/timing
            # constants above establish why this equivalence is admissible.
            if idle:s[0x9b66]=0
            normal_o2_model(data,s)
            s[0x9b66]=air;s[0x9b2f]=idle
            f.call(0x2e80c)
            compare_state(f,s,f"idle/normal upstream loop {loop},air={air},map={map_},vss={vss},step={i}")
            if i in (0,1,9,19,20,21,29,39):
                rows.append(dict(loop=loop,air=air,map=map_,vss=vss,case=case,step=i,idle=idle,error=error,change=change,
                                 raw_A=raw0,raw_B=raw1,axis=s[0x9b30],target_A=s[0x9b2a],target_B=s[0x9b2c],
                                 period_A=s[0x9b36],period_B=s[0x9b38],st_A=s[0x9b16],st_B=s[0x9b18],
                                 p_A=s16(s[0x9b12]),p_B=s16(s[0x9b14]),total_A=s[0x9b1e],total_B=s[0x9b20],cell=s[0x9d0a]))
    return rows

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_oxygen_{name}.csv":ref.table(fn(data)) for name,fn in (("speed",speed_trials),("class",class_trials),("full",full_trials))}
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path)
    a=p.parse_args()
    if a.emit:a.emit.mkdir(parents=True,exist_ok=True)
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).resolve().parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
