"""Joined factory reset -> foreground WAI -> REF execution.

This executes recorded ROM on the existing HC11 interpreter, not the new
pseudo-source. Flat low memory, ADC samples, CONFIG and arrival times are
explicit fixture inputs. No ASIC, reset electrical or physical timer claim.
"""
from hashlib import sha256
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from build_factory_scheduler import recorded_rom
from factory_integer_replay import IntegerMemory
from factory_scheduler_replay import HC11CPU
from verify_factory_ownership import EVIDENCE
from verify_factory_rom_structure import EXPECTED_SHA256


class Memory(IntegerMemory):
    def __init__(self, rom, factory=False):
        super().__init__(rom)
        self.factory = factory
        self.mem[0x303F] = 0x0B  # qualified CONFIG fixture, not proof of board value
        self.mem[0x0050] = 0xFF  # prove unconditional working RAM clear
        self.mem[0x0044] = 0xFF
        self.mem[0x004F] = 0xFF
        self.mem[0x300E:0x3010] = b"\x12\x34"  # stationary TCNT
        self.adc_samples = {i: 0x80 for i in range(8)}

    def read8(self, address):
        # ADC sample fixture keyed to actual consuming instruction, to
        # distinguish mux results without pretending to model the ADC.
        if self.factory:
            chosen = {0xF21A: (0x3034, 0xFF),
                      0xF236: (0x3032, 0x40),
                      0xF23B: (0x3033, 0),
                      0xF24C: (0x3031, 0xFF)}
            if self.pc in chosen and address == chosen[self.pc][0]:
                return chosen[self.pc][1]
        if address in (0x3032,0x3033,0x3034):
            return 0x80
        return super().read8(address)

    def write8(self, address, value):
        if address in (0x3023,0x3025):
            # W1C storage plus log of the actual bus write, not a flat RAM store.
            old = self.mem[address]
            super().write8(address, value)
            self.mem[address] = old & ~(value & 255)
        else:
            super().write8(address, value)


class History:
    def __init__(self, rom, factory=False, cop=False):
        self.memory = Memory(rom, factory)
        self.cpu = HC11CPU(self.memory)
        self.cpu.reset()
        if cop:
            # The core exposes external reset, not COP hardware timing.
            # Select the actual COP vector with the same reset-state fixture.
            self.cpu.s.pc = self.memory.read16(0xFFFA)
        self.trace = []

    def step(self):
        pc = self.cpu.s.pc
        self.trace.append(pc)
        self.memory.pc = pc
        self.cpu.step()

    def until(self, stop, budget=200000):
        for _ in range(budget):
            if self.cpu.s.pc == stop:
                return
            if self.cpu.waiting:
                raise AssertionError(f"unexpected WAI at {self.cpu.s.pc:04X}")
            self.step()
        raise AssertionError(f"budget at {self.cpu.s.pc:04X}, target {stop:04X}")

    def state(self):
        s = self.cpu.s
        return (s.sp,s.a,s.b,s.x,s.y,s.ccr)

    def wake_ref(self, expected_return):
        self.until(0x74D0)
        before = self.state()
        self.assert_wai_frame(before)
        frame = bytes(self.memory.mem[before[0]-8:before[0]+1])
        self.memory.mem[0x3023] |= 1  # supplied pending REF flag
        assert self.cpu.interrupt(0xFFF2), "REF masked"
        assert self.cpu.s.pc == 0x74EA
        assert self.cpu.s.sp == before[0]-9
        assert bytes(self.memory.mem[before[0]-8:before[0]+1]) == frame
        self.until(0x74D1)
        assert self.state() == before, (self.state(), before)
        assert not self.cpu.waiting
        assert expected_return in self.trace

    def assert_wai_frame(self, before):
        sp,a,b,x,y,ccr = before
        self.step()
        assert self.cpu.waiting and self.cpu.s.pc == 0x74D1
        assert self.cpu.s.sp == sp-9
        expected = bytes([ccr,b,a,x>>8,x&255,y>>8,y&255,0x74,0xD1])
        assert bytes(self.memory.mem[sp-8:sp+1]) == expected


class ResetReferenceHistoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))
        assert sha256(bytes([255])*0x4000 + cls.rom.read(0x4000,0xC000)).hexdigest() == EXPECTED_SHA256

    def test_normal_reset_reaches_wait_and_repeated_ref_coalesces(self):
        for cop in (False, True):
            h = History(self.rom, cop=cop)
            self.assertEqual(h.cpu.s.pc, 0xFC1F if cop else 0xFC29)
            h.until(0x7100)
            self.assertEqual(h.memory.mem[0] & 0xA0, 0x20 if cop else 0x80)
            h.until(0x74D0)
            self.assertIn(0x71C3,h.trace)
            self.assertIn(0x7393,h.trace)
            self.assertIn(0x7431,h.trace)
            self.assertEqual(h.cpu.s.sp,0x03FF)
            self.assertEqual(h.memory.mem[2],0x0E)
            self.assertEqual(h.memory.read16(0x301A),0x123C)
            self.assertEqual(h.memory.mem[0x0044]&0x11,0)
            self.assertEqual(h.memory.mem[0x004F]&0x10,0)
            self.assertEqual(h.memory.mem[0x0050]&0x20,0)
            for _ in range(2):
                h.wake_ref(0x77C6)
                self.assertEqual(h.memory.mem[0x0050]&0x20,0x20)
                self.assertEqual(h.memory.mem[0x004F]&0x10,0)
            self.assertEqual(h.trace.count(0x74EA),2)
            self.assertEqual(h.trace.count(0x77C6),2)
            self.assertEqual(h.trace.count(0x74D0),2)

    def test_factory_admission_bypasses_normal_controller_seeds(self):
        h = History(self.rom, factory=True)
        h.until(0x74D0)
        self.assertIn(0x71C0,h.trace)
        self.assertNotIn(0x71C3,h.trace)
        self.assertNotIn(0x7393,h.trace)
        self.assertNotIn(0x7431,h.trace)
        self.assertEqual(h.memory.mem[0x0044]&1,1)
        self.assertEqual(h.memory.mem[0x0050]&8,8)
        self.assertEqual(h.memory.read16(0x301A),0x123C)
        h.wake_ref(0xFC19)
        self.assertIn(0xFC11,h.trace)
        self.assertNotIn(0x74F1,h.trace)
        self.assertNotIn(0x77C6,h.trace)
        self.assertEqual(h.memory.mem[0]&2,2)
        self.assertEqual(h.memory.mem[0x0050]&0x20,0)
        self.assertEqual(h.memory.mem[0x3023]&1,0)


if __name__ == "__main__":
    unittest.main()
