import unittest
from pathlib import Path
import tempfile
from empirical_inputs import load,TAGS,encode
from decimal import Decimal

ROOT=Path(__file__).parent
class Empirical(unittest.TestCase):
    def test_committed_windows(self):
        for path in sorted((ROOT/'empirical').glob('*.csv')):
            stream,meta=load(path)
            self.assertEqual(len(stream),160)
            self.assertEqual(tuple(k for k,v in stream[0].inputs),tuple(TAGS))
            self.assertTrue(all(0<=v<=255 for s in stream for k,v in s.inputs))
            self.assertGreater(len(set(s.inputs for s in stream)),1)
            self.assertEqual(stream[1].logical_time,10000)
            self.assertTrue(all(0<=x['age_us']<=500000 for x in meta['source']))
    def test_bounds_and_stale(self):
        with self.assertRaises(ValueError):encode('NaN',Decimal(1))
        with self.assertRaises(ValueError):encode('6',Decimal(51))
        original=next((ROOT/'empirical').glob('*.csv')).read_text().splitlines()
        with tempfile.TemporaryDirectory() as tmp:
            p=Path(tmp)/'gap.csv'
            row=original[1].split(',');other=original[2].split(',')
            other[1]=str(Decimal(row[1])+1)
            p.write_text(original[0]+'\n'+','.join(row)+'\n'+','.join(other)+'\n')
            stream,_=load(p,limit=200)
            self.assertEqual(len(stream),51)
if __name__=='__main__':unittest.main()
