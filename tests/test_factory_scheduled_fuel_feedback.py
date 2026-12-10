"""Native BMHM witnesses for scheduled oxygen feedback and AFR/BLM joins."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledFuelFeedbackTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, updates):
        replay = BoundaryReplay(self.rom)
        for address, value in updates.items():
            replay.memory.mem[address] = value
        return replay

    def test_oxygen_reset_preserves_the_filter_fraction_and_previous_sample(self):
        f = self.fixture({0x0002: 0, 0x004F: 0x10, 0x003B: 0x10,
                          0x0391: 1, 0x0392: 1, 0x020F: 190, 0x025F: 12,
                          0x027A: 34, 0x026F: 91, 0x01D4: 0x72,
                          0x01D5: 0x76})
        f.word(0x01D2, 0x887D)
        sp = f.cpu.s.sp
        f.call(0x852C)
        self.assertEqual(f.cpu.s.sp, sp)
        self.assertEqual(f.readword(0x01D2), 0x667D)
        self.assertEqual(f.memory.mem[0x01D4], 0x72)
        self.assertEqual([f.memory.mem[a] for a in (0x020F, 0x025F, 0x027A, 0x026F)],
                         [128, 0, 0, 0])
        self.assertLess(f.trace.index(0x891D), f.trace.index(0x8533))
        self.assertNotIn(0x891E, f.trace)

    def test_pe_reads_old_speed_delta_before_exact_phase_blm_refresh(self):
        for phase, expected in ((0x9F, 0x0220), (0x1F, 0)):
            with self.subTest(phase=phase):
                f = self.fixture({
                    0x0002: phase, 0x004F: 0x10, 0x0006: 120, 0x0062: 80,
                    0x0063: 0x6F, 0x0065: 0x64, 0x01D9: 120, 0x01DB: 120,
                    0x01D4: 0x72, 0x01D5: 0x76, 0x01E3: 255, 0x01CD: 0,
                    0x4914: 255, 0x4915: 20, 0x4916: 200, 0x4917: 0,
                    0x4918: 200, 0x4921: 0, 0x4923: 0, 0x4C64: 255,
                    **{a: 40 for a in range(0x4C65, 0x4C6E)},
                })
                f.word(0x0284, 0x1160)
                f.word(0x0818, 0)
                f.word(0x081A, 0x1380)
                f.word(0x4926, 1)
                sp = f.cpu.s.sp
                f.call(0x852C)
                self.assertEqual(f.cpu.s.sp, sp)
                self.assertIn((0x8BF3, 0x0818, 0), f.memory.reads)
                self.assertEqual(f.readword(0x0818), expected)
                if phase == 0x9F:
                    self.assertLess(f.trace.index(0x8BF3), f.trace.index(0x8C85))
                else:
                    self.assertNotIn(0x8C85, f.trace)
                self.assertLess(f.trace.index(0x8C70), f.trace.index(0x8EB0))
                self.assertLess(f.trace.index(0x8EB3), f.trace.index(0x8542))
                self.assertEqual(f.memory.mem[0x0065], 0x6F)
                self.assertEqual(f.memory.mem[0x01D4], 0x76)
                self.assertNotIn(0x8E9A, f.trace)

    def test_service_afr_takes_priority_over_extension_then_learning_runs(self):
        f = self.fixture({0x004F: 0x10, 0x003B: 0x10, 0x0395: 4,
                          0x0397: 0x91, 0x0086: 0x40})
        f.call(0x891E)
        self.assertEqual(f.memory.mem[0x024B], 0x91)
        self.assertNotIn(0x8C6A, f.trace)
        self.assertLess(f.trace.index(0x8C70), f.trace.index(0x8C73))

    def test_afr_extension_has_a_native_return_frame(self):
        f = self.fixture({0x004F: 0x10, 0x0086: 0x40, 0x024B: 0x73})
        sp = f.cpu.s.sp
        f.cpu._push16(0x7000)
        f.run(0x891E, 0x1800)
        self.assertEqual(f.cpu.s.sp, sp - 4)
        self.assertEqual(f.readword(sp - 3), 0x8C6D)
        self.assertEqual(f.readword(sp - 1), 0x7000)
        self.assertEqual(f.memory.mem[0x024B], 0x73)
        self.assertNotIn(0x8C73, f.trace)

    def test_stopped_afr_bypasses_finish_but_still_runs_blm_tail(self):
        f = self.fixture({0x004F: 0, 0x0086: 0x40, 0x003B: 0x10,
                          0x0395: 4, 0x0397: 0x91, 0x01D5: 0x76})
        f.call(0x891E)
        self.assertNotIn(0x8A92, f.trace)
        self.assertNotIn(0x8C38, f.trace)
        self.assertEqual(f.memory.mem[0x024A], f.memory.mem[0x024B])
        self.assertEqual(f.memory.mem[0x01D4], 0x76)


if __name__ == "__main__":
    unittest.main()
