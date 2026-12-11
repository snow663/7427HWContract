"""Native BMHM slot 1 request and slot D nonelectronic TCC command."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class NonelectronicTccHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        f = BoundaryReplay(self.rom)
        for address, value in {
            0x400F: 0x50, 0x4F: 0x80, 0x4D: 0, 0x06: 100, 0x63: 30, 0xA7: 125,
            0x89: 0, 0x284: 60, 0x1D9: 40, 0x853: 1, 0x854: 40,
            0x515A: 100, 0x515B: 5, 0x515C: 10, 0x515D: 10, 0x515E: 3, 0x515F: 7,
            0x5160: 200, 0x5161: 210, 0x5162: 20, 0x5163: 30,
            0x5164: 20, 0x5165: 30, 0x5166: 40, 0x5167: 50,
        }.items():
            f.memory.mem[address] = value
        f.memory.mem[0x5168:0x5171] = bytes(9)
        f.memory.mem[0x5171:0x5190] = bytes([255]) * (0x5190 - 0x5171)
        return f

    def dispatch(self, f, phase, slot):
        f.memory.mem[2] = phase
        entry_sp = f.cpu.s.sp
        f.run(0x7A44, slot)
        self.assertEqual((f.cpu.s.sp, f.readword(f.cpu.s.sp + 1)), (entry_sp - 2, 0x7A51))
        f.run(slot, 0x7A51)
        self.assertEqual(f.cpu.s.sp, entry_sp)

    def test_retained_slot_one_request_reaches_later_slot_d_output(self):
        f = self.fixture()
        f.word(0x306A, 0x1234)
        self.dispatch(f, 1, 0x7AAD)
        calls = [pc for pc in f.trace if pc in (0xC583, 0xC668, 0xADAA)]
        self.assertEqual(calls, [0xC583, 0xC668, 0xADAA])
        self.assertEqual((f.memory.mem[0x853], f.memory.mem[0x89] & 0x20), (0, 0))
        self.assertEqual(f.readword(0x306A), 0x1234)
        self.dispatch(f, 13, 0x7B48)
        self.assertEqual(f.readword(0x306A), 0x7F00)

        self.dispatch(f, 17, 0x7AAD)
        self.assertEqual(f.memory.mem[0x89] & 0x20, 0x20)
        self.assertEqual(f.readword(0x306A), 0x7F00)
        f.call(0xC514)
        self.assertEqual(f.readword(0x306A), 0x7F00)
        self.assertNotIn(0xC56B, f.trace)
        self.dispatch(f, 29, 0x7B48)
        self.assertEqual(f.readword(0x306A), 0x7FFF)

        # Equality at the locked lower bound releases and uses the normal
        # rejection delay. The later publisher observes the cleared bit.
        f.memory.mem[0x284] = 30
        self.dispatch(f, 33, 0x7AAD)
        self.assertEqual((f.memory.mem[0x853], f.memory.mem[0x89] & 0x20), (3, 0))
        self.dispatch(f, 45, 0x7B48)
        self.assertEqual([(pc, value) for pc, address, value, _ in f.memory.events
                          if address == 0x306A], [(0xCDF3, 0x7F00), (0xCDF3, 0x7FFF), (0xCDF3, 0x7F00)])

    def test_upper_equality_locks_early_but_low_load_precedes_it(self):
        f = self.fixture()
        f.memory.mem[0x5160] = f.memory.mem[0x5161] = 60
        f.memory.mem[0x06] = 0
        f.memory.mem[0x853] = 9
        f.call(0xADAA)
        self.assertEqual((f.memory.mem[0x89] & 0x20, f.memory.mem[0x853]), (0x20, 9))
        self.assertNotIn(0xADE7, f.trace)
        f.memory.mem[0x5168:0x5171] = bytes([100]) * 9
        f.call(0xADAA)
        self.assertEqual((f.memory.mem[0x89] & 0x20, f.memory.mem[0x853]), (0, 7))

    def test_lower_speed_and_curve_choices_resample_live_lock(self):
        f = self.fixture()
        f.cpu._push16(0x7000)
        f.run(0xADAA, 0xAE0C)
        self.assertEqual(f.cpu.s.x, 0x5164)
        f.memory.mem[0x89] = 0x20
        f.run(0xAE0C, 0xAE11)
        self.assertEqual(f.cpu.s.x, 0x5165)
        f.run(0xAE11, 0xAE1F)
        f.memory.mem[0x89] = 0
        f.run(0xAE1F, 0xAE28)
        self.assertEqual((f.cpu.s.x, f.cpu.s.y), (0x517E, 0x5163))
        f.run(0xAE28, 0x7000)
        self.assertEqual(f.memory.mem[0x853], 0)

    def test_disabled_mode_leaves_request_history_and_tcc_output_alone(self):
        f = self.fixture()
        f.memory.mem[0x400F] = 0x10
        f.memory.mem[0x89] = 0xA0
        f.memory.mem[0x854] = 0xA5
        f.word(0x306A, 0x4567)
        self.dispatch(f, 1, 0x7AAD)
        self.assertEqual(tuple(f.memory.mem[a] for a in (0x89, 0x853, 0x854)), (0xA0, 1, 0xA5))
        self.dispatch(f, 13, 0x7B48)
        self.assertEqual(f.readword(0x306A), 0x4567)


if __name__ == '__main__':
    unittest.main()
