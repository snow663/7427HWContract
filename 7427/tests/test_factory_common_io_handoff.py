"""Directed factory common-I/O transaction and shadow publication witnesses."""
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_interrupt_contracts import BoundaryReplay
from verify_factory_ownership import EVIDENCE

TOC3 = 0xFFE4


class CommonIoHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        return BoundaryReplay(self.rom)

    def test_fresh_pass_issues_step_shadow_after_current_word(self):
        f = self.fixture()
        for address, value in {0xA7: 128, 7: 5, 8: 7, 10: 0x10, 0x4C: 0xA3}.items():
            f.memory.mem[address] = value
        self.assertTrue(f.cpu.interrupt(TOC3))
        f.run(0x793D, 0x79F5)
        self.assertEqual(f.memory.mem[7], 6)
        events = [(pc, addr, val, width) for pc, addr, val, width in f.memory.events
                  if addr in (0x004C, 0x3068, 0x3062)]
        self.assertEqual(events, [
            (0x920A, 0x004C, 0xB7, 8),
            (0x7BA3, 0x3068, 0x0600, 16),
            (0xF411, 0x3062, 0xB7, 8),
        ])

    def test_active_low_word_transaction_and_frame_of_port_tail(self):
        for mirror, expected in ((0, 0x12AD), (0x80, 0x12A5)):
            with self.subTest(mirror=mirror):
                f = self.fixture()
                f.word(0x3FFC, 0x12A5)
                for address, value in {0x72: mirror, 0x3060: 0x7F, 0x4B: 0xA2,
                                       0x4C: 0x5A, 0x3064: 0xCC, 0x4E: 0x37}.items():
                    f.memory.mem[address] = value
                f.cpu._push16(0x7000)
                f.run(0x7BA7, 0xF3F2)
                parent_sp = f.cpu.s.sp
                cycles = f.memory.cycle_counter
                f.step()
                self.assertEqual((f.cpu.s.pc, f.readword(f.cpu.s.sp + 1)), (0xF3ED, 0xF3F5))
                f.step()
                self.assertEqual((f.cpu.s.pc, f.cpu.s.sp), (0xF3F5, parent_sp))
                self.assertEqual(f.memory.cycle_counter - cycles, 11)
                f.run(0xF3F5, 0xF400)
                self.assertEqual((f.cpu.s.sp, f.readword(parent_sp + 1)), (parent_sp, 0x7BAA))
                self.assertFalse(f.cpu.interrupt(TOC3))
                f.run(0xF400, 0xF41F)
                self.assertFalse(f.cpu.interrupt(TOC3))  # CLI protects this RTS.
                f.step()
                self.assertEqual((f.cpu.s.pc, f.cpu.s.sp), (0x7BAA, parent_sp + 2))
                self.assertEqual(f.cpu.irq_inhibit_instructions, 0)
                self.assertEqual(f.cpu.s.ccr & 0x10, 0)
                effects = [(pc, addr, val, width) for pc, addr, val, width in f.memory.events
                           if addr in (0x3FFC, 0x3060, 0x4B, 0x3062, 0x4D, 0x3067)]
                self.assertEqual(effects, [
                    (0xF3FD, 0x3FFC, expected, 16),
                    (0xF409, 0x3060, 0x80, 8), (0xF40D, 0x004B, 0xEF, 8),
                    (0xF411, 0x3062, 0x5A, 8), (0xF417, 0x004D, 0xCC, 8),
                    (0xF41B, 0x3067, 0x37, 8),
                ])

    def test_map_shift_overflow_uses_default_and_rounding_wraps(self):
        f = self.fixture()
        f.memory.mem[0x006F] = 0x08
        f.memory.mem[0x004F] = 0x10
        f.memory.mem[0x01D9] = 0xFF
        f.memory.mem[0x4E69] = 0xFF  # Counterfactual gain makes the first shift carry.
        f.cpu._push16(0x7000)
        f.run(0x7BA7, 0x7BDC)
        self.assertIn(0x7BBF, f.trace)
        self.assertNotIn(0x7BCD, f.trace)
        self.assertEqual(f.cpu.s.a, self.rom.read(0x4E68, 1)[0])

        f.memory.mem[0x006F] = 0
        f.memory.mem[0x082E] = 0xFF
        f.memory.mem[0x4137] = 0  # Fixture holds the fractional value.
        f.word(0x01C3, 0xFF80)
        f.run(0x7BAA, 0x7BF5)
        self.assertEqual(f.readword(0x01C3), 0xFF80)
        self.assertEqual(f.memory.mem[0x01C6], 0)

    def test_vss_uses_captured_status_and_counts_distinct_timestamp_words(self):
        for status, replacement, timestamp, increments in (
            (0x4400, 0x4000, 0x2222, True),
            (0x4000, 0x4400, 0x2222, False),
            (0x4400, 0x4400, 0x1111, False),
        ):
            with self.subTest(status=status, replacement=replacement, timestamp=timestamp):
                f = self.fixture()
                f.word(0x3FFA, status)
                f.word(0x3FC4, timestamp)
                f.word(0x080D, 0x1111)
                f.memory.mem[0x080C] = 0xFF
                f.memory.mem[0x3064] = 2
                f.cpu._push16(0x7000)
                f.run(0x7BA7, 0x7BFC)
                self.assertFalse(f.cpu.interrupt(TOC3))  # CLI protects BITA.
                self.assertEqual(f.readword(0x0073), status)
                f.word(0x0073, replacement)
                f.run(0x7BFC, 0x7000)
                self.assertEqual(f.memory.mem[0x080C], 0 if increments else 0xFF)
                self.assertEqual(f.readword(0x080D), timestamp if increments else 0x1111)
                self.assertEqual(0x7C00 in f.trace, bool(status & 0x0400))
                self.assertEqual(f.memory.mem[0x004D], 2)
                self.assertIn(0x7D21, f.trace)


if __name__ == "__main__":
    unittest.main()
