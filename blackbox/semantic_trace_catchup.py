#!/usr/bin/env python3
"""Backfill previously reviewed Blackbox evidence into the append-only graph.

Never reseed, rewrite old records or count indexed evidence as semantic coverage.
Run one phase at a time against the newly exported, verified ledger.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess
import semantic_trace_seed as b

ROOT=b.ROOT
SOURCE_REV='396b752547bc512a8d0d05ac44cd02992f595e17'
PREFIX={
 'accessory_feedback':'accessory_feedback','actuator':'actuator','airflow':'airflow',
 'delta_latch':'transient_fuel','diagnostic':'diagnostic','engine':'reference',
 'flash':'flash','fuel':'mixture','idle_adaptive':'idle_adaptive','idle_dfco':'idle_dfco',
 'idle_memory':'idle_memory','idle_oxygen':'idle_oxygen','idle_state':'idle_state',
 'idle_transient':'idle_transient','idle':'idle','programming':'programming',
 'qspi_sensor':'sensors','qspi_pid':'sensors','qspi_dtc':'sensors','qspi':'qspi',
 'qsm':'sci','readback':'readback','reset':'startup','replay_reset':'startup',
 'replay_security':'security','replay_serial':'vpw','security':'security',
 'serial':'vpw','shutdown_retention':'shutdown-retention','trace_shutdown_retention':'shutdown-retention',
 'trace_delta_latch':'transient_fuel','spark':'spark','speed_fan':'speed_fan',
 'startup':'startup','segments':'startup','vectors':'startup','accesses':'startup',
 'transient':'transient_fuel','vehicle_accessory':'vehicle_accessory','vpw':'vpw',
 'sci':'sci','rp2350':'vpw','reference':'startup',
 'disassemble':'scheduler','frames':'scheduler','grids':'scheduler',
 'input_path':'scheduler','switches':'scheduler','transfers':'scheduler'}
def owner(path):
    if path.startswith('disassembly/'):return 'scheduler'
    stem=Path(path).stem.removeprefix('test_')
    return next((v for k,v in sorted(PREFIX.items(),key=lambda kv:-len(kv[0])) if stem.startswith(k)),None)
def source(path, locator, label, kind='artifact'):
    eid=b.evidence(path,locator,label,kind)
    if eid in b.records:
        b.records[eid]['details'].update(scope='Historical repo study, not rerun by catchup import',
            source_revision=SOURCE_REV)
    return eid
def artifact(path):return 'artifact:'+path
def link(a,z,kind,e,label,details=None, status='supported',suffix='catchup'):
    return b.edge(a,z,kind,e,label,details,status,suffix=suffix)
def section(path, number):
    return 'study:'+Path(path).stem+':'+str(number)
def corpus():
    paths=subprocess.check_output(['git','ls-files','--','blackbox'],cwd=ROOT.parent,text=True).splitlines()
    return sorted(p.removeprefix('blackbox/') for p in paths
        if (p.count('/')==1 or p.startswith('blackbox/disassembly/'))
        and Path(p).suffix in ('.md','.csv','.py','.json','.lst','.html')
        and not p.startswith('blackbox/semantic_trace_') and p!='blackbox/README.md')
def catalog(graph,rom):
    paths=corpus()
    node_ids=set()
    sections=[]
    for path in paths:
        p=ROOT/path
        ext=p.suffix
        info={'relative_path':'blackbox/'+path,'sha256':b.file_sha(path),
              'bytes':p.stat().st_size,'source_revision':SOURCE_REV}
        if ext=='.csv':
            with p.open(newline='') as f:
                reader=csv.reader(f)
                info['columns']=next(reader)
                info['data_rows']=sum(1 for _ in reader)
        elif ext in ('.md','.lst','.py'):
            info['lines']=len(p.read_text().splitlines())
        evidence=source(path,'Entire immutable snapshot',f'Source artifact {path}',
                        'trace' if ext=='.csv' else 'test' if ext=='.py' and p.name.startswith('test_') else 'artifact')
        node=b.node(artifact(path),'source-artifact',path,evidence,info)
        node_ids.add(node)
        subsystem=owner(path)
        if subsystem:
            link('subsystem:'+subsystem,node,'documents',evidence,'Preserved source evidence; not coverage',info)
        else:
            link('system:blackbox',node,'documents',evidence,'Preserved source evidence; not coverage',info)
        if ext=='.md':
            lines=p.read_text().splitlines()
            heads=[(i+1,m[1],m[2].strip()) for i,l in enumerate(lines)
                   if (m:=re.match(r'^(#{2,4}) (.+)$',l))]
            for idx,(start,level,title) in enumerate(heads):
                end=(heads[idx+1][0]-1 if idx+1<len(heads) else len(lines))
                ev=source(path,f'Lines {start}–{end}: {title}',title)
                sid=section(path,start)
                # disassembly subreports have distinct stems; skip if collision
                b.node(sid,'study-section',title,ev,{'path':'blackbox/'+path,
                    'start_line':start,'end_line':end,'scope':'Documented historical evidence, not a new semantic claim'})
                link(node,sid,'contains',ev,title)
                if subsystem:
                    link('subsystem:'+subsystem,sid,'documented-in',ev,title)
                sections.append((path,start,end,sid,ev,lines[start-1:end]))
    # Connect only explicit Markdown local links, not inferred references from filenames.
    pathset=set(paths)
    for path,start,end,sid,ev,lines in sections:
        for match in re.finditer(r'\[[^\]]+\]\(([^\s)]+)\)','\n'.join(lines)):
            dest=match.group(1).split('#',1)[0]
            if not dest or '://' in dest:continue
            target=(ROOT/Path(path).parent/dest).resolve()
            if ROOT not in target.parents:continue
            rel=str(target.relative_to(ROOT))
            if rel in pathset and artifact(rel)!=artifact(path):
                link(sid,artifact(rel),'cites',ev,'Explicit source link in report',{'target':dest})
    return {'summary':'Catch up existing repository artifact and study-section inventory',
        'resume':['Backfill ROM-checked diagnostic, QSPI, hardware and vector maps then original reviewed worker contracts.',
                  *graph_resume(graph)],'records':list(b.records.values())}

def graph_resume(graph):
    return ['Review alternate reset causes and active boot signature BD38391D.',
            'Resolve diagnostic monitor admission upstream of fail/pass helpers.',
            'Perform complete scheduler-driven coordinated DFCO trial without forcing software state.',
            'Physical supply input and hardware retention mapping remains a bench boundary.']

def observed(rom,offset,n,role):
    eid=f'ev:catchup:rom:{offset:06x}:{n}'
    if eid not in b.existing and eid not in b.records:
        b.records[eid]=dict(id=eid,type='evidence',kind='rom-bytes',status='observed',
            label=role,source='Private exact OS 16263425 donor',locator=f'File offset 0x{offset:06X}, {n} bytes',
            offset=offset,bytes_hex=rom[offset:offset+n].hex(),details={'rom_sha256':b.ROM_SHA})
    return eid
def row(path,i,r,label):
    return source(path,f'CSV row {i} (header row 1)',label)
def num(s):return int(s,16)
def raw_ram(a,ev,label=None):
    return b.ram(a,ev,label or f'RAM location ${a:06X}')
def code(a,ev,label=None):
    return b.code(a,ev,label or f'Code location ${a:06X}')
def add_evidence(record_id,*eids):
    if record_id in b.records:
        out=b.records[record_id].setdefault('evidence',[])
        out.extend(e for e in eids if e not in out)

def maps(graph,rom):
    # All 150 diagnostic items, distinct IDs even when DTC code aliases.
    codes={}
    for i,r in b.rows('diagnostic_inventory.csv'):
        item=num(r['item']); n=num(r['code']); a=num(r['metadata'])
        assert a==0x21fce+4*item and int.from_bytes(rom[a:a+2],'big')==n
        assert tuple(rom[a+2:a+4])==(int(r['group']),int(r['partition']))
        assert rom[0xa5d4+item]==int(r['classification']) and rom[0xa66c+item]==int(r['mil_enable'])
        assert num(r['status'])==0xffba00+2*item and num(r['companion'])==0xffba01+2*item
        ev=row('diagnostic_inventory.csv',i,r,f'Diagnostic item {r["item"]} (raw {r["code"]})')
        ev2=observed(rom,a,4,'Exact diagnostic metadata')
        ec=observed(rom,0xa5d4+item,1,'Diagnostic maturation class')
        em=observed(rom,0xa66c+item,1,'Diagnostic MIL enable')
        d=f'dtc:item:{item:02x}'
        b.node(d,'diagnostic-item',f'Item 0x{item:02X} / raw {n:04X}',ev,
             dict(r,raw_code_only=True,scope='ROM metadata, not monitor admission'))
        add_evidence(d,ev2,ec,em)
        link('subsystem:diagnostic',d,'owns',ev,'Factory diagnostic item')
        link('ram:ffba00:dtc-array',d,'contains',ev,'Indexed database entry')
        state=raw_ram(num(r['status']),ev,f'Diagnostic item {item:02X} status byte')
        comp=raw_ram(num(r['companion']),ev,f'Diagnostic item {item:02X} companion byte')
        link(d,state,'has-status',ev,'Exact status byte address',{'width_bytes':1})
        link(d,comp,'has-companion',ev,'Exact companion counter address',{'width_bytes':1})
        group=b.node('dtc:group:'+r['group'],'diagnostic-group','Diagnostic group '+r['group'],ev)
        link(d,group,'member-of',ev,'ROM-defined group')
        codes.setdefault(n,[]).append(d)
    # Direct callsites: exact operand checks; literal adjacency stays a candidate.
    for i,r in b.rows('diagnostic_callsites.csv'):
        pc,target=num(r['pc']),num(r['target'])
        op=rom[pc:pc+2]
        if op==bytes.fromhex('4eb9'):
            assert int.from_bytes(rom[pc+2:pc+6],'big')==target
            n=6
        elif op==bytes.fromhex('4eb8'):
            assert int.from_bytes(rom[pc+2:pc+4],'big',signed=True)&0xffffff==target
            n=4
        else:raise ValueError((r,op.hex()))
        ev=row('diagnostic_callsites.csv',i,r,'Rooted diagnostic helper callsite')
        e=link(code(pc,ev),code(target,ev),'calls',ev,'Original direct diagnostic manager call',r)
        add_evidence(e,observed(rom,pc,n,'Original JSR operand'))
        if r['adjacent_value'].isdigit() and r['code_if_item'] and 1<=int(r['adjacent_value'])<=150:
            item=int(r['adjacent_value'])
            link(code(pc,ev),f'dtc:item:{item:02x}','candidate-item',ev,
                 'Immediately adjacent literal; not a proof on every incoming path',r,'hypothesis')
    # PID dispatcher lookup records and raw consumers.
    for i,r in b.rows('qspi_pid_dispatch.csv'):
        key=num(r['key_at']); pc=num(r['case_pc']); index=int(r['index'])
        assert key==0x21676+4*index
        assert int.from_bytes(rom[key:key+2],'big')==num(r['pid'])
        # Directory encodes 16-bit key then index; exact table record preserved.
        ev=row('qspi_pid_dispatch.csv',i,r,'Mode 01 PID table entry')
        pid='pid:01:'+r['pid'].lower()
        b.node(pid,'diagnostic-pid',f'Mode 01 PID {r["pid"]}: {r["meaning"]}',ev,r)
        add_evidence(pid,observed(rom,key,4,'Original PID lookup record'))
        link('subsystem:sensors',pid,'owns',ev,'Standard software diagnostic output')
        link(code(pc,ev),pid,'formats',ev,'Factory PID case')
    raw_ids={}
    for i,r in b.rows('qspi_sensor_map.csv'):
        a=num(r['address']); ev=row('qspi_sensor_map.csv',i,r,'Raw QSPI byte role and queue entry')
        raw=raw_ram(a,ev,r['software_role']);raw_ids[a]=raw
        link('subsystem:qspi',raw,'publishes',ev,'Periodic received byte',r)
        link('subsystem:sensors',raw,'owns',ev,'Raw channel software state',{'evidence_class':r['evidence']})
        if r['consumer_pc']:
            c=code(num(r['consumer_pc']),ev)
            link(c,raw,'reads',ev,'Representative consumer',r)
        if r['pid']:
            link(raw,'pid:01:'+r['pid'].lower(),'produces-for',ev,
                 'Factory PID sensitivity under recorded stimulus; physical pin unverified',r)
        for dtc in r['dtc'].split('; '):
            if not dtc:continue
            for d in codes.get(num(dtc[1:]),[]):
                link(raw,d,'monitor-input-for',ev,'Static DTC path, not forced stock monitor admission',r)
        for s in r['related_ram'].split('; '):
            # 80B6 is the external CS4 register, not ordinary RAM.
            if re.fullmatch(r'[0-9A-F]{4}',s):
                x=num(s)
                dest=b.reg(x|0xff0000,ev,'CS4 compensation word') if x==0x80b6 else raw_ram(x,ev)
                link(raw,dest,'related-data',ev,'Reported related destination; not a direct write claim',r)
        if r['evidence']=='unresolved':
            # Existing aggregate question stays open; preserve each byte independently.
            b.question('qspi-byte:'+f'{a:06x}',f'Unresolved QSPI byte {a:06X}',[raw],
              'Trace indexed and nonquiet consumers; quiet absence of effect is not proof of nonuse.',ev)
        if r['evidence']=='hypothesis':
            b.claim(raw,'qspi-physical:'+f'{a:06x}','Physical identification as a supply-voltage input is a candidate; software threshold and compensation roles are evidenced.',ev,'hypothesis')
    for i,r in b.rows('qspi_read_descriptors.csv'):
        ev=row('qspi_read_descriptors.csv',i,r,'Static QSPI descriptor')
        a=num(r['descriptor'])
        x=b.node(f'qspi:descriptor:{a:06x}','qspi-descriptor',f'QSPI read descriptor {a:06X}',ev,r)
        link('subsystem:qspi',x,'owns',ev,'Static read descriptor')
        link(code(num(r['builder']),ev),x,'initializes',ev,'Descriptor builder')
        link(code(num(r['submit']),ev),x,'submits',ev,'Descriptor submission site')
        link(x,b.table(r['config'],ev),'reads',ev,'ROM configuration')
        link(x,b.table(r['tx_source'],ev),'reads',ev,'ROM transmit source')
        link(x,raw_ram(num(r['rx_destination']),ev),'writes-to',ev,'RX destination base',{'items':r['rx_count'],'bytes_per_item':r['rx_bytes_per_item']})
    for i,r in b.rows('qspi_quiet_groups.csv'):
        ev=row('qspi_quiet_groups.csv',i,r,'Observed QSPI transaction family')
        x=b.node('qspi:quiet-group:'+r['group'],'qspi-transaction','Quiet replay group '+r['group'],ev,r)
        link('subsystem:qspi',x,'owns',ev,'Historical modeled transaction group')
        link(code(num(r['launch_pc']),ev),x,'launches',ev,'Observed launch site')
        if r['tx_source']:
            a=num(r['tx_source'])
            src=b.table(a,ev) if a<b.SIZE else raw_ram(a,ev)
            link(x,src,'reads',ev,'Observed TX source')
        elif not r['tx_source']: pass
        if r['rx_destination']:
            a=num(r['rx_destination']); count=int(r['rx_count']); width=int(r['rx_bytes_per_item'])
            link(x,raw_ram(a,ev),'writes-to',ev,'Observed RX destination base',{'items':count,'bytes_per_item':width})
            for off in range(count*width):
                if a+off in raw_ids:
                    link(x,raw_ids[a+off],'publishes',ev,'Captured byte is in RX destination span')
    for i,r in b.rows('qspi_buffer_accesses.csv'):
        ev=row('qspi_buffer_accesses.csv',i,r,'Observed QSPI buffer access')
        link(code(num(r['pc']),ev),raw_ram(num(r['address']),ev),
             'reads' if r['operation']=='read' else 'writes',ev,'Historical quiet execution buffer access',r,
             suffix='qspi-access:'+str(i))
    # The vector directory contains stack data as well as handlers; zero slots aren't code.
    for i,r in b.rows('vectors.csv'):
        slot=int(r['slot']); off=num(r['offset']); assert off==slot*4
        ev=row('vectors.csv',i,r,'Boot/application vector table slot')
        for prefix,base,value in [('boot',0,num(r['boot_value'])),('application',0x40000,num(r['application_value']))]:
            assert int.from_bytes(rom[base+off:base+off+4],'big')==value
            v=b.node(f'vector:{prefix}:{slot:03d}','vector-slot',f'{prefix} vector {slot}',ev,
                {'file_offset':base+off,'value':value,'role':r['architectural_role'],'slot':slot})
            # All vector cases verified above; small individual pieces kept in source snapshot.
            link('subsystem:startup',v,'owns',ev,'Vector table directory entry')
            if slot and 0<value<b.SIZE and value%2==0:
                link(v,code(value,ev),'points-to',ev,'Literal vector target; not proof of interrupt admission')
    for i,r in b.rows('segments.csv'):
        a,z=num(r['start']),num(r['end_inclusive'])+1;p=num(r['pair_at'])
        assert int.from_bytes(rom[p:p+4],'big')==a and int.from_bytes(rom[p+4:p+8],'big')==z-1
        assert z-a==int(r['size']) and sum(int.from_bytes(rom[j:j+2],'big') for j in range(a,z,2))&65535==int(r['word_sum_mod_65536'])
        ev=row('segments.csv',i,r,'Segment directory and checksum')
        node=b.node('segment:'+r['segment'],'rom-segment','ROM segment '+r['segment'],ev,
                    dict(r,start_offset=a,end_exclusive=z))
        add_evidence(node,observed(rom,p,8,'Exact segment directory pair'))
        link('system:blackbox',node,'owns',ev,'Directory span (not proof of code or free space)')
    # Existing source access maps specify exact hardware addresses and direction.
    for path in ('flash_accesses.csv','vpw_accesses.csv','qsm_init.csv','accesses.csv'):
        for i,r in b.rows(path):
            ev=row(path,i,r,'Source-level hardware access')
            pc=num(r['pc']); addr=num(r.get('bus24') or r['cpu_ea'])&0xffffff
            c=code(pc,ev); register=b.reg(addr,ev,r.get('register') or r.get('model') or f'Bus location ${addr:06X}')
            mode=r.get('access','write')
            kind={'read':'reads','write':'writes'}.get(mode,'accesses')
            link(c,register,kind,ev,'Reported original instruction hardware access',r,suffix=path+str(i))
    for i,r in b.rows('serial_calls.csv'):
        pc,tar=num(r['jsr_pc']),num(r['target'])
        ev=row('serial_calls.csv',i,r,'Serial direct call inventory')
        link(code(pc,ev),code(tar,ev),'calls',ev,'Reported direct serial call inventory',r)
    return {'summary':'Backfill exact diagnostic catalog, QSPI/PID maps, vectors, segments and peripheral access evidence',
      'resume':['Backfill reviewed subsystem worker contracts from the existing reports.',*graph_resume(graph)],
      'records':list(b.records.values())}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('phase',choices=('catalog','maps'))
    p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args()
    graph=json.loads(a.graph.read_text());rom=a.rom.read_bytes()
    assert len(rom)==b.SIZE and hashlib.sha256(rom).hexdigest()==b.ROM_SHA
    expected={'catalog':'0fc87e9ca8d9e7b2b59efa571bd1871ed0dd7525972e798fb2ba5e2e97af0a5a','maps':'b05c0ba34cc2352d0babb367567c02a4a4b723634a212d8fa0ce9b794dba1d62'}
    assert graph['head']==expected[a.phase],'This historical backfill requires its exact predecessor.'
    b.existing.update(r['id'] for r in graph['records'])
    a.batch.write_text(json.dumps(globals()[a.phase](graph,rom)))
if __name__=='__main__':main()
