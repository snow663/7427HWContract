"""Exact donor idle target contributors and adaptive reserve redistribution."""
import argparse, hashlib
from itertools import product
from pathlib import Path
import reference as ref
from actuator_path import Replay, word, table
from spark_control import curve
from airflow import s16
from transient_fuel import w,b,ck,clamp,reg
from idle_control import words,bytes_,longs,l,frame,axis

def floor_trials(data):
    f=Replay(data);rows=[]
    for mode,old,tft in product((0,4),(0,1),(-32768,-55,-54,0,146,147,150,152,153,154,159,160,166,167,168,200,201,32767)):
        addr=0xc2b6 if mode==4 else 0xc2b4
        code=clamp(s16((tft+54)&65535),0,255)
        expected=int(code>=data[addr+1] if old else code>data[addr])
        words(f,((0xa31a,tft),));bytes_(f,((0x9d63,mode),(0xa29f,old)))
        f.call(0x2a90a,end=0x2a96a)
        ck(b(f,0xa29f),expected,"TFT floor")
        rows.append(dict(mode=mode,prior=old,tft=tft,coordinate=code,upper=data[addr],lower=data[addr+1],active=expected,floor=word(data,0xc2b8) if expected else 0))
    return rows

def voltage_trials(data):
    f=Replay(data);rows=[]
    for gear,prior_gear,idle,age,voltage,count,old,latch,target in product(
        (0,1),(0,1),(0,1),(799,800),(109,110,115,120,121,126,127,140),(0,16,3184,3200),(0,205,512),(0,1),(2560,3500,5600)):
        # Limit contradictory synthetic latch/offset pairs; use a stored valid prior index.
        if bool(old)!=bool(latch):continue
        index=256;rpmindex=100;elapsed=16
        words(f,((0xa30a,count),(0xa2b0,old),(0xa2b2,index),(0xa2b4,rpmindex),(0xa27e,target),(0xb90a,elapsed)))
        bytes_(f,((0xa28d,gear),(0xa298,prior_gear),(0x98c9,idle),(0x99c7,voltage),(0xa2b6,latch)))
        longs(f,((0x9a98,age),(0xce86,0xffb900)))
        n,off,active=count,old,latch
        cand=diff=0
        cal=0xc416 if gear else 0xc424
        if age>=word(data,0xc32a) and idle:
            if voltage<=data[0xc330] and n<word(data,0xc32e):n=min(65535,n+elapsed)
            elif voltage>=data[0xc331]:n=max(0,n-elapsed)
            if not n:off=0
            elif n>=word(data,0xc32e):
                index=clamp((voltage-110)*256//5,0,1536)
                cand=table(data,cal,index)
                if cand:
                    base=clamp(target-off,0,7680)
                    before=clamp(base-2560,0,3072)
                    rpmindex=clamp(base+cand-2560,0,3072)
                    diff=max(0,curve(data,0xc432,rpmindex,1)-curve(data,0xc432,before,1))
                    if diff>=data[0xc32c] and not active:active,off=1,cand
                    elif active and abs(cand-off)>128:off=cand
            if not off:active=0
        if gear!=prior_gear and age>=word(data,0xc32a) and active:
            off=table(data,cal,index);active=int(bool(off))
        f.call(0x2af1e,end=0x2b0ea)
        ck((w(f,0xa30a),w(f,0xa2b0),b(f,0xa2b6),w(f,0xa2b2),w(f,0xa2b4),b(f,0xa298)),
           (n,off,active,index,rpmindex,gear),f"voltage {gear} {prior_gear} {idle} {age} {voltage} {count} {old} {target}")
        rows.append(dict(gear=gear,prior_gear=prior_gear,idle=idle,age=age,voltage=voltage,prior_count=count,prior=old,prior_active=latch,target=target,count=n,candidate=cand,curve_delta=diff,index=index,rpm_index=rpmindex,active=active,output=off))
    return rows

def trim_trials(data):
    f=Replay(data);rows=[]
    for idle,trim,ect,mode,request,gear,ac,delta,stamp in product(
       (0,1),(1842,1843,2048),(185,186),(0,2),(0,1),(0,1),(0,1),(3199,3200,3201),(100,65000)):
        now=(stamp+delta)&65535
        frame(f);reg(f,"D3",2)
        bytes_(f,((0xdef7,idle),(0xbe84,ect),(0x9d4a,mode),(0x9d76,request),(0xa28d,gear),(0xa295,ac)))
        words(f,((0x9d06,trim),(0xa2ae,77),(0xa2f4,stamp)))
        longs(f,((0x9d6c,now),))
        gate=bool(idle and trim<word(data,0xc332) and mode!=2 and not request and ect>data[0xc336])
        out=77;newstamp=stamp
        if not gate:out,newstamp=0,now
        elif delta>=word(data,0xc334):
            out=word(data,0xc338+4*gear+2*ac)
            if delta>word(data,0xc334):newstamp=(now-word(data,0xc334))&65535
        f.call(0x2b0ea,end=0x2b178)
        ck((w(f,0xa2ae),w(f,0xa2f4)),(out,newstamp),"trim idle add")
        rows.append(dict(idle=idle,ltft_b2=trim,ect=ect,mode=mode,request=request,gear=gear,ac=ac,elapsed=delta,stamp=stamp,now=now,admitted=int(gate),output=out,next_stamp=newstamp))
    return rows

def override_trials(data):
    f=Replay(data);rows=[]
    for mode,sign,mag,force,old in product((0,1,2,3),(0,1,255),(0,1234,65535),(0,1),(0,1)):
        frame(f);words(f,((0xa2a0,500),(0xa9f6,4321),(0x9d8c,777)))
        bytes_(f,((0xb788,force*4),(0xa28f,old),(0x9d8a,1),(0x9d8b,0)))
        longs(f,((0xaed8,(mode<<24)|(sign<<16)|mag),))
        chosen=500;flag=0;correction=0;plus=1;other=0
        if force:chosen,flag,other=4321,1,old
        elif mode==1:
            if not sign:chosen,flag=mag,1
            else:other=1
        elif mode==2:correction,plus=mag,int(not sign)
        f.call(0x2b2c2,end=0x2b36a)
        ck((w(f,0xa2a0),b(f,0x9d8a),w(f,0x9d8c),b(f,0x9d8b),b(f,0xa28f)),
           (chosen,flag,correction,plus,other),"external target")
        rows.append(dict(mode=mode,sign=sign,magnitude=mag,force=force,prior_other=old,absolute=chosen,absolute_enable=flag,correction=correction,positive=plus,other_mode=other))
    return rows

def secondary_trials(data):
    f=Replay(data);rows=[]
    for run,age,prior,vss,tps,ect,offset,flags,due in product(
        (0,1),(0,1,48000,48001),(0,1),(0,2049),(0,1),(0,130,255),(0,100),(0,1),(0,1)):
        frame(f);reg(f,"D6",1)
        now=1000 if due else 999
        words(f,((0xdefa,axis(ect)),(0x9a8e,vss),(0xa2c6,offset),(0xa2c8,offset),(0xa2ba,200),(0xa2bc,200)))
        bytes_(f,((0x9a96,run),(0xa29c,prior),(0x9c9c,tps),(0xa29d,flags),(0xa29e,flags)))
        longs(f,((0x9a98,age),(0x9d6c,now),(0xa2f6,1000),(0xa2fa,1000)))
        hold=int(age<=word(data,0xc34e) or (prior and vss<=word(data,0xc350) and tps<=data[0xc352]))
        a=c=offset;p=q=flags;t=u=1000;ma=mc=200
        if not run:a=ma=table(data,0xc358,axis(ect));c=mc=table(data,0xc37e,axis(ect));t=u=now
        elif a or c:
            if not hold:a=c=0
            else:
                p=int(p or vss>word(data,0xc3a4) or age>word(data,0xc354))
                q=int(q or vss>word(data,0xc3a4) or age>word(data,0xc356))
                if p and due:a,t=max(0,a-word(data,0xc3aa)),now+word(data,0xc3a6)
                if q and due:c,u=max(0,c-word(data,0xc3ac)),now+word(data,0xc3a8)
        f.call(0x2ab44,end=0x2ac6c)
        ck((b(f,0xa29c),w(f,0xa2c6),w(f,0xa2c8),b(f,0xa29d),b(f,0xa29e),l(f,0xa2f6),l(f,0xa2fa),w(f,0xa2ba),w(f,0xa2bc)),(hold,a,c,p,q,t,u,ma,mc),"secondary start")
        rows.append(dict(running=run,age=age,prior_hold=prior,vss=vss,tps=tps,ect=ect,prior=offset,prior_flags=flags,now=now,hold=hold,a=a,c=c,flag_a=p,flag_c=q,deadline_a=t,deadline_c=u,initial_a=ma,initial_c=mc))
    return rows

def long_idle_trials(data):
    f=Replay(data);rows=[]
    for idle,ect,motion,prior_counter,prior_move,latch,state,gear,due,offset in product(
        (0,1),(0,74,75,254,255),(0,1),(0,4800,65535),(0,1600),(0,1),(0,1,2),(0,1),(0,1),(0,80)):
        # Stock interval is empty; nonzero latch/offset intentionally synthetic.
        now=1000 if due else 999;elapsed=16
        frame(f);reg(f,"D3",2)
        words(f,((0xdefa,axis(ect)),(0x9a8e,2049 if motion else 0),(0xa2f2,prior_counter),(0xa2f0,prior_move),(0xa2c2,offset),(0xa2c4,offset),(0xb90a,elapsed)))
        bytes_(f,((0xdef7,idle),(0xbe84,ect),(0x9c9c,0),(0xa29b,latch),(0xa297,state),(0xa28d,gear)))
        longs(f,((0x9d6c,now),(0xce86,0xffb900),*[(a,1000) for a in (0xa2d8,0xa2dc,0xa2e0,0xa2e4,0xa2e8,0xa2ec)]))
        m=min(65535,prior_move+elapsed) if motion else 0
        c=prior_counter
        if m>16*word(data,0xc3b4):m,c=0,0
        assert data[0xc3ae]>data[0xc3af]
        c=max(0,c-elapsed)
        a=z=offset;next_state=state;da=dz=ha=hz=ra=rz=1000
        if latch and state==0:
            if due:
                a=table(data,0xc3ba,axis(ect));z=table(data,0xc3e0,axis(ect))
                ra=rz=now;ha=now+16*word(data,0xc412);hz=now+16*word(data,0xc414)
                next_state=1
        elif latch and state==1:
            a=table(data,0xc3ba,axis(ect));z=table(data,0xc3e0,axis(ect))
            if due:next_state=2;ha=hz=da=dz=now
        elif (latch or offset) and due:
            a=max(0,a-word(data,0xc40a));z=max(0,z-word(data,0xc40c))
            da=now+word(data,0xc406);dz=now+word(data,0xc408)
        f.call(0x2ac6c,end=0x2af1e)
        ck((w(f,0xa2f0),w(f,0xa2f2),b(f,0xa29b),b(f,0xa297),w(f,0xa2c2),w(f,0xa2c4),*[l(f,x) for x in (0xa2d8,0xa2dc,0xa2e0,0xa2e4,0xa2e8,0xa2ec)]),
           (m,c,latch,next_state,a,z,da,dz,ha,hz,ra,rz),"long idle")
        rows.append(dict(idle=idle,ect=ect,motion=motion,prior_counter=prior_counter,prior_move=prior_move,latch=latch,prior_state=state,gear=gear,now=now,prior=offset,counter=c,movement=m,state=next_state,a=a,b=z,decay_a=da,decay_b=dz,hold_a=ha,hold_b=hz,rise_a=ra,rise_b=rz))
    return rows

def redistribution_trials(data):
    f=Replay(data);rows=[]
    for error,ect,load,zero,step,start,reserve,flags,learn,mult,gear,due in product(
        (-700,700),(81,82),(0,1),(0,1),(0,150,2000),(-100,0,100),(0,1600),(0,1,2),(1000,2500,24000),(0,500),(0,1),(0,1)):
        # Cap runtime while retaining every branch; representative boundary cross-product.
        if (ect==82 or zero) and (start!=0 or flags!=0 or mult!=0):continue
        now=1000 if due else 999;deadline=1000
        # active load here matches the measured learned-air guard; separate raw learned and active.
        current=learn;low=2000;limit=1000;banklimit=550
        words(f,((0xa286,error),(0x994a,abs(error)),(0x9916,current),(0x991c,step),(0x9952,start),(0x9922,reserve),(0x9918,learn),(0x9924,low),(0x9908,mult),(0x990e,limit),(0x9912,banklimit),(0x9914,banklimit),(0x990a,321),(0x990c,654)))
        bytes_(f,((0xbe84,ect),(0x98c3,load),(0x98c7,zero),(0x98eb,int(flags==1)),(0x98e4,int(flags==2)),(0x98cc,gear),(0x98e3,0)))
        longs(f,((0x9d6c,now),(0x996c,deadline)))
        up=int(error<=0 and ect>data[0xc03e] and current>word(data,0xc042 if load else 0xc040))
        down=int(error>0 and abs(error)>word(data,0xc046) and zero)
        s,r,v,g=start,reserve,learn,mult;ba,bc=321,654
        if not(up or down):
            if error<=0 and s<0:s=min(0,s+step)
            elif error>0 and s>0:s=max(0,s-step)
            else:
                rem=step
                if not step:
                    rem=min(word(data,0xbd0c),r) if due else 0
                    if rem:r-=rem;deadline=now+32
                    if error>0:rem=-rem
                elif error<=0 and flags:
                    total=min(32767,r+step);r=min(word(data,0xbd0e),total)
                    rem=0 if flags==1 else total-r
                elif error>0:
                    consumed=min(r,step);r-=consumed;rem-=consumed
                if rem:
                    adjust_mult=(v>=low and g<limit) if error<=0 else (g>0 and clamp(v-rem,0,32767)<low)
                    delta=rem if error<=0 else -rem
                    if adjust_mult:
                        g=clamp(g+delta,0,32767)
                        if gear:ba=min(g,banklimit)
                        else:bc=min(g,banklimit)
                    else:v=clamp(v+delta,0,32767)
        f.call(0x45c26)
        ck((s16(w(f,0x9952)),w(f,0x9922),w(f,0x9918),w(f,0x9908),w(f,0x990a),w(f,0x990c),l(f,0x996c),b(f,0x9ced),b(f,0x9cee),b(f,0x98e3)),
           (s,r,v,g,ba,bc,deadline,up,down,int(bool(up or down))),f"redistribute {error} {ect} {load} {zero} {step} {start} {reserve} {flags} {learn} {mult} {gear} {due}")
        rows.append(dict(error=error,ect=ect,load=load,zero_demand=zero,step=step,prior_start=start,prior_reserve=reserve,flags=flags,prior_learn=learn,prior_mult=mult,gear=gear,now=now,start=s,reserve=r,learn=v,mult=g,bank_a=ba,bank_b=bc,deadline=deadline,block_up=up,block_down=down))
    return rows

def slow_reserve_trials(data):
    f=Replay(data);rows=[]
    for seen,closed,load,gear,ect,rpm,reserve,learn,due,old in product(
         (0,1),(0,1),(0,1),(0,1),(0,130,255),(0,2500,4000),(0,1600),(1000,32500),(0,1),(0,1)):
        now=1000 if due else 999;target=4096
        words(f,((0x992a,axis(ect)),(0xa27e,target),(0x9a94,rpm),(0x9922,reserve),(0x994e,99),(0x98c4,111),(0xbe60,222),(0x991a,333),(0xbe66,444)))
        bytes_(f,((0x98c6,seen),(0x98ec,closed),(0x98c3,load),(0x98cc,gear),(0x98ea,old)))
        longs(f,((0x9d6c,now),(0x9970,1000)))
        threshold=0;step=99;flag=old;deadline=1000;r=reserve;out=learn
        if seen and closed:
            ix=2*gear+load
            threshold=table(data,0xbe06+0x26*ix,axis(ect))*target//2048
            step=word(data,0xbe9e+2*ix)
        if due:
            flag=int(rpm<threshold)
            if flag:
                deadline=now+word(data,0xbea6+2*gear)
                tot=min(32767,r+step);r=min(word(data,0xbd0e),tot);out=min(32767,out+tot-r)
        banks=[444,333,222,111];banks[2*gear+load]=out
        f.call(0x474ec,d0=learn,end=0x47612)
        ck((w(f,0x98fc),w(f,0x994e),b(f,0x98ea),l(f,0x9970),w(f,0x9922),w(f,0x9916),*[w(f,a) for a in (0xbe66,0x991a,0xbe60,0x98c4)]),
           (threshold,step,flag,deadline,r,out,*banks),"slow reserve")
        rows.append(dict(seen=seen,closed=closed,load=load,gear=gear,ect=ect,rpm=rpm,prior_reserve=reserve,prior_learn=learn,now=now,prior_flag=old,threshold=threshold,step=step,flag=flag,deadline=deadline,reserve=r,learn=out))
    return rows

def bleed_trials(data):
    f=Replay(data);rows=[]
    for vss,reserve,due in product((0,512,513,1280,1281,7680,7681,65535),(0,1,32,33,34,1638),(0,1)):
        now=1000 if due else 999;deadline=1000;r=reserve;removed=123
        words(f,((0x9a8e,vss),(0x9922,reserve),(0x9d1a,removed)))
        longs(f,((0x9d6c,now),(0x996c,deadline)))
        if vss>word(data,0xbbce):
            removed=min(word(data,0xbd0c),r) if due else 0
            if removed:r-=removed;deadline=now+32
        idx=min(2816,vss//10+1024) if vss>7680 else vss//5+256 if vss>1280 else vss*2//5
        f.call(0x5dc62)
        ck((w(f,0x995a),w(f,0x9922),w(f,0x9d1a),l(f,0x996c)),(idx,r,removed,deadline),"moving reserve bleed")
        rows.append(dict(vss=vss,prior_reserve=reserve,now=now,index=idx,reserve=r,removed=removed,deadline=deadline))
    return rows

TRIALS=(("floor",floor_trials),("voltage",voltage_trials),("trim",trim_trials),("override",override_trials),("secondary",secondary_trials),("long_idle",long_idle_trials),("redistribute",redistribution_trials),("slow_reserve",slow_reserve_trials),("bleed",bleed_trials))

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {f"idle_adaptive_{name}.csv":ref.table(fn(data)) for name,fn in TRIALS}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("image",type=Path);p.add_argument("--emit",type=Path);a=p.parse_args()
    for name,content in run(a.image.read_bytes()).items():
        if a.emit:a.emit.mkdir(parents=True,exist_ok=True);(a.emit/name).write_text(content)
        else:ck(content,(Path(__file__).parent/name).read_text(),name)
        print(name,len(content.splitlines())-1)
if __name__=="__main__":main()
