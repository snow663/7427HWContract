"""BMHM dispatcher slot words, continuation frames and bounded path coverage."""
from pathlib import Path
import csv
import json
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from build_factory_scheduler import recorded_rom
from factory_scheduler_replay import FixtureMemory, HC11CPU, SchedulerReplay
from verify_factory_ownership import EVIDENCE

SLOT_TARGETS = (
    0x7AA6, 0x7AAD, 0x7AB7, 0x7ABD, 0x7AC7, 0x7B03, 0x7B14, 0x7B1B,
    0x7B2B, 0x7B2F, 0x7B39, 0x7B3D, 0x7B44, 0x7B48, 0x7B52, 0x7B5A,
)


class SchedulerDispatchTests(unittest.TestCase):
    def test_all_phase_bytes_select_the_expected_word_and_return_to_tail(self):
        replay = SchedulerReplay()
        for phase in range(256):
            with self.subTest(phase=phase):
                cpu, mem = replay.cpu, replay.memory
                cpu.s.pc, cpu.s.sp = 0x7A44, 0x03F6
                mem.mem[0x0002] = phase
                replay.run_until(0x7A4F)
                self.assertEqual(cpu.s.x, SLOT_TARGETS[phase & 0x0F])
                self.assertEqual(cpu.s.b, 2 * (phase & 0x0F))

                replay.step()
                self.assertEqual((cpu.s.pc, cpu.s.sp), (SLOT_TARGETS[phase & 0x0F], 0x03F4))
                self.assertEqual(mem.read16(0x03F5), 0x7A51)
                replay.run_until(0x7A51)
                self.assertEqual(cpu.s.sp, 0x03F6)

    def test_native_slot_seven_through_dispatch_and_interrupt_return(self):
        mem = FixtureMemory(recorded_rom(json.loads(EVIDENCE.read_text())))
        # Enter the dispatcher with a real IRQ frame and the optional module absent.
        # Special mode exercises the alternate RPM/watchdog route before slot 7.
        for addr, val in {0x02: 6, 0x1A: 0x20, 0x86: 0x40, 0x400E: 0}.items():
            mem.mem[addr] = val
        cpu = HC11CPU(mem)
        cpu.s.pc, cpu.s.sp, cpu.s.ccr = 0x74D0, 0x03FF, 0xC1
        cpu.s.a, cpu.s.b, cpu.s.x, cpu.s.y = 0x12, 0x34, 0x5678, 0x9ABC
        self.assertTrue(cpu.interrupt(0xFFE4))
        cpu.s.pc = 0x7989  # Start after timer admission, before the busy claim.
        expected_frames = {0x7B1B: (0x03F4, 0x7A51),
                           0xADA9: (0x03F2, 0x7B2A),
                           0x7B2A: (0x03F4, 0x7A51),
                           0x7A51: (0x03F6, 0x74D0)}
        visited = []
        for _ in range(3000):
            pc = cpu.s.pc
            if pc in expected_frames:
                if pc == 0x7A51:
                    self.assertEqual(mem.read8(0x4F) & 4, 4)
                pc_offset = 8 if pc == 0x7A51 else 1
                self.assertEqual((cpu.s.sp, mem.read16(cpu.s.sp + pc_offset)), expected_frames[pc])
                visited.append(pc)
            if pc == 0x74D0:
                break
            cpu.step()
        self.assertEqual(visited, list(expected_frames))
        self.assertEqual((cpu.s.pc, cpu.s.sp, cpu.s.ccr), (0x74D0, 0x03FF, 0xC1))
        self.assertEqual((cpu.s.a, cpu.s.b, cpu.s.x, cpu.s.y), (0x12, 0x34, 0x5678, 0x9ABC))
        self.assertEqual(mem.read8(0x4F) & 4, 0)
        self.assertEqual(mem.read16(0x02D3 + 2 * 7), 819)
        self.assertEqual([v for a, v in mem.writes if a == 0x303A], [0xAA, 0x55])

    def test_phase_lifetime_and_profile_order_with_fixture_writes(self):
        replay = SchedulerReplay()
        replay.memory.mem[0x0086] = 0x40
        replay.memory.write16(0x02D3 + 2 * 9, 819)
        replay.memory.write16(0x300E, 819)
        replay.memory.writes.clear()

        def fixture_writes(machine):
            phase_at_pc = {0x79F5: 2, 0x7A08: 4, 0x7A44: 0x17,
                           0x7A46: 0x18, 0x7A59: 0x29}
            phase = phase_at_pc.get(machine.cpu.s.pc)
            if phase is not None:
                machine.memory.mem[2] = phase

        replay.before_step = fixture_writes
        replay.tick()
        # The fixtures distinguish independent gate reads from one cached phase.
        self.assertEqual([target for pc, target, _, _ in replay.calls if 0x79F5 <= pc < 0x7A44],
                         [0x9167, 0xA466, 0xD14E, 0xD1F6, 0xF5E8, 0xD03E, 0xAE85])
        self.assertEqual(replay.passes[0][1], 0x7B1B)
        self.assertEqual(replay.memory.read16(0x02D3 + 2 * 7), 0)
        self.assertEqual(replay.memory.read16(0x02D3 + 2 * 9), 819)
        # Equality suppresses the write to the freshly selected peak word.
        self.assertFalse(any(0x02D3 <= addr <= 0x02F2 for addr, _ in replay.memory.writes))

    def test_dispatcher_instruction_coverage(self):
        executed = set()
        scenarios = (
            {}, {0x02: 1}, {0x02: 2}, {0x02: 3},
            {0x1A: 0x20}, {0x02: 1, 0x1A: 0x20},
            {0x3B: 0x10, 0x038F: 4, 0x0390: 4, 0x0391: 0x80},
            {0x3B: 0x10, 0x038F: 4}, {0x3B: 0x10},
            {0x51: 8}, {0x02: 0x9F},
            {0x02: 0x9F, 0x4F: 0x80, 0xFD: 0xFF, 0xFE: 0xFF},
            {0x02: 0x9F, 0x4F: 0x80, 0xFD: 0xFE, 0xFE: 0xFF},
            {0x86: 0x40, 0x3A: 0x20},
        )
        for edits in scenarios:
            replay = SchedulerReplay()
            for addr, val in edits.items():
                replay.memory.mem[addr] = val
            replay.tick()
            executed.update(pc for pc in replay.executed if 0x7989 <= pc <= 0x7A84)

        with (ROOT / "maps/structure/factory_global_instructions.csv").open() as stream:
            expected = {int(row["pc"], 16) for row in csv.DictReader(stream)
                        if "7989" <= row["pc"] <= "7A84"}
        self.assertEqual(executed, expected)


if __name__ == "__main__":
    unittest.main()
