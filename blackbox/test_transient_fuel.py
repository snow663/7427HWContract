"""Snapshot consistency and exact-donor instruction replay."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import transient_fuel as tf

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/("transient_"+name+".csv")).open(newline="") as f:
        return list(csv.DictReader(f))

class TransientTest(unittest.TestCase):
    def test_counts(self):
        for name,count in (("film",1320),("delta",240),("command",432),("cell",720),("learn",960),
                           ("admit",23),("bank",144),("o2",684),("rear",60),("loop",392),
                           ("ready",96),("boot",39)):
            self.assertEqual(len(rows(name)),count,name)

    def test_film(self):
        for r in rows("film"):
            if r["deposit"]=="":
                self.assertEqual((r["command"],r["inventory"]),(r["demand"],r["previous"]))
            else:
                self.assertEqual(int(r["complement"]),max(1,2048-int(r["deposit"])))
                self.assertLessEqual(int(r["effective"]),int(r["complement"]))
        r=rows("film")[:11]
        self.assertEqual((r[3]["demand"],r[3]["command"],r[3]["inventory"]),("1200","1801","1047"))
        self.assertEqual((r[6]["demand"],r[6]["command"]),("100","0"))

    def test_delta(self):
        for r in rows("delta"):
            if int(r["delta"])<-82:
                self.assertEqual(r["extra"],"0")
            self.assertFalse(-81<=int(r["delta"])<0)
            self.assertFalse(0<int(r["delta"])<33)

    def test_command(self):
        for r in rows("command"):
            v=min(65535,int(r["film"])+int(r["extra"]))
            self.assertEqual(v,int(r["total"]))
            self.assertEqual(int(r["bank0"]),min(65535,v*1600//2048))
            self.assertEqual(int(r["bank1"]),min(65535,v*2600//2048))
            self.assertEqual(list(map(int,r["commands"].split())),
                             [int(r["bank1" if k else "bank0"]) for k in (1,0,0,1,0,1,1,0)])

    def test_trim_cell(self):
        for r in rows("cell"):
            self.assertTrue(0<=int(r["cell"])<20)
            if r["mode"]=="0":
                self.assertEqual(int(r["cell"]),(16 if r["aux"]=="1" else 17) if r["qual"]=="5" else (18 if r["aux"]=="1" else 19))
        self.assertEqual({int(r["cell"]) for r in rows("learn")},set(range(20)))
        for r in rows("learn"):
            if r["running"]=="0": self.assertEqual((r["applied0"],r["applied1"]),("2048","2048"))

    def test_bank(self):
        for r in rows("bank"):
            for i in range(2):
                a=max(0,min(4096,int(r[f"st{i}"])+int(r[f"p{i}"])))
                l=int(r[f"lt{i}"])
                if r["mode"]=="2" or r["blend"]=="1":l=max(l,2048)
                self.assertEqual(int(r[f"factor{i}"]),a*l//2048)
            self.assertEqual(int(r["pid06"]),min(255,int(r["st1"])//16))
            self.assertEqual(int(r["pid08"]),min(255,int(r["st0"])//16))

    def test_o2(self):
        r=next(x for x in rows("o2") if (x["loop"],x["air"],x["case"],x["step"])==("4","5000","0","49"))
        self.assertEqual((r["st0"],r["st1"],r["p0"],r["p1"]),("2176","1920","103","-103"))
        for r in rows("rear"):
            for key in ("B2S1","B1S1"):
                expected=int(r["raw_"+key])
                if int(r["ect"])>=147: expected=max(0,min(255,expected-int(r["bias"])))
                self.assertEqual(int(r["corrected_"+key]),expected)
        for r in rows("loop"):
            if r["running"]=="0" or r["ready"]=="0" or r["case"]!="0":self.assertEqual(r["mode"],"0")

    def test_boot(self):
        for period in (1000,2000,425):
            r=[x for x in rows("boot") if int(x["period"])==period]
            self.assertEqual(len(r),13)
            self.assertTrue(any(int(x["total"])>0 for x in r))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in tf.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
