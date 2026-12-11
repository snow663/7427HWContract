"""Native BMHM movement and shift learning from the scheduler."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledShiftObservationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_scheduler_calls_movement_before_observation_and_returns(self):
        for phase in (1, 3):
            with self.subTest(phase=phase):
                f = BoundaryReplay(self.rom)
                f.memory.mem[2] = phase
                f.memory.mem[0xFF] = 7
                f.word(0x01AC, f.readword(0x5D23))
                if phase == 3:
                    f.run(0x7A35, 0x7A44)
                    self.assertNotIn(0xB32D, f.trace)
                    self.assertEqual(f.cpu.s.sp, 0x03F4)
                    continue

                f.run(0x7A35, 0xB32D)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A44))
                f.run(0xB32D, 0xB334)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F1)), (0x03F0, 0xB330))
                f.run(0xB334, 0xB330)
                self.assertEqual((f.memory.mem[0xFF], f.memory.mem[0x86] & 0x80), (0, 0x80))
                f.run(0xB330, 0xB367)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F1)), (0x03F0, 0xB333))
                f.run(0xB367, 0x7A44)
                self.assertEqual(f.cpu.s.sp, 0x03F4)

    def test_movement_delay_wraps_before_comparing_with_limit(self):
        for age, expected_age, moving in ((4, 5, 0x80), (5, 6, 0), (255, 0, 0x80)):
            with self.subTest(age=age):
                f = BoundaryReplay(self.rom)
                for address, limit in ((0x01AC, 0x5D23), (0xD3, 0x5D25), (0xC6, 0x5D27)):
                    f.word(limit, 1)
                    f.word(address, 0)
                f.memory.mem[0x5D0E] = 5
                f.memory.mem[0x86] = 0x80
                f.memory.mem[0xFF] = age
                f.call(0xB334)
                self.assertEqual((f.memory.mem[0xFF], f.memory.mem[0x86] & 0x80),
                                 (expected_age, moving))

    def test_ratio_crossing_commits_five_masked_cell_checksum_pairs(self):
        for gear, bank in ((1, 0x2F8), (2, 0x309), (3, 0x31A)):
            with self.subTest(gear=gear):
                f = BoundaryReplay(self.rom)
                data = {0xD9: gear, 0x86: 8, 0x85: 2, 0x83: 2, 0x149: 6,
                        0xDB: 79, 0x114: 80, 0xDA: 0, 0xDF: 1, 0x68A8: 1,
                        0x699F: 0, 0x69EB: 0, 0x6A16: 255, 0x68CA + gear: 0, 0x32B: 0x97}
                for address, value in data.items():
                    f.memory.mem[address] = value
                f.word(0x68A9 + 2 * (gear - 1), 0xFFFF)
                f.word(0x68AF + 2 * (gear - 1), 1)
                invariant = sum(f.memory.mem[0x2F8:0x32C]) & 255
                f.memory.mem[2] = 1
                f.run(0x7A35, 0xBC2A)
                for offset in range(4, 9):
                    self.assertEqual(f.cpu.s.pc, 0xBC2A)
                    f.step()
                    self.assertEqual(f.cpu.s.pc, 0xBC2B)
                    self.assertTrue(f.cpu.s.ccr & 0x10)
                    f.step()
                    self.assertEqual(f.cpu.s.pc, 0xBC2D)
                    self.assertTrue(f.cpu.s.ccr & 0x10)
                    f.step()
                    cell, checksum = f.memory.events[-2:]
                    self.assertEqual((cell[0], cell[1], checksum[0], checksum[1]),
                                     (0xBC2B, bank + offset, 0xBC2D, 0x32B))
                    self.assertEqual(sum(f.memory.mem[0x2F8:0x32C]) & 255, invariant)
                    self.assertEqual(f.cpu.s.pc, 0xBC30)
                    f.step()
                    self.assertFalse(f.cpu.s.ccr & 0x10)
                    if offset < 8:
                        f.run(0xBC31, 0xBC2A)
                f.run(0xBC31, 0x7A44)
                self.assertLess(f.trace.index(0xBA65), f.trace.index(0xF131))
                self.assertLess(f.trace.index(0xF131), f.trace.index(0xB4A8))
                self.assertEqual(f.memory.mem[0x85] & 0x82, 0x80)
                self.assertEqual(f.memory.mem[0x83] & 0x12, 0)


if __name__ == "__main__":
    unittest.main()
