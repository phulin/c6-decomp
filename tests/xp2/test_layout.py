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

    def test_inline_files_match_linux_line_tables(self):
        source = ROOT / 'src'
        self.assertEqual({path.relative_to(source).as_posix() for path in source.rglob('*.inl')}, {
            'Civ6/Src/GameCore/Core/Common/Map_IInstance.inl',
            'Civ6/Src/GameCore/Core/Common/Map_Instance.inl',
            'CivTech/SDKSources/HavokScript/source/virtualMachine/hksObject.inl',
            'CivTech/SDKSources/HavokScript/source/virtualMachine/lua_impl.inl',
        })

    def test_original_combined_sources(self):
        linux = build_linux.groups()
        windows = winunits.large_units()
        combined = {name: files for name, files in linux.items() if len(files) > 1}
        self.assertEqual(set(combined), {'_Definitions_XP2_All', '_GameEffects_XP2_All'})
        definitions = combined['_Definitions_XP2_All']
        effects = combined['_GameEffects_XP2_All']
        self.assertEqual(len(definitions), 326)
        self.assertEqual(len(effects), 1225)
        self.assertCountEqual(windows['def'], definitions)
        separate, = linux['GameEffects_Requirements_PlotImprovedResourceClassTypeMatches']
        self.assertCountEqual(windows['all'], [*effects, separate])
        for name, files in winunits.regular_units().items():
            self.assertEqual(len(files), 1, name)

    def test_all_source_fragments_are_merged(self):
        source = ROOT / 'src'
        for path in source.rglob('*'):
            if not path.is_file():
                continue
            name = path.relative_to(source)
            self.assertNotIn(name.parts[0], ('Reconstruction', 'au'), name)
            self.assertNotIn('.parts/', name.as_posix())
            self.assertNotRegex(path.read_bytes(), rb'(?m)^\s*#\s*include\s*["<](?:Reconstruction|au)/', name)

    def test_river_utilities_belong_to_both_game_builds(self):
        river = 'Civ6/Src/GameCore/Shared/WorldBuilder_RiverUtilities.cpp'
        for units in (build_linux.groups(), winunits.regular_units()):
            self.assertEqual(units['WorldBuilder_RiverUtilities'], [river])

    def test_translated_scripts_stay_in_the_native_build(self):
        scripts = ROOT / 'src/Host/Scripting'
        translated = {p.relative_to(ROOT / 'src').as_posix() for p in scripts.rglob('*.cpp')}
        self.assertIn('Host/Scripting/WorldCongress.cpp', translated)
        self.assertIn('Host/Scripting/Maps/Pangaea.cpp', translated)
        self.assertFalse(translated & build_linux.sources(windows=True))

    def test_no_reconstructed_source_fragments(self):
        for path in build_linux.sources():
            source = (ROOT / 'src' / path).read_text()
            self.assertNotRegex(source, r'(?m)^\s*#\s*include\s*["<].*\.cpp[">]')

    def test_both_manifests_cover_the_shared_sources_once(self):
        units = build_linux.groups()
        shared = {p for group in units.values() for p in group}
        count = build_windows.check_sources(winunits.regular_units(), winunits.large_units())
        host = list((ROOT / 'src').glob('**/Windows/**/*.cpp'))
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
