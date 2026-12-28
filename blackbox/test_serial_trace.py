"""Snapshot and optional donor tests for OS 16263425 serial paths."""
from collections import Counter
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

    def test_port_widths_and_aliases(self):
        accesses = rows("vpw_accesses.csv")
        counts = Counter((r["image_region"], r["access"], int(r["bits"])) for r in accesses)
        self.assertEqual(counts, {("boot", "write", 16): 20, ("boot", "read", 16): 8,
                                  ("boot", "write", 8): 5, ("boot", "read", 8): 1,
                                  ("application", "write", 16): 11, ("application", "read", 16): 10,
                                  ("application", "write", 8): 1, ("application", "read", 8): 4})
        pcs = [r["pc"] for r in accesses]
        self.assertEqual(pcs, sorted(set(pcs)))
        for r in accesses:
            self.assertEqual(int(r["cpu_ea"], 16) & 0xFFFFFF, int(r["bus24"], 16))
            if r["bus24"] == "0xFF9001":
                self.assertEqual((r["bits"], r["access"]), ("8", "write"))
        self.assertEqual([(r["pc"], r["constant_word"]) for r in accesses
                          if r["cpu_ea"] == "0x00FF9000"], [("0x001ADC", "0x0200")])

    def test_call_sites(self):
        calls = rows("serial_calls.csv")
        self.assertEqual(len({r["jsr_pc"] for r in calls}), 246)
        counts = Counter(r["role"] for r in calls)
        self.assertEqual(counts["stage_byte"], 135)
        self.assertEqual(counts["finish_tx"], 3)
        self.assertEqual(counts["qspi_submit_a"] + counts["qspi_submit_b"], 43)
        self.assertEqual({r["jsr_pc"] for r in calls if r["role"] == "qspi_start"},
                         {"0x05EC02", "0x063B58", "0x063B90"})
        for r in calls:
            self.assertEqual(st.ROUTINES[int(r["target"], 16)], r["role"])

    def test_literal_store_screen(self):
        # Both ends of the An register range, plus an unrelated immediate and data.
        fixture = bytes.fromhex("30bc 2020 3ebc 4040 303c 2020 0000 4040")
        self.assertEqual(list(st.direct_flash_candidates(fixture)), [0, 4])
        self.assertEqual(list(st.direct_flash_candidates(b"\x00" + fixture)), [])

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
        broken = bytearray(data)
        broken[0x61563] ^= 1
        with self.assertRaisesRegex(ValueError, "instruction mismatch"):
            st.check_message_path(broken)
        with self.assertRaisesRegex(ValueError, "instruction mismatch"):
            st.port_accesses(broken)
        for offset in (0x2148E, 0x214AA, 0x2129E, 0x24CD2, 0x5202C, 0x5E00A):
            with self.subTest(pc=hex(offset)):
                broken = bytearray(data)
                broken[offset] ^= 1
                with self.assertRaises(ValueError):
                    st.check_flash_read(broken)


if __name__ == "__main__":
    unittest.main()
