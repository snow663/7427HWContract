"""Snapshot regression and exact-donor offline idle worker tests."""
import csv, importlib.util, os, unittest
from pathlib import Path
import idle_control as ic
ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"idle_{name}.csv").open(newline="") as f:
        return [{k:int(v) if v.lstrip("-").isdigit() else v for k,v in r.items()} for r in csv.DictReader(f)]

class IdleTest(unittest.TestCase):
    def test_counts(self):
        for name,n in (("base",224),("target",768),("gate",768),("air",1728),("spark",1800),
                       ("step",1800),("spark_gate",1152),("rate",384),("feedback",144),
                       ("proportional",1408),("integral",576)):
            self.assertEqual(len(rows(name)),n,name)

    def test_target(self):
        for r in rows("target"):
            self.assertEqual(r["error"],max(-10240,min(10240,r["speed"]-r["target"])))
            self.assertEqual(r["start"],300 if r["gear"] else 700)
            self.assertLessEqual(r["target"],10240 if r["cap"] else 5376)
            self.assertEqual(r["bias"],0)
        for r in rows("base"):
            self.assertIn(r["state"],(0,1,2,3))
            self.assertEqual(r["active"],int(r["state"]>=2))
        self.assertEqual({r["state"] for r in rows("base")},{0,1,2,3})

    def test_admission(self):
        for r in rows("gate"):
            self.assertEqual(r["closed"],int(r["tps"]<4))
            self.assertEqual(r["slow"],int(r["vss"]<512))
            self.assertEqual(r["combined"],r["closed"]&r["slow"])
            if r["error"]>0 and r["admit"]: self.assertEqual(r["delayed"],1)
            if r["inhibit"]: self.assertEqual(r["admit"],0)
        for r in rows("spark_gate"):
            if r["forced"]&4: self.assertEqual(r["admit"],int(bool(r["forced"]&2)))

    def test_air(self):
        for r in rows("air"):
            self.assertEqual(r["total"],max(0,min(32767,r["scaled"]+r["correction_scaled"]+600)))
            self.assertTrue(0<=r["position"]<=400)
            if r["override"]==1: self.assertEqual(r["position"],153)
        for r in rows("proportional"):
            self.assertEqual(r["correction"],-r["magnitude"] if r["error"]>0 else r["magnitude"])
            if not r["seen"] and r["age"]<=80: self.assertEqual(r["magnitude"],0)
        for r in rows("feedback"):
            if r["saturation"] and r["error"]<=0: self.assertEqual(r["increment"],0)
        for r in rows("integral"):
            if r["underspeed_block"] or r["overspeed_block"]:
                self.assertEqual((r["new_offset"],r["new_learned"]),(r["old_offset"],r["learned"]))
            elif r["error"]<0: self.assertGreaterEqual(r["new_learned"],r["learned"])
            else: self.assertLessEqual(r["new_learned"],r["learned"])

    def test_stepper(self):
        for r in rows("step"):
            self.assertLessEqual(abs(r["position"]-r["before"]),1)
            self.assertEqual(r["port_C002"],0xa3|([0,1,3,2][r["phase"]]<<2))
            if r["inhibit"]: self.assertEqual(r["position"],r["before"])
            if r["position"]!=r["before"]:
                self.assertLess(abs(r["position"]-r["target"]),abs(r["before"]-r["target"]))
        for r in rows("rate"):
            self.assertIn(r["rate"],(0,80,100,200,256))
            if not r["due"]: self.assertEqual(r["rate"],r["prior"])
            if r["changed"] and r["rate"]:
                self.assertEqual(r["period"],min(255,(max(8,min(2048,84992//r["rate"]))+4)//8))

    def test_spark(self):
        for r in rows("spark"):
            self.assertEqual(r["subtotal"],320+r["final"])
            self.assertTrue(-192<=r["final"]<=192)
            if not r["enabled"]: self.assertEqual((r["raw"],r["final"]),(0,0))
        selected=[r for r in rows("spark") if r["enabled"] and r["mapindex"]==0 and r["vss"]==0 and r["other"]==0]
        self.assertGreater(next(r["final"] for r in selected if r["error"]==-1280),0)
        self.assertLess(next(r["final"] for r in selected if r["error"]==1280),0)

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in ic.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
