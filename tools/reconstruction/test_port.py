import json
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest

if __package__:
    from . import port
else:
    import port


class PortTest(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.out = self.root / "stage"
        self.include = self.root / "generated"
        self.header = self.include / "GameCore/Row.hpp"
        self.header.parent.mkdir(parents=True)
        self.header.write_text("""namespace GameCore {
class Row {
    uint32 m_Index;
    // XP2 declaration 0x10
    void SetIndex(uint32 index);
};
}
""")
        (self.include / "XP2.hpp").write_text('#include "GameCore/Row.hpp"\n')
        source = b"// Linux XP2 RVA 0x10\nvoid Row::SetIndex(unsigned int value) { local = value; }"
        (self.root / "src").mkdir()
        (self.root / "src/row.cpp").write_bytes(source)
        self.ast = dict(file="src/row.cpp", start_byte=source.index(b"void"), end_byte=len(source),
                        body_start_byte=source.index(b"{"), body_end_byte=len(source),
                        simulation=[], body_simulation=[], const=False, static=False,
                        ref="", variadic=False, rva=16, params=[dict(name="value")])
        method = dict(name="SetIndex", decl="void SetIndex(uint32 index);",
                      params=[dict(name="index", type="uint32")], type="void",
                      static=False, volatile=False, const=False, linkage="symbol", rvas=[16])
        self.row = dict(rva="0x10", owner="GameCore::Row", method="SetIndex", signature="mechanical",
                        classification="needs_reconstruction", reasons=["owner:needs_reconstruction"],
                        ast=[self.ast], native=method,
                        records=[dict(status="implemented", implementation="GameCore::Row::SetIndex")])
        self.source = dict(name="local", offset_bits=32, canonical="unsigned int")
        field = dict(name="m_Index", decl="uint32 m_Index;", type="uint32",
                     kind="field", offset=4, static=False)
        self.cls = dict(owner="GameCore::Row", native=dict(members=[field]),
                        ast=[dict(fields=[self.source])])
        (self.root / "implementations.jsonl").write_text("")
        self.native = SimpleNamespace(raw={"0x10": [("symbol", 4)]},
                                      body=lambda _: ("mov DWORD PTR [rdi+0x4],esi", "ret"))
        (self.root / "summary.json").write_text('{"declarations_only":false,"ast_errors":0}')

    def run_stage(self, copies=1):
        (self.root / "classes.jsonl").write_text(json.dumps(self.cls))
        (self.root / "methods.jsonl").write_text((json.dumps(self.row) + "\n") * copies)
        return port.stage(self.root, self.include, self.out, self.native, self.root)

    def test_native_names_and_output_isolation(self):
        self.assertEqual(self.run_stage(), {"staged": 1})
        self.assertEqual((self.out / "src/GameCore/Row.cpp").read_text(),
                         '''#include "GameCore/Row.hpp"

// Linux XP2 RVA 0x10
void GameCore::Row::SetIndex(uint32 index) {
    this->m_Index = index;
}
''')
        with self.assertRaises(FileExistsError):
            self.run_stage()

    def test_duplicate(self):
        self.assertEqual(self.run_stage(2), {"duplicate-rva": 2})
        self.assertFalse((self.out / "src").exists())

    def test_rename_needs_matching_offset(self):
        self.source["offset_bits"] = 0
        self.assertEqual(self.run_stage(), {"unproven-field-rename": 1})

    def test_simulation(self):
        self.ast["body_simulation"] = ["Simulation::Helper"]
        self.assertEqual(self.run_stage(), {"simulation-dependency": 1})

    def test_header_decl(self):
        self.header.write_text(self.header.read_text().replace("uint32 index", "int index"))
        self.assertEqual(self.run_stage(), {"missing-header-method": 1})
        self.assertEqual(json.loads((self.out / "ports.jsonl").read_text())["status"], "skipped")

    def test_unlisted_header(self):
        (self.include / "XP2.hpp").write_text("#pragma once")
        self.assertEqual(self.run_stage(), {"missing-owner-header": 1})

    def test_game_protected(self):
        self.out = self.root / "game/unused"
        with self.assertRaisesRegex(ValueError, "staging directory"):
            self.run_stage()

    def test_unmapped_source(self):
        unmapped = dict(rva="0x20", record=None, classification="unverified", reasons=["no_native_method"])
        (self.root / "implementations.jsonl").write_text(json.dumps(unmapped))
        self.assertEqual(self.run_stage(), {"staged": 1, "no-native-method": 1})

    def test_stale_range(self):
        self.ast["body_start_byte"] = None
        self.assertEqual(self.run_stage(), {"invalid-source-range": 1})

    def test_extra_side_effect(self):
        self.native.body = lambda _: ("mov DWORD PTR [rdi+0x4],esi", "call f", "ret")
        self.assertEqual(self.run_stage(), {"no-unique-field-witness": 1})

    def test_ambiguous_field(self):
        fields = self.cls["native"]["members"]
        fields.append(dict(fields[0], name="other"))
        self.assertEqual(self.run_stage(), {"no-unique-field-witness": 1})

    def test_bitfield(self):
        field = dict(type="bool", bit_size=1, offset=192, bit_offset=7)
        code = ("mov al,BYTE PTR [rdi+0xc0]", "and al,0xfe", "or al,sil",
                "mov BYTE PTR [rdi+0xc0],al", "ret")
        self.assertTrue(port.field_access(field, code, True))
        field["bit_offset"] = 6
        self.assertFalse(port.field_access(field, code, True))

    def test_bool_store(self):
        method = dict(type="void", static=False, const=False)
        self.source.update(canonical="bool")
        self.cls["native"]["members"][0].update(type="bool")
        code = ("mov BYTE PTR [rdi+0x4],0x0", "ret")
        self.assertEqual(port.witness(method, self.cls, code, "local = false;", [], [])[0],
                         "this->m_Index = false;")
        with self.assertRaisesRegex(port.Skip, "no-unique-field-witness"):
            port.witness(method, self.cls, code, "local = true;", [], [])

    def test_literal(self):
        method, code = dict(type="bool"), ("mov al,0x1", "ret")
        self.assertEqual(port.witness(method, {}, code, "return true;", [], []), ("return true;", None))
        with self.assertRaisesRegex(port.Skip, "literal-disagrees"):
            port.witness(method, {}, code, "return false;", [], [])


if __name__ == "__main__":
    unittest.main()
