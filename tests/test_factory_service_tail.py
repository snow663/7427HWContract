"""Native BMHM checks for the consecutive lifetime and service calls."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ServiceTailTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        replay = BoundaryReplay(self.rom)
        for address, value in edits.items():
            replay.memory.mem[address] = value
        return replay

    def test_expiry_rearms_held_clear_before_engine_cleanup(self):
        f = self.fixture({0x42: 1, 0x38E: 4, 0x391: 0x50, 0x367: 198,
                          0x394: 0xAB, 0x44: 4, 0x02B3: 0x99})
        f.word(0x3FFC, 0x1234)
        sp = f.cpu.s.sp
        f.call(0xAE9D)
        self.assertEqual(f.memory.mem[0x367], 199)
        self.assertEqual(f.memory.mem[0x45] & 0x90, 0x90)
        self.assertEqual(f.trace.count(0xF280), 1)
        self.assertEqual(f.trace.count(0xF333), 1)
        f.trace.clear()
        f.call(0xAE9D)
        order = (0xAE9D, 0xF781, 0xF793, 0xAEA0, 0xF64E, 0xF333, 0xF777, 0xAEA3)
        self.assertEqual([pc for pc in f.trace if pc in order], list(order))
        self.assertNotIn(0xF280, f.trace)
        self.assertEqual(f.cpu.s.sp, sp)
        self.assertEqual(f.memory.mem[0x367], 200)
        self.assertEqual(f.memory.mem[0x42] & 3, 0)
        self.assertEqual(f.memory.mem[0x3B] & 0x10, 0)
        self.assertEqual(f.memory.mem[0x45] & 0x90, 0x80)
        self.assertEqual(f.memory.mem[0x0394], 0xAB)
        self.assertEqual(f.readword(0x3FFC), 0x1230)
        self.assertEqual(f.memory.mem[0x302D], 0x26)

    def test_wrapped_receive_age_expires_without_storing_zero(self):
        f = self.fixture({0x42: 1, 0x367: 255, 0x038E: 4})
        f.call(0xF781)
        self.assertIn(0xF793, f.trace)
        self.assertNotIn(0xF78C, f.trace)
        self.assertEqual(f.memory.mem[0x367], 255)
        self.assertEqual(f.memory.mem[0x42] & 3, 0)
        self.assertEqual(f.memory.mem[0x038E], 0)

    def test_duration_boundary_and_cooldown_admit_retained_transmission_request(self):
        f = self.fixture({0x3B: 0x10, 0x42: 3, 0x38E: 4, 0x399: 4, 0x391: 0x10,
                          0x39A: 0x18, 0x39B: 8})
        f.word(0x0368, 0xFFFE)
        self.assertEqual((f.readword(0x51BB), f.readword(0x51BD)), (0xFFFF, 0))
        f.call(0xAE9D)
        self.assertEqual((f.readword(0x0368), f.readword(0x036A)), (0xFFFF, 1))
        self.assertEqual(f.trace.count(0xF280), 1)
        self.assertNotIn(0xF68A, f.trace)
        self.assertEqual(f.memory.mem[0x038E], 0)
        self.assertEqual(f.memory.mem[0x0399], 4)
        f.trace.clear()
        f.call(0xAE9D)
        self.assertLess(f.trace.index(0xF7E3), f.trace.index(0xF68A))
        self.assertEqual((f.readword(0x0368), f.readword(0x036A)), (0, 0))
        self.assertEqual(f.memory.mem[0x3B] & 0x18, 8)
        self.assertEqual(f.memory.mem[0x0103], 1)

    def test_second_status_byte_samples_after_first_publication(self):
        f = self.fixture({0x8C: 255, 0x8D: 255, 0x89: 255, 0x90: 255,
                          0x91: 255, 0x92: 255, 0x93: 0, 0x0131: 0xA5})
        sp = f.cpu.s.sp
        f.cpu._push16(0x7000)
        f.run(0xF64E, 0xF65F)
        self.assertEqual(f.memory.mem[0x0130], 0xFB)
        self.assertEqual(f.memory.mem[0x0131], 0xA5)
        f.memory.mem[0x93] = 0xFF
        f.run(0xF65F, 0x7000)
        self.assertEqual(f.memory.mem[0x0131], 0xDF)
        self.assertEqual([(pc, a, v) for pc, a, v, _ in f.memory.events
                          if a in (0x0130, 0x0131)],
                         [(0xF65C, 0x0130, 0xFB), (0xF674, 0x0131, 0xDF)])
        self.assertEqual(f.cpu.s.sp, sp)

    def test_clears_keep_distinct_counters_and_update_checksum(self):
        engine_counters = (0x0817, 0x021C, 0x081C)
        transmission_counters = (0x0182, 0x0183, 0x0184, 0x0185)
        for entry, cleared, retained in ((0xF333, engine_counters, transmission_counters),
                                         (0xF380, transmission_counters, engine_counters)):
            with self.subTest(entry=entry):
                f = self.fixture(dict.fromkeys(cleared + retained + (0x25, 0x2E, 0x14), 0x7B))
                f.call(entry)
                self.assertTrue(all(f.memory.mem[a] == 0 for a in cleared))
                self.assertTrue(all(f.memory.mem[a] == 0x7B for a in retained + (0x25, 0x2E)))
                self.assertEqual(f.trace.count(0xF326), 1)
                self.assertEqual(f.memory.mem[0x15], (-sum(f.memory.mem[0x0B:0x15])) & 255)


if __name__ == "__main__":
    unittest.main()
