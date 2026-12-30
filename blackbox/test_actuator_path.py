"""Standard-library snapshot tests plus optional exact-donor emulator replay."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import actuator_path as ap
import reference as ref

ROOT = Path(__file__).resolve().parent


def rows(name):
    with (ROOT/name).open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


class ActuatorSnapshotTest(unittest.TestCase):
    def test_voltage(self):
        r = [{k:int(v) for k,v in row.items()} for row in rows("actuator_voltage.csv")]
        self.assertEqual([x["raw_99C7"] for x in r], list(range(256)))
        for x in r:
            self.assertEqual(x["clamped"], max(45,min(175,x["raw_99C7"])))
            self.assertEqual(x["index_Q8"], (x["clamped"]-45)*128//5)
            self.assertEqual(x["A792"], x["AF5A_result"]*0xBA5//2048)
            self.assertEqual(x["A790"], x["A792"]*0x55//5312)
            self.assertEqual(x["FF80B6"], x["AF78_result"]*0x50//2048)
        self.assertEqual([(r[i]["A792"],r[i]["A790"],r[i]["FF80B6"])
                          for i in (0,128,255)], [(2384,38,193),(2981,47,54),(3085,49,43)])

    def test_event_matrix(self):
        r = rows("actuator_events.csv")
        self.assertEqual(len(r),360)
        keys = {(x["entry"],x["raw_99C7"],x["ECT_BE84"],x["pressure_BE86"],
                 x["correction"],x["multiplier_AC64"]) for x in r}
        self.assertEqual(len(keys),360)
        volt = rows("actuator_voltage.csv")
        for x in r:
            self.assertIn(x["entry"], [ref.addr(y[0]) for y in ap.PATHS])
            self.assertEqual(x["voltage_gain"],volt[int(x["raw_99C7"])]["A792"])
            self.assertEqual(int(x["bank_delta"]),
                             min(32767,int(x["intermediate"])*5312//int(x["voltage_gain"])))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "exact donor and Unicorn not supplied")
    def test_actual_replay(self):
        for name, content in ap.run(Path(os.environ["BLACKBOX_BIN"]).read_bytes()).items():
            self.assertEqual(content, (ROOT/name).read_text())


if __name__ == "__main__":
    unittest.main()
