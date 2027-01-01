"""Snapshot invariants and exact-donor original worker/scheduler regression."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest
import idle_state as state

ROOT=Path(__file__).resolve().parent
def rows(name):
    with (ROOT/f"idle_state_{name}.csv").open(newline="") as stream:
        return [{k:(v if k=="order" else int(v)) for k,v in r.items()} for r in csv.DictReader(stream)]

class IdleStateTest(unittest.TestCase):
    def test_counts(self):
        for name,n in (("range",32),("supply",44),("selector",2880),("shift_air",1536),("map_gate",144),("temp",100),("override",2048),("boot",564)):
            self.assertEqual(len(rows(name)),n)

    def test_range_and_supply(self):
        r=rows("range")
        self.assertEqual({x["pattern"]:x["normalized"] for x in r},{0:3,1:3,2:3,3:2,4:4,5:6,6:0,7:1})
        for x in rows("supply"):
            self.assertEqual(x["inhibit"],int(x["power"] and (x["voltage"]<85 or x["voltage"]>171)))
            self.assertEqual(x["low_rate"],int(x["power"] and x["voltage"]<=105))

    def test_transition(self):
        r=rows("selector")
        self.assertEqual({x["action"] for x in r},{0,1,2,3})
        for x in r:
            if x["action"]==1:self.assertEqual((x["selector"],x["pending"],x["inhibit"]),(0,0,1))
            if x["action"] in (2,3):self.assertEqual((x["selector"],x["pending"],x["inhibit"]),(1,0,1))
            if x["action"]==3:self.assertEqual(x["air"],100)
        for x in rows("shift_air"):
            if not x["running"]:self.assertEqual((x["air"],x["inhibit"]),(x["prior"],x["prior_inhibit"]))
            elif x["pending"]:self.assertLessEqual(x["air"],x["cap"])
            elif x["now"]>=1000 and x["error"]>=-384:self.assertEqual(x["air"],0)

    def test_map_and_override(self):
        for x in rows("map_gate"):
            if not x["admitted"]:self.assertEqual(x["flag"],0)
            elif x["prior_admitted"]:self.assertEqual(x["flag"],int(x["map"]-x["prior_map"]>=717))
        for x in rows("override"):
            if x["force"]:self.assertEqual((x["direct"],x["blocked"],x["absolute"]),(1,1,123))
            if x["normal"]:self.assertEqual((x["direct"],x["offset"],x["homing"],x["supply_inhibit"]),(0,0,0,0))

    def test_scheduler(self):
        r=rows("boot")
        self.assertEqual([x["tick"] for x in r],list(range(1,565)))
        self.assertEqual({x["selector"] for x in r if x["running"]},{0,1})
        self.assertTrue(any(x["admit"] for x in r))
        self.assertTrue(any(x["inhibit"] for x in r))
        self.assertTrue(any(x["supply_inhibit"] for x in r))
        for i,x in enumerate(r):
            self.assertLessEqual(x["desired"],400)
            self.assertLessEqual(x["position"],400)
            self.assertEqual(x["phase"]&3,x["phase"])
            if i: self.assertEqual(x["order"].startswith("0500F2"),r[i-1]["rate"]!=0)
            else: self.assertTrue(x["order"].startswith("0500F2"))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in state.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
