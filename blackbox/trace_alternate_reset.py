"""Original OS 16263425 restart signature and pending-report admission study."""
import argparse
import csv
import hashlib
from pathlib import Path
import struct
import sys

import reference as ref
from trace_shutdown_retention import ShutdownBoot, RAM_START, RAM_END, checksum, reten, RETAIN_START, RETAIN_SIZE
from replay_reset import IDLE

ACTIVE=0xBD38391D
SHUTDOWN=0x78AC5B06
UNKNOWN=0x12345678
WATCH={0x425a6,0x425b4,0x425b8,0x62544,0x425c8,0x425ce,0x425f2,
       0x59cca,0x42610,0x66972,0x3198c,0x31ace,0x31ad2,0x31ae0,
       0x31ae6,0x4eb10,0x4eb18}

class AlternateBoot(ShutdownBoot):
    def __init__(self,data,rows,case):
        self.observations=rows
        self.seen=set()
        self.counts={}
        super().__init__(data,[],case)
    def note(self,why,pc=0):
        self.observations.append(dict(case=self.case,why=why,pc=f'{pc:06X}',
            round=self.round,tick=self.read(0x9d6e,2),signature=f'{self.read(0xbe80,4):08X}',
            checksum=f'{checksum(reten(self)):04X}',active=self.read(0xaf84),
            fresh=self.read(0x9d53),gain_latch=self.read(0x9c38),
            gain=f'{self.read(0x9c3a,2):04X}',qualifier=self.read(0xace7),
            boot_flags=f'{self.read(0x9824):02X}',source_flags=f'{self.read(0x9811):02X}',
            report_gate=self.read(0xace4),pending3=(self.read(0xb3ad)>>3)&1,
            pending_count=self.read(0xb3b0),last_report_tick=self.read(0xa4b8,2)))
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc in WATCH:
            self.counts[pc]=self.counts.get(pc,0)+1
            key=(pc,self.read(0xaf84),self.read(0xace7),self.read(0xace4),
                 (self.read(0xb3ad)>>3)&1)
            if key not in self.seen:
                self.seen.add(key)
                self.note('entry',pc)
    def observe_write(self,cpu,access,address,size,value,context):
        ea=address&0xffffff
        if self.pc()==0x6429e and ea==0xffbea4:
            self.counts[0x6429e]=self.counts.get(0x6429e,0)+1
            self.note('retained_pattern_write',self.pc())

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,'wrong donor')
    rows=[]
    f=AlternateBoot(data,rows,'live_source')
    f.boot()
    for _ in range(18): f.advance()
    for event in range(1,19):
        f.reference_event(1000,0x10+event)
        f.advance()
    ref.require(f.read(0x9a96)==f.read(0x9c38)==1 and f.read(0xbe80,4)==ACTIVE,'qualified active source')
    f.note('live_running',f.pc())
    saved=bytes(f.cpu.mem_read(RAM_START,RAM_END-RAM_START))
    # A retained checksum of zero is necessary but not sufficient. Change only
    # signature and compensation word for synthetic controls, never ROM.
    cases=[('active_application',ACTIVE,None,False),
           ('active_zero_sum',ACTIVE,0,False),
           ('unknown_zero_sum',UNKNOWN,0,False),
           ('shutdown_zero_sum',SHUTDOWN,0,False),
           ('shutdown_bad_sum',SHUTDOWN,1,False),
           ('active_reset_vector',ACTIVE,None,True),
           ('active_block_bit0',ACTIVE,None,False),
           ('active_block_bit2',ACTIVE,None,False)]
    base=RETAIN_START-RAM_START
    for case,signature,expected_sum,vector in cases:
        g=AlternateBoot(data,rows,case)
        blob=bytearray(saved)
        struct.pack_into('>I',blob,0xbe80-0x9800,signature)
        if expected_sum is not None:
            old=struct.unpack_from('>H',blob,0xbea4-0x9800)[0]
            total=checksum(blob[base:base+RETAIN_SIZE])
            struct.pack_into('>H',blob,0xbea4-0x9800,(old-total+expected_sum)&65535)
        g.cpu.mem_write(RAM_START,bytes(blob))
        g.note('restart_input',0x800 if vector else 0x20800)
        if vector:
            # Same RAM preservation, but execute the original reset vector and
            # bootloader instead of jumping directly to the application.
            sp,entry=struct.unpack_from('>II',data)
            g.cpu.reg_write(g.sp,sp)
            g.until_idle(entry,2500000)
            g.drain_spi()
        else:
            g.until_idle(0x20800,1500000)
            g.drain_spi()
        g.note('restart_idle',g.pc())
        # Synthetic RAM-input controls at the scheduler boundary only; test
        # the qualification of the report, not the physical source of bits.
        blocked=case in ('active_block_bit0','active_block_bit2')
        if blocked:
            g.put(0x9811,1 if case.endswith('bit0') else 4)
            g.note('qualifier_input',g.pc())
        fresh=int(signature!=SHUTDOWN or expected_sum!=0)
        ref.require(g.vbr==0x40000 and g.pc()==IDLE,'restart idle')
        ref.require(g.read(0xaf84)==int(signature==ACTIVE) and g.read(0x9d53)==fresh,'restart signature branch')
        ref.require(g.counts.get(0x62544,0)==int(signature==SHUTDOWN),'checksum invocation')
        ref.require(g.counts.get(0x6429e,0)==3*fresh,'retained destructive test')
        ref.require(g.read(0xbe80,4)==ACTIVE and g.read(0x9c38)==0,'new active signature and volatile latch')
        for _ in range(18):g.advance()
        for event in range(1,9):
            g.reference_event(1000,0x10+event)
            g.advance()
        # Enough periodic rounds for the report pacing calibration.
        limit=int.from_bytes(data[0xefe4:0xefe6],'big')
        for _ in range(limit+20):g.advance()
        g.note('restart_scheduled',g.pc())
        report=int(signature==ACTIVE and not blocked)
        ref.require(g.read(0xace4)==report and ((g.read(0xb3ad)>>3)&1)==report,'active report gate and pending bit')
        ref.require(g.counts.get(0x4eb18,0)==2*report and g.read(0xa4b8,2)==64*report,'report pacing')
        if blocked:ref.require(g.read(0xace7)==0,'qualification bit rejected')
        ref.require(bytes(g.cpu.mem_read(0,ref.SIZE))==data,'ROM changed')
    return rows

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('image',type=Path)
    p.add_argument('--emit',type=Path)
    a=p.parse_args()
    rows=run(a.image.read_bytes())
    with a.emit.open('x',newline='') if a.emit else __import__('contextlib').nullcontext(sys.stdout) as out:
        w=csv.DictWriter(out,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)
    print(f'{len(rows)} observations',file=sys.stderr)
if __name__=='__main__':main()
