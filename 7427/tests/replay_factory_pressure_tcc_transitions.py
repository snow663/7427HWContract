"""Replay retained BMHM pressure shape and TCC apply/release paths."""

from dataclasses import replace
from itertools import product
from pathlib import Path
import sys
import tempfile

from replay_factory_pressure_pipeline import BASE, Case, word
from slot_rom_replay import IMAGE, ROM, compare, decode, successors
from transmission_group_replay import edges, memory, seen, stock


def curve(start, value):
    return dict.fromkeys(range(start, start + 17), value)


def shaping_cases():
    for gear, age, ratio, latched, reason in product(
        (1, 2, 3), (0, 1, 7, 14), (0, 0x1000, 0x4000, 0x7FFF, 0xFFFF), (0, 1), (0, 0x10)
    ):
        yield Case(0xBCC6, BASE | {0x8E: 1, 0x8F: latched, 0x91: reason,
                                   0xD9: gear, 0xDB: age} | word(0xF9, ratio), 3)
    for gear, ratio, age, delay, seed, rate, held in product(
        (1, 3), (0x1000, 0x7000), (1, 20), (0, 32), (0, 255), (0, 255), (0, 1)
    ):
        col = 2 * (gear - 1)
        edits = {
            0x8E: 1, 0x8F: held, 0xD9: gear, 0xDB: age, 0x13C: 8,
            0x13D: 2, 0x5F2C + gear: 0xFF,
        } | word(0xF9, ratio) | word(0x13E, 0x7FFF if rate else 0x8000)
        edits |= word(0x5F19 + col, 0x9000) | word(0x5F1D + col, 0x2000)
        for table, value in ((0xBE37, 0x40), (0xBE3D, rate), (0xBE43, rate),
                             (0xBE49, delay), (0xBE55, seed)):
            edits |= curve(ROM.word(table + col), value)
        edits |= curve(0x6864, 4) | curve(0x6787, delay)
        yield Case(0xBCC6, BASE | edits, 2)

    for changes in (
        {0x98: 4}, {0xA2: 0x10}, {0x83: 1}, {0x83: 8}, {0xD9: 0},
        {0xD9: 1, 0x91: 0x10}, {0xD9: 1, 0xF9: 0xFF},
        {0xD9: 3, 0x13C: 0},
    ):
        yield Case(0xBCC6, BASE | {0x8E: 1, 0x5F2D: 254, 0x5F2F: 254} | changes)
    late = BASE | {0x8E: 1, 0xD9: 3, 0x13C: 8, 0x5F2F: 254, 0xDB: 20}
    yield Case(0xBCC6, late | curve(0x6864, 4) | curve(0x6787, 0)
               | curve(ROM.word(0xBE4D), 32))
    yield Case(0xBCC6, late | {0x13C: 250} | curve(0x6864, 4) | curve(0x6787, 32))
    yield Case(0xBCC6, BASE | {0x8E: 1, 0x5F2D: 254}
               | word(0xF9, 0x1000) | word(0x5F19, 0x9000) | word(0x5F1D, 0x0800)
               | curve(ROM.word(0xBE37), 0x40))


