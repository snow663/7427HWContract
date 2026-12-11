"""Native boundary witnesses for the BMHM manufacturing cycle."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class FactoryCycleDispatchTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, channel_one=0x28, channel_three=0x1B):
        f = BoundaryReplay(self.rom)
        f.memory.adc_samples = {1: channel_one, 3: channel_three}
        f.memory.mem[0x0044] = 1
        return f

    def test_native_swi_follows_the_rejecting_adc_stage(self):
        for first, second, requested in (
            (0x27, 0xFF, [1]), (0x64, 0xFF, [1]), (0x28, 0x1A, [1, 3]),
        ):
            with self.subTest(first=first, second=second):
                f = self.fixture(first, second)
                f.run(0xFA5B, 0xFC07)
                self.assertEqual([v for _, a, v, _ in f.memory.events if a == 0x3030],
                                 requested)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03FE)), (0x03F6, 0xFA83))
                self.assertEqual(f.memory.mem[0x0000] & 8, 8)
                self.assertIn(0xFA82, f.trace)
                self.assertNotIn(0xFA83, f.trace)
                self.assertFalse(any(a == 0x303A for _, a, _, _ in f.memory.events))

    def test_wait_branch_and_timer_entry_replace_the_old_frame(self):
        f = self.fixture()
        f.run(0xFA5B, 0xFBD4)
        self.assertEqual(f.cpu.s.sp, 0x03FF)
        f.step()
        self.assertEqual((f.cpu.s.pc, f.cpu.s.sp), (0xFBD4, 0x03FF))
        self.assertTrue(f.cpu.interrupt(0xFFE4))
        self.assertEqual((f.cpu.s.pc, f.cpu.s.sp), (0x793D, 0x03F6))
        f.run(0x793D, 0xFA5E)
        self.assertEqual(f.cpu.s.sp, 0x03FF)
        f.run(0xFA5E, 0xFBD4)
        self.assertEqual([v for _, a, v, _ in f.memory.events if a == 0x303A],
                         [0xAA, 0x55, 0xAA, 0x55])

    def test_cycling_phase_boundary_controls_row_and_acknowledgement(self):
        for phase, selected in ((0x11, False), (0x10, True), (0x50, True)):
            with self.subTest(phase=phase):
                f = self.fixture()
                f.memory.mem[0x0002] = phase
                f.memory.mem[0x3064] = 0x80
                f.run(0xFA5B, 0xFBD4)
                self.assertIn(0xFAEE, f.trace)
                self.assertEqual(f.readword(0x3FCE), 0x00C5)
                self.assertEqual(f.memory.mem[0x0002], phase if phase < 0x50 else 0)
                self.assertEqual(0xFB51 in f.trace, selected)
                self.assertEqual(0xFBD1 in f.trace, selected)
                if selected:
                    self.assertEqual(f.readword(0x0362), 0xFBE0)
                    self.assertEqual(f.memory.mem[0x302F], 2)
                    self.assertEqual(f.memory.mem[0x302D], 0x88)


if __name__ == "__main__":
    unittest.main()
