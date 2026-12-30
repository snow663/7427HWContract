"""OS 16263425 air-charge model: donor-only replay with independent integer references."""
import argparse
import hashlib
from itertools import product
from pathlib import Path
import struct

import reference as ref
from actuator_path import Replay, word, table
from engine_reference import ReferenceBoot
from grids import predict

MASK = 0xffff


def s16(x):
    return ((x & MASK) ^ 0x8000) - 0x8000


def s32(x):
    return ((x & 0xffffffff) ^ 0x80000000) - 0x80000000


def sat16(x):
    return max(0, min(MASK, x))


def divword(n,d):
    ref.require(d != 0, "zero divisor outside replay")
    return min(MASK, n//d)


def grid(data, rpm, pressure, primary):
    x = (max(0x800,min(0x6800,rpm))>>3)-0x100
    if primary:
        y = (max(0x1000,min(0x5000,pressure))>>3)-0x200
        base = 0x800c
    else:
        y = (max(0xc00,pressure)>>2)-0x300
        base = 0x80f6
    return predict(data,base,26,x,y,2,False)


def sd_charge(data,rpm,map_word,temp):
    return grid(data,rpm,map_word,True)*map_word//96//temp


def maf_charge(period,maf):
    return min(MASK,period*maf*12//0x27d7)


def maf_frequency(data,old,new,first):
    # Order: time A, count A, time B, count B.
    if first:
        return 0,None
    dt_a,dc_a,dt_b,dc_b = ((v-u)&MASK for u,v in zip(old,new))
    if not dc_a or not dc_b:
        return 0,0
    wrap_a,wrap_b=new[0]<old[0],new[2]<old[2]
    a = (new[2]<=new[0]) if wrap_a==wrap_b else wrap_a
    dt,dc = (dt_a,dc_a) if a else (dt_b,dc_b)
    ref.require(dt != 0,"invalid zero elapsed capture")
    freq=(dc*0x14c00//dt)&MASK
    x=(max(0x5d0,min(0x2bd0,freq))-0x5d0)*2
    return table(data,0xc440,x),freq


def pid(f,pidno):
    g=Replay(f.data)
    g.cpu.mem_write(0xff0000,bytes(f.cpu.mem_read(0xff0000,65536)))
    g.cpu.reg_write(g.reg.UC_M68K_REG_A0,0xffdfe8)
    g.cpu.reg_write(g.reg.UC_M68K_REG_D1,0)
    ref.require(g.call(0x634c4,pidno)&255==1,"PID word")
    return g.read(0xdfe8,2)


def model_row(data,rpm,map_word,tps,aux,prior):
    if tps>data[0x844f]:
        return 1
    if tps<=data[0x8452] and aux<word(data,0x8450):
        return 2
    def choose():
        r=next((i for i in range(1,4) if rpm<=word(data,0x8452+2*i)),4)
        m=next((i for i in range(1,4) if map_word<=word(data,0x8454+2*(3*r+i))),4)
        return 4*r+m-2
    if prior<=2:
        return choose()
    r,m=divmod(prior+1,4)
    m+=1
    h=word(data,0x845a)
    if r==1:
        changed=rpm>min(MASK,word(data,0x8454)+h)
    elif r>3:
        changed=rpm<=max(0,word(data,0x8458)-h)
    else:
        changed=not (max(0,word(data,0x8450+2*r)-h)<rpm<=min(MASK,word(data,0x8452+2*r)+h))
    if changed:
        return choose()
    h=word(data,0x8474)
    low=max(0,word(data,0x8452+2*(3*r+m))-h)
    high=min(0x5400,word(data,0x8454+2*(3*r+m))+h)
    if m==1:
        changed=map_word>min(0x5400,word(data,0x8456+6*r)+h)
    elif m==4:
        changed=map_word<=max(0,word(data,0x845a+6*r)-h)
    else:
        changed=not(low<map_word<=high)
    return choose() if changed else prior


def charge_model(data,row,previous,estimate,maf,old_maf,maps,tps):
    k=struct.unpack_from(">H8hH",data,0x82d2+20*row)
    delta=(estimate-previous)*k[0]
    prelim=sat16(previous+(abs(delta)//32768)*(-1 if delta<0 else 1))
    inputs=(maf,old_maf,*(s16(x) for x in maps),*(x*128 for x in tps))
    bias=s32(sum(v*c for v,c in zip(inputs,k[1:9])))
    def stage(x):
        prod=x*k[9]
        if prod>0x7fffffff:
            return MASK
        total=bias+prod
        return sat16(total//32768)
    current=stage(prelim)
    predicted=stage(current)
    return prelim,current,predicted


def limits(data,rpm,baro,temp,learn,current,predicted,estimate,maf):
    cap=grid(data,rpm,baro,False)*baro//96//temp
    if learn>=2048:
        cap=divword(cap*learn,2048)
    cap=divword(cap*word(data,0x8476),32768)
    bounded=min(current,cap)
    final=min(predicted,cap)
    if not current or not final:
        final=bounded=current=estimate or maf
    return cap,bounded,final,current


def put_many(f,pairs):
    for a,v,n in pairs:
        f.put(a,v,n)


def capture_trials(data):
    f=Replay(data)
    rows=[]
    for old,new,first in [
            ((100,100,200,200),(1100,130,1200,250),first) for first in (0,1)] + [
            ((60000,65520,50000,100),(1000,25,51000,150),0),
            ((100,100,60000,65520),(1100,130,1000,25),0),
            ((100,100,200,200),(1100,100,1200,250),0),
            ((100,100,200,200),(1100,130,1200,200),0)] + [
            ((100,100,200,200),(1100,100+n,1200,200+n),0)
            for n in (1,10,17,18,20,30,40,60,80,100,130,132,150,200)]:
        put_many(f,[(a,v,2) for a,v in zip((0x9ce4,0x9ce6,0x9ce8,0x9cea),old)]+
                 [(a,v,2) for a,v in zip((0x804c,0x808c,0x806c,0x80ac),new)]+
                 [(0x820c,0x73,2),(0x9ce2,first,1),(0x9cd8,0,2),(0x9cd4,0xffff,2)])
        f.call(0x5f048)
        f.call(0x56d4e)
        expected,freq=maf_frequency(data,old,new,first)
        ref.require(f.read(0x9cd4,2)==expected,"MAF conversion")
        if freq is not None:
            ref.require(f.read(0x9cd8,2)==freq,"frequency")
        ref.require(tuple(f.read(a,2) for a in (0x9ce4,0x9ce6,0x9ce8,0x9cea))==new,"capture history")
        p=pid(f,0x10)
        ref.require(p==expected*625//512,"MAF PID")
        rows.append(dict(first=first,old=" ".join(map(str,old)),new=" ".join(map(str,new)),
                         frequency=freq if freq is not None else "",maf_word=expected,pid_10=p,
                         invalid=f.read(0x9cd6)))
    return rows


def grid_trials(data):
    f=Replay(data); rows=[]
    for rpm,pressure,temp in product((0,0x800,0x847,6527,0x2400,0x6800,0xffff),
                                   (0,0xc00,0x1000,0x1729,0x2e01,0x5000,0x5300),
                                   (310,387,565)):
        put_many(f,[(0x9a94,rpm,2),(0x9ca0,pressure,2),(0x9c94,temp,2)])
        f.call(0x33de4,end=0x33e48)
        value=sd_charge(data,rpm,pressure,temp)
        ref.require(f.read(0x9b74,2)==value,"SD formula")
        second=f.call(0x62884,pressure)&MASK
        ref.require(second==grid(data,rpm,pressure,False),"second grid")
        rows.append(dict(speed=rpm,pressure=pressure,temp_divisor=temp,grid_sd=grid(data,rpm,pressure,True),
                         charge=value,grid_main=second))
    return rows


def row_trials(data):
    f=Replay(data); rows=[]
    for rpm,pressure,prior in product((0,4935,5000,5065,5066,11000,18000,0xffff),
                                    (0,5000,5400,6000,11000,18000,21000),range(19)):
        put_many(f,[(0x9a94,rpm,2),(0x9b5c,pressure,2),(0x9b64,40,1),
                    (0x9a8e,100,2),(0x9b60,prior,1)])
        f.call(0x4f06e)
        expected=model_row(data,rpm,pressure,40,100,prior)
        ref.require(f.read(0x9b60)==expected and f.read(0x9b84)==prior,
                    f"row {rpm} {pressure} {prior} got {f.read(0x9b60)} expected {expected}")
        rows.append(dict(speed=rpm,pressure=pressure,previous=prior,row=expected))
    return rows


def predictor_trials(data):
    f=Replay(data); rows=[]
    for row,case,learn in product(range(3,19),range(5),(1024,2048,3072)):
        rpm=6527
        baro,temp=20000,387
        prev,est,maf,old_maf,maps,tps=(
            (500,800,600,550,(11000,10000,9000),(50,40,30)),
            (8000,2000,5000,7000,(12000,13000,14000),(10,20,25)),
            (9000,3000,0,4000,(9000,10000,11000),(1,30,60)),
            (30000,60000,60000,30000,(20000,10000,12000),(100,90,50)),
            (0,0,0,0,(0,0,0),(0,0,0)))[case]
        put_many(f,[(0x9b60,row,1),(0x9b6c,prev,2),(0x9b5e,est,2),(0x9b50,maf,2),
                    (0x9b6e,old_maf,2),(0x9b5a,learn,2),(0x9a94,rpm,2),
                    (0xbe86,baro,2),(0x9c94,temp,2)]+
                 [(a,v,2) for a,v in zip((0x9b5c,0x9b7a,0x9b7c),maps)]+
                 [(a,v,1) for a,v in zip((0x9b64,0x9b88,0x9b89),tps)])
        prelim,current,predicted=charge_model(data,row,prev,est,maf,old_maf,maps,tps)
        cap,bounded,final,stored_current=limits(data,rpm,baro,temp,learn,current,predicted,est,maf)
        f.call(0x341e2,end=0x34418)
        expected=(prelim,stored_current,bounded,final)
        actual=tuple(f.read(a,2) for a in (0x9b56,0x9b6c,0x9b52,0x9b54))
        ref.require(actual==expected,f"prediction row {row} case {case} got {actual} expected {expected}")
        rows.append(dict(row=row,case=case,learn=learn,previous=prev,estimate=est,maf=maf,old_maf=old_maf,
                         map_words=" ".join(map(str,maps)),tps_words=" ".join(map(str,tps)),
                         preliminary=prelim,current_uncapped=current,predicted_uncapped=predicted,
                         cap=cap,current=stored_current,bounded=bounded,final=final))
    return rows


def rounded_blend(left,right,index):
    diff=(right-left)*index
    return left+(1 if diff>=0 else -1)*((abs(diff)+128)//256)


def learn_reference(data,old,maf,pressure,ve,temp,hold):
    if hold:
        return old
    denom=pressure*ve//512
    ref.require(denom>0,"learning denominator")
    target=min(4096,(maf*temp*3//16)*2048//denom)
    return max(word(data,0x8488),min(word(data,0x848a),
                rounded_blend(old,target,word(data,0x8486))))


def learning_trials(data):
    f=Replay(data); rows=[]
    for old,maf,pressure,temp,hold in product((0,1024,2048,3072,4096),
                    (0,500,2000,8000,30000),(5000,12000,20000),(310,387,565),(0,1)):
        ve=grid(data,6527,pressure,False)
        put_many(f,[(0x9b5a,old,2),(0x9b50,maf,2),(0x9b5c,pressure,2),
                    (0x9b62,ve,2),(0x9c94,temp,2),(0x9b77,hold,1)])
        expected=learn_reference(data,old,maf,pressure,ve,temp,hold)
        f.call(0x5ef3c)
        ref.require(f.read(0x9b5a,2)==expected,"learned multiplier")
        rows.append(dict(old=old,maf=maf,pressure=pressure,temp=temp,ve=ve,hold=hold,result=expected))
    return rows


def fallback_trials(data):
    rows=[]
    for override,fault,was_fallback,period in product((0,1),(0,1,2),(0,1),(425,1000,2000)):
        if not override and not fault and not was_fallback:
            continue # normal path tested by predictor and full boots
        f=Replay(data)
        put_many(f,[(0x9a94,6527,2),(0x9ca0,12000,2),(0x9c94,387,2),
                    (0x9b82,5000,2),(0x9b8a,word(data,0x82e4),2),
                    (0xbe86,20000,2),(0xbe84,100,1),(0x8082,period,2),
                    (0xa74d,4 if override else 0,1),(0xbb33,2 if fault==1 else 0,1),
                    (0xbb32,16 if fault==2 else 0,1),(0x9b73,was_fallback,1),
                    (0x9b78,3000,2),(0x820c,0x73,2),
                    (0x804c,1000,2),(0x806c,1005,2),(0x808c,50,2),(0x80ac,50,2)])
        f.call(0x33dd0,end=0x344b4)
        sd=sd_charge(data,6527,12000,387)
        maf=maf_charge(period,f.read(0x9cd4,2))
        if override:
            expected=sd; raw=sd; mode="SD override"
        elif fault:
            expected=rounded_blend(3000,maf,word(data,0x84e0)) if was_fallback else maf
            raw=expected; mode="MAF only"
        else:
            expected=sd; raw=maf; mode="recover to model"
        ref.require(all(f.read(a,2)==expected for a in (0x9b54,0x9b6c,0x9b52))
                    and f.read(0x9b50,2)==raw and f.read(0x9b73)==int(bool(override or fault)),
                    f"fallback {override} {fault} {was_fallback} {period}")
        rows.append(dict(override=override,fault=fault,was_fallback=was_fallback,period=period,
                         mode=mode,sd=sd,maf=maf,selected=expected,raw_maf_slot=raw))
    return rows


def scale_trials(data):
    f=Replay(data); rows=[]
    for inhibit,running,decel,latch,old in product((0,1),(0,1),(0,1),(0,1),(0,500,2048,3000,65535)):
        put_many(f,[(0x9d4f,inhibit,1),(0x9a96,running,1),(0x9d49,decel,1),
                    (0x9a1e,latch,1),(0xb4ae,old,2)])
        if inhibit:
            expected=0
        elif not running or not decel:
            expected=2048
        elif old>word(data,0xaf16):
            expected=rounded_blend(old,0,word(data,0xaf14))
        else:
            expected=0 if latch else old
        f.call(0x5cb66)
        ref.require(f.read(0xb4ae,2)==expected,"fuel scale")
        rows.append(dict(inhibit=inhibit,running=running,decel_gate=decel,latch=latch,old=old,scale=expected))
    return rows


def normalization_trials(data):
    f=Replay(data); rows=[]
    for input_word,mode,sign,offset in product((0,1,2048,5728,32768,65535),(0,1,2),(0,1),(0,2000,65535)):
        f.put(0x9d20,mode<<24|sign<<16|offset,4)
        result=f.call(0x6384e,input_word)&MASK
        expected=input_word if not mode else offset if mode==1 else sat16(input_word+(-offset if sign else offset))
        ref.require(result==expected,"normalizer override")
        f.put(0x9b8e,result,2)
        f.call(0x48e0e,result,end=0x48e34)
        divisor=divword(word(data,0xb3b4)*4096,result) if result else MASK
        ref.require(f.read(0x9b8c,2)==divisor,"fuel divisor")
        rows.append(dict(input_word=input_word,mode=mode,subtract=sign,offset=offset,normalized=result,divisor=divisor))
    return rows


class AirBoot(ReferenceBoot):
    def __init__(self,data,pressure,throttle):
        super().__init__(data,pressure,throttle)
        self.capture_check=None
        self.capture_period=0
        self.capture_delta=0
        self.capture_ticks=0
        self.capture_pulses=0
        self.predict_check=None
        self.predict_count=0
        self.air_checks=0
        self.capture_count=0
        self.command_checks=0

    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc==0x5f048 and self.capture_period:
            self.capture_ticks=(self.capture_ticks+self.capture_period)&MASK
            self.capture_pulses=(self.capture_pulses+self.capture_delta)&MASK
            t,n=self.capture_ticks,self.capture_pulses
            put_many(self,[(0x804c,t,2),(0x806c,(t+5)&MASK,2),(0x808c,n,2),
                           (0x80ac,n,2),(0x820c,0x73,2)])
        elif pc==0x56d4e:
            old=tuple(self.read(a,2) for a in (0x9ce4,0x9ce6,0x9ce8,0x9cea))
            new=tuple(self.read(a,2) for a in (0x9cda,0x9cdc,0x9cde,0x9ce0))
            self.capture_check=maf_frequency(self.data,old,new,self.read(0x9ce2))
        elif pc==0x56e5c:
            expected,freq=self.capture_check
            ref.require(self.read(0x9cd4,2)==expected,"cold MAF")
            if freq is not None:
                ref.require(self.read(0x9cd8,2)==freq,"cold frequency")
            self.capture_count+=1
            self.capture_check=None
        elif pc==0x33e48:
            expected=sd_charge(self.data,self.read(0x9a94,2),self.read(0x9ca0,2),self.read(0x9c94,2))
            ref.require(self.read(0x9b74,2)==expected,"cold SD")
            self.air_checks+=1
        elif pc in (0x33f0a,0x33f42,0x33e96):
            expected=maf_charge(self.read(0x8082,2),self.read(0x9cd4,2))
            ref.require(cpu.reg_read(self.reg.UC_M68K_REG_D0)&MASK==expected,"cold MAF charge")
        elif pc==0x341e2:
            row=self.read(0x9b60)
            old,est,maf,prior=(self.read(a,2) for a in (0x9b6c,0x9b5e,0x9b50,0x9b6e))
            maps=tuple(self.read(a,2) for a in (0x9b5c,0x9b7a,0x9b7c))
            tps=tuple(self.read(a) for a in (0x9b64,0x9b88,0x9b89))
            pre,current,pred=charge_model(self.data,row,old,est,maf,prior,maps,tps)
            cap,bounded,final,stored=limits(self.data,self.read(0x9a94,2),self.read(0xbe86,2),
                                          self.read(0x9c94,2),self.read(0x9b5a,2),current,pred,est,maf)
            self.predict_check=pre,stored,bounded,final
        elif pc==0x34418 and self.predict_check is not None:
            actual=tuple(self.read(a,2) for a in (0x9b56,0x9b6c,0x9b52,0x9b54))
            ref.require(actual==self.predict_check,"cold predictor")
            self.predict_check=None
            self.predict_count+=1
        elif pc==0x3448a:
            p=self.read(0x8082,2)
            for src,dst in ((0x9b54,0x9b66),(0x9b74,0x9b68)):
                expected=min(32768,self.read(src,2)*0x2b29//13//p) if p else 0
                ref.require(self.read(dst,2)==expected,"cold airflow conversion")
        elif pc==0x2f124:
            div=self.read(0x9b8c,2)
            q=divword(self.read(0x9b54,2)*5120,div) if div else MASK
            ref.require(cpu.reg_read(self.reg.UC_M68K_REG_D0)&MASK==q,"cold fuel base")
            self.command_checks+=1


def boot_trials(data):
    rows=[]
    for period,pressure,throttle,count in ((1000,128,96,30),(2000,100,80,40),(425,80,112,25)):
        f=AirBoot(data,pressure,throttle)
        f.boot()
        for _ in range(18):
            f.advance()
        # Model fresh captured counter pairs for every capture request (including
        # periodic consumers), not a physical clock or an internal MAF RAM write.
        baseline=f.capture_count
        f.capture_period=period
        f.capture_delta=count
        for event in range(1,19):
            f.reference_event(period,0x10+event)
            p=pid(f,0x10)
            ref.require(p==f.read(0x9cd4,2)*625//512,"cold MAF PID")
            rows.append(dict(period=period,count_delta=count,event=event,MAP_raw=pressure,TPS_raw=throttle,
                speed=f.read(0x9a94,2),running=f.read(0x9a96),mode_row=f.read(0x9b60),
                frequency=f.read(0x9cd8,2),maf_word=f.read(0x9cd4,2),pid_10=p,charge_maf=f.read(0x9b50,2),
                charge_sd=f.read(0x9b74,2),learn=f.read(0x9b5a,2),estimate=f.read(0x9b5e,2),
                current=f.read(0x9b6c,2),bounded=f.read(0x9b52,2),final=f.read(0x9b54,2),
                command_base=f.read(0x9afa,2),fuel_divisor=f.read(0x9b8c,2),
                scale=f.read(0xb4ae,2),inhibit_9D4F=f.read(0x9d4f),
                inhibit_BB30=f.read(0xbb30),inhibit_B441=f.read(0xb441),gate_ACE5=f.read(0xace5),
                bank=" ".join(f"{f.read(0x8020+2*i,2):04X}" for i in range(8)),
                checked_predictions=f.predict_count,checked_commands=f.command_checks))
            f.advance()
        ref.require(f.capture_count-baseline>=18 and f.air_checks==18 and f.predict_count>0 and f.command_checks>0,
                    f"cold event coverage {period}: {f.capture_count}, {f.air_checks}, {f.predict_count}, {f.command_checks}")
        ref.require(f.read(0x9a96)==1 and f.read(0x9cd4,2)>0,"cold running MAF")
        ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,"ROM changed")
    return rows


def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,"wrong donor")
    return {name:ref.table(fn(data)) for name,fn in (
        ("airflow_capture.csv",capture_trials),("airflow_grids.csv",grid_trials),
        ("airflow_rows.csv",row_trials),("airflow_predictor.csv",predictor_trials),
        ("airflow_learning.csv",learning_trials),("airflow_fallback.csv",fallback_trials),
        ("airflow_scale.csv",scale_trials),("airflow_normalization.csv",normalization_trials),("airflow_boot.csv",boot_trials))}


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path); p.add_argument("--emit",type=Path)
    args=p.parse_args()
    reports=run(args.image.read_bytes())
    if args.emit: args.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if args.emit: (args.emit/name).write_text(content)
        else: ref.require((ref.ROOT/name).read_text()==content,"stale "+name)
        print(name, len(content.splitlines())-1)


if __name__=="__main__":
    main()
