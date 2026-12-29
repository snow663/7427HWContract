"""Stock BMHM transmission spark call frames and shared retard ordering."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class TransmissionSparkHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_scheduler_runs_the_five_stages_and_returns_to_slot_selection(self):
        f = BoundaryReplay(self.rom)
        for address, value in {0x02: 3, 0x99: 0x10, 0xA4: 8,
                               0x119: 0x37, 0x15A: 0x51}.items():
            f.memory.mem[address] = value
        f.run(0x7A35, 0xC4E5)
        self.assertIn(0x93D0, f.trace)
        self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A3F))

        for call_pc, target, resume in (
            (0xC4E5, 0xB0E4, 0xC4E8),
            (0xC4E8, 0xD9B7, 0xC4EB),
            (0xC4EB, 0xDA6F, 0xC4EE),
            (0xC4EE, 0xDAE2, 0xC4F1),
            (0xC4F1, 0xC40A, 0xC4F4),
        ):
            self.assertEqual(f.cpu.s.pc, call_pc)
            f.step()
            self.assertEqual((f.cpu.s.pc, f.cpu.s.sp, f.readword(0x03F1)),
                             (target, 0x03F0, resume))
            f.run(target, resume)
            self.assertEqual(f.cpu.s.sp, 0x03F2)

        f.run(0xC4F4, 0x7A44)
        self.assertEqual(f.cpu.s.sp, 0x03F4)
        self.assertEqual([pc for pc in f.trace if pc in (0x7A3F, 0x7A41)], [0x7A3F])
        self.assertEqual([(pc, value) for pc, address, value, _ in f.memory.events
                          if address == 0x015A],
                         [(0xDADE, 0), (0xDBDF, 0), (0xC47F, 0x37)])

    def test_range_inhibit_and_shift_cleanup_have_distinct_priorities(self):
        # A range mode takes priority at DAE2. DA6F still clears the request
        # first when inhibit is set, even with the active-shift bit present.
        for status, inhibit, expected_status, expected_retard in (
            (0x09, 0x10, 0x09, 0), (0x08, 0x10, 0, 0), (0x08, 0, 0x08, 0x51),
        ):
            with self.subTest(status=status, inhibit=inhibit):
                f = BoundaryReplay(self.rom)
                f.memory.mem[0x99] = inhibit
                f.memory.mem[0xA4] = status
                f.memory.mem[0x15A] = 0x51
                f.call(0xDA6F)
                self.assertEqual(f.memory.mem[0x15A], 0 if inhibit else 0x51)
                if inhibit:
                    f.call(0xDAE2)
                self.assertEqual((f.memory.mem[0xA4], f.memory.mem[0x15A]),
                                 (expected_status, expected_retard))

    def test_coolant_windows_compose_in_order(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0xA4] = 0x09
        f.memory.mem[0xA9] = 0x40
        f.memory.mem[0x15A] = 0xD0
        # Give each window a nonzero calibration so the second result
        # distinguishes rereading the first publication from using the entry.
        for address in (0x70B2, 0x70B4, 0x70B6, 0x70B7):
            f.memory.mem[address] = 0x80
        f.call(0xC40A)
        self.assertEqual([(pc, value) for pc, address, value, _ in f.memory.events
                          if address == 0x015A], [(0xC444, 52), (0xC47F, 13)])

    def test_decay_stores_before_decrement_and_zero_entry_wraps(self):
        for age, next_age, status in ((1, 0, 0), (0, 0xFF, 0x10)):
            with self.subTest(age=age):
                f = BoundaryReplay(self.rom)
                f.memory.mem[0xA4] = 0x10
                f.memory.mem[0x015E] = age
                f.memory.mem[0x70D2] = 2
                f.memory.mem[0x55F3] = 100
                f.call(0xDA6F)
                self.assertEqual([(a, v) for _, a, v, _ in f.memory.events
                                  if a in (0x015A, 0x015E)],
                                 [(0x015A, age * 50), (0x015E, next_age)])
                self.assertEqual(f.memory.mem[0xA4], status)


if __name__ == "__main__":
    unittest.main()
