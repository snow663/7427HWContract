"""Read-only QSPI queue inventory for the identified OS 16263425 donor.

Static records and offline replay are separate. No physical SPI or VPW I/O,
nonvolatile writes, or external data is supplied by this program.
"""
from collections import Counter, defaultdict
from pathlib import Path
import argparse
import struct
import hashlib

import reference as ref
import serial_trace as st

ROUNDS = 512
LAUNCH_SITES = (0x1BDA, 0x47DF4, 0x47E56, 0x47EBE, 0x47F4E,
                0x596A4, 0x59700, 0x5EC88)
CONFIGS = (0x223F6, 0x22400, 0x2240A, 0x22414, 0x2241E, 0x22428,
           0x22432, 0x231BA, 0x23A6A)
READ_CASES = {2: 0x2B4E6, 3: 0x2B538, 4: 0x2B5A8, 5: 0x2B600,
              6: 0x2B652, 7: 0x2B6AE, 8: 0x2B700, 9: 0x61B32}
POLLED = {
    0x47DF4: (0x222B6, 0x22256, 0xFF9804, 1, 8, 2),
    0x47E56: (0x222D6, 0x22256, 0xFF9814, 1, 8, 2),
    0x47EBE: (0x222F6, 0x22246, 0xFFC030, 1, 12, 2),
    0x596A4: (0x22EAA, 0x23A5A, 0xFF99BB, 1, 16, 1),
    0x59700: (0x22ECA, 0x23A5A, 0xFF99CB, 1, 12, 1),
}


def hexes(values, digits):
    return " ".join(f"{x:0{digits}X}" for x in values)


def cfg(data, address):
    command, spcr0, spcr1, skip, low_only = struct.unpack_from(">IHHBB", data, address)
    ref.require(command + 16 <= len(data) and skip in (0, 1) and low_only in (0, 1),
                "configuration layout " + ref.addr(address))
    return command, spcr0, spcr1, skip, 1 if low_only else 2


def default_width(spcr0):
    # MC68332 comparison model: BITS[13:10], zero encodes 16.
    return ((spcr0 >> 10) & 15) or 16


def modes(spcr0, commands):
    # BITSE=0 uses 8 bits; BITSE=1 uses the SPCR0 field.
    widths = tuple(default_width(spcr0) if c & 0x40 else 8 for c in commands)
    return dict(spi_mode=2 * bool(spcr0 & 0x200) + bool(spcr0 & 0x100),
                clock_divisor=2 * (spcr0 & 255),
                bits_per_entry=" ".join(map(str, widths)),
                clocks=sum(widths),
                pcs=hexes((c & 15 for c in commands), 1))


def descriptor(data, selector):
    """Verify the fixed descriptor builder instructions and extract operands."""
    pc = READ_CASES[selector]
    if selector == 9:
        st.expect(data, 0x2B6A4, "4eb9 00061b2e")
        ref.require(st.longword(data, 0x23346 + selector*4) == 0x2B6A4, "case 9")
    else:
        ref.require(st.longword(data, 0x23346 + selector*4) == pc, "read selector")
    for offset, prefix in ((0, "287c"), (6, "227c"), (12, "207c")):
        st.expect(data, pc+offset, prefix)
    config, dest, tx = (st.longword(data, pc+offset+2) for offset in (0, 6, 12))
    raw = st.word(data, pc+20)
    count = st.word(data, pc+36)
    base = 0xFF0000 | raw
    for offset, op, field in ((18, "42b8", 0), (22, "21c8", 4),
                              (26, "21c9", 8), (30, "21cc", 12),
                              (40, "42b8", 16), (44, "4278", 20)):
        st.expect(data, pc+offset, f"{op} {raw+field:04x}")
    st.expect(data, pc+34, f"11fc {count:04x} {raw+22:04x}")
    st.expect(data, pc+48, f"207c {base:08x} 4eb9 00063b3e")
    ref.require(config in CONFIGS and 0 < count <= 16, "descriptor fields")
    command, spcr0, spcr1, skip, width = cfg(data, config)
    entries = count + skip
    ref.require(entries <= 16, "queue extent")
    commands = data[command:command+entries]
    words = struct.unpack_from(">" + "H"*entries, data, tx)
    return dict(selector=selector, builder=ref.addr(pc), submit=ref.addr(pc+54),
                descriptor=ref.addr(base), config=ref.addr(config),
                tx_source=ref.addr(tx), rx_destination=ref.addr(dest), rx_skip=skip,
                rx_count=count, rx_bytes_per_item=width,
                spcr0=f"{spcr0:04X}", spcr1=f"{spcr1:04X}",
                spcr2=f"{0x8000 | ((entries-1)<<8):04X}",
                command_bytes=hexes(commands, 2), tx_words=hexes(words, 4),
                **modes(spcr0, commands))


