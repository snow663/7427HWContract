import unittest
from check_anchors import check_module

class AnchorTests(unittest.TestCase):
    def test_valid_and_negative_cases(self):
        image = bytearray(65536)
        image[0x7100] = 0x39
        anchor = " * 7100  39  RTS\n"
        targets = ["instruction:7100"]
        owned = set()
        check_module(anchor, targets, image, owned)
        with self.assertRaisesRegex(ValueError, "duplicate instruction ownership"):
            check_module(anchor, targets, image, owned)
        with self.assertRaisesRegex(ValueError, "ROM byte mismatch"):
            check_module(anchor.replace("39", "3B"), targets, image, set())
        with self.assertRaisesRegex(ValueError, "anchor mismatch"):
            check_module(anchor, ["instruction:7101"], image, set())
        with self.assertRaisesRegex(ValueError, "anchor mismatch"):
            check_module(anchor+anchor, targets, image, set())

if __name__ == "__main__":
    unittest.main()
