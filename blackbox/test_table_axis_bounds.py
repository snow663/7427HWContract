"""Regression tests for bounded CFG analysis and mathematical shape views."""
import json
import os
from pathlib import Path
import unittest
import csv
import table_axis_bounds as a
import table_axis_shapes as sh
import execution_coverage as cov

ROOT=a.ROOT
class AxisBounds(unittest.TestCase):
    def test_low_word_crossing_copy(self):
        from disassemble import Op
        s=a.State({})
        a.setval(s,('reg','d6'),16,a.V(0,4096),b'',False)
        self.assertEqual(a.get(s,('reg','d6'),32,b'',False).hi,0xffff1000)
        d=a.transfer(s,Op(2,'move.l','d6, d0'),b'',False)
        self.assertEqual(a.get(d,('reg','d0'),16,b'',False),a.V(0,4096))
        # Big-endian overlapping stores invalidate an older word.
        a.setval(d,('mem',0xff9800),16,a.exact(16,16),b'',False)
        a.setval(d,('mem',0xff9801),8,a.exact(0,8),b'',False)
        self.assertEqual(a.get(d,('mem',0xff9800),16,b'',False).hi,65535)

    def test_compare_and_projection(self):
        # Exhaustive verification of sampled byte interval branch refinements
        # on unsigned/signed/zero comparisons.
        for alo,ahi in ((0,7),(125,131),(250,255),(0,255),(30,53)):
            for blo,bhi in ((0,0),(4,5),(127,130),(255,255),(40,75)):
                for name,fn in [('bcc',lambda x,y:x>=y),('bcs',lambda x,y:x<y),
                                ('bhi',lambda x,y:x>y),('bls',lambda x,y:x<=y),
                                ('beq',lambda x,y:x==y),('bne',lambda x,y:x!=y),
                                ('bge',lambda x,y:a.signed(x,8)>=a.signed(y,8)),
                                ('blt',lambda x,y:a.signed(x,8)<a.signed(y,8))]:
                    s=a.State({(('reg','d0'),8):a.V(alo,ahi),(('reg','d1'),8):a.V(blo,bhi)},(('reg','d0'),('reg','d1'),8,'compare'))
                    for taken in (0,1):
                        q=a.compare_branch(s,name,taken,b'',False)
                        for x in range(alo,ahi+1):
                            for y in range(blo,bhi+1):
                                if fn(x,y)==bool(taken):
                                    self.assertIsNotNone(q)
                                    aa=a.get(q,('reg','d0'),8,b'',False);bb=a.get(q,('reg','d1'),8,b'',False)
                                    self.assertTrue(aa.lo<=x<=aa.hi and bb.lo<=y<=bb.hi)

    def test_snapshot(self):
        s=json.loads((ROOT/'table_axis_bounds.json').read_text())
        rs=a.rows(ROOT/'table_axis_bounds.csv')
        self.assertEqual(len(rs),479)
        self.assertEqual(s['categories'],{'local_bound':308,'conditional_shared_bound':76,'unbounded':77,'conditional_direct_writer_bound':18})
        for r in rs:
            if r['category'] not in sh.OK:continue
            v=int(r['axis_max'])
            self.assertEqual(int(r['needed_knots_upper']),sh.knot(v))
            self.assertEqual(int(r['pair_fetch_knots_upper']),v//256+2)
            if r['observed_max']!='':
                self.assertLessEqual(int(r['observed_max']),v)
                self.assertGreaterEqual(int(r['observed_min']),int(r['axis_min']))
        summary,shapes=sh.collect()
        self.assertEqual(summary,json.loads((ROOT/'table_axis_shapes.json').read_text()))
        self.assertEqual([{k:str(v) for k,v in r.items()} for r in shapes],a.rows(ROOT/'table_axis_shapes.csv'))
        ve=next(r for r in shapes if r['consumer_pcs']=='0x033E32')
        self.assertEqual((ve['active_columns_upper'],ve['rows_upper'],ve['stride_elements']),(13,9,13))
        spark=next(r for r in shapes if r['consumer_pcs']=='0x025A66')
        self.assertEqual((spark['active_columns_upper'],spark['rows_upper'],spark['stride_elements']),(19,16,20))

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor not supplied')
    def test_original_rom_regeneration(self):
        s,r,p,w=a.report(cov.donor(Path(os.environ['BLACKBOX_BIN'])))
        self.assertEqual(s,json.loads((ROOT/'table_axis_bounds.json').read_text()))
        for name,rs in (('table_axis_bounds.csv',r),('table_axis_producers.csv',p),('table_axis_direct_writers.csv',w)):
            self.assertEqual([{k:str(v) for k,v in row.items()} for row in rs],a.rows(ROOT/name),name)
