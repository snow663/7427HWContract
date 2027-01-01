"""Check the executable inventory without requiring the private donor."""
import csv
import json
from pathlib import Path
import unittest

ROOT=Path(__file__).resolve().parent
S=json.loads((ROOT/'executable_inventory.json').read_text())
with (ROOT/'executable_spans.csv').open() as f:
    ROWS=list(csv.DictReader(f))

class CodeInventoryTest(unittest.TestCase):
    def test_partition(self):
        end=0;counts={}
        for r in ROWS:
            a,z=int(r['start'],16),int(r['end_exclusive'],16)
            self.assertEqual(a,end)
            self.assertEqual(z-a,int(r['bytes']))
            counts[r['kind']]=counts.get(r['kind'],0)+z-a
            end=z
        self.assertEqual(end,524288)
        self.assertEqual(counts,S['partition'])
        self.assertEqual(S['provisional_code_denominator'],290444)
        self.assertEqual(S['unresolved_ranges'],37)
    def test_counts(self):
        self.assertEqual((S['decoded_instructions'],S['decoded_code_bytes']),(77321,281236))
        self.assertEqual(S['quiet_observed_bytes']+S['not_observed_in_quiet_run_bytes'],281236)
        self.assertEqual(S['quiet_observed_instructions']+S['not_observed_in_quiet_run_instructions'],77321)
        self.assertEqual(sum(r['code_bytes'] for r in S['regions']),281236)
        self.assertEqual(sum(r['instructions'] for r in S['regions']),77321)
        self.assertEqual(S['prior_outside_entries_now_decoded']+S['prior_outside_entries_external'],138)
        self.assertEqual(len(S['outside_fixed_targets']),6)

if __name__=='__main__':unittest.main()
