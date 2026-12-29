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
sys.path.insert(0, str(HERE.parent / "Semantically structured pseudo-source/tools"))
from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom
from test_reset_ref_history import History

READ_BYTE = ct.CFUNCTYPE(ct.c_uint8, ct.c_uint16)
READ_WORD = ct.CFUNCTYPE(ct.c_uint16, ct.c_uint16)
WRITE_BYTE = ct.CFUNCTYPE(None, ct.c_uint16, ct.c_uint8)
WRITE_WORD = ct.CFUNCTYPE(None, ct.c_uint16, ct.c_uint16)
ADDRESS = ct.CFUNCTYPE(None, ct.c_uint16)
MASK = ct.CFUNCTYPE(None, ct.c_bool)
STACK = ct.CFUNCTYPE(ct.c_uint16)


class Machine(ct.Structure):
    _fields_ = [
        ("read_byte", READ_BYTE), ("read_word", READ_WORD),
        ("write_byte", WRITE_BYTE), ("write_word", WRITE_WORD),
        ("set_stack_pointer", ADDRESS), ("mask_interrupts", MASK),
        ("call_resident", ADDRESS),
        ("stack_pointer", STACK),
    ]


def adapter(replay, call, masks):
    memory = replay.memory
    return Machine(
        READ_BYTE(memory.read8), READ_WORD(memory.read16),
        WRITE_BYTE(memory.write8), WRITE_WORD(memory.write16),
        ADDRESS(lambda address: setattr(replay.cpu.s, "sp", address)),
        MASK(masks.append), ADDRESS(call), STACK(lambda: replay.cpu.s.sp),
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
             "-fPIC", "-shared", HERE / "startup.c", HERE / "scheduler.c",
             HERE / "interrupts.c", "-o", library],
            check=True,
        )
        cls.recovered = ct.CDLL(str(library))
        for routine in ("bmhm_external_reset", "bmhm_arm_first_tick", "bmhm_dispatch_slot"):
            getattr(cls.recovered, routine).argtypes = (ct.POINTER(Machine),)
        cls.recovered.bmhm_external_reset.restype = None
        cls.recovered.bmhm_arm_first_tick.restype = None
        cls.recovered.bmhm_dispatch_slot.restype = ct.c_int
        for routine in ("bmhm_boot_to_wait", "bmhm_recover_retained",
                        "bmhm_admit_toc3", "bmhm_first_reference"):
            function = getattr(cls.recovered, routine)
            function.argtypes = (ct.POINTER(Machine),)
            function.restype = ct.c_uint16
        cls.recovered.bmhm_prepare_foreground_wait.argtypes = (ct.POINTER(Machine),)
        cls.recovered.bmhm_prepare_foreground_wait.restype = None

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

    def test_retained_rom_and_ram_admission(self):
        cases = (
            # CONFIG, calibration ID, corrupt ROM sum, stored RAM sum, ADC, learned bank.
            (0x0b, 0x31, False, 0x00, 0x50, "blank"),
            (0x0b, 0x31, False, 0xff, 0x50, "blank"),
            (0x0b, 0x31, True, 0x00, 0x50, "balanced"),
            (0x0b, 0xaa, True, 0x00, 0x50, "unbalanced"),
            (0x00, 0xaa, True, 0x00, 0x50, "balanced"),
            (0x00, 0x31, False, 0x00, 0x64, "blank"),
        )
        for config, identity, corrupt, checksum, adc, learned in cases:
            with self.subTest(config=config, identity=identity, corrupt=corrupt,
                              checksum=checksum, adc=adc, learned=learned):
                native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
                for replay in (native, recovered):
                    mem = replay.memory.mem
                    mem[0x303F], mem[0x4008], mem[0x0015], mem[0x082F] = config, identity, checksum, adc
                    replay.word(0x4006, sum(mem[0x4008:]) + corrupt)
                    if learned in ("balanced", "unbalanced"):
                        mem[0x02F8] = 1
                    if learned == "balanced":
                        mem[0x032B] = 255
                    mem[0x001F], mem[0x0031], mem[0x001E] = 1, 1, 4
                native.cpu.s.pc = 0x71C3
                for _ in range(200000):
                    if native.cpu.s.pc in (0x7208, 0x7393):
                        if native.cpu.s.pc == 0x7393 or native.cpu.s.a >= 0x64:
                            break
                    native.step()
                machine = adapter(recovered, lambda address: None, [])
                result = self.recovered.bmhm_recover_retained(ct.byref(machine))
                self.assertEqual(native.cpu.s.pc, result or 0x7393)
                self.compare_bus(native, recovered)

    def test_foreground_refresh_wrap_and_stack_mark(self):
        for cursor in (None, 0x03F0, 0x08E0, 0x0900):
            with self.subTest(cursor=cursor):
                native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
                for replay in (native, recovered):
                    replay.memory.mem[0x03DA] = 1
                    replay.word(0x02D1, 0x03EA)
                    if cursor is not None:
                        replay.memory.mem[0x0051] = 4
                        replay.word(0x029B, cursor)
                native.run(0x746C, 0x74D0)
                masks = []
                machine = adapter(recovered, lambda address: None, masks)
                self.recovered.bmhm_prepare_foreground_wait(ct.byref(machine))
                self.assertEqual(masks.count(True), native.trace.count(0x7483))
                self.assertEqual(masks.count(False),
                                 native.trace.count(0x74AA) + native.trace.count(0x74B3))
                self.compare_bus(native, recovered)

    def test_joined_startup_through_wai_with_native_leaf_calls(self):
        callee_returns = {
            0x718A: 0x718D, 0x718D: 0x7190, 0x7190: 0x7193,
            0x73B0: 0x73B3, 0x73BF: 0x73C2, 0x73C2: 0x73C5, 0x73C5: 0x73C8,
            0x73DB: 0x73DE, 0x73EA: 0x73ED, 0x73ED: 0x73F0, 0x7405: 0x7408,
            0x74D9: 0x74DC, 0x74E2: 0x74E5,
        }
        for factory in (False, True):
            with self.subTest(factory=factory):
                native, recovered = (History(self.rom, factory=factory) for _ in range(2))
                for replay in (native, recovered):
                    replay.until(0x7164)
                    replay.memory.events.clear()
                    replay.memory.reads.clear()
                leaves = []
                for _ in range(200000):
                    call_site = native.cpu.s.pc
                    if call_site == 0x74D0:
                        break
                    if call_site in callee_returns:
                        # Leaf register inputs and native stack-frame layout belong to the ROM ABI.
                        leaves.append((call_site, native.state()))
                    native.step()
                self.assertEqual(native.cpu.s.pc, 0x74D0)

                leaf_errors = []
                def leaf(address):
                    try:
                        call_site, state = leaves.pop(0)
                        regs = recovered.cpu.s
                        regs.sp, regs.a, regs.b, regs.x, regs.y, regs.ccr = state
                        regs.pc = call_site
                        recovered.step()
                        self.assertEqual(regs.pc, address)
                        recovered.until(callee_returns[call_site])
                    except Exception as error:
                        leaf_errors.append(error)

                # In this stock boot fixture stack use by native leaves reaches deeper
                # than the translated routines' abstracted internal subroutine frames.
                machine = adapter(recovered, leaf, [])
                self.assertEqual(self.recovered.bmhm_boot_to_wait(ct.byref(machine)), 0x74D0)
                self.assertEqual(leaf_errors, [])
                self.assertEqual(leaves, [])
                self.compare_bus(native, recovered)

    def test_toc3_stack_admission_and_busy_reentry(self):
        cases = (
            (True, False, 0x03F6), (False, False, 0x03F6),
            (False, False, 0x03F7), (False, False, 0x03AE),
            (False, True, 0x03ED), (False, True, 0x03EE),
        )
        for factory, busy, sp in cases:
            with self.subTest(factory=factory, busy=busy, sp=sp):
                native, recovered = BoundaryReplay(self.rom), BoundaryReplay(self.rom)
                for replay in (native, recovered):
                    replay.cpu.s.sp = sp
                    replay.word(0x301A, 0xFFFE)
                    replay.memory.mem[0x0044] = int(factory)
                    replay.memory.mem[0x004F] = 4 * int(busy)
                    replay.memory.mem[0x0002] = 0xFF
                    replay.memory.mem[0x3031:0x3035] = bytes([255, 211, 1, 3])
                    replay.memory.mem[0x014C] = 0x3F

                standins = {0x91A3, 0xF245, 0x7C13}
                native_calls = []
                native.cpu.s.pc = 0x793D
                for _ in range(300):
                    pc = native.cpu.s.pc
                    if pc in (0x7988, 0x7989, 0xFA5B):
                        break
                    if pc in standins:
                        native_calls.append(pc)
                        native.cpu.s.pc = 0x7AA5
                    native.step()
                calls, masks = [], []
                machine = adapter(recovered, calls.append, masks)
                result = self.recovered.bmhm_admit_toc3(ct.byref(machine))
                self.assertEqual(native.cpu.s.pc, result)
                self.assertEqual(calls, native_calls)
                self.assertEqual(masks, [] if factory else [False, True, False])
                self.assertEqual(recovered.cpu.s.sp, native.cpu.s.sp)
                ignored = {0x795A, 0x797A, 0x7B6D, 0x7B97, 0x7B9B}
                native.memory.events = [e for e in native.memory.events if e[0] not in ignored]
                self.compare_bus(native, recovered)

    def test_ref_after_factory_and_normal_wai(self):
        cases = ((True, None), (False, None), (False, "adc"),
                 (False, "run"), (False, "inhibited"), (False, "qualified"))
        for factory, variant in cases:
            with self.subTest(factory=factory, variant=variant):
                native, recovered = (History(self.rom, factory=factory) for _ in range(2))
                for replay in (native, recovered):
                    replay.until(0x74D0)
                    replay.step()
                    mem = replay.memory.mem
                    if variant == "adc":
                        mem[0x0050] |= 1
                    if variant == "run":
                        mem[0x004F] |= 0x10
                    if variant == "inhibited":
                        mem[0x0044] |= 0x10
                    if variant == "qualified":
                        mem[0x02CD] = 255
                    mem[0x3023] |= 1
                    self.assertTrue(replay.cpu.interrupt(0xFFF2))
                    replay.memory.events.clear()
                    replay.memory.reads.clear()
                for _ in range(300):
                    if native.cpu.s.pc in (0xFC19, 0x77C6, 0x7650, 0x755F):
                        break
                    native.step()
                machine = adapter(recovered, lambda address: None, [])
                result = self.recovered.bmhm_first_reference(ct.byref(machine))
                self.assertEqual(native.cpu.s.pc, result)
                self.compare_bus(native, recovered)
                if result in (0xFC19, 0x77C6):
                    native.step()
                    self.assertEqual(native.cpu.s.pc, 0x74D1)


if __name__ == "__main__":
    unittest.main()
