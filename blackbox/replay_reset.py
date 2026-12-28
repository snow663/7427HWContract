"""Offline cold-boot regression for the fixed OS 16263425 comparisons.

Unicorn 2.1.4 executes the original image. The host supplies peripheral events
at idle boundaries only. No adapter, live I/O, custom requests or image writes.
"""
import argparse
from collections import Counter
from pathlib import Path
import struct

import reference as ref
import serial_trace as st
from replay_serial import Fixture


IDLE = 0x653D6                  # RTS after the scheduler unmasks interrupts
TABLE = ref.ROOT / "reset.csv"
REQUESTS = {
    "quiet": b"",
    "id": bytes.fromhex("6C 10 F0 3C 0A"),
    "block": bytes.fromhex("6C 10 F0 35 01 00 04 02 00 04"),
}
HANDLERS = {"id": 0x24B5E, "block": 0x241CE}
FINISH = (0x64D92, 0x64D96, 0x64D98, 0x64D9C, 0x64DA0, 0x64DA8,
          0x64DAC, 0x64DB2, 0x64DB4, 0x64DB8, 0x64DBA)
BOOT = (0x800, 0x1AF0, 0x1B24, 0x8B0, 0x20800, 0x2084E, 0x20852,
        0x42542, 0x5CF5C, 0x66344, 0x6340A, 0x6320C, 0x65EBC)
WATCH = set(BOOT + FINISH) | {
    0x1B06, 0x1B1C, 0x20808, 0x63104, 0x65EC4, 0x56BA2,
    0x49BC0, 0x399D2, 0x241CE, 0x24B5E, 0x58114, 0x5E078,
    0x61510, 0x5BA90, 0x5DFE4, 0x5EB86, 0x500F2, 0x65CB4,
}


def interpolate(first, second, x, width, raw):
    """Return Dx and NZVC. Round the signed delta, with ties away from zero."""
    delta = (x & 255) * (second - first)
    if raw:
        ref.require(width in (1, 2), "unmodeled unrounded long")
        mask = 0xFFFFFFFF
        value = first * 256 + delta
    else:
        mask = (1 << (8 * width)) - 1
        adjust = (abs(delta) + 128) // 256
        value = first + (-adjust if delta < 0 else adjust)
    value &= mask
    flags = 8 if value > mask // 2 else 4 if value == 0 else 0
    return (x & ~mask) | value, flags


def signed_word(value):
    return ((value & 65535) ^ 0x8000) - 0x8000


def table_instruction(cpu, regs, data, pc):
    """CPU32 table/interpolation subset encountered on this donor path."""
    op, ext = struct.unpack_from(">HH", data, pc)
    mode, source = (op >> 3) & 7, op & 7
    width = 1 << ((ext >> 6) & 3)
    signed = bool(ext & 0x800)
    dx = regs.UC_M68K_REG_D0 + (ext >> 12)
    ref.require(op & 0xFFC0 == 0xF800 and width <= 4 and not ext & 0x8238,
                f"unexpected line F at {pc:06X}")
    ref.require(bool(ext & 0x100) == bool(mode), "table mode")
    x = cpu.reg_read(dx)
    end = pc + 4
    if mode == 0:
        def operand(number):
            value = cpu.reg_read(regs.UC_M68K_REG_D0 + number)
            return int.from_bytes(value.to_bytes(4, "big")[-width:], "big", signed=signed)
        first, second = operand(source), operand(ext & 7)
    else:
        ref.require(not ext & 7, "unexpected table extension")
        base = cpu.reg_read(regs.UC_M68K_REG_A0 + source)
        if mode == 5:
            base += signed_word(st.word(data, end))
            end += 2
        elif mode == 6:
            index = st.word(data, end)
            ref.require(not index & 0x8FFF, "expected (An,Dn.W) with zero displacement")
            base += signed_word(cpu.reg_read(regs.UC_M68K_REG_D0 + (index >> 12)))
            end += 2
        elif mode == 7 and source == 0:
            base = signed_word(st.word(data, end))
            end += 2
        elif mode == 7 and source == 1:
            base = st.longword(data, end)
            end += 4
        else:
            ref.require(mode == 2, f"unmodeled table address at {pc:06X}")
        address = (base + ((x >> 8) & 255) * width) & 0xFFFFFFFF
        pair = cpu.mem_read(address, 2 * width)
        first = int.from_bytes(pair[:width], "big", signed=signed)
        second = int.from_bytes(pair[width:], "big", signed=signed)
    result, flags = interpolate(first, second, x, width, ext & 0x400)
    cpu.reg_write(dx, result)
    sr = regs.UC_M68K_REG_SR
    cpu.reg_write(sr, (cpu.reg_read(sr) & ~15) | flags)
    cpu.reg_write(regs.UC_M68K_REG_PC, end)


