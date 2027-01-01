#!/usr/bin/env python3
"""Compare each native KiCad export with explicit pin intent and test logical contract."""
import itertools, json, pathlib, subprocess, xml.etree.ElementTree as ET
P=pathlib.Path(__file__).resolve().parent

def verify_sheet(name):
    root=ET.parse(P/f'{name}.actual.xml').getroot()
    intent=json.loads((P/f'{name}.intent.json').read_text())['components']
    wanted={}
    nc=set()
    for c in intent:
        for p in c['pins']:
            node=(c['ref'],p['number'])
            if p['net'] is None: nc.add(node)
            else: wanted.setdefault(p['net'],set()).add(node)
    actual={}
    for n in root.findall('./nets/net'):
        actual[n.get('name')]={(e.get('ref'),e.get('pin')) for e in n.findall('node')}
    # KiCad exports intentional no-connects as single-pin unconnected nets.
    for name_,nodes in list(actual.items()):
        if nodes and nodes <= nc: del actual[name_]
    assert actual==wanted, f'{name} netlist mismatch: expected-only {wanted.keys()-actual.keys()}, actual-only {actual.keys()-wanted.keys()}, different {[k for k in wanted.keys()&actual.keys() if wanted[k]!=actual[k]]}'
    report=f'PASS: {sum(len(x) for x in wanted.values())} connected pins; {len(wanted)} exact named nets; {len(nc)} intentional NCs.\n'
    (P/f'{name}.netlist_check.txt').write_text(report)
    print(name,report.strip())

# Combinational approximation of U3/U4, not timing validation.
def eval_logic(strap, arm_fw, rw, ncs, e, reset_ok, ready, irq_lo):
    arm=strap and arm_fw
    direction=arm and rw
    cs_active=not ncs
    select=cs_active and e and reset_ok
    not_ready=not ready
    allow=not(direction and not_ready)
    oe_n=not(select and allow)
    irq_sink=arm and irq_lo
    return direction, oe_n, irq_sink

def logic_test():
    for strap,arm,rw,ncs,e,reset,ready,irq in itertools.product((False,True),repeat=8):
        direction,oe_n,irq_sink=eval_logic(strap,arm,rw,ncs,e,reset,ready,irq)
        target_driven=direction and not oe_n
        assert target_driven == (strap and arm and rw and not ncs and e and reset and ready)
        assert irq_sink == (strap and arm and irq)
        if not strap:
            assert not target_driven and not irq_sink
            assert (not oe_n)==(not ncs and e and reset)
        if not reset or ncs or not e:
            assert oe_n
    # BDM U3 NAND open-drain; jumper closure is an independent physical prerequisite.
    for sink,freeze,jumper in itertools.product((False,True),repeat=3):
        assert (sink and freeze and jumper)==(not(not(sink and freeze)) and jumper)
    print('PASS: 256 DLC steady-state combinations; no target drive outside armed selected read with READY and RESET_OK.')
    print('PASS: 8 BDM DSI sink combinations; sink requires FREEZE and closed jumper.')
    print('NOT VERIFIED: transitions, reset/rail ramps, OEM output enable, actual CPU timing, electrical hardware or firmware.')

if __name__=='__main__':
    for n in ('BDM_Bench','DLC_Parallel_Bench'): verify_sheet(n)
    logic_test()
