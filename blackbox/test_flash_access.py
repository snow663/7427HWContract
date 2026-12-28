"""Snapshot and optional donor checks for the flash-control comparison."""
from pathlib import Path
import csv
import os
import unittest

import flash_access as fa
import reference as ref


class FlashAccess(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with (ref.ROOT / "flash_accesses.csv").open(encoding="utf-8", newline="") as f:
            cls.rows = list(csv.DictReader(f))

    def test_chip_select_transitions(self):
        by_pc = {int(row["pc"], 16): row for row in self.rows}
        for pc, reg in [(0x80C, "CSBARBT"), (0x818, "CSBAR0"),
                        (0x4FFD4, "CSBARBT"), (0x4FFF4, "CSBAR0")]:
            self.assertEqual((by_pc[pc]["register"], by_pc[pc]["value"]), (reg, "0x0006"))
        self.assertEqual(fa.csor_fields(int(by_pc[0x81E]["value"], 16)), (0, 2, 1, 2))
        self.assertEqual(fa.csor_fields(int(by_pc[0x4FFFC]["value"], 16)), (3, 2, 1, 2))
        self.assertEqual(fa.csor_fields(int(by_pc[0x4FFDC]["value"], 16)), (3, 1, 1, 2))
        self.assertEqual(fa.csor_fields(int(by_pc[0x500A0]["value"], 16)), (3, 1, 0, 2))
        self.assertEqual(by_pc[0x500A8]["value"], "0x00A2")

    def test_port_f_and_shadow(self):
        out = [r for r in self.rows if r["register"] == "PORTF0"]
        self.assertEqual(len(out), 10)
        self.assertEqual(all(int(r["bits"]) == 8 for r in out), True)
        self.assertEqual([int(r["value"], 16) for r in out if r["value"]], [0x88, 0x28])
        self.assertEqual([r["shadow_effect"] for r in out if not r["value"]],
                         ["set bit 7", "set bit 6", "set bit 7",
                          "clear bit 5", "set bit 5", "clear bit 5", "set bit 5",
                          "set or clear bit 3"])
        by_reg = {r["register"]: r for r in self.rows if r["stage"] == "application_init"}
        self.assertEqual(int(by_reg["DDRF"]["value"], 16) & 0x10, 0x10)
        self.assertEqual(int(by_reg["PFPAR"]["value"], 16) & 0x10, 0)
        self.assertEqual(int(by_reg["PORTF0"]["value"], 16) & 0x10, 0)
        shadow = [r for r in self.rows if r["register"] == "port_f_shadow"]
        self.assertEqual(len(shadow), 1)
        self.assertEqual((shadow[0]["bus24"], shadow[0]["value"]), ("0xFF9D61", "0x28"))

    def test_reject_unidentified_image(self):
        with self.assertRaisesRegex(ValueError, "different image"):
            fa.extract(bytes(ref.SIZE))
        with self.assertRaisesRegex(ValueError, "raw 524288-byte"):
            fa.extract(b"")

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN"), "private reference not supplied")
    def test_donor(self):
        data = Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        for name, content in fa.extract(data).items():
            self.assertEqual((ref.ROOT / name).read_text(encoding="utf-8"), content)
        for pc in (0x20852, 0x50094, 0x2B3A2, 0x4E4D0, 0x4E516, 0x5F346):
            with self.subTest(pc=hex(pc)):
                broken = bytearray(data)
                broken[pc] ^= 1
                with self.assertRaises(ValueError):
                    fa.check_paths(broken)
        broken = bytearray(data)
        broken[0x4FFB2:0x4FFB4] = bytes.fromhex("fa1b")
        with self.assertRaisesRegex(ValueError, "review flash-control operand"):
            fa.check_operand_screen(broken)


if __name__ == "__main__":
    unittest.main()
