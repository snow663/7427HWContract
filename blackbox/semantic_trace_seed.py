#!/usr/bin/env python3
"""Seed the OS 16263425 ROM Semantic Trace ledger from the reviewed atlas.

The ROM remains private. Only derived findings and provenance are stored.
Requires the installed rom-semantic-trace skill's trace.py. Run once against
an empty ledger; subsequent changes must be appended, not reseeded.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
ROM_SHA = '96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc'
SIZE = 524288
files = {}
records = {}
existing = set()


def file_sha(name):
    if name not in files:
        files[name] = hashlib.sha256((ROOT / name).read_bytes()).hexdigest()
    return files[name]


def rows(name):
    with (ROOT / name).open(newline='') as f:
        for number, row in enumerate(csv.DictReader(f), 2):
            yield number, row


def evidence(name, locator, label, kind='artifact'):
    key = hashlib.sha256((name + ':' + locator).encode()).hexdigest()[:24]
    ident = 'ev:' + key
    if ident not in existing and ident not in records:
        records[ident] = dict(id=ident, type='evidence', label=label,
            status='reported', kind=kind, source='blackbox/'+name, locator=locator,
            details={'sha256':file_sha(name), 'rom_sha256':ROM_SHA,
                     'scope':'Imported retained investigation evidence, not a new physical measurement.'})
    return ident


def rowev(name, number, label):
    return evidence(name, f'CSV row {number} (header row 1)', label)


def node(ident, kind, label, ev, details=None, status='supported'):
    if ident not in existing and ident not in records:
        rec = dict(id=ident,type='node',kind=kind,label=label,status=status,
                   evidence=[ev],details=details or {})
        if status != 'unknown':
            rec['rationale'] = 'Address or software role recorded in the cited retained study; scope in evidence.'
        records[ident]=rec
    return ident


def address(value):
    return int(value.replace('$','0x'),16)


def code(value, ev, label=None, kind='code-location', details=None, status='supported'):
    pc=address(value) if isinstance(value,str) else value
    return node(f'code:{pc:06x}', kind, label or f'Code location ${pc:06X}',ev,
        dict({'address':f'0x{pc:06X}','space':'cpu-code','file_offset':pc if pc<SIZE else None},**(details or {})),
        status)


def ram(value, ev, label):
    a=address(value) if isinstance(value,str) else value
    if a < 0x10000: a |= 0xff0000
    return node(f'ram:{a:06x}','ram-field',label,ev,{'address':f'0x{a:06X}','space':'cpu-ram'})


def table(value, ev):
    a=address(value) if isinstance(value,str) else value
    return node(f'rom:{a:06x}','table',f'ROM lookup base ${a:06X}',ev,
                {'space':'rom-file','file_offset':a,'extent':'not inferred'})


def reg(value, ev, label):
    a=address(value) if isinstance(value,str) else value
    return node(f'hw:{a:06x}','hardware-register',label,ev,{'address':f'0x{a:06X}','space':'cpu-bus'})


def edge(a,b,kind,ev,label,details=None,status='supported',suffix=''):
    key=hashlib.sha256(('|'.join([a,b,kind,suffix])).encode()).hexdigest()[:24]
    ident='edge:'+key
    if ident in records or ident in existing: return ident
    records[ident]=dict(id=ident,type='edge',kind=kind,label=label,status=status,
        evidence=[ev],rationale='Retained evidence establishes the stated relationship within the recorded scope.' if status=='supported' else 'Candidate or unresolved relation; do not assume reachability.',
        details=details or {},**{'from':a,'to':b})
    return ident


def claim(subject, ident, statement, ev, status='supported', details=None):
    records['claim:'+ident]=dict(id='claim:'+ident,type='claim',subject=subject,label=statement,
        statement=statement,status=status,evidence=[ev],
        rationale='Retained original-instruction investigation; scope and limitations are in the cited study.',
        details=details or {})


def question(ident,label,related,next_step,ev,priority='normal'):
    records['question:'+ident]=dict(id='question:'+ident,type='question',label=label,
        status='open',related=related,next_step=next_step,evidence=[ev],details={'priority':priority})


def cov(start,end,stage,ev,label):
    ident=f'coverage:{stage}:{start:06x}:{end:06x}'
    records[ident]=dict(id=ident,type='coverage',label=label,status='supported',
        start=start,end=end,stage=stage,evidence=[ev])


def atlas(rom):
    # Prior labels describe structure; don't silently upgrade routine names to proven contracts.
    symbols={address(r['pc']):r for _,r in rows('disassembly/symbols.csv')}
    for i,r in rows('disassembly/entries.csv'):
        pc=address(r['pc']); ev=rowev('disassembly/entries.csv',i,r['label'])
        s=symbols.get(pc,{})
        kind='unresolved-target' if r['body']=='outside' else r['kind']
        code(pc,ev,r['label'],kind,{'body':r['body'],'first_round':r['first_round'],
            'listing':r['listing'],'catalogued_area':s.get('area',''),'catalogued_meaning':s.get('meaning',''),
            'label_is_not_semantic_proof':True},'unknown' if r['body']=='outside' else 'supported')
    for i,r in rows('disassembly/symbols.csv'):
        ev=rowev('disassembly/symbols.csv',i,r['label'])
        code(address(r['pc']),ev,r['label'],r['kind'], {'catalogued_area':r['area'],'catalogued_meaning':r['meaning']})
    for i,r in rows('disassembly/calls.csv'):
        p,t=address(r['pc']),address(r['target'])
        ev=rowev('disassembly/calls.csv',i,f'Call ${p:06X} -> ${t:06X}')
        a=code(p,ev,kind='callsite'); b=code(t,ev,r['label'],'unresolved-target' if r['body']=='outside' else 'routine',
            {'body':r['body']},'unknown' if r['body']=='outside' else 'supported')
        if r['via']=='absolute':
            op=rom[p:p+2]
            if op==bytes.fromhex('4eb9'):
                assert int.from_bytes(rom[p+2:p+6],'big')==t,(r,op)
            elif op==bytes.fromhex('4eb8'):
                assert int.from_bytes(rom[p+2:p+4],'big',signed=True)&0xffffff==t,(r,op)
            else:
                raise ValueError(f'Unexpected absolute JSR at {p:06X}: {op.hex()}')
        edge(a,b,'calls',ev,f'JSR ${p:06X} to ${t:06X}',dict(r,absolute_operand_checked=r['via']=='absolute'),
             suffix='atlas-call')
    transfer_meta={}
    for i,r in rows('disassembly/transfers.csv'):
        ev=rowev('disassembly/transfers.csv',i,r['name'])
        p=address(r['site'])
        a=code(p,ev,r['name'],'dispatcher')
        claim(a,'transfer:'+f'{p:06x}',r['evidence'],ev,
              status='supported' if r['status']=='closed' else 'hypothesis',
              details={k:v for k,v in r.items() if k!='evidence'})
        transfer_meta[p]=(a,ev,r)
        if r['status']!='closed':
            question(f'transfer:{p:06x}',f"{r['status'].capitalize()} transfer ${p:06X}",
                [a],f"Resolve {r['basis']} qualification or preserve boundary: {r['evidence']}",ev)
    for i,r in rows('disassembly/transfer-edges.csv'):
        p=address(r['site']); a,_,meta=transfer_meta[p]
        ev=rowev('disassembly/transfer-edges.csv',i,f'Transfer slot {r["slot"]} at ${p:06X}')
        if r['target']:
            t=address(r['target'])
            b=code(t,ev,kind='transfer-target',status='unknown' if t>=SIZE else 'supported')
            if r['cell']:
                cell=address(r['cell'])
                assert int.from_bytes(rom[cell:cell+4],'big')==t,(r,rom[cell:cell+4].hex())
        else:
            b=node(f'unresolved:{p:06x}:{r["slot"] or "dynamic"}','unresolved-target',
                   f'Unresolved target at ${p:06X}',ev,status='unknown')
        certain=r['support'] in ('domain','fixed','external')
        edge(a,b,('dispatches-to' if r['kind']=='jump' else 'calls') if certain else 'candidate-target',ev,
             f'{r["kind"]} slot {r["slot"] or "runtime"} at ${p:06X}',dict(r,transfer_status=meta['status']),
             'supported' if certain else 'hypothesis',suffix='transfer:'+str(i))
    for i,r in rows('disassembly/spans.csv'):
        if r['kind']!='code': continue
        start,end=address(r['start']),address(r['end_inclusive'])+1
        assert end-start==int(r['bytes'])
        ev=rowev('disassembly/spans.csv',i,'Decoded code span')
        cov(start,end,'decoded',ev,'Atlas decoded span (not semantic coverage)')
    for i,r in rows('disassembly/frames.csv'):
        ev=rowev('disassembly/frames.csv',i,r['label']+' checked frame')
        start,end=address(r['entry']),address(r['rts'])+2
        assert end-start==int(r['bytes']),(r,end-start)
        a=code(start,ev,r['label'],'routine')
        claim(a,'frame:'+f'{start:06x}',f'Checked local frame, sole RTS at {r["rts"]}; calls treated as returning.',ev,details=r)
        cov(start,end,'control-flow',ev,'Checked local frame exits; not complete whole-system flow')
        for rec in list(records.values()):
            if rec['type']=='node' and rec['id'].startswith('code:') and rec['details'].get('file_offset') is not None:
                pc=rec['details']['file_offset']
                if start<pc<end and rec['kind']=='callsite':
                    edge(a,rec['id'],'owns',ev,'Callsite within independently reviewed local frame')
    for i,r in rows('disassembly/tables.csv'):
        ev=rowev('disassembly/tables.csv',i,f'Table instruction {r["pc"]}')
        a=code(r['pc'],ev,kind='table-lookup')
        m=re.fullmatch(r'\$([0-9A-Fa-f]+)\.l',r['source'])
        if m and r['fixed_base_segment']:
            b=table(int(m[1],16),ev)
            edge(a,b,'reads',ev,'Fixed ROM table operand; extent and units unknown',r,suffix='table')
        else:
            b=node(f'unresolved:table:{address(r["pc"]):06x}','unresolved-target',
                   f'Runtime table operand at {r["pc"]}',ev,{'operand':r['source']},'unknown')
            edge(a,b,'candidate-target',ev,'Non-fixed or non-ROM operand',r,'hypothesis')
    for i,r in rows('disassembly/grids.csv'):
        ev=rowev('disassembly/grids.csv',i,f'Grid call {r["caller"]}')
        a=code(r['caller'],ev,kind='grid-call')
        if r['base']:
            b=table(r['base'],ev)
            edge(a,b,'reads',ev,'Grid base; stride and coordinates from retained analysis',r,
                 suffix='grid:'+str(i))
        else:
            b=node(f'unresolved:grid:{address(r["caller"]):06x}:{i}','unresolved-target',
                f'Runtime grid base at {r["caller"]}',ev,status='unknown')
            edge(a,b,'candidate-target',ev,'Grid pointer unresolved',r,'hypothesis')
    for i,r in rows('disassembly/tasks.csv'):
        ev=rowev('disassembly/tasks.csv',i,r['task']+' scheduler frame')
        task=node('task:'+r['task'],'task',r['task'],ev,r)
        edge(code(r['create_pc'],ev),task,'initializes',ev,'Startup task frame allocation',r)
        edge(task,code(r['entry'],ev),'schedules',ev,'Initial task entry',r)
        if r['job']:
            edge(task,code(r['job'],ev),'schedules',ev,'Periodic first job; interval in model ticks',r)
        if r['event']:
            edge(task,ram(r['event'],ev,'Task wait object'),'depends-on',ev,'Periodic wait event',r)
    ev=evidence('disassembly/README.md','Coverage and limits','Atlas limitations')
    question('atlas:outside','138 entry bodies outside current atlas',[],
        'Prioritize by incoming calls from active scheduler/IRQ and use separate rooted decode; distinguish in-image from external.',ev,'high')
    question('atlas:coverage','Unclassified bytes may be code or data',[],
        'Resolve reachable entries and transfer boundaries before classifying unexplored spans; never infer free space.',ev)


def semantic():
    # Every subsystem is independently scoped to its retained report.
    studies={
        'startup':('startup.md','Reset, vector relocation and startup'),
        'scheduler':('disassembly/README.md','Task scheduler and interrupt dispatch'),
        'qspi':('qspi_inventory.md','QSPI transaction lifecycle'),
        'sensors':('qspi_sensors.md','Periodic sensor processing and PID mapping'),
        'actuator':('actuator_path.md','Voltage compensation and command bank'),
        'reference':('engine_reference.md','Reference-synchronous RPM and command path'),
        'airflow':('airflow.md','MAF, speed density and adaptive charge prediction'),
        'mixture':('fuel_control.md','Mixture arbitration and DFCO request'),
        'transient_fuel':('transient_fuel.md','Fuel storage, demand delta and oxygen feedback'),
        'spark':('spark_control.md','Spark, knock and timing publication'),
        'idle':('idle_control.md','Idle air, position conversion and spark feedback'),
        'idle_memory':('idle_memory.md','IAC park and learned air memory'),
        'idle_oxygen':('idle_oxygen.md','Idle-specific oxygen feedback'),
        'idle_transient':('idle_transient.md','Idle target and throttle/accessory transients'),
        'idle_dfco':('idle_dfco.md','Coordinated deceleration fuel/spark/air'),
        'idle_adaptive':('idle_adaptive.md','Adaptive idle contributors and reserve'),
        'idle_state':('idle_state.md','Range selection, shift airflow and IAC inhibition'),
        'vehicle_accessory':('vehicle_accessory.md','VSS capture and accessory request'),
        'speed_fan':('speed_fan.md','Speed output and cooling control'),
        'accessory_feedback':('accessory_feedback.md','Accessory feedback and reengagement'),
        'diagnostic':('diagnostic_manager.md','DTC lifecycle, readiness and reporting'),
        'vpw':('vpw.md','VPW receive, worker and transmit'),
        'sci':('sci.md','SCI and QSPI interrupt interface'),
        'flash':('flash_access.md','Flash bus access and programming voltage'),
        'readback':('readback.md','Flash identifier and conditional readback'),
        'programming':('programming.md','Bench programming protocol and limits'),
        'security':('security.md','Factory service-27 authorization state'),
    }
    refs={}
    for k,(name,label) in studies.items():
        ev=evidence(name,'Whole report; see its evidence/scope section',label)
        refs[k]=ev
        node('subsystem:'+k,'subsystem',label,ev,{'document':'blackbox/'+name,'scope':'Retained software findings; completeness not asserted'})
    root=node('system:blackbox','system','GM Black Box OS 16263425 (donor)',refs['startup'],
              {'rom_sha256':ROM_SHA,'endian':'big','architecture':'CPU32; exact derivative unresolved'})
    for k,ev in refs.items():
        edge(root,'subsystem:'+k,'owns',ev,'Subsystem investigation belongs to this donor')
    # Specific evidence anchors plus precise directed data/control edges.
    def anchor(k,section):
        return evidence(studies[k][0],section,studies[k][1]+' — '+section)
    def worker(k,pc,label,section):
        ev=anchor(k,section); c=code(pc,ev,label,'routine')
        claim(c,'role:'+k+':'+f'{address(pc):06x}',label,ev)
        edge('subsystem:'+k,c,'owns',ev,'Documented subsystem worker/region; not exclusive ownership')
        return c,ev
    def link(k,pc,label,section,reads=(),writes=(),tables=(),hardware=()):
        c,ev=worker(k,pc,label,section)
        for a,l in reads: edge(c,ram(a,ev,l),'reads',ev,l)
        for a,l in writes: edge(c,ram(a,ev,l),'writes',ev,l)
        for a in tables: edge(c,table(a,ev),'reads',ev,'Calibration lookup')
        for a,l,d in hardware: edge(c,reg(a,ev,l),d,ev,l)
        return c,ev
    def dep(a,b,k,section,label,details=None):
        ev=anchor(k,section)
        edge('subsystem:'+a,'subsystem:'+b,'produces-for',ev,label,details)
    link('reference','053C9A','Engine period and speed calculation','Engine speed and run qualification',
        writes=[('9A94','Internal engine speed (approx 5.12 counts/RPM)'),('9ACE','Last reference period')],
        hardware=[('FF8082','Reference period register','reads')])
    link('reference','05E61E','Fast reference-synchronous MAP/TPS conversion','Reference-event chain',
        reads=[('99D7','Fast raw MAP'),('99D8','Fast raw TPS')],
        writes=[('A96A','Processed MAP'),('9C9B','Fast TPS'),('9CA8','Raw diagnostic MAP')])
    link('airflow','056D4E','Captured frequency-to-MAF conversion','1. MAF input',
        writes=[('9CD4','Calibrated MAF word'),('9CD8','Captured frequency word')],tables=['C440'])
    link('airflow','033DD0','Air-charge estimator/predictor parent','2–3. Speed-density and hybrid prediction',
        reads=[('9A94','Internal engine speed'),('9CA0','Fast operative MAP'),('9C94','IAT divisor'),('9CD4','Calibrated MAF word')],
        writes=[('9B54','Predicted bounded charge'),('9B52','Current bounded charge'),('9B6C','Recurrent charge state'),('9B74','Speed-density charge'),('9B50','MAF candidate; fallback may overwrite')],
        tables=['800C','80F6','82D2'])
    link('mixture','048BF0','Final mixture arbitration','5. Final mixture arbitration',
        writes=[('9B8E','Normalized mixture word')])
    link('airflow','048E0E','Fuel normalization divisor and base demand','4. Base fuel normalization and command gate',
        reads=[('9B8E','Normalized mixture word'),('9B54','Predicted bounded charge'),('B4AE','Fuel command scale')],
        writes=[('9B8C','Fuel normalization divisor'),('9AFA','Base demand')],tables=['B3B4'])
    link('transient_fuel','03FD1C','Eight-channel modeled fuel storage recurrence','1.1 Eight-channel fuel-storage recurrence',
        writes=[('9AF4','Complete film-compensated command')],tables=['B4F2','B886','B752'])
    link('transient_fuel','05AC6C','Demand-change enrichment','1.2 Positive-demand-change enrichment',
        writes=[('9C34','Separate additive delta term'),('9C38','Gain decay admission')],tables=['B4EE','B4EC','B4A8'])
    link('transient_fuel','02F16E','Film plus delta and bank command composition','2. Bank order and command composition',
        reads=[('9AF4','Complete film-compensated command'),('9C34','Separate additive delta term'),
               ('9B1E','Bank 2 final multiplier'),('9B20','Bank 1 final multiplier')],
        writes=[('9AF6','Bank 2 demand'),('9AF8','Bank 1 demand')],tables=['B3DA','B476'])
    link('reference','02F2EE','Indexed running command publication region','Independently checked publication',
        reads=[('B4AE','Fuel command scale'),('A792','Voltage-related gain'),('9AE2','Supplemental demand')])
    link('reference','0632F4','Indexed CS4 word publication','Independently checked publication',
        hardware=[('FF8020','Base of eight indexed CS4 command words','writes')])
    # Cross-domain DFCO chronology: preserve previous-cycle latch ordering.
    req,ev=link('mixture','0411C0','DFCO eligibility and countdown','6. Deceleration request',
        writes=[('9D49','Current DFCO request'),('9D46','Sudden/low-speed exit indication')])
    scale,_=link('idle_dfco','05CB66','Fuel command scale worker','1. Actual task ordering',
        reads=[('9D49','Current DFCO request'),('9A1E','Spark-side cut latch')],writes=[('B4AE','Fuel command scale')])
    spark,_=link('spark','0256D4','Spark worker containing deceleration-state dispatch','Final spark hierarchy and deceleration',
        reads=[('9D49','Current DFCO request')],writes=[('9A1E','Spark-side cut latch'),('9A2C','Spark deceleration state')])
    air,_=link('idle_dfco','02E31E','Five-state signed DFCO air machine','2. Five-state airflow machine',
        reads=[('9D49','Current DFCO request'),('B4AE','Fuel command scale'),('9A1E','Spark-side cut latch'),
               ('9D29','Debounced discrete input'),('9D46','Sudden/low-speed exit indication')],
        writes=[('9932','Signed retained DFCO air correction'),('9934','Signed target correction'),('98E0','DFCO air state')],
        tables=['023ABC','BFDC','C000','C022'])
    inp,_=link('idle_dfco','0616EC','Active-low discrete input debounce','3. Source of skip/advance input',
        writes=[('9D29','Debounced discrete input'),('9D2E','Debounce count')],
        hardware=[('FFC000','Bit 6 physical identity unverified','reads')])
    total,_=link('idle_dfco','02E5A8','Barometrically scaled final air demand sum','4. Where this airflow changes the IAC demand',
        reads=[('9932','Signed retained DFCO air correction'),('9902','Signed air BARO coefficient'),('9926','Base air subtotal')],
        writes=[('9930','Scaled signed DFCO air'),('992E','Total air demand')])
    position,_=link('idle','02E656','Demand-to-position conversion region','Air demand and target position',
        reads=[('98CA','Selected air demand')],writes=[('BE78','Target IAC position')],tables=['BA46'])
    iac,_=link('idle','0500F2','IAC periodic step interrupt worker','Motor command and hardware boundary',
        reads=[('BE78','Target IAC position')],writes=[('BE7A','Tracked IAC position'),('9CEC','Two-bit step phase')],
        tables=['23BCC'],hardware=[('FFC002','Gray-code output bits 3:2, within CS2','writes')])
    e=anchor('idle_dfco','1. Actual task ordering; 5. Coupled chronology')
    task=code('04825E',e,'Two-tick job')
    for n,pc,c in [(1,'048280',req),(2,'0482B6',scale),(3,'0482BC',spark),(4,'0482C2',air)]:
        edge(task,c,'orders-worker',e,f'Ordered stage {n} of 2-tick job',{'callsite':pc,'order':n,'via_parent_wrappers':True})
    for a,b,l,d in [(req,scale,'Current request gates scale',{'lag':'same worker cycle'}),
                    (scale,spark,'Fuel scale precedes spark latch update',{'lag':'current cycle'}),
                    (spark,scale,'Spark latch feeds next fuel-scale invocation',{'lag':'one invocation'}),
                    (spark,air,'Current spark latch participates in airflow admission',{'lag':'current cycle'}),
                    (scale,air,'Airflow entry also requires zero scale',{'lag':'current cycle'}),
                    (air,total,'Signed correction contributes outside base subtotal',{})]:
        edge(a,b,'feeds',e,l,d,suffix=l)
    claim(air,'dfco:gate','State 0 admits cut only when request nonzero, scale zero and spark cut latch nonzero.',e)
    claim(air,'dfco:exit','A disappearing request forces state 4; recovery must finish at zero before re-entry.',anchor('idle_dfco','2. Exit and recovery'))
    dep('reference','airflow','airflow','2–3. Air charge','RPM, fast MAP and reference period feed charge estimates')
    dep('sensors','airflow','airflow','2. Separate speed-density air-charge estimator','IAT A968 via 9C92 produces 9C94 divisor')
    dep('airflow','reference','reference','Normal command path','Predicted 9B54 and divisor 9B8C feed normal command')
    dep('mixture','airflow','airflow','4. Base fuel normalization','9B8E mixture multiplier feeds fuel divisor')
    dep('transient_fuel','reference','reference','Normal command path','Film/delta plus bank factors feed per-channel publication')
    dep('actuator','reference','reference','Independently checked publication','A792 voltage gain scales command')
    dep('idle_dfco','idle','idle_dfco','4. Where this airflow changes the IAC demand','Signed 9932 contributes to 992E total air')
    # Shared diagnostic database; preserve software boundary and qualification.
    fail,e=link('diagnostic','053B4C','Common failure helper','2. Internal status and common manager',
        reads=[('BC16','Master diagnostic admission'),('A789','Diagnostic reporting lock')],
        writes=[('A74F','Total active faults'),('A74E','Failure side-effect flag'),('BB2E','Active-group bitfield')])
    passed,_=link('diagnostic','060DA8','Common qualified pass helper','2. Internal status and common manager',
        reads=[('A789','Diagnostic reporting lock')],writes=[('A74F','Total active faults'),('BB2E','Active-group bitfield')])
    capture,_=link('diagnostic','0534A6','36-byte diagnostic freeze record capture','3. Freeze frame ring',
        reads=[('9A94','Internal engine speed'),('9CD4','Calibrated MAF word'),('9CA8','Raw diagnostic MAP'),('A96C','Processed TPS')],
        writes=[])
    mature,_=link('diagnostic','043DB4','Periodic warning/history maturation','4. Periodic warning and report maturation',
        writes=[('A772','MIL demand'),('A773','Class 0/1 warning latch')])
    ready,_=link('diagnostic','04A252','Readiness completion evaluator','7. Actual reporting and readiness',
        writes=[('BB37','Readiness completion mask')])
    pid,_=link('diagnostic','030A82','Mode 01 PID 01 formatter','7. Actual reporting and readiness',
        reads=[('A772','MIL demand'),('BB37','Readiness completion mask')])
    ev=anchor('diagnostic','1. Complete diagnostic inventory')
    db=node('ram:ffba00:dtc-array','ram-array','150 DTC status / companion records',ev,
            {'address_formula':'FFBA00 + 2*i (i=1..150)','width_bytes':2})
    for c in (fail,passed,mature,ready):
        edge(c,db,'read-modify-writes' if c in (fail,passed,mature) else 'reads',ev,'Common diagnostic database consumer')
    edge(fail,capture,'invokes',anchor('diagnostic','2–3. Common manager and ring'),'Admitted first failure of cycle captures or refreshes ring (may be indirect)')
    claim(db,'dtc:status','Status bits distinguish active, current-cycle, prior-cycle, history, warning and qualified pass; class gates reporting.',ev)
    for pc,label in [('05E7C4','Mode 03 iterator: class 0/1 stored history'),('05DEBA','Mode 07 iterator: class 0/1 current/prior cycle failure')]:
        c,e=worker('diagnostic',pc,label,'7. Actual reporting and readiness')
        edge(c,db,'reads',e,'Class-gated diagnostic iterator')
    dep('reference','diagnostic','diagnostic','2–3. Internal status and freeze frame ring','RPM qualifies diagnostic admission and is captured with MAF/MAP/TPS')
    dep('diagnostic','vpw','diagnostic','7. Actual reporting and readiness','Factory response builders publish diagnostic reports')
    dep('vehicle_accessory','idle_transient','idle_transient','4. Accessory engage/release compensation','Debounced accessory request and release feed anticipatory air')
    dep('idle_adaptive','idle','idle_adaptive','1. Target producer ordering','Adaptive idle contributions enter target and reserve calculations')
    dep('idle_memory','idle','idle','Incremental feedback and learning','Learned-air memory participates in demand')
    dep('idle_state','idle','idle_state','7. Full scheduled chronology','Operating selector, shift air and movement admission coordinate idle')
    # Distinct evidence-based unresolved questions.
    for ident,key,section,related,label,step in [
        ('physical-rom','startup','Reset and application entry',['system:blackbox'],'Physical service 16250279 not matched to donor','Read actual unit independently and compare SHA/OS and memory mapping before applying addresses.'),
        ('dfco-input','idle_dfco','3. Source of skip/advance input',[inp],'FFC000.6 electrical identity','Trace board net and correlate passive input toggles; do not name brake/clutch from software behavior.'),
        ('dfco-scheduler','idle_dfco','6. Reproduction and scope',[air,scale,spark],'Full DFCO scenario across actual scheduler still open','Run a coupled reset-based scheduler/REF/QSPI fixture without forcing request, spark latch, scale or output; check existing worker-order reference.'),
        ('qspi-unknown','sensors','Remaining inputs',['subsystem:sensors'],'Six QSPI bytes still unnamed','Trace indexed/conditional and nonquiet consumers of 99BF,99C0,99C9,99CB,99D1,99D5.'),
        ('airflow-admission','airflow','3. Hybrid prediction model',['subsystem:airflow'],'Partial air-charge stability admission','Trace 033F94–0341A0 with TPS, speed, MAP history and timers; verify alternate histories.'),
        ('delta-latch','transient_fuel','1.2 Positive-demand-change enrichment',['ram:ff9c38'],'Demand-delta gain decay latch lifecycle','Locate all writers and clears of FF9C38, indexed/bulk reset paths and scheduler order.'),
        ('physical-cs4','reference','Normal command path',['hw:ff8020'],'CS4 command physical ASIC and units unknown','Use board tracing and passive capture to distinguish software channel from actual cylinder and pulse units.'),
        ('diagnostic-transport','diagnostic','2. Internal status and common manager',['subsystem:diagnostic'],'Enhanced diagnostic transport incomplete','Follow 03AE9C and 03AF04 callers of 0591A6 packer into request and reply state.'),
        ('diagnostic-admission','diagnostic','1. Complete diagnostic inventory',[fail,passed],'Per-monitor input qualification remaining','Work upstream from common fail/pass callsites; literal adjacency is not proof of item on all incoming paths.'),
    ]:
        question(ident,label,related,step,anchor(key,section),'high' if ident in ('delta-latch','diagnostic-admission','dfco-scheduler') else 'normal')


def invoke(trace,*args):
    return json.loads(subprocess.check_output([sys.executable,str(trace),*map(str,args)],text=True))


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--trace',required=True,type=Path)
    p.add_argument('--rom',required=True,type=Path)
    p.add_argument('--root',default=ROOT,type=Path)
    p.add_argument('--resume-structural-import',action='store_true',help='Resume only an exact intact first atlas batch')
    args=p.parse_args()
    rom=args.rom.read_bytes()
    if len(rom)!=SIZE or hashlib.sha256(rom).hexdigest()!=ROM_SHA:
        raise SystemExit('Wrong donor')
    with tempfile.TemporaryDirectory() as td:
        tmp=Path(td)
        mapping=tmp/'map.json'
        mapping.write_text(json.dumps([dict(space='cpu-code',bank=None,file_start=0,length=SIZE,cpu_start=0)]))
        store=invoke(args.trace,'init','--root',args.root,'--rom',args.rom,'--arch','CPU32-compatible, big-endian; exact derivative unresolved','--map',mapping)['store']
        status=invoke(args.trace,'status','--store',store)
        jobs=[
            ('Imported reviewed structural atlas',lambda:atlas(rom),['Connect existing subsystem evidence and specific handoff contracts.']),
            ('Imported semantic subsystem contracts and DFCO/diagnostic handoff slice',semantic,[
                'Trace all FF9C38 gain-decay latch writers, consumers and lifecycle.',
                'Resolve per-monitor admission from the shared diagnostic callsite inventory.',
                'Run the complete scheduler-driven coordinated DFCO scenario without forcing internal state.'])]
        if status['head']!='GENESIS':
            if not args.resume_structural_import or status['batches']!=1:
                raise SystemExit('Ledger already has events. Refusing to reseed.')
            invoke(args.trace,'verify','--store',store,'--rom',args.rom)
            first=json.loads(next((Path(store)/'events').glob('*.json')).read_text())
            atlas(rom)
            if first['summary'] != jobs[0][0] or first['records'] != list(records.values()):
                raise SystemExit('First batch differs from expected atlas; investigate rather than reseed.')
            existing.update(records)
            records.clear()
            jobs=jobs[1:]
        for name,builder,resume in jobs:
            builder()
            batch=tmp/'batch.json'
            batch.write_text(json.dumps({'summary':name,'resume':resume,'records':list(records.values())}))
            print(invoke(args.trace,'append','--store',store,'--base',status['head'],'--batch',batch,'--rom',args.rom),flush=True)
            existing.update(records)
            records.clear()
            status=invoke(args.trace,'status','--store',store)
        print(invoke(args.trace,'verify','--store',store,'--rom',args.rom))
        print('Store:',store)

if __name__=='__main__': main()
