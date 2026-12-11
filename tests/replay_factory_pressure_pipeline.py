"""Compare the frozen pressure/TCC C path with the stock BMHM pipeline."""

from dataclasses import replace
from itertools import product
from pathlib import Path
import csv
import random
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'pseudo-source/tests'))
from slot_rom_replay import IMAGE, compare, word
from transmission_group_replay import Case, memory, seen, stock

BASE = dict.fromkeys(range(0x350), 0) | {
    0x400F: 0x10, 0xD9: 1, 0xD7: 50, 0xB2: 64, 0xB5: 128,
    0xAC: 128, 0xDF: 127, 0xE0: 127,
}


def cases():
    rng = random.Random(0x46B56B)
    yield Case(0xB56B, BASE, 2)
    yield Case(0xB587, BASE, 2)
    entries = (0xB56B, 0xB587, 0xB56B, 0xB587, 0xBCC6, 0xC00B)
    for i in range(4000):
        edits = BASE.copy()
        addresses = (0xB2, 0xD7, 0x9F, 0xAC, 0xB5)
        if i % 4:
            addresses = (0x83, 0x85, 0x86, 0x87, 0x89, 0x8A, 0x8B, 0x8E, 0x8F, 0x91,
                         0x93, 0x98, 0x99, 0x9C, 0x9F, 0xA2, 0xAB, 0xAC, 0xB2, 0xB3,
                         0xB5, 0xD7, 0xDF, 0xE0, 0xE8, 0xEB, 0xEC, 0xEF, 0xF0, 0xF9,
                         0xFA, 0x112, *range(0x13C, 0x148), 0x198, 0x199, 0x148,
                         *range(0x10B, 0x111))
        edits.update({a: rng.randrange(256) for a in addresses})
        edits[0xD9] = i % 4
        if i % 6:
            edits[0xA2] &= 0x27
        if i % 5:
            edits[0x8A] &= ~0x10
        if i % 5 == 3:
            edits[0x8B] = i % 16
        if i % 13 == 0:
            edits[0x111] = 75
        if i % 17 == 0:
            edits[0x400F] = 0x40
        if i % 19 == 0:
            edits[0x400F] = 0x80
        yield Case(entries[i % len(entries)], edits, 3 if i % 9 == 0 else 1)

    for gear, current_range, previous_range, speed, latch in product(
        (0, 1, 2), (1, 0x20, 0x40), (0, 1, 0x20), (0, 31, 32, 33, 62), (0, 2, 0x12, 0x22)
    ):
        edits = {0xD9: gear, 0xA2: current_range, 0xA3: previous_range, 0xD7: speed,
                 0x8E: latch, 0x141: 4, 0x146: 0x7F, 0x5F11: 64, 0x5F12: 64,
                 0x5F0D: 4, 0x5F0F: 4}
        yield Case(0xB587, BASE | edits | word(0xC2, 0x8000))

    for case in (
        Case(0xB56B, BASE),
        Case(0xB56B, BASE | {0x111: 0x60, 0x99: 8}),
        Case(0xB587, BASE | {0xA2: 1, 0xA3: 0, 0xD9: 0, 0xD7: 0}),
    ):
        stock(case)
        for failure in range(1, memory.count + 1):
            yield replace(case, fail=failure)


def check_frozen_switch_difference(binary, image):
    # A synthetic $80 switch scalar exercises a carry-based overflow result.
    # The ROM clears a negative repaired byte; legacy C saturates to +127.
    case = Case(0xB587, BASE | {0xD9: 0, 0x9C: 2, 0x5F21: 0x80, 0x5F2C: 0})
    result = subprocess.run([binary, image], input=case.row() + '\n',
                            text=True, capture_output=True, check=True)
    observed = result.stdout.split()
    expected = stock(case)
    assert 'b00df00' in expected and 'b00e000' in expected
    assert 'b00df00' not in observed and 'b00e081' in observed
    assert 'b00e200' in expected and 'b00e200' in observed
    print('Recorded legacy difference at $B845: headroom writes diverge under synthetic switch scalar.')


def main(binary):
    with tempfile.TemporaryDirectory() as temp:
        image = Path(temp) / 'bmhm.bin'
        image.write_bytes(IMAGE)
        compare(binary, str(image), stock, cases(), 'scheduled pressure/TCC and component entries')
        check_frozen_switch_difference(binary, image)
    with (ROOT / 'maps/structure/factory_global_instructions.csv').open() as stream:
        pressure = {int(row['pc'], 16) for row in csv.DictReader(stream)
                    if 'B56B' <= row['pc'] <= 'B88C'}
    # These overflow tails have directed native fixtures.
    missing = {0xB688, 0xB68A, 0xB7F8, 0xB7FA, 0xB85A, 0xB85C}
    assert pressure - seen <= missing, sorted(pressure - seen)
    print(f'{len(pressure & seen)}/{len(pressure)} wrapper/main starts in joined C/ROM replay.')


if __name__ == '__main__':
    main(sys.argv[1])
