"""Native BMHM checks for governor target, ignition gating and output handoff."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class GovernorHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        replay = BoundaryReplay(self.rom)
        for address, value in edits.items():
            replay.memory.mem[address] = value
        return replay

    def test_scheduled_target_hook_publishes_before_next_actuator_call(self):
        f = self.fixture({
            0x0002: 3, 0x004F: 0x80, 0x0086: 0x40, 0x400F: 1,
            0x006F: 0, 0x028E: 100, 0x50D8: 96, 0x0299: 0xFF, 0x01D9: 0xC0,
        })
        # Supplied fixture code returns A=$60 with carry set.
        f.memory.mem[0x1809:0x180D] = bytes.fromhex("86 60 0D 39")
        sp = f.cpu.s.sp
        f.cpu._push16(0x7000)
        f.run(0x852C, 0x1809)
        self.assertEqual(f.readword(f.cpu.s.sp + 1), 0x8EE2)
        self.assertEqual(f.readword(f.cpu.s.sp + 3), 0x8547)
        f.run(0x1809, 0x7000)
        self.assertEqual(f.cpu.s.sp, sp)
        self.assertEqual(f.memory.mem[0x0293], 4)
        self.assertEqual(f.memory.mem[0x0299], 0x60)
        self.assertNotIn(0x8EE4, f.trace)
        self.assertNotIn(0x90D3, f.trace)
        self.assertFalse(any(a == 0x306C for _, a, _, _ in f.memory.events))

        f.run(0x7E36, 0x7E40)
        self.assertEqual(f.cpu.s.sp, sp)
        self.assertEqual(f.memory.mem[0x029A], 0x60)
        commands = [v for pc, a, v, _ in f.memory.events if (pc, a) == (0x9163, 0x306C)]
        self.assertEqual(commands, [0x1F48])
        self.assertEqual(f.readword(0x306C), 0x1F48)
        self.assertLess(f.trace.index(0x8EC5), f.trace.index(0x90D3))

    def test_vss_entry_uses_speed_fraction_and_preserves_target_fraction(self):
        f = self.fixture({0x0075: 0x13, 0x50DA: 0x32, 0x50E1: 0x60, 0x01D9: 0x50})
        f.word(0x0284, 0x3280)
        f.word(0x0286, 0x9077)
        f.run(0x8EE4, 0x8F3B)
        self.assertEqual(f.memory.mem[0x0294], 2)
        self.assertEqual(f.memory.mem[0x0075], 0xC0)
        self.assertEqual(f.readword(0x0286), 0x5077)

    def test_anticipation_signed_branch_selects_reduction_or_recovery(self):
        for derivative, target_pc, fraction in ((1, 0x9065, 0), (0x80, 0x9047, 0x77)):
            with self.subTest(derivative=derivative):
                f = self.fixture({0x0075: 2, 0x028D: derivative, 0x0293: 0, 0x50E3: 0})
                f.word(0x0286, 0x5077)
                f.call(0x9010)
                self.assertIn(target_pc, f.trace)
                self.assertEqual(f.memory.mem[0x0287], fraction)

    def test_release_uses_only_high_byte_of_actuator_integral(self):
        for integral, mode in ((0x00F0, 0), (0x0100, 0x10)):
            with self.subTest(integral=integral):
                f = self.fixture({0x0075: 0x10})
                f.word(0x0288, integral)
                f.cpu.s.a = 0x64
                f.call(0x9097)
                self.assertEqual(f.memory.mem[0x0299], 0x64)
                self.assertEqual(f.memory.mem[0x0075], mode)
                self.assertEqual(f.readword(0x0288), integral)

    def test_ignition_cleanup_precedes_tap_and_stop_entry(self):
        for ccr, expected in ((0xC0, 0x50), (0x80, 0x10)):
            with self.subTest(ccr=ccr):
                f = self.fixture({0x0044: 0x10, 0x004F: 0x90, 0x0299: 0x60})
                f.word(0x027E, 8)
                f.word(0x4009, 8)
                f.cpu.s.ccr = ccr
                f.run(0x7D4B, 0x7D8D)
                self.assertEqual(f.cpu.s.ccr, expected)
                self.assertEqual(f.memory.mem[0x004F] & 0x90, 0)
                self.assertEqual(f.memory.mem[0x0299], 0x60)
                self.assertIn((0x7D89, 0x3039, 8, 8), f.memory.events)
                self.assertEqual(f.readword(0x027E), 8)
                self.assertNotIn(0x7DB3, f.trace)


if __name__ == "__main__":
    unittest.main()
