"""Snapshot checks and optional exact-donor reference-event replay."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import engine_reference as er

ROOT = Path(__file__).resolve().parent


def rows(name):
    with (ROOT/name).open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


class EngineReferenceSnapshotTest(unittest.TestCase):
    def test_short_pulse(self):
        r = [{k:int(v) for k,v in row.items()} for row in rows("engine_short_pulse.csv")]
        self.assertEqual([x["input_word"] for x in r],
                         list(range(256))+[256,1024,32766,32767,32768,65535])
        for x in r:
            corrected=x["curve_result"]
            self.assertEqual(x["minimum_applied"],int(0<corrected<85))
            self.assertEqual(x["bank_word"],85 if 0<corrected<85 else corrected)
            if x["input_word"]>=212:
                self.assertEqual(corrected,x["input_word"])

    def test_publication(self):
        r=rows("engine_publish_matrix.csv")
        self.assertEqual(len(r),384)
        keys={(x["selector"],x["schedule"],x["mode"],x["inhibit_mask"],
               x["voltage"],x["enabled"]) for x in r}
        self.assertEqual(len(keys),384)
        for x in r:
            actual=x["writes"].split()
            self.assertEqual(len(actual),int(x["write_count"]))
            bank=[0x100+i for i in range(8)]
            for w in actual:
                addr,val=(int(v,16) for v in w.split(":"))
                self.assertIn(addr,range(0x8020,0x8030,2))
                bank[(addr-0x8020)//2]=val
            self.assertEqual(bank,[int(v,16) for v in x["bank"].split()])
            if x["enabled"]=="0" or x["mode"]=="2":
                self.assertEqual(bank,[0]*8)

    def test_timeout(self):
        r=[{k:int(v) for k,v in row.items()} for row in rows("engine_timeout.csv")]
        self.assertEqual(len(r),144)
        for x in r:
            age=0 if x["events"] else min(255,x["old_age"]+1)
            self.assertEqual(x["new_age"],age)
            self.assertEqual(x["new_count"],0 if not x["events"] and age>59 else x["count"])
            if x["events"]:
                self.assertEqual(x["new_speed"],x["old_speed"])
            elif x["new_count"]>=2 and age*5312//5>x["period"]:
                self.assertEqual(x["new_speed"],6*0x109999//(age*5312//5)&65535)
            elif x["new_count"]<2 and not x["missing"]:
                self.assertEqual(x["new_speed"],0)
            else:
                self.assertEqual(x["new_speed"],x["old_speed"])

    def test_cold_boots(self):
        r=rows("engine_reference_events.csv")
        self.assertEqual(len(r),42)
        for period in (1000,2000,425):
            subset=[x for x in r if int(x["period"])==period]
            self.assertEqual([int(x["event"]) for x in subset],list(range(1,15)))
            self.assertEqual([int(x["running"]) for x in subset],[0]*5+[1]*9)
            self.assertEqual([int(x["publications"]) for x in subset],[0]*5+list(range(1,10)))
            speed=6*0x109999//period
            self.assertEqual([int(x["internal_speed"]) for x in subset],[0]+[speed]*13)
            self.assertEqual([int(x["pid_0C"]) for x in subset],[0]+[speed*25//32]*13)
            self.assertTrue(any(int(w.split(":")[1],16) for x in subset for w in x["writes"].split()))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name,content in er.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content,(ROOT/name).read_text())


if __name__=="__main__":
    unittest.main()
