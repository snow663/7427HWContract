"""Native joins from fuel-input preprocessing to crank delivery and schedule."""
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_interrupt_contracts import BoundaryReplay
from verify_factory_ownership import EVIDENCE


class FuelInputDeliveryJoinTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        f = BoundaryReplay(self.rom)
        for address, value in edits.items():
            f.memory.mem[address] = value
        return f

    def test_tps_fault_keeps_normalized_value_and_governor_precedes_density(self):
        f = self.fixture({0x01D9: 0x36, 0x00A6: 255, 0x5B26: 255,
                          0x98: 1, 0x5B23: 20, 0x48BB: 100, 0x48BC: 50,
                          0x01D5: 90, 0x50: 0x80, 0x400F: 1,
                          0x3B: 0x10, 0x0393: 1, 0x0394: 0x75, 0x01C6: 63})
        f.run(0x7DF1, 0x7E2D)
        self.assertEqual(f.cpu.s.a, 100)  # Lower test wins even with an inverted window.
        self.assertEqual((f.memory.mem[0x01DA], f.memory.mem[0x01A6],
                          f.memory.mem[0x01D9]), (0x36, 255, 20))
        f.run(0x7E2D, 0x7E4F)
        self.assertEqual([(pc, addr) for pc, addr, _, _ in f.memory.events
                          if addr in (0x01D2, 0x306C, 0x0257)],
                         [(0x7E33, 0x01D2), (0x9163, 0x306C), (0x7E4C, 0x0257)])
        self.assertEqual(f.readword(0x306C), 0x1F75)
        self.assertEqual(f.readword(0x0257), (63 << 16) // 694 + 2649)

    def test_authorization_updates_baseline_on_nonzero_rejected_delta(self):
        f = self.fixture({0x400D: 0x40})
        f.word(0x0851, 0xFFFE)
        f.word(0x518B, 10)
        f.word(0x518D, 5)
        for capture, baseline, latch in ((0xFFFE, 0xFFFE, 0), (0, 0, 0),
                                         (5, 5, 2), (0x1010, 5, 2)):
            f.word(0x3012, capture)
            f.call(0xAE5C)
            self.assertEqual((f.readword(0x0851), f.memory.mem[0x3D] & 2),
                             (baseline, latch))

    def test_crank_battery_seed_is_committed_before_main_delivery_gate(self):
        for control, stop, delivers in ((4, 0x852C, False), (0, 0x84F5, True)):
            with self.subTest(control=control):
                f = self.fixture({0x400C: control, 0x01C0: 0x32,
                                  0x01D9: 0x21, 0x02CD: 255, 0x02CE: 255})
                f.word(0x3FC0, 0x1234)
                f.run(0x7E4F, stop)
                seed_pcs = [pc for pc, address, _, _ in f.memory.events if address == 0x02CF]
                self.assertEqual(seed_pcs, [0x7E6F, 0x7E83])
                self.assertEqual(tuple(f.readword(a) for a in (0x01C7, 0x01DE, 0x01DC)),
                                 (0x3200, 0x2100, 0x2100))
                self.assertIn(0x858B, f.trace)
                self.assertEqual(0x7827 in f.trace, delivers)

    def test_injector_offset_wrap_and_alternate_period_publication(self):
        for pulse, expected in ((0, 0), (0x7FFF, 0x7FFF), (0xFFFF, 1)):
            f = self.fixture({0x0256: 2, 0x400B: 0})
            f.cpu.s.a, f.cpu.s.b = divmod(pulse, 256)
            f.run(0x84F5, 0x852C)
            self.assertEqual((f.readword(0x024C), f.readword(0x0250), f.readword(0x3FCE)),
                             (pulse, expected, expected))

        f = self.fixture({0x400B: 1, 0x4973: 255})
        f.word(0x005F, 0xFFFF)
        f.word(0x3FCE, 0xAA55)
        f.run(0x84F5, 0x852C)
        self.assertEqual((f.readword(0x081F), f.readword(0x3FCE)), (0xFFFF, 0xAA55))

    def test_battery_capture_and_scheduled_tail_reload_the_phase(self):
        f = self.fixture({0x0002: 2, 0x00A7: 39, 0x0050: 1, 0x400C: 1})
        f.call(0x8613)
        self.assertEqual((f.memory.mem[0x0044] & 0x10, f.memory.mem[0x0050] & 1), (16, 0))
        f.memory.mem[0x00A7] = 90
        f.word(0x3FCA, 0xCAFE)
        f.run(0x852C, 0x853B)
        self.assertEqual((f.readword(0x0205), f.memory.mem[0x0044] & 0x10,
                          f.memory.mem[0x0050] & 1), (0xCAFE, 0, 1))
        f.memory.mem[0x0002] = 6
        f.run(0x853B, 0x891E)
        self.assertEqual(f.readword(f.cpu.s.sp + 1), 0x8542)


if __name__ == "__main__":
    unittest.main()
