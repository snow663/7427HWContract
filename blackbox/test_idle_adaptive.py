"""Stock donor idle contributor and learned-reserve regression."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest
import idle_adaptive as ia

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"idle_adaptive_{name}.csv").open(newline="") as f:
        return [{k:int(v) for k,v in r.items()} for r in csv.DictReader(f)]

class IdleAdaptiveTest(unittest.TestCase):
    def test_counts(self):
        for name,count in (("floor",72),("voltage",4608),("trim",1152),("override",144),("secondary",1536),
                           ("long_idle",5760),("redistribute",6048),("slow_reserve",2304),("bleed",96)):
            self.assertEqual(len(rows(name)),count)

    def test_floor_and_voltage(self):
        for r in rows("floor"):
            self.assertEqual(r["active"],int(r["coordinate"]>=r["lower"] if r["prior"] else r["coordinate"]>r["upper"]))
            self.assertEqual(r["floor"],3072*r["active"])
        v=rows("voltage")
        self.assertEqual({r["output"] for r in v if r["active"] and not r["prior_active"]},{205,307,512})
        for r in v:
            if not r["idle"] or r["age"]<800:self.assertEqual(r["count"],r["prior_count"])
            if r["idle"] and r["age"]>=800 and r["count"]==0:self.assertEqual((r["output"],r["active"]),(0,0))

    def test_trim_and_override(self):
        for r in rows("trim"):
            gate=r["idle"] and r["ltft_b2"]<1843 and r["mode"]!=2 and not r["request"] and r["ect"]>185
            self.assertEqual(r["admitted"],int(bool(gate)))
            if not gate:self.assertEqual((r["output"],r["next_stamp"]),(0,r["now"]))
            elif r["elapsed"]>=3200:self.assertEqual(r["output"],384 if not r["gear"] else 128 if r["ac"] else 256)
        for r in rows("override"):
            if r["force"]:self.assertEqual((r["absolute"],r["absolute_enable"],r["correction"]),(4321,1,0))
            elif r["mode"]==2:self.assertEqual((r["absolute_enable"],r["correction"],r["positive"]),(0,r["magnitude"],int(not r["sign"])))

    def test_inactive_options(self):
        for r in rows("secondary"):
            if not r["running"]:self.assertEqual((r["a"],r["c"],r["initial_a"],r["initial_c"]),(0,0,0,0))
            elif not r["hold"]:self.assertEqual((r["a"],r["c"]),(0,0))
        for r in rows("long_idle"):
            self.assertLessEqual(r["counter"],r["prior_counter"])
            if not r["latch"] and not r["prior"]:self.assertEqual((r["a"],r["b"]),(0,0))

    def test_reserve_paths(self):
        for r in rows("redistribute"):
            if r["block_up"] or r["block_down"]:
                self.assertEqual((r["start"],r["reserve"],r["learn"],r["mult"]),(r["prior_start"],r["prior_reserve"],r["prior_learn"],r["prior_mult"]))
            self.assertLessEqual(r["reserve"],1638)
        self.assertTrue(any(r["error"]>0 and r["step"]==0 and r["learn"]>r["prior_learn"] for r in rows("redistribute")))
        for r in rows("slow_reserve"):
            if not r["seen"] or not r["closed"]:self.assertEqual(r["threshold"],0)
            self.assertLessEqual(r["reserve"],1638)
        for r in rows("bleed"):
            if r["vss"]<=512:self.assertEqual((r["removed"],r["reserve"]),(123,r["prior_reserve"]))
            else:self.assertEqual(r["prior_reserve"]-r["reserve"],r["removed"])

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in ia.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
