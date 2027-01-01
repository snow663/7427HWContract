"""Check the retained original-instruction shutdown trace without private ROM."""
import csv
from pathlib import Path
import unittest

ROWS=list(csv.DictReader(Path(__file__).with_name('shutdown_retention.csv').open()))

def one(**filters):
    matches=[r for r in ROWS if all(r[k]==v for k,v in filters.items())]
    assert len(matches)==1, (filters,len(matches))
    return matches[0]

class ShutdownRetentionTest(unittest.TestCase):
    def test_two_input_admission(self):
        r=one(why='one_low_blocked')
        self.assertEqual((r['latch50'],r['latch51'],r['shutdown']),('1','0','1'))
        run=one(why='running')
        self.assertEqual(int(r['round'])-int(run['round']),810)
        r=one(pc='0588F2',why='write')
        self.assertEqual((r['latch50'],r['latch51'],r['hold'],r['value']),('0','0','0','02'))
        self.assertEqual(int(r['time32'])-int(r['hold_time']),720)
        r=one(pc='058888',why='entry')
        self.assertEqual(int(r['time32'])-int(r['hold_time']),80)

    def test_checksum_commit(self):
        before=one(pc='0658E6',why='write')
        self.assertEqual((before['checksum'],before['address'],before['value']),('3F7A','FFBEA4','C086'))
        r=one(why='application_reset_boundary')
        self.assertEqual((r['pc'],r['signature'],r['checksum'],r['gain_latch'],r['gain']),
                         ('056C2A','78AC5B06','0000','1','0A78'))

    def test_restart_control(self):
        for case,fresh,sum_ in [('valid_retention','0','0000'),('corrupt_retention','1','0100')]:
            with self.subTest(case=case):
                start=one(case=case,why='restart_input')
                self.assertEqual((start['checksum'],start['gain_latch']), (sum_,'1'))
                clear=one(case=case,pc='06429E',why='write',address='FF9C38',value='00000000')
                check=one(case=case,pc='06255E',why='entry')
                self.assertLess(ROWS.index(clear),ROWS.index(check))
                self.assertEqual(check['checksum'],sum_)
                destructive=[r for r in ROWS if r['case']==case and r['pc']=='06429E' and r['address']=='FFBEA4']
                self.assertEqual(len(destructive),3 if fresh=='1' else 0)
                idle=one(case=case,why='restart_idle')
                running=one(case=case,why='restart_running')
                self.assertEqual((idle['fresh'],idle['gain_latch'],idle['gain']),(fresh,'0','0DE7'))
                self.assertEqual((running['fresh'],running['gain_latch'],running['gain'],running['running']),
                                 (fresh,'1','0DE7','1'))

if __name__=='__main__':
    unittest.main()
