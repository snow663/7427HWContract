"""Native BMHM pressure scheduler frames, handoff and signed overflow tails."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledPressureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_pressure_group_runs_six_calls_only_when_both_option_bits_clear(self):
        for option in (0x10, 0x40, 0x80, 0xC0):
            with self.subTest(option=option):
                f = BoundaryReplay(self.rom)
                f.memory.mem[2] = 2
                f.memory.mem[0x400F] = option
                f.memory.mem[0x111] = 0x60
                f.memory.mem[0x99] = 8
                f.memory.mem[0x14D] = 0x29
                f.memory.mem[0x147] = 0x22
                f.run(0x7A08, 0xB56B)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A0F))
                if option == 0x10:
                    f.run(0xB56B, 0xB574)
                    for target, resume in ((0xB587, 0xB577), (0xBE5C, 0xB57A),
                                           (0xBA38, 0xB57D), (0xBF62, 0xB580),
                                           (0xBEBC, 0xB583), (0xC00B, 0xB586)):
                        f.step()
                        self.assertEqual((f.cpu.s.pc, f.cpu.s.sp, f.readword(0x03F1)),
                                         (target, 0x03F0, resume))
                        f.run(target, resume)
                    selected = [(pc, value) for pc, address, value, _ in f.memory.events
                                if address in (0xE2, 0x14D, 0x147)]
                    self.assertEqual(selected, [(0xB88A, 0x60), (0xBEB3, 0), (0xBEB8, 0x60)])
                f.run(f.cpu.s.pc, 0x7A44)
                self.assertEqual(f.cpu.s.sp, 0x03F4)
                if option != 0x10:
                    self.assertNotIn(0xB587, f.trace)
                    self.assertEqual((f.memory.mem[0x14D], f.memory.mem[0x147]), (0x29, 0x22))

    def test_current_reference_history_uses_the_post_publication_pressure_read(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0x99] = 8
        f.memory.mem[0xE2] = 0x44
        f.cpu._push16(0x7000)
        f.run(0xBE5C, 0xBEB6)
        self.assertEqual(f.memory.mem[0x14D], 0)
        f.memory.mem[0xE2] = 0x45
        f.run(0xBEB6, 0x7000)
        self.assertEqual(f.memory.mem[0x147], 0x45)

    def test_main_pressure_overflow_uses_live_carry_and_sign(self):
        for entry, end, addend, expected, repaired in (
            (0xB685, 0xB68C, 1, 0x7F, 0xB688),
            (0xB7F3, 0xB7FC, 1, 0x7F, 0xB7F8),
        ):
            with self.subTest(entry=entry):
                f = BoundaryReplay(self.rom)
                f.cpu.s.a = 0x7F
                f.cpu.s.b = addend
                f.memory.mem[0x146] = addend
                f.run(entry, end)
                self.assertEqual(f.cpu.s.a, expected)
                self.assertTrue({repaired, repaired + 2} <= set(f.trace))
        f = BoundaryReplay(self.rom)
        f.cpu.s.a = 0
        f.cpu.s.x = 0x5F21
        f.memory.mem[0x5F21] = 0x80
        f.memory.mem[0x5F2C] = 0x80
        f.run(0xB845, 0xB84D)
        self.assertEqual(f.cpu.s.a, 0x80)
        f.run(0xB84D, 0xB850)
        self.assertEqual(f.cpu.s.a, 0)
        f.run(0xB850, 0xB85E)
        self.assertEqual(f.cpu.s.a, 0x7F)
        self.assertTrue({0xB849, 0xB84B, 0xB85A, 0xB85C} <= set(f.trace))


if __name__ == '__main__':
    unittest.main()
