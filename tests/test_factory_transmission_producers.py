"""Compare the resident transmission input producers against factory BMHM."""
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
from test_factory_input_reactions import ENTRIES as REACTION_ENTRIES
from factory_integer_replay import IntegerMemory


ROOT = Path(__file__).resolve().parents[1]
LEGACY = ROOT / "pseudo-source"
PRODUCERS = {
    0xAEA4: "input_aea4", 0xB018: "input_b018", 0xC483: "input_c483",
    0xB1F0: "input_b1f0", 0xB23C: "input_b23c", 0xB2C9: "speed_ratio",
    0xB2ED: "temperature_class", 0xAE85: "input_resident",
}
IRQ = 0x40000000
DELAY = 0x20000000
WORD = 0x80000000


def word(address, value):
    return {address: value >> 8, address + 1: value & 255}


class CaptureMemory(IntegerMemory):
    sample = None

    def read8(self, address):
        value = super().read8(address)
        if self.sample and self.sample[:2] == (address, 8):
            self.mem[address] = self.sample[2]
            self.sample = None
        return value

    def read16(self, address):
        value = super().read16(address)
        if self.sample and self.sample[:2] == (address, 16):
            self.mem[address:address + 2] = self.sample[2].to_bytes(2, "big")
            self.sample = None
        return value


class ProducerReplay(BoundaryReplay):
    def __init__(self, rom):
        super().__init__(rom)
        self.memory = self.cpu.mem = CaptureMemory(rom)
        self.publications = []
        self.delay_start = 0

    def step(self):
        pc = self.cpu.s.pc
        if pc in (0xAF74, 0xAFC4):
            self.publications.append(IRQ | 1)
        elif pc in (0xAF8F, 0xAFEC):
            self.publications.append(IRQ)
        elif pc in (0xAFC7, 0xAFCF, 0xAFD7):
            self.delay_start = self.memory.cycle_counter
        elif pc in (0xAFCA, 0xAFD2, 0xAFDA):
            self.publications.append(DELAY | (self.memory.cycle_counter - self.delay_start))
        n = len(self.memory.events)
        super().step()
        for _, address, value, width in self.memory.events[n:]:
            if 0x03C0 <= address <= 0x03FF:
                continue
            self.publications.append(
                (WORD | (address << 16) | value) if width == 16 else (address << 8) | value
            )


