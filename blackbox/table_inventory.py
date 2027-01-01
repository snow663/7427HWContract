"""Inventory ROM data references and table origins over the full rooted PC map.
No donor payload is exported. A base, access width and extent are distinct.
"""
import argparse
import collections
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re

import capstone
from capstone import m68k as m
import disassemble as atlas
import execution_coverage as coverage

ROOT=Path(__file__).resolve().parent
HEX=lambda a:f'0x{a:06X}'
WIDTH={'b':1,'w':2,'l':4}

def rows(path):
    with path.open(newline='') as f:return list(csv.DictReader(f))

def signed(n,bits):
    return (n ^ (1<<(bits-1)))-(1<<(bits-1))

def index_extension(raw, operand):
    """Find the actual full-format extension for base-suppressed index.
    Capstone prints unsigned word base displacements; sign extension is ISA
    significant. Fail closed on ambiguity; don't infer ROM from pretty text.
    """
    mem=operand.mem
    found=set()
    for p in range(2,len(raw)-3,2):
        ext=int.from_bytes(raw[p:p+2],'big')
        if ext&0x01c7!=0x0180:continue # full, base suppressed, index active, no indirection
        bds=(ext>>4)&3
        if bds not in (2,3):continue
        n=2 if bds==2 else 4
        if p+2+n>len(raw):continue
        disp=int.from_bytes(raw[p+2:p+2+n],'big')
        reg=(m.M68K_REG_A0 if ext&0x8000 else m.M68K_REG_D0)+((ext>>12)&7)
        if disp!=mem.in_disp or reg!=mem.index_reg or (1<<((ext>>9)&3))!=(mem.scale or 1):continue
        if int(bool(ext&0x800))!=mem.index_size:continue
        found.add((signed(disp,n*8)&0xffffff,n,reg,1<<((ext>>9)&3)))
    return next(iter(found)) if len(found)==1 else None

def partition():
    mask=['']*coverage.SIZE
    for row in rows(ROOT/'executable_spans.csv'):
        lo,hi=int(row['start'],16),int(row['end_exclusive'],16)
        mask[lo:hi]=[row['kind']]*(hi-lo)
    assert all(mask)
    return mask

def segment(a,segments):
    return next((r['segment'] for r in segments if int(r['start'],16)<=a<=int(r['end_inclusive'],16)),'')

