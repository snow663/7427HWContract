"""Snapshot consistency checks; donor verification and replay are optional."""
import csv
import os
import unittest
from collections import Counter, defaultdict
from pathlib import Path

import qspi_inventory as q

ROOT = Path(__file__).resolve().parent


def rows(name):
    with (ROOT / name).open(newline="", encoding="utf-8") as stream:
        return list(csv.DictReader(stream))


class QspiSnapshotTest(unittest.TestCase):
    def test_launch_sites(self):
        sites = rows("qspi_launch_sites.csv")
        self.assertEqual(tuple(int(x["pc"], 16) for x in sites), q.LAUNCH_SITES)
        self.assertEqual(sum(x["quiet_status"] == "reached" for x in sites), 6)
        self.assertEqual({x["encoding"] for x in sites}, {"08 F8 00 07 FC 1A"})

    def test_static_descriptors(self):
        configs = {x["config"]: x for x in rows("qspi_configs.csv")}
        self.assertEqual(tuple(int(k,16) for k in configs), q.CONFIGS)
        ds = rows("qspi_read_descriptors.csv")
        self.assertEqual(tuple(int(x["selector"]) for x in ds), tuple(q.READ_CASES))
        self.assertEqual([x["tx_words"].split()[0] for x in ds],
                         ["0DC8","0DB8","0DA0","0DFC","0DE0","0DD0","0DD4","0DD2"])
        for d in ds:
            c = configs[d["config"]]
            n = int(d["rx_count"])+int(d["rx_skip"])
            self.assertEqual(d["command_bytes"].split(), c["command_template"].split()[:n])
            self.assertEqual(len(d["tx_words"].split()), n)
            self.assertEqual(int(d["clocks"]), 16*n)
            self.assertEqual(d["pcs"].split(), ["9"]*n)
            self.assertEqual(d["bits_per_entry"].split(), ["16"]*n)
            self.assertEqual(d["spcr2"], f"{0x8000 | (n-1)<<8:04X}")

    def test_quiet_timeline(self):
        group = rows("qspi_quiet_groups.csv")
        events = rows("qspi_quiet_events.csv")
        self.assertEqual(len(group), 12)
        self.assertEqual(len(events), 809)
        self.assertEqual([int(x["ordinal"]) for x in events], list(range(1,810)))
        seen = defaultdict(list)
        for e in events:
            seen[e["group"]].append(int(e["round"]))
        self.assertEqual(set(seen), {x["group"] for x in group})
        for g in group:
            r = seen[g["group"]]
            self.assertEqual((len(r),min(r),max(r)), tuple(int(g[k]) for k in ("visits","first_round","last_round")))
            self.assertEqual(len(g["command_bytes"].split()), int(g["last_entry"])+1)
            mode = q.modes(int(g["spcr0"],16),bytes.fromhex(g["command_bytes"]))
            self.assertTrue(all(str(v)==g[k] for k,v in mode.items()))
        self.assertEqual(seen["6"], list(range(513)))
        self.assertEqual(seen["7"], list(range(1,512,2)))
        self.assertEqual(seen["12"], list(range(17,498,16)))
        self.assertEqual(Counter({g["group"]:int(g["visits"]) for g in group if int(g["visits"])>1}),
                         {"6":513,"7":256,"12":31})

    def test_buffer_accesses(self):
        records = rows("qspi_buffer_accesses.csv")
        writes = {int(x["address"],16): int(x["visits"]) for x in records
                  if x["buffer"] == "periodic byte buffer" and
                  x["operation"] == "write" and x["pc"] == "0x066292"}
        self.assertEqual(writes, {a: (514 if a < 0xFF99C5 else
                                      257 if a < 0xFF99CE else 32)
                                  for a in range(0xFF99BB,0xFF99D6)})
        paired = {int(x["address"],16): int(x["visits"]) for x in records
                  if x["buffer"] == "paired exchange buffer" and
                  x["operation"] == "write" and x["pc"] == "0x066292"}
        self.assertEqual(paired, {a: 1 for a in range(0xFFA3A0,0xFFA3A6)})

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN"), "exact donor not supplied")
    def test_static_donor(self):
        data = Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for name, content in q.static_reports(data).items():
            self.assertEqual(content,(ROOT/name).read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
