"""Read-only flash-control evidence for the identified OS 16263425 donor."""
import argparse
import hashlib
from pathlib import Path
import sys

import reference as ref
import serial_trace as st

# Register names follow the MC68332 SIM comparison model, not an identified MCU.
REGS = {
    0xFA19: "PORTF0", 0xFA1D: "DDRF", 0xFA1F: "PFPAR",
    0xFA44: "CSPAR0", 0xFA46: "CSPAR1", 0xFA48: "CSBARBT",
    0xFA4A: "CSORBT", 0xFA4C: "CSBAR0", 0xFA4E: "CSOR0",
    0x9D61: "port_f_shadow",
}
BOOT = (
    (0x800, 0xFA44, 0x0ACF), (0x806, 0xFA46, 0x00A2),
    (0x80C, 0xFA48, 0x0006), (0x812, 0xFA4A, 0x6820),
    (0x818, 0xFA4C, 0x0006), (0x81E, 0xFA4E, 0x1060),
)
APP = (
    (0x4FFAC, 0x23290, 0xFA19, 8, 0x28),
    (0x4FFB4, 0x232AE, 0xFA1D, 8, 0xF8),
    (0x4FFBC, 0x232AF, 0xFA1F, 8, 0x02),
    (0x4FFD4, 0x232B8, 0xFA48, 16, 0x0006),
    (0x4FFDC, 0x232BC, 0xFA4A, 16, 0x6860),
    (0x4FFE4, 0x232B2, 0xFA44, 16, 0x0ACF),
    (0x4FFEC, 0x232B6, 0xFA46, 16, 0x00EE),
    (0x4FFF4, 0x232BE, 0xFA4C, 16, 0x0006),
    (0x4FFFC, 0x232C0, 0xFA4E, 16, 0x7060),
)
FALLBACK = (
    (0x500A0, 0x232BA, 0xFA4A, 16, 0x6820),
    (0x500A8, 0x232B4, 0xFA46, 16, 0x00A2),
)
# Port writes from D0 or the RAM shadow. The associated instruction sequences
# below independently verify where each update of the shadow originates.
PORT_UPDATES = (
    (0x2B3AC, "D0.b", "set bit 7", "descriptor selector 0"),
    (0x42646, "shadow", "set bit 6", "application initialization"),
    (0x47D92, "shadow", "set bit 7", "application initialization helper"),
    (0x4E4DC, "D0.b", "clear bit 5", "state transition"),
    (0x4E4EE, "shadow", "set bit 5", "state transition"),
    (0x4E522, "D0.b", "clear bit 5", "elapsed-time condition"),
    (0x4E534, "shadow", "set bit 5", "elapsed-time condition"),
    (0x5F354, "shadow", "set or clear bit 3", "periodic state"),
)
REGISTER_HITS = {
    0xFA19: [0x20AC, 0x2B3AE, 0x4264A, 0x47D96, 0x4E4DE,
             0x4E4F2, 0x4E524, 0x4E538, 0x4FFB2, 0x5F358],
    0xFA1C: [0x2498E],  # signed branch displacement, not a register access
    0xFA1D: [0x4FFBA], 0xFA1F: [0x4FFC2],
    0xFA44: [0x804, 0x4FFEA], 0xFA46: [0x80A, 0x4FFF2, 0x500AE],
    0xFA48: [0x810, 0x4FFDA],
    0xFA4A: [0x816, 0x3E2E4, 0x4FFE2, 0x500A6],  # 3E2E4 is flash address
    0xFA4C: [0x81C, 0x4FFFA], 0xFA4E: [0x822, 0x50002],
    0x9D61: [0x2B3A6, 0x2B3AA, 0x42586, 0x42644, 0x42648,
             0x47D90, 0x47D94, 0x49620, 0x4E4D6, 0x4E4DA,
             0x4E4EC, 0x4E4F0, 0x4E51C, 0x4E520, 0x4E532, 0x4E536,
             0x5F34A, 0x5F352, 0x5F356],
}


def csor_fields(word):
    """MC68332 CSOR comparison: byte lanes, R/W, wait state field, space."""
    return ((word >> 13) & 3, (word >> 11) & 3,
            (word >> 6) & 15, (word >> 4) & 3)


