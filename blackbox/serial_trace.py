"""Reproduce Black Box serial evidence from the identified read-only donor."""
import argparse
from pathlib import Path
import struct
import sys

import reference as ref

# This is a comparison model. No particular CPU mask or package is assumed.
QSM = {0: "QSMCR", 2: "QTEST", 4: "QILR/QIVR", 6: "reserved",
       8: "SCCR0", 10: "SCCR1", 12: "SCSR", 14: "SCDR",
       16: "reserved", 18: "reserved", 20: "reserved/PORTQS",
       22: "PQSPAR/DDRQS", 24: "SPCR0", 26: "SPCR1",
       28: "SPCR2", 30: "SPCR3/SPSR"}
APP = [(0, 16), (4, 8), (5, 8), (21, 8), (22, 8), (23, 8), (8, 16), (10, 16)]


def word(data, pc):
    return struct.unpack_from(">H", data, pc)[0]


def longword(data, pc):
    return struct.unpack_from(">I", data, pc)[0]


def expect(data, pc, signature):
    value = bytes.fromhex(signature)
    ref.require(data[pc:pc+len(value)] == value, "instruction mismatch at " + ref.addr(pc))


def hits(data, value, width=2):
    """Find aligned operands, including possible data and displacement lookalikes."""
    needle = value.to_bytes(width, "big")
    pos = data.find(needle)
    while pos >= 0:
        if not pos % 2:
            yield pos
        pos = data.find(needle, pos + 1)


def callers(data, target):
    return [p-2 for p in hits(data, target, 4) if p >= 2 and word(data, p-2) == 0x4EB9]