class ColdBoot(Fixture):
    """Start only at reset. Each later entry comes from the active vector table."""

    def __init__(self, data):
        import unicorn as uc
        super().__init__(data)
        self.data = data
        self.sp = self.reg.UC_M68K_REG_A7
        self.sr = self.reg.UC_M68K_REG_SR
        self.vbr = 0
        self.visits = Counter()
        self.startup = []
        self.irqs = Counter()
        self.round = self.polled = self.tables = self.returns = 0
        self.passes = []
        self.staged = bytearray()
        self.sent = []
        self.finish_step = 0
        self.frame = None
        self.resuming = False
        for page in (0x94000, 0xC8000, 0xCC000):
            self.cpu.mem_map(page, 4096, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        self.cpu.hook_add(uc.UC_HOOK_CODE, self.instruction)
        self.cpu.hook_add(uc.UC_HOOK_INTR, self.exception)

    def instruction(self, cpu, pc, size, context):
        if pc == IDLE:
            # The first RTS after RTE is the interrupted instruction. Execute
            # it so the scheduler can run again before accepting a new event.
            if self.resuming:
                self.resuming = False
            else:
                cpu.emu_stop()
        elif pc in WATCH:
            self.visits[pc] += 1
            if pc in BOOT:
                self.startup.append(pc)
            if pc == 0x20808:
                ref.require(cpu.reg_read(self.sp) == 0xFFBA00, "application stack")
            elif pc == 0x2084E:
                # The backend has no usable VBR readback. Observe MOVEC's source.
                st.expect(self.data, pc, "4E 7B 88 01")
                self.vbr = cpu.reg_read(self.reg.UC_M68K_REG_A0)
            elif pc == 0x58114:
                self.passes.append(self.round)
            elif pc == 0x61510:
                self.staged.append(cpu.reg_read(self.reg.UC_M68K_REG_D0) & 255)
            elif pc in FINISH:
                self.observe_finish(pc)

    def observe_finish(self, pc):
        """Sample before each instruction of the shared frame finisher."""
        ref.require(self.staged and pc == FINISH[self.finish_step], "TX finish sequence")
        last = self.staged[-1]
        if pc == 0x64D92:
            ref.require(self.read(0xB316) == last and self.read(0xB317) == 2, "held TX byte")
        elif pc == 0x64DA0:
            ref.require((self.cpu.reg_read(self.reg.UC_M68K_REG_D3) & 255) == last, "TX D3")
        elif pc == 0x64DA8:
            local = self.cpu.reg_read(self.reg.UC_M68K_REG_A6) - 2
            ref.require(self.cpu.mem_read(local, 1) == b"\x0c", "TX control byte")
        elif pc == 0x64DAC:
            local = self.cpu.reg_read(self.reg.UC_M68K_REG_A6) - 2
            ref.require(self.cpu.mem_read(local, 2) == bytes((0x0C, last)), "TX word")
        elif pc == 0x64DB2:
            ref.require(self.port()[-1] == (0x9000, 2, 0x0C00 | last), "TX word write")
        elif pc == 0x64DBA:
            ref.require(self.read(0xB317) == 0, "TX phase after finish")
            self.sent.append((self.round, bytes(self.staged)))
            self.staged.clear()
        self.finish_step = (self.finish_step + 1) % len(FINISH)

    def exception(self, cpu, number, context):
        pc = self.pc()
        if number == 11:
            table_instruction(cpu, self.reg, self.data, pc)
            self.tables += 1
            return
        # Unicorn's M68K backend reports RTE to the host as exception 256.
        ref.require(number == 256 and self.frame is not None,
                    f"unexpected exception {number} at {pc:06X}")
        st.expect(self.data, pc, "4E 73")
        sp = cpu.reg_read(self.sp)
        saved = struct.unpack(">HIH", cpu.mem_read(sp, 8))
        ref.require((sp, saved) == self.frame, "interrupt frame changed")
        sr, resume, offset = saved
        ref.require(offset < 1024 and offset % 4 == 0, "format 0 required")
        cpu.reg_write(self.sp, sp + 8)
        cpu.reg_write(self.sr, sr)
        cpu.reg_write(self.reg.UC_M68K_REG_PC, resume)
        self.frame = None
        self.resuming = True
        self.returns += 1

    def complete_spi(self):
        control = self.read(0xFC1C)
        ref.require(not control & 0x40, "QSPI wrap mode")
        self.put(0xFC1F, 0x80 | (control & 15))    # SPIF and final queue entry
        self.put(0xFC1A, self.read(0xFC1A) & 127)  # SPE clears at end of queue

    def on_read(self, cpu, access, address, size, value, context):
        ea = address & 0xFFFFFF
        if 0xFFFE18 <= ea < 0xFFFE1C:
            ref.require(ea + size <= 0xFFFE1C, "host request width")
            cpu.mem_write(address, bytes(size))   # TPU service complete
        elif ea == 0xFFFC1F and self.read(0xFC1A) & 128:
            ref.require(not self.read(0xFC1C) & 128, "unexpected polling during IRQ transfer")
            self.complete_spi()
            self.polled += 1
        elif ea in (0xFF9000, 0xFF9001):
            if self.script or self.frame and self.frame[1][2] == 25 * 4:
                super().on_read(cpu, access, address, size, value, context)
            else:
                ref.require(ea == 0xFF9000 and size == 1, "unexpected idle port read")
                cpu.mem_write(address, b"\0")

    def until_idle(self, entry, limit):
        self.cpu.emu_start(entry, ref.SIZE, count=limit)
        ref.require(self.pc() == IDLE and self.frame is None and not self.resuming,
                    f"did not return to scheduler idle, PC {self.pc():06X}")
        ref.require(self.cpu.reg_read(self.sr) & 0x3700 == 0x2000, "expected IPL 0 supervisor")
        ref.require(self.read(0xCE8C, 4) == 0, "runnable task at idle")

    def interrupt(self, vector, level):
        sr, sp = self.cpu.reg_read(self.sr), self.cpu.reg_read(self.sp)
        ref.require(self.pc() == IDLE and 0 < level <= 7 and level > ((sr >> 8) & 7),
                    "interrupt masked or outside idle")
        offset = vector * 4
        entry = st.longword(self.data, self.vbr + offset)
        self.irqs[vector] += 1
        self.frame = (sp - 8, (sr, self.pc(), offset))
        self.cpu.mem_write(sp - 8, struct.pack(">HIH", *self.frame[1]))
        self.cpu.reg_write(self.sp, sp - 8)
        self.cpu.reg_write(self.sr, (sr & 0x38FF) | (level << 8))
        self.until_idle(entry, 100000)
        ref.require(self.cpu.reg_read(self.sp) == sp, "idle stack imbalance")

    def drain_spi(self):
        for _ in range(32):
            if not self.read(0xFC1A) & 128:
                return
            ref.require(self.read(0xFC1C) & 128, "unserviced polling transfer")
            self.complete_spi()
            self.interrupt(self.read(0xFC05) | 1, (self.read(0xFC04) >> 3) & 7)
        raise ValueError("QSPI queue did not drain")

    def boot(self):
        sp, entry = struct.unpack_from(">II", self.data)
        self.cpu.reg_write(self.sp, sp)
        self.until_idle(entry, 1500000)
        ref.require(tuple(self.startup) == BOOT and self.vbr == 0x40000, "startup order")
        ref.require(self.visits[0x1B06] == 171032 and self.visits[0x1B1C] == 7,
                    "segment verification")
        ref.require(self.visits[0x20808] == self.visits[0x63104] == 1, "app/QSM init")
        ref.require(self.polled == 5 and self.tables == 33, "startup transfers and lookups")
        self.drain_spi()
        ref.require(self.irqs == {65: 1}, "first asynchronous completion")
        ref.require(self.port() == [(0x9000, 2, 0x1802)] * 2, "startup control words")
        self.check_wait(0xFFB318)

    def check_wait(self, cursor):
        ref.require(self.read(0xB304, 2) == 0xFFFF, "expected one waiting receiver")
        ref.require(all(self.read(x, 4) == cursor for x in (0xB35A, 0xB35E, 0xB362)),
                    "receive pointers")

    def advance(self):
        self.round += 1
        ref.require(self.read(0xFA25), "periodic timer disabled")
        self.interrupt(self.read(0xFA23), self.read(0xFA22) & 7)
        self.drain_spi()
        ref.require(self.read(0xFE0B) & 128, "TPU channel 7 interrupt disabled")
        self.put(0xFE21, self.read(0xFE21) | 128)
        self.interrupt((self.read(0xFE09) & 0xF0) | 7, self.read(0xFE08) & 7)
        ref.require(not self.read(0xFE21) & 128, "uncleared TPU event")
        self.drain_spi()
        ref.require(self.read(0x9D6E, 2) == self.round + 1, "software tick")

    def receive(self, case):
        packet = REQUESTS[case]
        self.check_wait(0xFFB318)
        self.script.extend([(1, 0x40)] * 2)
        for b in packet:
            self.script.extend([(1, 0x40), (2, 0x4000 | b)])
        self.script.extend([(1, 0xA0), (2, 0xA000), (1, 0), (1, 0)])
        self.interrupt(25, 1)
        ref.require(not self.script, "unconsumed port reads")
        record = bytes([len(packet)]) + packet
        ref.require(self.cpu.mem_read(0xFFB318, len(record)) == record, "RX record")
        ref.require(self.visits[HANDLERS[case]] == 1, "missing service dispatch")
        self.drain_spi()

    def port(self):
        return [w for w in self.writes if w[0] in (0x9000, 0x9001)]


def port_frame(writes):
    """Decode exactly one complete packet, retaining the lane and width checks."""
    ref.require(len(writes) >= 2, "short port frame")
    for i, (address, size, value) in enumerate(writes):
        if i in (0, len(writes) - 1):
            marker = 0x14 if i == 0 else 0x0C
            ref.require((address, size, value >> 8) == (0x9000, 2, marker),
                        "expected first/last word")
        else:
            ref.require((address, size) == (0x9001, 1), "continuation lane")
    return bytes(value & 255 for _, _, value in writes)


def compare(data, case, delay):
    f = ColdBoot(data)
    f.boot()
    background = b""
    for _ in range(delay):
        f.advance()
        if f.round == 7:
            background = port_frame(f.port()[2:])
        ref.require(len(f.port()) == 2 + len(background), "unexpected startup traffic")

    start = len(f.port())
    if case != "quiet":
        f.receive(case)
        ref.require(len(f.port()) == start, "premature port output")
    for _ in range(12):
        f.advance()
        if len(f.port()) > start:
            break
    payload = port_frame(f.port()[start:])
    # Check the bytes entering the transmitter independently of the port decoder.
    observed = [(7, background)] if delay else []
    observed.append((f.round, payload))
    ref.require(f.sent == observed and not f.staged and not f.finish_step,
                "TX input vs port frames")
    expected_rx = int(case != "quiet")
    for pc in (0x56BA2, 0x49BC0, 0x399D2):
        ref.require(f.visits[pc] == expected_rx, "receive path")
    for name, pc in HANDLERS.items():
        ref.require(f.visits[pc] == int(case == name), "handler count")
    ref.require(f.visits[0x65EC4] == 1 + expected_rx, "worker wait count")
    f.check_wait(0xFFB318 + expected_rx + len(REQUESTS[case]))
    ref.require(not f.visits[0x5BA90] and not f.visits[0x5DFE4], "unexpected stream")
    ref.require(f.visits[0x61510] == len(background) + len(payload), "staged bytes")
    ref.require(f.visits[0x5E078] == f.visits[0x64D92] == 1 + bool(delay), "TX finishes")
    ref.require(f.passes == list(range(3, f.round + 1, 4)), "scheduler cadence")
    ref.require(f.irqs[25] == expected_rx and f.irqs[66] == f.irqs[87] == f.round,
                "interrupt sequence")
    ref.require(f.visits[0x5EB86] == f.irqs[65] and f.visits[0x500F2] == f.round
                and f.visits[0x65CB4] == f.round + 1, "peripheral callbacks")
    ref.require(sum(f.irqs.values()) == f.returns, "unbalanced interrupts")
    ref.require(f.cpu.mem_read(0, ref.SIZE) == data, "ROM changed")
    if case == "id":
        ref.require(payload[5:] == data[0x20004:0x20008], "OS identity mismatch")
    return dict(case=case, before_rounds=delay, prior_frame=background.hex(" ").upper(),
                frame_round=f.round, frame=payload.hex(" ").upper(),
                tx_passes=len(f.passes), irq25=f.irqs[25], irq65=f.irqs[65],
                irq66=f.irqs[66], irq87=f.irqs[87], rte=f.returns, tbl=f.tables)


def results(data):
    st.extract(data)  # Check the exact donor before starting the first CPU.
    return ref.table([compare(data, name, delay) for delay in (0, 32)
                      for name in REQUESTS if name != "quiet" or delay == 0])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    actual = results(parser.parse_args().image.read_bytes())
    print(actual, end="")
    ref.require(actual == TABLE.read_text(encoding="utf-8"), "reset.csv differs from replay")
