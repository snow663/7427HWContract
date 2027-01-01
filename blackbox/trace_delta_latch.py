"""Bounded cold-boot/reference/timeout observation of FF9C38, OS 16263425."""
import argparse
from pathlib import Path
import hashlib
import csv
import sys
import reference as ref
from engine_reference import ReferenceBoot
from actuator_path import table
from disassemble import decoder, decode
import unicorn as uc

def run(data):
    ref.require(hashlib.sha256(data).hexdigest()==ref.SHA and len(data)==ref.SIZE,'wrong donor')
    # Search aligned literal short-address operands; this is not exhaustive for
    # aliases, computed addresses, wider writes or arbitrary indexed accesses.
    hits=[i for i in range(0,len(data)-1,2) if data[i:i+2]==b'\x9c\x38']
    ref.require(hits==[0x05ac76,0x06477e],f'literal candidates {hits}')
    engine=decoder()
    for pc,size,name,args in [(0x05ac74,4,'move.b','d3, $9c38.w'),
                              (0x06477c,4,'tst.b','$9c38.w')]:
        ins=decode(engine,data,pc)
        ref.require((ins.size,ins.name,ins.args)==(size,name,args),'literal decode')
    rows=[]
    class TraceBoot(ReferenceBoot):
        def until_idle(self, entry, limit):
            return super().until_idle(entry,max(limit,750000))
    f=TraceBoot(data,128,96)
    phase='boot'
    event=0
    def watch(cpu,access,addr,size,value,ctx):
        ea=addr&0xffffff
        if ea<=0xff9c38<ea+size or ea<=0xff9c3a<ea+size:
            # Record byte/word overlaps, not just a literal operand.
            rows.append(dict(phase=phase,event=event,round=f.round,pc=f'{f.pc():06X}',
                access='write' if access==uc.UC_MEM_WRITE else 'read',ect=f.read(0xbe84),
                address=f'{ea:06X}',width=size,
                value=f'{value&((1<<(8*size))-1):0{size*2}X}' if access==uc.UC_MEM_WRITE else
                    bytes(cpu.mem_read(addr,size)).hex().upper()))
    # Aliased physical/bus RAM regions are both covered by masked global hook.
    f.cpu.hook_add(uc.UC_HOOK_MEM_READ|uc.UC_HOOK_MEM_WRITE,watch)
    f.boot()
    phase='prerun'
    for _ in range(18):f.advance()
    ref.require(f.read(0x9c38)==0,'not clear before references')
    phase='references'
    for event in range(1,19):
        f.reference_event(1000,0x10+event)
        f.advance()
    ref.require(f.read(0x9a96)==1 and f.read(0x9c38)==1,'running latch')
    phase='timeout'
    for _ in range(200):f.advance()
    ref.require(f.read(0x9a96)==0,'engine did not time out')
    ref.require(f.read(0x9c38)==1,'latch reset on timeout')
    phase='restart'
    for event in range(19,37):
        f.reference_event(1000,0x10+event)
        f.advance()
    ref.require(f.read(0x9a96)==1 and f.read(0x9c38)==1,'restart latch')
    ref.require(bytes(f.cpu.mem_read(0,ref.SIZE))==data,'ROM changed')
    boot_writes=[r['value'] for r in rows if r['phase']=='boot' and r['pc']=='06429E' and r['access']=='write']
    ref.require(boot_writes==['A5A5A5A5','5A5A5A5A','00000000'],'startup test/clear patterns')
    seed=[r for r in rows if r['pc']=='065E1C' and r['access']=='write']
    ref.require(len(seed)==1 and int(seed[0]['value'],16)==table(data,0xb486,seed[0]['ect']*16),'gain seed')
    gain_in=[r for r in rows if r['pc']=='064798' and r['access']=='read']
    gain_out=[r for r in rows if r['pc']=='0647A4' and r['access']=='write']
    ref.require(len(gain_in)==len(gain_out)==1 and gain_in[0]['phase']==gain_out[0]['phase']=='timeout',
                'one scheduled gain update during timeout')
    ref.require(int(gain_out[0]['value'],16)==int(gain_in[0]['value'],16)*table(data,0xb4ca,gain_in[0]['ect']*16)//2048,
                'gain decay independent arithmetic')
    ref.require(all(r['pc']=='05AC74' and r['value']=='01' for r in rows
                    if r['phase']!='boot' and r['access']=='write' and r['address']=='FF9C38'),
                'unexpected post-boot latch writer')
    return rows

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('image',type=Path)
    p.add_argument('--emit',type=Path)
    a=p.parse_args()
    rows=run(a.image.read_bytes())
    if a.emit:
        with a.emit.open('x',newline='') as f:
            w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    else:
        w=csv.DictWriter(sys.stdout,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    print(f'{len(rows)} overlapping accesses retained',file=sys.stderr)
if __name__=='__main__':main()
