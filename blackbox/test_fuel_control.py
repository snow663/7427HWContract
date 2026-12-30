"""Checked-in evidence, with optional exact donor execution."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import fuel_control as fc

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/("fuel_"+name+".csv")).open(newline="") as f:
        return list(csv.DictReader(f))

class FuelControlTest(unittest.TestCase):
    def test_counts(self):
        for name,count in (("coolant",1536),("enrichment",280),("decay",165),("mode",64),
                           ("load",160),("mixture",864),("dfco",240),("dfco_sequence",650),("boot",15)):
            self.assertEqual(len(rows(name)),count,name)

    def test_base_grid(self):
        r=rows("coolant")
        for ect in range(256):
            a=r[ect*6:(ect+1)*6]
            self.assertEqual([int(x["map"]) for x in a],[0,4096,6844,12288,20480,65535])
            self.assertEqual(a[0]["base"],a[1]["base"])
            self.assertEqual(a[4]["base"],a[5]["base"])
            self.assertEqual({x["ect"] for x in a},{str(ect)})
        self.assertTrue(all(x["base"]=="4096" for x in r if int(x["ect"])>=128))

    def test_enrichment(self):
        for r in rows("enrichment"):
            if r["running"]=="0":
                self.assertEqual(r["ref_count"],"0")
            if r["mode"]=="0": self.assertGreaterEqual(int(r["base_plus"]),int(r["minimum"]))
        for r in rows("decay"):
            if r["worker"]=="reference":
                self.assertEqual(int(r["after"]),max(0,int(r["before"])-64) if int(r["delta"])>=0 else int(r["before"]))
            else:
                self.assertLessEqual(int(r["after"]),int(r["before"]))

    def test_mode_and_load(self):
        for r in rows("mode"):
            self.assertEqual(int(r["mode"]),2 if r["running"]==r["load_request"]=="1"
                             else int(int(r["tps"])>4 or int(r["vss"])>512))
        for r in rows("load"):
            if int(r["case"]) in (1,2,3,4): self.assertEqual(r["active"],"0")

    def test_ratio(self):
        for r in rows("mixture"):
            v=int(r["ratio"])
            self.assertGreaterEqual(v,3543)
            self.assertEqual(int(r["divisor"]),min(65535,37632*4096//v))

    def test_dfco(self):
        for r in rows("dfco"):
            self.assertEqual(int(r["transient"]),int(bool(int(r["reasons"])&5)))
            if r["request"]=="1":
                self.assertEqual((r["eligible"],r["entry_timer"],r["exit_timer"]),("1","0","0"))
        r=rows("dfco_sequence")
        self.assertEqual([int(x["request"]) for x in r],[0]*241+[1]*4+[0]*400+[1]*5)
        self.assertEqual((r[0]["entry_timer"],r[245]["exit_timer"]),("480","798"))

    def test_boot(self):
        r=rows("boot")
        for i in range(0,len(r),5):
            a=r[i:i+5]
            self.assertEqual([(x["pc"],x["address"],int(x["new"])) for x in a],
                             [("066B04","B4AE",2048),("031B7A","BEA7",12),
                              ("031E9A","ACE5",1),("031B7A","BEA7",4),("05CB98","B4AE",0)])
            self.assertEqual([int(x["event"]) for x in a],[0,0,13,13,15])

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in fc.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__": unittest.main()
