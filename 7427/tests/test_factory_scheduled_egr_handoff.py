"""Native BMHM scheduler joins and retained EGR publication."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


class ScheduledEgrHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_slot_nine_demand_reaches_later_even_duty_and_odd_output(self):
        f = BoundaryReplay(self.rom)
        for address, value in {
            0x02: 9, 0x3B: 0x10, 0x4F: 0x80, 0x51: 0x10, 0x86: 0,
            0x0393: 2, 0x0394: 0x5A, 0x400D: 0, 0x485D: 0x5A,
        }.items():
            f.memory.mem[address] = value
        f.word(0x0232, 0x2800)
        entry_sp = f.cpu.s.sp
        f.run(0x7A1C, 0x7A44)
        f.run(0x7A44, 0x7B2F)
        self.assertEqual((f.cpu.s.sp, f.readword(f.cpu.s.sp + 1)), (entry_sp - 2, 0x7A51))
        for caller, callee, resume in [(0x7B2F, 0xCF16, 0x7B32), (0x7B32, 0xA2B0, 0x7B35),
                                       (0x7B35, 0xD4DA, 0x7B38)]:
            f.run(caller, callee)
            self.assertEqual((f.cpu.s.sp, f.readword(f.cpu.s.sp + 1)), (entry_sp - 4, resume))
            f.run(callee, resume)
        f.run(0x7B38, 0x7A51)
        self.assertEqual(f.cpu.s.sp, entry_sp)
        self.assertIn(0x9CFD, f.trace)
        self.assertNotIn(0x1815, f.trace)
        self.assertEqual(f.readword(0x3FD8), 0xF000)

        f.memory.mem[0x51] = 0
        f.memory.mem[0x02] = 10
        f.run(0x79FF, 0x7A0C)
        self.assertEqual(f.memory.mem[0x01AF], 0x5A)
        self.assertNotIn(0xD03E, f.trace)
        self.assertEqual(f.readword(0x3FD8), 0xF000)

        f.memory.mem[0x02] = 11
        f.run(0x7A1C, 0x7A1F)
        f.memory.mem[0x02] = 12
        f.run(0x79FF, 0x7A14)
        roots = {0xCDF7, 0xCF16, 0xA2B0, 0x9CFD, 0xD4DA, 0xD14E, 0xD1F6, 0xD03E}
        self.assertEqual([pc for pc in f.trace if pc in roots],
                         [0xCDF7, 0xCF16, 0xA2B0, 0x9CFD, 0xD4DA,
                          0xD14E, 0xD1F6, 0xCDF7, 0xD14E, 0xD1F6, 0xD03E])
        self.assertIn(0xD0B7, f.trace)
        self.assertEqual(f.memory.mem[0x6E] & 0x80, 0x80)
        self.assertEqual(f.cpu.s.sp, entry_sp)
        events = [(pc, address, value, width) for pc, address, value, width in f.memory.events
                  if address in (0x01AE, 0x01AF, 0x3FD8)]
        self.assertEqual(events, [(0xCE0C, 0x3FD8, 0xF000, 16), (0xD022, 0x01AE, 0, 8),
                                  (0xD03A, 0x01AE, 0x5A, 8), (0xD2AE, 0x01AF, 0x5A, 8),
                                  (0xCE0C, 0x3FD8, 0xF05A, 16), (0xD2AE, 0x01AF, 0x5A, 8)])
        self.assertEqual(len([pc for pc, address, _, _ in f.memory.events
                              if pc == 0xD14A and address == 0x01B2]), 1)

    def test_odd_publisher_prioritizes_inhibit_running_and_stopped_force(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0x02] = 9
        f.memory.mem[0x01AF] = 0x73
        for inhibit, running, force, expected in [
            (0x10, 0x80, 0x80, 0xF000),
            (0x10, 0, 0x80, 0xF000),
            (0, 0x80, 0x80, 0xF073),
            (0, 0, 0x80, 0xF0FF),
            (0, 0, 0, 0xF000),
        ]:
            with self.subTest(inhibit=inhibit, running=running, force=force):
                f.memory.mem[0x51] = inhibit
                f.memory.mem[0x4F] = running
                f.memory.mem[0x71] = force
                cursor = len(f.memory.events)
                f.run(0x7A1C, 0x7A1F)
                self.assertEqual([event for event in f.memory.events[cursor:] if event[1] == 0x3FD8],
                                 [(0xCE0C, 0x3FD8, expected, 16)])
                self.assertEqual(f.memory.mem[0x01AF], 0x73)

    def test_response_test_clears_pi_even_in_direct_mode(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0x02] = 10
        f.memory.mem[0x400D] = 0
        f.memory.mem[0x70] = 0x04
        f.memory.mem[0x01AE] = 0x5A
        f.memory.mem[0x01AF] = 0x73
        f.memory.mem[0x4F] = 0x80
        f.memory.mem[0x01BA] = 0xA5
        f.memory.mem[0x01BB] = 0x5A
        for address in (0x01BC, 0x01BE):
            f.word(address, 0x1234)
        f.run(0x7A02, 0x7A05)
        self.assertEqual(f.readword(0x01BA), 0x005A)
        self.assertEqual(tuple(f.readword(a) for a in (0x01BC, 0x01BE)), (0, 0))
        self.assertEqual(f.memory.mem[0x01AE:0x01B0], bytes([0x5A, 0]))
        f.memory.mem[0x02] = 11
        f.run(0x7A1C, 0x7A1F)
        self.assertEqual(f.readword(0x3FD8), 0xF000)


if __name__ == '__main__':
    unittest.main()
