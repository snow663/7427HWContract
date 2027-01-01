"""Append original-ROM alternate restart and report evidence, never reseed."""
import argparse
import hashlib
import json
from pathlib import Path
import semantic_trace_seed as b

def build(graph,rom):
    assert len(rom)==b.SIZE and hashlib.sha256(rom).hexdigest()==b.ROM_SHA
    previous={r['id']:r for r in graph['records']}
    b.existing.update(previous)
    doc=b.evidence('alternate_reset.md','Startup decision and report admission','Alternate restart software contract')
    trace=b.evidence('alternate_reset.csv','196 chronological original-ROM observations, eight restart trials and live source','Restart and scheduled report observations','trace')
    replay=b.evidence('trace_alternate_reset.py','run(): exact donor and signature/qualifier controls','Reproducible original-ROM execution','test')
    tests=b.evidence('test_alternate_reset.py','Three regression tests','Recorded behavior regression checks','test')
    for ev in (doc,trace,replay,tests):
        b.records[ev]['details']['scope']='New bounded modeled CPU execution and derived software interpretation; not physical reset or transmitted frame evidence.'
    def edge(a,z,k,label,ev=doc):
        return b.edge(a,z,k,ev,label,{'scope':'OS 16263425 alternate restart, modeled software only'},suffix='alternate-restart')
    def claim(subject,tag,statement):
        key='alternate-restart:'+tag
        b.claim(subject,key,statement,doc,details={'scope':'Bounded original-ROM replay and static instructions'})
        b.records['claim:'+key]['evidence']=[doc,trace,replay,tests]
    sub=b.node('subsystem:restart-report','subsystem','Active-run restart detection and pending report',doc)
    for dest,kind,label in [
        ('subsystem:startup','depends-on','Startup compares previous active signature'),
        ('subsystem:shutdown-retention','shares-state-with','Shares signature field; active marker does not admit retention'),
        ('subsystem:scheduler','depends-on','Scheduled qualifier and paced report worker')]:
        edge(sub,dest,kind,label)
    edge('system:blackbox',sub,'owns','Active-run restart detection and reporting subsystem')
    p={a:b.code(a,doc,l) for a,l in [
        (0x800,'Boot reset vector entry'),(0x20800,'Application entry'),
        (0x425a6,'Load active signature'),(0x425ac,'Compare prior signature'),
        (0x425b4,'Store active-restart equality flag'),(0x425b8,'Compare shutdown signature'),
        (0x62544,'Retained checksum check'),(0x425ce,'Set fresh flag on nonshutdown signature'),
        (0x425f2,'Fresh flag test'),(0x59cca,'Retained block destructive test'),
        (0x42610,'Publish active signature'),(0x66972,'Seed restart qualifier'),
        (0x31978,'Scheduled qualifier and state worker'),(0x3198c,'Copy initial flags'),
        (0x31ab4,'Read qualifier flags'),(0x31ace,'Publish sticky qualification'),
        (0x31ad2,'Read active-run restart flag'),(0x31ae0,'Set restart report gate'),
        (0x31ae6,'Clear restart report gate'),(0x4e420,'Read restart flag to overwritten stack temporary'),
        (0x4eb08,'Compare elapsed report ticks'),(0x4eb10,'Check restart report gate'),
        (0x4eb18,'Mark pending item 3'),(0x61bde,'Mark item pending'),
        (0x61c1c,'Set pending map bit'),(0x61c2c,'Publish saturated pending count'),
        (0x4eb1e,'Advance last report timestamp')]}
    r={a:b.ram(a,doc,l) for a,l in [
        (0xbe80,'Active or shutdown signature'),(0xaf84,'Previous active signature equality latch'),
        (0x9d53,'Fresh initialization flag'),(0x9c38,'Volatile demand gain admission'),
        (0x9811,'Initial qualification source flags'),(0x9824,'Copied and maintained state flags'),
        (0xace7,'Sticky restart report qualifier'),(0xace4,'Restart report admission'),
        (0x9d6e,'Software tick low word'),(0xa4b8,'Last item 3 report tick'),
        (0xb3ad,'Pending bitmap byte for item 3'),(0xb3b0,'Saturating pending item count')]}
    bit=b.node('ram:ffb3ad:bit3','ram-field','Pending report item 3 bit',trace,{'address':'0xFFB3AD','bit':3,'space':'cpu-ram'})
    item=b.node('report:pending:03','data-field','Pending report index 3 (payload and transport unresolved)',doc)
    pace=b.table(0xefe4,doc)
    edge(sub,p[0x425a6],'owns','Active-run signature test')
    edge(sub,p[0x31978],'owns','Scheduled qualifier')
    edge(sub,p[0x4eb10],'owns','Paced item admission')
    edge(p[0x800],p[0x20800],'transfers-to','Original bootloader reaches application, same active-signature result with retained RAM',trace)
    edge(p[0x425ac],r[0xbe80],'reads','Compare active BD38391D')
    edge(p[0x425b4],r[0xaf84],'writes','Equality converted to 0 or 1',trace)
    edge(p[0x425b8],r[0xbe80],'reads','Compare shutdown 78AC5B06')
    edge(p[0x425b8],p[0x62544],'gates','Only shutdown marker invokes sum check',trace)
    edge(p[0x425ce],r[0x9d53],'writes','Nonshutdown always fresh, regardless of input sum',trace)
    edge(r[0x9d53],p[0x59cca],'gates','Fresh admits destructive retained region test',trace)
    edge(p[0x42610],r[0xbe80],'writes','Every successful observed startup publishes active marker',trace)
    edge(p[0x66972],r[0xace7],'initializes','Seed qualifier to 1')
    edge(p[0x3198c],r[0x9811],'reads','Initial source byte')
    edge(p[0x3198c],r[0x9824],'writes','Copy at first scheduled worker')
    edge(p[0x31ab4],r[0x9824],'reads','Bits 0 or 2 disqualify if qualifier still set')
    edge(p[0x31ace],r[0xace7],'writes','Sticky qualification AND NOT(bit0 OR bit2)',trace)
    edge(p[0x31ad2],r[0xaf84],'reads','Active restart latch')
    edge(r[0xace7],p[0x31ae0],'gates','Qualifier must remain nonzero',trace)
    edge(r[0xaf84],p[0x31ae0],'gates','Active restart must be nonzero',trace)
    for a in (0x31ae0,0x31ae6):edge(p[a],r[0xace4],'writes','Set or clear conjunction',trace)
    edge(p[0x4e420],r[0xaf84],'reads','Stack copy immediately overwritten at 04E426; no behavioral dependency asserted')
    edge(p[0x4eb08],pace,'reads','Pacing constant 32 software ticks')
    for a in (0x9d6e,0xa4b8):edge(p[0x4eb08],r[a],'depends-on','Unsigned 16-bit elapsed ticks')
    edge(r[0xace4],p[0x4eb18],'gates','Only qualified active restart admitted',trace)
    edge(p[0x4eb18],p[0x61bde],'calls','D0=3 pending report index',trace)
    edge(p[0x61c1c],bit,'writes','Set bit 3 on first pending request',trace)
    edge(r[0xb3ad],bit,'contains','Item 3 within pending map byte')
    edge(bit,item,'represents','Pending report index 3')
    edge(p[0x61c2c],r[0xb3b0],'writes','Increment saturated count only on first set')
    edge(p[0x4eb1e],r[0xa4b8],'writes','Advance timestamp even when item already pending',trace)
    claim(r[0xaf84],'marker','Active BD38391D detected in both application entry and reset vector replay; all successful startups rewrite marker, so old state survives separately in FFAF84.')
    claim(r[0x9d53],'sum-gate','Only shutdown marker admits checksum validation; active and unknown zero-sum controls both run destructive patterns, valid shutdown does not.')
    claim(r[0xace7],'qualifier','Independent synthetic source bit 0 and bit 2 suppress sticky qualifier and all item 3 scheduling despite active restart latch.')
    claim(item,'report','Three unblocked active restart cases stage item 3 at software ticks 32 and 64; no non-active or qualifier-blocked case stages item 3. Item 3 is not a DTC number.')
    for pc,n in [(0x425b4,4),(0x425ce,6),(0x42610,8),(0x66972,6),(0x3198c,6),
                 (0x31ace,4),(0x31ae0,4),(0x31ae6,4),(0x4eb18,6),(0x4eb1e,6)]:
        eid=f'ev:alternate-original:{pc:06x}'
        b.records[eid]=dict(id=eid,type='evidence',kind='rom-bytes',status='observed',
          source='Private exact OS 16263425 donor',locator=f'File offset 0x{pc:06X}',
          label='Original instruction bytes',offset=pc,bytes_hex=rom[pc:pc+n].hex(),
          details={'rom_sha256':b.ROM_SHA})
        for stage in ('semantic','validated'):
            ident=f'coverage:{stage}:{pc:06x}:{pc+n:06x}'
            if ident not in previous:
                b.cov(pc,pc+n,stage,eid,'Bounded alternate startup/report instruction')
                b.records[ident]['evidence']=[eid,trace,replay]
    old=previous['question:shutdown-alternate']
    new=dict(old)
    new['expect']=new.pop('revision')
    new.update(status='resolved',label='Active marker and nonshutdown signature startup paths resolved in modeled software',
      evidence=old['evidence']+[doc,trace,replay,tests],
      next_step='Separate open questions retain physical reset, memory-test failure and report payload boundaries.',
      details=dict(old['details'],resolution='Eight restarts distinguish active/unknown/shutdown markers, sum gate, reset-vector path and report qualification.'))
    b.records[new['id']]=new
    b.question('startup-memory-failure','Alternate startup RAM test failure handlers and reset cause',
      [p[0x425f2],p[0x59cca],sub],'Decode 065DC4 and model controlled volatile/retained RAM read faults without modifying ROM.',doc)
    b.question('restart-report-payload','Source of FF9811 bits 0/2 and report index 3 payload/transport',
      [r[0x9811],r[0xace7],item],'Trace input writers and pending-item consumer; establish payload and transport separately.',doc)
    return {'summary':'Resolve active marker, alternate restart and scheduler pending item 3',
      'resume':['Trace remaining startup RAM test failure handler 065DC4.',
                'Follow FF9811 qualification sources and item 3 pending report payload.',
                'Resolve diagnostic monitor admission upstream of fail/pass helpers.',
                'Perform complete scheduler-driven coordinated DFCO trial without forcing software state.',
                'Physical supply and hardware retention mapping remains a bench boundary.'],
      'records':list(b.records.values())}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('graph',type=Path);p.add_argument('rom',type=Path);p.add_argument('batch',type=Path)
    a=p.parse_args()
    a.batch.write_text(json.dumps(build(json.loads(a.graph.read_text()),a.rom.read_bytes())))
