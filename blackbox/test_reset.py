"""Regression checks for the five stock reset replays. BIN and Unicorn optional."""
import csv
import importlib.util
import os
from pathlib import Path
import unittest

import replay_reset as boot


class ResetTests(unittest.TestCase):
    def test_signed_rounding_and_register_width(self):
        # Half steps round away from zero on the delta, even on a falling slope.
        self.assertEqual(boot.interpolate(40, 41, 0xABCDEF80, 1, False), (0xABCDEF29, 0))
        self.assertEqual(boot.interpolate(41, 40, 0xABCDEF80, 1, False), (0xABCDEF28, 0))
        self.assertEqual(boot.interpolate(-2, -1, 0x80, 2, False), (0xFFFF, 8))
        self.assertEqual(boot.interpolate(1, -1, 0x80, 4, False), (0, 4))
        self.assertEqual(boot.interpolate(-2, -1, 0x80, 2, True), (0xFFFFFE80, 8))
        self.assertEqual(boot.interpolate(255, 254, 0x80, 1, True), (0xFE80, 0))
        self.assertEqual(boot.signed_word(0x1234FFFC), -4)

    def test_port_framing(self):
        start, middle, end = (0x9000, 2, 0x146C), (0x9001, 1, 0xF0), (0x9000, 2, 0x0C33)
        self.assertEqual(boot.port_frame([start, middle, end]), bytes.fromhex("6C F0 33"))
        for bad in ([], [start], [start, middle], [(0x9000, 2, 0x1802), end],
                    [start, (0x9000, 1, 0xF0), end], [start, end, start, end]):
            with self.subTest(writes=bad), self.assertRaises(ValueError):
                boot.port_frame(bad)

    def test_snapshot(self):
        with boot.TABLE.open(encoding="utf-8", newline="") as f:
            rows = list(csv.DictReader(f))
        self.assertEqual([(row["case"], int(row["before_rounds"])) for row in rows],
                         [("quiet", 0), ("id", 0), ("block", 0), ("id", 32), ("block", 32)])
        frames = {"quiet": "A8 53 10 04", "id": "6C F0 10 7C 0A 00 F8 29 01",
                  "block": "6C F0 10 7F 35 01 00 04 02 00 33"}
        for row in rows:
            late = int(row["before_rounds"]) > 0
            self.assertEqual(row["frame"], frames[row["case"]])
            self.assertEqual(row["prior_frame"], frames["quiet"] if late else "")
            self.assertEqual(int(row["frame_round"]), 35 if late else 7)
            self.assertEqual(int(row["tx_passes"]), 9 if late else 2)
            self.assertEqual(int(row["irq25"]), int(row["case"] != "quiet"))
            self.assertEqual(row["irq66"], row["frame_round"])
            self.assertEqual(row["irq87"], row["frame_round"])
            self.assertEqual(int(row["rte"]), sum(int(row["irq" + str(vector)])
                                                  for vector in (25, 65, 66, 87)))
            self.assertEqual(int(row["tbl"]), 1790 if late else 383)

    def test_general_response_fields(self):
        # SAE J2190 (1993) section 5.28 permits a partial request echo.
        with boot.TABLE.open(encoding="utf-8", newline="") as f:
            replies = [bytes.fromhex(r["frame"]) for r in csv.DictReader(f)
                       if r["case"] == "block"]
        self.assertEqual(len(replies), 2)
        request_body = boot.REQUESTS["block"][3:]
        for reply in replies:
            self.assertEqual(reply[3], 0x7F)
            self.assertEqual(reply[4:-1], request_body[:6])
            self.assertEqual(reply[-1], 0x33)

    def test_reject_unidentified_image(self):
        with self.assertRaises(ValueError):
            boot.results(bytes(0x80000))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn"),
                         "set BLACKBOX_BIN and install unicorn==2.1.4 for five reset runs")
    def test_cold_boot(self):
        data = Path(os.environ["BLACKBOX_BIN"]).read_bytes()
        self.assertEqual(boot.results(data), boot.TABLE.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
