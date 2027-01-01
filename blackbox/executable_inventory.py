"""Reproduce the wider OS 16263425 rooted code scan and byte partition.

Counts static instruction intervals, not semantic completion or runtime
reachability. Low directory segments are provisionally excluded from the
code denominator; every other unresolved byte remains in that denominator.
No donor bytes are emitted.
"""
import argparse
from collections import Counter, defaultdict, deque
import csv
import hashlib
import itertools
import json
from pathlib import Path
import struct

import disassemble as atlas
import transfers as transfer

ROOT=Path(__file__).resolve().parent
ROM_SHA=atlas.ref.SHA
NUM=transfer.num
UNKNOWN, CODE, STRUCTURE, FILL, LOW=range(5)
KINDS={UNKNOWN:'unclassified',CODE:'decoded_code',STRUCTURE:'known_structure',
       FILL:'fill_pattern',LOW:'low_directory_segment'}

def inventory(data):
    assert len(data)==524288 and hashlib.sha256(data).hexdigest()==ROM_SHA
    profile=json.loads((ROOT/'disassembly/16263425.json').read_text())
    assert profile['sha256']==ROM_SHA
    old=transfer.old_listing()
    mask=bytearray(len(data))
    for a,(_,n) in old.items():
        assert not any(mask[a:a+n])
        mask[a:a+n]=bytes([CODE])*n
    def exclude(a,z,kind):
        assert 0<=a<z<=len(data) and CODE not in mask[a:z],(a,z)
        # Directory/fill classification takes precedence over nested tables.
        for i in range(a,z):
            if mask[i]==UNKNOWN:mask[i]=kind
    fill=[(0x24dc,0x3ffa,b'\0'),(0x4000,0x8000,b'\xff'),
          (0x1491c,0x20000,b'\x4a\xfc'),
          (0x66f14,0x7fffe,b'\0'),(0x7fffe,0x80000,b'\x4a\xfc')]
    for a,z,pattern in fill:
        assert data[a:z]==pattern*((z-a)//len(pattern))
        exclude(a,z,FILL)
    for row in atlas.ref.directory(data):
        if int(row['segment'])!=1:
            a=NUM(row['start']);z=NUM(row['end_inclusive'])+1
            exclude(a,z,LOW)
    for a,z,_ in atlas.STRUCTURES:exclude(a,z,STRUCTURE)
    for x in profile['data']:
        a=NUM(x['start']);exclude(a,a+x['size'],STRUCTURE)
    targets=defaultdict(set)
    for x in profile['dispatch']:
        site=NUM(x['site'])
        if 'table' not in x:
            targets[site].update(NUM(v) for v in x['targets'])
            continue
        a=NUM(x['table']);w=x['width'];z=a+w*x['count']
        exclude(a,z,STRUCTURE)
        targets[site].update(int.from_bytes(data[i:i+w],'big') for i in range(a,z,w))
    for x in transfer.rows('transfer-edges.csv'):
        if x['target'] and x['support'] not in ('external','unknown'):
            targets[NUM(x['site'])].add(NUM(x['target']))
    q=deque((a,None) for a in old)
    for x in profile['entries']:q.append((NUM(x['at']),None))
    for x in profile['vectors']:
        a=NUM(x['at']);v=int.from_bytes(data[a:a+x['width']],'big')
        if v and x['number']!=0:q.append((v,None))
    q.append((0x20800,None))
    code={};issues=set();outside=set();eng=atlas.decoder()
    while q:
        a,src=q.popleft()
        if a in code:continue
        if not 0<=a<len(data) or a&1:
            if src is not None:outside.add((src,a))
            continue
        if mask[a] and a not in old:
            issues.add((src,a,'excluded or overlapping target'));continue
        try:o=atlas.decode(eng,data,a)
        except (ValueError,AssertionError,struct.error):
            issues.add((src,a,'decoder exception'));continue
        if o is None:
            issues.add((src,a,'undecoded'));continue
        z=a+o.size
        if a in old:assert old[a][1]==o.size
        elif z>len(data) or any(mask[a:z]):
            issues.add((src,a,'overlapping instruction'));continue
        else:mask[a:z]=bytes([CODE])*o.size
        code[a]=o
        target=o.target
        if target is None and o.name in ('jsr','jmp') and int.from_bytes(data[a:a+2],'big')&63==0x38:
            target=int.from_bytes(data[a+2:a+4],'big',signed=True)&0xffffff
        if target is not None:q.append((target,a))
        if o.flow in ('call','branch','next') and o.name!='stop':q.append((z,a))
        q.extend((v,a) for v in sorted(targets[a]))
    assert not issues and set(old)<=set(code),issues
    # Reproduce the independently recorded wider pass exactly.
    assert len(code)==77321 and sum(o.size for o in code.values())==281236
    c=Counter(mask);assert c[CODE]==sum(o.size for o in code.values())
    def hx(a):return f'0x{a:06X}'
    spans=[];a=0
    for k,group in itertools.groupby(mask):
        n=sum(1 for _ in group);z=a+n
        spans.append(dict(start=hx(a),end_exclusive=hx(z),kind=KINDS[k],bytes=n))
        a=z
    regions=[]
    for a,z,label in [(0,0x4000,'boot'),(0x20000,0x23be8,'application entry and metadata'),
                      (0x23be8,0x40000,'application lower code arena'),
                      (0x40000,0x66f14,'application upper code arena')]:
        subset={pc:o for pc,o in code.items() if a<=pc<z}
        regions.append(dict(start=hx(a),end_exclusive=hx(z),label=label,
                            instructions=len(subset),code_bytes=sum(o.size for o in subset.values())))
    outside_entries=[NUM(x['pc']) for x in transfer.rows('entries.csv') if x['body']=='outside']
    assert len(outside_entries)==138 and sum(x in code for x in outside_entries)==133
    summary=dict(os_id=16263425,rom_sha256=ROM_SHA,rom_bytes=len(data),
       decoded_instructions=len(code),decoded_code_bytes=c[CODE],
       annotated_atlas_instructions=len(old),annotated_atlas_bytes=sum(n for _,n in old.values()),
       quiet_observed_instructions=sum(m=='R' for m,_ in old.values()),
       quiet_observed_bytes=sum(n for m,n in old.values() if m=='R'),
       not_observed_in_quiet_run_instructions=len(code)-sum(m=='R' for m,_ in old.values()),
       not_observed_in_quiet_run_bytes=c[CODE]-sum(n for m,n in old.values() if m=='R'),
       partition={KINDS[k]:c[k] for k in KINDS},
       provisional_code_denominator=c[CODE]+c[UNKNOWN],
       unresolved_ranges=sum(s['kind']=='unclassified' for s in spans),
       prior_outside_entries=len(outside_entries),prior_outside_entries_now_decoded=sum(x in code for x in outside_entries),
       prior_outside_entries_external=sum(x>=len(data) for x in outside_entries),
       outside_fixed_targets=[dict(site=hx(s),target=hx(t)) for s,t in sorted(outside)],
       regions=regions,decoder_conflicts=len(issues),
       scope='Static rooted coverage; conditional low-directory exclusion, not semantic completeness or all dynamic paths.')
    return summary,spans

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('rom',type=Path);p.add_argument('--emit',type=Path)
    a=p.parse_args();summary,spans=inventory(a.rom.read_bytes())
    if a.emit:
        a.emit.mkdir(parents=True,exist_ok=False)
        (a.emit/'executable_inventory.json').write_text(json.dumps(summary,indent=2)+'\n')
        with (a.emit/'executable_spans.csv').open('w',newline='') as f:
            w=csv.DictWriter(f,fieldnames=list(spans[0]),lineterminator='\n')
            w.writeheader();w.writerows(spans)
    else:
        assert summary==json.loads((ROOT/'executable_inventory.json').read_text())
        with (ROOT/'executable_spans.csv').open() as f:
            assert spans==[dict(r,bytes=int(r['bytes'])) for r in csv.DictReader(f)]
    print(json.dumps(summary,indent=2))
if __name__=='__main__':main()
