"""Native SCI vector and ALDL publication witnesses for stock BMHM."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class SciPipelineTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, values):
        replay = BoundaryReplay(self.rom)
        for address, value in values.items():
            replay.memory.mem[address] = value
        return replay

    def test_selected_enable_does_not_fall_through_to_lower_priority(self):
        for control, status, gate in ((0xE0, 0xC0, 0xF7F1), (0xC0, 0x40, 0xF7FE)):
            with self.subTest(control=control):
                f = self.fixture({0x302D: control, 0x302E: status, 0x003B: 0x40})
                f.word(0x3FFC, 0x0404)
                f.cpu.s.a, f.cpu.s.b, f.cpu.s.x, f.cpu.s.y = 0x43, 0x12, 0x9876, 0x8123
                before = f.state()
                f.irq(0xFFD6)
                self.assertEqual(f.trace[-2:], [gate, 0xF821])
                self.assertEqual(f.state(), before)
                self.assertEqual(f.memory.mem[0x302D], control)
                self.assertEqual(f.readword(0x3FFC), 0x0404)

    def test_checksum_and_tdre_finish_precede_completion_driver_release(self):
        f = self.fixture({0x302D: 0x88, 0x302E: 0x80, 0x0360: 3, 0x0361: 0xA5,
                          0x0365: 1, 0x0366: 0x44, 0x003B: 0xC0})
        f.word(0x3FFC, 0x0404)
        f.irq(0xFFD6)
        self.assertEqual(f.memory.mem[0x302F], 0x5B)
        self.assertEqual(f.memory.mem[0x0361], 0)
        self.assertEqual(f.memory.mem[0x0360], 4)
        self.assertEqual(f.readword(0x3FFC), 0x0404)

        f.irq(0xFFD6)
        self.assertEqual(f.memory.mem[0x302D], 0x40)
        self.assertEqual(f.memory.mem[0x003B] & 0xC0, 0x40)
        self.assertEqual(f.readword(0x3FFC), 0x0404)
        f.memory.mem[0x302E] = 0x40
        f.irq(0xFFD6)
        self.assertEqual(f.memory.mem[0x302D], 0x26)
        self.assertEqual(f.memory.mem[0x003B] & 0x40, 0)
        self.assertEqual(f.readword(0x3FFC), 0x0400)
        self.assertEqual([(pc, v) for pc, a, v, _ in f.memory.events if a == 0x3FFC],
                         [(0xF81B, 0x0400)])

    def test_checksum_abort_retains_addressed_session_and_partial_payload(self):
        f = self.fixture({0x302D: 0x26, 0x0364: 0xCC, 0x038E: 1, 0x0367: 199})
        self.assertEqual(f.exchange([4, 0x5A], corrupt_checksum=True), b"")
        self.assertIn(0xFA4D, f.trace)
        self.assertNotIn(0xF9BE, f.trace)
        self.assertEqual(f.memory.mem[0x0042] & 3, 1)
        self.assertEqual(bytes(f.memory.mem[0x036C:0x036E]), b"\x04\x5a")
        self.assertEqual(f.readword(0x0360), 0)
        self.assertEqual(f.readword(0x0362), 0)
        self.assertEqual(f.memory.mem[0x0364], 0xCC)
        self.assertEqual(f.memory.mem[0x038E], 1)
        self.assertEqual(f.memory.mem[0x0367], 0)

    def test_stock_broadcast_is_inert_and_fixture_uses_unscaled_offset(self):
        f = self.fixture({0x0002: 1, 0x0802: 0xEC, 0x0804: 2, 0x0850: 0x32, 0x0851: 0x54})
        self.assertEqual(bytes(f.memory.mem[0x518F:0x51B0]), bytes(33))
        f.call(0xF5E8)
        self.assertNotIn(0xF60B, f.trace)
        f.word(0x5190, 0x0800)
        f.word(0x0805, 0x0820)
        f.word(0x0809, 0x0850)
        f.word(0x080B, 0x0851)
        f.call(0xF5E8)
        self.assertEqual(f.readword(0x0362), 0x0800)
        self.assertEqual(f.readword(0x0820), 0x3254)
        self.assertEqual(f.memory.mem[0x302F], 0xEC)
        self.assertEqual(f.memory.mem[0x302D], 0x88)
        self.assertLess(f.trace.index(0xF627), f.trace.index(0xF645))
        f.trace.clear()
        f.call(0xF5E8)
        self.assertIn(0xF64A, f.trace)
        self.assertNotIn(0xF60B, f.trace)
        self.assertEqual(f.memory.mem[0x003B] & 0x60, 0x60)


if __name__ == "__main__":
    unittest.main()
