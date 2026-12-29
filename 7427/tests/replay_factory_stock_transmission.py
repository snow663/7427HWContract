"""Build and replay the stock transmission corrections over the frozen C library."""
import argparse
from itertools import product
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from replay_factory_pressure_pipeline import BASE, Case, cases, compare, stock
from test_factory_interrupt_contracts import BoundaryReplay, EVIDENCE, recorded_rom
from test_factory_nonelectronic_tcc_handoff import NonelectronicTccHandoffTests

ROOT = Path(__file__).resolve().parents[1]
PATCH = ROOT / 'Semantically structured pseudo-source/runtime/stock-transmission.patch'
LEGACY = ROOT / 'pseudo-source'
REPLACEMENTS = ('resident_pressure_main', 'tcc_non_electronic')


def build(library, scratch):
    cc = [os.environ.get('CC', 'cc'), '-std=c11', '-O2', '-Wall', '-Wextra',
          '-Wpedantic', '-Werror', '-I', str(LEGACY / 'include'),
          '-I', str(LEGACY / 'src/transmission')]
    staged = scratch / 'pseudo-source/src/transmission'
    staged.mkdir(parents=True)
    for name in REPLACEMENTS:
        shutil.copyfile(LEGACY / 'src/transmission' / f'{name}.c', staged / f'{name}.c')
    subprocess.run(['patch', '--batch', '--fuzz=0', '-p1', '-d', str(scratch), '-i', str(PATCH)],
                   check=True)
    objects = []
    for name in REPLACEMENTS:
        target = scratch / f'{name}.o'
        subprocess.run(cc + ['-c', str(staged / f'{name}.c'), '-o', str(target)], check=True)
        objects.append(str(target))

    sources = (ROOT / 'tests/factory_pressure_replay.c',
               ROOT / 'tests/factory_stock_transmission.c',
               LEGACY / 'tests/tcc_non_electronic_rom_test.c')
    for source in sources:
        subprocess.run(cc + [str(source), *objects, str(library), '-o', str(scratch / source.stem)],
                       check=True)


def joined(binary, image, entry, edits):
    line = f'{entry:x} {len(edits)} ' + ' '.join(f'{a} {v}' for a, v in edits.items())
    fields = subprocess.check_output([binary, image], input=line + '\n', text=True).split()
    assert fields[0] == '0', (entry, fields[0])
    events = [(kind, int(address, 16), int(value, 16))
              for kind, address, value in (item.split(':') for item in fields[2:])]
    return bytes.fromhex(fields[1]), events


def fixture(rom, edits):
    replay = BoundaryReplay(rom)
    for address, value in edits.items():
        replay.memory.mem[address] = value
    return replay


def matching_ram(actual, expected):
    observed = actual[:0x3c0] + actual[0x400:]
    native = expected[:0x3c0] + expected[0x400:len(actual)]
    assert observed == native, [(hex(i), x, y) for i, (x, y) in enumerate(zip(actual, expected))
                                if x != y and not 0x3c0 <= i < 0x400]


def verify_adaa(binary, image, rom):
    template = BoundaryReplay(rom)
    seed = NonelectronicTccHandoffTests()
    seed.rom = rom
    f = seed.fixture()
    # An unlocked lower bound rejects speed 60. The locked curve also rejects
    # it through the RPM threshold. Both fresh samples are needed to qualify.
    f.memory.mem[0x5164] = 90
    f.memory.mem[0x5162] = 200
    edits = {a: y for a, (x, y) in enumerate(zip(template.memory.mem, f.memory.mem)) if x != y}
    f.cpu._push16(0x7000)
    f.run(0xADAA, 0xAE0C)
    f.memory.mem[0x89] = 0x20
    f.run(0xAE0C, 0xAE1F)
    f.memory.mem[0x89] = 0
    f.run(0xAE1F, 0x7000)
    state, events = joined(binary, image, 0xADAA, edits)
    assert [(kind, a, v) for kind, a, v in events if kind == 'R8' and a == 0x89][:3] == [
        ('R8', 0x89, 0), ('R8', 0x89, 0x20), ('R8', 0x89, 0)]
    assert ('R8', 0x5165, 30) in events and ('R8', 0x5163, 30) in events
    assert state[0x853] == 0
    matching_ram(state, f.memory.mem)


def verify_ae85(binary, image, rom):
    calls = (0xAEA4, 0xB018, 0xB089, 0xC483, 0xB1F0, 0xB23C, 0xB2C9, 0xB2ED, 0xF781, 0xF64E)
    count = 0
    for session, age, service, switches in product((0, 1, 2, 3), (0, 198, 199, 255),
                                                    (0, 0x18), (0, 0xad)):
        edits = {0x42: session, 0x367: age, 0x3b: service, 0x4d: switches,
                 0xA5: 128, 0xA9: 100, 0x93: 0xff, 0x90: 0xa5,
                 0x391: 0x40, 0x38e: 1, 0x399: 4}
        f = fixture(rom, edits)
        f.call(0xAE85)
        assert tuple(pc for pc in f.trace if pc in calls) == calls
        actual, events = joined(binary, image, 0xAE85, edits)
        matching_ram(actual, f.memory.mem)
        writes = [(a, value) for kind, a, value in events if kind == 'W8' and a == 0x302d]
        assert writes == [(a, value) for _, a, value, _ in f.memory.events if a == 0x302d]
        count += 1
    print(f'{count} complete AE85 prefix, expiry and service replays passed.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path, help='compiled frozen pcm_pseudo_source static library')
    args = parser.parse_args()
    rom = recorded_rom(json.loads(EVIDENCE.read_text()))
    with tempfile.TemporaryDirectory(prefix='stock-transmission-') as directory:
        scratch = Path(directory)
        build(args.library.resolve(), scratch)
        image = scratch / 'bmhm.bin'
        image.write_bytes(bytes(BoundaryReplay(rom).memory.mem))
        pressure = str(scratch / 'factory_pressure_replay')
        edges = (Case(0xB587, BASE | {0xD9: 0, 0x9C: 2, 0x5F21: scalar, 0x5F2C: 0})
                 for scalar in range(256))
        compare(pressure, str(image), stock, edges, 'switch scalar headroom edges')
        compare(pressure, str(image), stock, cases(), 'corrected pressure and TCC pipeline')

        binary = str(scratch / 'factory_stock_transmission')
        for flags in (0x10, 0x40, 0x80, 0xc0):
            edits = BASE | {0x400f: flags, 0xd9: 0, 0x9c: 2, 0x5f21: 0x80, 0x5f2c: 0}
            f = fixture(rom, edits)
            f.call(0xB56B)
            state, _ = joined(binary, str(image), 0xB56B, edits)
            matching_ram(state, f.memory.mem)
        print('Four pressure wrapper option profiles matched.')
        verify_adaa(binary, str(image), rom)
        print('ADAA changing-lock witness matched at both live selectors.')
        verify_ae85(binary, str(image), rom)
        subprocess.run(['python3', str(LEGACY / 'tests/compare_tcc_non_electronic_rom.py'),
                        str(scratch / 'tcc_non_electronic_rom_test')], check=True)


if __name__ == '__main__':
    main()
