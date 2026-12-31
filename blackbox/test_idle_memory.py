"""Snapshot invariants and exact-donor replay for idle memory/homing and O2."""
import csv,importlib.util,os,unittest
from pathlib import Path
import idle_memory as im
import idle_oxygen as io
ROOT=Path(__file__).resolve().parent

def rows(name):
    with (ROOT/f"idle_{name}.csv").open(newline="") as f:
        return [{k:int(v) for k,v in r.items()} for r in csv.DictReader(f)]

class IdleMemoryTest(unittest.TestCase):
    def test_counts(self):
        for name,n in (("memory_pressure",480),("memory_fresh",144),("memory_startup",384),
                       ("memory_home",1232),("memory_home_edges",336),("memory_adjust",840),("memory_select",320),
                       ("memory_drift",1536),("oxygen_speed",45),("oxygen_class",324),("oxygen_full",768)):
            self.assertEqual(len(rows(name)),n,name)

    def test_park(self):
        for r in rows("memory_pressure"):
            self.assertEqual(r["baro_index"],max(0,min(2304,r["baro"]//4-3072)))
            self.assertEqual(r["iat_index"],min(3072,r["iat"]*16))
            self.assertTrue(229<=r["park_steps"]<=252)
        for r in rows("memory_startup"):
            self.assertEqual(r["position"],r["park"] if r["fresh"] else r["old"])
            self.assertEqual((r["target"],r["phase"],r["rate"],r["period"]),(r["park"],0,80,133))
        seq={}
        for r in rows("memory_home"):
            key=(r["initial"],r["initial_phase"],r["fault_seed"],r["baro_axis"])
            seq.setdefault(key,[]).append(r)
            self.assertEqual(r["latch"],0xa3|([0,1,3,2][r["phase"]]<<2))
        self.assertEqual(len(seq),48)
        self.assertEqual(sum(v[-1]["tick"]+1 for v in seq.values()),31470)
        for records in seq.values():
            last=records[-1]
            self.assertEqual({r["state"] for r in records},{2,3,4,5,6})
            self.assertEqual((last["state"],last["position"],last["target"],last["phase"],last["homing"]),
                             (6,last["park"],last["park"],0,0))
            self.assertTrue(any(r["state"]==4 and r["position"]==150 for r in records))

    def test_adjust(self):
        for r in rows("memory_adjust"):
            corrected=max(0,min(400,r["position"]+r["delta"]))
            self.assertLessEqual(abs(corrected-r["updated"]),1)
            self.assertEqual(r["queued"],int(bool(r["flags"] and r["due"])))
            self.assertEqual(r["request"],(-5 if r["flags"]&1 else 5) if r["queued"] else 0)

    def test_selector(self):
        for r in rows("memory_select"):
            prefix="A" if r["selector"] else "B"
            self.assertEqual(r["mode"],r["selector"]+2*r["load"])
            self.assertEqual(r["picked"],r[prefix+("_loaded" if r["load"] else "_base")])
            self.assertEqual(r["minimum"],r[prefix+("_load_min" if r["load"] else "_min")])
            self.assertEqual(r["multiplier"],r[prefix+"_multiplier"])
            self.assertEqual(r["limit"],r[prefix+"_limit"])
        for r in rows("memory_drift"):
            if r["inhibit"]:
                self.assertEqual((r["A_delta"],r["B_delta"],r["A_accum"]),(0,0,0))
                self.assertEqual((r["A_current"],r["B_current"]),(r["offset"],r["offset"]))
            elif r["mode"]==3 and r["admit"]:
                self.assertEqual(r["A_accum"],0)

    def test_o2_class(self):
        for r in rows("oxygen_speed"):
            self.assertEqual(r["change"],r["current"]-r["two_back"])
            self.assertEqual((r["new_two_back"],r["new_one_back"]),(r["one_back"],r["current"]))
        for r in rows("oxygen_class"):
            if abs(r["error"])<=128 and abs(r["change"])<=128:
                self.assertEqual((r["speed_class"],r["class_A"],r["class_B"]),(1,1,1))
            if r["rich_A"]!=r["rich_B"]:
                self.assertEqual(r["class_A"]+r["class_B"],2)
        for r in rows("oxygen_full"):
            self.assertEqual(r["idle"],int(r["map"]<14336 and r["vss"]<1024))
            if r["idle"]:self.assertEqual(r["axis"],0)

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),"exact donor and Unicorn not supplied")
    def test_replay(self):
        data=Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for module in (im,io):
            for name,content in module.run(data).items():
                self.assertEqual(content,(ROOT/name).read_text(),name)
if __name__=="__main__":unittest.main()
