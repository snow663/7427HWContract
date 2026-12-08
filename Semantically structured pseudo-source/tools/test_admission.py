"""Regression tests: unreviewed duplication and stale evidence must fail."""
import tempfile
import unittest
from pathlib import Path
from copy import deepcopy
from admission import blob_id, validate_admissions


class AdmissionTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.directory = self.root / "structured"
        self.directory.mkdir()
        self.module = self.directory / "module.pseudo.c"
        self.module.write_text("L7100: represented();\n")
        self.source = self.root / "maps/structure/rom_evidence.json"
        self.source.parent.mkdir(parents=True)
        self.source.write_text("{}")
        self.modules = [{"module_id": "fixture", "path": "module.pseudo.c",
                         "status": "scoped_verified", "scope": "7100", "open_scope": "flags"}]
        self.ledger = {"schema": 1, "reviews": [{
            "module_id": "fixture", "module_blob": blob_id(self.module),
            "status": "scoped_verified", "scope": "7100", "open_scope": "flags",
            "reviewer": "test", "findings": "scope fixture", "decision": "scoped",
            "targets": ["instruction:7100"],
            "sources": [{"path": "maps/structure/rom_evidence.json", "blob": blob_id(self.source)}]}]}

    def check(self):
        return validate_admissions(self.root, self.directory, self.modules,
            self.ledger, {"instruction:7100": "fixture"}, set())

    def test_reviewed_scope_admitted(self):
        self.assertEqual(self.check(), 1)

    def test_missing_review_rejected(self):
        self.ledger["reviews"] = []
        with self.assertRaisesRegex(ValueError, "missing or orphaned"):
            self.check()

    def test_draft_rejected(self):
        self.modules[0]["status"] = self.ledger["reviews"][0]["status"] = "draft"
        with self.assertRaisesRegex(ValueError, "unreviewed module"):
            self.check()

    def test_modified_module_rejected(self):
        self.module.write_text("copied unreviewed")
        with self.assertRaisesRegex(ValueError, "stale module"):
            self.check()

    def test_modified_evidence_rejected(self):
        self.source.write_text("changed")
        with self.assertRaisesRegex(ValueError, "stale review source"):
            self.check()

    def test_unearned_full_status_rejected(self):
        for item in (self.modules[0], self.ledger["reviews"][0]):
            item["status"] = "semantic_reviewed"
            item["open_scope"] = ""
        with self.assertRaisesRegex(ValueError, "independent fidelity ledger"):
            self.check()

    def test_orphan_rejected(self):
        self.modules = []
        with self.assertRaisesRegex(ValueError, "missing or orphaned"):
            self.check()


if __name__ == "__main__":
    unittest.main()
