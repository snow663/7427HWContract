"""Read-only QSPI input mapping against factory Mode 01 and DTC tables.

Every full trial boots the original donor, supplies a synthetic response byte
through QSPI RX RAM, and invokes the existing PID formatter on a separate copy
of the idle RAM. No physical I/O, tester messages or flash writes.
"""
import argparse
from collections import Counter
import hashlib
from pathlib import Path
import struct

import reference as ref
import serial_trace as st

BASE = 0xFF99BB
ROUNDS = 48
SLICES = ((BASE, 10, 0x22E0A, 1), (BASE+10, 9, 0x22E2A, 2),
          (BASE+19, 8, 0x22E4A, 16))
PID_NAMES = {0:"support bitmap", 1:"monitor status", 3:"fuel system status",
             4:"calculated load", 5:"engine coolant temperature", 6:"STFT bank 1",
             7:"LTFT bank 1", 8:"STFT bank 2", 9:"LTFT bank 2", 11:"MAP",
             12:"engine speed", 13:"vehicle speed", 14:"timing advance",
             15:"intake air temperature", 16:"MAF", 17:"throttle position",
             19:"oxygen sensor locations", 20:"O2 bank 1 sensor 1",
             21:"O2 bank 1 sensor 2", 24:"O2 bank 2 sensor 1",
             25:"O2 bank 2 sensor 2", 28:"OBD standard", 30:"auxiliary input status"}
PID_INPUTS = {0x99BB:0x18, 0x99BC:0x14, 0x99BD:0x19, 0x99BE:0x15,
              0x99C5:0x11, 0x99CE:0x05, 0x99D0:0x0F, 0x99D3:0x0B}
DTC_INDEX = {0x2E:0x0327, 0x36:0x0404, 0x37:0x0405, 0x3F:0x0452,
             0x40:0x0453, 0x41:0x0461, 0x42:0x0462, 0x43:0x0463,
             0x53:0x0711, 0x54:0x0712, 0x55:0x0713}
# The short RAM addresses are evidence labels, not physical pin assignments.
CHANNELS = {
    0x99BB:("PID", "O2 bank 2 sensor 1", 0x3113E,"ABD6; PID 18",""),
    0x99BC:("PID", "O2 bank 1 sensor 1", 0x310F4,"ABD7; PID 14",""),
    0x99BD:("PID", "O2 bank 2 sensor 2", 0x3116A,"ABD8; ABDA; PID 19",""),
    0x99BE:("PID", "O2 bank 1 sensor 2", 0x31118,"ABD9; ABDC; PID 15",""),
    0x99C1:("conditional arithmetic","sample in four-byte average",0x51220,"A372; AFD6",""),
    0x99C2:("conditional arithmetic","sample in four-byte average",0x5121A,"A372; AFD6",""),
    0x99C3:("conditional arithmetic","sample in four-byte average",0x51228,"A372; AFD6",""),
    0x99C4:("conditional arithmetic","sample in four-byte average",0x51230,"A372; AFD6",""),
    0x99C5:("PID", "throttle position", 0x4FDD8,"A96C; 9C9C; PID 11",""),
    0x99C6:("threshold", "input threshold latch",0x58830,"9D50",""),
    0x99C7:("hypothesis", "supply-voltage candidate; threshold and compensation",0x588A6,
             "9D51; 9D3C; A327; A792; 80B6",""),
    0x99C8:("threshold", "input threshold latch",0x58810,"9D52",""),
    0x99CA:("DTC path", "knock sensor monitor signal",0x5D972,"9D6A; 9D68","P0327"),
    0x99CC:("DTC path", "fuel tank pressure sensor",0x38EAC,"9CA6","P0452; P0453"),
    0x99CD:("DTC path", "EGR position feedback",0x40E8A,"AD3A; AD3D","P0404; P0405"),
    0x99CE:("PID", "engine coolant temperature",0x38A2A,"A967; PID 05",""),
    0x99CF:("DTC path", "transmission fluid temperature",0x3D3A0,"A323; A324; A31A","P0712; P0713"),
    0x99D0:("PID", "intake air temperature",0x3897A,"A968; PID 0F",""),
    0x99D2:("DTC path", "fuel level sensor (selected in donor)",0x484FC,"A8CA; A8B8; BE1C","P0461; P0462; P0463"),
    0x99D3:("PID", "manifold absolute pressure",0x38CA4,"9CA8; A96A; PID 0B",""),
    0x99D4:("conditional DTC path", "alternate fuel level input",0x484F6,"A8CA; A8B8; BE1C","P0461; P0462; P0463"),
}
REGS = {0xABD6:2, 0xABD8:2, 0xABDA:4, 0x9D50:3, 0x9CAC:2, 0x9D6A:2,
        0xA327:1, 0xA967:1, 0xA968:1, 0xA96C:1, 0x9CA8:1, 0x9CD4:2,
        0x9D3C:2, 0xA792:2, 0x80B6:2, 0x9CA6:2, 0xA323:1, 0xA324:2,
        0xA31A:2, 0xA8CA:1, 0xA8B8:1, 0xA8B2:2, 0xA97F:1, 0xBE1C:1,
        0xA96A:2, 0x9C9C:1, 0x9D68:1}

