"""Follow the recorded reset vector through WAI wakeups and normal spark output."""
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] /
                      'Semantically structured pseudo-source' / 'tools'))
from test_reset_ref_history import EVIDENCE, History, recorded_rom

REF = 0xFFF2
TOC3 = 0xFFE4
SPARK_WORDS = {0x3FE8, 0x3FE6, 0x3FDC, 0x3FF6}


class ResetToSparkTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def boot(self):
        h = History(self.rom)
        self.assertEqual(h.cpu.s.pc, 0xFC29)
        h.until(0x74D0)
        self.assertEqual([pc for pc in h.trace if pc in
                          (0x7100, 0x71C3, 0x7393, 0x7431, 0x7459, 0x746C)],
                         [0x7100, 0x71C3, 0x7393, 0x7431, 0x7459, 0x746C])
        self.assertEqual((h.cpu.s.sp, h.memory.mem[2], h.memory.read16(0x301A)),
                         (0x03FF, 0x0E, 0x123C))
        return h

    def wake(self, h, vector):
        h.until(0x74D0)
        before, trace_start, event_start = h.state(), len(h.trace), len(h.memory.events)
        h.assert_wai_frame(before)
        frame = bytes(h.memory.mem[0x03F7:0x0400])
        # Supply the timer flag and compare sample through the hardware window.
        flag, entry = {REF: (1, 0x74EA), TOC3: (0x20, 0x793D)}[vector]
        h.memory.mem[0x3023] |= flag
        if vector == TOC3:
            h.memory.mem[0x300E:0x3010] = h.memory.mem[0x301A:0x301C]
        self.assertTrue(h.cpu.interrupt(vector))
        self.assertEqual((h.cpu.s.pc, h.cpu.s.sp), (entry, 0x03F6))
        self.assertEqual(bytes(h.memory.mem[0x03F7:0x0400]), frame)

        spark_frame = None
        for _ in range(30000):
            if h.cpu.s.pc == 0x74D1:
                break
            if h.cpu.s.pc == 0xA466:
                spark_frame = h.cpu.s.sp
                self.assertEqual(h.memory.read16(spark_frame + 1), 0x79FF)
            if h.cpu.s.pc == 0x79FF:
                self.assertIsNotNone(spark_frame)
                self.assertEqual(h.cpu.s.sp, spark_frame + 2)
            h.step()
        else:
            self.fail(f'Interrupt {vector:04X} did not resume the foreground')
        self.assertFalse(h.cpu.waiting)
        self.assertEqual(h.state(), before)
        return h.trace[trace_start:], h.memory.events[event_start:]

    def test_first_ref_and_phase_f_scheduler_run_in_both_wake_orders(self):
        for order in ((REF, TOC3), (TOC3, REF)):
            with self.subTest(first_vector=f'{order[0]:04X}'):
                h = self.boot()
                for vector in order:
                    trace, writes = self.wake(h, vector)
                    if vector == REF:
                        self.assertIn(0x77C6, trace)
                        self.assertEqual(h.memory.mem[0x50] & 0x20, 0x20)
                    else:
                        self.assertEqual([pc for pc in trace if pc in
                                          (0x793D, 0x7989, 0x7A44, 0x7B5A, 0x7A51)],
                                         [0x793D, 0x7989, 0x7A44, 0x7B5A, 0x7A51])
                        self.assertEqual((h.memory.mem[2], h.memory.read16(0x301A)),
                                         (0x0F, 0x156F))
                    self.assertFalse(any(a in SPARK_WORDS for _, a, _, _ in writes))

                trace, writes = self.wake(h, TOC3)
                self.assertEqual([pc for pc in trace if pc in
                                  (0xA466, 0xA4F0, 0xA4F3, 0xAC51, 0xACA6, 0x7AA6)],
                                 [0xA466, 0xA4F0, 0xA4F3, 0xAC51, 0xACA6, 0x7AA6])
                self.assertEqual((h.memory.mem[2], h.memory.read16(0x301A)), (0x10, 0x18A2))
                self.assertEqual(h.memory.mem[0x44] & 8, 8)
                self.assertEqual(h.memory.mem[0x50] & 0x24, 0)
                self.assertFalse(any(a in SPARK_WORDS for _, a, _, _ in writes))

    def test_short_period_history_reaches_the_first_four_word_spark_command(self):
        h = self.boot()
        h.memory.mem[0x3FC0:0x3FC2] = bytes.fromhex('05 00')
        for phase in range(0x0F, 0x15):
            self.wake(h, REF)
            trace, writes = self.wake(h, TOC3)
            self.assertEqual(h.memory.mem[2], phase)
            command = [event for event in writes if event[1] in SPARK_WORDS]
            if phase < 0x14:
                self.assertEqual(command, [])
                self.assertFalse(h.memory.mem[0x4F] & 0x80)

        self.assertEqual(h.memory.mem[0x0210], 0)
        stages = (0x79FC, 0xA466, 0xA4B3, 0xA4EC, 0xA5E5, 0xA700, 0xA84E, 0xA9E0,
                  0xAB44, 0xAB62, 0xAB89, 0xABCB, 0xACA6, 0x79FF, 0x7A51)
        self.assertEqual(tuple(pc for pc in trace if pc in stages), stages)
        self.assertTrue(h.memory.mem[0x4F] & 0x80)
        self.assertFalse({0x180F, 0x1812, 0xAC51}.intersection(trace))
        self.assertEqual(command, [(0xABAA, 0x3FE8, 0xFFFA, 16),
                                   (0xABBA, 0x3FE6, 0xFDF3, 16),
                                   (0xABC0, 0x3FDC, 0x0207, 16),
                                   (0xABC8, 0x3FF6, 0xFFFA, 16)])
        handoff = trace[trace.index(0xAB89):trace.index(0xABCB)]
        self.assertEqual(handoff.count(0xF3ED), 4)


if __name__ == '__main__':
    unittest.main()
