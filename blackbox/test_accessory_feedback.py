"""Reproduce the accessory diagnostic and output-timer evidence."""
import hashlib
import os
from pathlib import Path
import unittest
import reference as ref
import accessory_feedback as m

ROOT=Path(__file__).parent

class AccessoryFeedbackTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path=Path(os.environ.get("BLACKBOX_BIN",ROOT/"private"/"BlackBox_512KiB_16263425.bin"))
        if not path.is_file():raise unittest.SkipTest("Exact donor unavailable; set BLACKBOX_BIN")
        cls.data=path.read_bytes()

    def test_donor(self):
        self.assertEqual(len(self.data),ref.SIZE)
        self.assertEqual(hashlib.sha256(self.data).hexdigest(),ref.SHA)

    def test_isolated_snapshots(self):
        for name,fn in m.TRIALS:
            if name=="scheduled":continue
            with self.subTest(matrix=name):
                self.assertEqual(ref.table(fn(self.data)),(ROOT/f"accessory_feedback_{name}.csv").read_text())

    def test_scheduled_snapshot(self):
        self.assertEqual(ref.table(m.scheduled_trials(self.data)),(ROOT/"accessory_feedback_scheduled.csv").read_text())

if __name__=="__main__":unittest.main()
