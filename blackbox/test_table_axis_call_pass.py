"""Snapshot, fail-closed contracts, and independent original-ROM leaf replays."""
import json
import os
from pathlib import Path
from types import SimpleNamespace
import unittest
from itertools import product
import random

import table_axis_bounds as a
import table_axis_call_pass as p
import table_call_contracts as c
import table_axis_shapes as sh
import execution_coverage as cov
from disassemble import Op

ROOT=a.ROOT

class CallPass(unittest.TestCase):
    def test_reject_unknown_effects(self):
        for op in (Op(2,'move.w','d0, (a1)'),Op(2,'move.w','(a1)+, d0'),
                   Op(2,'move.l','d0, a7'),Op(2,'movem.l','d0-d7, -(a7)'),
                   Op(2,'jsr','', 'call',10),Op(2,'trap','#1','exit'),
                   Op(2,'bra.b','','jump',0),Op(2,'bra.b','','jump',12),
                   Op(2,'dbra','d0,','branch',0),Op(2,'unlk','a6')):
            scan=SimpleNamespace(code={0:op,2:Op(2,'rts','','exit')},data=bytes(4))
            self.assertIsNone(c.inspect(scan,0),op)
        scan=SimpleNamespace(code={0:Op(2,'nop',''),2:Op(2,'rts','','exit')},data=bytes(4))
        self.assertEqual(c.inspect(scan,0).preserved,c.REGS-{'a7'})

    def test_apply(self):
        contract=c.Contract(0,(),(),frozenset({'a1','d2','a6'}),{('d0',16):a.V(0,255)},'')
        state=a.State({(('reg','d2'),16):a.V(0,2048),(('reg','d3'),16):a.exact(5,16),
                       (('frame',-4),16):a.V(0,1024),(('mem',0xff9c84),16):a.V(0,2048)},
                      (('reg','d2'),('imm',0),16,'test'))
        result=contract.apply(state,b'',False)
        self.assertEqual(a.get(result,('reg','d2'),16,b'',False).hi,2048)
        self.assertEqual(a.get(result,('reg','d0'),16,b'',False).hi,255)
        self.assertEqual(a.get(result,('reg','d3'),16,b'',False).hi,65535)
        self.assertEqual(a.get(result,('frame',-4),16,b'',False).hi,1024)
        self.assertEqual(a.get(result,('mem',0xff9c84),16,b'',False).hi,2048)
        self.assertIsNone(result.cmp)
        contract.preserved=frozenset({'a1','d2'})
        self.assertEqual(a.get(contract.apply(state,b'',False),('frame',-4),16,b'',False).hi,65535)

    def test_snapshot_and_replay_extrema(self):
        summary=json.loads((ROOT/'table_axis_call_pass.json').read_text())
        self.assertEqual(summary['effective_categories'],{'local_bound':346,'conditional_shared_bound':77,
                         'conditional_direct_writer_bound':20,'unbounded':36})
        self.assertEqual(summary['newly_bounded'],41)
        self.assertEqual(summary['deep_slice_improvements'],8)
        self.assertEqual(summary['leaf_contracts'],55)
        self.assertEqual(summary['direct_calls_with_contract'],222)
        axes=a.rows(ROOT/'table_axis_call_bounds.csv')
        for r in axes:
            if r['category'] not in sh.OK or not r['observed_max']:continue
            self.assertGreaterEqual(int(r['axis_max']),int(r['observed_max']),r)
            self.assertLessEqual(int(r['axis_min']),int(r['observed_min']),r)
        new=next(r for r in axes if r['pc']=='0x03FE08' and r['axis']=='x')
        self.assertEqual(new['axis_max'],'2048')
        summary2,shapes=sh.collect(axes)
        self.assertEqual(summary2,summary['shape_summary'])
        self.assertEqual(p.strings(shapes),a.rows(ROOT/'table_axis_call_shapes.csv'))

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor not supplied')
    def test_exact_rom_regeneration(self):
        data=cov.donor(Path(os.environ['BLACKBOX_BIN']))
        summary,contracts,axes,changes,shapes,raw,producers,autos=p.run(data)
        self.assertEqual(summary,json.loads((ROOT/'table_axis_call_pass.json').read_text()))
        for name,rs in [('table_call_contracts.csv',contracts),('table_axis_call_bounds.csv',axes),
                        ('table_axis_call_changes.csv',changes),('table_axis_call_shapes.csv',shapes),
                        ('table_axis_call_raw.csv',raw),('table_axis_call_producers.csv',producers),
                        ('table_axis_call_direct_writers.csv',autos)]:
            self.assertEqual(p.strings(rs),a.rows(ROOT/name),name)

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor not supplied')
    def test_original_helper_register_replays(self):
        from actuator_path import Replay
        from grids import predict
        data=cov.donor(Path(os.environ['BLACKBOX_BIN']))
        scan=a.Scan(data);cs,_=c.derive(scan)
        rng=random.Random(16263425)
        f=Replay(data)
        reg=lambda name:getattr(f.reg,'UC_M68K_REG_'+name.upper())
        def trial(entry,values,d0):
            state={r:rng.getrandbits(32) for r in c.REGS-{'a7'}}
            state.update(values,d0=d0)
            for r,v in state.items():f.cpu.reg_write(reg(r),v)
            f.call(entry,d0)
            contract=cs[entry]
            for r in contract.preserved:self.assertEqual(f.cpu.reg_read(reg(r)),state[r],(hex(entry),r))
            self.assertEqual(f.cpu.reg_read(reg('a7')),0xffdfe4)
            for (r,w),v in contract.bounded.items():
                actual=f.cpu.reg_read(reg(r))&a.MASK[w]
                self.assertTrue(v.lo<=actual<=v.hi,(hex(entry),r,w,actual,v))
            return f.cpu.reg_read(reg('d0'))&65535
        cases=0
        for entry,base,stride,width,signed in ((0x6536c,0x800c,26,2,False),(0x65588,0xca1a,20,1,False),
                                               (0x65300,0xe790,154,2,True)):
            self.assertTrue({'a1','a4','d6','d7','d2'}.issubset(cs[entry].preserved))
            for x,y in product((0,1,255,256,511,1024),(0,1,255,256,511,1024)):
                result=trial(entry,{'a0':base,'d1':y,'d2':stride},x)
                self.assertEqual(result,predict(data,base,stride,x,y,width,signed));cases+=1
        for v in range(256):
            trial(0x65348,{},0x8ea40000|v);cases+=1
            f.put(0xbe84,v)
            trial(0x64b60,{},rng.getrandbits(32));cases+=1
        self.assertEqual(cases,620)
