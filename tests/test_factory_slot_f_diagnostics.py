"""Native BMHM witnesses for Slot F observation and fault-reaction order."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class SlotFDiagnosticsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        replay = BoundaryReplay(self.rom)
        for address, value in edits.items():
            replay.memory.mem[address] = value
        return replay

    def test_current_fault_reaches_the_selected_reaction_in_the_same_slot(self):
        for alternate, primary, injection in ((0, 0x80, 0x90), (2, 0x88, 0x80)):
            with self.subTest(alternate=alternate):
                f = self.fixture({0x02: 0x18, 0x8E: 0x80, 0x5B06: 2, 0x5B8F: 1,
                                  0x5B31: 2, 0x5B3A: alternate, 0xE71D: 2, 0xE75C: 2,
                                  0x98: 0x80, 0x99: 0x80})
                sp = f.cpu.s.sp
                f.call(0x7B5A)
                self.assertEqual(f.cpu.s.sp, sp)
                order = [0xC514, 0xC4F5, 0xE905, 0xE99E, 0xEE02, 0xEE61, 0xEEBC,
                         0xEC2D, 0xEC71, 0xECFF, 0xEF88, 0xF02F, 0xF0AD, 0xE62D,
                         0xE6E5, 0xE286, 0x7B69]
                self.assertEqual([pc for pc in f.trace if pc in order], order)
                self.assertEqual([f.memory.mem[a] for a in (0x1C, 0x98, 0x99, 0x51)],
                                 [2, primary, injection, 4])

    def test_freeze_keeps_observations_but_existing_faults_still_react(self):
        f = self.fixture({0x02: 0x18, 0x3B: 4, 0x1C: 2, 0x0176: 19,
                          0x5B31: 2, 0x5B3A: 0, 0xE75C: 2})
        f.call(0x7B5A)
        self.assertIn(0xEC2D, f.trace)
        self.assertNotIn(0xEC31, f.trace)
        self.assertEqual(f.memory.mem[0x0176], 19)
        self.assertEqual(f.memory.mem[0x99] & 0x10, 0x10)
        self.assertIn(0xE286, f.trace)
        self.assertIn(0x7B69, f.trace)

    def test_captured_first_good_observation_limits_current_fault_recovery(self):
        f = self.fixture({0x1C: 2, 0x0176: 4, 0x2A: 254, 0x5B06: 2,
                          0x5B8E: 90, 0x5B90: 255})
        f.call(0xEC2D)
        self.assertEqual(f.memory.mem[0x2A], 0)
        self.assertEqual(f.memory.mem[0x95] & 0x20, 0x20)
        self.assertEqual(f.memory.mem[0x1C] & 2, 0)
        self.assertEqual(f.memory.mem[0x0176], 0)
        f.memory.mem[0x1C] |= 2
        f.call(0xEC2D)
        self.assertEqual(f.memory.mem[0x1C] & 2, 2)
        self.assertEqual(f.trace.count(0xEC5C), 1)

    def test_temperature_fault_uses_asymmetric_entry_and_recovery(self):
        f = self.fixture({0x5B07: 8, 0xB5: 100, 0x5B9E: 90, 0x5B9F: 100,
                          0x1B: 0x40})
        f.word(0x5BA0, 0x0100)
        f.word(0x017A, 0x00FF)
        f.call(0xECFF)
        self.assertEqual(f.memory.mem[0x1D] & 8, 0)
        self.assertEqual(f.readword(0x017A), 0)
        f.memory.mem[0x1B] = 0
        f.word(0x017A, 0x00FF)
        f.call(0xECFF)
        self.assertEqual(f.memory.mem[0x1D] & 8, 8)
        f.memory.mem[0x1B] = 0x40
        f.memory.mem[0xB5] = 89
        f.word(0x017A, 0x00FF)
        f.call(0xECFF)
        self.assertEqual(f.memory.mem[0x1D] & 8, 0)

    def test_scanner_restores_b_y_and_returns_match_in_a_and_ccr(self):
        for alternate, matches in ((0, True), (2, False)):
            with self.subTest(alternate=alternate):
                f = self.fixture({0x1E: 2, 0x5B33: 2, 0x5B3C: alternate})
                f.memory.mem[0x0849] = 2
                f.cpu.s.x, f.cpu.s.b, f.cpu.s.y = 0x0840, 0xB5, 0xB712
                sp = f.cpu.s.sp
                f.call(0xE6BC)
                self.assertEqual((f.cpu.s.sp, f.cpu.s.b, f.cpu.s.y), (sp, 0xB5, 0xB712))
                self.assertEqual(f.cpu.s.a, 2 if matches else 0)
                self.assertEqual(bool(f.cpu.s.ccr & 4), not matches)
                self.assertEqual(f.trace.count(0xE6C6), 1 if matches else 9)

    def test_common_scanner_wrappers_and_reserved_return(self):
        wrappers = (
            (0xE654, 0xE71F, 0x98, 0x10), (0xE664, 0xE728, 0x98, 0x20),
            (0xE674, 0xE731, 0x98, 0x40), (0xE684, 0xE74C, 0x98, 0x80),
            (0xE69C, 0xE73A, 0x99, 1), (0xE6AC, 0xE743, 0x99, 2),
            (0xE6E5, 0xE755, 0x99, 0x10),
        )
        for entry, mask, address, bit in wrappers:
            for qualifies in (False, True):
                with self.subTest(entry=entry, qualifies=qualifies):
                    initial = 0xFF & ~bit if qualifies else 0xFF
                    f = self.fixture({0x16: 1, 0x87: 2, address: initial, 0x5B2B: 1,
                                      0x5B34: 0, mask + 1: int(qualifies)})
                    f.call(entry)
                    self.assertIn(0xE6BC, f.trace)
                    self.assertEqual(f.memory.mem[address], 0xFF if qualifies else 0xFF & ~bit)

        for live in (0, 0x80):
            f = self.fixture({0x1D: live, 0x87: 0, 0x98: 0x17})
            f.call(0xE684)
            self.assertNotIn(0xE6BC, f.trace)
            self.assertEqual(f.memory.mem[0x98], 0x17 | live)
        f = self.fixture({})
        sp = f.cpu.s.sp
        f.call(0xE6E4)
        self.assertEqual(f.trace, [0xE6E4])
        self.assertEqual(f.cpu.s.sp, sp)


if __name__ == "__main__":
    unittest.main()
