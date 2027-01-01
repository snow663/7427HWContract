"""OS 16263425: live scheduler power-latch shutdown and application restart.

Original ROM only; the RESET boundary is modeled by creating a new CPU and
copying the exact observed application RAM region. No live hardware or flash I/O.
"""
import argparse
import csv
import hashlib
import sys
from pathlib import Path
import unicorn as uc
import reference as ref
from engine_reference import ReferenceBoot
from actuator_path import table,word
from replay_reset import IDLE

RAM_START=0xff9800
RAM_END=0xffc000
RETAIN_START=0xffba00
RETAIN_SIZE=0x5fe

def checksum(blob):
    return sum(int.from_bytes(blob[i:i+2],'big') for i in range(0,len(blob),2))&65535

def reten(f):
    return bytes(f.cpu.mem_read(RETAIN_START,RETAIN_SIZE))

class ShutdownBoot(ReferenceBoot):
    def __init__(self,data,rows,case):
        self.voltage=128
        self.voltage2=128
        self.phase='boot'
        self.rows=rows
        self.case=case
        self.reset_boundary=False
        self.event=0
        super().__init__(data,128,96)
        self.cpu.hook_add(uc.UC_HOOK_MEM_WRITE,self.observe_write)
    def until_idle(self,entry,limit):
        return super().until_idle(entry,max(limit,750000))
    def complete_spi(self):
        base=self.read(0xace0,4)
        supply=(self.round and base and self.read((base&65535)+12,4)==0x23a6a
                and self.read((base&65535)+8,4)==0xff99c5)
        super().complete_spi()
        if supply:
            # Change ONLY the RX entry; let the actual completion ISR/worker
            # copy it and create the hysteretic software latch.
            self.put(0xfd04,self.voltage2,2)
            self.put(0xfd06,self.voltage,2)
    def snap(self,why,pc=None,value='',width='',address=''):
        self.rows.append(dict(case=self.case,phase=self.phase,round=self.round,
            event=self.event,pc=f'{self.pc() if pc is None else pc:06X}',why=why,
            time32=self.read(0x9d6c,4),hold_time=self.read(0xaf8c,4),
            raw_c6=self.read(0x99c6),raw_c7=self.read(0x99c7),
            latch50=self.read(0x9d50),latch51=self.read(0x9d51),
            shutdown=self.read(0x9d54),fresh=self.read(0x9d53),
            running=self.read(0x9a96),park=self.read(0x9f93),hold=self.read(0x9bcf),
            gain_latch=self.read(0x9c38),gain=f'{self.read(0x9c3a,2):04X}',
            signature=f'{self.read(0xbe80,4):08X}',checksum=f'{checksum(reten(self)):04X}',
            address=address,width=width,value=value))
    def watch(self,cpu,pc,size,context):
        super().watch(cpu,pc,size,context)
        if pc in (0x58888,0x5888e,0x58896,0x5889c,0x62544,0x6255e,
                  0x425c8,0x425ce,0x425d4,0x65e0c):
            self.snap('entry',pc)
        if pc==0x56c2a:
            self.snap('application_reset_boundary',pc)
            self.reset_boundary=True
            cpu.emu_stop()
    def observe_write(self,cpu,access,address,size,value,context):
        ea=address&0xffffff
        if (ea<=0xff9c38<ea+size or ea<=0xff9c3a<ea+size or
            ea<=0xff9d54<ea+size or ea<=0xff9d53<ea+size or
            ea<=0xffbe80<ea+size or ea<=0xffbea4<ea+size):
            # Ignore routine repeat writes of unchanged shutdown state to
            # keep traces small, but retain overlapping boot/test accesses.
            val=value&((1<<(8*size))-1)
            before=int.from_bytes(cpu.mem_read(address,size),'big')
            if self.phase in ('boot','restart') or val!=before:
                self.snap('write',value=f'{val:0{size*2}X}',width=size,address=f'{ea:06X}')

