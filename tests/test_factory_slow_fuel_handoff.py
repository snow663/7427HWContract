"""Native BMHM witnesses for the slow fuel phase and admission joins."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class SlowFuelHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        replay = BoundaryReplay(self.rom)
        for address, value in edits.items():
            replay.memory.mem[address] = value
        return replay

    def test_slot_f_phase_gate_follows_charge_temperature_and_offset(self):
        for phase, admitted in ((0x08, True), (0x18, False)):
            with self.subTest(phase=phase):
                f = self.fixture({0x02: phase, 0x4F: 0x10, 0x02CA: 2, 0x02CC: 2,
                                  0x02C8: 0x40, 0xA7: 140, 0x06: 90, 0x5B04: 0,
                                  0x024A: 140})
                sp = f.cpu.s.sp
                f.call(0x7B60)
                self.assertEqual(f.cpu.s.sp, sp)
                self.assertEqual(f.readword(0x0236), 0x9480)
                self.assertEqual(f.memory.mem[0x0256], 0x1B)
                stores = [(pc, address) for pc, address, _, _ in f.memory.events
                          if pc in (0xE2F8, 0xE303, 0x7B69)]
                self.assertEqual(stores, [(0xE2F8, 0x0236), (0xE303, 0x0256), (0x7B69, 0x51)])
                self.assertLess(f.trace.index(0xE303), f.trace.index(0xE306))
                self.assertLess(f.trace.index(0xE561 if admitted else 0xE30A),
                                f.trace.index(0x7B69))
                self.assertEqual(0xE30B in f.trace, admitted)
                self.assertEqual(0xE477 in f.trace, admitted)
                self.assertEqual(f.memory.mem[0x02CA], 1 if admitted else 2)
                self.assertEqual(f.memory.mem[0x02CC], 1 if admitted else 2)
                self.assertEqual(f.memory.mem[0x02C8], 0x40)

    def test_spark_hold_uses_phase_high_nibble_after_afr_hold(self):
        for phase, spark_delay in ((0, 1), (8, 1), (15, 1), (32, 2)):
            with self.subTest(phase=phase):
                f = self.fixture({0x02: phase, 0x4F: 0x10, 0x02CA: 2,
                                  0x02CC: 2, 0x02C8: 0x40, 0x02CB: 0x50})
                f.call(0xE3BB)
                self.assertEqual(f.memory.mem[0x02CA], 1)
                self.assertEqual(f.memory.mem[0x02CC], spark_delay)
                self.assertEqual(f.memory.mem[0x02C8], 0x40)
                self.assertEqual(f.memory.mem[0x02CB], 0x50)

    def test_nonrunning_seed_suppression_retains_enrichment_and_refreshes_decay_gains(self):
        saved = {0x02C8: 0x54, 0x02C9: 0x12, 0x02CA: 0x34, 0x02CB: 0x56, 0x02CC: 0x78}
        f = self.fixture(saved | {0x04: 8, 0x4F: 0, 0x06: 90, 0x0267: 0xFF, 0x01FF: 0xFF,
                                  0x0241: 7})
        f.call(0xE33C)
        self.assertEqual({a: f.memory.mem[a] for a in saved}, saved)
        self.assertNotIn(0xE34C, f.trace)
        stores = [(pc, address) for pc, address, _, _ in f.memory.events
                  if address in (0x0267, 0x01FF)]
        self.assertEqual(stores, [(0xE37E, 0x0267), (0xE389, 0x01FF)])
        self.assertEqual(f.memory.mem[0x0241], 7)

    def test_activity_threshold_expires_on_next_call(self):
        f = self.fixture({0x4F: 0x10, 0x04: 3, 0x0241: 3, 0x48D2: 4, 0x06: 255,
                          0x48D0: 0, 0x48D6: 0, 0x48D7: 255, 0x48D4: 0,
                          0x48D5: 255, 0x48D3: 255, 0x024A: 147, 0x48E7: 147})
        f.call(0xE477)
        self.assertEqual(f.memory.mem[0x0241], 4)
        self.assertEqual(f.memory.mem[0x04] & 1, 1)
        self.assertEqual(f.memory.mem[0x3E] & 0xA2, 0xA2)
        f.call(0xE477)
        self.assertEqual(f.memory.mem[0x0241], 4)
        self.assertEqual(f.memory.mem[0x04] & 1, 0)
        self.assertEqual(f.memory.mem[0x3E] & 0xA2, 0)

    def test_service_selection_has_opposite_polarity_in_o2_control(self):
        for selector, closed, next_pc in ((0, 0, 0x8790), (1, 0xA0, 0x8779)):
            with self.subTest(selector=selector):
                f = self.fixture({0x4F: 0x10, 0x3B: 0x10, 0x0391: 1, 0x0392: selector,
                                  0x06: 0, 0x04: 0})
                f.call(0xE477)
                self.assertEqual(f.memory.mem[0x3E] & 0xA0, closed)
                f.cpu._push16(0x7000)
                f.run(0x86F2, next_pc)
                self.assertNotIn(0xE4A4, f.trace)


if __name__ == "__main__":
    unittest.main()
