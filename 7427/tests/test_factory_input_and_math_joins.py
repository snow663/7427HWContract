"""Factory input lifetimes and shared arithmetic entry witnesses."""
from itertools import product
import json
from pathlib import Path
from random import Random
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_interrupt_contracts import BoundaryReplay
from verify_factory_ownership import EVIDENCE


class InputAndMathJoinTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self):
        return BoundaryReplay(self.rom)

    def test_brake_retains_count_at_publication_and_resamples_input(self):
        f = self.fixture()
        f.memory.mem[0x5D06] = 1
        f.memory.mem[0x009C] = 0xA4
        f.call(0x7D21)
        self.assertEqual((f.memory.mem[0x009C], f.memory.mem[0x00FB]), (0xA4, 1))
        f.call(0x7D21)
        self.assertEqual((f.memory.mem[0x009C], f.memory.mem[0x00FB]), (0xA5, 1))
        f.call(0x7D21)
        self.assertEqual(f.memory.mem[0x00FB], 0)

        f.memory.mem[0x009C] = 0xA4
        f.memory.mem[0x00FB] = 1
        f.cpu._push16(0x7000)
        f.run(0x7D21, 0x7D43)
        f.memory.mem[0x004D] = 2
        f.run(0x7D43, 0x7000)
        self.assertEqual((f.memory.mem[0x009C], f.memory.mem[0x00FB]), (0xA4, 1))

    def test_housekeeping_and_odd_board_toggle_are_separate_operations(self):
        f = self.fixture()
        for option, status, ac, pn in ((0, 0x15, 0x10, 0x20), (0, 0x14, 0, 0x20),
                                       (0x44, 0, 0x10, 0x20), (0x40, 0x10, 0, 0)):
            with self.subTest(option=option, status=status):
                f.memory.mem[0x400F] = option
                f.memory.mem[0x004D] = status
                f.memory.mem[0x0041] = 0x91
                f.memory.mem[0x0052] = 0x20
                f.memory.events.clear()
                f.call(0x9167)
                self.assertEqual(f.memory.mem[0x41], 0x81 | ac | pn)
                self.assertEqual(f.memory.mem[0x52] & 0x20, 0x20 if ac else 0)
                self.assertEqual([v for _, a, v, _ in f.memory.events if a == 0x303A], [0xAA])
        f.memory.mem[0x3066] = 0x35
        f.call(0xF3E4)
        f.call(0xF3E4)
        self.assertEqual([v for _, a, v, _ in f.memory.events if a == 0x3066], [0xB5, 0x35])

    def test_transient_gain_persists_through_zero_count_and_vss_seeds_before_dividing(self):
        f = self.fixture()
        f.memory.mem[0x01C5] = 1
        f.memory.mem[0x0050] = 0x80
        f.memory.mem[0x003E] = 0x20  # Only one selected bit is sufficient.
        for flag in (1, 0):
            f.run(0x7DB6, 0x7DF1)
            self.assertEqual((f.memory.mem[0x01C5], f.memory.mem[0x0047]), (0, flag))

        f.memory.mem[0x080C] = 1
        f.word(0x080D, 0xFFFE)
        f.word(0x0812, 0x1111)
        f.call(0xD4A3)
        self.assertEqual((f.readword(0x080F), f.readword(0x0812)), (0xFFFE, 0x1111))
        f.memory.mem[0x080C] = 1
        f.word(0x080D, 0x0002)
        f.call(0xD4A3)
        self.assertEqual(f.readword(0x0812), 0xFFFF)
        f.memory.mem[0x0811] = 1
        f.call(0xD4A3)
        self.assertEqual(f.readword(0x0812), 0)
        f.word(0x0812, 0x3456)
        f.word(0x0284, 0x3456)
        f.call(0xD4DA)
        self.assertEqual(f.readword(0x0284), 0x3456)

    def test_scaled_lookup_entries_reuse_the_same_frame_and_rounding(self):
        f = self.fixture()
        knots = bytes((210, 90, 155, 22, 240, 8))
        edges = set()
        for entry, scale, coordinate in product((0xF4A4, 0xF4B6), (0, 1, 4, 5), range(256)):
            head = bytes((7, 190, scale)) if entry == 0xF4A4 else bytes((scale,))
            f.memory.mem[0x0210:0x0210 + len(head) + len(knots)] = head + knots
            f.cpu.s.a, f.cpu.s.b, f.cpu.s.x = coordinate, 0xA5, 0x0210
            f.trace.clear()
            f.call(entry)
            adjusted = min(max(coordinate - 7, 0), 190) if entry == 0xF4A4 else coordinate
            index, fraction = divmod(adjusted * scale, 256)
            first, second = knots[index:index+2]
            move = (abs(second - first) * fraction + 128) // 256
            value = first - move if first > second else first + move
            self.assertEqual((f.cpu.s.a, f.cpu.s.b, f.cpu.s.x, f.cpu.s.sp),
                             (value, 0xA5, 0x0210, 0x03F4))
            edges.update(f.trace)
        self.assertEqual(len({pc for pc in edges if 0xF4A4 <= pc <= 0xF4BB}), 16)

    def test_multiply_returns_full_integer_product_in_d_and_x(self):
        f = self.fixture()
        rng = Random(0xF5A2)
        edges = (0, 1, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000, 0xFF00, 0xFFFF)
        cases = list(product(edges, repeat=2))
        cases.extend((rng.randrange(65536), rng.randrange(65536)) for _ in range(2048))
        for left, right in cases:
            f.cpu.s.a, f.cpu.s.b = divmod(left, 256)
            f.cpu.s.x = right
            f.trace.clear()
            f.call(0xF5A2)
            self.assertEqual((f.cpu.s.a << 8 | f.cpu.s.b, f.cpu.s.x, f.cpu.s.sp),
                             ((left * right) >> 16, (left * right) & 0xFFFF, 0x03F4))
        self.assertEqual(len(f.trace), 30)


if __name__ == "__main__":
    unittest.main()
