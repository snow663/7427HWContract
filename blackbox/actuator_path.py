"""Offline replay of voltage compensation and eight-channel register updates.

Exact donor only; no live hardware, modified ROM, or physical actuator model.
CPU32 table instructions use the existing replay_reset host implementation.
"""
import argparse
import hashlib
from itertools import product
from pathlib import Path
import struct

import reference as ref
from replay_reset import table_instruction
from replay_serial import Fixture

VOLTAGE = 0x99C7
GAIN = 0xA792
SECONDARY = 0xA790
BANK = 0x8020
CONTROL = 0x8096
OFFSET = 0x80B6
PATHS = ((0x5B468, 0xAD42, 0xAC54, 0xAC56, 0x40),
         (0x5D0A8, 0xAD64, 0xAC58, 0xAC5A, 0x20))


def word(data, a):
    return struct.unpack_from(">H", data, a)[0]


def table(data, base, index):
    """Independent arithmetic reference: Q8 index, signed slope rounding."""
    i, frac = divmod(index, 256)
    left, right = struct.unpack_from(">HH", data, base + 2*i)
    slope = (right-left)*frac
    magnitude = (abs(slope)+128)//256
    return left + (-magnitude if slope < 0 else magnitude)


def voltage_reference(data, code):
    x = max(45, min(175, code))
    index = (x-45)*128//5
    gain_table = table(data, 0xAF5A, index)
    offset_table = table(data, 0xAF78, index)
    gain = max(1, min(65535, gain_table*word(data, 0xAF58)//2048))
    return (x, index, gain_table, offset_table, gain,
            min(65535, gain*word(data, 0xAF32)//5312),
            offset_table*data[0xAF76]//2048)


class Replay(Fixture):
    def __init__(self, data):
        import unicorn as uc
        super().__init__(data)
        self.data = data
        self.events = []
        self.cpu.hook_add(uc.UC_HOOK_INTR, self.exception)
        self.cpu.hook_add(uc.UC_HOOK_MEM_WRITE, self.record)
        self.cpu.reg_write(self.reg.UC_M68K_REG_SR, 0x2000)

    def exception(self, cpu, number, context):
        ref.require(number == 11, f"unexpected exception {number} at {self.pc():06X}")
        table_instruction(cpu, self.reg, self.data, self.pc())

    def record(self, cpu, access, address, size, value, context):
        ea = address & 0xFFFFFF
        if 0xFF8000 <= ea < 0xFF8800:
            if self.pc() in (0x62A50, 0x62A68):
                ref.require(self.cpu.reg_read(self.reg.UC_M68K_REG_SR) & 0x0700 == 0x0700,
                            "bank write without interrupt mask")
            self.events.append((self.pc(), ea & 0xFFFF, size,
                                value & ((1 << (8*size))-1)))


def seed_bank(f, control):
    count = word(f.data, 0xA9CA)
    ref.require(count == 8, "donor channel count")
    values = [0, 1, 0x100, 0x7fff, 0x8000, 0xff00, 0xfffe, 0xffff]
    for i, value in enumerate(values):
        f.put(BANK+2*i, value, 2)
    f.put(BANK-2, 0xBEEF, 2)
    f.put(BANK+2*count, 0xCAFE, 2)
    f.put(CONTROL, control, 2)
    f.events.clear()
    return values


def verify_bank(f, initial, control, delta):
    actual = [(value + delta) & 0xFFFF for value in initial]
    expected_events = [(0x62A50, CONTROL, 2, control & 0x7FFF)] + [
        (0x62A68, BANK+2*i, 2, value) for i, value in enumerate(actual)]
    ref.require(f.events == expected_events, f"bank writes: {f.events}")
    ref.require([f.read(BANK+2*i, 2) for i in range(len(initial))] == actual, "bank values")
    ref.require(f.read(BANK-2, 2) == 0xBEEF and
                f.read(BANK+2*len(initial), 2) == 0xCAFE, "bank guards")
    ref.require(f.read(CONTROL, 2) == control & 0x7FFF, "control word")
    ref.require(f.cpu.reg_read(f.reg.UC_M68K_REG_SR) & 0x2700 == 0x2000, "restored IPL")


def voltage_sweep(data):
    f = Replay(data)
    rows = []
    for code in range(256):
        f.put(VOLTAGE, code)
        f.put(GAIN, 0xFFFF, 2)
        f.put(SECONDARY, 0xFFFF, 2)
        f.put(OFFSET, 0xFFFF, 2)
        f.events.clear()
        f.call(0x6040A)
        f.call(0x629EE)
        x, index, a, b, gain, secondary, offset = voltage_reference(data, code)
        ref.require((f.read(GAIN, 2), f.read(SECONDARY, 2), f.read(OFFSET, 2)) ==
                    (gain, secondary, offset), f"voltage result {code}")
        ref.require(f.events == [(0x62A30, OFFSET, 2, offset)], "voltage write")
        rows.append(dict(raw_99C7=code, clamped=x, index_Q8=index,
                         AF5A_result=a, AF78_result=b, A792=gain,
                         A790=secondary, FF80B6=offset))
    return rows


def parent_reference(data, base, ect, pressure, multiplier, correction, gain):
    a = table(data, base, ect*16)
    b = table(data, 0xAD2E, (max(0x3400, pressure)-0x3400)//8)
    if correction:
        b = min(0x1000, b*multiplier//2048)
    intermediate = min(65535, a*b//2048)
    delta = min(32767, intermediate*5312//gain)
    return intermediate, delta


def command_trials(data):
    rows = []
    f = Replay(data)
    for control in (0xFFFF, 0x01A5):
        for delta in (0, 1, 0x7fff, 0x8000, 0xffff):
            initial = seed_bank(f, control)
            f.call(0x62A36, delta)
            verify_bank(f, initial, control, delta)
    for entry, base, mid, final, flag in PATHS:
        for code in (0, 45, 125, 128, 175, 255):
            gain = voltage_reference(data, code)[4]
            for numerator in (0, 1, 0x1000, 0x7fff, 0xffff):
                initial = seed_bank(f, 0xA5A5)
                f.put(GAIN, gain, 2)
                tail = 0x5B504 if entry == 0x5B468 else 0x5D124
                f.call(tail, numerator, end=tail+0x1e)
                delta = min(32767, numerator*5312//gain)
                ref.require(f.read(final, 2) == delta, "tail RAM mirror")
                verify_bank(f, initial, 0xA5A5, delta)
        for code in (45, 125, 175):
            gain = voltage_reference(data, code)[4]
            for ect in (0, 64, 128, 192, 255):
                for pressure in (0x2000, 0x3400, 0x5800, 0x7fff):
                    for correction in (0, 1):
                        for multiplier in (0x0800, 0x2000) if correction else (0x0800,):
                            initial = seed_bank(f, 0xA5A5)
                            for a, v, width in ((GAIN,gain,2),(0xBE84,ect,1),
                                    (0xBE86,pressure,2),(0xBE9A,correction,1),
                                    (0xAC64,multiplier,2),(0x9D40,1,1),
                                    (0x9D47,0,1),(0xBE99,1,1),
                                    (0x9D3E,0,1),(0x9D3F,0,1),
                                    (0x9D43,0,1)):
                                f.put(a, v, width)
                            intermediate, delta = parent_reference(
                                data, base, ect, pressure, multiplier, correction, gain)
                            f.call(entry)
                            ref.require((f.read(mid,2), f.read(final,2), f.read(0x9D43)) ==
                                        (intermediate, delta, flag),
                                        f"parent {entry:X}: {ect} {pressure} {correction}")
                            verify_bank(f, initial, 0xA5A5, delta)
                            rows.append(dict(entry=ref.addr(entry),raw_99C7=code,
                                ECT_BE84=ect,pressure_BE86=pressure,correction=correction,
                                multiplier_AC64=multiplier,voltage_gain=gain,
                                intermediate=intermediate,bank_delta=delta))
                            f.events.clear()
                            f.call(entry)  # Gate latched: no second publication.
                            ref.require(not f.events, "duplicate event")
    return rows


def wrapper_gates(data):
    """Exercise common call-site gates, ordering, non-reentry and local gates."""
    f = Replay(data)
    # Lower wrapper: supply separate gate bytes and all three local flags.
    # No assumption that the bytes represent particular electrical inputs.
    for ready, allow, a, b, c, done_a, done_b in product((0, 1), repeat=7):
        initial = seed_bank(f, 0xFFFF)
        gain = voltage_reference(data, 125)[4]
        for addr, value, width in ((GAIN,gain,2),(0xBE84,128,1),
                (0xBE86,0x5800,2),(0xBE9A,0,1),
                (0x9D83,ready,1),(0x9D82,ready,1),(0xBE98,allow,1),
                (0x9D47,a,1),(0x9D40,b,1),(0xBE99,c,1),
                (0x9D3E,done_a,1),(0x9D3F,done_b,1),(0x9D43,0,1)):
            f.put(addr,value,width)
        expected_a = bool(ready and allow and (a or b) and c and not done_a)
        expected_b = bool(ready and b and not done_b)
        f.call(0x65698)
        expected = []
        flag = 0
        for yes, (_, base, _, _, mask) in zip((expected_a, expected_b), PATHS):
            if yes:
                _, delta = parent_reference(data,base,128,0x5800,0,0,gain)
                initial = [(v+delta)&0xFFFF for v in initial]
                expected += [(0x62A50,CONTROL,2,0x7FFF)] + [
                    (0x62A68,BANK+2*i,2,v) for i,v in enumerate(initial)]
                flag |= mask
        ref.require(f.events==expected and f.read(0x9D43)==flag,
                    f"wrapper gate inputs {ready,allow,a,b,c,done_a,done_b}")

    # Both bytes nonzero is not sufficient: their bitwise intersection must be.
    for a,b in ((1,2),(2,1),(0x80,0x80),(0x81,0x80)):
        seed_bank(f,0xFFFF)
        for addr,value in ((0x9D83,a),(0x9D82,b),(0xBE98,1),(0x9D40,1),
                (0xBE99,1),(0x9D3E,0),(0x9D3F,0),(0x9D43,0)):
            f.put(addr,value)
        f.call(0x65698)
        ref.require(len(f.events)==(18 if a&b else 0), "bit-intersection gate")

    # Outer wrapper suppresses both events when either independent gate is set.
    for running, inhibited in product((0, 1), repeat=2):
        seed_bank(f, 0xFFFF)
        for addr,value in ((0x9D83,1),(0x9D82,1),(0xBE98,1),(0x9D40,1),
                (0xBE99,1),(0x9D3E,0),(0x9D3F,0),(0x9A96,running),
                (0x9D43,inhibited*8)):
            f.put(addr,value)
        f.call(0x659C6)
        enabled = not (running or inhibited)
        ref.require(len(f.events)==(18 if enabled else 0), "outer wrapper gate")
        ref.require(f.read(0x9D43)==(0x60 if enabled else inhibited*8),
                    "outer wrapper flags")
        ref.require(f.cpu.reg_read(f.reg.UC_M68K_REG_SR)&0x2700==0x2000,
                    "outer wrapper restored IPL")


def chip_select(data):
    """ROM-derived alternate CSPAR1/CSBOOT branches leave CS4 unchanged."""
    f = Replay(data)
    f.cpu.mem_map(0x94000,4096)
    for signature in (0, 0x4145442A):
        f.cpu.mem_write(0x94000, signature.to_bytes(4, "big"))
        f.call(0x4FF5C)
        ref.require((f.read(0xFA44,2), f.read(0xFA5C,2), f.read(0xFA5E,2)) ==
                    (0x0ACF, 0xFF80, 0x5BE0), "CS4 configuration")


def run(data):
    ref.require(len(data)==ref.SIZE and hashlib.sha256(data).hexdigest()==ref.SHA,
                "different donor image")
    chip_select(data)
    volt = voltage_sweep(data)
    cmd = command_trials(data)
    wrapper_gates(data)
    return {"actuator_voltage.csv":ref.table(volt), "actuator_events.csv":ref.table(cmd)}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("image", type=Path)
    p.add_argument("--emit", type=Path, help="write reports to new directory")
    args = p.parse_args()
    reports = run(args.image.read_bytes())
    if args.emit:
        args.emit.mkdir(parents=True,exist_ok=False)
    for name, content in reports.items():
        if args.emit:
            (args.emit/name).write_text(content)
        else:
            ref.require((ref.ROOT/name).read_text()==content, "stale "+name)
    print("Verified CS4 on both signature paths, 256 voltage values, 10 direct bank "
          "trials, 60 tail trials, 360 full parent trials, 360 duplicate gates and 136 wrapper gate cases.")


if __name__ == "__main__":
    main()
