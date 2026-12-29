"""Native BMHM retained pressure shape and clutch command histories."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class PressureTccTransitionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_shape_seeds_once_then_accumulates_and_returns_to_steady(self):
        f = BoundaryReplay(self.rom)
        for address, value in {0x83: 1, 0x8F: 1, 0xD9: 1, 0xDB: 10, 0x91: 0,
                               0x98: 0, 0xA2: 0, 0x5F2D: 255, 0x13C: 2, 0x13D: 3}.items():
            f.memory.mem[address] = value
        f.word(0xF9, 0x5000)
        f.word(0x5F19, 0x9000)
        for start, value in ((f.readword(0xBE55), 0x90), (f.readword(0xBE37), 0x40),
                             (f.readword(0xBE3D), 0x81), (0x6754, 0x85)):
            f.memory.mem[start:start + 17] = bytes([value]) * 17

        f.call(0xBCC6)
        self.assertEqual((f.memory.mem[0x13C], f.memory.mem[0x13D], f.readword(0x13E)),
                         (0, 0, 0))
        self.assertEqual((f.memory.mem[0x8E] & 1, f.memory.mem[0x8F] & 1), (1, 0))

        f.memory.mem[0x83] = 0
        for expected in (0x1008, 0x1010):
            f.call(0xBCC6)
            self.assertEqual((f.cpu.s.d, f.readword(0x13E)), (expected, expected))
        self.assertEqual(f.trace.count(0xBD35), 1)

        f.memory.mem[0x83] = 8
        f.call(0xBCC6)
        self.assertEqual((f.memory.mem[0x8E] & 1, f.readword(0x13E)), (0, 0x0500))

    def test_apply_holds_then_converges_and_release_expires(self):
        f = BoundaryReplay(self.rom)
        for address, value in {0x87: 0, 0x8A: 0, 0x8B: 0x86, 0x89: 0x60, 0xD9: 1,
                               0x10B: 0x60, 0x10C: 0, 0x10F: 0x60, 0x110: 1}.items():
            f.memory.mem[address] = value
        for address, value in ((0x11F, 0), (0x121, 2), (0x126, 0x4100),
                               (0x129, 0x5000), (0x12B, 0x2000)):
            f.word(address, value)
        for hold_age in (1, 2):
            f.call(0xC00B)
            self.assertEqual((f.readword(0x11F), f.readword(0x126)), (hold_age, 0))
            self.assertEqual((f.memory.mem[0x8B] & 0xC0, f.memory.mem[0x89] & 0x70), (0xC0, 0))
        f.call(0xC00B)
        self.assertEqual((f.readword(0x11F), f.readword(0x126)), (0, 0x5000))
        self.assertEqual((f.memory.mem[0x8B] & 0xC0, f.memory.mem[0x89] & 0x70), (0, 0x60))

        for address, value in {0x8B: 2, 0x10C: 0xC0, 0x10D: 0, 0x10E: 4, 0x110: 0x10}.items():
            f.memory.mem[address] = value
        f.word(0xED, 0xFFFF)
        f.call(0xC00B)
        self.assertEqual((f.readword(0x126), f.memory.mem[0xE5]), (0x4F80, 0))
        self.assertEqual((f.memory.mem[0x89] & 0x70, f.memory.mem[0x8A] & 0x40), (0x10, 0x40))
        f.memory.mem[0x12D] = 4
        f.call(0xC00B)
        self.assertEqual(f.readword(0x126), 0x4F00)
        f.memory.mem[0x12D] = 5
        f.call(0xC00B)
        self.assertEqual((f.readword(0x126), f.memory.mem[0x8A] & 0x40), (0, 0))

    def test_converged_candidate_uses_f6_internally_and_restores_f2(self):
        f = BoundaryReplay(self.rom)
        for address, value in {0x8B: 4, 0x89: 0x60, 0x8A: 0, 0x83: 0, 0x87: 0,
                               0x10F: 0x61, 0x110: 0, 0xF6: 0x5A, 0xE9: 0,
                               0xEA: 2, 0xF5: 2}.items():
            f.memory.mem[address] = value
        f.word(0xED, 0xFFFF)
        f.word(0x129, 0xFFFF)
        f.cpu._push16(0x7000)
        f.run(0xC00B, 0xC166)
        self.assertEqual(f.cpu.s.d, 0x615B)
        f.run(0xC166, 0xC174)
        self.assertEqual(f.cpu.s.d, 0x615A)
        f.step()
        self.assertEqual(f.cpu.s.d, 0x6161)
        f.run(0xC176, 0x7000)
        self.assertEqual(f.readword(0xF3), 0x6161)
        self.assertEqual(f.readword(0x126), 0x6161)


if __name__ == "__main__":
    unittest.main()
