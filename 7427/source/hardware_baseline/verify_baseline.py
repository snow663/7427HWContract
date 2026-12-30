#!/usr/bin/env python3
"""Execute the exact baseline bytes with a limited F1-shaped CPU/timer fixture.

This fixture models the register relocation, 1 KiB RAM, 96 register bytes,
divide-16 free-running counter, W1C compare flags, mask, and interrupt frames.
IO/chip-select electrical effects, external event arrivals, reset electrical
behavior, COP expiry, bus-cycle phases and real deadlines are NOT modeled.
"""
from pathlib import Path
import unittest
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0,str(ROOT/'hac31_romsim'))
from romsim.hc11_core import HC11CPU, HC11Memory
from romsim.devices import TimerDevice
from build_baseline import generate, NAME

class PrescaledTimer(TimerDevice):
    def __init__(self):
        super().__init__()
        self.remainder = 0

    def tick(self, clocks):
        divisor = (1,4,8,16)[self.regs[0x24] & 3]
        counts,self.remainder=divmod(self.remainder+clocks,divisor)
        if counts:
            super().tick(counts)

class Fixture(HC11Memory):
    ALLOWED = {0x103d,0x300c,0x300d,0x301a,0x301b,0x3020,0x3021,
               0x3022,0x3023,0x3024,0x3028,0x302b,0x302c,0x302d,0x3035,
               0x3038,0x3039,0x303a,0x303c,0x305c,0x305d,0x305e,0x305f}
    def __init__(self,image):
        super().__init__()
        self.internal_ram=bytearray(1024)
        self.internal_regs=bytearray(96)
        self.load_bin(image)
        self.writes=[]
        self.cpu=HC11CPU(self)
        self.cpu.reset()

    def reset(self):
        super().reset()
        self.internal_ram[:]=b'\xa5'*1024
        self.internal_regs[:]=bytes(96)
        self.internal_regs[0x38]=0xff # demonstrate OPT2 RMW preserves unrelated bits
        self.timer=PrescaledTimer()
        self.writes.clear()

    def _is_internal_reg(self,address):
        return self.reg_base <= address < self.reg_base+96

    def read8(self,address):
        if self._is_internal_reg(address) and 0x0e<=address-self.reg_base<=0x27:
            return self.timer.read(address-self.reg_base)
        return super().read8(address)

    def write8(self,address,value):
        value &= 255
        if not (address in self.ALLOWED or 0<=address<=9 or 0x03c0<=address<=0x03ff):
            raise AssertionError(f'out-of-contract write {address:04X}={value:02X}')
        self.writes.append((self.cycle_counter,address,value))
        if self._is_internal_reg(address) and 0x0e<=address-self.reg_base<=0x27:
            self.timer.write(address-self.reg_base,value)
        else:
            super().write8(address,value)

    def run_to_wait(self,limit=250):
        for _ in range(limit):
            if self.cpu.waiting:
                return
            self.cpu.step()
        raise AssertionError('did not reach WAI')

    def advance_to_compare(self):
        old=self.timer.counter
        compare=self.timer._word(0x1a)
        distance=(compare-old)&65535
        assert distance>0 and self.timer.regs[0x24]&3==3
        self.tick(distance*16-self.timer.remainder)
        assert self.timer.pending_vector()==0xffe4

    def service(self,vector):
        assert self.cpu.interrupt(vector)
        before=self.cpu.s.sp
        # The already-stacked WAI frame is not stacked a second time.
        assert before==0x03f6
        for _ in range(24):
            self.cpu.step()
            if self.cpu.s.sp==0x03ff:
                return
        raise AssertionError('interrupt did not RTI')

class BaselineTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.generated=generate()
        cls.image=cls.generated[NAME+'.bin']
        cls.meta=json.loads(cls.generated['build_manifest.json'])
        cls.symbols={k:int(v,16) for k,v in cls.meta['symbols'].items()}

    def ready(self):
        f=Fixture(self.image)
        f.run_to_wait()
        self.assertEqual(f.read16(0),0x7427)
        self.assertEqual(f.cpu.s.sp,0x03f6)
        return f

    def test_committed_artifacts_and_hex_address_membership(self):
        for name,data in self.generated.items():
            self.assertEqual((HERE/name).read_bytes(),data,name)
        parsed={}
        for line in self.generated[NAME+'.hex'].decode().splitlines():
            rec=bytes.fromhex(line[1:])
            self.assertEqual(sum(rec)&255,0)
            n=rec[0]; self.assertEqual(n,len(rec)-5)
            a=int.from_bytes(rec[1:3],'big')
            if rec[3]==1:
                self.assertEqual(rec,b'\x00\x00\x00\x01\xff')
                break
            self.assertEqual(rec[3],0)
            for i,v in enumerate(rec[4:-1]):
                self.assertNotIn(a+i,parsed)
                parsed[a+i]=v
        self.assertEqual(set(parsed),set(range(0x7100,self.symbols['CODE_END']))|set(range(0xffc0,0x10000)))
        reconstructed=bytearray([255])*65536
        for a,v in parsed.items(): reconstructed[a]=v
        self.assertEqual(bytes(reconstructed),self.image)

    def test_reset_sequence_and_owned_memory(self):
        f=self.ready()
        self.assertEqual(f.read8(9),1)
        self.assertEqual(f.reg_base,0x3000)
        self.assertEqual(f.ram_base,0)
        self.assertEqual([f.read16(a) for a in (2,4,6)],[0,0,0])
        self.assertEqual(f.read8(8),0)
        self.assertEqual(bytes(f.internal_ram[10:0x3c0]),b'\xa5'*(0x3c0-10))
        expected={0x300c:0,0x300d:0,0x3020:0,0x3021:0,0x3022:0x20,
                  0x3024:3,0x3028:0,0x302b:4,0x302c:0,0x302d:0,
                  0x3035:0x1b,0x3038:0xdf,0x3039:0xb8,0x303c:0x15,
                  0x305c:0,0x305d:0xac,0x305e:0,0x305f:0xcb}
        for a,v in expected.items():
            self.assertEqual(f.read8(a),v,f'{a:04X}')
        for a in (0x103d,0x3024):
            observed=[t for t,addr,v in f.writes if addr==a]
            self.assertEqual(len(observed),1)
            self.assertLess(observed[0],64)
        watchdog=[v for t,a,v in f.writes if a==0x303a]
        self.assertEqual(watchdog,[0x55,0xaa,0x55,0xaa])

    def test_timer_counter_driven_periods_and_wrap(self):
        f=self.ready()
        first=f.timer._word(0x1a)
        match_clocks=[]
        for i in range(84):
            f.advance_to_compare()
            match_clocks.append(f.cycle_counter)
            f.service(0xffe4)
            self.assertEqual(f.read16(2),i+1)
            self.assertEqual(f.timer._word(0x1a),(first+(i+1)*819)&65535)
            self.assertFalse(f.timer.regs[0x23]&0x20)
            f.run_to_wait()
        self.assertTrue(all(b-a==819*16 for a,b in zip(match_clocks,match_clocks[1:])))
        self.assertEqual(f.read16(4),0)

    def test_ref_observation_without_timer_or_output_commands(self):
        f=self.ready()
        compare=f.timer._word(0x1a)
        for i in range(4):
            f.tick(123)
            f.service(0xfff2)
            expected=f.read16(6)
            self.assertEqual(f.read16(4),i+1)
            self.assertLess((f.timer.counter-expected)&65535,16)
            self.assertEqual(f.timer._word(0x1a),compare)
            self.assertEqual(f.read16(2),0)
            f.run_to_wait()

    def test_observed_active_cycle_cost(self):
        f=self.ready()
        self.assertEqual(f.cycle_counter,215)
        self.assertEqual([(t,a) for t,a,v in f.writes if a in (0x103d,0x3024)],[(16,0x103d),(28,0x3024)])
        f.advance_to_compare()
        t=f.cycle_counter; f.service(0xffe4)
        self.assertEqual(f.cycle_counter-t,48)
        t=f.cycle_counter; f.run_to_wait()
        self.assertEqual(f.cycle_counter-t,27)
        t=f.cycle_counter; f.service(0xfff2)
        self.assertEqual(f.cycle_counter-t,38)

    def test_disabled_vector_traps_and_disables_sources(self):
        f=self.ready()
        self.assertTrue(f.cpu.interrupt(0xffe8)) # explicitly forced, would be masked normally
        for _ in range(50):
            f.cpu.step()
            if f.read8(8)==255:
                break
        self.assertEqual(f.read8(8),255)
        self.assertEqual(f.read8(0x3022),0)
        self.assertEqual(f.read8(0x302d),0)
        self.assertTrue(f.cpu.s.ccr&0x10)
        self.assertFalse(f.cpu.waiting)

    def test_reset_class_vectors(self):
        f=Fixture(self.image)
        f.cpu.s.pc=f.read16(0xfffa)
        f.run_to_wait()
        self.assertEqual(f.read8(9),2)
        f=Fixture(self.image)
        f.cpu.s.pc=f.read16(0xfffc)
        for _ in range(20): f.cpu.step()
        self.assertEqual(f.read8(9),3)
        self.assertEqual(f.reg_base,0x1000)
        self.assertEqual(f.cpu.s.pc,self.symbols['CLOCK_PARK'])
        self.assertTrue(all(a==9 for t,a,v in f.writes))

if __name__=='__main__':
    unittest.main(verbosity=2)