def profiles():
    for index, options, old in product(range(8), (0, 0x1E), (0, 0xFF)):
        yield 0xAEA4, {0x4D: 0x81 | (index << 2), 0x5D03: options, 0xA1: old,
                       0x5D2F: 3, 0x3000: 0x40, 0x3D: 0x20, 0x50: 0x10}, None
    for option, timeout, count, gear in product((0, 0x10), (0, 1, 4), (0, 1, 255), (0, 3)):
        count_port = 0x3FC6 if option else 0x3FE0
        capture_port = 0x3FF8 if option else 0x3FC2
        edits = {0x5D02: option, 0xD9: gear, 0xBC: timeout, 0xCB: timeout,
                 0x3027: count, 0xB9: 0, 0xC8: 0}
        edits |= word(count_port, count) | word(capture_port, 4096) | word(0x3010, 4096)
        for sample in (None, (0x3027, 8, (count + 5) & 255), (count_port, 16, count ^ 0x100)):
            yield 0xAEA4, edits, sample
    for sample, manual, old in product(range(256), (0, 0x20), (0, 1, 4, 9)):
        yield 0xB018, {0x5D02: manual, 0xA2: 2, 0x01A1: sample,
                       0x01A4: old, 0x01A5: sample & 3}, None
    for sample, age in product((0, 32, 64, 96, 128, 255), (1, 2)):
        yield 0xB018, {0x01A2: sample, 0x01A1: sample, 0x5D2A: 0,
                       0x5D2B: 32, 0x5D2C: 64, 0x5D2D: 96, 0x5D2E: 128,
                       0x5D29: 2, 0x01A5: age, 0x01A4: (9, 1, 2, 4, 9)[min(sample // 32, 4)]}, None
    for gain, denominator in product((0, 0x6000, 0x9000, 0xFFFF), (0, 0x2000)):
        yield 0xB23C, {0x98: 2, 0xA2: 0x20, 0x9C: 0x20} | word(0xBD, 0x8000) | (
            word(0x5B43, denominator) | word(0x5D1C, gain)), None
    for pattern, hot in product((0, 2, 4, 6), (0, 2, 4, 6)):
        yield 0xC483, {0x9F: pattern, 0x87: hot}, None
    for temp, old in product(range(256), (*range(9), 0x7F, 0x80, 0xFF)):
        yield 0xB2ED, {0xB5: temp, 0x0152: old}, None
    for speed, denominator, gear, tcc in product((0, 1, 3, 4, 4096, 0xFFFF),
                                                 (0, 1, 1024, 0xFFFF), (0, 3), (0, 0x20)):
        yield 0xB2C9, word(0xC2, speed) | word(0xD3, denominator) | word(0x01AC, 4) | {
            0xD9: gear, 0x89: tcc}, None
    rng = random.Random(0x38AE85)
    addresses = (0x4D, 0x5F, 0x60, 0x76, 0x77, 0x86, 0x87, 0x89, 0x98, 0x9B, 0x9F,
                 0xA2, 0xB5, 0xB7, 0xB8, 0xBD, 0xBE, 0xC2, 0xC3, 0xC4, 0xC5,
                 0xCC, 0xCD, 0xD3, 0xD4, 0xD5, 0xD6, 0xD9, 0xEB, 0xEC, 0x0102,
                 0x0164, 0x0175, 0x01A1, 0x01AC, 0x01AD, 0x5D02, 0x5D03)
    for entry, _ in product((0xAEA4, 0xB1F0, 0xB23C, 0xAE85), range(256)):
        yield entry, {a: rng.randrange(256) for a in addresses}, None


class TransmissionProducerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_changed_turbine_count_uses_increment_of_original_sample(self):
        f = ProducerReplay(self.rom)
        f.memory.mem[0x3027] = 7
        f.word(0x3010, 0x1234)
        f.memory.sample = (0x3027, 8, 12)
        f.call(0xAEA4)
        self.assertIn(0xAF83, f.trace)
        self.assertEqual(f.memory.mem[0xC1], 8)
        self.assertEqual(f.readword(0xBF), 0x1234)
        self.assertEqual(f.memory.mem[0x3027], 12)

    def test_unchanged_capture_returns_timeout_then_clears_saved_speed(self):
        f = BoundaryReplay(self.rom)
        record = 0xB9
        f.memory.mem[record + 3] = 2
        f.word(record + 4, 0x1234)
        for returned, saved in ((1, 0x1234), (0, 0)):
            f.cpu.s.y = record
            f.call(0xE58C)
            self.assertEqual((f.cpu.s.a << 8) | f.cpu.s.b, returned)
            self.assertEqual(f.readword(record + 4), saved)

    def test_pattern_age_checks_the_entry_count(self):
        f = BoundaryReplay(self.rom)
        values = {0x01A2: 100, 0x01A1: 100, 0x01A4: 4, 0x01A5: 1, 0x9F: 1,
                  0x5D02: 0, 0x5D2A: 0, 0x5D29: 2, 0x5D2B: 32, 0x5D2C: 64,
                  0x5D2D: 96, 0x5D2E: 128}
        for address, value in values.items():
            f.memory.mem[address] = value
        f.call(0xB018)
        self.assertEqual(f.memory.mem[0x01A5], 2)
        self.assertEqual(f.memory.mem[0x9F], 1)
        f.call(0xB018)
        self.assertEqual(f.memory.mem[0x9F], 4)

    def test_ratio_zero_path_and_temperature_hysteresis(self):
        f = BoundaryReplay(self.rom)
        f.word(0xC2, 3)
        f.word(0xD3, 0x4000)
        f.call(0xB2C9)
        self.assertIn(0xB2E8, f.trace)
        self.assertEqual(f.readword(0xF9), 0xFFFF)
        f.memory.mem[0xB5] = 32
        for old, expected in ((0, 0), (1, 1), (2, 1)):
            f.memory.mem[0x0152] = old
            f.call(0xB2ED)
            self.assertEqual(f.memory.mem[0x0152], expected)
            self.assertEqual(f.memory.mem[0x0153], f.memory.mem[0xB31D + expected])
            self.assertEqual(f.memory.mem[0x0154], f.memory.mem[0xB325 + expected])

    def test_legacy_ordered_publications_match_rom(self):
        with tempfile.TemporaryDirectory(prefix="transmission-producers-") as tmp:
            library = Path(tmp) / "legacy.so"
            names = (*PRODUCERS.values(), *REACTION_ENTRIES.values(),
                     "capture_e58c", "gear_ratio", "lag_f420", "mul_f5a2")
            sources = [LEGACY / "src/transmission" / f"resident_{name}.c"
                       if name != "input_resident" else
                       LEGACY / "src/transmission/transmission_input_resident.c"
                       for name in names]
            subprocess.run([os.environ.get("CC", "cc"), "-std=c11", "-shared", "-fPIC",
                            "-I", str(LEGACY / "include"), "-o", str(library),
                            str(ROOT / "tests/static/input_reaction_fixture.c"),
                            str(LEGACY / "src/math/lag8.c"), *map(str, sources)], check=True)
            legacy = ctypes.CDLL(str(library))
            legacy.bind_input_reaction_fixture.argtypes = (
                ctypes.POINTER(ctypes.c_uint8), ctypes.POINTER(ctypes.c_uint32))
            legacy.bind_input_reaction_fixture.restype = None
            legacy.set_input_reaction_sample.argtypes = (ctypes.c_uint16, ctypes.c_uint, ctypes.c_uint16)
            legacy.set_input_reaction_sample.restype = None
            legacy.input_reaction_write_count.restype = ctypes.c_uint
            run = {}
            for entry, name in PRODUCERS.items():
                symbol = "pcm_transmission_input_resident" if entry == 0xAE85 else f"pcm_resident_{name}"
                run[entry] = getattr(legacy, symbol)
                run[entry].argtypes = (ctypes.c_void_p,)
                run[entry].restype = ctypes.c_int

            f = ProducerReplay(self.rom)
            template = bytes(f.memory.mem)
            events = (ctypes.c_uint32 * 128)()
            for entry, edits, sample in profiles():
                f.memory.mem[:] = template
                for address, value in edits.items():
                    f.memory.mem[address] = value
                image = (ctypes.c_uint8 * 65536).from_buffer_copy(f.memory.mem)
                f.trace.clear()
                f.memory.events.clear()
                f.memory.reads.clear()
                f.publications.clear()
                f.memory.sample = sample
                f.cpu.s.ccr = 0xC0
                sp = f.cpu.s.sp
                if entry == 0xAE85:
                    f.cpu._push16(0x7000)
                    f.run(entry, 0xAE9D)
                    self.assertEqual(f.cpu._pull16(), 0x7000)
                else:
                    f.call(entry)
                self.assertEqual(f.cpu.s.sp, sp)
                legacy.bind_input_reaction_fixture(image, events)
                if sample:
                    legacy.set_input_reaction_sample(*sample)
                self.assertEqual(run[entry](None), 0)
                expected = list(events[:legacy.input_reaction_write_count()])
                if f.publications != expected:
                    self.assertEqual(f.publications, expected, (hex(entry), edits, sample))


if __name__ == "__main__":
    unittest.main()
