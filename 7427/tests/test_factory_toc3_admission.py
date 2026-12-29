"""Directed BMHM TOC3 entry, stack recovery and busy-service witnesses."""
import csv
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from build_factory_scheduler import recorded_rom
from test_factory_stack_and_shared_state import Replay
from verify_factory_ownership import EVIDENCE

TOC3 = 0xFFE4


class Toc3AdmissionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        return Replay(self.rom)

    def test_factory_diversion_rearms_wraps_and_acknowledges_first(self):
        f = self.fixture()
        f.word(0x301A, 0xFFFE)
        f.memory.mem[0x0000] = 0xA4
        f.memory.mem[0x0002] = 0x9F
        f.memory.mem[0x0044] = 1
        self.assertTrue(f.cpu.interrupt(TOC3))
        self.assertEqual(f.cpu.s.pc, 0x793D)
        f.run(0x793D, 0xFA5B)
        self.assertEqual(f.memory.events[-4:], [
            (0x7943, 0x301A, 0x0331, 16), (0x7948, 0x3023, 0x20, 8),
            (0x794B, 0x0000, 0xA5, 8), (0x7952, 0x0002, 0xA0, 8),
        ])
        self.assertEqual(f.cpu.s.ccr & 0x10, 0x10)
        self.assertEqual(f.cpu.s.sp, 0x03EB)
        self.assertNotIn(0x797A, f.trace)
        f.step()
        self.assertEqual((f.cpu.s.pc, f.cpu.s.sp), (0xFA5E, 0x03FF))
        self.check_starts(set(f.trace), 0x793D, 0x7955)

    def test_unsigned_stack_boundaries_and_ordered_recovery(self):
        executed = set()
        for busy, max_x in ((0, 0x03F7), (4, 0x03EE)):
            for x in (0x03AF, 0x03B0, max_x, max_x + 1):
                with self.subTest(busy=busy, x=f"{x:04X}"):
                    f = self.fixture()
                    f.cpu.s.sp = x - 1
                    f.cpu.s.ccr |= 0x10
                    f.memory.mem[0x003A] = 0x21
                    f.memory.mem[0x004F] = 0xA1 | busy
                    f.run(0x7958, 0x797A)
                    executed |= set(f.trace)
                    self.assertEqual(f.cpu.s.x, x)
                    self.assertEqual(f.memory.events[:2], [
                        (0x795A, x - 1, x & 0xFF, 8), (0x795A, x - 2, x >> 8, 8),
                    ])
                    self.assertEqual(f.cpu.s.ccr & 0x10, 0)
                    if 0x03B0 <= x <= max_x:
                        self.assertEqual(f.cpu.s.sp, x - 1)
                        self.assertEqual(len(f.memory.events), 2)
                    else:
                        self.assertEqual(f.cpu.s.sp, 0x03F6)
                        self.assertEqual(f.memory.events[2:], [
                            (0x7971, 0x003A, 0x29, 8), (0x7974, 0x004F, 0xA1, 8),
                        ])
        self.check_starts(executed, 0x7958, 0x7977)

    def test_real_recovery_reaches_dispatch_after_fast_service(self):
        f = self.fixture()
        f.cpu.s.sp = 0x03B6
        f.memory.mem[0x004F] = 4
        f.memory.mem[0x003A] = 0x20
        self.assertTrue(f.cpu.interrupt(TOC3))
        f.run(0x793D, 0x7989)
        self.assertEqual(f.cpu.s.sp, 0x03F6)
        self.assertEqual(f.memory.mem[0x003A] & 0x28, 0x28)
        self.assertEqual(f.memory.mem[0x004F] & 4, 0)
        self.assertEqual([f.trace.count(pc) for pc in (0x7977, 0x7B6D, 0x797D)], [1, 1, 1])
        self.assertNotIn(0x7988, f.trace)

    def test_busy_entries_run_full_service_before_snapshot_and_rti(self):
        # Sum remainders 0–3, plus carries across the low-byte accumulator.
        executed = set()
        for last in (200, 201, 202, 203):
            with self.subTest(last=last):
                f = self.fixture()
                f.memory.mem[0x004F] = 4
                f.memory.mem[2] = 0x27
                f.memory.mem[3] = 0x12
                for address, value in enumerate([200, 200, 200, last], 0x3031):
                    f.memory.mem[address] = value
                polls = 0
                def probe(machine):
                    nonlocal polls
                    pc = machine.cpu.s.pc
                    if pc == 0x7B79:
                        polls += 1
                        machine.memory.adc_ready = polls % 2 == 0
                    if pc in (0x7B79, 0xF245, 0x7B9B):
                        self.assertFalse(machine.cpu.interrupt(TOC3))
                    if pc == 0x7C13:
                        self.assertEqual(machine.cpu.s.ccr & 0x10, 0)
                        self.assertEqual(machine.cpu.irq_inhibit_instructions, 0)
                    if pc in (0x7B6D, 0x7C13):
                        sp = machine.cpu.s.sp
                        self.assertEqual(machine.readword(sp + 1),
                                         0x797D if pc == 0x7B6D else 0x7B9E)
                before = f.state()
                for phase in (0x27, 0x58):
                    f.memory.mem[2] = phase
                    start = len(f.memory.events)
                    f.irq(TOC3, probe)
                    self.assertEqual(f.state(), before)
                    self.assertEqual((f.memory.mem[2], f.memory.mem[3]), (phase, phase))
                    self.assertEqual(f.memory.mem[0x003A] & 0x20, 0x20)
                    self.assertEqual(f.memory.mem[0x014E], (600 + last + 2) // 4)
                    service = [(pc, addr, value, width)
                               for pc, addr, value, width in f.memory.events[start:]
                               if pc in (0x7B73, 0x7B94, 0x7BA3, 0x7983, 0x7985)]
                    self.assertEqual(service, [
                        (0x7B73, 0x3030, 7, 8),
                        (0x7B94, 0x014E, (600 + last + 2) // 4, 8),
                        (0x7BA3, 0x3068, 0x0600 | f.memory.mem[0x014C], 16),
                        (0x7983, 0x0003, phase, 8),
                        (0x7985, 0x003A, 0x20, 8),
                    ])
                self.assertEqual(polls, 4)
                self.assertEqual(f.trace.count(0x7988), 2)
                self.assertNotIn(0x7989, f.trace)
                executed |= set(f.trace)
        self.check_starts(executed, 0x797A, 0x7988)
        self.check_starts(executed, 0x7B6D, 0x7BA6)

    def check_starts(self, executed, start, end):
        with (ROOT / "maps/structure/factory_global_instructions.csv").open() as stream:
            expected = {int(row["pc"], 16) for row in csv.DictReader(stream)
                        if start <= int(row["pc"], 16) <= end}
        self.assertEqual({pc for pc in executed if start <= pc <= end}, expected)


if __name__ == "__main__":
    unittest.main()
