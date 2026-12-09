"""Replay the five native slot 7 callees and the lamp's two return frames."""
from pathlib import Path
import json
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from build_factory_scheduler import recorded_rom
from factory_scheduler_replay import FixtureMemory, HC11CPU
from verify_factory_ownership import EVIDENCE


class Slot7Lamp(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def run_slot(self, edits):
        mem = FixtureMemory(self.rom)
        # Flat RAM, absent optional module and a stopped engine. The counter
        # wrapped from FFFE to 0002 between samples. Seed unrelated lamp bits.
        edits = {0x1800: 0, 0x1801: 0, 0x4F: 0, 0x53: 0xA5,
                 0x847: 0xFF, 0x848: 0xFE, 0x849: 0xBE, 0x84A: 0xEF,
                 0x3FE0: 0, 0x3FE1: 2, 0x846: 9, 0x845: 3,
                 0x5123: 5, 0x5124: 7, **edits}
        for address, value in edits.items():
            mem.mem[address] = value
        cpu = HC11CPU(mem)
        cpu.s.sp = 0x03FD
        mem.mem[0x03FE:0x0400] = bytes.fromhex("7000")
        cpu.s.pc = 0x7B1B
        entries = []
        returns = []
        callees = (0xC514, 0xF5DC, 0x9E99, 0xCA6B, 0xACA7)
        for _ in range(3000):
            pc = cpu.s.pc
            if pc in callees:
                entries.append(pc)
            if pc in (0xADA9, 0x7B2A):
                returns.append(pc)
            if pc == 0xADA9:
                self.assertEqual((cpu.s.sp, mem.read16(cpu.s.sp+1)), (0x03FB, 0x7B2A))
            if pc == 0x7B2A:
                self.assertEqual((cpu.s.sp, mem.read16(cpu.s.sp+1)), (0x03FD, 0x7000))
            cpu.step()
            if cpu.s.pc == 0x7000:
                break
        self.assertEqual(tuple(entries), callees)
        self.assertEqual(returns, [0xADA9, 0x7B2A])
        self.assertEqual((cpu.s.pc, cpu.s.sp), (0x7000, 0x03FF))
        return mem

    def test_gates_and_counter_history(self):
        for name, edits, baseline, delta, hold, lamp in (
            ("disabled retains on", {0x400E: 0}, 0xFFFE, 0xBEEF, 9, 0xA5),
            ("stopped diagnostic wins over service off",
             {0x400E: 4, 0x50: 16, 0x3B: 16, 0x38F: 1, 0x390: 0, 0x53: 0xA1},
             0xFFFE, 0xBEEF, 9, 0xA5),
            ("service off retains counter", {0x400E: 4, 0x3B: 16, 0x38F: 1, 0x390: 0},
             0xFFFE, 0xBEEF, 9, 0xA1),
            ("coolant equality takes high-gear reload after sampling",
             {0x400E: 4, 0x06: 128, 0x511F: 128}, 2, 4, 7, 0xA1),
        ):
            with self.subTest(route=name):
                mem = self.run_slot(edits)
                self.assertEqual((mem.read16(0x847), mem.read16(0x849),
                                  mem.read8(0x846), mem.read8(0x53)),
                                 (baseline, delta, hold, lamp))


if __name__ == "__main__":
    unittest.main()
