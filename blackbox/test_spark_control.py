"""Snapshot regression and read-only exact-image replay of ignition workers."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest
import spark_control as sc

ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"spark_{name}.csv").open(newline="") as f:
        return list(csv.DictReader(f))

class SparkTest(unittest.TestCase):
    def test_counts(self):
        for name,n in (("pid",365),("indices",256),("base",800),("knock",1296),
                       ("severity",792),("limits",810),("timing",960),("phase",480),
                       ("decel",3096),("dwell",1536),("boot",54)):
            self.assertEqual(len(rows(name)),n,name)

    def test_pid(self):
        for r in rows("pid"):
            a=int(r["internal"])
            self.assertEqual(int(r["pid_0E"]),max(0,min(255,int(a/8)+128)))
        targets={int(r["internal"]):int(r["pid_0E"]) for r in rows("pid")}
        self.assertEqual([targets[i] for i in (-16,-8,0,8,16)],[126,127,128,129,130])

    def test_indices(self):
        for r in rows("indices"):
            e=int(r["ect"])
            self.assertEqual(int(r["index"]),16*e)
            self.assertEqual(int(r["nonlinear_index"]),max(0,min(4096,16*(e-17) if e<=177 else 2560+32*(e-177))))

    def test_additive(self):
        keys=("base","coolant","iat_term","mixture","secondary_term","baro_term","adaptive_add")
        for r in rows("base"):
            self.assertEqual(int(r["subtotal"]),sum(int(r[k]) for k in keys))
            self.assertEqual(int(r["low_tps_map"]),int(int(r["tps_code"])<4+2*int(r["prior_low_tps_map"])))
        for key in ("base","coolant","iat_term","mixture","baro_term"):
            self.assertGreater(len({r[key] for r in rows("base")}),1,key)

    def test_knock(self):
        for r in rows("knock"):
            if r["active"]=="0": self.assertEqual((r["retard"],r["learned"]),("0","0"))
            self.assertEqual(int(r["corrected"]),560-sum(int(r[x]) for x in ("retard","learned","other_retard")))
        self.assertTrue(any(int(r["retard"])>0 and int(r["learned"])>0 for r in rows("knock")))
        for r in rows("severity"):
            self.assertTrue(0<=int(r["index"])<=16)
            self.assertTrue(0<=int(r["timer"])<=9)
        self.assertIn("16",{r["index"] for r in rows("severity")})
        self.assertIn("0",{r["index"] for r in rows("severity")})

    def test_limit(self):
        for r in rows("limits"):
            self.assertGreaterEqual(int(r["bounded"]),int(r["phase_floor"]))
            self.assertEqual(r["final"],r["bounded"] if r["enabled"]=="1" else "0")

    def test_timing_and_dwell(self):
        for r in rows("timing"):
            self.assertEqual(int(r["phase"]),int(r["predicted_period"])*171//256)
            self.assertEqual(int(r["pid_0E"]),max(0,min(255,int(int(r["angle"])/8)+128)))
            writes=[v.split(":") for v in r["writes"].split()]
            self.assertEqual([v[1] for v in writes[-6:]],["8072","8074","8076","807A","807C","8078"])
            self.assertEqual(len([v for v in writes if v[1]=="8040"]),1)
        for r in rows("dwell"):
            self.assertEqual(int(r["command"]),min(1664,sum(int(r[k]) for k in ("nominal","extra","compensation"))))

    def test_phase(self):
        for r in rows("phase"):
            rpm=int(r["rpm"])
            if not 5120<rpm<15360:
                self.assertEqual((r["latch"],r["phase"],r["offset"],r["limit"]),(r["prior_latch"],"900","180","800"))
            if r["prior_signal"]=="1" and r["signal"]=="0" and 5120<rpm<15360:
                self.assertEqual(r["latch"],"1")

    def test_deceleration(self):
        r=[x for x in rows("decel") if (x["base"],x["ect"],x["slow"],x["hardcase"])==("320","130","0","0")]
        self.assertIn("2",{x["mode"] for x in r})
        self.assertIn("3",{x["mode"] for x in r})
        self.assertTrue(any(x["angle"]=="-160" for x in r))
        self.assertEqual(r[-1]["angle"],"320")
        self.assertIn("1",{x["mode"] for x in rows("decel") if x["hardcase"]=="3"})

    def test_boot(self):
        for p in (425,1000,2000):
            r=[v for v in rows("boot") if int(v["period"])==p]
            self.assertEqual(len(r),18)
            self.assertEqual(r[-1]["base_checks"],"18")
            self.assertEqual((r[-1]["published"],r[-1]["pid_0E"],r[-1]["running"]),("64","136","1"))
            self.assertEqual(r[0]["qualified"],"0")
            self.assertTrue(any(x["qualified"]=="1" for x in r))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in sc.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text(),name)

if __name__=="__main__":unittest.main()
