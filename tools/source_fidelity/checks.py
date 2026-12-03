"""Unit checks for the separate source-review ledger."""
import tempfile
from pathlib import Path
import unittest
from check import validate, digest


class LedgerTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.path = self.root / "source.c"
        self.path.write_text("A = 1;\n")
        self.universe = {"instruction:7100": "row-hash"}
        self.review = {
            "reviewer": "fixture reviewer",
            "rationale": "Fixture explicitly assigns A.",
            "targets": self.universe.copy(),
            "sources": [{"path": "source.c", "sha256": digest(self.path.read_bytes()),
                         "first_line": 1, "last_line": 1}],
        }

    def run_reviews(self, reviews):
        return validate(self.root, self.universe, {"schema": 1, "reviews": reviews})

    def test_empty_is_not_complete(self):
        self.assertEqual(self.run_reviews([]), set())

    def test_valid_review(self):
        self.assertEqual(self.run_reviews([self.review]), set(self.universe))

    def test_duplicate_rejected(self):
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.run_reviews([self.review, self.review])

    def test_stale_row_rejected(self):
        self.review["targets"]["instruction:7100"] = "stale"
        with self.assertRaisesRegex(ValueError, "stale"):
            self.run_reviews([self.review])

    def test_stale_source_rejected(self):
        self.path.write_text("A = 2;\n")
        with self.assertRaisesRegex(ValueError, "stale source"):
            self.run_reviews([self.review])

    def test_no_rationale_rejected(self):
        self.review["rationale"] = ""
        with self.assertRaisesRegex(ValueError, "rationale"):
            self.run_reviews([self.review])

    def test_missing_sources_rejected(self):
        self.review["sources"] = []
        with self.assertRaisesRegex(ValueError, "source evidence"):
            self.run_reviews([self.review])

    def test_invalid_span_rejected(self):
        self.review["sources"][0]["last_line"] = 2
        with self.assertRaisesRegex(ValueError, "line span"):
            self.run_reviews([self.review])


if __name__ == "__main__":
    unittest.main()
