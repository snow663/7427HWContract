"""Reproduce the committed capture, debounce, engagement and boot evidence."""
import hashlib
import os
from pathlib import Path
import unittest
import reference as ref
import vehicle_accessory as v

ROOT=Path(__file__).parent

class VehicleAccessoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path=Path(os.environ.get("BLACKBOX_BIN",ROOT/"private"/"BlackBox_512KiB_16263425.bin"))
        if not path.is_file():raise unittest.SkipTest("Exact donor unavailable; set BLACKBOX_BIN")
        cls.data=path.read_bytes()

    def test_donor(self):
        self.assertEqual(hashlib.sha256(self.data).hexdigest(),ref.SHA)
        self.assertEqual(len(self.data),ref.SIZE)

    def test_isolated_snapshots(self):
        for name,fn in v.TRIALS:
            if name=="boot":continue
            with self.subTest(matrix=name):
                self.assertEqual(ref.table(fn(self.data)),(ROOT/f"vehicle_accessory_{name}.csv").read_text())

    def test_boot_snapshot(self):
        self.assertEqual(ref.table(v.boot_trials(self.data)),(ROOT/"vehicle_accessory_boot.csv").read_text())

if __name__=="__main__":unittest.main()
