"""Focused checks for XP2 relocation semantics and disassembly diagnostics."""
import json
from pathlib import Path
import struct
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from match import main, brief_differences, callback_diagnostics, candidate_aliases, identify, mismatch_report, plan_comparisons, select, summarize, verified_text, verify_short_tail
from match import MODULE, copy_baseline, emitted_copies
from match_catalog import coverage, factory_context, lua_context
from match_build import ROOT, inline_overlay, source_contexts
from match_diff import difference
from match_elf import (GOTPCREL, PC32, PLT32, Elf, Image, Object, Relocation, Symbol, abi_peer,
                       closure_callback, closure_key, closure_table, compare, invoke_target, linked_aliases, local_target, verified_peer)


class MatcherTest(unittest.TestCase):
    def test_diplomatic_relations_archive_precedes_signal_callbacks(self):
        source = ROOT / "src/GameCore/Game/DiplomaticRelations.cpp"
        reader = "Serialization/GameCore/Game/DiplomaticRelations.cpp"
        _, context = next(source_contexts([source], ROOT))
        self.assertIn(reader, context)
        _, explicit = next(source_contexts([source], ROOT, [reader]))
        self.assertNotIn(reader, explicit)

    def test_shared_definition_contexts(self):
        for path, definition in (
                ("GameCore/Barbarian/Instance.cpp", "GameCore/Unit/ArchivedOwner.inl"),
                ("GameCore/Barbarian/Manager.cpp", "Types/CharPointer.inl"),
                ("GameCore/Player/Culture.cpp", "GameCore/PlotCoordCopy.cpp"),
                ("GameCore/WorldBuilder/Map/Functions.cpp", "GameCore/PlotCoordCopy.cpp"),
                ("GameCore/Player/Resources.cpp", "GameCore/Player/CityID.cpp"),
                ("GameCore/Player/Resources.cpp", "GameCore/Player/ComponentIDConstructors.cpp"),
                ("Serialization/GameCore/Game/DiplomaticRelations.cpp", "GameCore/Game/DiplomaticRelations.cpp"),
                ("Serialization/GameCore/AI/Diplomatic.cpp", "Types/VectorInt.inl"),
                ("GameCore/Map/River/RiverDataModel.cpp", "Types/VectorInt.inl")):
            source = ROOT / "src" / path
            with self.subTest(path=path):
                _, context = next(source_contexts([source], ROOT))
                self.assertEqual(context.count(definition), 1)
                _, explicit = next(source_contexts([source], ROOT, [definition]))
                self.assertNotIn(definition, explicit)

    def test_copy_check_selects_only_verified_unregistered_exports_per_object(self):
        rows = [dict(rva=hex(rva), group=group, status=status)
                for rva, group, status in [(1, "direct", "exact"), (2, "template", "relocated"),
                                          (3, "registered", "exact"), (4, "template", "mixed"),
                                          (5, "unmapped", "exact")]]
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "baseline.json"
            path.write_text(json.dumps(dict(image_sha256=MODULE, profiles={
                "O1": dict(catalog=dict(results=rows))})))
            baseline = copy_baseline(path, "O1")
            self.assertEqual(baseline, {"0x1", "0x2", "0x5"})
            with self.assertRaisesRegex(ValueError, "catalog"):
                copy_baseline(path, "other")
        functions = {str(i): [Symbol(str(i), info, 1, i, 12)]
                     for i, info in enumerate([18, 34, 34, 18, 2], start=1)}
        image = SimpleNamespace(functions=functions)
        self.assertEqual(list(emitted_copies(image, image, [dict(rva="0x1")], baseline)),
                         [dict(rva="0x2", linkage="2", split="copies")])
        self.assertEqual(len(list(emitted_copies(image, image, [], baseline))), 2)

    def test_catalog_can_save_registered_diffs_without_overwriting_json(self):
        with TemporaryDirectory() as tmp, patch("match.ROOT", Path(tmp)), patch("match.run") as run:
            default = Path(tmp) / "target/reconstruction/match/registered.json"
            argv = ["match.py", "--all", "--catalog", "--diff-report"]
            with patch("sys.argv", argv + ["batch.diff"]):
                main()
            args = run.call_args.args[0]
            self.assertEqual(args.json, default)
            self.assertEqual(args.diff_report, Path("batch.diff"))
            with patch("sys.argv", argv + [str(default)]), patch("sys.stderr"), self.assertRaises(SystemExit):
                main()
            run.assert_called_once()

    def test_file_batch_includes_new_addresses_once_and_respects_ownership(self):
        with TemporaryDirectory() as tmp, patch("match.ROOT", Path(tmp)):
            root = Path(tmp)
            (root / "data").mkdir()
            (root / "data/ports.tsv").write_text(
                "rva\toutput\tlinkage\n0x1\tsrc/A.cpp\tfirst\n0x2\tsrc/B.cpp\tsecond\n")
            args = SimpleNamespace(file=[[root / "src/A.cpp", "0x3", "0x1", "03"]], all=False,
                                   calibrate=False, rvas=[])
            self.assertEqual([(r["rva"], r["linkage"]) for r in select(args)],
                             [("0x1", "first"), ("0x3", "")])
            args.rvas = ["0x2"]
            with self.assertRaisesRegex(ValueError, "already belongs"):
                select(args)
            args.file.append([root / "src/B.cpp", "0x4"])
            with self.assertRaisesRegex(ValueError, "immediately after"):
                select(args)
            args.rvas = []
            self.assertEqual({r["rva"]: r["output"] for r in select(args)},
                             {"0x1": "src/A.cpp", "0x2": "src/B.cpp",
                              "0x3": "src/A.cpp", "0x4": "src/B.cpp"})
            args.file[-1].append("0x3")
            with self.assertRaisesRegex(ValueError, "already belongs"):
                select(args)

    def setUp(self):
        self.rva = 0x2000
        self.sym = Symbol("method", 18, 1, self.rva, 6)
        self.candidate = Symbol("method", 18, 2, 0x10, 6)
        self.external = Symbol("target", 16, 0, 0, 0)
        self.image = SimpleNamespace(local_files={}, plt={"target": 0x1000}, got={"target": 0x4000},
                                     functions={"method": [self.sym]}, code=lambda s: self.original)
        self.obj = SimpleNamespace(functions={"method": [self.candidate]}, code=lambda s: self.code,
                                   relocations={2: []})
        self.original = self.code = b"\xb8\x01\x00\x00\x00\xc3"

    def resolve(self, kind, dest, opcode=b"\xe8", addend=-4):
        self.original = opcode + struct.pack("<i", dest - self.rva - len(opcode) - 4) + b"\xc3"
        self.code = opcode + bytes(4) + b"\xc3"
        self.obj.relocations[2] = [Relocation(0x10 + len(opcode), kind, self.external, addend)]
        return self.check()

    def check(self):
        return compare(self.image, self.sym, self.obj, self.candidate)

    def test_merged_wide_literals_require_aligned_complete_code_units(self):
        for width in (2, 4):
            literal = "AB\0".encode("utf-{}-le".format(width * 8))
            sec = SimpleNamespace(name=".rodata.str", offset=0, size=len(literal), flags=50, stride=width)
            self.obj.sections = [None, sec]
            self.obj.data = literal
            self.obj.relocations[1] = []
            sym = Symbol("wide", 1, 1, 0, len(literal))
            self.assertEqual(Object.literal(self.obj, sym), literal)
            self.assertIsNone(Object.literal(self.obj, sym._replace(value=1)))
            sec.size -= 1
            self.assertIsNone(Object.literal(self.obj, sym))

    def test_switch_string_table_checks_each_pointer_and_string(self):
        self.external = Symbol("", 3, 3, 0, 0)
        strings = Symbol("", 3, 4, 0, 0)
        table = SimpleNamespace(name=".data.rel.ro..Lswitch.table.method", size=16, kind=1)
        data = SimpleNamespace(name=".rodata.str1.1", offset=0, size=4, kind=1, stride=1, flags=50)
        self.obj.sections = [None, None, None, table, data]
        self.obj.data = b"a\0b\0"
        self.obj.literal = lambda sym: Object.literal(self.obj, sym)
        entries = [Relocation(0, 1, strings, 0), Relocation(8, 1, strings, 2)]
        self.obj.relocations.update({3: entries, 4: []})
        self.image.literal_matches = lambda addr, value: {0x4000: b"a\0", 0x4010: b"b\0"}.get(addr) == value
        self.image.string_pointers = {0x3000: 0x4000, 0x3008: 0x4010}
        result = self.resolve(PC32, 0x3000)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["entries"], 2)
        for wrong in (entries[:1], entries[:1] * 2, [entries[0], entries[1]._replace(kind=PC32)],
                      [entries[0], entries[1]._replace(addend=0)], [entries[0], entries[1]._replace(addend=4)]):
            self.obj.relocations[3] = wrong
            self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.obj.relocations[3] = entries
        self.candidate = self.candidate._replace(name="_Z6methodv")
        table.name = ".data.rel.ro._ZZ6methodvE5names"
        self.assertEqual(self.resolve(PC32, 0x3000).status, "relocated")
        for wrong in (".data.rel.ro._ZZ6methodvE4names", ".data.rel.ro._ZZ6othervE5names"):
            table.name = wrong
            self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        table.name = ".data.rel.ro._ZZ6methodvE5names"
        name = "_ZN4GameL5namesE"
        table.name = ".data.rel.ro." + name
        self.obj.relro_objects = {name: [Symbol(name, 1, 3, 0, 16)]}
        symbol = Symbol(name, 1, 7, 0x3000, 16)
        self.image.relro_objects = {name: [symbol]}
        self.assertEqual(self.resolve(PC32, 0x3000).status, "relocated")
        self.image.unit_file = lambda address: None
        for bad in ([], [symbol, symbol], [symbol._replace(value=0x3010)], [symbol._replace(size=8)]):
            self.image.relro_objects[name] = bad
            self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        # A static array in a header has a copy in every unit that includes it.
        other = symbol._replace(value=0x3040)
        self.image.relro_objects[name] = [other, symbol]
        for owner, files, status in (("A.cpp", ("B.cpp", "A.cpp"), "relocated"), ("B.cpp", ("B.cpp", "A.cpp"), "unresolved"),
                                     ("A.cpp", ("A.cpp", "A.cpp"), "unresolved"), (None, (None, None), "unresolved")):
            self.image.unit_file = lambda address: owner
            self.image.local_files = dict(zip((other, symbol), files))
            self.assertEqual(self.resolve(PC32, 0x3000).status, status)
        self.image.relro_objects[name] = [symbol]
        del self.image.string_pointers[0x3008]
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")

    def test_switch_values_require_the_entire_read_only_table(self):
        self.external = Symbol("", 3, 3, 0, 0)
        self.obj.literal = lambda s: None
        table = SimpleNamespace(kind=1, name=".rodata..Lswitch.table.method", offset=2, size=8, flags=2)
        self.obj.sections = [None, None, None, table]
        self.obj.locals = {}
        values = struct.pack("<ii", 2, 5)
        self.obj.data = b"xx" + values
        self.image.literal_matches = lambda addr, data: (addr, data) == (0x3000, values)
        result = self.resolve(PC32, 0x3000)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["size"], 8)
        self.assertEqual(self.resolve(PC32, 0x3004).status, "unresolved")
        self.obj.data = b"xx" + struct.pack("<ii", 2, 6)
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.obj.data = b"xx" + values
        for field, invalid in (("flags", 3), ("size", 4), ("name", ".rodata..Lswitch.table.other")):
            original = getattr(table, field)
            setattr(table, field, invalid)
            self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
            setattr(table, field, original)
        self.obj.relocations[3] = [Relocation(0, PC32, self.external, 0)]
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")

    def test_jump_table_verifies_every_case_against_its_function(self):
        self.external = Symbol("", 3, 3, 0, 0)
        self.obj.literal = lambda s: None
        self.obj.sections = [SimpleNamespace(kind=1, name=".rodata.method", size=8)] * 4
        text = Symbol("", 3, self.candidate.section, 0, 0)
        cases = [Relocation(0, PC32, text, 0x11), Relocation(4, PC32, text, 0x19)]
        self.obj.relocations[3] = cases
        self.image.literal_matches = lambda addr, data: (
            addr == 0x3000 and data == struct.pack("<ii", 0x2001 - addr, 0x2005 - addr))
        result = self.resolve(PC32, 0x3000)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["entries"], 2)
        self.assertEqual(self.resolve(PC32, 0x3004).status, "unresolved")
        # A second switch refers to its own table within the same section.
        self.assertEqual(self.resolve(PC32, 0x3004, addend=0).status, "relocated")
        self.assertEqual(self.resolve(PC32, 0x3000, addend=0).status, "unresolved")
        for addend in (-8, -3, 4):
            self.assertEqual(self.resolve(PC32, 0x3004 + addend, addend=addend).status, "unresolved")
        for invalid in (cases[:1], cases[:1] * 2,
                        [cases[0], cases[1]._replace(addend=0x18)],
                        [cases[0], cases[1]._replace(kind=PLT32)],
                        [cases[0], cases[1]._replace(symbol=text._replace(section=1))]):
            self.obj.relocations[3] = invalid
            self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.image.literal_matches = lambda addr, data: True
        self.obj.relocations[3] = [cases[0], cases[1]._replace(addend=0x1a)]
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")

    def test_unit_cache_uses_complete_successful_lookups(self):
        image = Image.__new__(Image)
        image.path = Path("XP2")
        image.units = {}
        listing = 'DW_TAG_compile_unit\n DW_AT_name ("dir/File.cpp")\nDW_TAG_subprogram'
        with TemporaryDirectory() as tmp, patch("match_elf.subprocess.check_output") as lookup:
            image.unit_cache = Path(tmp)
            lookup.return_value = listing
            self.assertEqual(image.unit_file(self.rva), "File.cpp")
            image.units.clear()
            self.assertEqual(image.unit_file(self.rva), "File.cpp")
            lookup.assert_called_once()
            image.units.clear()
            (image.unit_cache / "2000").write_text("truncated")
            self.assertEqual(image.unit_file(self.rva), "File.cpp")
            self.assertEqual(lookup.call_count, 2)
            lookup.side_effect = OSError()
            self.assertIsNone(image.unit_file(0x2001))
            self.assertFalse((image.unit_cache / "2001").exists())

    def test_brief_differences_skip_matches_and_keep_missing(self):
        rows = [dict(status="exact"), dict(status="relocated"),
                dict(status="unresolved", linkage="_ZN1A1fEv", rva="0x1",
                     unresolved={4: "unknown"}, original_size=9, candidate_size=9),
                dict(status="missing", linkage="_ZN1A1gEv", rva="0x2")]
        self.assertEqual(brief_differences("O1", rows),
                         ["O1 0x1 unresolved 9/9 B 1 unresolved  A::f", "O1 0x2 missing  A::g"])
        self.assertFalse(brief_differences("O1", rows[:2]))

    def test_mismatch_report_groups_files_and_skips_successes(self):
        rows = [dict(source="A.cpp", status="different", linkage="_ZN1A1fEv", rva="0x1", diff="-ret"),
                dict(source="B.cpp", status="missing", linkage="", rva="0x2", error="not emitted"),
                dict(source="A.cpp", status="unresolved", linkage="_ZN1A1gEv", rva="0x3", diff="+call"),
                dict(source="B.cpp", status="relocated")]
        self.assertEqual(list(mismatch_report({"O1": dict(results=rows)})), [
            "=== A.cpp (2)", "O1 0x1 different  A::f", "-ret", "",
            "O1 0x3 unresolved  A::g", "+call", "",
            "=== B.cpp (1)", "O1 0x2 missing", "not emitted", ""])
        self.assertFalse(list(mismatch_report({"O1": dict(results=rows[-1:])})))

    def test_callback_diagnostics_compare_all_candidates_and_only_marked_addresses(self):
        source = SimpleNamespace(read_text=lambda: "// Linux XP2 RVA 0x2000\n")
        name = "_ZZ1fvENK4$_31clEi"
        self.image.functions = {name: [self.sym._replace(name=name),
                                       self.sym._replace(name=name, value=0x3000)]}
        self.obj.functions = {}
        for ordinal in ("0", "1"):
            candidate = name.replace("4$_31", "3$_" + ordinal)
            self.obj.functions[candidate] = [self.candidate._replace(name=candidate)]
        with patch("builtins.print") as output:
            callback_diagnostics(self.image, self.obj, source, {}, 0, True)
        self.assertEqual([c.args[0] for c in output.call_args_list],
                         ["callback 0x2000 vs $_0 exact 6/6 B", "callback 0x2000 vs $_1 exact 6/6 B"])

    def test_strict_bytes_and_size(self):
        self.assertEqual(self.check().status, "exact")
        self.code += b"\x90"
        self.assertEqual(self.check().status, "different")
        self.code = self.original.replace(b"\x01", b"\x02")
        self.assertEqual(self.check().status, "different")
        self.assertIn("+mov eax,0x2", difference(self.check(), self.rva, {}))

    def test_resolve_only_the_named_call(self):
        self.assertEqual(self.resolve(PLT32, 0x1000).status, "relocated")
        self.assertEqual(self.resolve(PLT32, 0x1100).status, "different")
        self.assertEqual(self.resolve(PLT32, 0x1000, addend=-3).status, "different")
        self.assertEqual(self.resolve(GOTPCREL, 0x4000, b"\x48\x8b\x05").status, "relocated")
        self.assertEqual(self.resolve(GOTPCREL, 0x1000, b"\x48\x8b\x05").status, "different")

    def test_unresolved_not_a_match_even_with_zero_displacement(self):
        self.image.plt.clear()
        result = self.resolve(PLT32, self.rva + 5)
        self.assertEqual(result.status, "unresolved")
        self.assertIn("target", difference(result, self.rva, {}))
        self.assertEqual(self.resolve(99, 0x1000).status, "unresolved")
        self.code = b"\xe9" + self.code[1:]
        self.assertEqual(self.check().status, "different")

    def test_allocator_path_diagnostics_respect_rodata_bounds(self):
        image = Image.__new__(Image)
        image.data = b"..\0../Unit Commands/Airlift.cpp\0Other.cpp\0"
        sec = SimpleNamespace(address=0x3000, offset=3, size=len(image.data) - 4)
        image.named = {".rodata": sec}
        self.assertEqual(image.rodata_text(0x3000), "../Unit Commands/Airlift.cpp")
        self.assertIsNone(image.rodata_text(0x2fff))
        self.assertIsNone(image.rodata_text(0x3000 + sec.size - len("Other.cpp")))
        self.original = b"\x48\x8d\x15" + struct.pack("<i", 0x3000 - self.rva - 7)
        diff = difference(self.check(), self.rva, {}, rodata_text=image.rodata_text)
        self.assertIn('"../Unit Commands/Airlift.cpp"', diff)

    def test_literal_diagnostic_uses_exact_target_and_escapes_text(self):
        image = Image.__new__(Image)
        image.data = b'UNDEFINED\0Key"Name\n\0\x01\0' + b'x' * 512 + b'\0'
        image.named = {".rodata": SimpleNamespace(address=0x3000, offset=0, size=len(image.data))}
        self.assertEqual(image.rodata_text(0x3000), "UNDEFINED")
        self.assertEqual(image.rodata_text(0x3009), "")
        self.assertIsNone(image.rodata_text(0x3014))
        self.assertIsNone(image.rodata_text(0x3016))
        for offset, expected in ((9, '""'), (10, r'"Key\"Name\n"')):
            self.original = b"\x48\x8d\x15" + struct.pack("<i", 0x3000 + offset - self.rva - 7)
            diff = difference(self.check(), self.rva, {}, rodata_text=image.rodata_text)
            self.assertIn(expected, diff)

    def test_moved_string_is_identified_without_resolving_it(self):
        self.external = Symbol(".L.str.1", 1, 1, 0, 5)
        self.obj.literal = lambda sym: b'A"B\n\0'
        self.image.literal_matches = lambda addr, data: False
        result = self.resolve(PC32, 0x5000, b"\x48\x8d\x05")
        self.assertEqual(result.status, "unresolved")
        self.assertIn(r'"A\"B\n"', result.unresolved[3])
        self.assertIn(r'"A\"B\n"', difference(result, self.rva, {}))
        self.obj.literal = lambda sym: b"\x01\0"
        self.assertNotIn('"', self.check().unresolved[3])
        self.obj.literal = lambda sym: b"x" * 512 + b"\0"
        self.assertNotIn('"', self.check().unresolved[3])

    def test_pool_reference_requires_literal_bytes(self):
        self.obj.literal = lambda s: b"x\0"
        self.image.literal_matches = lambda a, data: a == 0x5000 and data == b"x\0"
        self.assertEqual(self.resolve(PC32, 0x5000, b"\x48\x8d\x05").status, "relocated")
        self.obj.literal = lambda s: b"y\0"
        self.assertNotIn(self.check().status, ("exact", "relocated"))

    def test_address_and_linkage_both_required(self):
        self.assertEqual(identify(self.image, self.obj, self.rva, ""), (self.sym, self.candidate))
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva + 1, "method")
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva, "other")
        self.obj.functions["method"].append(self.candidate)
        with self.assertRaises(ValueError):
            identify(self.image, self.obj, self.rva, "method")

    def test_initialized_scalar_needs_exact_name_size_bytes_and_no_fixups(self):
        obj = Object.__new__(Object)
        section = Symbol("", 3, 1, 0, 0)
        obj.sections = [None, SimpleNamespace(name=".data.enabled", kind=1, size=1, offset=0)]
        obj.initialized = {"enabled": [Symbol("enabled", 1, 1, 0, 1)]}
        obj.data = b"\x01"
        obj.relocations = {}
        self.image.sections = [None, SimpleNamespace(name=".data", address=0x4000, size=2, offset=0)]
        target = Symbol("enabled", 1, 1, 0x4001, 1)
        self.image.initialized = {"enabled": [target]}
        self.image.data = b"\x00\x01"
        self.image.data_fixups = set()
        self.assertEqual(obj.data_target(self.image, section), target.value)
        for candidates in ([], [target, target], [target._replace(size=2)], [target._replace(value=0x4000)]):
            self.image.initialized["enabled"] = candidates
            self.assertIsNone(obj.data_target(self.image, section))
        self.image.initialized["enabled"] = [target]
        self.image.data_fixups.add(0x4000)
        self.assertIsNone(obj.data_target(self.image, section))
        self.image.data_fixups.clear()
        obj.relocations[1] = [Relocation(0, 1, target, 0)]
        self.assertIsNone(obj.data_target(self.image, section))

    def test_initialized_object_requires_matching_vptr_and_literal_fields(self):
        obj = Object.__new__(Object)
        section = Symbol("", 3, 1, 0, 0)
        obj.sections = [None, SimpleNamespace(name=".data.empty", kind=1, size=16, offset=0)]
        local = Symbol("empty", 1, 1, 0, 16)
        obj.initialized = {"empty": [local]}
        obj.data = bytes(8) + bytes.fromhex("ff ff ff ff 00 00 00 00")
        vtable = Symbol("_ZTV4Plot", 16, 0, 0, 0)
        rel = Relocation(0, 1, vtable, 16)
        obj.relocations = {1: [rel]}
        image = self.image
        image.sections = [None, SimpleNamespace(name=".data", address=0x4000, size=16, offset=0)]
        image.initialized = {"empty": [local._replace(value=0x4000)]}
        image.data = obj.data
        image.data_fixups = {0x4000}
        image.data_vptrs = {0x4000: (vtable.name, 16)}
        self.assertEqual(obj.data_target(image, section), 0x4000)
        for refs in ([], [rel, rel], [rel._replace(offset=8)], [rel._replace(kind=PC32)],
                     [rel._replace(addend=8)], [rel._replace(symbol=vtable._replace(name="_ZTV4City"))]):
            obj.relocations[1] = refs
            self.assertIsNone(obj.data_target(image, section))
        obj.relocations[1] = [rel]
        for fixups in (set(), {0x4000, 0x4008}, {0x3fff, 0x4000}):
            image.data_fixups = fixups
            self.assertIsNone(obj.data_target(image, section))
        image.data_fixups = {0x4000}
        image.data = bytes(16)
        self.assertIsNone(obj.data_target(image, section))
        image.data = obj.data
        image.data_vptrs.clear()
        self.assertIsNone(obj.data_target(image, section))

    def test_initialized_allocator_requires_the_entire_weak_vtable(self):
        obj = Object.__new__(Object)
        section = Symbol("", 3, 1, 0, 0)
        local = Symbol("allocator", 1, 1, 0, 8)
        table = Symbol("_ZTV4Heap", 33, 2, 0, 32)
        obj.initialized = {local.name: [local]}
        obj.vtables = {table.name: [table]}
        obj.data = bytes(40)
        obj.sections = [None, SimpleNamespace(name=".data.allocator", kind=1, size=8, offset=0),
                        SimpleNamespace(name=".data.rel.ro._ZTV4Heap", kind=1, size=32, offset=8)]
        refs = [Relocation(8, 1, Symbol("_ZTI4Heap", 33, 3, 0, 24), 0),
                Relocation(16, 1, Symbol("_ZN4Heap8AllocateEm", 34, 4, 0, 35), 0),
                Relocation(24, 1, Symbol("_ZN4Heap4FreeEPv", 34, 5, 0, 8), 0)]
        obj.relocations = {1: [Relocation(0, 1, table, 16)], 2: refs}
        image = self.image
        image.sections = [None, SimpleNamespace(name=".data", address=0x4000, size=8, offset=0),
                          SimpleNamespace(name=".data.rel.ro", address=0x5000, size=32, offset=8)]
        image.initialized = {local.name: [local._replace(value=0x4000)]}
        image.data = obj.data
        image.data_fixups = {0x4000}
        peer = table._replace(value=0x5000)
        image.vtables = {table.name: [peer]}
        image.weak_data_vptrs = {0x4000: peer}
        image.table_relocations = lambda _: refs
        self.assertEqual(obj.data_target(image, section), 0x4000)
        for changed in (refs[:-1], refs + [refs[0]], [refs[0]._replace(addend=8)] + refs[1:],
                        [refs[0], refs[2]._replace(offset=16), refs[1]._replace(offset=24)]):
            obj.relocations[2] = changed
            self.assertIsNone(obj.data_target(image, section))
        obj.relocations[2] = refs
        image.data = bytes(8) + b"\1" + bytes(31)
        self.assertIsNone(obj.data_target(image, section))
        image.data = obj.data
        image.weak_data_vptrs.clear()
        self.assertIsNone(obj.data_target(image, section))

    def test_dso_reference_requires_a_verified_handle(self):
        self.external = Symbol("__dso_handle", 16, 0, 0, 0)
        self.obj.literal = lambda sym: None
        self.image.dso_handle = None
        self.assertEqual(self.resolve(PC32, 0x4000).status, "unresolved")
        self.image.dso_handle = 0x4000
        self.assertEqual(self.check().status, "relocated")
        self.assertEqual(self.resolve(PC32, 0x4001).status, "different")
        self.assertEqual(self.resolve(PC32, 0x4000, addend=-3).status, "unresolved")

    def test_local_bss_section_needs_a_unique_matching_object(self):
        section = Symbol("", 3, 1, 0, 0)
        obj = Object.__new__(Object)
        obj.sections = [None, SimpleNamespace(name=".bss.state", kind=8, size=8)]
        obj.bss = {"state": [Symbol("state", 1, 1, 0, 8)]}
        self.image.sections = [None, SimpleNamespace(name=".bss")]
        target = Symbol("state", 1, 1, 0x4000, 8)
        self.image.bss = {"state": [target]}
        self.assertEqual(obj.bss_target(self.image, section), target.value)
        for candidates in ([], [target, target], [target._replace(size=4)]):
            self.image.bss["state"] = candidates
            self.assertIsNone(obj.bss_target(self.image, section))

    def test_static_pool_requires_a_unique_owner(self):
        section = Symbol("", 3, 1, 0, 0)
        obj = Object.__new__(Object)
        obj.sections = [None, SimpleNamespace(name=".bss.pool", kind=8, size=32)]
        obj.bss = {"pool": [Symbol("pool", 1, 1, 0, 32)]}
        a, b = (Symbol("pool", 1, 1, addr, 32) for addr in (0x3000, 0x3100))
        self.image.bss = {"pool": [a, b]}
        self.image.sections = [None, SimpleNamespace(name=".bss")]
        self.image.local_files = {a: "A.cpp", b: "B.cpp"}
        self.image.unit_file = {1: "A.cpp", 2: "B.cpp"}.get
        self.assertEqual(obj.bss_target(self.image, section, 2), b.value)
        self.assertIsNone(obj.bss_target(self.image, section, 3))
        self.image.local_files[b] = "A.cpp"
        self.assertIsNone(obj.bss_target(self.image, section, 1))

    def test_lambda_pointer_conversion_verifies_both_jump_and_body(self):
        thunk = Symbol("_ZZN4Game6CreateEvEN3$_08__invokeEi", 2, 3, 0, 5)
        target = thunk._replace(value=0x3100, size=2)
        body = Symbol("_ZZN4Game6CreateEvENK3$_0clEi", 2, 4, 0, 1)
        peer = body._replace(value=0x3110)
        self.obj.relocations = {3: [Relocation(1, PC32, body, -4)], 4: []}
        self.obj.code = lambda s: b"\xe9\0\0\0\0" if s == thunk else b"\xc3"
        self.image.functions = {body.name: [peer]}
        def resolve(jump=b"\xeb\x0e", code=b"\xc3"):
            self.image.code = lambda s: jump if s == target else code
            return invoke_target(self.image, self.obj, thunk, target, {}, 0)
        self.assertEqual(resolve()[1]["callback"]["address"], "0x3110")
        self.assertIsNone(resolve(b"\xeb\x0f"))
        self.assertIsNone(resolve(b"\x74\x0e"))
        self.assertIsNone(resolve(code=b"\x90"))
        self.obj.relocations[3][0] = Relocation(1, PC32, body._replace(name="other"), -4)
        self.assertIsNone(resolve())

    def test_lambda_template_thunk_requires_exact_local_destination(self):
        for spelling in ("Z4GamevE3$_0", "Z4GamevEUliE_", "Z4GamevEUlvE0_"):
            with self.subTest(spelling):
                self.check_template_thunk(spelling)
        # Without a lambda in its name, a thunk is not one of these.
        with self.assertRaises(AssertionError):
            self.check_template_thunk("i")

    def check_template_thunk(self, spelling):
        thunk = Symbol("_Z4wrapI" + spelling + "EvT_", 2, 3, 0, 5)
        target = thunk._replace(value=0x3100, size=2)
        body = Symbol("_Z4workI" + spelling + "EvT_", 2, 4, 0, 1)
        peer = body._replace(value=0x3110)
        self.obj.functions = {body.name: [body], thunk.name: [thunk]}
        self.obj.relocations = {3: [Relocation(1, PC32, body, -4)], 4: []}
        self.obj.code = lambda s: b"\xe9\0\0\0\0" if s == thunk else b"\xc3"
        self.image.functions = {body.name: [peer], thunk.name: [target]}

        def resolve(jump=b"\xeb\x0e", code=b"\xc3"):
            self.image.code = lambda s: jump if s == target else code
            return invoke_target(self.image, self.obj, thunk, target, {}, 0)

        self.assertIsNotNone(resolve())
        self.assertEqual(resolve()[1]["callback"]["address"], "0x3110")
        self.assertIsNone(resolve(b"\xeb\x0d"))
        self.assertIsNone(resolve(code=b"\x90"))
        self.obj.functions[body.name].append(body._replace(section=5))
        self.assertIsNone(resolve())
        self.obj.functions[body.name].pop()
        self.image.functions[thunk.name].append(target._replace(value=0x3300))
        self.assertIsNone(resolve())

    def test_nested_short_jump_needs_both_destinations_in_common_text(self):
        wrapper = Symbol("_Z4wrapIZ4GamevE3$_0EvT_", 2, 3, 0, 6)
        thunk = Symbol("_Z4nextIZ4GamevE3$_0EvT_", 2, 4, 0, 5)
        body = Symbol("_Z4workIZ4GamevE3$_0EvT_", 2, 5, 0, 1)
        self.obj.functions = {s.name: [s] for s in (wrapper, thunk, body)}
        self.obj.relocations = {3: [Relocation(2, PC32, thunk, -4)],
                                4: [Relocation(1, PC32, body, -4)], 5: []}
        self.obj.code = lambda s: {3: b"\x90\xe9" + bytes(4), 4: b"\xe9" + bytes(4), 5: b"\xc3"}[s.section]
        linked = {wrapper.name: b"\x90\xeb\x0d", thunk.name: b"\xeb\x0e", body.name: b"\xc3"}
        self.image.functions = {s.name: [s._replace(value=0x3100 + i * 16, size=len(linked[s.name]))]
                                for i, s in enumerate((wrapper, thunk, body))}
        self.image.vtables = {}
        self.image.code = lambda s: linked[s.name]
        common = self.obj.common_text = SimpleNamespace(
            functions={n: [v[0]._replace(section=3, value=v[0].value - 0x3000)]
                       for n, v in self.image.functions.items()},
            sections={3: SimpleNamespace(name=".text")}, relocations={3: []}, code=self.image.code)

        def resolve():
            call = Relocation(1, PC32, wrapper, -4)
            return local_target(self.image, self.obj, call, {}, 0, self.rva)

        address, proof = resolve()
        self.assertEqual(address, 0x3100)
        child = proof["references"][2]
        self.assertTrue(child["common_text"])
        self.assertEqual(child["references"][1]["address"], "0x3120")
        common.functions[body.name][0] = body._replace(section=3, value=0x121)
        self.assertIsNone(resolve())

    def test_shared_section_callee_requires_exact_bytes_and_destinations(self):
        for local_type in ("3$_0", "4Pair"):
            with self.subTest(local_type=local_type):
                self.check_shared_section_callee(local_type)

    def check_shared_section_callee(self, local_type):
        helper = Symbol(f"_Z4workIZ4GamevE{local_type}EvT_", 2, 3, 0, 11)
        target = helper._replace(name=helper.name.replace("$_0", "$_4"), value=0x3100, size=8)
        body = Symbol(f"_Z4nextIZ4GamevE{local_type}EvT_", 2, 4, 0, 1)
        peer = body._replace(name=body.name.replace("$_0", "$_4"), value=0x3110)
        local = helper._replace(value=0x100, size=8)
        dest = body._replace(section=3, value=0x110)
        original = b"\xe8\x0b\0\0\0\xeb\x09\xc3"
        self.obj.functions = {body.name: [body], helper.name: [helper]}
        self.obj.relocations = {3: [Relocation(i, PC32, body, -4) for i in (1, 6)], 4: []}
        self.obj.code = lambda sym: b"\xe8\0\0\0\0\xe9\0\0\0\0\xc3" if sym == helper else b"\xc3"
        self.image.functions = {peer.name: [peer], target.name: [target]}
        self.image.vtables = {}
        self.image.code = lambda sym: original if sym == target else b"\xc3"
        rel = Relocation(1, PC32, helper, -4)

        def resolve():
            return local_target(self.image, self.obj, rel, {}, 0, 0x2000)

        self.obj.common_text = None
        self.assertIsNone(resolve())
        common = self.obj.common_text = SimpleNamespace(
            functions={local.name: [local], dest.name: [dest]}, relocations={3: []},
            sections={3: SimpleNamespace(name=".text")}, code=lambda sym: original,
            literal=lambda sym: None)
        address, proof = resolve()
        self.assertEqual(address, 0x3100)
        self.assertTrue(proof["common_text"])
        self.assertEqual(set(proof["references"]), {1, 6})
        common.code = lambda sym: original[:-1] + b"\x90"
        self.assertIsNone(resolve())
        common.code = lambda sym: original
        common.functions[dest.name] = [dest._replace(value=0x111)]
        self.assertIsNone(resolve())
        common.functions[dest.name] = [dest]
        common.relocations[3] = [Relocation(0x101, PC32, body, -4)]
        self.assertIsNone(resolve())
        common.relocations[3] = []
        self.image.code = lambda sym: original if sym == target else b"\x90"
        self.assertIsNone(resolve())

        # _Pop_heap_0 calls through a PLT entry, then jumps to _Pop_heap.
        self.image.code = lambda sym: original if sym == target else b"\xc3"
        self.image.plt = {"target": 0x3110}
        common.code = lambda sym: b"\xe8\0\0\0\0" + original[5:]
        call = Relocation(0x101, PLT32, self.external, -4)
        common.relocations[3] = [call]
        self.assertIsNone(resolve())  # Split build calls a local function.
        self.obj.relocations[3][0] = call._replace(offset=1)
        self.assertEqual(resolve()[1]["references"][1]["symbol"], "target")
        self.image.plt["target"] += 1
        self.assertIsNone(resolve())
        self.image.plt["target"] -= 1
        common.relocations[3] = [call._replace(addend=-3)]
        self.assertIsNone(resolve())
        common.relocations[3] = [call]
        self.obj.relocations[3].pop(0)
        self.assertIsNone(resolve())

        # ListBase's constructor (0x2d66b90) names its allocator first.
        text = Symbol(".L.str", 0, 5, 0, 0)
        load = Relocation(0x101, PC32, text, -4)
        named = b"\xbf\x40\0\0\0" + original[5:]
        self.image.code = lambda sym: named if sym == target else b"\xc3"
        common.code = lambda sym: b"\xbf\0\0\0\0" + original[5:]
        self.obj.code = lambda sym: b"\xbf\0\0\0\0\xe9\0\0\0\0\xc3" if sym == helper else b"\xc3"
        self.obj.relocations[3].insert(0, load._replace(offset=1))
        common.relocations[3] = [load]
        self.obj.literal = common.literal = lambda sym: b"EASTL\0" if sym == text else None
        self.image.literal_matches = lambda address, value: (address, value) == (0x3145, b"EASTL\0")
        self.assertEqual(resolve()[1]["references"][1]["kind"], "literal")
        self.obj.literal = lambda sym: b"other\0" if sym == text else None
        self.assertIsNone(resolve())
        self.obj.literal = common.literal
        self.image.literal_matches = lambda address, value: False
        self.assertIsNone(resolve())

    def test_short_jump_requires_matching_unsplit_caller_and_proven_local_callee(self):
        target = Symbol("helper", 2, 1, self.rva + 16, 1)
        split = target._replace(section=3, value=0)
        self.image.functions["helper"] = [target]
        self.obj.functions["helper"] = [split]
        self.obj.relocations = {2: [Relocation(0x15, PC32, split, -4)], 3: []}
        self.candidate = self.candidate._replace(size=9)
        self.original = b"\x48\x83\xc7\x18\xeb\x0a"
        self.code = self.original[:4] + b"\xe9" + bytes(4)
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        caller = self.candidate._replace(size=6)
        local = split._replace(section=2, value=caller.value + 16)
        common = SimpleNamespace(functions={"method": [caller], "helper": [local]},
                                 sections={2: SimpleNamespace(name=".text")}, relocations={2: []},
                                 code=lambda s: self.original if s == caller else b"\xc3")

        def resolve():
            return verify_short_tail(self.image, common, self.sym, self.check(), {})

        self.assertEqual(resolve().status, "exact")
        common.functions["helper"] = [local._replace(value=local.value + 1)]
        self.assertIsNone(resolve())
        common.functions["helper"] = [local]
        common.code = lambda s: self.original if s == caller else b"\x90"
        self.assertIsNone(resolve())
        common.code = lambda s: self.original[:-1] + b"\x09" if s == caller else b"\xc3"
        self.assertIsNone(resolve())
        common.code = lambda s: self.original if s == caller else b"\xc3"
        self.image.functions["helper"] = [target._replace(value=target.value + 1)]
        self.assertIsNone(resolve())
        self.image.functions["helper"] = [target]
        self.obj.code = lambda s: self.code if s == self.candidate else b"\x90"
        self.assertIsNone(resolve())

    def test_short_jump_before_return_requires_both_local_targets_and_crossing_branches(self):
        # je return, call lookup, je return, jmp remove, ret
        self.obj.literal = lambda sym: None
        self.original = b"\x74\x09\xe8" + struct.pack("<i", 32 - 7) + b"\x74\x02\xeb\x05\xc3"
        self.code = b"\x74\x0c\xe8" + bytes(4) + b"\x74\x05\xe9" + bytes(4) + b"\xc3"
        self.sym = self.sym._replace(size=len(self.original))
        self.candidate = self.candidate._replace(size=len(self.code))
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        caller = self.candidate._replace(size=self.sym.size)
        common = SimpleNamespace(functions={"method": [caller]}, sections={2: SimpleNamespace(name=".text")},
                                 relocations={2: []}, code=lambda s: self.original if s == caller else b"\xc3")
        for name, section, offset, delta in (("lookup", 3, 3, 32), ("remove", 4, 10, 16)):
            split = Symbol(name, 2, section, 0, 1)
            self.obj.functions[name] = [split]
            self.obj.relocations[section] = []
            self.obj.relocations[2].append(Relocation(self.candidate.value + offset, PC32, split, -4))
            self.image.functions[name] = [Symbol(name, 2, 1, self.rva + delta, 1)]
            common.functions[name] = [Symbol(name, 2, 2, caller.value + delta, 1)]

        def resolve():
            return verify_short_tail(self.image, common, self.sym, self.check(), {})

        self.assertEqual(set(resolve().evidence), {3, 10})
        code = self.code
        for pos in (1, 8, 14):
            self.code = code[:pos] + bytes([code[pos] ^ 1]) + code[pos + 1:]
            self.assertIsNone(resolve())
        self.code = code
        for name in ("lookup", "remove"):
            target, = common.functions[name]
            common.functions[name] = [target._replace(value=target.value + 1)]
            self.assertIsNone(resolve())
            common.functions[name] = [target]
        common.code = lambda s: b"\x90" if s.name == "lookup" else self.original if s == caller else b"\xc3"
        self.assertIsNone(resolve())

    def test_short_jump_after_plt_call_verifies_both_relocations(self):
        helper = Symbol("helper", 2, 1, self.rva + 16, 1)
        split = helper._replace(section=3, value=0)
        self.image.functions["helper"] = [helper]
        call = Relocation(0x11, PLT32, self.external, -4)
        self.obj.relocations = {2: [call, Relocation(0x16, PC32, split, -4)], 3: []}
        self.obj.functions["helper"] = [split]
        self.sym = self.sym._replace(size=7)
        self.candidate = self.candidate._replace(size=10)
        self.original = b"\xe8" + struct.pack("<i", 0x1000 - self.rva - 5) + b"\xeb\x09"
        self.code = b"\xe8" + bytes(4) + b"\xe9" + bytes(4)
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        caller = self.candidate._replace(size=7)
        local = split._replace(section=2, value=caller.value + 16)
        common = SimpleNamespace(functions={"method": [caller], "helper": [local]},
                                 sections={2: SimpleNamespace(name=".text")}, relocations={2: [call]},
                                 code=lambda s: self.code[:5] + b"\xeb\x09" if s == caller else b"\xc3")

        def resolve():
            return verify_short_tail(self.image, common, self.sym, self.check(), {})

        self.assertEqual(resolve().status, "relocated")
        name = "_ZL5allocv"
        del self.obj.functions["method"], self.image.functions["method"], common.functions["method"]
        self.candidate = self.candidate._replace(name=name, info=2)
        self.sym = self.sym._replace(name=name, info=2)
        self.image.functions[name] = [self.sym]
        self.obj.functions[name] = [self.candidate]
        caller = caller._replace(name=name, info=2)
        common.functions[name] = [caller]
        jump = Relocation(1, PC32, self.candidate, -4)
        self.assertIsNone(local_target(self.image, self.obj, jump, {}, 0, 0x3000))
        self.assertTrue(self.obj.needs_common_text)
        self.obj.common_text = common
        addr, proof = local_target(self.image, self.obj, jump, {}, 0, 0x3000)
        rows = [dict(rva="0x3000", status="different", evidence={1: proof})]
        copies = {"a.cpp": self.obj}

        def score():
            return coverage({hex(addr): "direct"}, rows, self.image, copies, {})["counts"]

        self.assertEqual(score(), {"relocated": 1})
        other = SimpleNamespace(**vars(self.obj))
        other.common_text = None
        copies["b.cpp"] = other
        self.assertEqual(score(), {"mixed": 1})
        common.relocations[2] = [call._replace(addend=-8)]
        self.assertEqual(score(), {"different": 1})
        self.assertIsNone(resolve())
        common.relocations[2] = [call]
        self.obj.relocations[2][0] = call._replace(addend=-8)
        self.assertIsNone(resolve())

    def test_local_algorithm_requires_independent_predicate_and_unique_complete_body(self):
        # A different name is allowed only for a local helper using the
        # enclosing function's verified predicate, as at 0x2165720.
        self.sym = self.sym._replace(name="_Z4testv")
        self.candidate = self.candidate._replace(name=self.sym.name)
        helper = Symbol("_ZN4game5mergeIZ4testvE3$_1EEvT_", 2, 3, 0, 6)
        peer = Symbol("_ZN3lib4diffIZ4testvE3$_7EEvT_", 2, 3, 0x3000, 6)
        pred = Symbol("_ZZ4testvENK3$_1clEii", 2, 4, 0, 1)
        original = pred._replace(name="_ZZ4testvENK3$_7clEii", value=0x4000)
        self.image.functions = {s.name: [s] for s in (self.sym, peer, original)}
        self.image.vtables = {}
        self.image.local_files = {peer: "test.cpp", original: "test.cpp"}
        self.image.unit_file = lambda addr: "test.cpp"
        self.obj.functions = {s.name: [s] for s in (self.candidate, helper, pred)}
        self.obj.relocations = {2: [Relocation(0x11, PC32, helper, -4)],
                                3: [Relocation(1, PC32, pred, -4)], 4: []}
        self.obj.literal = lambda sym: None
        self.obj.code = lambda s: b"\xc3" if s == pred else b"\xe8" + bytes(4) + b"\xc3"

        def call(start, dest):
            return b"\xe8" + struct.pack("<i", dest - start - 5) + b"\xc3"

        code = {self.sym: call(self.rva, peer.value), peer: call(peer.value, original.value),
                original: b"\xc3"}
        self.image.code = code.__getitem__
        result = self.check()
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["peer"], peer.name)
        self.assertEqual(result.evidence[1]["references"][1]["peer"], original.name)
        code[self.sym] = call(self.rva, peer.value + 1)
        self.assertEqual(self.check().status, "different")
        code[self.sym] = call(self.rva, peer.value)
        code[original] = b"\x90"
        self.assertEqual(self.check().status, "unresolved")
        code[original] = b"\xc3"
        code[peer] = call(peer.value, original.value + 1)
        self.assertEqual(self.check().status, "unresolved")
        code[peer] = call(peer.value, original.value)
        self.image.local_files[peer] = "other.cpp"
        self.assertEqual(self.check().status, "unresolved")
        self.image.local_files[peer] = "test.cpp"
        other = peer._replace(name=peer.name.replace("4diff", "4more"), value=0x5000)
        self.image.functions[other.name] = [other]
        self.image.local_files[other] = "test.cpp"
        code[other] = call(other.value, original.value)
        self.assertEqual(self.check().status, "unresolved")
        # A reference to a different ordinal cannot rescue either candidate.
        code[other] = call(other.value, original.value + 1)
        self.assertEqual(self.check().status, "relocated")
        self.obj.relocations[3] = []
        code[peer] = self.obj.code(helper)
        self.assertEqual(self.check().status, "unresolved")

    def test_short_tail_comparator_siblings_require_unique_nested_destination(self):
        # The call site has no role in deciding which sibling owns the
        # short jump. Both jumps have the same bytes but only the second
        # leads to the verified helper at its original relative offset.
        local = Symbol("_Z4sort3$_0", 2, 3, 0, 5)
        helper = Symbol("helper", 2, 4, 0, 1)
        first = local._replace(name="_Z4sort3$_2", size=2, value=0x3000)
        second = first._replace(name="_Z4sort3$_3", value=0x4000)
        dest = helper._replace(value=0x4010)
        self.image.vtables = {}
        self.image.functions = {s.name: [s] for s in (first, second, dest)}
        self.image.code = lambda s: b"\xc3" if s.name == "helper" else b"\xeb\x0e"
        self.obj.functions = {s.name: [s] for s in (local, helper)}
        self.obj.relocations = {3: [Relocation(1, PC32, helper, -4)], 4: []}
        self.obj.code = lambda s: b"\xc3" if s == helper else b"\xe9" + bytes(4)
        call = Relocation(1, PC32, local, -4)

        def resolve():
            return local_target(self.image, self.obj, call, {}, 0, self.rva)

        self.assertIsNone(resolve())
        self.assertTrue(self.obj.needs_common_text)
        self.obj.common_text = SimpleNamespace(
            functions={local.name: [local._replace(size=2)],
                       helper.name: [helper._replace(section=3, value=16)]},
            code=self.image.code, sections={3: SimpleNamespace(name=".text")}, relocations={3: []})
        target, proof = resolve()
        self.assertEqual(target, second.value)
        self.assertEqual(proof["references"][1]["address"], hex(dest.value))
        self.image.functions["helper"] = [dest._replace(value=0x4011)]
        self.assertIsNone(resolve())
        self.image.functions["helper"] = [dest]
        self.obj.code = lambda s: b"\x90" if s == helper else b"\xe9" + bytes(4)
        self.assertIsNone(resolve())

    def test_common_text_requires_every_local_body_at_its_original_relative_offset(self):
        original = Symbol("local", 2, 1, self.rva + 16, 1)
        local = Symbol("local", 2, 2, self.candidate.value + 16, 1)
        self.obj.sections = [None, None, SimpleNamespace(name=".text")]
        self.image.functions["local"] = [original]
        self.obj.functions["local"] = [local]
        self.image.code = lambda sym: b"\xc3" if sym == original else self.original
        self.obj.code = lambda sym: b"\xc3" if sym.info == 2 else self.code
        self.assertEqual(set(verified_text(self.image, self.obj, {})), {original, self.sym})
        self.obj.functions["local"] = [local._replace(value=local.value + 1)]
        self.assertEqual(verified_text(self.image, self.obj, {}), {})
        self.obj.functions["local"] = [local]
        self.obj.code = lambda sym: b"\x90" if sym.info == 2 else self.code
        self.assertEqual(verified_text(self.image, self.obj, {}), {})

    def test_wrong_file_type(self):
        with self.assertRaises(ValueError):
            Elf(b"not an object", 1)

    def test_lua_wrapper_context_uses_the_owning_singleton_once(self):
        with TemporaryDirectory() as root:
            cache = Path(root) / "src/GameCore/Cache/Lua"
            cache.mkdir(parents=True)
            (cache / "IGame.cpp").write_text("Instance* IGame::GetInstance(lua_State *, int) { return game; }")
            (cache / "IUnit.cpp").write_text("Unit* IUnit::GetInstance(lua_State* L, int i) { return unit(L, i); }")
            text = ("MethodWrapper<GameCore::Cache::Lua::IGame, Game>::BasicLuaMethod<int>\n"
                    "MethodWrapper<GameCore::Cache::Lua::IGame, Game>::BasicLuaMethod<bool>\n"
                    "MethodWrapper<GameCore::Cache::Lua::IUnit, Unit>::BasicLuaMethod<int>\n"
                    "MethodWrapper<GameCore::Lua::IGame, Game>::BasicLuaMethod<int>\n")
            self.assertEqual(lua_context(Path(root), text), '#include "GameCore/Cache/Lua/IGame.cpp"\n' + text)

    def test_factory_context_only_includes_existing_product_sources(self):
        with TemporaryDirectory() as root:
            source = Path(root) / "src/GameEffects/Effects/Example.cpp"
            source.parent.mkdir(parents=True)
            source.touch()
            text = ('#include "GameEffects/Effects/Example.hpp"\n'
                    '#include "GameEffects/Effects/Other.hpp"\n'
                    '#include "GameEffects/Factories/EffectFactory.inl"\n')
            self.assertEqual(factory_context(Path(root), text),
                             '#include "GameEffects/Effects/Example.cpp"\n' + text)

            source.with_name("BaseEffect.cpp").touch()
            self.assertEqual(factory_context(Path(root), text),
                             '#include "GameEffects/Effects/BaseEffect.cpp"\n'
                             '#include "GameEffects/Effects/Example.cpp"\n' + text)

    def test_all_builds_common_sections_together_at_first_local_dependency(self):
        args = SimpleNamespace(all=True, object=None, calibrate=False)
        rows = [dict(rva=hex(a), linkage="method") for a in (1, 2, 3)]
        groups = {"a": rows, "b": rows, "c": rows}
        compiled = {src: SimpleNamespace() for src in groups}
        seen = []

        def check(image, original, obj, candidate, aliases):
            seen.append((obj, candidate))
            obj.needs_common_text = candidate == 2 and obj is not compiled["c"]
            return SimpleNamespace(candidate=b"x", original=b"x", status="exact")

        with patch("match.build", return_value={"batch": True}) as build, \
             patch("match.identify", side_effect=lambda image, obj, rva, linkage: (rva, rva)), \
             patch("match.compare", side_effect=check):
            ready, paths = plan_comparisons(args, groups, compiled, self.image, {}, "O1")
        build.assert_called_once_with(args, ["a", "b"], ["O1"], common_text=True)
        self.assertEqual(paths, {"batch": True})
        self.assertEqual(set(ready), {("a", 1), ("b", 1), ("c", 1), ("c", 2), ("c", 3)})
        self.assertEqual([addr for _, addr in seen], [1, 2, 1, 2, 1, 2, 3])

    def test_catalog_counts_unique_addresses_and_preserves_registered_failures(self):
        registered = [dict(rva="0x2000", status="different"), dict(rva="0x3000", status="exact")]
        result = coverage({"0x2000": "direct", "0x4000": "unmapped"}, registered,
                          self.image, {"other.cpp": self.obj}, {})
        self.assertEqual(result["total"], 2)
        self.assertEqual(result["matches"], 0)
        self.assertEqual(result["registered_outside"], 1)
        self.assertEqual(result["counts"], {"different": 1, "missing": 1})

    def test_catalog_scores_only_game_functions(self):
        scopes = {"0x2000": "in", "0x3000": "library", "0x4000": "out",
                  "0x5000": "unknown", "0x6000": "in", "0x7000": "library"}
        details = {a: dict(scope=label) for a, label in scopes.items()}
        registered = [dict(rva="0x3000", status="exact"), dict(rva="0x2000", status="relocated")]
        with patch("match_catalog.scan", return_value={}) as scan:
            report = coverage(dict.fromkeys(scopes, "unmapped"), registered,
                              self.image, {}, {}, details=details)
        self.assertEqual(scan.call_args.args[3], {"0x6000"})
        self.assertEqual(report["total"], 6)
        self.assertEqual(report["eligible"], 2)
        self.assertEqual(report["matches"], 1)
        self.assertEqual(report["counts"], {"relocated": 1, "missing": 1})
        self.assertEqual(report["scope"], {"in": 2, "library": 2, "out": 1, "unknown": 1})
        self.assertEqual([row["status"] for row in report["results"]],
                         ["relocated", "excluded", "excluded", "unclassified", "missing", "excluded"])

    def test_catalog_requires_each_weak_copy_to_match(self):
        self.obj.functions["method"] = [self.candidate._replace(info=34)]
        objects = {"one.cpp": self.obj, "two.cpp": self.obj}
        addresses = {"0x2000": "template"}
        result = coverage(addresses, [], self.image, objects, {})
        self.assertEqual(result["matches"], 1)
        self.assertEqual(len(result["copies"]["0x2000"]), 2)
        objects["two.cpp"] = SimpleNamespace(functions=self.obj.functions, relocations={2: []},
                                             code=lambda _: b"\xc3")
        result = coverage(addresses, [], self.image, objects, {})
        self.assertEqual(result["counts"], {"mixed": 1})
        self.assertEqual(result["matches"], 0)

    def test_catalog_excludes_local_names_and_ambiguous_definitions(self):
        self.obj.functions["method"] = [self.candidate._replace(info=2)]
        result = coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})
        self.assertEqual(result["counts"], {"missing": 1})
        self.obj.functions["method"] = [self.candidate, self.candidate._replace(section=3)]
        result = coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})
        self.assertEqual(result["counts"], {"ambiguous": 1})

    def test_catalog_requires_a_verified_reference_and_unique_static_helper(self):
        name = "_ZL6helperv"
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
        peer = self.sym._replace(name=name, info=2)
        self.image.functions = {name: [peer]}
        objects = {"a.cpp": self.obj}
        addresses = {"0x2000": "direct"}
        proof = dict(symbol=name, kind="function", address="0x2000", references={})
        rows = [dict(rva="0x3000", status="different", evidence={3: proof})]

        def score():
            return coverage(addresses, rows, self.image, objects, {})["counts"]

        self.assertEqual(score(), {"exact": 1})
        self.image.functions[name].append(peer._replace(value=0x4000))
        self.assertEqual(score(), {"missing": 1})
        self.image.functions[name].pop()
        proof["address"] = "0x4000"
        self.assertEqual(score(), {"missing": 1})
        proof["address"] = "0x2000"
        objects["b.cpp"] = SimpleNamespace(functions=self.obj.functions, relocations={2: []},
                                            code=lambda _: b"\xc3")
        self.assertEqual(score(), {"mixed": 1})

    def test_catalog_tracks_local_helpers_called_only_by_implicit_members(self):
        body = Symbol("_ZL6helperv", 2, 3, 0, 1)
        target = body._replace(value=0x3000)
        self.image.functions[body.name] = [target]
        self.obj.functions = {body.name: [body], "method": [self.candidate._replace(info=34)]}
        self.obj.relocations = {2: [Relocation(0x11, PC32, body, -4)], 3: []}
        self.obj.literal = lambda s: None
        self.obj.code = lambda s: b"\xc3" if s == body else b"\xe8\0\0\0\0\xc3"
        self.image.code = lambda s: b"\xc3" if s == target else b"\xe8\xfb\x0f\0\0\xc3"
        objects = {"one.cpp": self.obj}
        addresses = {"0x2000": "unmapped", "0x3000": "unmapped"}

        def score():
            return coverage(addresses, [], self.image, objects, {})["counts"]

        self.assertEqual(score(), {"relocated": 1, "exact": 1})
        objects["two.cpp"] = SimpleNamespace(functions={body.name: [body]},
                                            relocations={3: []}, code=lambda s: b"\x90")
        self.assertEqual(score(), {"relocated": 1, "mixed": 1})
        objects["two.cpp"].functions = {"method": self.obj.functions["method"]}
        objects["two.cpp"].relocations = {2: []}
        self.assertEqual(score(), {"mixed": 1, "missing": 1})

    def test_same_named_static_helpers_need_bijective_unit_proofs_and_matching_bodies(self):
        name = "_ZL6helperv"
        first = self.sym._replace(name=name, info=2)
        second = first._replace(value=0x4000)
        self.image.functions = {name: [first, second]}
        self.image.local_files = {first: "A.cpp", second: "B.cpp"}
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
        sources = {Path("a.cpp"): self.obj, Path("b.cpp"): self.obj}
        addresses = {"0x2000": "direct", "0x4000": "direct"}

        def call(src, addr, unit):
            proof = dict(symbol=name, kind="function", address=addr, unit=unit, references={})
            return dict(source=src, rva="0x5000", status="relocated", evidence={1: proof})

        a = call("a.cpp", "0x2000", "A.cpp")
        b = call("b.cpp", "0x4000", "B.cpp")

        def matches(rows):
            return coverage(addresses, rows, self.image, sources, {})["matches"]

        self.assertEqual(matches([a, b]), 2)
        third = first._replace(value=0x6000)
        self.image.functions[name].append(third)
        self.image.local_files[third] = "Outside.cpp"
        self.assertEqual(matches([a, b]), 2)
        addresses["0x6000"] = "direct"
        self.assertEqual(matches([a, b]), 0)
        del addresses["0x6000"]
        self.assertEqual(matches([a]), 0)
        self.assertEqual(matches([a, dict(b, status="different")]), 0)
        self.assertEqual(matches([a, call("b.cpp", "0x2000", "B.cpp")]), 0)
        self.assertEqual(matches([a, b, call("b.cpp", "0x2000", "A.cpp")]), 0)
        sources[Path("other.cpp")] = self.obj
        self.assertEqual(matches([a, b]), 0)
        del sources[Path("other.cpp")]
        sources[Path("b.cpp")] = SimpleNamespace(functions=self.obj.functions, relocations={2: []},
                                                 code=lambda _: b"\xc3")
        self.assertEqual(matches([a, b]), 0)

    def test_inlined_static_helper_needs_independent_compilation_unit_evidence(self):
        name = "_ZL6helperv"
        first = self.sym._replace(name=name, info=2)
        second = first._replace(value=0x4000)
        self.image.functions = {name: [first, second]}
        self.image.local_files = {first: "A.cpp", second: "B.cpp"}
        units = {0x2000: "A.cpp", 0x4000: "B.cpp", 0x5000: "A.cpp", 0x6000: "A.cpp"}
        self.image.unit_file = units.get
        local = self.candidate._replace(name=name, info=2)
        self.obj.functions = {name: [local]}
        objects = {Path("one.cpp"): self.obj}
        rows = []
        for addr, method in [(0x5000, "foo"), (0x6000, "bar")]:
            self.image.functions[method] = [self.sym._replace(name=method, value=addr)]
            self.obj.functions[method] = [self.candidate._replace(name=method)]
            rows.append(dict(source="one.cpp", rva=hex(addr), linkage=method, status="exact"))

        def score():
            return coverage({"0x2000": "direct", "0x4000": "direct"},
                            rows, self.image, objects, {})

        result = score()
        self.assertEqual(result["counts"], {"exact": 1, "missing": 1})
        self.assertEqual(result["copies"]["0x2000"][0]["unit_anchors"], ["0x5000", "0x6000"])
        proof = dict(kind="function", symbol=name, unit="B.cpp", address="0x4000", references={})
        rows[0].update(status="relocated", evidence={1: proof})
        self.assertEqual(score()["matches"], 0)
        rows[0].update(status="exact", evidence={})
        units[0x2000] = "B.cpp"
        self.assertEqual(score()["matches"], 0)
        units[0x2000] = "A.cpp"
        units[0x6000] = "B.cpp"
        self.assertEqual(score()["matches"], 0)
        units[0x6000] = "A.cpp"
        rows[0]["status"] = "different"
        self.assertEqual(score()["matches"], 0)
        rows[0]["status"] = "exact"
        self.obj.functions["foo"] = [self.candidate._replace(name="foo", info=34)]
        self.assertEqual(score()["matches"], 0)
        self.obj.functions["foo"] = [self.candidate._replace(name="foo")]
        objects[Path("extra.cpp")] = self.obj
        self.assertEqual(score()["matches"], 0)
        del objects[Path("extra.cpp")]
        self.code = b"\xb8\x02\x00\x00\x00\xc3"
        self.assertEqual(score()["matches"], 0)

    def test_catalog_proves_callback_only_template_and_checks_all_short_jump_copies(self):
        name = "_ZZN4Game4InitEvENK3$_1clEi"
        helper = "_Z15ExecuteGameCoreIZN4Game4InitEvE3$_1EvT_"
        body = Symbol(helper, 2, 3, 0, 6)
        thunk = Symbol("_ZL5thunkv", 2, 4, 0, 5)
        leaf = Symbol("_ZL4leafv", 2, 5, 0, 1)
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)],
                              helper: [body], thunk.name: [thunk], leaf.name: [leaf]}
        self.obj.relocations = {2: [Relocation(0x11, PC32, body, -4)],
                                3: [Relocation(1, PC32, thunk, -4)],
                                4: [Relocation(1, PC32, leaf, -4)], 5: []}
        split = {2: b"\xe8" + bytes(4) + b"\xc3", 3: b"\xe8" + bytes(4) + b"\xc3",
                 4: b"\xe9" + bytes(4), 5: b"\xc3"}
        self.obj.code = lambda s: split[s.section]
        self.obj.literal = lambda s: None
        self.image.vtables = {}
        self.image.functions = {name: [self.sym._replace(name=name, info=2)],
                                helper: [body._replace(value=0x3000)],
                                thunk.name: [thunk._replace(value=0x4000, size=2)],
                                leaf.name: [leaf._replace(value=0x4010)]}
        self.image.code = lambda s: {name: b"\xe8\xfb\x0f\0\0\xc3", helper: b"\xe8\xfb\x0f\0\0\xc3",
                                     thunk.name: b"\xeb\x0e", leaf.name: b"\xc3"}[s.name]
        common = SimpleNamespace(functions={thunk.name: [thunk._replace(size=2)],
                                            leaf.name: [leaf._replace(section=4, value=16)]},
                                 sections={4: SimpleNamespace(name=".text")}, relocations={4: []},
                                 code=self.image.code)
        sources = {"a.cpp": self.obj}
        requested = []

        def load(path):
            requested.append(path)
            return common

        def score(loader=None):
            return coverage({"0x2000": "direct", "0x3000": "template"}, [], self.image,
                            sources, {}, loader)["counts"]

        self.assertEqual(score(), {"unresolved": 1, "missing": 1})
        self.assertEqual(score(load), {"relocated": 2})
        self.assertEqual(requested, ["a.cpp"])
        sources["b.cpp"] = SimpleNamespace(functions={helper: [body]}, relocations={3: []},
                                            code=lambda _: bytes(6))
        self.assertEqual(score(), {"relocated": 1, "mixed": 1})
        sources["b.cpp"].functions = {name: self.obj.functions[name]}
        sources["b.cpp"].relocations = {2: []}
        self.assertEqual(score(), {"mixed": 1, "missing": 1})
        del sources["b.cpp"]
        common.functions[leaf.name][0] = leaf._replace(section=4, value=17)
        self.assertEqual(score(), {"unresolved": 1, "missing": 1})

    def test_catalog_rechecks_empty_vtable_slot_at_its_own_address(self):
        name = "_ZNSt3__110__function6__funcIZ1fvE3$_4NS_9allocatorIS2_EEFvvEEclEv"
        peer = name.replace("3$_4", "3$_1")
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2, size=1)]}
        self.image.functions = {peer: [self.sym._replace(name=peer, info=2, size=1)]}
        self.code = self.original = b"\xc3"
        callback = dict(symbol=name, peer=peer, address="0x2000", empty=True, references={})
        proof = dict(kind="vtable", call="0x2000", callback=callback)
        rows = [dict(rva="0x3000", status="relocated", evidence={1: proof})]

        def score():
            return coverage({"0x2000": "direct"}, rows, self.image, {"a.cpp": self.obj}, {})["counts"]

        self.assertEqual(score(), {"exact": 1})
        self.code = b"\x90"
        self.assertEqual(score(), {"different": 1})
        self.code = self.original
        proof["call"] = "0x4000"
        self.assertEqual(score(), {"missing": 1})
        proof["call"] = "0x2000"
        del callback["empty"]
        self.assertEqual(score(), {"missing": 1})

    def test_catalog_rechecks_referenced_lambda_template_copies(self):
        name = "_Z15ExecuteGameCoreIZN4Game4InitEvE3$_0EvT_"
        peer = name.replace("3$_0", "4$_23")
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
        self.image.functions = {peer: [self.sym._replace(name=peer, info=2)]}
        objects = {"a.cpp": self.obj}
        proof = dict(symbol=name, peer=peer, kind="function", address="0x2000", references={})
        rows = [dict(rva="0x3000", status="relocated", evidence={3: proof})]

        def score(registered):
            return coverage({"0x2000": "template"}, registered, self.image, objects, {})["counts"]

        self.assertEqual(score([]), {"missing": 1})
        self.assertEqual(score(rows), {"exact": 1})
        proof["address"] = "0x4000"
        self.assertEqual(score(rows), {"missing": 1})
        proof["address"] = "0x2000"
        objects["b.cpp"] = SimpleNamespace(functions=self.obj.functions, relocations={2: []},
                                            code=lambda _: b"\xc3")
        self.assertEqual(score(rows), {"mixed": 1})
        sibling = peer.replace("4$_23", "4$_24")
        self.image.functions[sibling] = [self.sym._replace(name=sibling, info=2, value=0x4000)]
        self.assertEqual(score(rows), {"ambiguous": 1})

    def test_catalog_verifies_all_lambda_arguments_of_a_local_template(self):
        name = "_Z4InitIZ1fvE3$_8Z1fvE3$_9Z1fvE4$_10Z1fvE4$_11EvT_T0_T1_T2_"
        local = self.candidate._replace(name=name, info=2)
        self.image.functions = {name: [self.sym._replace(name=name, info=2)]}
        self.obj.functions = {name: [local]}
        proof = dict(symbol=name, kind="function", address="0x2000", references={})
        rows = [dict(rva="0x3000", status="relocated", evidence={2: proof})]

        def score(registered):
            return coverage({"0x2000": "direct"}, registered, self.image,
                            {"a.cpp": self.obj}, {})["counts"]

        self.assertEqual(score([]), {"missing": 1})
        self.assertEqual(score(rows), {"exact": 1})
        self.code = b"\xc3"
        self.assertEqual(score(rows), {"different": 1})
        self.code = self.original
        shifted = "_Z4InitIZ1fvE3$_0Z1fvE3$_1Z1fvE3$_2Z1fvE3$_3EvT_T0_T1_T2_"
        self.obj.functions = {shifted: [local._replace(name=shifted)]}
        self.assertEqual(score(rows), {"exact": 1})
        wrong = shifted.replace("3$_2", "3$_5")
        self.obj.functions = {wrong: [local._replace(name=wrong)]}
        self.assertEqual(score(rows), {"missing": 1})

    def test_named_local_class_requires_unique_owner_and_every_copy(self):
        self.check_local_class_member("_ZZ4workiEN5EntryC2Ev")

    def test_const_local_comparison_requires_unique_owner_and_every_copy(self):
        self.check_local_class_member("_ZZ4workiENK10AreaSplitsltERKS_")

    def check_local_class_member(self, name):
        owner = "_Z4worki"
        member = self.sym._replace(name=name, info=2)
        self.image.functions = {owner: [self.sym._replace(name=owner, value=0x3000)], name: [member]}
        self.obj.functions = {owner: [self.candidate._replace(name=owner)],
                              name: [self.candidate._replace(name=name, info=2)]}
        sources = {"one.cpp": self.obj}

        def counts():
            return coverage({"0x2000": "direct"}, [], self.image, sources, {})["counts"]

        self.assertEqual(counts(), {"exact": 1})
        sources["two.cpp"] = SimpleNamespace(functions=self.obj.functions, relocations={2: []},
                                              code=lambda _: b"\xc3")
        self.assertEqual(counts(), {"mixed": 1})
        del sources["two.cpp"]
        del self.obj.functions[owner]
        self.assertEqual(counts(), {"ambiguous": 1})
        self.image.functions[owner].append(self.sym._replace(name=owner, value=0x4000))
        self.assertEqual(counts(), {"missing": 1})

    def test_named_local_class_in_two_lambda_template_requires_same_shift(self):
        def add(table, first, second, sym):
            owner = f"_Z4workIZ1fvE3$_{first}Z1fvE3$_{second}EvT_T0_"
            name = "_ZZ" + owner[2:] + "EN5EntryaSERKS1_"
            table[owner] = [sym._replace(name=owner, info=2, value=sym.value + 16)]
            table[name] = [sym._replace(name=name, info=2)]

        def counts():
            return coverage({"0x2000": "direct", "0x3000": "direct"}, [], self.image,
                            {"one.cpp": self.obj}, {})["counts"]

        self.image.functions.clear()
        self.obj.functions.clear()
        add(self.image.functions, 5, 6, self.sym)
        add(self.image.functions, 8, 9, self.sym._replace(value=0x3000))
        add(self.obj.functions, 0, 1, self.candidate)
        self.assertEqual(counts(), {"ambiguous": 2})
        add(self.obj.functions, 3, 4, self.candidate._replace(value=0x20))
        self.assertEqual(counts(), {"exact": 2})
        owner = next(n for n in self.obj.functions if n.startswith("_Z4work"))
        function = self.obj.functions.pop(owner)
        self.assertEqual(counts(), {"ambiguous": 2})
        self.obj.functions[owner] = function
        self.obj.code = lambda s: self.original if s.value == 0x10 else b"\xc3"
        self.assertEqual(counts(), {"ambiguous": 2})
        self.obj.code = lambda s: self.original
        self.obj.functions.clear()
        add(self.obj.functions, 0, 1, self.candidate)
        add(self.obj.functions, 3, 5, self.candidate._replace(value=0x20))
        self.assertEqual(counts(), {"ambiguous": 2})

    def test_catalog_checks_lambda_copy_and_destructor_bodies(self):
        for suffix in ("C2ERKS4_", "D2Ev"):
            name = "_ZZN4Game4InitEvEN3$_1" + suffix
            peer = name.replace("3$_1", "5$_100")
            self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
            self.image.functions = {peer: [self.sym._replace(name=peer, info=2)]}
            result = coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})
            self.assertEqual(result["counts"], {"exact": 1})

    def test_catalog_verifies_renumbered_callback_body_and_scope(self):
        local = "_ZZN4Game4InitEvENK3$_1clEi"
        peer = local.replace("3$_1", "5$_100")
        self.obj.functions = {local: [self.candidate._replace(name=local, info=2)]}
        self.image.functions = {peer: [self.sym._replace(name=peer, info=2)]}
        objects = {"a.cpp": self.obj}
        addresses = {"0x2000": "direct"}
        result = coverage(addresses, [], self.image, objects, {})
        self.assertEqual(result["counts"], {"exact": 1})
        self.assertEqual(result["copies"]["0x2000"][0]["peer"], peer)
        self.code = self.code[:-1] + b"\x90"
        self.assertEqual(coverage(addresses, [], self.image, objects, {})["counts"], {"different": 1})
        self.code = self.original
        for wrong in (peer.replace("Game", "Play"), peer[:-1] + "j"):
            self.image.functions = {wrong: [self.sym._replace(name=wrong, info=2)]}
            self.assertEqual(coverage(addresses, [], self.image, objects, {})["counts"], {"missing": 1})

    def test_catalog_recognizes_generic_namespace_and_invoke_callbacks(self):
        for local in ("_ZZN4Game4InitEvENK3$_1clIiEEDaT_",
                      "_ZNK4Game5Sites3$_1clEi",
                      "_ZZN4Game4InitEvEN3$_18__invokeEi"):
            with self.subTest(local=local):
                peer = local.replace("3$_1", "4$_15")
                self.obj.functions = {local: [self.candidate._replace(name=local, info=2)]}
                def score(name):
                    self.image.functions = {name: [self.sym._replace(name=name, info=2)]}
                    return coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})["counts"]
                self.assertEqual(score(peer), {"exact": 1})
                self.assertEqual(score(peer.replace("Game", "Test")), {"missing": 1})
                self.assertEqual(score(peer.replace("4$_15", "3$_15")), {"missing": 1})
                self.code = self.original[:-1] + b"\x90"
                self.assertEqual(score(peer), {"different": 1})
                self.code = self.original

    def test_catalog_requires_unique_ordered_bodies_across_lambda_numbering_gaps(self):
        from match_elf import closure_pairs

        def operator(index, size, symbol):
            name = f"_ZZN4Game4InitEvENK3$_{index}clEi"
            return symbol._replace(name=name, info=2, size=size, value=symbol.value + index * 16)

        peers = [operator(0, 6, self.sym), operator(2, 1, self.sym)]
        local = [operator(4, 6, self.candidate), operator(5, 1, self.candidate)]
        self.image.functions = {s.name: [s] for s in peers}
        self.image.code = lambda s: self.original[:s.size]
        self.obj.code = lambda s: self.code[:s.size]

        def counts():
            self.obj.functions = {s.name: [s] for s in reversed(local)}
            # The first operator is the only one in scope, but its sibling
            # must also pass. Caller relocation pairing stays conservative.
            self.assertIsNone(closure_pairs(self.obj.functions, local[0], peers))
            return coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})["counts"]

        self.assertEqual(counts(), {"exact": 1})
        self.obj.code = lambda s: self.code if s == local[0] else b"\xc3"
        self.assertEqual(counts(), {"ambiguous": 1})
        self.obj.code = lambda s: self.code[:s.size]
        local[:] = [operator(4, 1, self.candidate), operator(5, 6, self.candidate)]
        self.assertEqual(counts(), {"ambiguous": 1})
        local[0] = operator(4, 6, self.candidate)
        peers[1] = operator(2, 6, self.sym)
        self.image.functions = {s.name: [s] for s in peers}
        self.assertEqual(counts(), {"ambiguous": 1})

    def test_catalog_rejects_incomplete_callback_groups(self):
        name = "_ZZN4Game4InitEvENK3$_1clEi"
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
        self.image.functions = {}
        for i in range(2):
            peer = name.replace("3$_1", f"5$_{100+i}")
            self.image.functions[peer] = [self.sym._replace(name=peer, info=2, value=self.rva + i * 16)]
        result = coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})
        self.assertEqual(result["counts"], {"ambiguous": 1})

    def test_namespace_callbacks_require_every_sibling_even_outside_catalog(self):
        name = "_ZNK4Game5Sites3$_1clEi"
        other = name.replace("3$_1", "3$_2")
        self.obj.functions = {name: [self.candidate._replace(name=name, info=2)]}
        self.image.functions = {
            name: [self.sym._replace(name=name, info=2)],
            other: [self.sym._replace(name=other, info=2, value=self.rva + 16)]}

        def counts():
            return coverage({"0x2000": "direct"}, [], self.image, {"a.cpp": self.obj}, {})["counts"]

        self.assertEqual(counts(), {"ambiguous": 1})
        self.obj.functions[other] = [self.candidate._replace(name=other, info=2)]
        self.obj.code = lambda sym: self.code if sym.name == name else self.code[:-1] + b"\x90"
        self.assertEqual(counts(), {"ambiguous": 1})
        self.obj.code = lambda sym: self.code
        self.assertEqual(counts(), {"exact": 1})

    def test_summary_includes_failures_in_denominator(self):
        counts = summarize([dict(status=s) for s in ("different", "unresolved", "exact", "relocated")])
        self.assertEqual((counts["matches"], counts["total"]), (2, 4))

    def test_only_complete_and_base_variants_are_candidates(self):
        self.assertEqual(abi_peer("_ZN1AC1Ei"), "_ZN1AC2Ei")
        self.assertEqual(abi_peer("_ZN1AD2Ev"), "_ZN1AD1Ev")
        self.assertIsNone(abi_peer("_ZN1AD0Ev"))
        self.assertIsNone(abi_peer("_ZN1AC3Ev"))
        self.assertIsNone(abi_peer("_ZN1AC1E1BD1Ev"))

    def test_host_alias_requires_identical_export_and_import(self):
        name, peer = "_ZN1AD2Ev", "_ZN1AD1Ev"
        self.external = self.external._replace(name=name)
        self.image.plt = {peer: 0x1000}
        self.image.imports = {peer}
        host = {n: [self.sym._replace(name=n)] for n in (name, peer)}
        self.assertFalse(self.resolve(PLT32, 0x1100).unverified_variants)
        unresolved = self.resolve(PLT32, 0x1000)
        self.assertEqual(unresolved.status, "unresolved")
        self.assertEqual(unresolved.unverified_variants[1], dict(symbol=name, peer=peer))
        aliases = linked_aliases(self.image, host)
        result = compare(self.image, self.sym, self.obj, self.candidate, aliases)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["source"], "host")
        self.resolve(PLT32, 0x1100)
        self.assertEqual(compare(self.image, self.sym, self.obj, self.candidate, aliases).status, "different")
        self.image.imports.clear()
        self.assertFalse(linked_aliases(self.image, host))
        self.image.imports.add(peer)
        host[name][0] = host[name][0]._replace(value=0x2010)
        self.assertFalse(linked_aliases(self.image, host))

    def test_candidate_alias_proofs_follow_members_and_reject_cycles(self):
        a, b = "_ZN1AC2Ev", "_ZN1BC2Ev"
        first, second = abi_peer(a), abi_peer(b)
        self.image.imports = set()
        self.image.plt = {a: 0x1000, b: 0x1800}
        self.image.functions = {key: [self.sym._replace(name=key)] for key in (a, b)}
        def call(target):
            return b"\xe8" + struct.pack("<i", self.image.plt[target] - self.rva - 5) + b"\xc3"
        self.image.code = lambda s: call(b) if s.name == a else self.original

        def unit(key, target):
            obj = SimpleNamespace(functions={}, locals={}, relocations={2: []}, code=lambda s: self.code)
            for name in (key, abi_peer(key)):
                obj.functions[name] = [self.candidate._replace(name=name)]
            if target:
                obj.code = lambda s: b"\xe8" + bytes(4) + b"\xc3"
                obj.relocations[2].append(Relocation(0x11, PLT32, self.external._replace(name=target), -4))
            return obj

        with TemporaryDirectory() as tmp, patch("match.ROOT", Path(tmp)):
            root = Path(tmp)
            (root / "data").mkdir()
            (root / "data/ports.tsv").write_text(f"linkage\toutput\n{a}\tsrc/a.cpp\n{b}\tsrc/b.cpp\n")
            source = root / "src"
            objects = {"caller": unit("caller", first), source / "a.cpp": unit(a, second),
                       source / "b.cpp": unit(b, None)}
            def prove(linkage="caller"):
                rows = [{"linkage": linkage, "rva": hex(self.rva)}]
                return candidate_aliases(None, self.image, {"caller": rows}, objects, "O1", {})
            self.assertEqual(prove(), {first: (a, "candidate"), second: (b, "candidate")})

            def unregistered(catalog):
                return candidate_aliases(SimpleNamespace(catalog=catalog), self.image,
                                         {"caller": []}, objects, "O1", {})

            self.assertEqual(unregistered(False), {})
            self.assertEqual(unregistered(True), prove())
            self.image.functions["caller"] = [self.sym._replace(name="caller", value=self.rva)]
            self.assertEqual(prove(""), prove())
            self.code = b"\x90" * 6
            self.assertEqual(prove(), {})
            self.assertEqual(prove(""), {})
            self.assertEqual(unregistered(True), {})
            objects[source / "b.cpp"] = unit(b, first)
            self.original = call(a)
            self.assertEqual(prove(), {})

    def test_catalog_template_alias_requires_all_weak_definitions(self):
        name, peer = "_ZN1AIiEC1Ev", "_ZN1AIiEC2Ev"
        self.image.imports = set()
        self.image.plt = {peer: 0x1000}
        self.image.functions = {peer: [self.sym._replace(name=peer, info=34)]}
        caller = SimpleNamespace(functions={"caller": [self.candidate]}, locals={},
                                 relocations={2: [Relocation(0x11, PLT32, self.external._replace(name=name), -4)]})
        def unit(*names):
            return SimpleNamespace(functions={n: [self.candidate._replace(name=n, info=34)] for n in names},
                                   code=lambda s: self.code, locals={}, relocations={2: []})
        objects = {"caller": caller, "use": unit(peer)}
        def prove(catalog=True):
            return candidate_aliases(SimpleNamespace(catalog=catalog), self.image,
                                     {"caller": [{"linkage": "caller"}]}, objects, "O1", {})
        with TemporaryDirectory() as tmp, patch("match.ROOT", Path(tmp)):
            root = Path(tmp)
            (root / "data").mkdir()
            (root / "data/ports.tsv").write_text("linkage\toutput\n")
            self.assertEqual(prove(), {})
            objects["instance"] = unit(name, peer)
            self.assertEqual(prove(False), {})
            self.assertEqual(prove(), {name: (peer, "candidate")})
            objects["use"].code = lambda s: b"\x90" * 6
            self.assertEqual(prove(), {})
            objects["use"] = unit(name)
            self.assertEqual(prove(), {})
            objects["use"] = unit(name, peer)
            objects["use"].functions[name][0] = self.candidate._replace(name=name, info=34, section=4)
            self.assertEqual(prove(), {})

    def test_candidate_alias_checks_span_and_body(self):
        name, peer = "_ZN1AC1Ei", "_ZN1AC2Ei"
        self.image.imports = set()
        self.image.plt = {peer: 0x1000}
        self.image.functions[peer] = [self.sym._replace(name=peer)]
        self.obj.functions = {n: [self.candidate._replace(name=n)] for n in (name, peer)}
        def verified():
            return verified_peer(self.image, self.obj, name, peer, {})
        self.assertTrue(verified())
        self.obj.functions[name][0] = self.obj.functions[name][0]._replace(section=7)
        self.assertFalse(verified())
        self.obj.functions[name][0] = self.candidate._replace(name=name)
        self.code = self.code.replace(b"\x01", b"\x02")
        self.assertFalse(verified())
        self.code = self.original
        self.image.functions[name] = [self.sym._replace(name=name, value=0x2010)]
        self.assertFalse(verified())
        self.assertFalse(linked_aliases(self.image))
        self.image.functions[name][0] = self.sym._replace(name=name)
        self.assertEqual(linked_aliases(self.image)[name], (peer, "XP2"))

    def test_stable_sort_recursion_needs_both_bodies_and_an_independent_predicate(self):
        sort = Symbol("_ZNSt3__113__stable_sortI3$_0El", 2, 3, 0, 11)
        move = Symbol("_ZNSt3__118__stable_sort_moveI3$_0E", 2, 4, 0, 11)
        pred = Symbol("_ZZ4testvENK3$_0clEii", 2, 5, 0, 1)
        self.obj.functions = {s.name: [s] for s in (sort, move, pred)}
        self.image.vtables = {}
        self.image.functions = {s.name: [s._replace(value=s.section * 0x1000)]
                                for s in (sort, move, pred)}
        self.obj.relocations = {3: [Relocation(1, PC32, pred, -4), Relocation(6, PC32, move, -4)],
                                4: [Relocation(1, PC32, pred, -4), Relocation(6, PC32, sort, -4)],
                                5: []}
        self.obj.literal = lambda s: None
        self.obj.code = lambda s: b"\xc3" if s == pred else (b"\xe8" + bytes(4)) * 2 + b"\xc3"

        def calls(start, other):
            return (b"\xe8" + struct.pack("<i", 0x5000 - start - 5)
                    + b"\xe8" + struct.pack("<i", other - start - 10) + b"\xc3")

        code = {3: calls(0x3000, 0x4000), 4: calls(0x4000, 0x3000), 5: b"\xc3"}
        self.image.code = lambda s: code[s.section]

        def resolve():
            return local_target(self.image, self.obj, Relocation(1, PC32, sort, -4), {}, 0, self.rva, {})

        target, proof = resolve()
        self.assertEqual(target, 0x3000)
        backedge = proof["references"][6]["references"][6]
        self.assertEqual(backedge["address"], "0x3000")
        json.dumps(proof)
        code[4] = calls(0x4000, 0x3001)
        self.assertIsNone(resolve())
        code[4] = calls(0x4000, 0x3000)[:-1] + b"\x90"
        self.assertIsNone(resolve())
        code[4] = calls(0x4000, 0x3000)
        code[5] = b"\x90"
        self.assertIsNone(resolve())

    def test_recursive_helper_is_checked_once_per_depth_and_cannot_prove_itself(self):
        helper = Symbol("sort", 2, 3, 0, 11)
        peer = helper._replace(value=0x3000)
        self.obj.functions["sort"] = [helper]
        self.image.functions["sort"] = [peer]
        self.obj.literal = lambda s: None
        self.obj.relocations[3] = [Relocation(i, PC32, helper, -4) for i in (1, 6)]
        calls = b"\xe8" + bytes(4) + b"\xe8" + bytes(4) + b"\xc3"
        recursive = b"\xe8" + struct.pack("<i", -5) + b"\xe8" + struct.pack("<i", -10) + b"\xc3"
        self.obj.code = lambda s: self.code if s == self.candidate else calls
        self.image.code = lambda s: self.original if s == self.sym else recursive
        self.external = helper
        with patch("match_elf.local_target", wraps=local_target) as resolve:
            self.assertEqual(self.resolve(PC32, peer.value).status, "unresolved")
            self.assertLessEqual(resolve.call_count, 13)

        # A fresh comparison must see changed bodies and check both sites.
        self.obj.relocations[3] = []
        self.image.code = lambda s: self.original if s == self.sym else calls
        self.assertEqual(self.check().status, "relocated")
        self.image.code = lambda s: self.original if s == self.sym else recursive
        self.assertEqual(self.check().status, "unresolved")

    def test_local_section_requires_unique_matching_helper_and_body(self):
        self.external = Symbol("", 3, 3, 0, 0)
        helper = Symbol("lambda", 2, 3, 0, 1)
        self.obj.locals = {3: [helper]}
        self.obj.sections = [SimpleNamespace(name=".text.lambda", kind=1)] * 4
        self.obj.literal = lambda s: None
        self.obj.functions[helper.name] = [helper]
        self.obj.relocations[3] = []
        self.image.functions[helper.name] = [helper._replace(value=0x3000)]
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        self.assertEqual(self.resolve(PC32, 0x3000).status, "relocated")
        self.assertEqual(self.resolve(PC32, 0x3001).status, "different")
        self.obj.locals[3].append(helper)
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.obj.locals[3].pop()
        self.obj.code = lambda s: self.code if s == self.candidate else b"\x90"
        self.assertEqual(self.check().status, "unresolved")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        self.image.functions[helper.name].append(helper._replace(value=0x3010))
        self.assertEqual(self.check().status, "unresolved")

        first, second = self.image.functions[helper.name]
        self.image.local_files = {first: "Deal.cpp", second: "Other.cpp"}
        self.image.unit_file = lambda caller: "Deal.cpp"
        proof = self.resolve(PC32, 0x3000)
        self.assertEqual(proof.status, "relocated")
        self.assertEqual(proof.evidence[1]["unit"], "Deal.cpp")
        self.assertEqual(self.resolve(PC32, 0x3010).status, "different")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\x90"
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        self.image.local_files[second] = "Deal.cpp"
        self.assertEqual(self.check().status, "unresolved")
        self.image.unit_file = lambda caller: None

        # Only one of two same-named helpers has the right body. Picking
        # whichever helper the caller points at would be a false positive.
        self.image.code = lambda s: (self.original if s == self.sym else
                                     b"\xc3" if s.value == 0x3000 else b"\x90")
        self.assertEqual(self.resolve(PC32, 0x3000).status, "relocated")
        self.assertEqual(self.resolve(PC32, 0x3010).status, "different")

    def test_renumbered_closure_checks_scope_type_and_complete_body(self):
        name = "_ZZN4Game4InitEvENK3$_1clEi"
        other = name.replace("3$_1", "5$_100")
        self.assertEqual(closure_key(name), closure_key(other))
        self.assertIsNone(closure_key(name.replace("3$_1", "8$_1")))
        self.assertIsNone(closure_key(name + "3$_0"))
        self.external = Symbol("", 3, 3, 0, 0)
        local = Symbol(name, 2, 3, 0, 1)
        self.obj.locals = {3: [local]}
        self.obj.sections = [SimpleNamespace(name=".text", kind=1)] * 4
        self.obj.literal = lambda s: None
        self.obj.functions[name] = [local]
        self.obj.relocations[3] = []
        self.image.vtables = {}
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        target = local._replace(name=other, value=0x3000)
        self.image.functions[other] = [target]
        result = self.resolve(PC32, 0x3000)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["peer"], other)
        self.assertEqual(self.resolve(PC32, 0x3001).status, "different")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\x90"
        self.assertEqual(self.resolve(PC32, 0x3000).status, "unresolved")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        for wrong in (other.replace("Game", "Play"), other[:-1] + "j", other.replace("100", "101")):
            del self.image.closures
            self.image.functions = {wrong: [target._replace(name=wrong)]}
            if "101" in wrong:
                self.image.functions[other] = [target._replace(value=0x3010)]
            self.assertEqual(self.check().status, "unresolved")

    def test_matching_closure_groups_require_all_bodies_and_consistent_numbering(self):
        self.check_matching_closure_group("_ZZN4Game4InitEvEN3$_0C2ERKS_")

    def test_renumbered_lambda_destructors_require_complete_matching_groups(self):
        self.check_matching_closure_group("_ZZN4Game4InitEvEN3$_0D2Ev")

    def test_duplicate_predicates_require_all_bodies_and_consistent_numbering(self):
        self.check_matching_closure_group("_ZZN4Game4InitEvENK3$_0clEi")

    def check_matching_closure_group(self, name):
        first = Symbol(name, 2, 3, 0, 1)
        second = first._replace(name=name.replace("$_0", "$_1"), section=4)
        x = first._replace(name=name.replace("3$_0", "5$_110"), value=0x3000)
        y = second._replace(name=name.replace("3$_0", "5$_111"), value=0x3010)
        self.external = Symbol("", 3, 3, 0, 0)
        self.obj.locals = {3: [first], 4: [second]}
        self.obj.sections = [SimpleNamespace(name=".text", kind=1)] * 5
        self.obj.literal = lambda s: None
        self.obj.functions = {second.name: [second], first.name: [first]}
        self.obj.relocations.update({3: [], 4: []})
        self.image.vtables = {}
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        self.image.code = lambda s: self.original if s == self.sym else b"\xc3"
        self.image.functions = {y.name: [y], x.name: [x]}
        self.assertEqual(self.resolve(PC32, x.value).status, "relocated")
        self.assertEqual(self.resolve(PC32, y.value).status, "different")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\x90" if s == second else b"\xc3"
        self.assertEqual(self.resolve(PC32, x.value).status, "unresolved")
        self.obj.code = lambda s: self.code if s == self.candidate else b"\xc3"
        del self.image.closures
        z = y._replace(name=y.name.replace("111", "112"))
        self.image.functions = {x.name: [x], z.name: [z]}
        self.assertEqual(self.resolve(PC32, x.value).status, "unresolved")

    def test_identical_callback_tables_need_a_complete_verified_group(self):
        table = Symbol("_ZTVNSt3__110__function6__funcI3$_0EE", 1, 3, 0, 88)
        twin = table._replace(name=table.name.replace("$_0", "$_1"), section=4)
        first = table._replace(name=table.name.replace("3$_0", "4$_90"), value=0x3000)
        second = twin._replace(name=twin.name.replace("3$_1", "4$_91"), value=0x3060)
        peers = [second, first]
        self.obj.vtables = {table.name: [table], twin.name: [twin]}

        def resolve():
            return closure_table(self.image, self.obj, table, peers, {}, 0)

        def verified(image, obj, local, targets, aliases, depth):
            return [(t, {}) for t in targets]

        with patch("match_elf.closure_table_matches", side_effect=verified):
            address, proof = resolve()
            self.assertEqual(address, first.value)
            self.assertEqual(proof["closure_group_size"], 2)
            del self.obj.vtables[twin.name]
            self.assertIsNone(resolve())
            self.obj.vtables[twin.name] = [twin]
        with patch("match_elf.closure_table_matches", side_effect=lambda *args:
                   [] if args[2] == twin else verified(*args)):
            self.assertIsNone(resolve())

    def test_empty_callback_requires_a_bare_return_in_both_call_slots(self):
        slot = Symbol("_ZNSt3__110__function6__funcI3$_0EclEv", 2, 3, 0, 1)
        peer = slot._replace(value=0x3000)
        self.obj.relocations[3] = []
        self.obj.code = self.image.code = lambda s: b"\xc3"

        def resolve():
            return closure_callback(self.image, self.obj, peer, slot, {}, 0)

        self.assertTrue(resolve()["empty"])
        self.image.code = lambda s: b"\x90"
        self.assertIsNone(resolve())
        self.image.code = lambda s: b"\xc3"
        self.obj.relocations[3] = [Relocation(0, PC32, self.external, -4)]
        self.assertIsNone(resolve())

    def test_reference_return_verifies_both_wrapper_calls_and_callback(self):
        slot = Symbol("_ZNSt3__110__function6__funcI3$_1EclEv", 2, 3, 0, 8)
        wrapper = Symbol("_ZNSt3__128__invoke_void_return_wrapperIRiE6__callIJRZ4InitE3$_1EE",
                         2, 4, 0, 8)
        body = Symbol("_ZZ4InitvENK3$_1clEv", 2, 5, 0, 1)
        peer, invoke, op = [s._replace(value=addr, name=s.name.replace("3$_1", "4$_42"))
                            for s, addr in zip((slot, wrapper, body), (0x3000, 0x3100, 0x3200))]
        self.image.functions = {s.name: [s] for s in (peer, invoke, op)}
        self.image.vtables = {}
        self.obj.functions = {s.name: [s] for s in (slot, wrapper, body)}
        self.obj.literal = lambda s: None
        self.obj.relocations = {3: [Relocation(2, PC32, wrapper, -4)],
                                4: [Relocation(2, PC32, body, -4)], 5: []}

        def call(delta):
            return b"\x50\xe8" + struct.pack("<i", delta) + b"\x59\xc3"

        self.obj.code = lambda s: call(0) if s != body else b"\xc3"

        def resolve(first=0xfa, second=0xfa, code=b"\xc3"):
            self.image.code = {peer: call(first), invoke: call(second), op: code}.__getitem__
            return closure_callback(self.image, self.obj, peer, slot, {}, 0)

        self.assertEqual(resolve()["address"], "0x3200")
        self.assertIsNone(resolve(first=0xfb))
        self.assertIsNone(resolve(second=0xfb))
        self.assertIsNone(resolve(code=b"\x90"))

    def test_constant_callback_checks_the_complete_immediate_and_return(self):
        slot = Symbol("_ZNSt3__110__function6__funcI3$_0EclEv", 2, 3, 0, 6)
        peer = slot._replace(name=slot.name.replace("$_0", "$_7"), value=0x3000)
        self.obj.relocations = {3: []}
        self.obj.code = lambda s: b"\xb8\x01\0\0\0\xc3"

        def resolve(code):
            self.image.code = lambda s: code
            return closure_callback(self.image, self.obj, peer, slot, {}, 0)

        self.assertEqual(resolve(self.obj.code(slot))["result_eax"], 1)
        self.assertIsNone(resolve(b"\xb8\x01\0\0\x01\xc3"))
        self.assertIsNone(resolve(b"\xb8\x01\0\0\0\x90"))
        self.obj.relocations[3].append(Relocation(1, PC32, self.external, -4))
        self.assertIsNone(resolve(self.obj.code(slot)))

    def test_callback_slot_checks_result_after_calling_short_jump_thunk(self):
        slot = Symbol("_ZNSt3__110__function6__funcI3$_0EclEv", 2, 3, 0, 10)
        wrapper = Symbol("_ZNSt3__128__invoke_void_return_wrapperIbE6__callIJRZ4InitE3$_0EE",
                         2, 4, 0, 5)
        body = Symbol("_ZZ4InitvENK3$_0clEv", 2, 5, 0, 1)
        peer, invoke, op = [s._replace(value=addr, name=s.name.replace("$_0", "$_3"))
                            for s, addr in zip((slot, wrapper, body), (0x3000, 0x3100, 0x3110))]
        invoke = invoke._replace(size=2)
        self.image.functions = {s.name: [s] for s in (peer, invoke, op)}
        self.image.vtables = {}
        self.obj.functions = {s.name: [s] for s in (slot, wrapper, body)}
        self.obj.relocations = {3: [Relocation(2, PC32, wrapper, -4)],
                                4: [Relocation(1, PC32, body, -4)], 5: []}
        self.obj.code = {slot: b"\x50\xe8" + bytes(4) + b"\xb0\x01\x59\xc3",
                         wrapper: b"\xe9" + bytes(4), body: b"\xc3"}.__getitem__

        def resolve(result=b"\xb0\x01", delta=0xfa, jump=b"\xeb\x0e", code=b"\xc3"):
            call = b"\x50\xe8" + struct.pack("<i", delta) + result + b"\x59\xc3"
            self.image.code = {peer: call, invoke: jump, op: code}.__getitem__
            return closure_callback(self.image, self.obj, peer, slot, {}, 0)

        self.assertEqual(resolve()["address"], "0x3110")
        self.assertIsNone(resolve(result=b"\x31\xc0"))
        self.assertIsNone(resolve(delta=0xfb))
        self.assertIsNone(resolve(jump=b"\xeb\x0d"))
        self.assertIsNone(resolve(code=b"\x90"))

    def test_closure_wrapper_moves_argument_then_calls_operator(self):
        name = "_ZNSt3__128__invoke_void_return_wrapperIvE6__callIJRZ4InitE3$_1EE"
        wrapper = Symbol(name, 2, 3, 0, 11)
        body = Symbol("_ZZ4InitvENK3$_1clEv", 2, 4, 0, 1)
        peer = wrapper._replace(name=name.replace("3$_1", "4$_42"), value=0x3000)
        op = body._replace(name=body.name.replace("3$_1", "4$_42"), value=0x3100)
        self.image.functions = {op.name: [op]}
        self.image.vtables = {}
        self.obj.functions = {body.name: [body]}
        self.obj.literal = lambda s: None
        self.obj.relocations = {3: [Relocation(1, PLT32, self.external, -4),
                                    Relocation(6, PC32, body, -4)], 4: []}
        self.obj.code = lambda s: (b"\xe8" + bytes(4)) * 2 + b"\xc3" if s == wrapper else b"\xc3"

        def resolve(move=0x1000, dest=0x3100, code=b"\xc3"):
            calls = struct.pack("<BiBiB", 0xe8, move - 0x3005, 0xe8, dest - 0x300a, 0xc3)
            self.image.code = lambda s: calls if s == peer else code
            return closure_callback(self.image, self.obj, peer, wrapper, {}, 0)
        self.assertEqual(resolve()["address"], "0x3100")
        self.assertIsNone(resolve(move=0x1001))
        self.assertIsNone(resolve(dest=0x3101))
        self.assertIsNone(resolve(code=b"\x90"))
        self.image.functions[op.name].append(op._replace(value=0x3200))
        del self.image.closures
        self.assertIsNone(resolve())

    def test_closure_wrapper_checks_cleanup_after_return(self):
        name = "_ZNSt3__128__invoke_void_return_wrapperIvE6__callIJRZ4InitE3$_1EE"
        wrapper = Symbol(name, 2, 3, 0, 16)
        body = Symbol("_ZZ4InitvENK3$_1clEv", 2, 4, 0, 1)
        peer = wrapper._replace(name=name.replace("3$_1", "4$_42"), value=0x3000)
        op = body._replace(name=body.name.replace("3$_1", "4$_42"), value=0x3100)
        self.image.functions = {op.name: [op]}
        self.image.vtables = {}
        self.obj.functions = {body.name: [body]}
        self.obj.literal = lambda s: None
        unwind = self.external._replace(name="_Unwind_Resume")
        self.image.plt[unwind.name] = 0x1200
        self.obj.relocations = {3: [Relocation(1, PC32, body, -4),
                                    Relocation(7, PLT32, self.external, -4),
                                    Relocation(12, PLT32, unwind, -4)], 4: []}
        call = b"\xe8" + bytes(4)
        self.obj.code = {wrapper: call + b"\xc3" + call * 2, body: b"\xc3"}.__getitem__

        def resolve(destroy=0x1000, resume=0x1200):
            code = struct.pack("<BiBBiBi", 0xe8, 0x3100 - 0x3005, 0xc3, 0xe8,
                               destroy - 0x300b, 0xe8, resume - 0x3010)
            self.image.code = {peer: code, op: b"\xc3"}.__getitem__
            return closure_callback(self.image, self.obj, peer, wrapper, {}, 0)

        self.assertEqual(resolve()["address"], "0x3100")
        self.assertIsNone(resolve(destroy=0x1001))
        self.assertIsNone(resolve(resume=0x1201))

    def test_closure_vtable_follows_the_slot_to_the_real_callback(self):
        table = Symbol("_ZTVNSt3__110__function6__funcI3$_0EE", 1, 3, 0, 88)
        call = Symbol("_ZNSt3__110__function6__funcI3$_0EclEv", 2, 4, 0, 6)
        body = Symbol("_ZZN4Game4InitEvENK3$_0clEv", 2, 5, 0, 1)
        def original(sym, addr, size):
            return sym._replace(name=sym.name.replace("3$_0", "4$_90"), value=addr, size=size)
        target = original(table, 0x3000, 88)
        entry = original(call, 0x4000, 3)
        callback = original(body, 0x4010, 1)
        self.image.sections = [SimpleNamespace(name=".data.rel.ro", address=0x3000, offset=0, size=88)] * 4
        self.image.data = bytes(64) + struct.pack("<Q", entry.value) + bytes(16)
        self.image.functions = {s.name: [s] for s in (entry, callback)}
        self.image.vtables = {target.name: [target]}
        self.image.code = lambda s: b"\x90\xeb\x0d" if s == entry else b"\xc3"
        self.obj.code = lambda s: b"\x90\xe9\0\0\0\0" if s == call else b"\xc3"
        self.obj.relocations = {3: [Relocation(64, 1, call, 0)], 4: [Relocation(2, PC32, body, -4)], 5: []}
        def resolve():
            return closure_table(self.image, self.obj, table, [target], {}, 0)
        self.assertEqual(resolve()[1]["callback"]["address"], "0x4010")
        for jump in (b"\x91\xeb\x0d", b"\x90\xeb\x0e", b"\x90\x74\x0d"):
            self.image.code = lambda s: jump if s == entry else b"\xc3"
            self.assertIsNone(resolve())
        self.image.code = lambda s: b"\x90\xeb\x0d" if s == entry else b"\x90"
        self.assertIsNone(resolve())
        self.image.code = lambda s: b"\x90\xeb\x0d" if s == entry else b"\xc3"
        self.obj.relocations[3] = [Relocation(56, 1, call, 0)]
        self.assertIsNone(resolve())

    def test_matching_ordinal_does_not_override_a_verified_sibling(self):
        local = Symbol("_ZZN4Game4InitEvENK3$_3clEv", 2, 3, 0, 1)
        same = local._replace(value=0x3000)
        later = local._replace(name=local.name.replace("$_3", "$_6"), value=0x3100)
        self.obj.functions = {local.name: [local]}
        self.obj.relocations[3] = []
        self.obj.code = lambda s: b"\xc3"
        self.image.functions = {s.name: [s] for s in (same, later)}
        self.image.vtables = {}
        self.image.code = lambda s: b"\x90" if s == same else b"\xc3"
        rel = Relocation(1, PC32, local, -4)
        result = local_target(self.image, self.obj, rel, {}, 0, 0x2000)
        self.assertEqual(result[0], later.value)
        self.assertEqual(result[1]["peer"], later.name)
        # The caller address cannot decide between two identical bodies.
        self.image.code = lambda s: b"\xc3"
        self.assertIsNone(local_target(self.image, self.obj, rel, {}, 0, 0x2000))

    def test_same_ordinal_can_belong_to_a_different_callback_table(self):
        # The last callback of CityBuiltMomentDispatcher is $_3 in the
        # isolated file. XP2 already uses that ordinal for its first one.
        table = Symbol("_ZTVNSt3__110__function6__funcI3$_3EE", 1, 3, 0, 88)
        other = table._replace(value=0x3000)
        peer = table._replace(name=table.name.replace("$_3", "$_6"), value=0x3100)
        self.image.vtables = {s.name: [s] for s in (other, peer)}
        self.obj.vtables = {table.name: [table]}
        rel = Relocation(1, PC32, table, 12)
        def resolve():
            return local_target(self.image, self.obj, rel, {}, 0, 0x2000)
        with patch("match_elf.closure_table_matches") as check:
            check.return_value = [(peer, {"peer": peer.name})]
            self.assertEqual(resolve()[0], peer.value)
            self.assertCountEqual(check.call_args.args[3], [other, peer])
            check.return_value = []
            self.assertIsNone(resolve())
            check.return_value = [(other, {}), (peer, {})]
            self.assertIsNone(resolve())

    def test_static_constant_tracks_the_exact_enclosing_specialization(self):
        self.candidate = self.candidate._replace(name="_Z4walkI3$_1EvT_")
        self.sym = self.sym._replace(name="_Z4walkI4$_12EvT_")
        local = Symbol("_ZZ4walkI3$_1EvT_E5index", 1, 3, 0, 4)
        peer = local._replace(name="_ZZ4walkI4$_12EvT_E5index", value=0x4000)
        self.external = Symbol("", 3, 3, 0, 0)
        self.obj.locals = {3: [local]}
        self.obj.constants = {local.name: [local]}
        self.obj.sections = [SimpleNamespace(name=".rodata." + local.name, kind=1, size=4, offset=0)] * 4
        self.obj.literal = lambda s: None
        self.obj.data = b"1234"
        self.image.sections = [SimpleNamespace(name=".rodata")] * 4
        self.image.constants = {peer.name: [peer], local.name: [local._replace(value=0x5000)]}
        self.image.literal_matches = lambda addr, data: data == b"1234"
        result = self.resolve(PC32, 0x4000)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["peer"], peer.name)
        self.assertEqual(self.resolve(PC32, 0x5000).status, "different")
        self.obj.data = b"1235"
        self.assertEqual(self.check().status, "unresolved")
        self.obj.data = b"1234"
        del self.image.constants[peer.name]
        self.assertEqual(self.check().status, "unresolved")

    def test_named_constant_requires_all_bytes_and_no_fixups(self):
        self.external = Symbol("", 3, 3, 0, 0)
        value = Symbol("counts", 1, 3, 0, 4)
        self.obj.locals = {3: [value]}
        self.obj.constants = {value.name: [value]}
        self.obj.sections = [SimpleNamespace(name=".rodata.counts", kind=1, size=4, offset=0)] * 4
        self.obj.literal = lambda s: None
        self.obj.data = b"1234"
        self.image.constants = {value.name: [value._replace(value=0x4000)]}
        self.image.sections = [SimpleNamespace(name=".rodata")] * 4
        self.image.literal_matches = lambda addr, data: (addr, data) == (0x4000, b"1234")
        self.assertEqual(self.resolve(PC32, 0x4000).status, "relocated")
        self.assertEqual(self.resolve(PC32, 0x4001).status, "different")
        original = self.image.constants[value.name][0]
        duplicate = original._replace(value=0x5000)
        self.image.constants[value.name].append(duplicate)
        self.image.local_files = {original: "A.cpp", duplicate: "B.cpp"}
        self.image.unit_file = lambda addr: None
        self.assertEqual(self.resolve(PC32, 0x4000).status, "unresolved")
        self.image.unit_file = lambda addr: "B.cpp"
        self.assertEqual(self.check().status, "unresolved")
        self.image.unit_file = lambda addr: "A.cpp"
        self.assertEqual(self.check().status, "relocated")
        self.image.local_files[duplicate] = "A.cpp"
        self.assertEqual(self.check().status, "unresolved")
        self.image.constants[value.name].pop()
        self.obj.data = b"1235"
        self.assertEqual(self.check().status, "unresolved")
        self.obj.data = b"1234"
        self.obj.relocations[3] = self.obj.relocations[2]
        self.assertEqual(self.check().status, "unresolved")

    def test_local_vtable_requires_named_symbol_and_in_range_address_point(self):
        table = Symbol("_ZTV1A", 1, 3, 0, 48)
        self.external = Symbol("", 3, 3, 0, 0)
        self.obj.locals = {3: [table]}
        self.obj.sections = [SimpleNamespace(name=".data.rel.ro._ZTV1A", kind=1)] * 4
        self.obj.literal = lambda s: None
        self.obj.vtables = {table.name: [table]}
        self.image.vtables = {table.name: [table._replace(value=0x4000)]}
        result = self.resolve(PC32, 0x4010, addend=12)
        self.assertEqual(result.status, "relocated")
        self.assertEqual(result.evidence[1]["kind"], "vtable")
        self.assertEqual(self.resolve(PC32, 0x4030, addend=44).status, "unresolved")
        self.image.vtables[table.name][0] = table._replace(value=0x4000, size=40)
        self.assertEqual(self.resolve(PC32, 0x4010, addend=12).status, "unresolved")

    def test_assignment_overlay_is_independent_of_getter_and_move(self):
        original = ROOT / "src/FAutoVariableAccess.inl"
        before = original.read_text()
        with TemporaryDirectory() as folder:
            overlay, header = Path(folder) / "vfs.json", Path(folder) / "access.inl"
            fixture = Path(folder) / "src/FAutoVariableAccess.inl"
            fixture.parent.mkdir(parents=True)
            fixture.write_text(before.replace("__attribute__((always_inline)) ", ""))
            for getter, assign in ((True, False), (False, True), (True, True)):
                with patch("match_build.ROOT", Path(folder)):
                    inline_overlay(overlay, header, getter, assign)
                roots = json.loads(overlay.read_text())["roots"]
                self.assertEqual(roots[0]["name"], str(fixture))
                self.assertEqual(roots[0]["external-contents"], str(header))
                lines = [s for s in header.read_text().splitlines() if "always_inline" in s]
                self.assertEqual(len(lines), getter + assign)
                self.assertEqual(any("::get()" in s for s in lines), getter)
                self.assertTrue(all(s.count("always_inline") == 1 for s in lines))
                self.assertEqual(any("::operator=(const T&" in s for s in lines), assign)
            inline_overlay(overlay, header, True, True)
            self.assertEqual(header.read_text(), before)
        self.assertEqual(original.read_text(), before)