def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,'wrong donor')
    ref.require(int.from_bytes(data[0x23080:0x23084],'big')==RETAIN_START and
        int.from_bytes(data[0x23084:0x23088],'big')==RETAIN_SIZE,'retained descriptor')
    ref.require(word(data,0xc4de)==720 and word(data,0xc4e0)==800,'shutdown thresholds')
    ref.require(data[0x56c2a:0x56c36]==bytes.fromhex('007c07004e704ef900020800'),'reset wrapper')
    rows=[]
    f=ShutdownBoot(data,rows,'shutdown')
    f.boot()
    f.phase='run'
    for _ in range(18):f.advance()
    for event in range(1,19):
        f.event=event
        f.reference_event(1000,0x10+event)
        f.advance()
    ref.require(f.read(0x9a96)==1 and f.read(0x9c38)==1,'qualified run')
    f.snap('running')
    # Drop the modeled external supply-candidate byte; stop supplying reference
    # events. Both raw inputs/latches must be cleared by factory code.
    f.phase='one_supply_low'
    f.voltage=0
    # Negative control: hold the other supply input high for more than
    # both calibrated shutdown intervals. No software state is forced.
    for _ in range(810):
        f.advance()
    ref.require(f.read(0x9d51)==0 and f.read(0x9d50)==1 and f.read(0x9d54)!=2 and not f.reset_boundary,
                'one low candidate must not admit shutdown')
    f.snap('one_low_blocked')
    f.phase='both_supplies_low'
    f.voltage2=0
    for _ in range(1000):
        try:f.advance()
        except ValueError:
            if not (f.reset_boundary and f.pc()==0x56c2a):raise
            break
        if f.reset_boundary:break
        if f.round%80==0:f.snap('periodic')
    f.snap('end_shutdown_attempt')
    if not f.reset_boundary: print(rows[-15:],file=sys.stderr)
    ref.require(f.reset_boundary and f.pc()==0x56c2a,'shutdown reset not reached')
    ref.require(f.read(0x9d50)==f.read(0x9d51)==0 and f.read(0x9d54)==2,'shutdown states')
    ref.require(f.read(0xbe80,4)==0x78ac5b06 and checksum(reten(f))==0,'shutdown signature/checksum')
    ref.require(f.read(0x9c38)==1,'latch changed before restart')
    ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,'ROM changed')
    saved=bytearray(f.cpu.mem_read(RAM_START,RAM_END-RAM_START))
    # Model the externally visible RESET/JMP boundary. Preserve actual observed
    # application RAM; a fresh CPU/peripheral model restarts at 020800, matching
    # the decoded JMP. Also test one corrupted retained byte as a negative control.
    for case,corrupt in [('valid_retention',False),('corrupt_retention',True)]:
        g=ShutdownBoot(data,rows,case)
        g.phase='restart'
        snapshot=bytearray(saved)
        if corrupt:snapshot[0xba02-0x9800]^=1
        g.cpu.mem_write(RAM_START,bytes(snapshot))
        g.snap('restart_input',0x20800)
        g.until_idle(0x20800,1500000)
        g.drain_spi()
        ref.require(g.vbr==0x40000 and g.pc()==IDLE and g.read(0x9d53)==int(corrupt),'retention validation branch')
        ref.require(g.read(0x9c38)==0,'volatile latch survives application reset')
        ect=g.read(0xbe84)
        ref.require(g.read(0x9c3a,2)==table(data,0xb486,ect*16),'new gain seed')
        ref.require(bytes(g.cpu.mem_read(0,ref.SIZE))==data,'ROM changed')
        g.snap('restart_idle')
        g.phase='restart_run'
        for _ in range(18):g.advance()
        for event in range(1,9):
            g.event=event
            g.reference_event(1000,0x10+event)
            g.advance()
        ref.require(g.read(0x9a96)==1 and g.read(0x9c38)==1,'restart run')
        g.snap('restart_running')
    return rows

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('image',type=Path)
    p.add_argument('--emit',type=Path)
    a=p.parse_args()
    rows=run(a.image.read_bytes())
    if a.emit:
        with a.emit.open('x',newline='') as out:
            writer=csv.DictWriter(out,fieldnames=list(rows[0]),lineterminator='\n')
            writer.writeheader();writer.writerows(rows)
    else:
        writer=csv.DictWriter(sys.stdout,fieldnames=list(rows[0]),lineterminator='\n')
        writer.writeheader();writer.writerows(rows)
    print(f'{len(rows)} lifecycle observations',file=sys.stderr)
if __name__=='__main__':main()