def qsm_init(data):
    rows = []

    def add(stage, pc, src, dest, bits, name):
        value = int.from_bytes(data[src:src+bits//8], "big")
        rows.append(dict(stage=stage, pc=ref.addr(pc), source=ref.addr(src),
                         bus24=ref.addr(dest & 0xFFFFFF), bits=bits,
                         value=f"0x{value:0{bits//4}X}", model=name))

    ref.require(callers(data, 0x16DC) == [0x900, 0xA08, 0x1A9A, 0x2024], "boot callers")
    expect(data, 0x16F6, "2479 00002460 47f9 000023e8 760f 34db 51cb fffc")
    base = longword(data, longword(data, 0x16F8))
    source = longword(data, 0x16FE)
    ref.require(base == 0xFFFC00, "boot peripheral base")
    for offset in range(0, 2*(data[0x1703]+1), 2):
        add("boot_copy", 0x1704, source+offset, base+offset, 16, QSM[offset])

    ref.require(callers(data, 0x42542) == [0x20852], "application entry")
    ref.require(callers(data, 0x63104) == [0x42652], "application QSM caller")
    for i, (offset, width) in enumerate(APP):
        pc = 0x63104 + 8*i
        opcode, src, target = struct.unpack_from(">HIh", data, pc)
        ref.require(opcode == {8: 0x11F9, 16: 0x31F9}[width], "move width")
        ref.require(target & 0xFFFFFF == base+offset, "short destination")
        name = QSM[offset & ~1]
        if width == 8:
            name = name.split("/")[offset & 1]
        add("app_init", pc, src, target, width, name)
    expect(data, 0x63144, "4e75")
    return rows


def check_sci(data):
    # No even-aligned SCSR/SCDR word or byte operands. Include the low-byte aliases.
    expected = {0xFC08: [0x240EC, 0x6313A], 0xFC0A: [0x63142]}
    for a in range(0xFC08, 0xFC10):
        ref.require(list(hits(data, a)) == expected.get(a, []), f"review SCI {a:04X}")
    expect(data, 0x240EA, "6600 fc08")
    ref.require(0x240EC + struct.unpack_from(">h", data, 0x240EC)[0] == 0x23CF4,
                "BNE displacement")
    # Covers long address constants with either high-byte convention.
    for a in range(0xFC00, 0xFC10):
        for high in (0x00FF0000, 0xFFFF0000):
            found = list(hits(data, high+a, 4))
            ref.require(found == ([0x2460] if high+a == 0xFFFC00 else []), "QSM pointer")
    ref.require(list(hits(data, 0x2460, 4)) == [0x16F8], "boot QSM pointer use")


def check_qspi(data):
    level, vector = data[0x23B78:0x23B7A]
    ref.require((level & 7, (level >> 3) & 7, vector) == (0, 1, 64), "QILR/QIVR")
    for vbr, expected in ((0, (0xA50, 0xA50)), (0x40000, (0x56C2E, 0x56BB6))):
        ref.require(struct.unpack_from(">II", data, vbr+4*(vector & ~1)) == expected,
                    "QSM vector pair")
    expect(data, 0x56C2E, "4e70 4ef9 00020800")
    expect(data, 0x56BC0, "207c 0005eb86")
    expect(data, 0x56C00, "4e90")
    expect(data, 0x5EB8A, "08b8 0007 fc1a 08b8 0007 fc1f")
    expect(data, 0x5EB96, "2878 ace0 226c 000c 222c 0008 6738 4a29 0008 6708")
    expect(data, 0x5EBAA, "207c 00fffd02 6006 207c 00fffd00")
    expect(data, 0x5EBC6, "4eb9 00066294")
    expect(data, 0x5EBD6, "4eb9 000662b6")
    expect(data, 0x66290, "3618 12c3 51c8 fffa 4e75")
    expect(data, 0x662B4, "32d8 51c8 fffc 4e75")
    expect(data, 0x5EBE2, "4eb9 00063cc6 42b8 ace0 4a78 acd8 6f16")
    expect(data, 0x5EBF8, "4eb9 00063cfe 21c8 ace0 4eb9 0005ec0e")
    expect(data, 0x5EC24, "2468 0004 47f8 fd20 760f 36da 51cb fffc")
    expect(data, 0x5EC38, "2451 47f8 fd40 7607 36da 51cb fffc")
    expect(data, 0x5EC46, "31e9 0004 fc18")
    expect(data, 0x5EC74, "11f9 00023baa fc1e 31ee fffe fc1c 31e9 0006 fc1a 08f8 0007 fc1a")



# PC and operand widths matter. A word at $9000 also accesses lane $9001.
# These are explicit accesses only. Do not interpret a 9001 SUB.B opcode as an EA.
OTHER_9000 = {0xA370, 0xAAA2, 0x22C54, 0x22C9E, 0x22CD2, 0x23748, 0x63FBC}
OTHER_9001 = {0x2A6F6, 0x2AFA2, 0x2B050, 0x38D22, 0x3A944, 0x40EE0,
              0x4FECA, 0x4FEF6, 0x57068, 0x5AF32, 0x5E682}


def port_accesses(data):
    rows = []
    for ea, reject in [(0x9000, OTHER_9000), (0x9001, OTHER_9001)]:
        found = set(hits(data, ea))
        ref.require(reject <= found, "review non-address hits")
        for p in sorted(found - reject):
            before = word(data, p-2)
            cpu_ea = 0xFFFF0000 | ea
            value = ""
            if ea == 0x9001:
                ref.require(before in (0x11C0, 0x11C1, 0x11C2), "FIFO byte move")
                pc, rw, bits, other = p-2, "write", 8, "D" + str(before & 7)
            elif before in (0x1038, 0x1238):
                pc, rw, bits, other = p-2, "read", 8, "D" + str((before >> 9) & 7)
            elif before == 0x3078:
                pc, rw, bits, other = p-2, "read", 16, "A0"
            elif before == 0x3D78:
                pc, rw, bits = p-2, "read", 16
                other = f"{struct.unpack_from('>h', data, p+2)[0]}(A6)"
            elif word(data, p-4) == 0x31EE:
                pc, rw, bits = p-4, "write", 16
                other = f"{struct.unpack_from('>h', data, p-2)[0]}(A6)"
            elif word(data, p-6) == 0x31F9:
                pc, rw, bits = p-6, "write", 16
                src = longword(data, pc+2)
                other, value = ref.addr(src), f"0x{word(data, src):04X}"
            else:
                pc, rw, bits = p-6, "write", 16
                expect(data, pc, "33fc 0200 00ff9000")
                cpu_ea = longword(data, pc+4)
                other, value = "immediate", f"0x{word(data, pc+2):04X}"
            rows.append(dict(image_region="boot" if pc < 0x8000 else "application",
                             pc=ref.addr(pc), operand_low_at=ref.addr(p), access=rw, bits=bits,
                             cpu_ea=f"0x{cpu_ea:08X}", bus24=ref.addr(cpu_ea & 0xFFFFFF),
                             other_operand=other, constant_word=value))
    return sorted(rows, key=lambda r: r["pc"])


def check_message_path(data):
    # Boot and application use the same top-three-bit dispatch, with separate buffers.
    expect(data, 0x13BC, "082e 0002 fffc 6708 23f8 9854 00ff985e")
    expect(data, 0x13CC, "162e fffc ea0b 6616 162e fffc 0203 0003 0c03 0001 "
                          "6614 4eb9 00001556 600c 0c03 0003 6606 4eb9 000005de")
    expect(data, 0x49C06, "4238 b2fc 4238 b2fd 102e fffa ea08 661a 162e fffa "
                           "0203 0003 0c03 0001 6600 0146 4eb9 0005dfe4")
    for pc, local in [(0x1400, "fffe"), (0x49D7A, "fffc")]:
        expect(data, pc, f"1600 ea0b 7202 b203 6724 162e {local} ea0b 7405 b403 6718 "
                         f"162e {local} ea0b 7406 b403 670c 162e {local} ea0b 7407 b403")
    expect(data, 0x142E, "4eb9 0000147c 4a00 6706 4eb9 00001992")
    expect(data, 0x14FC, "5201 3d78 9000 fffe 182e ffff 0c01 000c")
    expect(data, 0x49C64, "082e 0002 fffe 6700 00f8 0c2e 0010 ffff 6600 00ee")
    expect(data, 0x49DA8, "4eb9 00051f84 40e7 007c 0700 1038 9000")

    # Queue initialization, extraction, commit, notification and consumption.
    expect(data, 0x426EA, "31f9 00023b48 9000 4eb9 0005cf5c")
    expect(data, 0x5CF88, "4eb9 000649d2")
    expect(data, 0x5CFAC, "41f8 b318 761d 4258 51cb fffc 207c 00ffb318 "
                          "21c8 b35a 21c8 b35e 21c8 b362 4238 b366")
    expect(data, 0x51F9A, "4eb9 00058bee 3d40 fffe 082e 0007 fffe 6700 010c "
                          "082e 0006 fffe 6700 00d6")
    expect(data, 0x58BF6, "4eb9 0005f654 1d40 fffc 082e 0007 fffc 6700 00d0")
    expect(data, 0x58C1A, "102e fffe ea08 0c00 0005 670c 0c00 0006 6706 0c00 0007 6608")
    expect(data, 0x5208C, "2078 b362 5288 21c8 b362 4a38 b366 660a "
                          "2038 b362 b0b8 b35a 660c 7401 4eb9 00063c1e 6000 ff1c 10ae ffff")
    expect(data, 0x52042, "2078 b35e 2248 2009 2638 b362 9600 1083 2038 b362 "
                          "5280 21c0 b362 207c 00ffb318 762f d688 b680 6404 21c8 b362 "
                          "2638 b362 b6b8 b35a 6606 11fc 0001 b366 21f8 b362 b35e 4eb9 000660a0")
    expect(data, 0x660A0, "2f08 207c 00ffb300 4eb9 00063cc6 205f 4e75")
    expect(data, 0x63210, "42b8 b300 4278 b304 227c 00065ebc")
    expect(data, 0x65EBC, "2f08 207c 00ffb300 4eb9 000627f0 4eb9 000399d2 60ec")
    expect(data, 0x39C40, "2070 15b0 0002330e 4ed0")
    ref.require([longword(data, x) for x in (0x23312, 0x23316)] == [0x39C4A, 0x39C82],
                "consumer dispatch entries")
    expect(data, 0x39C74, "102c 0004 4eb9 00023be8")
    expect(data, 0x39C9E, "102c 0004 4eb9 0004f3d8")
    expect(data, 0x39ED0, "2078 b35a 4283 1610 2008 d083 5280 21c0 b35a "
                          "207c 00ffb318 762f d688 b680 6404 21c8 b35a 4238 b366")

    # First/continuation/final transfer and shared TX state.
    expect(data, 0x61516, "1238 b317 0c01 0001 6230 6708 11fc 0001 b317 603c")
    expect(data, 0x61530, "1238 b316 1d79 00023be1 fffe 1d41 ffff 31ee fffe 9000 "
                          "46df 11fc 0002 b317 6016")
    expect(data, 0x61556, "1238 b316 4eb9 000651f8 11c1 9001 46df 11c0 b316")
    expect(data, 0x64D9C, "1638 b316 1d79 00023be0 fffe 1d43 ffff 31ee fffe 9000 46df 4238 b317")
    expect(data, 0x23BE0, "0c14")
    ref.require(callers(data, 0x64D92) == [0x49D5E, 0x5E04A, 0x5E0EA], "finish sites")
    ref.require(callers(data, 0x5DFE4) == [0x49C26, 0x5BB44], "stream sites")


# Selected destinations only. Emit individual absolute-long JSR sites, even for
# heavily shared helpers. This is a cross-reference index, not a reachability claim.
ROUTINES = {
    0x16DC: "boot_io_init", 0x208E: "boot_status", 0x147C: "boot_receive",
    0x1556: "boot_stream", 0x05DE: "boot_class3", 0x1992: "boot_record_consumer",
    0x63104: "qsm_init", 0x63B3E: "qspi_submit_a", 0x63B76: "qspi_submit_b",
    0x5EC0E: "qspi_start", 0x66294: "copy_word_low_bytes", 0x662B6: "copy_words",
    0x5CF5C: "message_init", 0x649D2: "port_init", 0x5F654: "status_flags",
    0x58BEE: "read_event", 0x51F84: "drain_events", 0x660A0: "post_rx",
    0x399D2: "consume_records", 0x63C1E: "port_control_0300",
    0x5DFE4: "stream_tx", 0x5E078: "build_message",
    0x61510: "stage_byte", 0x64D92: "finish_tx", 0x65110: "clear_tx",
    0x639AA: "port_control_1803", 0x64E8E: "port_control_2000",
    0x654F8: "port_control_4000",
}


def direct_calls(data):
    rows = []
    for dest, name in sorted(ROUTINES.items()):
        sites = callers(data, dest)
        ref.require(sites, "missing callers for " + name)
        for pc in sites:
            rows.append(dict(target=ref.addr(dest), role=name, jsr_pc=ref.addr(pc)))
    return rows



def direct_flash_candidates(data):
    """Screen for PCM Hammer-style literal MOVE.W #command,(An) writes.

    This very narrow pattern cannot exclude a different factory implementation.
    """
    for value in (0x2020, 0x4040):
        for p in hits(data, value):
            if p >= 2 and (word(data, p-2) & 0xF1FF) == 0x30BC:
                yield p-2


def check_flash_read(data):
    """Separate the stock ID/report path from the conditional block-read path."""
    # MOVEA.L (base,D0.W*4),A0 / JMP (A0). Resolve only the two read services.
    expect(data, 0x23C04, "2070 05b0 000213ba 4ed0")
    dispatch = longword(data, 0x23C08)
    ref.require(longword(data, dispatch + 4*0x3C) == 0x24B5E, "identifier dispatcher")
    ref.require(longword(data, dispatch + 4*0x35) == 0x241CE, "block dispatcher")
    expect(data, 0x24B7C, "1028 0005 11c0 a25e 0c10 0005")
    expect(data, 0x24BC4, "2470 05b0 00021276 4ed2")
    ids = longword(data, 0x24BC8)
    ref.require(longword(data, ids + 4*10) == 0x24CD0, "OS ID selector")
    expect(data, 0x24CD0, "2d79 00020004 ffc2 6030")
    expect(data, 0x24D0A, "11ee ffc2 a247 11ee ffc3 a248 11ee ffc4 a249 11ee ffc5 a24a")
    expect(data, 0x24D3C, "7004 6000 0722")
    expect(data, 0x25462, "11c0 a246 4a02 6700 f6e2 703b 6000 e806")
    expect(data, 0x23C76, "4eb9 00061bde")
    expect(data, 0x21D46 + 10*0x3B, "7c00 0000 91ec 017c 0000")
    ref.require(longword(data, 0x20406 + 4*0x7C) == 0x3B1A8, "report formatter")
    expect(data, 0x3B1A8, "1038 a25e 4eb9 00061510 7201 1438 a246")
    expect(data, 0x3B1C2, "1030 51a0 a246 4eb9 00061510")

    # On the stock parser path, offset zero is an internal length prefix.
    expect(data, 0x241EC, "0c10 000a 6600 fb02")
    expect(data, 0x24216, "1028 0005 11c0 a1f8")
    expect(data, 0x24234, "2078 a1e8 4243 1628 0007 4240 1028 0006 e140 d043 31c0 a23a")
    expect(data, 0x2425E, "4283 1628 0009 e143 0283 0000 ffff 4281 1228 0008 "
                          "e181 e181 d283 4283 1628 000a d283 21c1 a23c")
    expect(data, 0x24284, "5340 0280 0000 ffff d081 0c80 0007 ffff")
    expect(data, 0x242B6, "7038 6000 f9bc")
    expect(data, 0x21D46 + 10*0x38, "00ff a1f8 a0ec 0175 0000")
    ref.require(callers(data, 0x5BA90) == [0x5202C], "block reply call")
    expect(data, 0x5202C, "4eb9 0005ba90")
    expect(data, 0x5BAA6, "706d 4eb9 00061510 103c 00f0 4eb9 00061510 "
                          "7010 4eb9 00061510 7036 4eb9 00061510 7001 4eb9 00061510")
    expect(data, 0x5BB10, "21c1 a27a 31c2 a278")
    expect(data, 0x5BB3A, "31c3 a240 5442 31c2 a23a 4eb9 0005dfe4")
    expect(data, 0x5E006, "2078 a27a 1010 4285 1a00 db78 a240 4eb9 00061510 5288 21c8 a27a")
    expect(data, 0x5E026, "3038 a240 e048 4eb9 00061510 6028 3038 a240 4eb9 00061510")
    expect(data, 0x5E04A, "4eb9 00064d92")


def extract(data):
    ref.extract(data)  # Enforce size, identity, startup and dispatcher invariants first.
    rows = qsm_init(data)
    check_sci(data)
    check_qspi(data)
    check_message_path(data)
    check_flash_read(data)
    ref.require(not list(direct_flash_candidates(data)), "review direct flash candidates")
    return {"qsm_init.csv": ref.table(rows),
            "vpw_accesses.csv": ref.table(port_accesses(data)),
            "serial_calls.csv": ref.table(direct_calls(data))}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("image", type=Path)
    p.add_argument("--emit", type=Path, help="write reports into a new directory")
    args = p.parse_args()
    try:
        reports = extract(args.image.read_bytes())
        if args.emit:
            args.emit.mkdir(parents=True, exist_ok=False)
        for name, content in reports.items():
            if args.emit:
                (args.emit / name).write_bytes(content.encode())
            else:
                ref.require((ref.ROOT / name).read_text(encoding="utf-8") == content,
                            "stale " + name)
        print("Verified OS 16263425 serial paths and " + ", ".join(reports))
    except (OSError, ValueError) as exc:
        sys.exit(str(exc))


if __name__ == "__main__":
    main()