def static_reports(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,
                "donor identity")
    # Confirm the Mode 01 request dispatch -> staged response -> common PID formatter.
    for pc,sig in {
        0x4F3F0:"2470 05b0 000239de 4ed2",
        0x431C8:"7041 4eb9 00061510", 0x431D0:"3438 ad1c",
        0x431E4:"4eb9 000634c4", 0x634D2:"4eb9 00060554",
        0x634E8:"4eb9 00030a18", 0x60574:"3430 35b0 00021676",
        0x30A26:"2470 55b0 000231c4 4ed2", 0x534B0:"30b0 05b0 00021fce",
        # Exact read/write instructions behind the PID and DTC claims.
        0x310F4:"1038 99bc c0fc 0021 80fc 0026",
        0x31114:"1238 99bd 1038 99be",
        0x3113E:"1038 99bb c0fc 0021 80fc 0026",
        0x3116A:"1238 99bd 1038 99be",
        0x030DC8:"1038 a967 c0fc 0003 5540",
        0x031022:"1038 a968 c0fc 0003 5540",
        0x030F2E:"1038 9ca8 c0fc 005e 0640 0a48 0280 0000ffff 80fc 00ff",
        0x031094:"1038 a96c",
        0x03897A:"1038 99d0", 0x038998:"11f0 01b0 00022740 a968",
        0x038A2A:"1038 99ce", 0x038A48:"11f0 01b0 00022740 a967",
        0x038CA4:"1238 99d3", 0x038CB6:"11c0 9ca8",
        0x04FDD8:"1438 99c5", 0x04FF0E:"11c0 a96c",
        0x03D3A0:"1038 99cf 11c0 a323",
        0x052B20:"1238 a323", 0x052B6A:"7055 4eb9 00053b4c",
        0x052BCC:"1238 a323", 0x052C16:"7054 4eb9 00053b4c",
        0x028F1E:"1038 99cc", 0x028F42:"7040 4eb9 00053b4c",
        0x028F80:"703f 4eb9 00053b4c",
        0x038EAC:"1038 99cc c0fc 0064 0440 1e00 31c0 9ca6",
        0x040E8A:"1038 99cd", 0x041108:"7036 4eb9 00053b4c",
        0x04112E:"7037 4eb9 00053b4c", 0x05D484:"1638 99cd",
        0x0484F6:"1238 99d4", 0x0484FC:"1238 99d2",
        0x048546:"7042 4eb9 00053b4c", 0x0485A4:"7043 60a0",
        0x048616:"7041 4eb9 00053b4c",
        0x05D972:"1838 99ca", 0x05D98E:"31c4 9d6a",
        0x054102:"1038 9d68 9038 9d67", 0x054154:"702e 4eb9 00053b4c",
        0x058810:"1038 99c8", 0x05881C:"11fc 0001 9d52",
        0x058830:"1038 99c6", 0x05883C:"11fc 0001 9d50",
        0x0588A6:"1038 99c7", 0x0588B2:"11fc 0001 9d51",
        0x051210:"4a38 adb2 6700 00e8",
        0x05121A:"1838 99c2", 0x051220:"1238 99c1",
        0x051228:"1838 99c3", 0x051230:"1838 99c4",
        0x051236:"5441 e449 11c1 a372",
        0x06040A:"1838 99c7", 0x06045A:"31c4 a792",
        0x062A30:"31c3 80b6", 0x05F6DC:"1638 99c7",
        0x05F6F8:"31c3 9d3c",
    }.items():
        st.expect(data,pc,sig)
    ref.require(st.longword(data,0x239DE+4)==0x4F3FA, "Mode 01 case")
    ref.require(data[0xB022:0xB026]==b"\x01\x01\x00\x00" and data[0xE73F]==0,
                "donor selection flags")
    ref.require(data[0x851E]==90 and data[0x87B6:0x87BA]==bytes.fromhex("BF BF B9 94"),
                "donor sensor constants")
    mask=st.longword(data,0x87B6)
    supported={0}|{p for p in range(1,33) if mask & (1<<(32-p))}
    ref.require(supported==set(PID_NAMES),"PID support set")
    pid_rows=[]
    for i in range(26):
        key, meta=struct.unpack_from(">HH",data,0x21676+4*i)
        if key not in supported: continue
        target=st.longword(data,0x231C4+4*i)
        pid_rows.append(dict(pid=f"{key:02X}",meaning=PID_NAMES[key],index=i,
                             key_at=ref.addr(0x21676+4*i),case_pc=ref.addr(target)))
    ref.require(len(pid_rows)==len(supported),"PID key coverage")
    dtc_rows=[]
    for i,code in DTC_INDEX.items():
        loc=0x21FCE+4*i
        ref.require(st.word(data,loc)==code,"DTC code " + hex(i))
        dtc_rows.append(dict(index=f"{i:02X}",record=ref.addr(loc),dtc=f"P{code:04X}"))
    channel_rows=[]
    for start,count,tx_base,cadence in SLICES:
        for i in range(count):
            a=(start+i)&65535
            level,role,pc,sinks,dtcs=CHANNELS.get(a,("unresolved","no individual role assigned",0,"",""))
            pid=PID_INPUTS.get(a)
            channel_rows.append(dict(address=ref.addr(start+i),period_rounds=cadence,
                  rx_entry=i+1,command_byte=f"{data[0x23A5A+i+1]:02X}",
                  preceding_tx_word=f"{st.word(data,tx_base+2*i):04X}",
                  same_entry_tx_word=f"{st.word(data,tx_base+2*(i+1)):04X}",
                  evidence=level,software_role=role,pid="" if pid is None else f"{pid:02X}",
                  dtc=dtcs,consumer_pc=ref.addr(pc) if pc else "",related_ram=sinks))
    return {"qspi_sensor_map.csv":ref.table(channel_rows),
            "qspi_pid_dispatch.csv":ref.table(pid_rows),
            "qspi_dtc_links.csv":ref.table(dtc_rows)}

