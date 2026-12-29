"""Native BMHM gear selection and board-output handoff from slots 3 and B."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledGearSelectionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_slot_three_hook_returns_before_marker_gear_and_output(self):
        for phase, slot in ((3, 0x7ABD), (11, 0x7B3D)):
            with self.subTest(phase=phase):
                f = BoundaryReplay(self.rom)
                for address, value in {2: phase, 0x86: 0x40, 0x400F: 0x10, 0xA2: 1,
                                       0xD9: 1, 0x83: 9, 0x0F00: 0x12}.items():
                    f.memory.mem[address] = value
                # Supplied fixture writes the service selector, then returns.
                f.memory.mem[0x1806:0x180C] = bytes.fromhex('86 05 B7 01 03 39')
                f.word(0x126, 0x1234)
                f.run(0x7A44, slot)
                self.assertEqual((f.cpu.s.sp, f.readword(0x03F3)), (0x03F2, 0x7A51))
                if phase == 3:
                    f.run(slot, 0x1806)
                    self.assertEqual((f.cpu.s.sp, f.readword(0x03EF)), (0x03EE, 0xF5D6))
                f.run(f.cpu.s.pc, 0x7A51)
                self.assertEqual(f.cpu.s.sp, 0x03F4)
                self.assertEqual(f.trace.count(0xD4EB), 1)
                self.assertEqual(f.trace.count(0xC514), 1)
                self.assertLess(f.trace.index(0xD4EB), f.trace.index(0xC514))
                addresses = (0x103, 0x0F00, 0xD9, 0x306A)
                writes = [(address, value) for _, address, value, _ in f.memory.events
                          if address in addresses]
                if phase == 3:
                    self.assertEqual(writes, [(0x103, 5), (0x0F00, 0xF7), (0x103, 4),
                                              (0xD9, 3), (0x306A, 0x7F12)])
                    self.assertEqual(f.memory.mem[0x83] & 9, 0)
                    self.assertEqual(f.memory.mem[0x187], 0xFF)
                    self.assertEqual(f.memory.mem[0x4C] & 3, 3)
                else:
                    self.assertEqual(writes, [(0xD9, 0), (0x306A, 0x7F12)])
                    self.assertEqual(f.memory.mem[0x83] & 9, 8)
                    self.assertNotIn(0x1806, f.trace)

    def test_upshift_accepts_equality_and_downshift_requires_lower_speed(self):
        for gear, threshold, speed, expected in (
            (1, 0x105, 64, 2), (3, 0x109, 64, 3), (3, 0x109, 63, 2),
        ):
            with self.subTest(gear=gear, speed=speed):
                f = BoundaryReplay(self.rom)
                for address, value in {0x80: 1, 0xD9: gear, 0xD7: speed, 0x125: 255,
                                       threshold: 64}.items():
                    f.memory.mem[address] = value
                f.call(0xD4EB)
                self.assertEqual(f.memory.mem[0xD9], expected)
                self.assertEqual(f.memory.mem[0x84], 8 if gear == 1 else 0x80)
                event = 1 if expected > gear else (8 if expected < gear else 0)
                self.assertEqual(f.memory.mem[0x83] & 9, event)

    def test_inhibited_downshift_samples_live_gear_after_off_age_check(self):
        f = BoundaryReplay(self.rom)
        for address, value in {0x80: 1, 0xD9: 3, 0xD7: 50, 0x109: 200,
                               0x125: 1, 0x5D30: 200}.items():
            f.memory.mem[address] = value
        f.cpu._push16(0x7000)
        f.run(0xD4EB, 0xD65A)
        self.assertEqual(f.cpu.s.b, 2)
        f.memory.mem[0xD9] = 1
        f.step()
        self.assertEqual(f.cpu.s.b, 1)
        f.run(0xD65C, 0x7000)
        self.assertEqual(f.memory.mem[0x83] & 0x29, 0x20)
        self.assertFalse(any(address == 0xD9 for _, address, _, _ in f.memory.events))
        self.assertEqual(f.cpu.s.sp, 0x03F4)


if __name__ == "__main__":
    unittest.main()
