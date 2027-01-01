"""Build the shutdown/restart semantic ledger append batch from verified artifacts."""
import argparse
import hashlib
import json
from pathlib import Path
import semantic_trace_seed as b

def build(graph, rom):
    assert hashlib.sha256(rom).hexdigest()==b.ROM_SHA
    assert len(rom)==b.SIZE
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    doc=b.evidence('shutdown_retention.md','Contract and chronological checkpoints','Shutdown, retention and startup contract')
    trace=b.evidence('shutdown_retention.csv','110 original-ROM lifecycle observations; see case/phase/pc columns','Scheduler, shutdown and restart trace','trace')
    replay=b.evidence('trace_shutdown_retention.py','run(), exact-ROM identity, actual execution and controls','Executable original-ROM replay','test')
    tests=b.evidence('test_shutdown_retention.py','Three snapshot regression tests','Recorded trace consistency tests','test')
    for ev in (doc,trace,replay,tests):
        b.records[ev]['details']['scope']='New bounded original-ROM emulator observation or derived description; hardware reset and physical mapping unverified.'
    def code(pc,label):
        return b.code(pc,doc,label,'code-location')
    def ram(pc,label):
        return b.ram(pc,doc,label)
    def edge(a,z,kind,label,ev=doc):
        return b.edge(a,z,kind,ev,label,{'scope':'OS 16263425; bounded modeled software path'},suffix='shutdown-retention')
    def claim(subject,tag,statement):
        b.claim(subject,'shutdown-retention:'+tag,statement,doc,details={'scope':'Software contract only'})
        b.records['claim:shutdown-retention:'+tag]['evidence']=[doc,trace,replay]
    sub=b.node('subsystem:shutdown-retention','subsystem','Power-latch shutdown and retained-memory restart',doc)
    edge('system:blackbox',sub,'owns','Software power-down and retained restart subsystem')
    for dest,kind,label in [
        ('subsystem:qspi','depends-on','Uses received supply-candidate bytes'),
        ('subsystem:scheduler','depends-on','Scheduled elapsed-time state machine'),
        ('subsystem:diagnostic','calls','Final shutdown invokes diagnostic shutdown aging'),
        ('subsystem:startup','transfers-to','Logical reset transfers to application startup'),
        ('subsystem:transient_fuel','initializes','Startup clears demand-gain admission and reseeds gain'),
        ('subsystem:idle_memory','shares-state-with','Retained block and startup branch qualify retained state; complete IAC park not established')]:
        edge(sub,dest,kind,label)
    p={a:code(a,l) for a,l in [
        (0x58808,'Supply hysteresis and shutdown worker'),(0x58830,'Supply candidate 1 comparison'),
        (0x588a6,'Supply candidate 2 comparison'),(0x588f2,'Commit shutdown state 2'),
        (0x588f6,'Update shutdown hold time'),(0x58888,'Call diagnostic shutdown aging'),
        (0x3f24c,'Diagnostic shutdown aging'),(0x5888e,'Write shutdown retention signature'),
        (0x58896,'Call retained checksum commit'),(0x658d0,'Retained checksum commit'),
        (0x64600,'Modulo 65536 word sum'),(0x658e6,'Correct retained checksum'),
        (0x5889c,'Call application reset'),(0x56c2a,'Application reset wrapper'),
        (0x20800,'Application startup entry'),(0x51c90,'Volatile RAM test and clear'),
        (0x6429e,'Bulk RAM test/clear writer'),(0x425b8,'Check retention signature'),
        (0x62544,'Retention-check function'),(0x6255e,'Test retained sum'),
        (0x425c8,'Publish retention validation'),(0x65e0c,'Temperature gain seed lookup'),
        (0x65e1c,'Publish demand gain seed'),(0x5ac74,'Set gain admission')] }
    r={a:ram(a,l) for a,l in [
        (0x99c6,'Supply candidate 1 received byte'),(0x99c7,'Supply candidate 2 received byte'),
        (0x9d50,'Supply candidate 1 hysteretic latch'),(0x9d51,'Supply candidate 2 hysteretic latch'),
        (0x9d54,'Shutdown state'),(0x9d6c,'Scheduler absolute tick'),(0xaf8c,'Shutdown hold timestamp'),
        (0x9bcf,'Shutdown admission inhibit'),(0xbe80,'Retention signature'),
        (0xbea4,'Retention checksum compensation word'),(0x9d53,'Fresh initialization flag'),
        (0x9c38,'Demand gain decay admission'),(0x9c3a,'Demand gain')] }
    block=b.node('ram:ffba00:retained-block','ram-region','Retained RAM descriptor interval',doc,
                 {'start':'0xFFBA00','end_exclusive':'0xFFBFFE','length':1534,'space':'cpu-ram'})
    t={a:b.table(a,doc) for a in (0xc4de,0xc4e0,0xc4e2,0xc4e3,0x23080,0x23084,0xb486)}
    for a in (0x58808,0x658d0,0x56c2a,0x62544):
        edge(sub,p[a],'owns','Shutdown or retention software routine')
    for pc,raw,latch in ((0x58830,0x99c6,0x9d50),(0x588a6,0x99c7,0x9d51)):
        edge(p[pc],r[raw],'reads','QSPI received software candidate')
        edge(p[pc],r[latch],'writes','Hysteretic supply latch')
        for a in (0xc4e2,0xc4e3): edge(p[pc],t[a],'reads','Shared hysteresis threshold')
        edge(r[latch],p[0x588f2],'gates','Both candidate latches must be low')
    for a in (0x9d6c,0xaf8c,0x9bcf): edge(p[0x588f2],r[a],'depends-on','Admission gate and elapsed time')
    for a in (0xc4de,0xc4e0): edge(p[0x58808],t[a],'reads','Shutdown timing calibration')
    edge(p[0x588f6],r[0xaf8c],'writes','Refresh hold timestamp')
    edge(p[0x588f2],r[0x9d54],'writes','Publish state 2',trace)
    edge(r[0x9d54],p[0x58888],'gates','State 2 plus further 80 ticks admits final path',trace)
    for a,z in [(0x58888,0x3f24c),(0x58896,0x658d0),(0x658d0,0x64600),(0x5889c,0x56c2a),(0x51c90,0x6429e),(0x425b8,0x62544),(0x62544,0x64600)]:
        edge(p[a],p[z],'calls','Original routine invocation')
    for a in (0x23080,0x23084): edge(p[0x658d0],t[a],'reads','Retained region descriptor')
    edge(p[0x5888e],r[0xbe80],'writes','78AC5B06 shutdown signature',trace)
    edge(p[0x64600],block,'reads','Word sum over descriptor range')
    edge(p[0x658e6],r[0xbea4],'writes','Subtract sum from included word',trace)
    for a in (0xbe80,0xbea4): edge(block,r[a],'contains','Field within retained block')
    edge(p[0x56c2a],p[0x20800],'transfers-to','Decoded RESET then JMP; fixture models boundary')
    edge(p[0x425b8],r[0xbe80],'reads','Compare shutdown signature')
    edge(p[0x6255e],p[0x425c8],'produces-for','Checksum validity result')
    edge(p[0x425c8],r[0x9d53],'writes','Fresh flag, good 0 / corrupt 1',trace)
    edge(r[0x9d53],block,'gates','Fresh initialization controls destructive retained-block test',trace)
    for a in (0x9c38,0x9c3a): edge(p[0x6429e],r[a],'initializes','Volatile bulk test clears field in both valid and invalid retention cases',trace)
    edge(p[0x65e0c],t[0xb486],'reads','ECT based seed lookup')
    edge(p[0x65e1c],r[0x9c3a],'writes','New gain seed',trace)
    edge(p[0x5ac74],r[0x9c38],'writes','Admission on qualified reference run',trace)
    claim(sub,'two-input','Single-low 810-round control blocks reset; both low admit at 720 elapsed ticks, then final path at another 80 ticks.')
    claim(block,'checksum','Signature 78AC5B06 and word-sum zero at reset boundary; one-bit corruption at FFBA02 changes sum to 0100 and triggers fresh initialization.')
    claim(r[0x9c38],'lifecycle','Gain admission remains set up to shutdown reset boundary, clears on both retention validation branches, then sets on new qualified references.')
    claim(r[0x9c3a],'reseed','Gain 0A78 at shutdown boundary is not retained through application startup; both restarts seed 0DE7 from B486 under fixture conditions.')
    for pc,n in [(0x588f2,4),(0x5888e,8),(0x658e6,4),(0x425c8,4),(0x6429e,2),(0x65e1c,4)]:
        eid=f'ev:shutdown-original:{pc:06x}'
        b.records[eid]=dict(id=eid,type='evidence',kind='rom-bytes',status='observed',
            source='Private exact OS 16263425 donor',locator=f'File offset 0x{pc:06X}',
            label='Original instruction bytes',offset=pc,bytes_hex=rom[pc:pc+n].hex(),
            details={'rom_sha256':b.ROM_SHA})
        for stage in ('semantic','validated'):
            ident=f'coverage:{stage}:{pc:06x}:{pc+n:06x}'
            if ident not in previous:
                b.cov(pc,pc+n,stage,eid,'Specific observed shutdown/restart instruction, modeled scope')
                b.records[ident]['evidence']=[eid,trace,replay]
    old=previous['question:delta-latch']
    new=dict(old)
    new['expect']=new.pop('revision')
    new.update(label='FF9C38 no-reference and modeled key-off-like shutdown lifecycle established',
               status='resolved',evidence=old['evidence']+[doc,trace,replay,tests],
               next_step='Bounded modeled key-off/restart complete; separate questions preserve physical and alternate reset gaps.',
               details=dict(old['details'],resolution='Both valid and corrupt retention restart paths clear/reseed gain and latch; no-reference and modeled shutdown now covered.'))
    b.records[new['id']]=new
    b.question('shutdown-physical','Physical supply mapping and hardware reset/retention remain unverified',
               [sub,r[0x99c6],r[0x99c7],block], 'Compare passive bench traces and known pin mapping; verify actual RESET and keep-alive behavior without changing PCM flash.',doc)
    b.question('shutdown-alternate','Alternate reset causes and active boot signature BD38391D',
               [sub,r[0xbe80],r[0x9d53],r[0x9c38]],'Trace non-shutdown reset, signature mismatch and alternate initialization paths separately.',doc)
    return {'summary':'Trace scheduler-driven shutdown, checksum retention and both restart controls',
            'resume':['Review alternate reset causes and active boot signature BD38391D.',
                       'Resolve diagnostic monitor admission upstream of fail/pass helpers.',
                       'Perform complete scheduler-driven coordinated DFCO trial without forcing software state.',
                       'Physical supply input and hardware retention mapping remains a bench boundary.'],
            'records':list(b.records.values())}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('graph',type=Path)
    p.add_argument('rom',type=Path)
    p.add_argument('batch',type=Path)
    a=p.parse_args()
    a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()),a.rom.read_bytes())))