def format_pids(data,snapshot):
    from replay_serial import Fixture
    from replay_reset import table_instruction
    import unicorn as uc
    f=Fixture(data)
    def exception(cpu,number,ctx):
        ref.require(number==11,"unexpected PID exception")
        table_instruction(cpu,f.reg,data,f.pc())
    f.cpu.hook_add(uc.UC_HOOK_INTR,exception)
    result={}
    for pid in sorted(PID_NAMES):
        # Each formatter call starts with the *same* captured application RAM.
        f.cpu.mem_write(0xFF0000,snapshot)
        f.cpu.reg_write(f.reg.UC_M68K_REG_A0,0xFFDFE8)
        f.cpu.reg_write(f.reg.UC_M68K_REG_D1,0)  # current data, not freeze frame
        kind=f.call(0x634C4,pid)&255
        ref.require(kind in (0,1,2),"PID width class")
        # Actual reply dispatch at 0431EA / 043240: 0=one, 1=two, 2=four.
        n=(1,2,4)[kind]
        result[pid]=bytes(f.cpu.mem_read(0xFFDFE8,n))
    ref.require(f.cpu.mem_read(0,ref.SIZE)==data,"formatter ROM unchanged")
    return result

def replay_trial(data,stimulus):
    from replay_reset import ColdBoot
    class Stimulus(ColdBoot):
        def __init__(self):
            self.counts=Counter()
            super().__init__(data)
        def until_idle(self,entry,limit):
            super().until_idle(entry,max(limit,750000))
        def complete_spi(self):
            # Preserve exact default cold boot. After boot, every modeled
            # response starts zeroed, preventing an injected byte leaking into
            # a different descriptor. Inject only within the periodic family.
            if self.round:
                rx=bytearray(32)
                if self.read(0xFC1C)&128:
                    desc=self.read(0xACE0,4)&65535
                    config=self.read(desc+12,4)
                    if config==0x23A6A:
                        dest=self.read(desc+8,4)
                        n=self.read(desc+22)
                        ref.require((dest,n) in [(a,c) for a,c,_,_ in SLICES],
                                    "periodic descriptor bounds")
                        ref.require(self.read(0xFC18,2)==0xA015 and
                                    self.read(0xFC1C,2)==0x8000+(n<<8),
                                    "periodic queue settings")
                        self.counts[(dest,n)]+=1
                        for a,v in stimulus.items():
                            if dest<=a<dest+n:
                                rx[2*(a-dest+1)+1]=v
                self.cpu.mem_write(0xFFFD00,bytes(rx))
            super().complete_spi()
    f=Stimulus()
    f.boot()
    for _ in range(ROUNDS): f.advance()
    ref.require(f.counts=={(BASE,10):48,(BASE+10,9):24,(BASE+19,8):2},
                "periodic response count")
    raw=bytes(f.cpu.mem_read(BASE,27))
    ref.require(raw==bytes(stimulus.get(a,0) for a in range(BASE,BASE+27)),
                "actual RX buffer differs from stimulus")
    ref.require(f.cpu.mem_read(0,ref.SIZE)==data,"ROM changed")
    snap=bytes(f.cpu.mem_read(0xFF0000,65536))
    return format_pids(data,snap),{a:snap[a:a+n] for a,n in REGS.items()}

