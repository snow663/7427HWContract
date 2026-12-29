"""Replay the two native entries to the shared background-IAC publication tail."""
from pathlib import Path
import json
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from build_factory_scheduler import recorded_rom
from factory_scheduler_replay import FixtureMemory, HC11CPU
from verify_factory_ownership import EVIDENCE


class SnapshotMemory(FixtureMemory):
    """Log data reads independently of their value and of the final write."""
    def __init__(self, rom):
        super().__init__(rom)
        self.reads = []

    def read8(self, address):
        if address < 0x1000:
            self.reads.append(address)
        return super().read8(address)


class Publication(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_stopped_entry_and_running_tail(self):
        for stopped in (False, True):
            for context in range(4):
                for holds in ((0, 0), (1, 255), (255, 1)):
                    with self.subTest(stopped=stopped, context=context, holds=holds):
                        memory = SnapshotMemory(self.rom)
                        cpu = HC11CPU(memory)
                        # Slot 7 return address as it appears after JSR.
                        cpu.s.sp = 0x03FD
                        memory.mem[0x03FE:0x0400] = bytes.fromhex("7B24")
                        memory.mem[0x36] = context
                        memory.mem[0x866:0x868] = bytes(holds)
                        snapshots = (0x029F, 0x02A2, 0x02A9, 0x02AC)
                        for i, address in enumerate(snapshots):
                            memory.mem[address] = 0x70 + i
                        cpu.s.pc = 0x9E99 if stopped else 0xA288
                        for _ in range(24):
                            cpu.step()
                            if cpu.s.pc == 0x7B24:
                                break
                        self.assertEqual((cpu.s.pc, cpu.s.sp), (0x7B24, 0x03FF))
                        expected_reads = [0x4F] if stopped else [0x866, 0x867]
                        expected_reads += [0x36, snapshots[context & 2], 0x36]
                        if context & 1:
                            expected_reads.append(snapshots[context])
                        self.assertEqual(memory.reads, expected_reads + [0x03FE, 0x03FF])
                        expected_writes = [] if stopped else [
                            (0x866 + i, value - 1) for i, value in enumerate(holds) if value
                        ]
                        self.assertEqual(memory.writes, expected_writes + [(0x86A, 0x70 + context)])


if __name__ == "__main__":
    unittest.main()
