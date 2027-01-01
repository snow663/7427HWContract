"""Check static snapshot regeneration and exact replay-footprint merge."""
import gzip
import json
import os
from pathlib import Path
import tempfile
import unittest
import table_inventory as t
import combine_table_replays as c
import execution_coverage as cov

ROOT=t.ROOT

class TableInventory(unittest.TestCase):
    def test_snapshot(self):
        s=json.loads((ROOT/'table_inventory.json').read_text())
        bases=t.rows(ROOT/'table_bases.csv')
        self.assertEqual(len(bases),3732)
        self.assertEqual(sum(s['base_tiers'].values()),len(bases))
        self.assertEqual(len({r['base'] for r in bases}),len(bases))
        self.assertEqual(len(t.rows(ROOT/'table_references.csv')),5540)
        self.assertEqual(len(t.rows(ROOT/'table_instruction_sites.csv')),473)
        self.assertEqual(len(t.rows(ROOT/'table_pointer_families.csv')),13)
        for r in t.rows(ROOT/'table_known_shapes.csv'):
            self.assertEqual(int(r['stride_bytes']),int(r['columns'])*int(r['element_bytes']))
            self.assertEqual(int(r['nominal_bytes']),int(r['stride_bytes'])*int(r['rows']))
            self.assertIn(r['base'],{x['base'] for x in bases})
            self.assertTrue((ROOT/r['source'].split('#')[0]).is_file())

    def test_replay_union(self):
        with gzip.open(ROOT/'table_replay_observations.json.gz','rt') as f:d=json.load(f)
        with tempfile.TemporaryDirectory() as tmp:
            work=Path(tmp)/'work';work.mkdir()
            for info in d['suites']:
                suite=info['suite']
                (work/(suite+'.json')).write_text(json.dumps(dict(info,rows=[r for r in d['rows'] if r['suite']==suite])))
            out=Path(tmp)/'out';c.combine(work,out)
            for name in ('table_replay_inventory.json','table_access_footprints.csv','table_replay_observations.json.gz'):
                self.assertEqual((out/name).read_bytes(),(ROOT/name).read_bytes(),name)
            s=json.loads((out/'table_replay_inventory.json').read_text())
            self.assertEqual(s['modeled_tbl_bytes'],6785)
            self.assertEqual(s['curve_and_grid_effective_bases'],333)
            self.assertEqual(s['grid_entry_unmatched_bytes'],0)

    @unittest.skipUnless(os.environ.get('BLACKBOX_BIN'),'exact private donor not supplied')
    def test_original_rom_reproduction(self):
        s,files=t.collect(cov.donor(Path(os.environ['BLACKBOX_BIN'])))
        self.assertEqual(s,json.loads((ROOT/'table_inventory.json').read_text()))
        for name,rs in files.items():
            self.assertEqual([{k:str(v) for k,v in r.items()} for r in rs],t.rows(ROOT/name),name)

if __name__=='__main__':unittest.main()
