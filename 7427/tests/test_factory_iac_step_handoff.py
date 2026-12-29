"""Native IAC count/shadow steps joined to TOC3 ADC and current publication."""
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from build_factory_scheduler import recorded_rom
from test_factory_interrupt_contracts import BoundaryReplay
from verify_factory_ownership import EVIDENCE

TOC3 = 0xFFE4


class IacStepHandoffTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def fixture(self, edits):
        f = BoundaryReplay(self.rom)
        f.memory.mem[0x004F] = 4  # Run the complete tick service and busy RTI.
        for address, value in edits.items():
            f.memory.mem[address] = value
        return f

    def test_voltage_gates_and_direction_reversal(self):
        minimum = self.rom.read(0x4EB6, 1)[0]
        scenarios = (
            ("low-limit equality preserves old enable", minimum, 0, 0x11, 5, 7, 0x11, 5, 4),
            ("ignition-off bypasses the low limit", minimum, 0x10, 0x11, 5, 7, 0x10, 5, 0),
            ("high limit wins even with ignition off", 0xAA, 0x10, 0x11, 5, 7, 1, 5, 4),
            ("high-limit equality admits a step", 0xA9, 0, 0x10, 5, 7, 0x14, 6, 0),
            ("equal count clears direction", 128, 0, 0x11, 5, 5, 0x10, 5, 0),
            ("decreasing direction steps with aligned ring", 128, 0, 0x11, 7, 5, 0x19, 6, 0),
        )
        for label, battery, ignition, old_mode, position, target, mode, count, protection in scenarios:
            with self.subTest(label=label):
                f = self.fixture({0xA7: battery, 0x44: ignition, 0x0A: old_mode,
                                  7: position, 8: target, 0x4C: 0xE3, 0x3E: 0xA5})
                f.call(0x91A3)
                self.assertEqual(tuple(f.memory.mem[a] for a in (7, 0x0A, 0x4C, 0x3E)),
                                 (count, mode, 0xE3 | (mode & 0x1C), 0xA1 | protection))

    def test_reset_holds_only_phase_low_bits_both_set(self):
        for phase in (0, 1, 2, 3):
            with self.subTest(phase=phase):
                f = self.fixture({0xA7: 128, 7: 5, 8: 7, 9: 1, 2: phase})
                f.call(0x91A3)
                self.assertEqual((f.memory.mem[7], f.memory.mem[0x0A]),
                                 (5, 0x10) if phase == 3 else (6, 0x14))

    def test_native_return_and_iac_adc_current_order(self):
        f = self.fixture({0xA7: 128, 7: 5, 8: 7, 0x0A: 0x10, 0x4C: 0xA3,
                          0x3031: 8, 0x3032: 12, 0x3033: 16, 0x3034: 20})
        start_sp = f.cpu.s.sp
        observed = []

        def probe(machine):
            pc = machine.cpu.s.pc
            if pc == 0x920D:
                self.assertEqual(machine.readword(machine.cpu.s.sp + 1), 0x7B70)
                self.assertFalse(machine.cpu.interrupt(TOC3))
                observed.append(pc)
            if pc in (0x7B70, 0x7B9B, 0x7C13):
                if pc == 0x7B70:
                    self.assertEqual(machine.cpu.s.sp, start_sp - 11)
                    self.assertEqual(machine.cpu.irq_inhibit_instructions, 0)
                    self.assertEqual(machine.cpu.s.ccr & 0x10, 0)
                observed.append(pc)

        f.irq(TOC3, probe)
        self.assertEqual(observed, [0x920D, 0x7B70, 0x7B9B, 0x7C13])
        effects = [(pc, address, value, width) for pc, address, value, width in f.memory.events
                   if pc in (0x91E6, 0x9200, 0x920A, 0x7B73, 0x7B94, 0x7BA3)]
        self.assertEqual(effects, [
            (0x91E6, 7, 6, 8), (0x9200, 0x0A, 0x14, 8), (0x920A, 0x4C, 0xB7, 8),
            (0x7B73, 0x3030, 7, 8), (0x7B94, 0x014E, 14, 8), (0x7BA3, 0x3068, 0x0600, 16),
        ])
        self.assertFalse(any(a == 0x3062 for _, a, _, _ in f.memory.events))

    def test_nested_tick_before_sei_can_leave_older_phase_in_shadow(self):
        for boundary, shadows in ((0x9202, [0xBF, 0xB7]), (0x7B70, [0xB7, 0xBF])):
            with self.subTest(boundary=f"{boundary:04X}"):
                f = self.fixture({0xA7: 128, 7: 5, 8: 7, 0x0A: 0x10, 0x4C: 0xA3})
                injected = False

                def inject(machine):
                    nonlocal injected
                    if machine.cpu.s.pc != boundary or injected:
                        return
                    injected = True
                    machine.irq(TOC3)
                    self.assertEqual((machine.memory.mem[7], machine.memory.mem[0x0A]),
                                     (7, 0x1C))

                f.irq(TOC3, inject)
                self.assertTrue(injected)
                self.assertEqual((f.memory.mem[7], f.memory.mem[0x0A], f.memory.mem[0x4C]),
                                 (7, 0x1C, shadows[-1]))
                self.assertEqual([v for pc, _, v, _ in f.memory.events if pc == 0x920A],
                                 shadows)
                self.assertEqual(f.trace.count(0x7BA3), 2)


if __name__ == "__main__":
    unittest.main()
