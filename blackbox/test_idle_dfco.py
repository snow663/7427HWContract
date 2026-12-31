"""DFCO airflow and coordinated fuel/spark/air replay snapshot tests."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest
import idle_dfco as model

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"idle_dfco_{name}.csv").open(newline="") as f:
        return [{k:int(v) for k,v in r.items()} for r in csv.DictReader(f)]

class IdleDFCOTest(unittest.TestCase):
    def test_counts(self):
        for name,n in (("edges",3840),("timers",1080),("input",372),("sum",960),("sequence",2394)):
            self.assertEqual(len(rows(name)),n,name)

    def test_admission_and_abort(self):
        for x in rows("edges"):
            if x["mode"]==0 and not(x["request"] and x["scale"]==0 and x["spark_latch"]):
                self.assertEqual((x["state"],x["air"]),(0,x["prior_air"]))
            if x["mode"]!=0 and not x["request"]:
                self.assertIn(x["state"],(0,4))
            if x["mode"]!=0 and not x["request"] and x["prior_air"]<0 and x["sudden"]:
                self.assertEqual((x["state"],x["air"]),(0,0))

    def test_timers(self):
        for x in rows("timers"):
            if x["mode"]==4:
                if x["elapsed"]<32:
                    self.assertEqual(x["air"],x["prior"])
                else:
                    self.assertEqual(x["air"],max(0,x["prior"]-655) if x["prior"]>0 else min(0,x["prior"]+655))
            if x["mode"]==2 and x["request"] and not x["switch"]:
                self.assertEqual(x["state"],2 if x["elapsed"]<1120 else 3)

    def test_input(self):
        r=rows("input")
        for x in r:
            if x["prior_active"]!=x["active"]:
                self.assertEqual(x["prior_count"],1)
                self.assertEqual(x["active"],1-x["pin"])
                self.assertEqual(x["count"],76 if x["active"] else 5)
                if not x["active"]:self.assertEqual((x["armed"],x["fault"]),(0,0))

    def test_sum(self):
        for x in rows("sum"):
            self.assertEqual(x["total"],max(0,min(32767,x["scaled"]+x["correction"]+x["extra"]+x["dashpot"])))
            self.assertGreaterEqual(x["air"]*x["correction"],0)

    def test_coordination(self):
        r=rows("sequence")
        groups={}
        for x in r:
            key=(x["base_angle"],x["rpm"],x["early_switch"],x["fast_exit"])
            groups.setdefault(key,[]).append(x)
            self.assertEqual(x["scale"],0 if x["request"] and x["previous_spark_latch"] else 2048)
            if x["request"] and x["spark_latch"] and not x["previous_spark_latch"]:
                self.assertEqual((x["scale"],x["state"]),(2048,0))
            if x["state"] in (1,2,3):self.assertEqual((x["request"],x["scale"],x["spark_latch"]),(1,0,1))
        self.assertEqual(len(groups),36)
        self.assertEqual({x["state"] for x in r},set(range(5)))
        for key,seq in groups.items():
            self.assertEqual(next(x["step"] for x in seq if x["request"]),241)
            self.assertEqual(seq[-1]["state"],0)
            self.assertEqual(seq[-1]["air"],0)
            if key[-1]:
                x=next(x for x in seq if x["step"]==1230)
                self.assertEqual((x["air"],x["state"],x["scale"]),(0,0,2048))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in model.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
