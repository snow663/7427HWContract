#!/usr/bin/env python3
"""Generate the simulation-only native 7427 bootstrap image deterministically."""
from pathlib import Path
from hashlib import sha256
import argparse
import csv
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from manual_idle_asm import assemble  # strict reviewed subset with decoder check

NAME = '7427_base_v0.1_sim'
STOCK_SHA = '6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004'

def digest(data):
    return sha256(data).hexdigest()

def ihex_record(address, typ, data):
    record = bytes([len(data), address >> 8, address & 255, typ]) + data
    return ':' + (record + bytes([-sum(record) & 255])).hex().upper()

def generate():
    asm = assemble(HERE / 'base.asm')
    sym = asm.symbols
    memory = dict(asm.memory)
    assert set(memory) == set(range(0x7100, sym['CODE_END']))
    with (HERE / 'vectors.csv').open(newline='') as f:
        vectors = list(csv.DictReader(f))
    assert [int(row['address'],16) for row in vectors] == list(range(0xffc0,0x10000,2))
    with (ROOT / 'maps/structure/factory_global_vectors.csv').open(newline='') as f:
        stock = {r['vector_address']:r for r in csv.DictReader(f)}
    for row in vectors:
        if row['address'] in stock:
            r = stock[row['address']]
            assert (row['factory_name'],row['factory_target']) == (r['name'],r['target'])
        else:
            assert row['factory_name']=='reserved' and not row['factory_target']
        a, target = int(row['address'],16), sym[row['baseline_symbol']]
        assert target in asm.instructions
        memory[a], memory[a+1] = divmod(target,256)
    image = bytearray([255]) * 65536
    for a, v in memory.items():
        image[a] = v
    # Sparse addressed HEX deliberately excludes all unrepresented locations.
    records = []
    for start,end in [(0x7100,sym['CODE_END']),(0xffc0,0x10000)]:
        for a in range(start,end,16):
            records.append(ihex_record(a,0,bytes(image[a:min(a+16,end)])))
    records.append(ihex_record(0,1,b''))
    hex_file = ('\n'.join(records)+'\n').encode()
    file_inputs = ('base.asm','vectors.csv','io_allocation.csv','board_io_candidates.csv','build_baseline.py','verify_baseline.py')
    manifest = {
        'target': 'GM 16197427 native 7427',
        'status': 'simulation only; no board, vehicle, or programming authorization',
        'factory_reference_sha256': STOCK_SHA,
        'binary_sha256':digest(image),
        'intel_hex_sha256':digest(hex_file),
        'binary_length':len(image),
        'rom_window':'4000-FFFF; 0000-3FFF is container padding, never runtime contents',
        'code_start':'7100',
        'code_end_exclusive':f"{sym['CODE_END']:04X}",
        'code_bytes':sym['CODE_END']-0x7100,
        'vector_bytes':64,
        'fill':'FF',
        'symbols':{k:f'{v:04X}' for k,v in sym.items()},
        'instruction_count':len(asm.instructions),
        'inputs_sha256':{p:digest((HERE/p).read_bytes()) for p in file_inputs},
        'assembler_sha256':digest((ROOT/'tools/manual_idle_asm.py').read_bytes()),
        'decoder_sha256':digest((ROOT/'tools/factory_rom_decode.py').read_bytes()),
        'factory_vector_map_sha256':digest((ROOT/'maps/structure/factory_global_vectors.csv').read_bytes()),
        'cpu_fixture_sha256':digest((ROOT/'hac31_romsim/romsim/hc11_core.py').read_bytes()),
        'timer_fixture_sha256':digest((ROOT/'hac31_romsim/romsim/devices.py').read_bytes()),
        'scope':'CPU configuration, disabled serial/SPI and timer pin actions, OC3 timebase, REF observation, vector dispositions. No external I/O, calibration, or engine control.',
    }
    return {NAME+'.bin':bytes(image),NAME+'.hex':hex_file,'build_manifest.json':(json.dumps(manifest,indent=2,sort_keys=True)+'\n').encode()}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check',action='store_true',help='compare recorded image, HEX, manifest')
    args=parser.parse_args()
    for name,data in generate().items():
        path = HERE / name
        if args.check:
            if not path.exists() or path.read_bytes()!=data:
                raise SystemExit(f'FAIL: {name} does not reproduce')
        else:
            path.write_bytes(data)
        print(f'{name}: {len(data)} bytes, sha256 {digest(data)}')

if __name__=='__main__':
    main()
