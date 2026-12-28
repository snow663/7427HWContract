"""Optional offline 68k replay of selected OS 16263425 serial routines.

Run with Unicorn 2.1.4. No pins, serial adapters or network services are used.
"""
import argparse
import ctypes
from collections import deque
from pathlib import Path

import reference as ref
import serial_trace

ROM_END = 0x80000
STOP = 0x7FF00  # End address for the emulator, never fetched.


class Fixture:
    """Model the two address spellings with shared RAM and scripted port reads."""

    def __init__(self, data):
        import unicorn as uc
        from unicorn import m68k_const as reg
        self.reg = reg
        self.cpu = m = uc.Uc(uc.UC_ARCH_M68K, uc.UC_MODE_BIG_ENDIAN)
        m.ctl_set_cpu_model(reg.UC_CPU_M68K_M68020)
        m.mem_map(0, ROM_END, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        m.mem_write(0, data)
        self.ram = ctypes.create_string_buffer(65536)
        for base in (0x00FF0000, 0xFFFF0000):
            m.mem_map_ptr(base, 65536, uc.UC_PROT_READ | uc.UC_PROT_WRITE,
                          ctypes.addressof(self.ram))
        m.reg_write(reg.UC_M68K_REG_SR, 0x2700)
        self.script = deque()
        self.writes = []
        m.hook_add(uc.UC_HOOK_MEM_READ, self.on_read)
        m.hook_add(uc.UC_HOOK_MEM_WRITE, self.on_write)

    def on_read(self, cpu, access, address, size, value, context):
        if address & 0xFFFFFF in (0xFF9000, 0xFF9001):
            ref.require(self.script, f"unexpected read at {self.pc():06X}")
            width, x = self.script.popleft()
            ref.require(size == width and address & 65535 == 0x9000, "port read width/lane")
            cpu.mem_write(address, x.to_bytes(size, "big"))

    def on_write(self, cpu, access, address, size, value, context):
        ea = address & 0xFFFFFF
        if ea in (0xFF9000, 0xFF9001) or 0xFFFC00 <= ea < 0xFFFC20:
            self.writes.append((ea & 65535, size, value & ((1 << (8*size))-1)))

    def pc(self):
        return self.cpu.reg_read(self.reg.UC_M68K_REG_PC)

    def read(self, a, n=1):
        return int.from_bytes(self.cpu.mem_read(0xFF0000+a, n), "big")

    def put(self, a, value, size=1):
        self.cpu.mem_write(0xFF0000+a, value.to_bytes(size, "big"))

    def call(self, start, d0=0, end=STOP):
        m = self.cpu
        m.reg_write(self.reg.UC_M68K_REG_D0, d0)
        m.reg_write(self.reg.UC_M68K_REG_A7, 0xFFDFE0)
        m.mem_write(0xFFDFE0, STOP.to_bytes(4, "big"))
        m.emu_start(start, end, count=10000)
        ref.require(self.pc() == end, f"unexpected stop at {self.pc():06X}")
        return m.reg_read(self.reg.UC_M68K_REG_D0)


def qspi_case(data, offset, byte_copy, count):
    f = Fixture(data)
    f.put(0xACE0, 0xFFB800, 4)
    f.put(0xB808, 0xFFB950, 4)
    f.put(0xB80C, 0xFFB900, 4)
    f.put(0xB816, count)
    f.put(0xB908, offset)
    f.put(0xB909, byte_copy)
    f.put(0xB950, 0xFFFFFFFFFFFFFFFF, 8)
    f.put(0xFD00, 0x01A102B203C304D4, 8)
    f.call(0x5EC0E)
    ref.require(f.read(0xFC1A) & 0x80, "SPE start")
    f.put(0xFC1F, 0x80)
    f.call(0x5EB86)
    ref.require(not (f.read(0xFC1A) & 0x80 or f.read(0xFC1F) & 0x80), "SPE/SPIF clear")
    ref.require(f.read(0xACE0, 4) == 0 and f.read(0xB814, 2) == 1, "completion")
    src = bytes.fromhex("01 A1 02 B2 03 C3 04 D4")[offset*2:(offset+count)*2]
    expected = src[1::2] if byte_copy else src
    actual = bytes(f.cpu.mem_read(0xFFB950, 8))
    ref.require(actual == expected.ljust(8, b"\xff"), "QSPI copy extent")



def report_cases(data):
    """Fixed offline comparisons. No access state is established or altered."""
    from unicorn import UC_HOOK_CODE

    for name, packet, answer in (
        ("OS ID", "6C 10 F0 3C 0A", "6C F0 10 7C 0A 00 F8 29 01"),
        ("Stock block request", "6C 10 F0 35 01 00 04 02 00 04",
         "6C F0 10 7F 35 01 00 04 02 00 33"),
        ("Block header on ordinary queue", "6D 10 F0 35 01 00 04 02 00 04", ""),
    ):
        f = Fixture(data)
        visited = set()
        f.cpu.hook_add(UC_HOOK_CODE, lambda cpu, pc, size, ctx: visited.add(pc))
        f.call(0x5CFAC, end=0x5CFCE)
        request = bytes.fromhex(packet)
        f.script.extend([(1, 0x40)]*2)
        for b in request:
            f.script.extend([(1, 0x40), (2, 0x4000 | b)])
        f.script.extend([(1, 0xA0), (2, 0xA000), (1, 0), (1, 0)])
        f.call(0x49BC0)
        ref.require(not f.script and not f.writes, name + " RX events")
        stored = bytes(f.cpu.mem_read(0xFFB318, len(request)+1))
        ref.require(stored == bytes([len(request)]) + request, name + " length prefix")
        if name == "OS ID":
            # Metadata helper $0637A0 waits on a peripheral-ready signal.
            f.put(0xC4C3, 0x10)
        f.call(0x65EBC, end=0x65ED0)  # One worker iteration.
        f.call(0x58114)               # One scheduler pass.
        expected = bytes.fromhex(answer)
        if expected:
            ref.require(len(f.writes) == len(expected), name + " TX size")
            ref.require(f.writes[0] == (0x9000, 2, 0x1400 | expected[0]), name + " first")
            ref.require(f.writes[-1] == (0x9000, 2, 0x0C00 | expected[-1]), name + " last")
            ref.require(all(a == 0x9001 and n == 1 for a, n, _ in f.writes[1:-1]),
                        name + " continuation lane")
        payload = bytes(x & 255 for _, _, x in f.writes)
        ref.require(payload == expected, name + " reply")
        ref.require(0x5BA90 not in visited and 0x5DFE4 not in visited, name + " no stream")
        if name == "OS ID":
            ref.require({0x23BE8, 0x24B5E, 0x24CD0, 0x3B1A8, 0x64D92} <= visited,
                        "ID path")
            ref.require(payload[5:] == data[0x20004:0x20008], "ID vs image")
        elif request[0] == 0x6C:
            ref.require(0x241CE in visited and 0x64D92 in visited, "stock negative response")
        else:
            ref.require(0x241CE not in visited, "unexpected block dispatch")
        print(name, "->", payload.hex(" ").upper() or "no port reply on this path")


def run(data):
    serial_trace.extract(data)
    f = Fixture(data)
    for stage, first, last in [("boot_copy", 0x16F6, 0x170A), ("app_init", 0x63104, STOP)]:
        f.writes.clear()
        f.call(first, end=last)
        expected = [(int(r["bus24"], 16) & 65535, r["bits"]//8, int(r["value"], 16))
                    for r in serial_trace.qsm_init(data) if r["stage"] == stage]
        ref.require(f.writes == expected, stage)
        print(stage, len(expected), "writes verified")

    for skip in (0, 1):
        for low_only in (0, 1):
            for count in (0, 3):
                qspi_case(data, skip, low_only, count)
    print("QSPI verified both sources, both copy widths, zero and three items")

    f.writes.clear()
    for byte in (0xA1, 0xB2, 0xC3):
        f.call(0x61510, byte)
    f.call(0x64D92)
    ref.require(f.writes == [(0x9000, 2, 0x14A1), (0x9001, 1, 0xB2), (0x9000, 2, 0x0CC3)],
                "TX lane order")
    ref.require(f.read(0xB317) == 0 and f.read(0xB316) == 0xC3, "TX state")
    print("TX verified", [(hex(a), n, hex(v)) for a, n, v in f.writes])

    f = Fixture(data)
    for byte in (0xA1, 0xB2, 0xC3):
        f.script.extend([(1, 0x40), (2, 0x4000 | byte)])
    f.script.extend([(1, 0xA0), (2, 0xA000)])
    ok = f.call(0x147C)
    ref.require(ok & 0xFF == 1 and not f.script, "boot record return")
    ref.require(f.read(0x9800, 3) == 0xA1B2C3 and f.read(0x980C) == 3, "boot record")
    print("Boot receive verified, length 3")

    for case in ("ordinary", "wrap", "discard", "full", "bit3", "idle"):
        rx_case(data, case)
    print("Application RX verified normal delivery, wrap, discard, full, bit 3 and idle")
    report_cases(data)


def rx_case(data, case):
    f = Fixture(data)
    f.call(0x5CFAC, end=0x5CFCE)
    start = 0xFFB344 if case == "wrap" else 0xFFB318
    if case == "wrap":
        for a in (0xB35A, 0xB35E, 0xB362):
            f.put(a, start, 4)
    if case == "bit3":
        f.script.append((1, 0x08))
    elif case == "idle":
        f.script.extend([(1, 0), (1, 0)])
    elif case == "full":
        f.put(0xB366, 1)
        f.script.extend([(1, 0x40)]*3 + [(2, 0x40AA), (1, 0)])
    else:
        f.script.extend([(1, 0x40), (1, 0x40)])
        for byte in (0xA1, 0xB2, 0xC3):
            f.script.extend([(1, 0x40), (2, 0x4000 | byte)])
        trailer = 0xA080 if case == "discard" else 0xA000
        f.script.extend([(1, 0xA0), (2, trailer), (1, 0), (1, 0)])
    f.call(0x49BC0)
    writes = {"full": [(0x9000, 2, 0x0300)], "bit3": [(0x9000, 2, 0xE000)]}
    ref.require(not f.script and f.writes == writes.get(case, []), case + " port events")
    advance = {"ordinary": 0xFFB31C, "wrap": 0xFFB318}.get(case, start)
    ref.require([f.read(a, 4) for a in (0xB35A, 0xB35E, 0xB362)] ==
                [start, advance, advance], case + " queue pointers")
    if case in ("ordinary", "wrap"):
        ref.require(f.read(start & 65535, 4) == 0x03A1B2C3, "length and data")
        ref.require(f.read(0xB304, 2) == 1, "event post")
        f.call(0x65EBC, end=0x39A04)
        ref.require(f.read(0xB304, 2) == 0, "worker consumed event")
        ref.require(f.cpu.reg_read(f.reg.UC_M68K_REG_A4) == start, "consumer record")
    else:
        ref.require(f.read(0xB304, 2) == 0, case + " unexpected notification")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    run(parser.parse_args().image.read_bytes())
