"""Guard the consolidated assembly's factory layout and standalone build."""
import json
from pathlib import Path
import shutil
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from build_stock_assembly import (EVIDENCE, IMAGE_END, IMAGE_START, ROOT,
                                  assemble, consolidated_source, recorded_rom, verify)

SOURCE = ROOT / 'source/stock_assembly/bmhm-stock.s'
PREFIX = 'm68hc11-'
HAVE_BINUTILS = all(shutil.which(PREFIX + tool) for tool in ('as', 'ld', 'objcopy'))


class FactoryStockAssemblyTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = recorded_rom(json.loads(EVIDENCE.read_text()))

    def test_checked_in_source_matches_reviewed_instruction_maps(self):
        source, _, _ = consolidated_source(self.rom)
        self.assertEqual(SOURCE.read_text(), source)

    @unittest.skipUnless(HAVE_BINUTILS, 'GNU HC11 binutils are unavailable')
    def test_standalone_assembly_matches_complete_factory_image(self):
        expected = b'\xff' * IMAGE_START + self.rom.read(IMAGE_START, IMAGE_END - IMAGE_START)
        with TemporaryDirectory() as temp:
            image = assemble(SOURCE, PREFIX, Path(temp))
        verify(image, expected)
