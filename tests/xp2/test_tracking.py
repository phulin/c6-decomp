from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import build_windows
import match_linux
import track


class TrackingTests(unittest.TestCase):
    def test_duplicate_and_missing_sources(self):
        with patch('build_linux.sources', return_value={'a', 'b'}):
            with self.assertRaisesRegex(ValueError, 'missing=.*b.*repeated=.*a'):
                build_windows.check_sources({'one': ['a']}, {'two': ['a']})

    def test_weak_link_order_and_strong_precedence(self):
        weak = [(34, 'different', 'a'), (34, 'exact', 'b')]
        self.assertEqual(match_linux.select(weak), ('different', 'a'))
        self.assertEqual(match_linux.select(weak + [(18, 'exact', 'c')]), ('exact', 'c'))
        self.assertEqual(match_linux.select([(2, 'exact', 'a'), (2, 'exact', 'b')])[0], 'ambiguous')

    def test_aliases_count_once(self):
        symbol = SimpleNamespace(value=15, info=18)
        rows = match_linux.aggregate({'C1': [symbol], 'C2': [symbol]},
                                     {'C2': [(18, 'relocated', 'a')]})
        self.assertEqual(rows, {'0000000f': ['relocated', 'C2', 'a', 'strong']})

    def test_equal_net_linux_loss(self):
        old = {'a': ['exact'], 'b': ['different']}
        new = {'a': ['unresolved'], 'b': ['relocated']}
        self.assertIn(('matched', 1, ['b'], ['a']), list(track.changes('linux', old, new)))

    def test_windows_reference_regression(self):
        old = {'a': ['anchored', 'func', 'file', 'near', 17, False]}
        new = {'a': ['discrepancy', 'func', 'file', 'near', 17, True]}
        changes = list(track.changes('new', old, new))
        self.assertIn(('candidate', 1, [], []), changes)
        self.assertIn(('anchored', 0, [], ['a']), changes)
        self.assertIn(('candidate without flagged call', 0, [], ['a']), changes)

    def test_windows_exclusions_are_exact_and_keep_overloads_visible(self):
        with tempfile.TemporaryDirectory() as folder:
            manifest = Path(folder) / 'excluded.tsv'
            manifest.write_text('Area\tSymbol\nUI\t?View@@YAXH@Z\n')
            issues = ['"void View(int)" (?View@@YAXH@Z)', '"void View()" (?View@@YAXXZ)', 'unknown']
            self.assertEqual(track.windows_link_scope(issues, manifest), {'UI': 1, 'in scope': 2})
            with manifest.open('a') as out:
                out.write('UI\t?View@@YAXH@Z\n')
            with self.assertRaises(ValueError):
                track.windows_link_scope(issues, manifest)

    def test_latest_windows_target(self):
        with tempfile.TemporaryDirectory() as folder, \
                patch.object(track, 'REPORTS', Path(folder)), \
                patch.object(track.cmp, 'DLL', {'new': 'latest.dll'}), \
                patch.object(track, 'digest', return_value='hash') as digest, \
                patch.object(track.build_windows, 'build', return_value=['unit.obj']), \
                patch.object(track.link_xp2, 'windows', return_value=[]), \
                patch.object(track.match_windows, 'measure', return_value={}) as measure:
            run = track.run_target('windows', 1)
            measure.assert_called_once_with(['unit.obj'], 'new')
            self.assertEqual(set(run['results']), {'new'})
            self.assertIn('latest.dll', digest.call_args_list[1].args[0])

    def test_snapshot_cannot_replace_baseline(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'test.gz'
            track.save(p, {'test': 1})
            with self.assertRaises(FileExistsError):
                track.save(p, {'test': 2})
            self.assertEqual(track.read(p), {'test': 1})


if __name__ == '__main__':
    unittest.main()
