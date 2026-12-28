"""Snapshot and optional donor tests for OS 16263425 serial paths."""
import csv
import os
from pathlib import Path
import unittest

import reference as ref
import serial_trace as st


def rows(filename):
    with (ref.ROOT / filename).open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


class SerialTrace(unittest.TestCase):
    def test_qsm_init(self):
        writes = rows("qsm_init.csv")
        boot, app = writes[:16], writes[16:]
        self.assertEqual([int(r["bus24"], 16) for r in boot], list(range(0xFFFC00, 0xFFFC20, 2)))
        self.assertEqual([int(r["source"], 16) for r in boot], list(range(0x23E8, 0x2408, 2)))
        self.assertEqual([int(r["value"], 16) for r in boot[4:8]], [64, 0, 0, 0])
        self.assertEqual([(int(r["bus24"], 16) & 255, int(r["bits"])) for r in app], st.APP)
        self.assertEqual([int(r["value"], 16) for r in app],
                         [0x82, 8, 64, 64, 0x7B, 0xFE, 83, 0])
        self.assertEqual([r["model"] for r in app[-2:]], ["SCCR0", "SCCR1"])

    def test_distinct_vectors(self):
        v = rows("vectors.csv")
        self.assertEqual([v[i]["application_value"] for i in (64, 65, 25)],
                         ["0x056C2E", "0x056BB6", "0x056BA2"])
        self.assertEqual([v[i]["boot_value"] for i in (64, 65)], ["0x000A50"]*2)

    def test_admission_and_alignment(self):
        self.assertEqual(list(st.hits(bytes.fromhex("00fc0e00fc0e"), 0xFC0E)), [4])
        with self.assertRaisesRegex(ValueError, "different image"):
            st.extract(bytes(ref.SIZE))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN"), "private reference not supplied")
    def test_donor(self):
        data = Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for name, text in st.extract(data).items():
            self.assertEqual((ref.ROOT / name).read_text(encoding="utf-8"), text)
        broken = bytearray(data)
        broken[0x63142:0x63144] = bytes.fromhex("fc0e")
        with self.assertRaisesRegex(ValueError, "review SCI"):
            st.check_sci(broken)
        broken = bytearray(data)
        broken[0x23B78] |= 1
        with self.assertRaisesRegex(ValueError, "QILR"):
            st.check_qspi(broken)


if __name__ == "__main__":
    unittest.main()
