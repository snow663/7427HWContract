"""Replay unmodified R6 IAC slices against independent byte-level invariants.
This is a synthetic peripheral model, not a real-time or electrical validation.
"""
import argparse
import random
import sys
from pathlib import Path
from contractlib import Contracts, ROOT

sys.path.insert(0, str(ROOT.parent / "hac31_romsim"))
from romsim.hc11_core import HC11CPU, CPUState

SP = 0x03FD
TERMS = (0x12c, 0x121, 0x123, 0x125, 0x12b)
MMIO = {0x3060,0x3062,0x3064,0x3067,0x306f,0x3ffc,0x3ffd}
WRITES = {6,8,9,0x3f,0x40,0x58,0x6f,0x70,0x71,0x120,0x12a,0x12f,
          0x800,0x802,0x804,0x807,0x872,0x874,0x875,0x876,0x877}
ALLOWED = WRITES | (MMIO - {0x3064}) | set(range(SP-31, SP+1))

def check(condition, message):
    if not condition:
        raise ValueError(message)

class Bus:
    def __init__(self, rom, init):
        self.rom = rom
        self.image = bytearray(0x4000)
        for a,v in init.items():
            self.image[a] = v
        self.cycle_counter = 0
        self.writes = []
    def read8(self,a):
        if a >= 0x4000:
            return self.rom[a]
        check(0 <= a < 0x1000 or a in MMIO, f"unmapped read {a:04X}")
        return self.image[a]
    def read16(self,a):
        return self.read8(a)*256 + self.read8((a+1)&0xffff)
    def write8(self,a,v):
        check(a in ALLOWED, f"unapproved synthetic write {a:04X}")
        self.image[a]=v&255
        self.writes.append((a,v&255))
    def write16(self,a,v):
        self.write8(a,v>>8)
        self.write8((a+1)&0xffff,v)
    def tick(self,n):
        self.cycle_counter+=n

def run(bus, pc, stop, seed, budget):
    cpu=HC11CPU(bus)
    cpu.max_trace=0
    cpu.s=CPUState(pc=pc,sp=SP,ccr=seed&255,a=(17*seed)&255,b=0xaa,
                   x=(seed*6511)&65535,y=(seed*113+1)&65535)
    for _ in range(budget):
        if cpu.s.pc==stop:
            check(cpu.s.sp==SP,"unbalanced stack")
            return
        cpu.step()
    raise ValueError(f"escaped reference path {pc:04X}")

def trial(rom, init, route, seed):
    bus=Bus(rom,init)
    m=bus.image
    check(not m[0x43]&0x40,"optional $5803 extension is unresolved")
    a=lambda k:init.get(k,0)
    predicted=[]
    if route=="normal":
        alt=bool(a(0x40)&8)
        base=max(a(7),a(0x120)) if alt else a(7)
        if alt and a(7)>a(0x120):
            predicted.append((0x120,base))
        gross=min(255,base+sum(a(k) for k in TERMS))
        trim=min(gross,a(0x12a))
        if trim!=a(0x12a):
            predicted.append((0x12a,trim))
        final=gross-trim
        predicted.append((9,final))
    elif route=="alternate":
        final=a(9) if a(0x4b)&32 else 0x91
    else:
        final=0
    if route!="early" and a(0x46)&16 and (a(0x2b5)&3)==1:
        final=a(0x2b6)
        predicted.append((9,final))
    entry, stop = {"normal":(0xb2b2,0xb30d), "alternate":(0xb18b,0xb30d),
                   "early":(0xb170,0xb17f)}[route]
    run(bus,entry,stop,seed,150)
    check(m[9]==final,"request target diverged")
    if route=="normal":
        check(bus.writes==predicted,"request ordered writes diverged")
    elif route=="early":
        check(m[8]==0xc8,"early tracked state diverged")
    previous,keep=m[0x802]&0x1c,m[0x3062]&0x40
    old_shadow=m[0x70]
    bus.writes.clear()
    run(bus,0xa387,0xa38d,seed,450)
    check([v for k,v in bus.writes if k==0x3062]==
          [previous|keep,previous|keep,(m[0x70]&0x1c)|keep],
          "board latch write order or mask diverged")
    check(m[0x802]==m[0x70] and m[0x877]==(m[0x70]&0x1c),"phase shadow diverged")
    check(m[0x70]==(old_shadow&0xe3)|(m[6]&0x1c),"phase preservation diverged")

def cases():
    defaults={6:0x11,7:32,8:32,9:12,0x73:0x80,0x19e:0x80,0x70:0xa3,0x802:0x10,0x3062:0x40}
    for gate in (0,16):
        for selector in range(256):
            yield "normal",defaults|{0x46:gate,0x2b5:selector,0x2b6:27}
    rng=random.Random(7427)
    keys=(2,6,7,8,9,0x3f,0x40,0x43,0x46,0x4b,0x5b,0x70,0x73,0x74,0x120,
          *TERMS,0x12a,0x19e,0x2b5,0x2b6,0x800,0x802,0x810,0x3060,0x3062,0x3064,0x3ffc,0x3ffd)
    for route,n in (("normal",2048),("alternate",256),("early",128)):
        for i in range(n):
            d={k:rng.randrange(256) for k in keys}
            d[0x43]&=0xbf
            if i%2==0:
                for k in (7,0x120,*TERMS):
                    d[k]&=31
            yield route,d

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("rom",type=Path)
    args=p.parse_args()
    image=args.rom.read_bytes()
    check(Contracts().identify_rom(image),"R6 image identity mismatch")
    count=0
    for count,(route,init) in enumerate(cases(),1):
        trial(image,init,route,count-1)
    print(f"R6 replay: {count} request cases, {count} stepper calls, {count*3} ordered latch writes; PASS")
