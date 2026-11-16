# Component owner: Owais bin Fahim (testing and integration).
"""Regression tests for the independent CSV validation tool."""
import contextlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import check_dataset


class DatasetCheckerTests(unittest.TestCase):
    def check_pair(self, records, edges, fixture=True):
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            (base / 'records.csv').write_text(records, encoding='utf-8')
            (base / 'edges.csv').write_text(edges, encoding='utf-8')
            args = ['check_dataset.py'] + (['--fixture'] if fixture else [])
            args += [str(base / 'records.csv'), str(base / 'edges.csv')]
            with patch.object(sys, 'argv', args), contextlib.redirect_stdout(io.StringIO()) as output:
                status = check_dataset.main()
            return status, output.getvalue()

    def test_legacy_cycle_and_quoted_title(self):
        records = 'id,title,year,layer\n1,"A, paper",2000,1\n2,B,2001,2\n'
        status, out = self.check_pair(records, 'citing_id,cited_id\n1,2\n2,1\n')
        self.assertEqual(status, 0)
        self.assertIn('accepted edges: 2', out)

    def test_production_header_requires_keywords(self):
        status, out = self.check_pair('id,title,year,layer\n', 'citing_id,cited_id\n', False)
        self.assertEqual(status, 1)
        self.assertIn('invalid header', out)

    def test_malformed_records_are_reported(self):
        records = ('id,title,year,layer,keywords\n1,A,2000,1,ok\n'
                   '1,Duplicate,2000,1,ok\n2,B,2000,5,ok\n'
                   '2147483648,C,2000,1,ok\n3,D,2000,1,one;;two\n'
                   '4,E,2000,1\n5,F,2000,1,ok,extra\n')
        status, out = self.check_pair(records, 'citing_id,cited_id\n')
        self.assertEqual(status, 1)
        for text in ('duplicate ID', 'layer must', '32-bit', 'keywords must',
                     'expected 5 fields, got 4', 'expected 5 fields, got 6'):
            self.assertIn(text, out)

    def test_invalid_edges_and_reversed_year(self):
        records = 'id,title,year,layer,keywords\n1,A,2000,1,a\n2,B,2001,2,b\n'
        edges = 'citing_id,cited_id\n2,1\n2,1\n1,1\n9,1\n2,8\n2,1,7\n1,2\n'
        status, out = self.check_pair(records, edges, False)
        self.assertEqual(status, 1)
        for text in ('duplicate edge', 'self-loop', 'unknown endpoint in 9->1',
                     'unknown endpoint in 2->8', 'expected 2 fields, got 3',
                     'citing year earlier than cited year'):
            self.assertIn(text, out)


if __name__ == '__main__':
    unittest.main()
