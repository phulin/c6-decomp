import csv
from pathlib import Path
import unittest

import build_linux
import build_windows
from compare import windows_delta
import winunits
from workspace import ROOT


class SourceLayoutTests(unittest.TestCase):
    def test_source_paths(self):
        with (ROOT / 'data/xp2/source-layout.tsv').open() as stream:
            paths = {row['Current path'] for row in csv.DictReader(stream, delimiter='\t')}
        missing = [name for name in paths if not (ROOT / name).is_file()]
        self.assertFalse(missing, missing[:5])

    def test_both_manifests_cover_the_shared_sources_once(self):
        units = build_linux.groups()
        shared = {p for group in units.values() for p in group}
        count = build_windows.check_sources(winunits.regular_units(), winunits.large_units())
        host = list((ROOT / 'src/Host/Windows').rglob('*.cpp'))
        self.assertEqual(count, len(shared) + len(host))
        with (ROOT / 'data/ports.tsv').open() as stream:
            paths = {row['output'] for row in csv.DictReader(stream, delimiter='\t')}
        self.assertFalse(paths - {'src/' + p for p in shared})


class RegressionTests(unittest.TestCase):
    def test_focused_matches_are_counted_once_and_losses_stay_visible(self):
        baseline = dict(dll='a', scope=['0x1', '0x2', '0x3'], matches=['0x1'])
        current = dict(baseline, matches=['0x1', '0x3'])
        self.assertEqual(windows_delta(baseline, current, ['0x1', '0x2']), ({'0x3'}, {'0x2'}))

    def test_changed_scope_or_dll_rejected(self):
        baseline = dict(dll='a', scope=['0x1'], matches=[])
        for change in (dict(dll='b'), dict(scope=['0x2'])):
            with self.assertRaises(ValueError):
                windows_delta(baseline, dict(baseline, **change))
