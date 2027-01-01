"""Path and stack contract regressions, original-ROM sampled replay and full regeneration."""
import json,os,random,unittest
from pathlib import Path
from itertools import product
from types import SimpleNamespace
import table_axis_bounds as a
import table_axis_shapes as sh
import table_call_contracts as c
import table_stack_contracts as sc
import table_axis_path_solver as ps
import table_axis_path_pass as p
import execution_coverage as cov
from disassemble import Op
ROOT=a.ROOT
def textrows(rs):return [{k:str(v) for k,v in r.items()} for r in rs]

class PathPass(unittest.TestCase):
    def test_stack_reject_unsafe(self):
        def make(ins):
            return SimpleNamespace(code={2*i:op for i,op in enumerate(ins+[Op(2,'rts','','exit')])},data=bytes(32))
        push=Op(2,'move.l','d5, -(a7)')
        pop=Op(2,'move.l','(a7)+, d5')
        self.assertIsNone(sc.inspect(make([push]),0))
        self.assertIsNone(sc.inspect(make([push,Op(2,'move.l','(a7)+, d6')]),0))
        self.assertIsNone(sc.inspect(make([Op(2,'move.w','d0, $9000.w')]),0))
        self.assertIsNone(sc.inspect(make([Op(2,'move.w','d0, (a0)')]),0))
        con=sc.inspect(make([push,Op(2,'moveq','#$1, d5'),pop]),0)
        self.assertIn('d5',con.preserved);self.assertEqual(con.stack_bytes,4)
        con=sc.inspect(make([Op(2,'moveq','#$1, d5'),push,pop]),0)
        self.assertNotIn('d5',con.preserved)
        con=sc.inspect(make([Op(2,'move.w','d0, $a000.w')]),0)
        self.assertEqual(con.stores,((0xffa000,2),))
        v=a.State({(('mem',0xff9fff),16):a.exact(2,16),(('mem',0xffa002),16):a.exact(3,16),
                   (('reg','d0'),16):a.exact(9,16)})
        q=con.apply(v,b'',False)
        self.assertEqual(a.get(q,('mem',0xff9fff),16,b'',False).hi,65535)
        self.assertEqual(a.get(q,('mem',0xffa002),16,b'',False).hi,3)
        self.assertEqual(a.get(q,('reg','d0'),16,b'',False).hi,9)

    def test_path_arithmetic(self):
        # Exhaust all byte pairs, with operand boxes crossing carry; check
        # exact branch projection from the actual split modular ranges.
        for lo,hi in [(0,255),(5,60),(120,140),(240,255)]:
            for yl,yh in [(0,255),(1,1),(10,30),(127,129)]:
                s=a.State({(('reg','d0'),8):a.V(lo,hi),(('reg','d1'),8):a.V(yl,yh)})
                for n in ('add','sub'):
                    variants=ps.transfer(s,Op(2,n+'.b','d1, d0'),b'',False)
                    for x,y in product(range(lo,hi+1),range(yl,yh+1)):
                        z=x+y if n=='add' else x-y
                        carry=z<0 or z>255
                        states=[q for v in variants for q in ps.branch(v,'bcs',carry,b'',False)]
                        self.assertTrue(any(a.get(q,('reg','d0'),8,b'',False).lo<=z%256<=a.get(q,('reg','d0'),8,b'',False).hi for q in states))
        # Signed division truncation toward zero; exact word quotient and overflow.
        for x in [-2147483648,-65537,-257,-1,0,257,65537,2147483647]:
            s=a.State({(('reg','d0'),32):a.exact(x,32)})
            variants=ps.transfer(s,Op(4,'divs.w','#$3, d0'),b'',False)
            q=(-1 if x<0 else 1)*(abs(x)//3);ov=not -32768<=q<=32767
            states=[r for v in variants for r in ps.branch(v,'bvs',ov,b'',False)]
            expected=(x if ov else q)&65535
            self.assertTrue(any(a.get(r,('reg','d0'),16,b'',False).lo<=expected<=a.get(r,('reg','d0'),16,b'',False).hi for r in states))

    def test_snapshot(self):
        stats=json.loads((ROOT/'table_axis_path_pass.json').read_text())
        self.assertEqual(stats['effective_categories'],{'local_bound':367,'conditional_shared_bound':81,'conditional_direct_writer_bound':26,'unbounded':5})
        self.assertEqual(stats['newly_bounded'],31)
        self.assertEqual(stats['refined_axes'],39)
        self.assertEqual(stats['shape_summary']['grid_status'],{'conditional_envelope':21,'local_envelope':42,'upper_bound_exceeds_stride':2})
        axes=a.rows(ROOT/'table_axis_path_bounds.csv')
        self.assertEqual(len(axes),479)
        for r in axes:
            if r['category'] not in sh.OK or not r['observed_max']:continue
            self.assertGreaterEqual(int(r['axis_max']),int(r['observed_max']),r)
            self.assertLessEqual(int(r['axis_min']),int(r['observed_min']),r)
        summary,rs=sh.collect(axes)
        self.assertEqual(summary,stats['shape_summary'])
        self.assertEqual(textrows(rs),a.rows(ROOT/'table_axis_path_shapes.csv'))
        self.assertEqual(len(a.rows(ROOT/'table_axis_path_copy_proofs.csv')),4)

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor required')
    def test_regeneration(self):
        data=cov.donor(Path(os.environ['BLACKBOX_BIN']))
        stats,*rows=p.run(data)
        self.assertEqual(stats,json.loads((ROOT/'table_axis_path_pass.json').read_text()))
        for name,rs in zip(('table_stack_contracts.csv','table_axis_path_direct_writers.csv','table_axis_inductive_bounds.csv',
                            'table_axis_path_bounds.csv','table_axis_path_changes.csv','table_axis_path_shapes.csv','table_axis_path_copy_proofs.csv'),rows):
            self.assertEqual(textrows(rs),a.rows(ROOT/name),name)

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor required')
    def test_original_stack_helpers(self):
        from actuator_path import Replay
        import unicorn as uc
        data=cov.donor(Path(os.environ['BLACKBOX_BIN']))
        scan=a.Scan(data);scan.call_summaries,_=c.derive(scan);cs,_=sc.derive(scan)
        f=Replay(data);rng=random.Random(16263425)
        reg=lambda name:getattr(f.reg,'UC_M68K_REG_'+name.upper())
        writes=[]
        f.cpu.hook_add(uc.UC_HOOK_MEM_WRITE,lambda cpu,access,addr,size,value,ctx:writes.append((addr&0xffffff,size)))
        cases=0
        for entry in (0x64890,0x60630,0x654d4,0x65244,0x5e850,0x5ff34):
            con=cs[entry]
            for i in range(32):
                for adr in (0x9d0d,0x9d14,0x9c9c,0x98cc,0x98c4,0x991a,0xbe60,0xbe66,0xa63a,0xa63e,0x9a94,0x9a8e,0xa640,0xa656,0xaf92):
                    f.put(adr,rng.getrandbits(16),2)
                f.put(0x98cc,i&1);f.put(0xa614,rng.getrandbits(32),4)
                state={r:rng.getrandbits(32) for r in c.REGS-{'a7'}}
                for r,v in state.items():f.cpu.reg_write(reg(r),v)
                writes.clear();f.call(entry,state['d0'])
                self.assertEqual(f.cpu.reg_read(reg('a7')),0xffdfe4)
                for r in con.preserved:self.assertEqual(f.cpu.reg_read(reg(r)),state[r],(hex(entry),r))
                for addr,size in writes:
                    self.assertTrue(any(lo<=addr and addr+size<=lo+w for lo,w in con.stores) or 0xffdfe0-con.stack_bytes<=addr and addr+size<=0xffdfe0,(hex(entry),hex(addr),size))
                cases+=1
        self.assertEqual(cases,192)

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact donor required')
    def test_original_signed_and_barometric(self):
        from actuator_path import Replay
        from grids import predict
        data=cov.donor(Path(os.environ['BLACKBOX_BIN']))
        f=Replay(data);cases=0
        # All 2561 in-clamp signed inputs, plus raw extremes/outside clamps.
        for raw in (*range(-1280,1281),-32768,-1281,1281,32767):
            v=max(-1280,min(1280,raw))
            if v<-256:end,expected=0x26240,(v+1280)*128//51
            elif v<256:end,expected=0x26260,(v+256)*256//51
            else:end,expected=0x26278,(v-256)*128//51
            f.put(0xa286,raw&65535,2)
            actual=f.call(0x2620e,0xface0000,end=end)&65535
            self.assertEqual(actual,expected);cases+=1
        for raw in range(256):
            expected=max(-853,min(3200,(raw-54)*16))+853
            f.put(0xbe84,raw)
            for start,end in ((0x32a42,0x32a6a),(0x32b0c,0x32b34)):
                self.assertEqual(f.call(start,0xbeef0000,end=end)&65535,expected);cases+=1
        reg=lambda x:getattr(f.reg,'UC_M68K_REG_'+x)
        for x,y in product((0,1,255,256,511,1024,1792,2047,2048),(0,1,255,256,511,767,768)):
            f.cpu.reg_write(reg('A0'),0x86ec);f.cpu.reg_write(reg('D1'),y);f.cpu.reg_write(reg('D2'),18)
            v=f.call(0x6536c,x)&65535
            self.assertEqual(v,predict(data,0x86ec,18,x,y,2,False));self.assertLessEqual(v,20480);cases+=1
        for prev,current in product((0,1,0x2000,0x48a4,0x5400),(0,1,0x2000,0x48a4,0x5400)):
            f.cpu.reg_write(reg('A6'),0xffde00);f.cpu.reg_write(reg('D7'),prev)
            f.call(0x38d46,current,end=0x38d5e)
            v=f.read(0xbe86,2)
            self.assertTrue(min(prev,current)<=v<=max(prev,current))
            self.assertLessEqual(v,0x5400);cases+=1
        self.assertEqual(cases,3165)