def static_reports(data):
    ref.require(len(data) == ref.SIZE and hashlib.sha256(data).hexdigest() == ref.SHA,
                "donor identity")
    st.check_qspi(data)
    ref.require(st.word(data,0x23BAC)==0x8000 and data[0x23BAA]==0, "queue control defaults")
    st.expect(data, 0x5EC54, "4a29 0008 6706 1628 0016 6006 1628 0016 5303")
    # Aligned exact BSET opcode, bit, absolute-short destination; not every possible SPE write.
    sig = bytes.fromhex("08f8 0007 fc1a")
    found = tuple(p for p in range(0, len(data)-len(sig)+1, 2) if data[p:p+6] == sig)
    ref.require(found == LAUNCH_SITES, "direct SPE launch sites")
    config_rows = []
    for address in CONFIGS:
        command, spcr0, spcr1, skip, width = cfg(data, address)
        config_rows.append(dict(config=ref.addr(address), command_table=ref.addr(command),
                                spcr0=f"{spcr0:04X}", spcr1=f"{spcr1:04X}",
                                rx_skip=skip, rx_bytes_per_item=width,
                                default_bits=default_width(spcr0),
                                command_template=hexes(data[command:command+16], 2),
                                clock_divisor=2*(spcr0&255)))
    descriptions = {0x1BDA: ("boot", "not reached", "002470", "002480"),
        0x47DF4: ("application polled", "reached", "022256", "0222B6"),
        0x47E56: ("application polled", "reached", "022256", "0222D6"),
        0x47EBE: ("application polled", "reached", "022246", "0222F6"),
        0x47F4E: ("conditional polled", "not reached", "022296", "RAM FFC382"),
        0x596A4: ("application polled", "reached", "023A5A", "022EAA"),
        0x59700: ("application polled", "reached", "023A5A", "022ECA"),
        0x5EC88: ("common IRQ start", "reached", "descriptor", "descriptor")}
    launch_rows = [dict(pc=ref.addr(pc), encoding=sig.hex(" ").upper(), context=descriptions[pc][0],
                       quiet_status=descriptions[pc][1], command_source=descriptions[pc][2],
                       tx_source=descriptions[pc][3]) for pc in found]
    return {"qspi_launch_sites.csv": ref.table(launch_rows),
            "qspi_configs.csv": ref.table(config_rows),
            "qspi_read_descriptors.csv": ref.table([descriptor(data, i) for i in READ_CASES])}


def isolated_builders(data):
    from replay_serial import Fixture
    for selector in READ_CASES:
        row = descriptor(data, selector)
        pc, submit, d, tx, rx, config = (int(row[k], 16) for k in
            ("builder", "submit", "descriptor", "tx_source", "rx_destination", "config"))
        n, skip, width = (row[k] for k in ("rx_count", "rx_skip", "rx_bytes_per_item"))
        f = Fixture(data)
        # Execute the actual case's straight-line builder only, stopping before JSR.
        f.call(pc, end=submit)
        ref.require(f.cpu.reg_read(f.reg.UC_M68K_REG_A0) == d, "builder A0")
        ref.require(bytes(f.cpu.mem_read(d, 23)) == struct.pack(">IIIIIHB",
            0, tx, rx, config, 0, 0, n), "builder descriptor")
        f.put(0xACE0, d, 4)
        f.call(0x5EC0E)
        ref.require(f.read(0xFC18, 2) == int(row["spcr0"],16), "SPCR0")
        ref.require(f.read(0xFC1A, 2) == int(row["spcr1"],16)|0x8000, "SPE")
        ref.require(f.read(0xFC1C, 2) == int(row["spcr2"],16), "queue range")
        command = int(row["config"],16)
        command = st.longword(data, command)
        ref.require(bytes(f.cpu.mem_read(0xFFFD40,16)) == data[command:command+16], "command copy")
        ref.require(bytes(f.cpu.mem_read(0xFFFD20,32)) == data[tx:tx+32], "TX copy")
        pattern = bytes(x for i in range(16) for x in (0x40+i,0x90+i))
        f.cpu.mem_write(0xFFFD00, pattern)
        f.cpu.mem_write(rx-1, b"\xA5"*(n*width+2))
        f.put(0xFC1F,0x80)
        f.call(0x5EB86)
        expected = pattern[skip*2:(skip+n)*2]
        if width==1: expected=expected[1::2]
        ref.require(bytes(f.cpu.mem_read(rx-1,n*width+2)) == b"\xA5"+expected+b"\xA5",
                    "received destination and guards")
        ref.require(f.read(0xACE0,4)==0 and f.read((d&65535)+20,2)==1,
                    "completion event")
        ref.require(f.cpu.mem_read(0,ref.SIZE)==data,"ROM changed")


