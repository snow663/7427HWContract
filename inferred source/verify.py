#!/usr/bin/env python3
"""Compare the recovered C's transactions with the reviewed factory ROM."""
import ctypes as ct
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "tests"))
from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom

READ_BYTE = ct.CFUNCTYPE(ct.c_uint8, ct.c_uint16)
READ_WORD = ct.CFUNCTYPE(ct.c_uint16, ct.c_uint16)
WRITE_BYTE = ct.CFUNCTYPE(None, ct.c_uint16, ct.c_uint8)
WRITE_WORD = ct.CFUNCTYPE(None, ct.c_uint16, ct.c_uint16)
ADDRESS = ct.CFUNCTYPE(None, ct.c_uint16)
MASK = ct.CFUNCTYPE(None, ct.c_bool)


class Machine(ct.Structure):
    _fields_ = [
        ("read_byte", READ_BYTE), ("read_word", READ_WORD),
        ("write_byte", WRITE_BYTE), ("write_word", WRITE_WORD),
        ("set_stack_pointer", ADDRESS), ("mask_interrupts", MASK),
        ("call_resident", ADDRESS),
    ]


def adapter(replay, call, masks):
    memory = replay.memory
    return Machine(
        READ_BYTE(memory.read8), READ_WORD(memory.read16),
        WRITE_BYTE(memory.write8), WRITE_WORD(memory.write16),
        ADDRESS(lambda address: setattr(replay.cpu.s, "sp", address)),
        MASK(masks.append), ADDRESS(call),
    )


class InferredSourceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))
        temporary = TemporaryDirectory()
        cls.addClassCleanup(temporary.cleanup)
        library = Path(temporary.name) / "inferred.so"
        subprocess.run(
            ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
             "-fPIC", "-shared", HERE / "startup.c", HERE / "scheduler.c", "-o", library],
            check=True,
        )
        cls.recovered = ct.CDLL(str(library))
        for routine in ("bmhm_external_reset", "bmhm_arm_first_tick", "bmhm_dispatch_slot"):
            getattr(cls.recovered, routine).argtypes = (ct.POINTER(Machine),)
        cls.recovered.bmhm_external_reset.restype = None
        cls.recovered.bmhm_arm_first_tick.restype = None
        cls.recovered.bmhm_dispatch_slot.restype = ct.c_int

    def compare_bus(self, native, recovered):
        # The reference CPU's native JSR stack traffic is outside the C model.
        def writes(replay):
            return [(address, value, width)
                    for _, address, value, width in replay.memory.events
                    if not 0x03F0 <= address <= 0x03FF]

        self.assertEqual(writes(recovered), writes(native))
        self.assertEqual([read[1:] for read in recovered.memory.reads],
                         [read[1:] for read in native.memory.reads])

    def test_reset_and_output_setup_for_both_board_calibrations(self):
        for calibration in (0, 1):
            with self.subTest(calibration=calibration):
                native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
                for replay in (native, recovered):
                    replay.memory.mem[0x400B] = calibration
                    replay.memory.mem[0x3038] = 0xFF
                    replay.memory.mem[0] = 0x45

                native_calls, recovered_calls = [], []

                def delay(replay, calls, address):
                    calls.append(address)
                    # Change the latch at each delay to verify the one read
                    # occurs between the two calls and its value is retained.
                    replay.memory.mem[0x3FFC:0x3FFE] = (
                        b"\x12\x34" if len(calls) == 1 else b"\x56\x78"
                    )

                native.cpu.s.pc = 0xFC29
                for _ in range(500):
                    pc = native.cpu.s.pc
                    if pc == 0x7164:
                        break
                    if pc == 0xF3ED:
                        delay(native, native_calls, pc)
                    native.step()
                self.assertEqual(native.cpu.s.pc, 0x7164)
                machine = adapter(recovered, lambda address: delay(recovered, recovered_calls, address), [])
                self.recovered.bmhm_external_reset(ct.byref(machine))
                self.assertEqual(recovered.cpu.s.sp, native.cpu.s.sp)
                self.assertEqual(recovered_calls, native_calls)
                self.compare_bus(native, recovered)

    def test_first_tick_wrap_and_write_order(self):
        for counter in (0, 0x1234, 0xFFF9, 0xFFFF):
            with self.subTest(counter=counter):
                native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
                for replay in (native, recovered):
                    replay.word(0x300E, counter)
                native.run(0x7459, 0x746C)
                machine = adapter(recovered, lambda address: None, [])
                self.recovered.bmhm_arm_first_tick(ct.byref(machine))
                self.compare_bus(native, recovered)

    def check_dispatch(self, phase, *, updated_phase=None, pending=False, peak=0):
        native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
        new_phase = phase if updated_phase is None else updated_phase
        for replay in (native, recovered):
            replay.memory.mem[2] = phase
            replay.memory.mem[0x4F] = 0x84
            replay.memory.mem[0x86] = 0x40 if updated_phase is not None else 0
            replay.memory.mem[0x3A] = 0x21 if pending else 0x01
            replay.word(0x300E, 0x0006)
            replay.word(0x301A, 0xFFF0)
            replay.word(0x02D3 + 2 * (new_phase & 15), peak)

        native.run(0x7A44, 0x7A4F)
        native.step()
        target = native.cpu.s.pc
        self.assertEqual(native.readword(native.cpu.s.sp + 1), 0x7A51)
        native.memory.mem[2] = new_phase
        native.cpu.s.pc = 0x7AA5  # Use the recorded standalone RTS in place of the slot body.
        native.run(0x7AA5, 0x7A51)
        for _ in range(40):
            if native.cpu.s.pc in (0x7A84, 0x7989):
                break
            native.step()
        self.assertEqual(native.cpu.s.pc, 0x7989 if pending else 0x7A84)

        called, masks = [], []

        def use_slot(address):
            called.append(address)
            recovered.memory.mem[2] = new_phase

        machine = adapter(recovered, use_slot, masks)
        self.assertEqual(self.recovered.bmhm_dispatch_slot(ct.byref(machine)), int(pending))
        self.assertEqual(called, [target])
        self.assertEqual(masks, [True, False] if pending else [True])
        self.assertEqual(bool(native.cpu.s.ccr & 0x10), masks[-1])
        self.compare_bus(native, recovered)

    def test_every_raw_phase_selects_the_factory_slot(self):
        for phase in range(256):
            with self.subTest(phase=phase):
                self.check_dispatch(phase)

    def test_profile_uses_new_phase_and_pending_pass_state(self):
        for pending, peak in ((False, 0), (False, 0x349), (False, 0xFFFF), (True, 0)):
            with self.subTest(pending=pending, peak=peak):
                self.check_dispatch(0x1F, updated_phase=0x23, pending=pending, peak=peak)


if __name__ == "__main__":
    unittest.main()
