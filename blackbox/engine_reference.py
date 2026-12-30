"""Exact-donor reference-event, RPM and running command-bank replay.

The host supplies only modeled peripheral input events during cold boot.
Isolated tests deliberately seed internal state. No live PCM or modified ROM.
"""
import argparse
from collections import Counter
from itertools import product
from pathlib import Path
import hashlib
import struct

import reference as ref
from actuator_path import Replay, word, voltage_reference
from replay_reset import ColdBoot

BANK = 0x8020
MIRROR = 0x9AD2
DEMAND = 0x9AFE
START = 0x2F2EE
FINISH = 0x2F928
SPEED = 0x9A94
PERIOD = 0x8082


def words(f, base, count=8):
    return [f.read(base+2*i, 2) for i in range(count)]


def short_pulse(data, n):
    """Returned CPU word before minimum-floor rule in per-channel writer."""
    if n == 0 or n >= word(data, 0xAF36):
        return n
    i, frac = divmod(min(255, n)*256//17, 256)
    a, b = struct.unpack_from(">hh", data, 0xAF38+2*i)
    slope = (b-a)*frac
    diff = (abs(slope)+128)//256
    correction = a + (-diff if slope < 0 else diff)
    return min(0x7FFF, max(0, n+correction))


def final_word(data, n):
    adjusted = short_pulse(data, n)
    low = 0 < adjusted < word(data, 0xAF32)
    return (word(data, 0xAF34) if low else adjusted), int(low)


def pid_rpm(f):
    """Execute actual current-data standard PID formatter on a RAM copy."""
    g = Replay(f.data)
    g.cpu.mem_write(0xFF0000, bytes(f.cpu.mem_read(0xFF0000,65536)))
    g.cpu.reg_write(g.reg.UC_M68K_REG_A0, 0xFFDFE8)
    g.cpu.reg_write(g.reg.UC_M68K_REG_D1, 0)
    kind = g.call(0x634C4,0x0C) & 255
    ref.require(kind==1, "RPM PID width")
    result = g.read(0xDFE8,2)
    ref.require(result==f.read(SPEED,2)*25//32, "RPM PID scaling")
    return result


def command_reference(f, data, source, target):
    """Snapshot inputs at the exact common command publication entry."""
    gain = f.read(0xA792,2)
    tick = f.read(0xAEC4,2)
    mode = f.read(0x9D48)
    inhibit = [f.read(0xA798+i) for i in range(8)]
    demand = words(f, DEMAND)
    bank = words(f, BANK)
    mirror = words(f, MIRROR)
    acc = f.read(0xA7B4,4)
    flag = f.read(0xA78E)
    supplemental = f.read(0x9B0E,2)
    events = []
    table = (0xB436 if f.read(0xA796) else 0xB3F6) + 8*tick
    ref.require(0<=tick<8 and 0<=source<8 and 0<=target<8, "channel index")
    ref.require(gain, "zero gain in reference")
    zero_all = not f.read(0xB4AE,2) or mode==2

    def publish(ch,val):
        bank[ch]=val
        events.append((BANK+2*ch,2,val))

    for ch in range(8):
        if zero_all or (mode and ch%2==0):
            mirror[ch]=0
            flag=0
            publish(ch,0)
        elif data[table+ch]:
            if inhibit[ch]:
                mirror[ch]=0
                flag=0
                publish(ch,0)
            else:
                mirror[ch]=min(0x7fff,demand[ch]*5312//gain)
                val,flag=final_word(data,mirror[ch])
                publish(ch,val)
                if ch==tick:
                    acc=(acc+val)&0xffffffff
    if not zero_all and not inhibit[target] and (mode==0 or source&1):
        supplemental=min(0x7fff,f.read(0x9AE2,2)*5312//gain)
        val=short_pulse(data,supplemental)
        # Word ADD, followed by unsigned comparison with 0x7fff.
        publish(target,min(0x7fff,(val+bank[source])&0xffff))
    return (events,bank,mirror,acc,flag,supplemental)


def check_publication(f, expected, actual):
    events,bank,mirror,acc,flag,supp=expected
    ref.require(actual==events, f"publication writes {actual} != {events}")
    ref.require(words(f,BANK)==bank and words(f,MIRROR)==mirror, "bank and mirror")
    ref.require(f.read(0xA7B4,4)==acc and f.read(0xA78E)==flag and
                f.read(0x9B0E,2)==supp, "publication accounting/flag")


def isolated(data):
    f=Replay(data)
    curve=[]
    for n in list(range(256))+[256,1024,32766,32767,32768,65535]:
        f.put(BANK,0xffff,2)
        f.put(0xA7B4,0xffffffff,4)
        f.put(0xAEC4,0,2)
        f.put(0xA78E,0xff)
        f.cpu.reg_write(f.reg.UC_M68K_REG_D1,0)
        f.events.clear()
        f.call(0x632CC,n)
        val,flag=final_word(data,n)
        ref.require(f.events==[(0x632F4,BANK,2,val)] and f.read(BANK,2)==val,
                    f"low pulse {n}: {f.events}")
        ref.require(f.read(0xA7B4,4)==(0xffffffff+val)&0xffffffff and
                    f.read(0xA78E)==flag, "per-channel accounting")
        curve.append(dict(input_word=n,curve_result=short_pulse(data,n),
                          bank_word=val,minimum_applied=flag))

    # Cross all 8 selector rows, both schedules, three modes and two inhibit
    # patterns. Supplementary source/target comes from real ROM schedule.
    matrix=[]
    for tick,schedule,mode,mask,voltage,enable in product(
            range(8),(0,1),(0,1,2),(0,0xA5),(45,175),(0,1)):
        source=data[0xB3E4+tick]
        target=data[0xB3EC+source]
        ref.require(0<=source<8 and 0<=target<8, "schedule values")
        for i in range(8):
            f.put(BANK+2*i,0x100+i,2)
            f.put(MIRROR+2*i,0x200+i,2)
            f.put(DEMAND+2*i,(0,1,42,100,212,0x1000,0x7fff,0xffff)[i],2)
            f.put(0xA798+i,(mask>>i)&1)
        for a,v,w in ((0xAEC4,tick,2),(0xA796,schedule,1),(0x9D48,mode,1),
                      (0xB4AE,2048 if enable else 0,2),
                      (0xA792,voltage_reference(data,voltage)[4],2),
                      (0x9AE2,250,2),(0x9B0E,0xFFFF,2),
                      (0xA78E,0,1),(0xA7B4,0xffffff00,4)):
            f.put(a,v,w)
        f.cpu.reg_write(f.reg.UC_M68K_REG_D5,source)
        f.cpu.reg_write(f.reg.UC_M68K_REG_D2,target)
        expected=command_reference(f,data,source,target)
        f.events.clear()
        f.call(START,end=FINISH)
        check_publication(f,expected,[(a,s,v) for _,a,s,v in f.events])
        matrix.append(dict(selector=tick,schedule=schedule,mode=mode,
                           inhibit_mask=f"{mask:02X}",voltage=voltage,enabled=enable,
                           source=source,target=target,write_count=len(f.events),
                           writes=" ".join(f"{a:04X}:{v:04X}" for _,a,_,v in f.events),
                           mirror=" ".join(f"{v:04X}" for v in words(f,MIRROR)),
                           bank=" ".join(f"{v:04X}" for v in words(f,BANK)),
                           accumulator=f"{f.read(0xA7B4,4):08X}"))
    # Timeout path: age the latest interval when pulses stop. Repeated
    # task invocation is deliberately isolated; no physical time is assumed.
    f=Replay(data)
    timeout=[]
    for period,age,events,count,missing in product(
            (425,1000,5000),(0,1,4,58,59,255),(0,1),(1,2),(0,1)):
        before=(6*0x109999//period)&0xffff
        f.put(SPEED,before,2)
        f.put(0x9AD0,age)
        f.put(0x9AD1,events)
        f.put(0x9A9E,count,2)
        f.put(0x9ACE,period,2)
        f.put(0x9ABC,6,2)
        f.put(0xB490,missing)
        f.put(0x9D51,0)
        f.put(0x9A96,0)
        f.put(0x9AA0,0)
        new_age=0 if events else min(255,age+1)
        new_count=0 if not events and new_age>59 else count
        rpm=before
        if not events:
            if new_count>=2:
                elapsed=new_age*5312//5
                if elapsed>period:
                    rpm=(6*0x109999//elapsed)&0xffff
            elif not missing:
                rpm=0
        f.call(0x4D18A)
        ref.require((f.read(SPEED,2),f.read(0x9AD0),f.read(0x9AD1),f.read(0x9A9E,2))==
                    (rpm,new_age,0,new_count), "reference timeout")
        timeout.append(dict(period=period,old_age=age,events=events,count=count,
                            missing=missing,old_speed=before,new_speed=rpm,
                            new_age=new_age,new_count=new_count))
    return {"engine_short_pulse.csv":ref.table(curve),
            "engine_publish_matrix.csv":ref.table(matrix),
            "engine_timeout.csv":ref.table(timeout)}


class ReferenceBoot(ColdBoot):
    def __init__(self,data,pressure,throttle):
        import unicorn as uc
        super().__init__(data)
        self.pressure=pressure
        self.throttle=throttle
        self.lookups=Counter()
        self.pending=None
        self.bank_events=[]
        self.publications=[]
        self.spi_events=0
        self.timer_reads=0
        self.cpu.hook_add(uc.UC_HOOK_CODE,self.watch)
        self.cpu.hook_add(uc.UC_HOOK_MEM_WRITE,self.bank_write)

    def on_read(self,cpu,access,address,size,value,context):
        super().on_read(cpu,access,address,size,value,context)
        # Synthetic increasing TPU parameter capture for the explicit wait
        # loop in the event worker (not a real TPU time-base emulation).
        if address&0xffffff==0xffff84 and self.pc() in (0x5766e,0x5768a):
            ref.require(size==2,"TPU parameter read width")
            self.timer_reads+=1
            cpu.mem_write(address,(1000 if self.pc()==0x5766e else 1500).to_bytes(2,"big"))

    def complete_spi(self):
        base=self.read(0xACE0,4)
        if base==0xFF99A4:
            ref.require(self.read(0x99A8,4)==0x22E8A and
                        self.read(0x99AC,4)==0xFF99D7 and self.read(0x99BA)==2 and
                        self.read(0xFC18,2)==0xA015 and self.read(0xFC1C,2)==0x8200,
                        "reference descriptor/queue")
            ref.require(bytes(self.cpu.mem_read(0xFFFD20,6))==bytes.fromhex("001800280000") and
                        bytes(self.cpu.mem_read(0xFFFD40,3))==bytes.fromhex("303031"),
                        "reference TX sequence")
            self.put(0xFD02,self.pressure,2)
            self.put(0xFD04,self.throttle,2)
            self.spi_events+=1
        elif self.round and base and self.read((base&65535)+12,4)==0x23A6A:
            if self.read((base&65535)+8,4)==0xFF99C5:
                self.put(0xFD06,0x80,2)  # periodic voltage candidate; no RAM flag forced
        super().complete_spi()

    def watch(self,cpu,pc,size,context):
        if pc in (0x614B0,0x655AA,0x575D0,0x53C9A,0x5E61E,0x2F0F4,
                  0x2F93A,START,FINISH):
            self.lookups[pc]+=1
        if pc==START:
            ref.require(self.pending is None,"nested publication")
            source=cpu.reg_read(self.reg.UC_M68K_REG_D5)&255
            target=cpu.reg_read(self.reg.UC_M68K_REG_D2)&255
            self.pending=command_reference(self,self.data,source,target)
            self.bank_events.clear()
        elif pc==FINISH:
            ref.require(self.pending is not None,"publication without entry snapshot")
            check_publication(self,self.pending,self.bank_events)
            self.publications.append(tuple(self.bank_events))
            self.pending=None
        elif pc==0x5E6A6:
            # Verify the fast sensor processing before later engine routines.
            ref.require((self.read(0x99D7),self.read(0x99D8))==
                        (self.pressure,self.throttle),"event RX copy")
            if self.read(0x9D51):
                expected=(self.pressure*0x1D32+0x33178)//99
                ref.require(self.read(0xA96A,2)==expected and
                            self.read(0x9CA8)==self.pressure,"fast MAP")
            offset=self.read(0x9CAC,2)>>8
            expected=min(255,max(0,self.throttle-offset)*self.data[0x851E]//64)
            ref.require(self.read(0x9C9B)==expected,"fast TPS")

    def bank_write(self,cpu,access,address,size,value,context):
        a=address&0xffffff
        if self.pending is not None and 0xff8020<=a<0xff8030:
            self.bank_events.append((a&65535,size,value&((1<<(8*size))-1)))

    def reference_event(self,period,seq):
        ref.require(self.read(0xFE0A,2)&0x400,"TPU10 not enabled")
        self.put(PERIOD,period,2)
        self.put(0xFFA1,seq)
        self.put(0xFE20,self.read(0xFE20)|4)
        self.interrupt((self.read(0xFE09)&0xF0)|10,self.read(0xFE08)&7)
        ref.require(not self.read(0xFE20)&4,"TPU10 flag not cleared")
        ref.require(self.read(0xACE0,4)==0xFF99A4,"reference transfer not queued")
        self.drain_spi()
        ref.require(self.pending is None and self.read(0x99B8,2)==0xffff,
                    "reference worker did not return to wait")


def boot_trials(data):
    rows=[]
    for period,pressure,throttle in ((1000,128,96),(2000,100,80),(425,80,112)):
        f=ReferenceBoot(data,pressure,throttle)
        f.boot()
        for _ in range(18):
            f.advance()
        ref.require(f.read(0x9D51)==1 and f.read(0x9ABC,2)==6,"startup voltage/speed state")
        ref.require(not f.read(0x9A96) and not f.read(0x9A9E,2),"startup at rest")
        for event in range(1,15):
            prior_publications=len(f.publications)
            f.reference_event(period,0x10+event)
            rpm=(6*0x109999//period)&0xffff if event>1 else 0
            ref.require(f.read(SPEED,2)==rpm and f.read(0x9ACE,2)==period and
                        f.read(0x9A9E,2)==event,"actual RPM event")
            qty=pid_rpm(f)
            pre=f.read(0x9A96)
            current=words(f,BANK)
            rows.append(dict(period=period,event=event,MAP_raw=pressure,TPS_raw=throttle,
                             reference_count=event,internal_speed=rpm,pid_0C=qty,
                             running=pre,AEC4=f.read(0xAEC4,2),gain=f.read(0xA792,2),
                             fast_map=f.read(0xA96A,2),fast_tps=f.read(0x9C9B),
                             publications=len(f.publications),
                             mode=f.read(0x9D48), air_word=f.read(0x9B54,2),
                             divisor=f.read(0x9B8C,2), scale=f.read(0xB4AE,2),
                             writes=" ".join(f"{a:04X}:{v:04X}" for pub in
                                             f.publications[prior_publications:] for a,_,v in pub),
                             mirror=" ".join(f"{v:04X}" for v in words(f,MIRROR)),
                             bank=" ".join(f"{v:04X}" for v in current)))
            f.advance()
        ref.require(f.spi_events==14 and f.lookups[0x53C9A]==14 and
                    f.lookups[0x5E61E]==14 and f.lookups[0x2F0F4]==14,
                    "event chain coverage")
        ref.require(f.lookups[0x614B0]==14 and f.lookups[FINISH]>0 and
                    f.read(0x9A96)==1,f"running event not reached: {period}, {f.lookups}, running {f.read(0x9A96)}, timer {f.timer_reads}")
        ref.require(any(any(v for _,_,v in e) for e in f.publications),
                    "no nonzero normal publication")
        ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,"ROM changed")
    return {"engine_reference_events.csv":ref.table(rows)}


def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,
                "different donor image")
    reports=isolated(data)
    reports.update(boot_trials(data))
    return reports


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path)
    p.add_argument("--emit",type=Path)
    args=p.parse_args()
    reports=run(args.image.read_bytes())
    if args.emit:
        args.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if args.emit:
            (args.emit/name).write_text(content,encoding="utf-8")
        else:
            ref.require((ref.ROOT/name).read_text()==content,"stale "+name)
    print("Verified 262 low pulse cases, 384 publication matrix cases, "
          "144 timeout cases and 42 reference events from three cold boots.")


if __name__=="__main__":
    main()
