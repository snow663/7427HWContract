"""Check the persisted PC union, suite memberships and unreached ranges."""
import csv
import gzip
import hashlib
import json
from pathlib import Path
import unittest

ROOT=Path(__file__).resolve().parent
S=json.loads((ROOT/'execution_coverage.json').read_text())

class ExecutionCoverageTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with gzip.open(ROOT/'execution_pc_map.csv.gz','rt',newline='') as f:
            cls.rows=[(int(r['pc'],16),int(r['width']),int(r['boot_fixture_mask'],16),int(r['isolated_mask'],16)) for r in csv.DictReader(f)]
        cls.suites=S['suite_order']
    def test_exact_static_partition(self):
        self.assertEqual(len(self.rows),77321)
        self.assertEqual(sum(r[1] for r in self.rows),281236)
        self.assertTrue(all(a%2==0 and n%2==0 and n>0 for a,n,_,_ in self.rows))
        self.assertTrue(all(a+n<=b for (a,n,_,_),(b,_,_,_) in zip(self.rows,self.rows[1:])))
        with (ROOT/'executable_spans.csv').open() as f:
            spans=[(int(r['start'],16),int(r['end_exclusive'],16)) for r in csv.DictReader(f) if r['kind']=='decoded_code']
        found=[]
        for a,n,_,_ in self.rows:
            if found and found[-1][1]==a:found[-1]=(found[-1][0],a+n)
            else:found.append((a,a+n))
        self.assertEqual(found,spans)
    def test_union_and_suite_membership(self):
        def stats(pred):
            rows=[r for r in self.rows if pred(r[2],r[3])]
            return {'instructions':len(rows),'bytes':sum(r[1] for r in rows)}
        self.assertEqual(stats(lambda b,i:bool(b|i)),S['observed_union'])
        self.assertEqual(stats(lambda b,i:bool(b)),S['boot_fixture'])
        self.assertEqual(stats(lambda b,i:bool(i)),S['isolated_fixture'])
        self.assertEqual(stats(lambda b,i:bool(i) and not b),S['isolated_only'])
        self.assertEqual(stats(lambda b,i:not(b|i)),S['unreached'])
        self.assertTrue(all((b|i)<1<<len(self.suites) for _,_,b,i in self.rows))
        for n,s in enumerate(S['suites']):
            for key,which in [('scheduler',lambda b,i:b),('isolated',lambda b,i:i),('union',lambda b,i:b|i)]:
                r=stats(lambda b,i:bool(which(b,i)&(1<<n)))
                self.assertEqual(r['instructions'],s[key+'_mapped_starts'])
                self.assertEqual(r['bytes'],s[key+'_mapped_bytes'])
            for key,which in [('scheduler',lambda b,i:b),('isolated',lambda b,i:i)]:
                bitmap=bytearray(524288//2)
                for a,_,b,i in self.rows:
                    if which(b,i)&(1<<n):bitmap[a//2]=1
                for u in S['unmatched_observations']:
                    mask=int(u['boot_fixture_mask' if key=='scheduler' else 'isolated_mask'],16)
                    if mask&(1<<n):bitmap[int(u['pc'],16)//2]=1
                self.assertEqual(hashlib.sha256(bitmap).hexdigest(),s['bitmap_sha256'][key])
        self.assertEqual(S['suites'][0]['scheduler_mapped_starts'],18290)
        self.assertEqual(S['suites'][0]['scheduler_mapped_bytes'],67386)
    def test_gap_inventory(self):
        gaps=[]
        for a,n,b,i in self.rows:
            if b|i:continue
            if gaps and gaps[-1][1]==a:
                start,_,count=gaps[-1];gaps[-1]=(start,a+n,count+1)
            else:gaps.append((a,a+n,1))
        with (ROOT/'execution_unreached.csv').open() as f:
            rows=[(int(x['start'],16),int(x['end_exclusive'],16),int(x['instructions'])) for x in csv.DictReader(f)]
        self.assertEqual(gaps,rows)
        self.assertEqual(len(gaps),S['unreached_intervals'])
        self.assertEqual(sum(z-a for a,z,_ in gaps),S['unreached']['bytes'])

if __name__=='__main__':unittest.main()