def check_average(data):
    """Exercise the gated four-sample sum block in isolation, not quiet boot."""
    from replay_serial import Fixture
    for values in ((0,0,0,0),(20,40,60,80),(128,0,0,0),(0,128,0,0),
                   (0,0,128,0),(0,0,0,128),(255,255,255,255),(1,1,0,0)):
        f=Fixture(data)
        f.put(0xADB2,1)
        f.cpu.mem_write(0xFF99C1,bytes(values))
        f.call(0x51208,end=0x5123E)
        ref.require(f.read(0xA372)==(sum(values)+2)//4,"four-sample average")
        ref.require(f.cpu.mem_read(0,ref.SIZE)==data,"average ROM changed")

def _task(args):
    data,name,stim=args
    pid,ram=replay_trial(data,stim)
    return name,stim,pid,ram

def expected_pid(data,a,x,ram):
    if a in (0x99BB,0x99BC,0x99BD,0x99BE): return x*33//38
    if a in (0x99CE,0x99D0): return max(0,(3*data[0x22740+x]-2)//4)
    if a==0x99D3: return (94*x+0xA48)//255
    if a==0x99C5:
        return min(255,max(0,x-ram[0x9CAC][0])*data[0x851E]//64)
    raise ValueError("unknown PID input")

def dynamic_reports(data,jobs=1):
    from multiprocessing import Pool
    check_average(data)
    stimuli=[("baseline",{})]+[("single_80",{a:128}) for a in range(BASE,BASE+27)]
    stimuli += [("single_60" if a==0x99C5 else "single_40",
                 {0xFF0000|a:96 if a==0x99C5 else 64}) for a in PID_INPUTS]
    stimuli += [("supply_candidate",{0xFF99C7:128}),
                ("supply_plus_level",{0xFF99C7:128,0xFF99D2:128})]
    tasks=[(data,name,s) for name,s in stimuli]
    if jobs==1:
        results=list(map(_task,tasks))
    else:
        with Pool(jobs) as pool: results=pool.map(_task,tasks)
    _,_,base_pid,base_ram=results[0]
    ref.require(base_pid[0]==bytes.fromhex("BFBFB994") and base_pid[19]==b"\x33",
                "supported PIDs and two-bank sensor bitmap")
    rows=[]
    for name,stim,pids,ram in results:
        if name.startswith("single"):
            a,x=next(iter(stim.items()))
            if (a&65535) in PID_INPUTS:
                pid=PID_INPUTS[a&65535]
                ref.require(pids[pid][0]==expected_pid(data,a&65535,x,ram),"PID formula")
                ref.require(pids[pid][0]!=base_pid[pid][0],f"expected unique PID response {a:06X}={x:02X}")
                ref.require(all(pids[p]==base_pid[p] for p in pids if p!=pid),
                            f"unexpected other tested PID response {a:06X}={x:02X}")
        row=dict(case=name,stimulus="; ".join(f"{a:06X}={v:02X}" for a,v in stim.items()),
                 rounds=ROUNDS,changed_pids=" ".join(f"{p:02X}" for p in pids
                                                       if pids[p]!=base_pid[p]),
                 changed_ram=" ".join(f"{a:04X}" for a in ram if ram[a]!=base_ram[a]))
        row.update({f"pid_{p:02X}":v.hex().upper() for p,v in pids.items()})
        row.update({f"ram_{a:04X}":v.hex().upper() for a,v in ram.items()})
        rows.append(row)
    return {"qspi_sensor_stimuli.csv":ref.table(rows)}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path)
    p.add_argument("--static-only",action="store_true")
    p.add_argument("--jobs",type=int,default=1)
    p.add_argument("--emit",type=Path,help="write reports to a new directory")
    args=p.parse_args()
    ref.require(args.jobs>=1,"positive job count")
    data=args.image.read_bytes()
    r=static_reports(data)
    if not args.static_only: r.update(dynamic_reports(data,args.jobs))
    if args.emit: args.emit.mkdir(parents=True,exist_ok=False)
    for name,content in r.items():
        if args.emit: (args.emit/name).write_text(content,encoding="utf-8")
        else: ref.require((ref.ROOT/name).read_text()==content,"stale "+name)
    print("Verified",", ".join(r))
    if not args.static_only: print("38 complete cold-boot trials and 8 isolated average checks")

if __name__=="__main__": main()
