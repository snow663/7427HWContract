"""Snapshot integrity and optional exact-donor airflow replay."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import airflow as af

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/("airflow_"+name+".csv")).open(newline="") as f:
        return list(csv.DictReader(f))


class AirflowTest(unittest.TestCase):
    def test_counts(self):
        for name,count in (("capture",20),("grids",147),("rows",1064),("predictor",240),
                           ("learning",450),("fallback",33),("scale",80),
                           ("normalization",108),("boot",54)):
            self.assertEqual(len(rows(name)),count,name)

    def test_capture(self):
        for r in rows("capture"):
            self.assertEqual(int(r["pid_10"]),int(r["maf_word"])*625//512)
            if r["invalid"]=="1" or r["first"]=="1":
                self.assertEqual(int(r["maf_word"]),0)
        self.assertEqual(int(rows("capture")[-1]["pid_10"]),40000)

    def test_grids(self):
        for r in rows("grids"):
            self.assertEqual(int(r["charge"]),int(r["grid_sd"])*int(r["pressure"])//96//int(r["temp_divisor"]))

    def test_predictor(self):
        for r in rows("predictor"):
            x={k:int(v) for k,v in r.items() if k not in ("map_words","tps_words")}
            cap=x["cap"]; current=x["current_uncapped"]; predicted=x["predicted_uncapped"]
            final=min(cap,predicted); bounded=min(cap,current)
            if not current or not final:
                final=bounded=current=x["estimate"] or x["maf"]
            self.assertEqual((current,bounded,final),(x["current"],x["bounded"],x["final"]))

    def test_learning_scale(self):
        for r in rows("learning"):
            if r["hold"]=="1": self.assertEqual(r["result"],r["old"])
            else: self.assertTrue(1024<=int(r["result"])<=3072)
        for r in rows("scale"):
            if r["inhibit"]=="1": self.assertEqual(int(r["scale"]),0)
            elif r["running"]=="0" or r["decel_gate"]=="0": self.assertEqual(int(r["scale"]),2048)

    def test_normalization(self):
        for r in rows("normalization"):
            x=int(r["normalized"])
            self.assertEqual(int(r["divisor"]),min(65535,37632*4096//x) if x else 65535)

    def test_boot(self):
        for period,frequency,pid in ((1000,2549,761),(2000,1699,318),(425,4999,4057)):
            r=[x for x in rows("boot") if int(x["period"])==period]
            self.assertEqual(len(r),18)
            self.assertEqual([int(x["running"]) for x in r],[0]*5+[1]*13)
            self.assertEqual([int(x["checked_predictions"]) for x in r],list(range(1,19)))
            self.assertEqual(int(r[-1]["checked_commands"]),13)
            for x in r[1:]:
                self.assertEqual((int(x["frequency"]),int(x["pid_10"])),(frequency,pid))
                self.assertEqual(int(x["charge_maf"]),af.maf_charge(period,int(x["maf_word"])))
            for x in r[5:]:
                self.assertEqual(int(x["command_base"]),min(65535,int(x["final"])*5120//int(x["fuel_divisor"])))
            self.assertTrue(any(x["bank"]!="0000 "*7+"0000" for x in r[5:15]))
            self.assertTrue(all(x["scale"]=="0" and x["gate_ACE5"]=="1" for x in r[15:]))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in af.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)


if __name__=="__main__":
    unittest.main()
