"""Read-only evidence extraction for the single identified Black Box donor."""
from collections import Counter
from pathlib import Path
import argparse
import csv
import hashlib
import io
import json
import struct
import sys

ROOT = Path(__file__).resolve().parent
IMAGE = "BlackBox_512KiB_16263425.bin"
SHA = "96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc"
SIZE = 0x80000


def require(test, why):
    if not test:
        raise ValueError(why)


def addr(n):
    return f"0x{n:06X}"


def table(rows):
    out = io.StringIO()
    writer = csv.DictWriter(out, fieldnames=rows[0], lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
    return out.getvalue()


def short_accesses(data):
    """Selected instructions only. Retain the full sign-extended CPU address."""
    rows = []

    def access(path, pc, operation, bits, operand, source="", value=None):
        ea = struct.unpack_from(">h", data, operand)[0] & 0xFFFFFFFF
        rows.append(dict(path=path, pc=addr(pc), access=operation, bits=bits,
                         cpu_ea=f"0x{ea:08X}", source=source,
                         value="" if value is None else f"0x{value:0{bits // 4}X}"))

    for pc in range(0x800, 0x830, 6):
        op, immediate = struct.unpack_from(">HH", data, pc)
        require(op == 0x31FC, "expected immediate word write at " + addr(pc))
        access("reset", pc, "write", 16, pc + 4, "immediate", immediate)
    for pc in range(0x20808, 0x20848, 8):
        op, src = struct.unpack_from(">HI", data, pc)
        require(op in (0x31F9, 0x21F9), "unexpected startup move at " + addr(pc))
        bits = 16 if op == 0x31F9 else 32
        value = struct.unpack_from(">H" if bits == 16 else ">I", data, src)[0]
        access("application_start", pc, "write", bits, pc + 6, addr(src), value)
    access("boot_v25", 0x2094, "read", 8, 0x2096)
    access("boot_v25_bit3_set", 0x13B0, "write", 16, 0x13B6, "0x0024CA", 0xE000)
    access("app_v25", 0x49BCE, "read", 8, 0x49BD0)
    access("app_v25_bit3_set", 0x49BE0, "write", 8, 0x49BE4, "immediate", 1)
    for pc in (0x651F8, 0x651FE, 0x65204, 0x6520A, 0x65210, 0x65216):
        op, k = struct.unpack_from(">HH", data, pc)
        if op == 0x11FC:
            access("sub_651F8", pc, "write", 8, pc + 4, "immediate", k)
        else:
            how = {0x08F8: "set_bit", 0x08B8: "clear_bit"}[op]
            access("sub_651F8", pc, "read_modify_write", 8, pc + 4, f"{how}_{k}")
    access("app_v25_bit3_set", 0x49BFA, "write", 16, 0x49BFE, "0x023B54 via -4(A6)", 0xE000)
    return rows


def directory(data):
    """Seven pairs of inclusive offsets. Segment 6 carries vehicle-specific data."""
    rows = []
    for slot in range(7):
        index = 0x2000C + 8 * slot
        lo, hi = struct.unpack_from(">II", data, index)
        require(lo % 2 == 0 and hi % 2 == 1 and lo + 9 <= hi < len(data),
                f"invalid extent in pair {slot + 1}")
        number = struct.unpack_from(">H", data, lo + 2)[0]
        require(number == slot + 1, f"unexpected header number in pair {slot + 1}")
        # Arithmetic observation only. No repair, patching or authorization checks.
        total = sum(x[0] for x in struct.iter_unpack(">H", data[lo:hi + 1])) & 0xFFFF
        require(total == 0, f"nonzero 16-bit word sum in segment {number}")
        # Never export the identity payload, prefix, suffix or a per-VIN hash.
        ident = "" if number == 6 else struct.unpack_from(">I", data, lo + 4)[0]
        rows.append(dict(segment=number, pair_at=addr(index), start=addr(lo),
                         end_inclusive=addr(hi), size=hi + 1 - lo,
                         id_at_plus_4=ident, word_sum_mod_65536=total))
    require(rows[0]["id_at_plus_4"] == 16263425, "unexpected OS ID")
    spans = sorted((int(r["start"], 16), int(r["end_inclusive"], 16)) for r in rows)
    require(all(a[1] < b[0] for a, b in zip(spans, spans[1:])), "overlapping extents")
    return rows


def extract(data):
    require(len(data) == SIZE, "expected a raw 524288-byte image")
    sha = hashlib.sha256(data).hexdigest()
    require(sha == SHA, "different image; do not apply the donor map")
    def u32(pos):
        return struct.unpack_from(">I", data, pos)[0]

    def u16(pos):
        return struct.unpack_from(">H", data, pos)[0]

    def code(pos, pattern):
        require(data.startswith(bytes.fromhex(pattern), pos), "unexpected encoding at " + addr(pos))

    segments = directory(data)
    reset = u32(4)
    code(0x830, "2e79 00000000")
    code(0x08B0, "4ef9")
    entry = u32(0x08B2)
    code(entry, "9dce 2e79")
    code(entry + 0x48, "207c")
    code(entry + 0x4E, "4e7b 8801")
    base = u32(entry + 0x4A)
    require(base == u32(entry + 4) == 0x40000, "A7 source and VBR base do not match")
    vectors = [struct.unpack_from(">256I", data, off) for off in (0, base)]
    boot, app = vectors
    require(boot[:2] == (0xFFA000, 0x800) and app[:2] == (0xFFBA00, 0x800),
            "unexpected stack pointer or reset slot")
    code(0xA50, "4e70 4efa fdac")
    code(0x56C2E, "4e70 4ef9 00020800")
    common = [Counter(v[2:]).most_common(1)[0] for v in vectors]
    vector_rows = []
    for i, (b, a) in enumerate(zip(boot, app)):
        label = {0: "initial_sp", 1: "reset_pc", 5: "divide_by_zero",
                 25: "level_1_autovector", 39: "trap_7"}.get(i, "")
        if i >= 2:
            require(all(v % 2 == 0 and v < SIZE for v in (a, b)), "unexpected vector")
        vector_rows.append(dict(slot=i, offset=addr(i * 4), architectural_role=label,
                                boot_value=addr(b), application_value=addr(a),
                                changed=int(b != a)))
    # Four vector stubs load A0 and converge at a common indirect call.
    routes = []
    for slot in (25, 65, 87, 90):
        off = app[slot]
        code(off, "007c0700 48e7fffe 4267 207c")
        fn = u32(off + 12)
        target = off + 16
        if slot != 65:
            code(target, "60")
            target += 2 + struct.unpack_from("b", data, target + 1)[0]
        require(target == 0x56BC6, "unexpected convergence")
        routes.append(dict(slot=slot, stub=addr(off), a0=addr(fn), shared=addr(target)))
    code(0x56C00, "4e90 4a5f 6704 2c5f 4e75 4cdf7fff 4e73")
    require({int(x["a0"], 16) for x in routes} ==
            set(struct.unpack_from(">4I", data, 0x56C10)), "callback list mismatch")
    # Verify the shared short absolute operand and both bit tests.
    code(boot[25] + 8, "4eb9 0000208e")
    code(0x2094, "10389000 46df 4e75")
    code(0x13A4, "1d40fffc 082e0003fffc 670c 31f9000024ca9000")
    code(0x49BCE, "10389000 46df 1d40fffa 082e0003fffa 6726")
    code(0x49BE0, "11fc0001b2fc 40e7 007c0700")
    code(0x49BEC, "3d7900023b54fffc 4eb9000651f8 31eefffc9000")
    code(0x651F8, "11fc0055fa27 11fc00aafa27 08f800078806 08b800078806 "
                  "11fc0050c006 11fc00a0c006 4e75")
    require(u16(0x24CA) == u16(0x23B54) == 0xE000, "source words differ")
    code(0x20852, "4eb900042542 4a7900023bbe 6706 4eb900066344 247900023bba 4e92")
    code(0x6340A, "4eb90006320c 4eb9000601e0")
    summary = dict(
        file=IMAGE, sha256=sha, bytes=len(data), endian="big", os_id=u32(0x20004),
        os_id_offset=addr(0x20004), tag=data[0x23B82:0x23B88].decode("ascii"),
        boot_sp=addr(boot[0]), reset_pc=addr(reset), application_entry=addr(entry),
        application_sp=addr(app[0]), application_vbr=addr(base),
        vector_changes=sum(r["changed"] for r in vector_rows),
        most_common_vectors=[dict(table=addr(off), value=addr(v), count=n)
                             for off, (v, n) in zip((0, base), common)],
        directory_bytes_covered=sum(r["size"] for r in segments),
        startup_flag_word=addr(u16(0x23BBE)), startup_indirect_target=addr(u32(0x23BBA)),
        callbacks=routes)
    return {"reference.json": json.dumps(summary, indent=2) + "\n",
            "segments.csv": table(segments), "vectors.csv": table(vector_rows),
            "accesses.csv": table(short_accesses(data))}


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
                (args.emit / name).write_bytes(content.encode())
        else:
            for name, content in reports.items():
                require((ROOT / name).read_text(encoding="utf-8") == content, "stale " + name)
        print("Verified OS 16263425, 7 extents, both vector tables and 4 dispatcher paths.")
    except (OSError, ValueError) as e:
        sys.exit(str(e))


if __name__ == "__main__":
    main()
