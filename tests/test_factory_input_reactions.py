"""Compare stock input-monitor publications and trace their scheduled calls."""
import ctypes
from itertools import product
import json
import os
from pathlib import Path
import random
import subprocess
import tempfile
import unittest

from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom


ROOT = Path(__file__).resolve().parents[1]
LEGACY = ROOT / "pseudo-source"
ENTRIES = {
    0xB089: "input_b089",
    0xE5CF: "fault_e5cf", 0xE5F1: "fault_e5f1", 0xE60B: "fault_e60b",
    0xE6F5: "fault_e6f5", 0xE7C7: "diag_e7c7", 0xE808: "diag_e808",
    0xE847: "diag_e847", 0xE8C8: "diag_e8c8", 0xEB81: "diag_eb81",
    0xEBC0: "diag_ebc0", 0xECCC: "diag_eccc", 0xEF2B: "diag_ef2b",
}
CAL = {
    0x5B00: 1, 0x5B01: 0xA2, 0x5B06: 0x0D, 0x5B07: 0x20,
    0x5B2B: 1, 0x5B2C: 0xA2, 0x5B2F: 0x18, 0x5B31: 0x24,
    0x5B32: 0x20, 0x5B34: 0, 0x5B35: 0, 0x5B3A: 0,
    0x5B1C: 100, 0x5B1D: 2, 0x5B1E: 4, 0x5B1F: 100, 0x5B20: 2,
    0x5B21: 4, 0x5B3D: 0, 0x5B3E: 10, 0x5B3F: 0, 0x5B40: 1,
    0x5B41: 2, 0x5B42: 4, 0x5B45: 40, 0x5B46: 60, 0x5B47: 40,
    0x5B48: 60, 0x5B51: 2, 0x5B52: 4, 0x5B81: 0, 0x5B82: 10,
    0x5B83: 2, 0x5B84: 0, 0x5B85: 1, 0x5B86: 0, 0x5B87: 5,
    0x5B88: 0, 0x5B89: 7, 0x5B8A: 0, 0x5B8B: 1, 0x5B8C: 4,
    0x5B8D: 2, 0x5B91: 0, 0x5B92: 10, 0x5B93: 0, 0x5B94: 1,
    0x5B95: 2, 0x5B9D: 2, 0x5D0F: 0,
}
BASE = CAL | {
    0x94: 0x0F, 0x95: 0x50, 0xA1: 255, 0xA2: 0, 0xA6: 100, 0xB2: 50,
    0xC3: 5, 0xD2: 5, 0xD4: 5, 0xD6: 10, 0x01AD: 10, 0x01C0: 50,
}
BASE.update(dict.fromkeys((0x0162, 0x0163, 0x0164, 0x0165,
                           0x0174, 0x0175, 0x0177, 0x0179), 1))


def profiles():
    for entry in ENTRIES:
        for freeze, status, phase in product((0, 4), (0, 0xFF), (0, 0x80)):
            yield entry, BASE | {0x3B: freeze, 0x16: status, 0x17: status, 0x1C: status,
                                 0x1D: status, 0x400F: phase}
        for address, value in product(
            (0x17, 0x18, 0x1C, 0x1D, 0x86, 0x94, 0x95, 0x9F, 0xA1, 0xA2,
             0xA6, 0xB2, 0xB8, 0xBE, 0xC3, 0xD2, 0xD4, 0xD6, 0x0100,
             0x01AB, 0x01AD, 0x01C0, 0x0164, 0x0175, 0x5D0F),
            (0, 1, 2, 4, 5, 8, 10, 20, 39, 50, 61, 99, 101, 128, 255),
        ):
            yield entry, BASE | {address: value}
    for entry, latch, live, bit, allowance in (
        (0xE7C7, 0x94, 0x16, 1, 0x1F), (0xE808, 0x94, 0x17, 0x80, 0x20),
        (0xE847, 0x94, 0x17, 0x20, 0x21), (0xE8C8, 0x94, 0x17, 2, 0x22),
        (0xEBC0, 0x95, 0x1C, 4, 0x29), (0xECCC, 0x95, 0x1D, 0x20, 0x29),
    ):
        for observed, fault, count in product((0, 255), (0, bit), (0, 4, 255)):
            yield entry, BASE | {latch: observed, live: fault, allowance: count, 0xD6: 0}
    for timer in (0, 1):
        yield 0xEB81, BASE | {0xB8: 10, 0x1C: 8, 0x0174: timer}
        yield 0xEF2B, BASE | {0xBE: 10, 0x1C: 1, 0x0177: timer}
    yield 0xEBC0, BASE | {0xCD: 20}
    rng = random.Random(0x37B089)
    for _ in range(250):
        yield 0xB089, BASE | {addr: rng.randrange(256) for addr in
                              (0x16, 0x17, 0x1A, 0x1C, 0x1D, 0x86, 0x98, 0x99, 0x9F,
                               0xA2, 0x0100, 0x0101, 0x5B2B, 0x5B34, 0x400F)}


class InputReactionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_normal_scheduler_call_and_reaction_order(self):
        f = BoundaryReplay(self.rom)
        # Freeze suppresses new observations while live faults still route.
        edits = {0x3B: 4, 0x16: 1, 0x17: 0x22, 0x1A: 8, 0x5B2B: 1,
                 0x5B2C: 0x22, 0x5B2F: 8, 0x5B34: 0, 0x5B35: 0,
                 0x98: 0x80, 0x99: 0x40, 0x0086: 0x80}
        for address, value in edits.items():
            f.memory.mem[address] = value
        sp = f.cpu.s.sp
        f.run(0x7A14, 0x7A17)
        chain = (0x7A14, 0xAE85, 0xAE8B, 0xB089, 0xE6F5, 0xE5CF,
                 0xE60B, 0xE5F1, 0xB0E3, 0xAE8E, 0xAE9D, 0xAEA0, 0xAEA3)
        self.assertEqual([pc for pc in f.trace if pc in chain], list(chain))
        self.assertEqual(f.cpu.s.sp, sp)
        self.assertEqual(f.memory.mem[0x98] & 0x87, 0x87)
        self.assertEqual(f.memory.mem[0x99] & 0x48, 0x48)
        self.assertEqual(f.memory.mem[0xA2], 0x88)

    def test_e5f1_fallback_samples_the_high_byte_only(self):
        for word, bit in ((0x0001, 8), (0x0100, 0)):
            with self.subTest(word=word):
                f = BoundaryReplay(self.rom)
                f.word(0x0100, word)
                f.call(0xE5F1)
                self.assertEqual(f.memory.mem[0x99] & 8, bit)

    def test_illegal_request_override_precedes_range_pattern_toggle(self):
        for request, expected in ((0, 0xA1), (0x20, 0xA9)):
            with self.subTest(request=request):
                f = BoundaryReplay(self.rom)
                edits = {0x3B: 4, 0x17: 2, 0x1D: request, 0x9F: 0xA4,
                         0x5B2C: 2, 0x5B32: 0x20, 0x5B35: 0}
                for address, value in edits.items():
                    f.memory.mem[address] = value
                f.call(0xB089)
                self.assertEqual(f.memory.mem[0xA2], 0x88)
                self.assertEqual(f.memory.mem[0x9F], expected)
                self.assertLess(f.trace.index(0xB098), f.trace.index(0xB0BC))

    def test_legacy_c_matches_rom_write_order(self):
        with tempfile.TemporaryDirectory(prefix="input-reactions-") as tmp:
            library = Path(tmp) / "legacy.so"
            sources = [LEGACY / "src/transmission" / f"resident_{name}.c"
                       for name in ENTRIES.values()]
            subprocess.run([os.environ.get("CC", "cc"), "-std=c11", "-shared", "-fPIC",
                            "-I", str(LEGACY / "include"), "-o", str(library),
                            str(ROOT / "tests/static/input_reaction_fixture.c"),
                            *map(str, sources)], check=True)
            native = ctypes.CDLL(str(library))
            native.bind_input_reaction_fixture.argtypes = (
                ctypes.POINTER(ctypes.c_uint8), ctypes.POINTER(ctypes.c_uint32))
            native.bind_input_reaction_fixture.restype = None
            native.input_reaction_write_count.restype = ctypes.c_uint
            f = BoundaryReplay(self.rom)
            template = bytes(f.memory.mem)
            events = (ctypes.c_uint32 * 128)()
            for entry, edits in profiles():
                f.memory.mem[:] = template
                for address, value in edits.items():
                    f.memory.mem[address] = value
                image = (ctypes.c_uint8 * 65536).from_buffer_copy(f.memory.mem)
                f.trace.clear()
                f.memory.events.clear()
                f.memory.reads.clear()
                f.cpu.s.ccr = 0xC0
                f.call(entry)
                native.bind_input_reaction_fixture(image, events)
                run = getattr(native, f"pcm_resident_{ENTRIES[entry]}")
                run.argtypes = (ctypes.c_void_p,)
                self.assertEqual(run(None), 0)
                writes = []
                for pc, address, value, width in f.memory.events:
                    if 0x03C0 <= address <= 0x03FF:
                        continue
                    self.assertEqual(width, 8, hex(pc))
                    writes.append((address << 8) | value)
                expected = list(events[:native.input_reaction_write_count()])
                if writes != expected:
                    self.assertEqual(writes, expected, (hex(entry), edits))


if __name__ == "__main__":
    unittest.main()
