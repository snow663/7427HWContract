"""Contract structural checks and optional byte-exact rebuild with user's R6."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from contractlib import Contracts, ROOT
import build

ROM = None

class ContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.c = Contracts()

    def test_isa_matches_source(self):
        expected = build.make_isa(build.manifest())
        self.assertEqual(expected, self.c.isa)
        self.assertEqual(len(expected["entries"]), 307)
        for key, entry in expected["entries"].items():
            self.assertEqual(len(bytes.fromhex(key)) + expected["addressing_modes"][entry["mode"]]["operand_bytes"], entry["length"])
            self.assertEqual(set(entry["ccr_effects"]), set("SXHINZVC"))
            self.assertEqual(set(entry["ccr_modified"]) | set(entry["ccr_preserved"]), set("SXHINZVC"))
            self.assertFalse(set(entry["ccr_modified"]) & set(entry["ccr_preserved"]))
        self.assertIsNone(self.c.opcode("02FF"))
        self.assertEqual(self.c.opcode("01")["mnemonic"], "NOP")

    def test_hal_matches_source_and_covers_address_space(self):
        self.assertEqual(build.make_hal(), self.c.hal)
        count = 0
        for r in self.c.hal["regions"]:
            start, end = int(r["start"],16), int(r["end"],16)
            self.assertEqual(start, count)
            self.assertGreaterEqual(end,start)
            count = end+1
        self.assertEqual(count,65536)
        for a in range(65536):
            self.assertFalse(self.c.allocation(a)["granted"])
        self.assertIsNotNone(self.c.register("$3062"))

    def test_r6_reference(self):
        abi = self.c.abi
        self.assertEqual(abi["family"], "$D8")
        self.assertEqual(abi["reference"]["sha256"], build.R6_HASH)
        self.assertEqual(len(abi["vectors"]), 21)
        self.assertEqual(len(abi["routines"]),17)
        self.assertTrue(abi["global_static_inventory"]["not_seen_is_not_free"])
        self.assertIn("5803",abi["global_static_inventory"]["blocked_targets"])
        self.assertFalse(self.c.allocation("5803")["granted"])
        request = self.c.routine("iac.request")
        self.assertTrue(any(e["site"]=="B2AD" and e["target"]=="B2B2" for e in request["incoming_from_rooted_scan"]))
        self.assertIn("A60A", self.c.routine("iac.stepper")["return_sites"])
        self.assertIn("3062", abi["hal_bindings"])
        self.assertFalse(self.c.allocation("3018")["granted"])

    def test_bindings(self):
        for addr,b in self.c.abi["hal_bindings"].items():
            if b["hal_record"] is not None:
                self.assertEqual(b["hal_record"],addr)
                self.assertIsNotNone(self.c.register(addr))
        for r in self.c.abi["routines"].values():
            self.assertTrue(r["abi_admission"].startswith("analysis_only"))
            self.assertIsNone(r["stack_upper_bound"])

    def test_rebuild_if_rom_supplied(self):
        if ROM is None:
            self.skipTest("supply --rom for reference-image reproducibility")
        self.assertTrue(self.c.identify_rom(ROM.read_bytes()))
        self.assertFalse(self.c.identify_rom(bytes(65536)))
        with tempfile.TemporaryDirectory() as tmp:
            subprocess.run([sys.executable,str(ROOT/"build.py"),"--rom",str(ROM),"--out",tmp],check=True)
            for path in ("isa.json","hal.json","abi/r6.json"):
                self.assertEqual((ROOT/path).read_bytes(),(Path(tmp)/path).read_bytes())

if __name__ == "__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--rom", type=Path)
    opt, rest = p.parse_known_args()
    ROM = opt.rom.resolve() if opt.rom else None
    unittest.main(argv=[sys.argv[0]]+rest)
