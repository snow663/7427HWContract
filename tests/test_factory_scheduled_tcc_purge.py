"""Native BMHM scheduler joins for electronic TCC and purge."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledTccPurgeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_slot_five_uses_full_phase_for_catalyst_and_resamples_tcc_option(self):
        for phase, skip_tcc in ((5, False), (0x15, False), (5, True)):
            with self.subTest(phase=phase, skip_tcc=skip_tcc):
                f = BoundaryReplay(self.rom)
                f.memory.mem[2] = phase
                f.memory.mem[0x4F] = 0x80
                f.memory.mem[0x400F] = 0x10
                f.run(0x7A44, 0x7B03)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A51))
                f.run(0x7B03, 0x7B09)
                self.assertIn(0xD472, f.trace)
                self.assertEqual(0xD3C7 in f.trace, phase == 5)
                if skip_tcc:
                    f.memory.mem[0x400F] |= 0x40
                f.run(0x7B09, 0x7A51)
                self.assertEqual(f.cpu.s.sp, 0x03F4)
                self.assertEqual(0xC6BB in f.trace, not skip_tcc)

    def test_tcc_service_selectors_override_normal_fault_dispatch(self):
        for selector, requests in ((0, 0), (100, 0), (101, 4), (200, 4), (201, 2)):
            with self.subTest(selector=selector):
                f = BoundaryReplay(self.rom)
                f.memory.mem[0x99] = 8
                f.memory.mem[0x8B] = 0
                f.memory.mem[0x9C] = 1
                f.memory.mem[0x10A] = selector
                f.word(0x126, 0x1234)
                f.call(0xC6BB)
                command = 652 * selector if selector == 100 else (0 if selector == 0 else 0x1234)
                self.assertEqual(f.readword(0x126), command)
                self.assertEqual(f.memory.mem[0x8B] & 6, requests)
                self.assertEqual(f.memory.mem[0x8C] & 8, 8)
                words = [address for _, address, _, width in f.memory.events if width == 16]
                self.assertEqual(words[:3], [0x8C, 0x129, 0x12B])
                self.assertEqual(f.memory.mem[0x8A] & 0x14, 0x14 if selector == 100 else 0)

    def test_tcc_map_bypass_combines_different_masks(self):
        for fault, mask, bypass in ((0x10, 0x30, True), (0x20, 0x30, True),
                                    (0x30, 0x10, False), (0, 0x30, False)):
            with self.subTest(fault=fault, mask=mask):
                f = BoundaryReplay(self.rom)
                f.memory.mem[0x18] = fault
                f.memory.mem[0x5B2D] = mask
                f.memory.mem[0x89] = 0
                f.memory.mem[0x6AED] = 1
                f.memory.mem[0x1C0] = 0
                f.cpu._push16(0x7000)
                f.run(0xC82F, 0x7000)
                self.assertEqual(0xC849 in f.trace, bypass)
                self.assertEqual(0xC83A in f.trace, not bypass)
                self.assertEqual(f.cpu.s.sp, 0x03F4)

    def test_slot_a_phase_hold_and_hot_start_precede_normal_admission(self):
        for phase, expected in ((0x0A, (255, 77, 9, 0x80)), (0x1A, (23, 77, 9, 0))):
            with self.subTest(phase=phase):
                f = BoundaryReplay(self.rom)
                for address, value in {2: phase, 6: 151, 0x41: 0, 0x46: 8, 0x400C: 0x80,
                                       0x402C: 150, 0x1D6: 23, 0x1D7: 77, 0x1D8: 9}.items():
                    f.memory.mem[address] = value
                f.word(0x402D, 350)
                f.word(0xFD, 350)
                f.run(0x7A44, 0x7B39)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A51))
                f.run(0x7B39, 0x7A51)
                self.assertIn(0xD2B2, f.trace)
                self.assertEqual(f.cpu.s.sp, 0x03F4)
                self.assertEqual(tuple(f.memory.mem[a] for a in (0x1D6, 0x1D7, 0x1D8, 0x41)), expected)


if __name__ == "__main__":
    unittest.main()