def check_paths(data):
    # Prove callers, both initialization branches, and ROM-table destinations.
    st.expect(data, 0x20852, "4eb9 00042542")
    ref.require(st.callers(data, 0x42542) == [0x20852], "application caller")
    ref.require(st.callers(data, 0x4FF5C) == [0x42546], "SIM initialization caller")
    st.expect(data, 0x42546, "4eb9 0004ff5c")
    st.expect(data, 0x50094, "0cb9 4145442a 00094000 6710")
    st.expect(data, 0x500F0, "4e75")
    st.expect(data, 0x20A6, "11f9 0000236e fa19 4e75")
    ref.require(st.longword(data, 0x41C) == 0x20A6, "boot callback pointer")
    # Application shadow initialized on the selected startup branch.
    st.expect(data, 0x42562, "4a00 670c")
    st.expect(data, 0x42572, "4238 9d54 4238 9d55 4eb9 000661bc 11f9 00023290 9d61")
    st.expect(data, 0x42640, "0038 0040 9d61 11f8 9d61 fa19")
    st.expect(data, 0x42670, "4eb9 00047d7e")
    st.expect(data, 0x47D86, "08b8 0007 fc1a 0038 0080 9d61 11f8 9d61 fa19")
    st.expect(data, 0x6340A, "4eb9 0006320c 4eb9 000601e0")
    st.expect(data, 0x601E4, "227c 0002b372")
    st.expect(data, 0x60202, "4eb9 00064e64")
    st.expect(data, 0x2B392, "4243 162c 0004 2270 35b0 00023346 4ed1")
    ref.require(st.longword(data, 0x23346) == 0x2B3A2, "descriptor selector 0")
    st.expect(data, 0x2B3A2, "0038 0080 9d61 1038 9d61 11c0 fa19 6000 0b1e")
    ref.require(st.callers(data, 0x4E418) == [0x426D2, 0x4827A], "PF5 routine callers")
    st.expect(data, 0x4E4BE, "1238 9d51 677e 4a38 9d5a 662c")
    st.expect(data, 0x4E4F6, "0c38 00ff 8804 673e 2038 9d6c b0b8 9d56 653a")
    pulse = "7020 4600 c038 9d61 11c0 9d61 11c0 fa19 7005 4eb9 0006619e 0038 0020 9d61 11f8 9d61 fa19"
    for pc in (0x4E4D0, 0x4E516):
        st.expect(data, pc, pulse)
    st.expect(data, 0x6619E, "0c40 0003 6308 5340 4e71 5340 66fa 4e75")
    ref.require(st.callers(data, 0x5F2DC) == [0x3781A], "PF3 routine caller")
    st.expect(data, 0x5F340, "1838 b470 6708 08f8 0003 9d61 6006 "
                           "08b8 0003 9d61 11f8 9d61 fa19 4e5e 4e75")
    st.expect(data, 0x4961C, "0838 0003 9d61")  # reads bit 3; no modification here


def check_operand_screen(data):
    # Census of aligned literal occurrences, NOT of indirect/computed accesses.
    # Include adjacent lanes so a word starting at the even address is visible.
    addresses = set(range(0xFA18, 0xFA20)) | set(range(0xFA43, 0xFA50)) | {0x9D61}
    for a in sorted(addresses):
        ref.require(list(st.hits(data, a)) == REGISTER_HITS.get(a, []),
                    f"review flash-control operand {a:04X}")
        for high in (0x00FF0000, 0xFFFF0000):
            ref.require(not list(st.hits(data, high | a, 4)),
                        f"review long flash-control operand {high | a:08X}")
    # Two aligned lookalikes in the register census.
    st.expect(data, 0x2498C, "6600 fa1c")
    st.expect(data, 0x3E2E0, "41f9 0000fa4a 7410 4eb9 00065300")


def extract(data):
    ref.require(len(data) == ref.SIZE, "expected a raw 524288-byte image")
    ref.require(hashlib.sha256(data).hexdigest() == ref.SHA,
                "different image; do not apply the donor map")
    check_paths(data)
    check_operand_screen(data)
    rows = []

    def add(stage, pc, reg, width, source, value=None, effect="", condition=""):
        rows.append(dict(stage=stage, pc=ref.addr(pc),
                         bus24=ref.addr(0xFF0000 | reg), register=REGS[reg],
                         bits=width, source=source,
                         value="" if value is None else f"0x{value:0{width//4}X}",
                         shadow_effect=effect, condition=condition))

    def table_move(stage, pc, source, reg, width, expected, condition=""):
        op = 0x11F9 if width == 8 else 0x31F9
        st.expect(data, pc, f"{op:04x} {source:08x} {reg:04x}")
        value = int.from_bytes(data[source:source+width//8], "big")
        ref.require(value == expected, "unexpected table value at " + ref.addr(source))
        add(stage, pc, reg, width, ref.addr(source), value, condition=condition)

    for pc, reg, value in BOOT:
        st.expect(data, pc, f"31fc {value:04x} {reg:04x}")
        add("reset", pc, reg, 16, "immediate", value)
    table_move("boot_callback", 0x20A6, 0x236E, 0xFA19, 8, 0x88,
               "pointer at 0x00041C; execution not established")
    for pc, source, reg, width, val in APP:
        table_move("application_init", pc, source, reg, width, val)
    for pc, source, reg, width, val in FALLBACK:
        table_move("application_fallback", pc, source, reg, width, val,
                   "longword at 0x094000 differs from 0x4145442A")
    table_move("shadow_init", 0x42580, 0x23290, 0x9D61, 8, 0x28,
               "0x051C90 returns D0.B equal to zero")
    for pc, source, effect, condition in PORT_UPDATES:
        add("application_port", pc, 0xFA19, 8, source, effect=effect, condition=condition)
    return {"flash_accesses.csv": ref.table(rows)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    parser.add_argument("--emit", type=Path, help="write reports into a new directory")
    args = parser.parse_args()
    try:
        reports = extract(args.image.read_bytes())
        if args.emit:
            args.emit.mkdir(parents=True, exist_ok=False)
            for name, content in reports.items():
                (args.emit / name).write_bytes(content.encode())
        else:
            for name, content in reports.items():
                ref.require((ref.ROOT / name).read_text(encoding="utf-8") == content, "stale " + name)
        print("Verified OS 16263425 flash-control initialization and 10 literal PORTF0 write sites.")
    except (OSError, ValueError) as exc:
        sys.exit(str(exc))


if __name__ == "__main__":
    main()
