"""Check imported Blackbox graph contracts independently of the private BIN."""
import collections
import json
from pathlib import Path
import unittest

ROOT=Path(__file__).resolve().parent
STORE=ROOT/'.romtrace'/'96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc'

class CatchupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.graph={}
        cls.events=[]
        for p in sorted((STORE/'events').glob('*.json')):
            ev=json.loads(p.read_text())
            cls.events.append(ev)
            for r in ev['records']:
                cls.graph[r['id']]=r
    def edges(self,a,z,kind):
        return [r for r in self.graph.values() if r['type']=='edge' and r['from']==a and r['to']==z and r['kind']==kind]
    def test_full_snapshot_catalog(self):
        artifacts=[r for r in self.graph.values() if r['type']=='node' and r.get('kind')=='source-artifact']
        csv_root=[r for r in artifacts if r['id'].endswith('.csv') and '/' not in r['id'].removeprefix('artifact:')]
        self.assertGreaterEqual(len(csv_root),158)
        self.assertGreaterEqual(len(artifacts),291)
        self.assertTrue(all(r['details']['data_rows']>=0 and r['details']['columns'] for r in csv_root))
    def test_diagnostic_identity(self):
        items=[r for r in self.graph.values() if r['type']=='node' and r.get('kind')=='diagnostic-item']
        self.assertEqual(len(items),150)
        self.assertEqual(collections.Counter(r['details']['classification'] for r in items),
                         {'0':44,'1':43,'2':31,'3':32})
        self.assertEqual(self.graph['dtc:item:45']['details']['code'],'0500')
        self.assertTrue(self.edges('dtc:item:45','ram:ffba8a','has-status'))
        self.assertTrue(self.edges('code:040cd4','code:053b4c','calls'))
        self.assertTrue(self.edges('code:040cd4','code:060da8','calls'))
    def test_qspi_pid_and_unknown_scope(self):
        for a in range(0xff99bb,0xff99d6):
            self.assertTrue(self.edges('subsystem:qspi',f'ram:{a:06x}','publishes'))
        self.assertTrue(self.edges('ram:ff99c5','pid:01:11','produces-for'))
        for a in (0xff99bf,0xff99c0,0xff99c9,0xff99cb,0xff99d1,0xff99d5):
            self.assertEqual(self.graph[f'question:qspi-byte:{a:06x}']['status'],'open')
    def test_cross_system_paths(self):
        for a,z,k in [
            ('code:0542fa','ram:ff9b1e','writes'),
            ('code:02b0ea','ram:ff9d06','reads'),
            ('ram:ff9d53','subsystem:idle_memory','gates'),
            ('code:045c26','ram:ff9922','writes'),
            ('code:05dc62','ram:ff9922','writes'),
            ('code:046be2','ram:ff98c3','writes'),
            ('code:0500f2','hw:ffc002','writes'),
            ('ram:ff9bcf','subsystem:shutdown-retention','gates')]:
            self.assertTrue(self.edges(a,z,k),(a,z,k))
    def test_no_fabricated_coverage(self):
        for event in self.events[4:7]:
            self.assertFalse(any(r['type']=='coverage' for r in event['records']))
    def test_vector_inventory(self):
        for phase in ('boot','application'):
            for slot in range(256):
                self.assertIn(f'vector:{phase}:{slot:03d}',self.graph)
        self.assertFalse(self.edges('vector:boot:000','code:ffa000','points-to'))
        self.assertTrue(self.edges('vector:application:065','code:056bb6','points-to'))

if __name__=='__main__':
    unittest.main()
