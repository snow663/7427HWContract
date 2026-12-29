"""OS 16263425 four-input model. Exercise only isolated application routines offline."""
import reference as ref
from replay_serial import Fixture


# Index bits 3..0 are asserted for low levels on C000 bits 2,3,4,1.
BITS = (2, 3, 4, 1)
CODES = (0, 0, 0, 7, 0, 3, 4, 0, 0, 1, 6, 0, 2, 0, 0, 5)
REPORT = (0, 1, 2, 3, 9, 8, 7, 6)
# These are observations after the corresponding instructions, before the
# next routine. Reading these points does not change the startup replay.
STAGES = {0x5F8B6: "sample", 0x5C49A: "decode", 0x4EAFA: "report"}


def observe_point(f, pc):
    stage = STAGES[pc]
    f.stage_count[stage] += 1
    if stage == "sample":
        value = f.read(0xADCC, 4), f.read(0xADC8, 4)
    elif stage == "decode":
        value = f.read(0xADC6),
    else:
        value = f.read(0xA4C0), f.read(0xB37E), f.read(0xA4BE, 2)
    if f.last_stage.get(stage) != value:
        f.last_stage[stage] = value
        f.stage_log.append((f.round, f.read(0x9D6E, 2), stage, value))


def quiet_rows(f):
    ref.require(f.stage_count == {"sample": 513, "decode": 256, "report": 256},
                "four-input task counts")
    ref.require(f.stage_log == [
        (0, 1, "sample", (0x01010101, 0)),
        (1, 2, "report", (0, 0, 0)),
        (1, 2, "decode", (0,)),
        (1, 2, "sample", (0x01010101, 0x01010101)),
        (3, 4, "decode", (5,)),
        (15, 16, "report", (5, 8, 16)),
    ], "unexpected four-input chronology")
    rows = []
    for when, tick, stage, values in f.stage_log:
        r = dict(round=when, tick=tick, stage=stage, candidates="", accepted="",
                 code="", last_code="", report_byte="", last_tick="")
        if stage == "sample":
            r.update(candidates=f"0x{values[0]:08X}", accepted=f"0x{values[1]:08X}")
        elif stage == "decode":
            r.update(code=values[0])
        else:
            r.update(last_code=values[0], report_byte=values[1], last_tick=values[2])
        rows.append(r)
    return rows


def packed(raw):
    return sum((1 - ((raw >> bit) & 1)) << (3 - i) for i, bit in enumerate(BITS))


def channels(index):
    return int.from_bytes(bytes((index >> i) & 1 for i in (3, 2, 1, 0)), "big")


def report_case(f, last, tick, previous, pending, count, expected):
    """Enter after the enclosing prologue and stop at the next independent field."""
    f.cpu.reg_write(f.reg.UC_M68K_REG_A6, 0xFFDF00)
    f.put(0xA4BE, previous, 2)
    f.put(0x9D6E, tick, 2)
    f.put(0xA4C0, last)
    f.put(0xB37E, 0xA5)
    f.put(0xB3AD, pending)
    f.put(0xB3B0, count)
    f.call(0x4EA94, end=0x4EAFA)
    observed = (f.read(0xB37E), f.read(0xA4C0), f.read(0xA4BE, 2),
                f.read(0xB3AD), f.read(0xB3B0))
    ref.require(observed == expected, f"report mismatch {observed} vs {expected}")
    return observed[0]


def exercise(data):
    """Independent synthetic tests. None of these PC visits count as quiet coverage."""
    ref.require(len(data) == ref.SIZE and int.from_bytes(data[0xEFE8:0xEFEA], "big") == 16,
                "time threshold")
    f = Fixture(data)
    rows = []
    for field in range(16):
        raw = field << 1
        index = packed(raw)
        code = CODES[index]
        # Each possible steady previous state is followed by the new input
        # twice. Invert unused bits on the second call as a separate check.
        for old in range(16):
            f.put(0xADC8, channels(old), 4)
            f.put(0xADCC, channels(old), 4)
            f.put(0xC000, raw)
            f.call(0x5F842)
            ref.require(f.read(0xADC8, 4) == channels(old)
                        and f.read(0xADCC, 4) == channels(index), "first sample")
            f.put(0xC000, raw ^ 0xE1)
            f.call(0x5F842)
            ref.require(f.read(0xADC8, 4) == f.read(0xADCC, 4) == channels(index),
                        "second sample")
            f.put(0xADC6, 0xFF)
            f.call(0x5C3EE)
            ref.require(f.read(0xADC6) == code, "code translation")
        result = report_case(f, code ^ 1, 16, 0, 0, 0, (REPORT[code], code, 16, 16, 1))
        report_case(f, code ^ 1, 15, 0, 0, 0, (0xA5, code ^ 1, 0, 0, 0))
        report_case(f, code, 16, 0, 0, 0, (0xA5, code, 0, 0, 0))
        report_case(f, code ^ 1, 8, 0xFFF8, 16, 4, (REPORT[code], code, 8, 16, 4))
        report_case(f, code ^ 1, 17, 0, 2, 255, (REPORT[code], code, 17, 18, 255))
        rows.append(dict(c000_masked=f"0x{raw:02X}", selector=index, code=code,
                         report_byte=result, prior_patterns=16))
    # Change only part of the candidate after the first sample. The two
    # channels that stayed asserted are allowed to settle independently.
    f.put(0xADC8, 0, 4)
    f.put(0xADCC, 0, 4)
    f.put(0xC000, 0)
    f.call(0x5F842)
    f.put(0xC000, 0x06)
    f.call(0x5F842)
    ref.require(f.read(0xADC8, 4) == channels(6), "independent filtering")
    ref.require(not f.writes and f.cpu.mem_read(0, ref.SIZE) == data, "unexpected device or ROM write")
    return rows
