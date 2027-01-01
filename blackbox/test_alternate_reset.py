"""Regression checks of recorded restart and pending report observations."""
import csv
from pathlib import Path
import unittest

with Path(__file__).with_name('alternate_reset.csv').open() as f:
    ROWS=list(csv.DictReader(f))

def select(case,**criteria):
    return [r for r in ROWS if r['case']==case and all(r[k]==v for k,v in criteria.items())]

def one(case,**criteria):
    a=select(case,**criteria)
    assert len(a)==1,(case,criteria,len(a))
    return a[0]

class AlternateResetTest(unittest.TestCase):
    def test_signature_and_sum_independent(self):
        cases=[('active_application','1','1','50FE',0),('active_zero_sum','1','1','0000',0),
               ('unknown_zero_sum','0','1','0000',0),('shutdown_zero_sum','0','0','0000',1),
               ('shutdown_bad_sum','0','1','0001',1),('active_reset_vector','1','1','50FE',0)]
        for case,active,fresh,sum_,checked in cases:
            with self.subTest(case=case):
                start=one(case,why='restart_input')
                self.assertEqual(start['checksum'],sum_)
                self.assertEqual(start['gain_latch'],'1')
                check=select(case,pc='062544')
                self.assertEqual(len(check),checked)
                if check:self.assertEqual(check[0]['checksum'],sum_)
                self.assertEqual(len(select(case,why='retained_pattern_write')),3*int(fresh))
                idle=one(case,why='restart_idle')
                self.assertEqual((idle['signature'],idle['active'],idle['fresh'],idle['gain_latch']),
                                 ('BD38391D',active,fresh,'0'))

    def test_report_admission_and_duplicate(self):
        for case in ('active_application','active_zero_sum','active_reset_vector'):
            with self.subTest(case=case):
                calls=select(case,pc='04EB18')
                self.assertEqual([(r['tick'],r['pending3'],r['last_report_tick']) for r in calls],
                                 [('32','0','0'),('64','1','32')])
                first=one(case,pc='031ACE',tick='32')
                self.assertEqual(int(first['pending_count']),int(calls[0]['pending_count'])+1)
                done=one(case,why='restart_scheduled')
                self.assertEqual((done['report_gate'],done['pending3'],done['last_report_tick']),('1','1','64'))

    def test_nonactive_and_qualifier_negatives(self):
        for case,qualifier in [('unknown_zero_sum','1'),('shutdown_zero_sum','1'),
                               ('shutdown_bad_sum','1'),('active_block_bit0','0'),('active_block_bit2','0')]:
            with self.subTest(case=case):
                self.assertEqual(select(case,pc='04EB18'),[])
                done=one(case,why='restart_scheduled')
                self.assertEqual((done['qualifier'],done['report_gate'],done['pending3'],done['last_report_tick']),
                                 (qualifier,'0','0','0'))
                if qualifier=='0':
                    test=one(case,why='qualifier_input')
                    self.assertEqual((test['active'],test['source_flags']),('1','01' if case.endswith('bit0') else '04'))
                    self.assertEqual(done['active'],'1')

if __name__=='__main__':unittest.main()