def observe(data):
    from replay_reset import ColdBoot

    class Trace(ColdBoot):
        def __init__(self, image):
            self.launches = []
            self.pending = None
            self.selectors = []
            self.submission = {}
            self.buffer_access = {}
            super().__init__(image)

        def until_idle(self, entry, limit):
            super().until_idle(entry, max(limit, 750000))

        def instruction(self, cpu, pc, size, context):
            if pc == 0x2B3A0:
                selector = cpu.reg_read(self.reg.UC_M68K_REG_D3) & 65535
                target = st.longword(self.data,0x23346+4*selector)
                ref.require(cpu.reg_read(self.reg.UC_M68K_REG_A1)==target, "selector target")
                self.selectors.append(selector)
            if pc in (0x63B3E,0x63B76):
                address = cpu.reg_read(self.reg.UC_M68K_REG_A0) & 0xFFFFFF
                ret = self.read(cpu.reg_read(self.sp)&65535,4)
                st.expect(self.data,ret-6,f"4eb9 {pc:08x}")
                self.submission[address] = ret-6
            super().instruction(cpu,pc,size,context)

        def watch_buffer(self, operation, address, size):
            a=address&0xFFFFFF
            regions=((0xFF99BB,0xFF99D6,"periodic byte buffer"),(0xFFA3A0,0xFFA3A6,"paired exchange buffer"))
            for start,end,name in regions:
                if a<end and a+size>start:
                    key=(name,operation,self.pc(),a,size)
                    if key not in self.buffer_access: self.buffer_access[key]=[0,self.round,self.round]
                    record=self.buffer_access[key]
                    record[0]+=1
                    record[2]=self.round

        def on_read(self,cpu,access,address,size,value,context):
            self.watch_buffer("read",address,size)
            super().on_read(cpu,access,address,size,value,context)

        def on_write(self,cpu,access,address,size,value,context):
            self.watch_buffer("write",address,size)
            super().on_write(cpu,access,address,size,value,context)
            if (address&0xFFFFFF != 0xFFFC1A or size not in (1,2)
                or not (value>>(8*(size-1)))&128 or self.read(0xFC1A)&128):
                return
            pc=self.pc()
            ref.require(pc in LAUNCH_SITES and self.pending is None,"launch ownership")
            spcr0,spcr1,spcr2=(self.read(r,2) for r in (0xFC18,0xFC1A,0xFC1C))
            first,last=spcr2&15,(spcr2>>8)&15
            ref.require(first==0 and last<16 and not spcr2&0x4000,"queue bounds")
            cmds=tuple(self.read(0xFD40+i) for i in range(first,last+1))
            words=tuple(self.read(0xFD20+2*i,2) for i in range(first,last+1))
            if spcr2&0x8000:
                d=self.read(0xACE0,4)&0xFFFFFF
                ref.require(pc==0x5EC88 and d in self.submission,"descriptor origin")
                tx,rx,config=(self.read((d+off)&65535,4)&0xFFFFFF for off in (4,8,12))
                count=self.read((d+22)&65535)
                command,c0,c1,skip,width=cfg(self.data,config)
                ref.require((spcr0,spcr1)==(c0,c1),"descriptor control")
                ref.require(last+1==count+skip,"descriptor queue entries")
                ref.require(bytes(self.cpu.mem_read(command,16))==bytes(self.cpu.mem_read(0xFFFD40,16)),
                            "live command RAM vs config")
                ref.require(bytes(self.cpu.mem_read(tx,32))==bytes(self.cpu.mem_read(0xFFFD20,32)),
                            "live TX RAM vs source")
                submit=self.submission[d]
            else:
                ref.require(pc in POLLED,"new polled launch")
                tx,command,rx,skip,count,width=POLLED[pc]
                ref.require(bytes(self.cpu.mem_read(0xFFFD40,16))==self.data[command:command+16]
                            and bytes(self.cpu.mem_read(0xFFFD20,32))==self.data[tx:tx+32],
                            "polled queue vs ROM")
                d=config=submit=0
            row=dict(launch_pc=ref.addr(pc),method="irq" if spcr2&0x8000 else "poll",
                submit_pc=ref.addr(submit) if submit else "",descriptor=ref.addr(d) if d else "",
                config=ref.addr(config) if config else "",tx_source=ref.addr(tx),
                rx_destination=ref.addr(rx) if rx else "",rx_skip=skip,rx_count=count,
                rx_bytes_per_item=width,portqs=f"{self.read(0xFC15):02X}",
                spcr0=f"{spcr0:04X}",spcr1_before_spe=f"{spcr1:04X}",spcr2=f"{spcr2:04X}",
                first_entry=first,last_entry=last,
                command_bytes=hexes(cmds,2),tx_words=hexes(words,4),**modes(spcr0,cmds))
            self.pending=(self.round,row)

        def complete_spi(self):
            ref.require(self.pending is not None,"completion without launch")
            self.launches.append(self.pending)
            self.pending=None
            super().complete_spi()

    f=Trace(data)
    f.boot()
    for _ in range(ROUNDS):
        f.advance()
    ref.require(f.pending is None and len(f.launches)==f.polled+f.irqs[65],"launch/completion total")
    ref.require(f.polled==5 and f.returns==sum(f.irqs.values()),"peripheral model")
    ref.require(Counter(f.selectors)=={5:1,7:1,9:1},"quiet descriptor selectors")
    ref.require(f.sent==[(7,bytes.fromhex("A8 53 10 04"))],"quiet output")
    ref.require(f.cpu.mem_read(0,ref.SIZE)==data,"ROM changed")
    groups=defaultdict(list)
    event_rows=[]
    for ordinal,(round_number,row) in enumerate(f.launches,1):
        key=tuple(row.items())
        if key not in groups: ident=len(groups)+1
        else: ident=groups[key][0][0]
        groups[key].append((ident,round_number))
        event_rows.append(dict(ordinal=ordinal,round=round_number,group=ident))
    rows=[]
    for key,events in groups.items():
        rows.append(dict(group=events[0][0],visits=len(events),first_round=events[0][1],
                         last_round=events[-1][1],**dict(key)))
    ref.require(len(rows)==12 and len(event_rows)==809,"quiet group count")
    buffer_rows=[dict(buffer=name,operation=op,pc=ref.addr(pc),address=ref.addr(a),
            width_bytes=width,visits=v[0],first_round=v[1],last_round=v[2])
            for (name,op,pc,a,width),v in sorted(f.buffer_access.items())]
    return {"qspi_quiet_groups.csv":ref.table(rows),"qspi_quiet_events.csv":ref.table(event_rows),
            "qspi_buffer_accesses.csv":ref.table(buffer_rows)}


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path)
    p.add_argument("--static-only",action="store_true")
    p.add_argument("--emit",type=Path,help="write reports to a new directory")
    a=p.parse_args()
    data=a.image.read_bytes()
    reports=static_reports(data)
    if not a.static_only:
        isolated_builders(data)
        reports.update(observe(data))
    if a.emit:
        a.emit.mkdir(parents=True,exist_ok=False)
    for name,content in reports.items():
        if a.emit: (a.emit/name).write_text(content,encoding="utf-8")
        else: ref.require((ref.ROOT/name).read_text(encoding="utf-8")==content,"stale "+name)
    print("Verified",", ".join(reports))
    if not a.static_only: print("8 isolated builders and 809 completed quiet transfers checked")


if __name__=="__main__":
    main()
