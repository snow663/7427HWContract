"""Run from the repository root with python3 -m unittest discover -s blackbox."""
import csv
import json
import os
import unittest
from pathlib import Path

import reference as ref


def read_csv(name):
    with (ref.ROOT / name).open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


class Snapshot(unittest.TestCase):
    def setUp(self):
        self.info = json.loads((ref.ROOT / "reference.json").read_text(encoding="utf-8"))

    def test_segments(self):
        rows = read_csv("segments.csv")
        self.assertEqual([int(r["segment"]) for r in rows], list(range(1, 8)))
        self.assertEqual(rows[5]["id_at_plus_4"], "")
        self.assertEqual(int(rows[0]["id_at_plus_4"]), self.info["os_id"])
        self.assertEqual(sum(int(r["size"]) for r in rows), 342064)
        for i, row in enumerate(rows):
            self.assertEqual(int(row["pair_at"], 16), 0x2000C + i * 8)
            self.assertEqual(int(row["end_inclusive"], 16) - int(row["start"], 16)
                             + 1, int(row["size"]))
            self.assertEqual(row["word_sum_mod_65536"], "0")
        physical = sorted(rows, key=lambda r: int(r["start"], 16))
        self.assertEqual([r["segment"] for r in physical], list("2345761"))
        for a, b in zip(physical[:5], physical[1:6]):
            self.assertEqual(int(a["end_inclusive"], 16) + 1, int(b["start"], 16))

    def test_vector_tables(self):
        rows = read_csv("vectors.csv")
        self.assertEqual(len(rows), 256)
        for slot, row in enumerate(rows):
            self.assertEqual(int(row["slot"]), slot)
            self.assertEqual(int(row["offset"], 16), 4 * slot)
            self.assertEqual(int(row["changed"]),
                             int(row["boot_value"] != row["application_value"]))
        self.assertEqual([int(r["slot"]) for r in rows if r["changed"] == "0"], [1, 6, 7])
        self.assertEqual(self.info["vector_changes"], 253)
        self.assertEqual(rows[0]["application_value"], self.info["application_sp"])
        self.assertEqual(rows[1]["boot_value"], self.info["reset_pc"])
        callbacks = self.info["callbacks"]
        self.assertEqual([r["slot"] for r in callbacks], [25, 65, 87, 90])
        for callback in callbacks:
            self.assertEqual(rows[callback["slot"]]["application_value"], callback["stub"])
            self.assertEqual(callback["shared"], "0x056BC6")

    def test_irq_access_width_and_order(self):
        rows = read_csv("accesses.csv")
        relevant = [r for r in rows if r["cpu_ea"] == "0xFFFF9000"]
        self.assertEqual([int(r["pc"], 16) for r in relevant],
                         [0x2094, 0x13B0, 0x49BCE, 0x49BFA])
        self.assertEqual([(r["access"], r["bits"], r["value"]) for r in relevant],
                         [("read", "8", ""), ("write", "16", "0xE000")] * 2)
        self.assertEqual([r["source"] for r in rows if r["access"] == "read_modify_write"],
                         ["set_bit_7", "clear_bit_7"])

    def test_wrong_image_rejected(self):
        with self.assertRaisesRegex(ValueError, "524288"):
            ref.extract(bytes(65536))
        with self.assertRaisesRegex(ValueError, "different image"):
            ref.extract(bytes(ref.SIZE))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN"), "private reference not supplied")
    def test_private_reference(self):
        raw = Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for name, expected in ref.extract(raw).items():
            self.assertEqual((ref.ROOT / name).read_text(encoding="utf-8"), expected)
        for slot in range(7):
            altered = bytearray(raw)
            offset = int.from_bytes(raw[0x2000C + 8 * slot:0x20010 + 8 * slot], "big")
            altered[offset] ^= 1
            with self.assertRaisesRegex(ValueError, "nonzero"):
                ref.directory(altered)


if __name__ == "__main__":
    unittest.main()