def collect(data):
    assert hashlib.sha256(data).hexdigest()==coverage.SHA
    mask=partition()
    seg=atlas.ref.directory(data)
    eng=atlas.decoder()
    eng.detail=True
    pcmap=list(csv.DictReader(gzip.open(ROOT/'execution_pc_map.csv.gz','rt')))
    code={}
    uses=[]
    tbl=[]
    unresolved=[]
    def add(pc,op,base,kind,width,expression,origin='',disp_bytes='',scale='',access='read_or_address'):
        # A candidate in executable/fill is explicitly marked, not admitted.
        if not 0<=base<len(data):return
        uses.append(dict(pc=HEX(pc),kind=kind,base=HEX(base),width=width or '',expression=expression,
           origin_pc=origin,displacement_bytes=disp_bytes,index_scale=scale,access=access,segment=segment(base,seg),
           region=mask[base],instruction=op.name+' '+op.args,
           pc_seen_26_suites=int(bool(seen[pc]))))
    seen={int(r['pc'],16):int(r['boot_fixture_mask'],16)|int(r['isolated_mask'],16) for r in pcmap}
    for r in pcmap:
        pc=int(r['pc'],16);op=atlas.decode(eng,data,pc)
        assert op and op.size==int(r['width'])
        code[pc]=op
        if op.name.startswith('tbl'):
            src,dx=op.args.rsplit(', ',1)
            width=WIDTH[op.name[-1]]
            match=re.fullmatch(r'\$([0-9a-fA-F]+)\.([wl])(?:\(d[0-7]\.l\))?',src)
            base=None
            if match:
                base=int(match[1],16)
                if match[2]=='w':base=signed(base,16)
                base&=0xffffff
            is_rom=base is not None and base<len(data)
            kind=('rom_indexed_curve' if '(' in src else 'rom_curve') if is_rom else (
                'register_blend' if ':' in src else 'nonrom_fixed' if base is not None else 'pointer_curve')
            tbl.append(dict(pc=HEX(pc),op=op.name,source=src,result=dx,kind=kind,
               encoded_base=HEX(base) if base is not None else '',width=width,
               pc_seen_26_suites=int(bool(seen[pc]))))
            if is_rom:add(pc,op,base,kind,width,src)
            continue
        if op.flow in ('jump','call','branch','exit'):continue
        ins=next(eng.disasm(data[pc:pc+op.size],pc,1),None)
        assert ins and ins.size==op.size
        width=WIDTH.get(op.name.split('.')[-1])
        if op.name.split('.')[0] in ('btst','bset','bclr','bchg'):width=1
        for j,o in enumerate(ins.operands):
            mnemonic=op.name.split('.')[0]
            if mnemonic in ('lea','pea','movea') and o.type==m.M68K_OP_IMM:access='address'
            elif mnemonic in ('lea','pea'):access='address'
            elif mnemonic in ('cmp','cmpi','cmpa','tst','btst','mulu','muls','divu','divs') or j==0 and len(ins.operands)>1:access='read'
            elif mnemonic in ('move','clr','scc','seq','sne','movem'):access='write'
            elif mnemonic in ('add','addi','sub','subi','or','ori','and','andi','eor','eori','bset','bclr','bchg','neg','not'):access='read_modify_write'
            else:access='unclassified'
            if o.type==m.M68K_OP_MEM:
                mode=o.address_mode
                if mode in (m.M68K_AM_ABSOLUTE_DATA_SHORT,m.M68K_AM_ABSOLUTE_DATA_LONG):
                    n=2 if mode==m.M68K_AM_ABSOLUTE_DATA_SHORT else 4
                    base=(signed(o.imm&0xffff,16) if n==2 else o.imm)&0xffffff
                    kind='address_origin' if op.name in ('lea.l','pea.l') else 'direct_data_reference'
                    add(pc,op,base,kind,None if kind=='address_origin' else width,f'operand {j+1}',disp_bytes=n,access=access)
                elif mode==m.M68K_AM_AREGI_INDEX_BASE_DISP and not o.mem.base_reg:
                    x=index_extension(data[pc:pc+op.size],o)
                    if x is None:
                        unresolved.append(dict(pc=HEX(pc),kind='full_index_extension_unresolved',instruction=op.name+' '+op.args))
                        continue
                    base,n,reg,scale=x
                    add(pc,op,base,'indexed_address_origin' if op.name in ('lea.l','pea.l') else 'indexed_data_reference',width,
                        f'{eng.reg_name(reg)} * {scale}',disp_bytes=n,scale=scale,access=access)
            elif o.type==m.M68K_OP_IMM and j==0 and op.name=='movea.l':
                add(pc,op,o.imm&0xffffff,'address_origin',None,'immediate address',access='address')
    # Full-code local predecessor paths for grid pointer/stride setup. Stop
    # at calls, unknown entry edges and first write/mention, not guessed A0.
    pred=collections.defaultdict(set)
    for p,o in code.items():
        for q in atlas.successors(p,o):
            if q in code:pred[q].add(p)
    grid=[]
    old=collections.defaultdict(list)
    for r in rows(ROOT/'disassembly/grids.csv'):old[int(r['caller'],16)].append(r)
    def origins(pc):
        queue=[pc];visited=set();out=set()
        while queue:
            p=queue.pop()
            if p in visited:continue
            visited.add(p)
            if not pred[p]:out.add((p,'incoming',None))
            for q in pred[p]:
                o=code[q]
                if o.flow=='call':out.add((q,'call_boundary',None));continue
                # conservative stop even if A0 was only read
                if re.search(r'\ba0\b',o.args):
                    z=re.fullmatch(r'\$([0-9a-fA-F]+)\.l, a0',o.args)
                    if z and o.name=='lea.l':out.add((q,'absolute',int(z[1],16)))
                    else:
                        z=re.fullmatch(r'#\$([0-9a-fA-F]+), a0',o.args)
                        if z and o.name=='movea.l':out.add((q,'immediate',int(z[1],16)))
                        else:out.add((q,'unresolved_a0',None))
                else:queue.append(q)
        return sorted(out,key=lambda x:(x[0],x[1],x[2] or 0))
    for p,o in code.items():
        if o.flow!='call' or o.target not in atlas.grids.HELPERS:continue
        _,width,sgn=atlas.grids.HELPERS[o.target]
        stride=None
        if len(pred[p])==1:
            q=next(iter(pred[p]));s=code[q]
            z=re.fullmatch(r'#\$([0-9a-fA-F]+), d2',s.args)
            if z and s.name in ('moveq','move.w'):stride=int(z[1],16)
        for q,origin,base in origins(p):
            prev=[r for r in old[p] if int(r['source_pc'],16)==q and r['base']]
            if base is None and len({r['base'] for r in prev})==1:
                base=int(prev[0]['base'],16);origin='prior_quiet_replay'
            record=dict(caller=HEX(p),helper=HEX(o.target),source_pc=HEX(q),source=origin,
               base=HEX(base) if base is not None else '',width=width,signed=int(sgn),
               stride=stride or '',columns_per_stride=stride//width if stride and stride%width==0 else '',
               pc_seen_26_suites=int(bool(seen[p])))
            grid.append(record)
            if base is not None:add(p,o,base,'grid_base',width,origin,HEX(q))
    # Previous reviewed dispatch ranges and structural data. Different
    # overlapping views are kept as views and never summed naively.
    structures=[]
    def structrow(a,z,kind,label,site='',width='',count='',basis=''):
        assert 0<=a<z<=len(data) and 'decoded_code' not in mask[a:z]
        structures.append(dict(start=HEX(a),end_exclusive=HEX(z),bytes=z-a,kind=kind,label=label,
           consumer=site,width=width,count=count,basis=basis))
    profile=json.loads((ROOT/'disassembly/16263425.json').read_text())
    for a,z,label in atlas.STRUCTURES:
        if label.startswith('switch_'):
            p=int(label.split('_')[1],16);s=atlas.switches.SITES[p]
            list(atlas.switches.targets(data,p))
            structrow(a,z,'dispatch_table',label,HEX(p),4,(z-a)//4,s.basis)
        else:structrow(a,z,'known_structure',label,basis='reviewed atlas structure')
    for r in profile['dispatch']:
        if 'table' not in r:continue
        a=int(r['table'].replace('$',''),16)
        n=r['count'];w=r['width']
        structrow(a,a+n*w,'dispatch_table' if n>1 else 'pointer_cell',r['name'],r['site'].replace('$','0x'),w,n,r['source'])
    for r in profile['data']:
        a=int(r['start'].replace('$',''),16)
        structrow(a,a+r['size'],'known_structure',r['name'],basis='reviewed profile data')
    # These two grids load A0 from concrete ROM pointer arrays. The
    # first has explicit zero/one direct writers, the second has four
    # consecutive in-segment pointers followed by nonpointer data.
    # The latter's selector admission is not yet proved.
    pointer_families=[]
    for site,call,a,n,w,stride,label,basis in (
       (0x43bba,0x43be0,0x23ba0,2,1,18,'ADC0-selected byte grid',
        '043B88 sets 1; 043BAA clears; other aliases not exhaustively excluded'),
       (0x62852,0x62878,0x23a74,4,2,18,'A358-selected word grid',
        'four consecutive ROM data pointers; selector bounds remain unproved'),
       (0x51a2a,0x62538,0x22a10,7,2,34,'A358-selected signed grid via 0624F6',
        'seven consecutive data pointers; 051A32 passes A0 to 0624F6; slot 0 and selector bounds unproved')):
        assert code[site].name=='movea.l' and code[call].target in atlas.grids.HELPERS
        assert data[site+4:site+8]==a.to_bytes(4,'big')
        assert w==atlas.grids.HELPERS[code[call].target][1]
        for i in range(n):
            slot=a+4*i;base=int.from_bytes(data[slot:slot+4],'big')
            assert mask[base]=='low_directory_segment'
            pointer_families.append(dict(pointer_table=HEX(a),slot=HEX(slot),selector=i,
                pointer_load=HEX(site),grid_call=HEX(call),base=HEX(base),width=w,stride=stride,
                label=label,bounds_basis=basis))
            add(call,code[call],base,'grid_pointer_candidate',w,basis,HEX(site))
        structrow(a,a+n*4,'data_pointer_array_candidate',label,HEX(site),4,n,basis)
    # Address-stable deduplication of base candidates, counts are not extents.
    grouped=collections.defaultdict(list)
    for r in uses:grouped[int(r['base'],16)].append(r)
    for s in structures:grouped[int(s['start'],16)]
    bases=[]
    for a,refs in sorted(grouped.items()):
        ss=[s for s in structures if int(s['start'],16)==a]
        kinds=sorted(set(r['kind'] for r in refs)|set(s['kind'] for s in ss))
        types=set(kinds)
        if mask[a] in ('decoded_code','fill_pattern'):tier='code_or_fill_reference'
        elif types&{'rom_curve','rom_indexed_curve','grid_base','dispatch_table'}:tier='table_base'
        elif types&{'indexed_data_reference','indexed_address_origin','grid_pointer_candidate'}:tier='indexed_candidate'
        elif ss:tier='reviewed_structure'
        elif 'address_origin' in types:tier='pointer_origin_candidate'
        else:tier='direct_data_only'
        bases.append(dict(base=HEX(a),segment=segment(a,seg),region=mask[a],tier=tier,
            kinds=';'.join(kinds),reference_count=len(refs),distinct_pcs=len({r['pc'] for r in refs}),
            seen_pc_count=len({r['pc'] for r in refs if r['pc_seen_26_suites']}),
            element_widths=';'.join(map(str,sorted({int(r['width']) for r in refs if r['width']}))),
            known_structure_end=';'.join(sorted({s['end_exclusive'] for s in ss})),
            extent='reviewed structure view only' if ss else 'unknown'))
    uses.sort(key=lambda r:(int(r['base'],16),int(r['pc'],16),r['kind'],r['expression']))
    structures.sort(key=lambda r:(r['start'],r['end_exclusive'],r['label']))
    result=dict(rom_sha256=coverage.SHA,static_instruction_count=len(code),
        reference_rows=len(uses),reference_sites=len({r['pc'] for r in uses}),
        reference_kinds=dict(collections.Counter(r['kind'] for r in uses)),
        distinct_bases=len(bases),base_tiers=dict(collections.Counter(r['tier'] for r in bases)),
        table_instruction_sites=len(tbl),table_instruction_kinds=dict(collections.Counter(r['kind'] for r in tbl)),
        grid_calls=len({r['caller'] for r in grid}),grid_origin_rows=len(grid),
        grid_calls_with_no_resolved_base=len({r['caller'] for r in grid}-{r['caller'] for r in grid if r['base']}),
        unique_grid_bases=len({r['base'] for r in grid if r['base']}),
        unique_curve_bases=len({r['base'] for r in uses if r['kind'] in ('rom_curve','rom_indexed_curve')}),
        dispatch_views=sum(r['kind']=='dispatch_table' for r in structures),
        distinct_dispatch_ranges=len({(r['start'],r['end_exclusive']) for r in structures if r['kind']=='dispatch_table'}),
        structure_views=len(structures),grid_pointer_family_slots=len(pointer_families),unresolved_full_index_operands=len(unresolved),
        scope='Rooted static references, not an exhaustive table extent or XDF. PC seen means instruction entry, not data read.')
    return result,{'table_references.csv':uses,'table_bases.csv':bases,'table_instruction_sites.csv':tbl,
        'table_grid_origins.csv':grid,'table_structures.csv':structures,'table_pointer_families.csv':pointer_families,'table_unresolved_index.csv':unresolved}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('rom',type=Path);p.add_argument('--emit',type=Path)
    args=p.parse_args()
    s,files=collect(coverage.donor(args.rom))
    if args.emit:
        args.emit.mkdir(parents=True,exist_ok=True)
        (args.emit/'table_inventory.json').write_text(json.dumps(s,indent=2)+'\n')
        for name,rs in files.items():
            with (args.emit/name).open('w',newline='') as f:
                if rs:
                    w=csv.DictWriter(f,fieldnames=list(rs[0]),lineterminator='\n');w.writeheader();w.writerows(rs)
                else:f.write('pc,kind,instruction\n')
    print(json.dumps(s,indent=2))
if __name__=='__main__':main()
