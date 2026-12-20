"""Synthetic checks for the active C++ tree and whole-image address accounting."""
import tempfile
import unittest
from pathlib import Path

from class_assembly import read_tsv
from classification import classify, classify_symbol
from inline_assembly import Listings
from stitch_audit import audit
from library_symbols import library_owner


class StitchAudit(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.evidence = self.root / "target/classes"
        self.report = self.root / "target/graph/classification.tsv"
        self.write("docs/scaffold_inventory.tsv", "rva\tmodule\n0x10\tNative/A\n0x20\tNative/A\n"
                   "0x30\tNative/A\n0x40\tNative/A\n")
        self.write("docs/functions/a.tsv", "rva\tstatus\n0x30\timplemented\n0x40\tpartial\n")
        self.write("target/graph/symbols.tsv", "rva\tsymbol\n0x10\tNative::Call(int)\n0x20\tNative::Call()\n"
                   "0x30\tNative::F()\n0x40\tNative::G()\n0x50\tstd::sort<int>()\n0x50\tstd::alias()\n"
                   "0x60\tNative::Call(int)::$_0::operator()()\n0x70\tUnknown()\n")
        self.write("docs/scaffold_import.tsv", "review\towner_or_rva\tother_evidence\n"
                   "outside-scaffold\t0x60\tlistener Native::Call(int)::$_0\n")
        self.write("docs/scaffold_outside.tsv", "rva\tdisposition\thome\n0x60\tlambda\tsrc/Native/A.cpp#0x10\n")
        for path, role in [("include/Native/A.hpp", "declaration"), ("src/Native/A.cpp", "pending"),
                           ("tests/Native/A.cpp", "test")]:
            self.write(path, f"// XP2 {role} 0x10\n// XP2 {role} 0x20\n")
        with (self.root / "include/Native/A.hpp").open("a") as output:
            output.write("// XP2 declaration 0x30\n// Linux XP2 RVA 0x30\n"
                         "// XP2 declaration 0x40\n// Linux XP2 RVA 0x40\n")
        self.write("include/Native/B.hpp", "// // Linux XP2 RVA 0x30\n")

    def write(self, path, text):
        p = self.root / path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)

    def check(self):
        return audit(self.root, self.evidence, self.evidence / "homes.tsv")

    def test_accounting(self):
        result = self.check()
        self.assertEqual(result["problems"], [])
        self.assertEqual(result["counts"], {"implemented": 1, "pending": 4, "library code": 1, "out-of-scope": 1})
        rows = list(read_tsv(self.report))
        self.assertEqual(len(rows), 7)
        self.assertTrue(all(r["location"] and r["reason"] for r in rows))
        self.assertEqual(rows[5]["parent_rva"], "0x10")
        self.assertEqual(rows[5]["location"], "src/Native/A.cpp:1")
        self.assertEqual(rows[6]["status"], "pending")
        implemented = next(row for row in rows if row["rva"] == "0x30")
        self.assertEqual(implemented["status"], "implemented")
        self.assertEqual(implemented["declaration"], "include/Native/A.hpp:3")
        partial = next(row for row in rows if row["rva"] == "0x40")
        self.assertEqual(partial["reason"], "partial reconstruction")
        self.assertEqual(partial["declaration"], "include/Native/A.hpp:5")

    def test_declaration_is_provenance_not_implementation(self):
        self.write("include/Native/A.hpp", "// XP2 declaration 0x10\n// XP2 declaration 0x20\n"
                   "// XP2 declaration 0x30\n// XP2 declaration 0x40\n")
        errors = "\n".join(self.check()["problems"])
        self.assertIn("0x40: missing implementation", errors)

    def test_declaration_location_and_uniqueness(self):
        self.write("include/Native/A.hpp", "// XP2 declaration 0x10\n// XP2 declaration 0x10\n"
                   "// XP2 declaration 0x20\n// XP2 declaration 0x30\n// XP2 declaration 0x40\n"
                   "// Linux XP2 RVA 0x40\n")
        self.write("include/Native/B.hpp", "// XP2 declaration 0x40\n// XP2 declaration 0x50\n")
        errors = "\n".join(self.check()["problems"])
        self.assertIn("0x10: duplicate declaration", errors)
        self.assertIn("0x40: declaration outside expected module Native/A", errors)
        self.assertIn("0x50: marker outside the expected inventory", errors)

    def test_mixed_pending_and_implemented_tags(self):
        self.write("src/Native/A.cpp", "// XP2 pending 0x10\n// XP2 pending 0x20\n// Linux XP2 RVA 0x10\n"
                   "// XP2 pending 0x40\n")
        self.write("tests/Native/A.cpp", "// XP2 test 0x10\n// XP2 test 0x20\n// XP2 test 0x40\n")
        errors = "\n".join(self.check()["problems"])
        self.assertIn("0x10: mixed pending/implemented evidence", errors)
        self.assertIn("0x40: mixed pending/implemented evidence", errors)

    def test_broken_sites(self):
        self.write("src/Native/A.cpp", "#if 0\n// XP2 pending 0x10\n// XP2 pending 0x10\n#endif\n")
        self.write("include/Native/A.hpp", "// XP2 declaration 0x10\n// XP2 declaration 0x20\n"
                   "// XP2 declaration 0x40\n")
        self.write("include/Native/B.hpp", "// Linux XP2 RVA 0x30\n// Linux XP2 RVA 0x30\n")
        self.write("tests/Native/B.cpp", "// XP2 test 0x10\n// XP2 test 0x80\n")
        self.write("docs/scaffold_outside.tsv", "rva\tdisposition\thome\n0x60\tlambda\tsrc/Native/A.cpp#0x20\n")
        errors = "\n".join(self.check()["problems"])
        for message in ("duplicate pending", "outside expected module", "missing implementation",
                        "missing pending", "disabled guard", "duplicate implementation", "lambda parent signature",
                        "marker outside"):
            self.assertIn(message, errors)
        self.assertFalse(self.report.exists())

    def test_shared_template_provenance(self):
        self.write("include/Native/A.hpp", "// XP2 declaration 0x10\n// XP2 declaration 0x20\n"
                   "// XP2 declaration 0x30\n// XP2 declaration 0x40\n")
        self.write("docs/templates/example/addresses.tsv", "rva\tarchetype\n0x30\tcopy\n0x40\tcopy\n")
        self.write("docs/templates/example/archetypes.tsv",
                   "archetype\toperation\tcount\texample\ncopy\tView.Copy\t2\t0x30\n")
        self.write("include/Native/B.hpp", "// Linux XP2 template View.Copy\nvoid copy() {}\n")
        self.assertEqual(self.check()["problems"], [])
        self.write("src/Native/Extra.cpp", "// Linux XP2 RVA 0x30\n")
        self.assertIn("0x30: duplicate implementation", self.check()["problems"])
        self.write("docs/templates/example/addresses.tsv", "rva\tarchetype\n0x40\tcopy\n")
        self.assertIn("wrong membership or example", str(self.check()["problems"]))

    def test_split_declaration_header(self):
        self.write("docs/scaffold_declarations.tsv", "module\towner\theader\nNative/A\tNative\tNative/B\n")
        self.assertIn("missing method evidence for scaffold ownership", self.check()["problems"])
        self.write("target/classes/methods.tsv", "owner\trva\nNative\t0x10\n")
        self.assertIn("0x10: declaration outside expected module Native/B", self.check()["problems"])
        header = self.root / "include/Native/A.hpp"
        header.write_text(header.read_text().replace("// XP2 declaration 0x10\n", ""))
        self.write("include/Native/B.hpp", "// XP2 declaration 0x10\n")
        self.assertEqual(self.check()["problems"], [])
        for folder, role in (("src", "pending"), ("tests", "test")):
            self.write(f"{folder}/Native/A.cpp", f"// XP2 {role} 0x20\n")
            self.write(f"{folder}/Native/B.cpp", f"// XP2 {role} 0x10\n")
            self.assertIn(f"0x10: {role} outside expected module Native/A", self.check()["problems"])

    def test_split_declaration_requires_unique_known_owner(self):
        self.write("docs/scaffold_declarations.tsv", "module\towner\theader\n"
                   "Native/A\tUnknown\tNative/B\nNative/A\tUnknown\tNative/C\n")
        self.write("target/classes/methods.tsv", "owner\trva\nNative\t0x10\n")
        errors = "\n".join(self.check()["problems"])
        self.assertIn("duplicate or incomplete declaration mapping", errors)
        self.assertIn("declaration mapping without scaffold method", errors)

    def test_split_owner(self):
        with (self.root / "docs/scaffold_import.tsv").open("a") as output:
            output.write("split-owner\tNative\tA\n")
        self.write("docs/scaffold_owners.tsv", "owner\tmodule\ttarget\tdwarf\nNative\tNative/A\tView\tNative.h:8\n")
        self.write("target/classes/classes.tsv", "owner\tfile\tline\nNative\tNative.h\t8\n")
        self.write("target/classes/methods.tsv", "owner\trva\nNative\t0x10\n")
        with (self.root / "include/Native/A.hpp").open("a") as output:
            output.write("struct View {};\n")
        with (self.root / "src/Native/A.cpp").open("a") as output:
            output.write("void Wrong::Call(int) {}\n")
        self.assertIn("0x10: missing definition on View", self.check()["problems"])

    def test_library_ownership(self):
        self.assertEqual(library_owner("std::__1::vector<GameCore::City>::size() const"), "std")
        self.assertEqual(library_owner("GameCore::Definition::TurnPhase const** eastl::move_backward<int>(int)"), "eastl")
        self.assertEqual(library_owner("GameCore::Try<int>(int, int)::Item* eastl::move<int>(int)"), "eastl")
        self.assertEqual(library_owner("GameCore::Try(int)::Item* eastl::move<int>(int)"), "eastl")
        for name in ("eastl::vector<int> GameCore::Choose<int>()",
                     "GameCore::Choose(GameCore::Try()::Item* eastl::move<int>(int))",
                     "GameCore::Try(eastl::vector<int>)::Item::Item()",
                     "std::pair<int, int> GameCore::Select<std::vector<int>>(int)",
                     "GameCore::Map::MergeRegion(eastl::vector<int> const&)",
                     "GameEffects::Factory<std::shared_ptr<int>>::Get()", "GameCore::Types::GetIndex(int)",
                     "GameCore::Choose(Types::Vector<int>)", "GameCore::AI::Control::TurnComplete()"):
            self.assertEqual(classify_symbol(name)[0], "pending")
        self.assertEqual(classify_symbol("Types::Vector<GameCore::AI::Value>::size()")[0], "library code")
        self.assertEqual(classify([(1, "std::sort<int>()"), (2, "GameCore::F()")])[0], "pending")

    def test_const_local_pointer_return(self):
        local = "GameCore::Plan()::$_6::operator()(eastl::vector<int>, unsigned int) const::Assignment*"
        move = f"{local} eastl::move_backward<{local}>({local}, {local}, {local})"
        self.assertEqual(library_owner(move), "eastl")
        self.assertEqual(classify_symbol(move), ("library code", "EASTL"))
        self.assertEqual(library_owner("GameCore::Build() const::Item* std::__1::__rotate_forward<int>()"), "std")
        for symbol in (f"{local} GameCore::Choose<{local}>()", f"GameCore::Choose({move})",
                       f"GameCore::Plan()::Helper<{move}>::Choose()", f"GameCore::Choose<{move}>()"):
            self.assertEqual(library_owner(symbol), "")
            self.assertEqual(classify_symbol(symbol)[0], "pending")

    def test_local_const_reference_return(self):
        local = "GameCore::Parks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark"
        median = f"{local} const& eastl::median<{local}>({local} const&, {local} const&, {local} const&)"
        self.assertEqual(classify_symbol(median), ("library code", "EASTL"))
        self.assertEqual(library_owner("GameCore::Build()::Item const& std::__1::min<int>()"), "std")
        for symbol in (f"{local} const& GameCore::Choose<{local}>()", f"GameCore::Choose({median})",
                       f"GameCore::Plan()::Helper<{median}>::Choose()", f"{local}::operator<(Item const&) const"):
            self.assertEqual(library_owner(symbol), "")
            self.assertEqual(classify_symbol(symbol)[0], "pending")

    def test_fastdelegate_function_pointer_return(self):
        cast = "{0} (*fastdelegate::detail::horrible_cast<{0} (*)(int), void*>(void*))(int)"
        for result in ("int", "unsigned short", "FixedPointT<8u>"):
            self.assertEqual(classify_symbol(cast.format(result)), ("library code", "FastDelegate"))
        for symbol in ("GameCore::Call(" + cast.format("int") + ")", "GameCore::Bind<" + cast.format("int") + ">()",
                       "int (*GameCore::Bind<fastdelegate::DelegateMemento>())(int)"):
            self.assertEqual(classify_symbol(symbol)[0], "pending")

    def test_havok_script_runtime(self):
        for symbol in ("lua_gettop(lua_State*)", "hksi_lua_getfield(lua_State*, int, char const*)",
                       "hks_obj_type(HksObject const*)", "hkss_stringLength(char const*)",
                       "hks::UserData::getData()"):
            self.assertEqual(classify_symbol(symbol), ("library code", "Havok Script runtime"))
        for symbol in ("Lua::lua_gettop(lua_State*)", "GameCore::Lua::Utility::CallHook(lua_State*)",
                       "GameCore::Cache::Lua::IAiCityBuild::Register(lua_State*)",
                       "IGameEffects::Register(lua_State*)", "Serialization::Write(lua_State*)",
                       "lua_gettop(lua_State*, int)", "lua_callback(lua_State*)",
                       "hksi_lua_callback(lua_State*)", "hks_obj_save(HksObject const*)",
                       "hks::UserData::Save()", "lua_gettop(lua_State*)::$_0::operator()()"):
            self.assertEqual(classify_symbol(symbol)[0], "pending")
        aliases = [(1, "lua_gettop(lua_State*)"), (2, "Lua::Callback(lua_State*)")]
        self.assertEqual(classify(aliases)[0], "pending")

    def test_destructor_alias_listings(self):
        listings = Listings.__new__(Listings)
        first, second = b"    0x10: ret\n", b"    0x20: jmp 10\n"
        listings.data = first + second
        listings.index = {"0x10": (0, len(first)), "0x20": (len(first), len(second))}
        source = "// XP2 pending 0x10\n// XP2 pending 0x20\nA::~A() {\n    xp2::unimplemented(0x10);\n}"
        rendered = listings.render(source, "test.cpp")
        self.assertEqual(rendered.count("/* XP2 assembly"), 2)
        self.assertLess(rendered.index(first.decode()), rendered.index(second.decode()))
        self.assertEqual(listings.render(rendered, "test.cpp"), rendered)
        qualified = rendered.replace("xp2::unimplemented", "::xp2::unimplemented")
        self.assertEqual(listings.render(qualified, "test.cpp"), qualified)
        with self.assertRaises(ValueError):
            listings.render(source.replace("unimplemented(0x10)", "unimplemented(0x20)"), "test.cpp")


if __name__ == "__main__":
    unittest.main()
