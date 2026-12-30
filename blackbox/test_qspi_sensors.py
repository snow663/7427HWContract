"""Snapshot checks; exact donor checks optional, full replay in qspi_sensors.py."""
import csv
import os
from pathlib import Path
import unittest

import qspi_sensors as q

ROOT = Path(__file__).resolve().parent


def rows(name):
    with (ROOT/name).open(newline="",encoding="utf-8") as f:
        return list(csv.DictReader(f))


class SensorSnapshotTest(unittest.TestCase):
    def test_channels(self):
        r=rows("qspi_sensor_map.csv")
        self.assertEqual([int(x["address"],16) for x in r],list(range(q.BASE,q.BASE+27)))
        self.assertEqual({int(x["address"],16)&65535:int(x["pid"],16)
                          for x in r if x["pid"]},q.PID_INPUTS)
        for start,n,_,cadence in q.SLICES:
            sl=r[start-q.BASE:start-q.BASE+n]
            self.assertEqual([int(x["period_rounds"]) for x in sl],[cadence]*n)
            self.assertEqual([int(x["rx_entry"]) for x in sl],list(range(1,n+1)))
        self.assertEqual(sum(x["evidence"]=="DTC path" for x in r),5)
        self.assertEqual(sum(x["evidence"]=="conditional DTC path" for x in r),1)

    def test_pid_and_dtc_tables(self):
        pid=rows("qspi_pid_dispatch.csv")
        self.assertEqual({int(x["pid"],16):x["meaning"] for x in pid},q.PID_NAMES)
        self.assertEqual({int(x["index"],16):int(x["dtc"][1:],16)
                          for x in rows("qspi_dtc_links.csv")},q.DTC_INDEX)

    def test_trials(self):
        r=rows("qspi_sensor_stimuli.csv")
        self.assertEqual(len(r),38)
        b=r[0]
        self.assertEqual((b["case"],b["stimulus"],b["pid_00"],b["pid_13"]),
                         ("baseline","","BFBFB994","33"))
        singles=[x for x in r if x["case"]=="single_80"]
        self.assertEqual([x["stimulus"] for x in singles],
                         [f"{a:06X}=80" for a in range(q.BASE,q.BASE+27)])
        for x in r[1:]:
            self.assertEqual(x["changed_pids"]," ".join(f"{p:02X}" for p in sorted(q.PID_NAMES)
                             if x[f"pid_{p:02X}"]!=b[f"pid_{p:02X}"]))
            self.assertEqual(x["changed_ram"]," ".join(f"{a:04X}" for a in q.REGS
                             if x[f"ram_{a:04X}"]!=b[f"ram_{a:04X}"]))
        for x in (x for x in r if x["case"].startswith("single")):
            a,v=(int(n,16) for n in x["stimulus"].split("="))
            if a&65535 in q.PID_INPUTS:
                pid=q.PID_INPUTS[a&65535]
                self.assertEqual(x["changed_pids"],f"{pid:02X}")
                if pid in (0x14,0x15,0x18,0x19):
                    self.assertEqual(int(x[f"pid_{pid:02X}"][:2],16),v*33//38)
        self.assertEqual(r[-2]["case"],"supply_candidate")
        self.assertEqual(r[-1]["case"],"supply_plus_level")
        control=singles[0xFF99C7-q.BASE]
        self.assertEqual({k:v for k,v in r[-2].items() if k!="case"},
                         {k:v for k,v in control.items() if k!="case"})

    def test_secondary_paths(self):
        r=rows("qspi_sensor_stimuli.csv")
        base=r[0]
        cases={int(x["stimulus"].split("=")[0],16)&65535:x for x in r
               if x["case"]=="single_80"}
        self.assertEqual((base["ram_9CA6"],cases[0x99CC]["ram_9CA6"]),("E200","1400"))
        self.assertEqual(cases[0x99CF]["ram_A323"],"80")
        self.assertEqual(cases[0x99CA]["ram_9D6A"],"3CAE")
        self.assertEqual([cases[a]["ram_9D50"] for a in (0x99C6,0x99C7,0x99C8)],
                         ["010000","000100","000001"])
        self.assertEqual((r[-2]["ram_A97F"],r[-1]["ram_A97F"]),("00","FA"))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN"),"exact donor not supplied")
    def test_static_donor(self):
        data=Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for name,content in q.static_reports(data).items():
            self.assertEqual(content,(ROOT/name).read_text())


if __name__=="__main__":
    unittest.main()
