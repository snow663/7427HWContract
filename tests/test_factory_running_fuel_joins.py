"""Directed BMHM running-fuel joins and retained output witnesses."""
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_interrupt_contracts import BoundaryReplay
from verify_factory_ownership import EVIDENCE


class RunningFuelJoinTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        f = BoundaryReplay(self.rom)
        for address, value in edits.items():
            f.memory.mem[address] = value
        return f

    def test_ae_fractional_history_and_ve_base_publish_in_order(self):
        for fraction, active in ((0x7F, True), (0x80, False)):
            with self.subTest(fraction=fraction):
                f = self.fixture({0x01D9: 31, 0x01C0: 40, 0x05: 0x40,
                                  0x48C3: 0xFF, 0x0002: 2, 0x01E5: 255})
                f.word(0x01DC, 30 << 8 | fraction)
                f.word(0x0257, 0x1200)
                f.word(0x0236, 0x3500)
                f.word(0x01E8, 0x1500)
                f.run(0x7EB2, 0x8032)
                self.assertEqual(bool(f.memory.mem[0x05] & 0x40), active)
                self.assertEqual([pc for pc, a, _, _ in f.memory.events
                                  if a in (0x023E, 0x023F, 0x01DC, 0x0231, 0x0238,
                                           0x0234, 0x0232, 0x024E)],
                                 [0x7F1E, 0x7F70, 0x7F83, 0x7FD5, 0x7FE8,
                                  0x7FF4, 0x800D, 0x802F])

    def test_shared_scaler_entry_controls_pre_double(self):
        for entry, expected, stores in ((0x80EE, 0x4000, [0x80F8, 0x8102]),
                                        (0x80FC, 0x2000, [0x8102])):
            with self.subTest(entry=entry):
                f = self.fixture({})
                f.cpu.s.a = 128
                f.word(0x024E, 0x4000)
                f.call(entry)
                self.assertEqual(f.readword(0x024E), expected)
                self.assertEqual([pc for pc, a, _, _ in f.memory.events if a == 0x024E],
                                 stores)

    def test_async_zero_write_precedes_period_and_preserves_sync_telemetry(self):
        f = self.fixture({0x400B: 0, 0x0256: 2, 0x003F: 0x80})
        for addr, value in ((0x024E, 0x0040), (0x0250, 0x1234), (0x3FCE, 0x0BEE),
                            (0x3FC0, 0x1000), (0x492C, 0xFFFF),
                            (0x4934, 0x005C), (0x4932, 0x0312)):
            f.word(addr, value)
        f.run(0x83B1, 0x852C)
        self.assertIn((0x842C, 0x3FC0, 0x1000), f.memory.reads)
        self.assertLess(f.trace.index(0x8426), f.trace.index(0xF3ED))
        self.assertLess(f.trace.index(0xF3ED), f.trace.index(0x842C))
        self.assertEqual(bytes(f.memory.mem[0x0259:0x025C]), bytes.fromhex("000666"))
        self.assertEqual(f.readword(0x024C), 0x0040)
        self.assertEqual(f.readword(0x0250), 0x1234)
        self.assertEqual([(pc, value) for pc, a, value, _ in f.memory.events if a == 0x3FCE],
                         [(0x8426, 0)])
        self.assertFalse(any(a == 0x3FF2 for _, a, _, _ in f.memory.events))

    def test_packet_minimum_equality_and_reservoir_borrow(self):
        for accumulator, reservoir, emits, remaining in (
            (0x40, 0x1C, False, 0x1C), (0x0300, 0x0020, True, 0x000E),
        ):
            with self.subTest(accumulator=accumulator, reservoir=reservoir):
                f = self.fixture({0x400E: 0, 0x0256: 0})
                for address, value in ((0x0259, accumulator), (0x023A, reservoir),
                                       (0x4932, 0x0312), (0x4934, 0x005C)):
                    f.word(address, value)
                f.run(0x8476, 0x84BC)
                self.assertEqual(f.readword(0x023A), remaining)
                self.assertEqual(f.readword(0x0259), 0 if emits else accumulator)
                self.assertEqual([v for _, a, v, _ in f.memory.events if a == 0x3FF2],
                                 [0x0312] if emits else [])
                if emits:
                    self.assertLess(f.trace.index(0x849E), f.trace.index(0x84A9))
                    self.assertEqual(f.trace.count(0xF3ED), 3)


if __name__ == "__main__":
    unittest.main()
