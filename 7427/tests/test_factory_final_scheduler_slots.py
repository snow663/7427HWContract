"""Native BMHM adaptive bank and remaining scheduler slot replays."""
import json
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom
from factory_rom_decode import decode


ADAPTIVE_START = 0x02F8
ADAPTIVE_END = 0x032B
CHECKSUM = ADAPTIVE_END


class FinalSchedulerSlotTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def dispatch(self, f, phase, slot):
        f.memory.mem[2] = phase
        entry_sp = f.cpu.s.sp
        f.run(0x7A44, slot)
        self.assertEqual((f.cpu.s.sp, f.readword(f.cpu.s.sp + 1)),
                         (entry_sp - 2, 0x7A51))
        return entry_sp

    def call_frame(self, f, caller, entry, resume, outer_sp):
        f.run(caller, entry)
        self.assertEqual((f.cpu.s.sp, f.readword(f.cpu.s.sp + 1)),
                         (outer_sp - 4, resume))

    def adaptive_starts(self):
        pc = 0xB99F
        while pc < 0xBA32:
            yield pc
            pc = decode(self.rom.read, pc).next_pc

    def test_slot_four_reset_restore_priority_and_every_checksum_write(self):
        old = bytes((37 * index + 9) & 255 for index in range(51))
        source = bytes((17 * index + 3) & 255 for index in range(51))
        restored = source[34:] + source[:34]  # Source pointer order 2, 0, 1.
        neutral = bytes([0x80]) * 51
        seen = set()

        for phase, requests in ((4, 0xC0), (20, 0), (20, 0x40), (20, 0x80), (20, 0xC0)):
            with self.subTest(phase=phase, requests=requests):
                f = BoundaryReplay(self.rom)
                f.memory.mem[ADAPTIVE_START:ADAPTIVE_END] = old
                f.memory.mem[0x6A81:0x6AB4] = source
                for index, start in enumerate((0x6AA3, 0x6A81, 0x6A92)):
                    f.word(0xBA32 + 2 * index, start)
                f.memory.mem[0x011A] = requests | 0x13
                f.memory.mem[CHECKSUM] = 0xFF
                outer_sp = self.dispatch(f, phase, 0x7AC7)
                scheduled = phase & 0x10
                passes = []
                if scheduled and requests & 0x40:
                    passes.append((0xBA20, 0xBA22, neutral))
                if scheduled and requests & 0x80:
                    passes.append((0xB9D9, 0xB9DC, restored))

                if scheduled:
                    f.run(0x7AC7, 0x7ACE)
                    self.call_frame(f, 0x7ACE, 0xB9EE, 0x7AD1, outer_sp)
                    self.check_adaptive_return(f, 0x7AD1)
                    self.call_frame(f, 0x7AD1, 0xB99F, 0x7AD4, outer_sp)
                    self.check_adaptive_return(f, 0x7AD4)
                    f.run(0x7AD4, 0x7A51)
                    self.assertEqual([pc for pc in f.trace if pc in (0xB9EE, 0xB99F)],
                                     [0xB9EE, 0xB99F])
                else:
                    f.run(0x7AC7, 0x7A51)
                    self.assertFalse({0xB9EE, 0xB99F}.intersection(f.trace))

                checksum = 0xFF
                previous = old
                expected = []
                for cell_pc, checksum_pc, values in passes:
                    for i, (before, value) in enumerate(zip(previous, values)):
                        checksum = (checksum + before - value) & 255
                        expected.extend([(cell_pc, ADAPTIVE_START + i, value, 8),
                                         (checksum_pc, CHECKSUM, checksum, 8)])
                    previous = values
                self.assertEqual([event for event in f.memory.events
                                  if ADAPTIVE_START <= event[1] <= CHECKSUM], expected)
                self.assertEqual(f.memory.mem[ADAPTIVE_START:ADAPTIVE_END], previous)
                self.assertEqual(f.memory.mem[CHECKSUM], checksum)
                self.assertEqual(f.memory.mem[0x011A], 0x13 if scheduled else requests | 0x13)
                self.assertEqual(f.cpu.s.sp, outer_sp)
                seen.update(f.trace)
        self.assertTrue(set(self.adaptive_starts()).issubset(seen))

    def check_adaptive_return(self, f, resume):
        for _ in range(2000):
            pc = f.cpu.s.pc
            if pc == resume:
                return
            if pc in (0xBA20, 0xBA22, 0xB9D9, 0xB9DC):
                self.assertTrue(f.cpu.s.ccr & 0x10)
            if pc in (0xBA18, 0xB9D0):
                self.assertFalse(f.cpu.s.ccr & 0x10)
            if pc in (0xBA26, 0xB9E0):
                self.assertFalse(f.cpu.s.ccr & 0x10)
                self.assertEqual(f.cpu.irq_inhibit_instructions, 1)
            f.step()
        self.fail(f'Adaptive routine did not return to ${resume:04X}')

    def test_slot_zero_battery_then_literal_rts_returns_to_scheduler(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0x3034] = 0x78
        outer_sp = self.dispatch(f, 0, 0x7AA6)
        self.call_frame(f, 0x7AA6, 0xC56F, 0x7AA9, outer_sp)
        f.run(0xC56F, 0x7AA9)
        self.assertEqual(f.memory.mem[0x55], 0x78)
        self.call_frame(f, 0x7AA9, 0xCF15, 0x7AAC, outer_sp)
        f.run(0xCF15, 0x7A51)
        self.assertEqual(f.trace[-2:], [0xCF15, 0x7AAC])
        self.assertEqual(f.cpu.s.sp, outer_sp)
        self.assertEqual([(pc, a, v) for pc, a, v, _ in f.memory.events if a == 0x55],
                         [(0xC580, 0x55, 0x78)])

    def test_slot_two_auxiliary_mux_and_mask_through_the_return(self):
        for initial_mask in (0, 0x10):
            with self.subTest(initial_mask=initial_mask):
                f = BoundaryReplay(self.rom)
                f.cpu.s.ccr |= initial_mask
                f.memory.mem[0x3032:0x3035] = bytes([0x34, 0x56, 0x78])
                outer_sp = self.dispatch(f, 2, 0x7AB7)
                f.run(0x7AB7, 0x7AB8)
                self.call_frame(f, 0x7AB8, 0xF20D, 0x7ABB, outer_sp)
                for _ in range(2000):
                    if f.cpu.s.pc == 0x7ABB:
                        break
                    self.assertTrue(f.cpu.s.ccr & 0x10)
                    f.step()
                else:
                    self.fail('Auxiliary acquisition did not return')
                f.step()  # CLI
                self.assertEqual((f.cpu.s.pc, f.cpu.s.ccr & 0x10,
                                  f.cpu.irq_inhibit_instructions), (0x7ABC, 0, 1))
                f.step()  # Slot RTS
                self.assertEqual((f.cpu.s.pc, f.cpu.s.sp, f.cpu.irq_inhibit_instructions),
                                 (0x7A51, outer_sp, 0))
                self.assertIn(0xF25E, f.trace)
                self.assertEqual([v for pc, a, v, _ in f.memory.events if pc == 0xF27D],
                                 [0x38, 0x30, 0x08])
                self.assertEqual([(a, v) for _, a, v, _ in f.memory.events
                                  if a in (0x082D, 0x01A1, 0x082F, 0x00A5, 0x00A7)],
                                 [(0x082D, 0x78), (0x01A1, 0x78), (0x082F, 0x34),
                                  (0x00A5, 0x56), (0x00A7, 0x78)])

    def test_slot_e_only_sets_the_late_refresh_latch(self):
        f = BoundaryReplay(self.rom)
        f.memory.mem[4] = 0xA1
        for phase, request, expected, steps in (
            (14, 0, 0xA1, [0x7B52, 0x7B59]),
            (30, 4, 0xA5, [0x7B52, 0x7B56, 0x7B59]),
            (46, 0, 0xA5, [0x7B52, 0x7B59]),
        ):
            f.memory.mem[0x51] = request
            outer_sp = self.dispatch(f, phase, 0x7B52)
            f.trace.clear()
            f.run(0x7B52, 0x7A51)
            self.assertEqual(f.trace, steps)
            self.assertEqual((f.cpu.s.sp, f.memory.mem[4], f.memory.mem[0x51]),
                             (outer_sp, expected, request))
        self.assertEqual([ev for ev in f.memory.events if ev[1] == 4], [(0x7B56, 4, 0xA5, 8)])


if __name__ == '__main__':
    unittest.main()
