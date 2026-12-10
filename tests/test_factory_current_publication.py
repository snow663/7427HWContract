"""Factory current-control stack operand and board-command publication witnesses."""
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_stack_and_shared_state import Replay
from verify_factory_ownership import EVIDENCE

TOC3 = 0xFFE4


class CurrentPublicationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        f = Replay(self.rom)
        f.memory.mem[0x004F] = 4
        f.memory.mem[0x004C] = 0x20
        f.memory.mem[0x014D] = 20
        f.memory.mem[0x00A7] = 128
        f.memory.mem[0x00B5] = 40
        f.word(0x0150, 0x0400)
        f.call(0xB2ED)
        self.assertEqual(tuple(f.memory.mem[0x0153:0x0155]), (64, 35))
        return f

    @staticmethod
    def issued(f):
        return [(pc, value, size) for pc, address, value, size in f.memory.events
                if address == 0x3068]

    def test_tsx_selects_weighted_prior_error_above_caller_return_words(self):
        f = self.fixture()
        f.memory.mem[0x014F] = 0xEC  # -20
        f.cpu._push16(0x7000)
        entry_sp = f.cpu.s.sp
        f.run(0x7B9B, 0x7C63)
        x = f.cpu.s.x
        self.assertEqual(x, f.cpu.s.sp + 1)
        self.assertEqual(f.readword(x), 0xFD44)  # -20 * 35
        self.assertEqual((f.readword(x + 2), f.readword(x + 4)), (0x7B9E, 0x7000))
        f.run(0x7C63, 0x7B9E)
        self.assertEqual(f.cpu.s.sp, entry_sp)
        self.assertIn((0x7C63, x, 0xFD44), f.memory.reads)
        self.assertEqual(f.readword(0x0150), 1519)
        self.assertEqual(f.memory.mem[0x014C], 109)
        f.run(0x7B9E, 0x7000)
        self.assertEqual(f.cpu.s.sp, entry_sp + 2)
        self.assertEqual(self.issued(f), [(0x7BA3, 0x066D, 16)])

    def test_observation_threshold_equalities_and_disabled_output(self):
        for battery, inhibit, fault in ((59, 1, 0), (60, 0, 0x80)):
            with self.subTest(trip_battery=battery):
                f = self.fixture()
                f.word(0x0150, 0x0E00)
                f.memory.mem[0x014D] = 0
                f.memory.mem[0x00B5] = 0
                f.memory.mem[0x00A7] = battery
                f.memory.mem[0x00FC] = 0x50
                f.call(0x7B9B)
                self.assertEqual((f.memory.mem[0x0086], f.memory.mem[0x008E]), (inhibit, fault))
                self.assertEqual(f.memory.mem[0x00FC], 0)
                self.assertEqual(self.issued(f), [(0x7BA3, 0x06FF, 16)])
        for battery, inhibit, count in ((70, 1, 0x50), (71, 0, 0)):
            with self.subTest(recovery_battery=battery):
                f = self.fixture()
                f.memory.mem[0x004C] = 0
                f.memory.mem[0x0086] = 1
                f.memory.mem[0x00B5] = 0
                f.memory.mem[0x00A7] = battery
                f.memory.mem[0x00FC] = 0x50
                f.memory.mem[0x014C] = 0xAA
                f.memory.mem[0x014F] = 0x80
                f.call(0x7B9B)
                self.assertEqual((f.memory.mem[0x0086], f.memory.mem[0x00FC]), (inhibit, count))
                self.assertEqual((f.readword(0x0150), f.memory.mem[0x014C], f.memory.mem[0x014F]),
                                 (0, 0, 0))
                self.assertEqual(self.issued(f), [(0x7BA3, 0x0600, 16)])

    def test_nested_tick_on_both_sides_of_the_command_reload(self):
        for boundary, second_word in ((0x7B9E, 0x066A), (0x7BA1, 0x0660)):
            with self.subTest(boundary=f"{boundary:04X}"):
                f = self.fixture()
                injected = False

                def inject(machine):
                    nonlocal injected
                    if machine.cpu.s.pc != boundary or injected:
                        return
                    injected = True
                    self.assertEqual(machine.memory.mem[0x014C], 96)
                    before = machine.state()
                    machine.irq(TOC3)
                    self.assertEqual(machine.state(), before)
                    self.assertEqual(machine.memory.mem[0x014C], 106)

                f.irq(TOC3, inject)
                self.assertTrue(injected)
                self.assertEqual(f.readword(0x0150), 1489)
                self.assertEqual(f.memory.mem[0x014C], 106)
                self.assertEqual(self.issued(f), [(0x7BA3, 0x066A, 16),
                                                 (0x7BA3, second_word, 16)])
                self.assertEqual(f.memory.mem[0x003A] & 0x28, 0x20)


if __name__ == "__main__":
    unittest.main()
