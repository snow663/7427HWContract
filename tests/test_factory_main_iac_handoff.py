"""Native BMHM main IAC scheduler, service frames and phase output."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom

TOC3 = 0xFFE4


class MainIacHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        f = BoundaryReplay(self.rom)
        for address, value in {
            2: 2, 7: 5, 8: 5, 0x0A: 0x10, 0x4C: 0xA3, 0x4F: 0x80,
            0x63: 100, 0x86: 0, 0xA7: 128, 0x0857: 80,
        }.items():
            f.memory.mem[address] = value
        return f

    def test_normal_target_reaches_the_next_tick_board_publication(self):
        f = self.fixture()
        f.irq(TOC3)
        self.assertEqual(f.memory.mem[2], 3)
        self.assertEqual((f.memory.mem[7], f.memory.mem[8]), (5, 10))
        roots = {0x91A3, 0x93D0, 0x99C5, 0x9C20, 0x9CA6, 0x9752, 0x983D}
        f.irq(TOC3)
        self.assertEqual(f.memory.mem[2], 4)
        self.assertEqual((f.memory.mem[7], f.memory.mem[8]), (6, 10))
        self.assertEqual([pc for pc in f.trace if pc in roots],
                         [0x91A3, 0x93D0, 0x99C5, 0x9C20, 0x9CA6, 0x9752, 0x983D, 0x91A3])
        self.assertNotIn(0x1803, f.trace)
        self.assertEqual(
            [(pc, addr, value, width) for pc, addr, value, width in f.memory.events
             if addr in (7, 8, 0x3062)],
            [(0xF411, 0x3062, 0xB3, 8), (0x9899, 8, 10, 8),
             (0x91E6, 7, 6, 8), (0xF411, 0x3062, 0xB5, 8)],
        )

    def test_service_escapes_discard_only_the_inner_return(self):
        scenarios = [
            ({0x0395: 1, 0x0396: 9}, 0x9899, 5, 9, 0, 0),
            ({0x0391: 0x20}, 0xA3FA, 255, 0, 0, 0),
            ({0x038F: 0x40, 0x0390: 0x40}, 0x923C, 5, 5, 0, 4),
            ({0x038F: 0x40, 0x0390: 0}, 0x9222, 5, 5, 0x80, 0),
        ]
        for service, action_pc, position, target, request, active in scenarios:
            with self.subTest(action=f"{action_pc:04X}"):
                f = self.fixture()
                f.memory.mem[0x3B] = 0x10
                for address, value in service.items():
                    f.memory.mem[address] = value
                entry_sp = f.cpu.s.sp
                f.run(0x7A39, 0xA407)
                self.assertEqual(f.cpu.s.sp, entry_sp - 4)
                self.assertEqual((f.readword(entry_sp - 3), f.readword(entry_sp - 1)),
                                 (0x93E1, 0x7A3C))
                f.run(0xA407, action_pc)
                nested_kicker_call = action_pc in (0x9222, 0x923C)
                self.assertEqual(f.cpu.s.sp, entry_sp - (4 if nested_kicker_call else 2))
                self.assertEqual(f.readword(entry_sp - 1), 0x7A3C)
                f.run(action_pc, 0x7A3C)
                self.assertEqual(f.cpu.s.sp, entry_sp)
                self.assertNotIn(0x93E1, f.trace)
                self.assertNotIn(0x99C5, f.trace)
                self.assertEqual((f.memory.mem[7], f.memory.mem[8],
                                  f.memory.mem[0x4B] & 0x80, f.memory.mem[0x37] & 4),
                                 (position, target, request, active))

    def test_rpm_override_returns_and_the_background_keeps_it(self):
        f = self.fixture()
        f.memory.mem[0x3B] = 0x10
        f.memory.mem[0x0395] = 3
        f.memory.mem[0x0396] = 93
        f.run(0x7A39, 0xA407)
        entry_sp = f.cpu.s.sp + 4
        f.run(0xA407, 0x93E1)
        self.assertEqual(f.cpu.s.sp, entry_sp - 2)
        self.assertEqual(f.memory.mem[0x0857], 93)
        f.run(0x93E1, 0x7A3C)
        self.assertIn(0x99C5, f.trace)
        self.assertEqual(f.cpu.s.sp, entry_sp)

        f.memory.mem[2] = 7
        f.memory.mem[0x0868] = 0xA5
        f.run(0x7A44, 0x7A51)
        self.assertIn(0x989C, f.trace)
        self.assertEqual((f.memory.mem[0x0857], f.memory.mem[0x0868]), (93, 0xA5))
        self.assertEqual(f.cpu.s.sp, entry_sp)

    def test_sampled_switch_helper_changes_only_carry(self):
        for sample, carry in ((0x7F, 1), (0x80, 0)):
            with self.subTest(sample=sample):
                f = self.fixture()
                f.memory.mem[0x4D] = sample
                f.cpu.s.ccr = 0xCE | (1 - carry)
                f.call(0x9247)
                self.assertEqual(f.cpu.s.ccr, 0xCE | carry)
                self.assertTrue({0x9247, 0x924F}.issubset(f.trace))


if __name__ == '__main__':
    unittest.main()
