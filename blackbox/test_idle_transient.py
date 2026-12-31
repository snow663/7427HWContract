"""Snapshot invariants and original CPU32 worker replay."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest
import idle_transient as it

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"idle_transient_{name}.csv").open(newline="") as csvfile:
        return [{k:int(v) for k,v in r.items()} for r in csv.DictReader(csvfile)]

class IdleTransientTest(unittest.TestCase):
    def test_counts(self):
        for name,num in (("target",512),("speed",1344),("start",3600),
                         ("accessory",3360),("auxiliary",144),("dashpot",3104)):
            self.assertEqual(len(rows(name)),num)

    def test_target(self):
        for r in rows("target"):
            if r["gear"]!=r["old_gear"] or not r["running"]:
                self.assertEqual(r["output"],r["target"])
            elif not r["floor"]:
                self.assertLessEqual(abs(r["output"]-r["prior"]),3)
        for r in rows("speed"):
            if r["blocked"]:self.assertEqual(r["speed_add"],0)
            if not r["enabled"]:self.assertEqual(r["air"],0)
            self.assertLessEqual(r["speed_add"],640)

    def test_start(self):
        for r in rows("start"):
            if not r["gate"]:self.assertEqual(r["output"],0)
            elif r["now"]<r["deadline"]:self.assertEqual(r["output"],r["prior"])
            self.assertLessEqual(abs(r["output"]),abs(r["prior"]))
            self.assertGreaterEqual(r["output"]*r["prior"],0)

    def test_accessory(self):
        r=rows("accessory")
        self.assertLess(min(x["air"] for x in r),0)
        self.assertGreater(max(x["air"] for x in r),0)
        for x in r:
            if not x["running"]:
                self.assertEqual((x["air"],x["inhibit"],x["load"]),(0,0,0))
            if x["running"]:self.assertEqual(x["nonzero"],int(x["air"]!=0))
        for x in rows("auxiliary"):
            if x["request"] and not x["prior"]:
                self.assertEqual((x["next_hold"],x["next_lock"],x["next_air"],x["next_inhibit"]),(0,0,0,0))

    def test_dashpot(self):
        r=rows("dashpot")
        self.assertEqual({x["decaying"] for x in r},{0,1})
        self.assertEqual({x["departure_latch"] for x in r},{0,1})
        for x in r:
            if x["running"]:self.assertEqual(x["feedback_enable"],int(x["follower"]<=512))
            else:self.assertEqual((x["follower"],x["air"],x["feedback_enable"]),(0,0,1))
            if x["cap"] and x["vss"]<=768:self.assertEqual(x["final"],0)
        self.assertTrue(any(x["tps"]==0 and x["follower"]>512 for x in r))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in it.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