def tcc_cases():
    base = BASE | word(0x129, 0x9000) | word(0x12B, 0x1800)
    for request, phase, command, slip, rate, selector in product(
        (0, 2, 4, 6), (0, 0x10, 0x40, 0x60), (0x0100, 0x40FF, 0x9000, 0xFFFF),
        (0, 0x0100, 0xFFFF), (0, 1, 255), (0, 1)
    ):
        edits = base | {0x8B: request, 0x89: phase, 0x110: rate, 0x7F: selector,
                        0x10B: 0x60, 0x10C: 0x60, 0x10F: 0x60, 0xE7: 1,
                        0xF6: 0xFD} | word(0x126, command) | word(0xED, slip)
        yield Case(0xC00B, edits, 3)
    for hot, hold, held, timer in product((0, 2), (0, 0x80), (0, 0x40), (0, 1, 2)):
        yield Case(0xC00B, base | {0x87: hot, 0x8B: 4 | hold | held, 0x89: 0x60,
                                  0x10F: 0x60} | word(0x11F, timer) | word(0x121, 2), 3)
    for age, slip, phase, cold, limits in product(
        (0, 2, 3), (0, 0xFFFF), (0, 0x40), (0, 1), (0, 2)
    ):
        yield Case(0xC00B, base | {0x8B: 2, 0x89: 0x10, 0x8A: phase, 0x18E: cold,
                                  0x10D: limits, 0x10E: limits, 0x12D: age}
                   | word(0x126, 0x8000) | word(0xED, slip), 3)
    for gear, shift, dwell, correction, interval in product(
        (2, 3), (0, 1), (0, 1), (0x7F, 0x80), (0, 1)
    ):
        yield Case(0xC00B, base | {0x8B: 4, 0x89: 0x60, 0x83: shift, 0xA2: 4,
                                  0xD9: gear, 0xEA: dwell, 0xF5: dwell, 0xE9: correction,
                                  0x6E4C: interval, 0x6E4D: correction, 0x6E50: correction,
                                  0x6E51: interval, 0xF6: 255, 0x10F: 0xFF, 0x110: 0}
                   | word(0xED, 0xFFFF), 3)

    yield Case(0xC00B, base | {0x8A: 0x10, 0x8B: 6} | word(0x126, 0x9876))
    approach = base | {0x8B: 4, 0x89: 0x40, 0x10B: 0x40, 0x10C: 0,
                       0xE7: 5, 0x110: 1} | word(0x126, 0x5000)
    yield Case(0xC00B, approach | word(0xED, 0x80) | word(0x6ADB, 0x80)
               | word(0x6AD9, 0x80), 3)
    yield Case(0xC00B, base | {0x8B: 4, 0x89: 0x60, 0x83: 1, 0xA2: 0})
    yield Case(0xC00B, base | {0x8B: 4, 0x89: 0x60} | curve(0x6E3B, 0)
               | word(0x12B, 0xFFFF) | word(0x129, 0xFFFF))
    tables = {0x7F: 1}
    for table in (0xC35E, 0xC3A2, 0xC380, 0xC3C4):
        tables |= word(table + 4, 0x6200)
    yield Case(0xC00B, approach | tables | curve(0x6200, 32) | {0x110: 0})
    yield Case(0xC00B, base | tables | curve(0x6200, 32) | {0x8B: 2, 0x89: 0x10}
               | word(0x126, 0x8000))


def failed_writes():
    shape = BASE | {0xD9: 1, 0x8E: 1, 0x5F2D: 255, 0xDB: 7} | word(0xF9, 0x1000)
    shape |= word(0x5F19, 0x9000) | curve(ROM.word(0xBE37), 0x40)
    tcc = BASE | word(0x129, 0x9000) | word(0x12B, 0x1800) | word(0x126, 0x8000)
    for case in (
        Case(0xBCC6, shape),
        Case(0xC00B, tcc | {0x8B: 0x84} | word(0x121, 2)),
        Case(0xC00B, tcc | {0x8B: 4, 0x89: 0x60, 0x10F: 0x60}),
        Case(0xC00B, tcc | {0x8B: 2, 0x89: 0x40, 0x10C: 0xC0, 0x10E: 4, 0x110: 16}
             | word(0xED, 0xFFFF)),
    ):
        stock(case)
        for failure in range(1, memory.count + 1):
            yield replace(case, fail=failure)


def check_coverage(start, end, missing_starts, missing_edges):
    starts, branches = set(), set()
    pc = start
    while pc < end:
        instruction = decode(ROM.read, pc)
        starts.add(pc)
        targets = list(successors(instruction))
        if len(targets) == 2 and instruction.op not in ('JSR', 'BSR'):
            branches.update((pc, target) for target, _ in targets)
        pc = instruction.next_pc
    assert pc == end
    assert starts - seen == missing_starts, sorted(starts - seen)
    assert branches - edges == missing_edges, sorted(branches - edges)
    print(f'${start:04X} reached {len(starts & seen)}/{len(starts)} starts '
          f'and {len(branches & edges)}/{len(branches)} static conditional outcomes.')


def main(binary):
    with tempfile.TemporaryDirectory() as directory:
        image = Path(directory) / 'bmhm.bin'
        image.write_bytes(IMAGE)
        compare(binary, image, stock, shaping_cases(), 'retained pressure shaping')
        compare(binary, image, stock, tcc_cases(), 'retained TCC command')
        compare(binary, image, stock, failed_writes(), 'transition write failure prefixes')
    check_coverage(0xBCC6, 0xBE37, set(), set())
    # The increment at C034 follows an unsigned 011F < 0121 comparison,
    # so entry D is at most FFFE and adding one cannot carry.
    check_coverage(0xC00B, 0xC271, {0xC039}, {(0xC037, 0xC039)})


if __name__ == '__main__':
    main(sys.argv[1])
