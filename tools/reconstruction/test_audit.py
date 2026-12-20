"""Focused checks: python3 -B tools/reconstruction/test_audit.py."""
import json
import tempfile
import unittest
from pathlib import Path

import audit


class AuditTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.path = Path(temp.name)
        self.args = audit.parser().parse_args([
            "--ast", temp.name, "--classes", temp.name, "--graph", temp.name,
            "--records", str(self.path / "docs/functions"), "--out", str(self.path / "report"),
            "--require-owner", "X"])
        self.method = dict(kind="method", name="F", line=1, params=[dict(type="uint32")],
                           type="int", decl="int F(uint32) const;", const=True, rvas=[16, 32])
        self.fn = dict(name="F", kind="method", owner="X", file="include/X.hpp", start_byte=12,
                       result="int", params=[dict(type="uint32")], canonical="int(unsigned int) const",
                       static=False, const=True, volatile=False, virtual=False, variadic=False, ref="")
        self.field = dict(kind="field", static=False, name="data", type="int", offset=0)
        self.native = dict(name="X", size=4, bases=[], members=[self.method, self.field])
        self.cls = dict(name="X", size=4, bases=[], fields=[dict(name="data", type="int", offset_bits=0)])
        self.write("methods.tsv", "rva\towner\tmethod\tline\tstatus\tdeclaration\n" +
                   "".join(f"0x{i}\tX\tF\t1\timplemented\tint F(uint32) const;\n" for i in (10, 20)))
        self.write("docs/functions/doc.tsv", "rva\timplementation\tstatus\tlimits\n"
                   "0x10\tX::F\tpartial\tstub\n0x20\tX::F\timplemented\t-\n"
                   "0x30\tFree\timplemented\t-\n")
        self.write("include/X.hpp", "// Linux XP2 RVA 0x10 0x20 0x30\n// XP2 declaration 0x40\n")
        self.write("symbols.tsv", "rva\tsymbol\n0x10\tX::F\n0x10\talias\n0x30\tFree\n")
        self.facts("functions", dict(self.fn, rva=16), dict(self.fn, rva=32))
        self.facts("diagnostics")

    def write(self, path, data):
        file = self.path / path
        file.parent.mkdir(exist_ok=True, parents=True)
        file.write_text(data)

    def facts(self, name, *facts):
        self.write(name + ".jsonl", "".join(json.dumps(f) + "\n" for f in facts))

    def check(self):
        self.facts("classes", self.cls)
        self.facts("types", self.native)
        return audit.audit(self.args)

    def result(self, name):
        return list(audit.rows(self.args.out / (name + ".jsonl")))

    def test_abi_addresses_and_unbound_record(self):
        summary = self.check()
        self.assertEqual(summary["failed_owners"], [])
        self.assertEqual(summary["declarations"], {"exact": 2})
        self.assertEqual(summary["implementations"], {"exact": 2, "missing": 1})
        self.assertEqual(summary["behavior"], "not assessed")
        self.assertEqual(summary["source_addresses"], 3)
        self.assertEqual(summary["source_without_ast"], 1)
        first, second, free = self.result("implementations")
        self.assertEqual(first["record"]["status"], "partial")
        self.assertEqual(first["symbols"], ["X::F", "alias"])
        self.assertEqual(second["rva"], "0x20")
        self.assertIn("no_native_method", free["reasons"])

    def test_shared_template_is_evidence_only(self):
        self.write("include/X.hpp", "// Linux XP2 template X.F\n")
        self.write("docs/templates/t/archetypes.tsv",
                   "archetype\toperation\tcount\texample\nA\tX.F\t2\t0x10\n")
        self.write("docs/templates/t/addresses.tsv", "rva\tarchetype\n0x10\tA\n0x20\tA\n")
        self.facts("functions", dict(self.fn, operation="X.F", rva=None),
                   dict(self.fn, operation="X.F", name="F<T>", rva=None))
        result = self.check()
        self.assertEqual(result["marker_problems"], [])
        self.assertEqual(result["methods"], {"unverified": 2})
        self.assertEqual(result["signature"], {"unverified": 2})
        self.assertEqual(result["source_without_ast"], 0)
        self.assertEqual(result["failed_owners"], ["X"])

    def test_missing_address_uses_declaration(self):
        self.method.pop("rvas")
        self.write("methods.tsv", "rva\towner\tmethod\tline\tstatus\tdeclaration\n"
                   "\tX\tF\t1\tno-body\tint F(uint32) const;\n")
        self.facts("functions")
        self.facts("declarations", dict(self.fn, rva=None))
        self.assertEqual(self.check()["no_body"], {"exact": 1})
        self.assertEqual(self.result("methods")[0]["ast"], [])

    def test_shape_layout_and_signature_are_independent(self):
        self.cls["fields"][0].update(offset_bits=8)
        self.assertEqual(self.check()["failed_owners"], ["X"])
        c, = self.result("classes")
        self.assertEqual((c["shape"], c["layout"]), ("exact", "mismatch"))
        self.assertEqual(self.result("methods")[0]["signature"], "exact")
        self.cls["fields"][0].update(name="renamed", offset_bits=0)
        self.assertEqual(self.check()["shape"], {"mismatch": 1})
        self.cls["simulation"] = ["Simulation::State"]
        self.assertEqual(self.check()["methods"], {"synthetic": 2})

    def test_order_and_base_offset(self):
        native = dict(size=8, bases=[dict(name="B", decl="public B", access="public", offset=0)],
                      members=[self.field, dict(self.field, name="other", offset=4)])
        record = dict(size=8, bases=[dict(type="B", access="public", virtual=False)],
                      fields=[dict(name="other", type="int", offset_bits=0),
                              dict(name="data", type="int", offset_bits=32)])
        self.assertEqual(audit.shape(native, record)[:2], ("mismatch", "unverified"))
        record["bases"][0].update(type="C", offset_bits=0)
        self.assertIn("type:bases[0]", audit.shape(native, record)[2])

    def test_signature(self):
        for key, value in dict(static=True, const=False, volatile=True, virtual=True, variadic=True,
                               ref="&", owner="Y", name="G", result="unsigned", params=[]).items():
            with self.subTest(key=key):
                fn = dict(self.fn, **{key: value})
                self.assertEqual(audit.signature("X", self.method, fn)[0], "mismatch")
        fn = dict(self.fn, params=[dict(type="std::uint32_t")])
        self.assertEqual(audit.signature("X", self.method, fn)[0], "mechanical")
        self.assertEqual(audit.fixed_width("uint32"), "unsigned int")
        self.assertEqual(audit.fixed_width("Other::uint32"), "Other::uint32")
        self.assertEqual(audit.compare("X", self.method, [fn, self.fn], True)[0], "exact")
        self.assertEqual(audit.compare("X", self.method, [fn, self.fn])[0], "ambiguous")

    def test_missing_and_multiple_tags(self):
        self.facts("functions", dict(self.fn, rva=16), dict(self.fn, rva=16, start_byte=200),
                   dict(self.fn, rva=64))
        summary = self.check()
        self.assertEqual(summary["methods"], {"ambiguous": 1, "missing": 1})
        self.assertEqual(summary["tags_without_record"], {"unverified": 1})
        self.assertEqual(summary["failed_owners"], ["X"])

    def test_declaration_spelling_evidence(self):
        self.facts("aliases", dict(name="A<X>", type="B<X, Y>"),
                   dict(name="C<X>", type="D"), dict(name="C<X>", type="E"))
        aliases = self.path / "aliases.jsonl"
        evidence = audit.DeclarationTypes(self.path, aliases)
        self.assertFalse(evidence.matches("std::__1::string", "std::string"))
        self.assertTrue(evidence.matches("A<X> &", "B<X,Y> &"))
        self.assertFalse(evidence.matches("A<X> &", "B<X,Y> &&"))
        self.assertFalse(evidence.matches("C<X>", "D"))
        self.facts("namespaces", dict(name="std::__1", inline=True))
        evidence = audit.DeclarationTypes(self.path, aliases)
        self.assertTrue(evidence.matches("const std::__1::vector<Types::X> &",
                                         "const std::vector< ::Types::X> &"))
        self.assertFalse(evidence.matches("std::MSVC2012::hash<int>", "std::hash<int>"))
        self.assertFalse(evidence.matches("Other::std::__1::string", "Other::std::string"))
        m = dict(self.method, type="std::__1::string")
        fn = dict(self.fn, result="std::string")
        self.assertEqual(audit.signature("X", m, fn, evidence)[0], "mechanical")
        self.assertEqual(audit.signature("X", m, fn)[0], "mismatch")

    def test_conversion_marker(self):
        marked = [("Coord", "operator const type-parameter-0-0*", "conversion")]
        self.assertTrue(audit.template_marker("Coord<int>", "operator const int*", marked))
        self.assertFalse(audit.template_marker("Coord<long>", "operator const int*", marked))
        self.assertFalse(audit.template_marker("Coord<int>", "operator int*", marked))

    def test_artificial_and_template_declarations(self):
        self.args.declarations_only = True
        self.facts("functions")
        self.facts("declarations", dict(self.fn, params=[], declaration_rvas=[16]),
                   dict(self.fn, params=[dict(type="X")]))
        self.assertEqual(self.check()["signature"], {"mismatch": 1, "ambiguous": 1})
        self.method["artificial"] = True
        self.assertEqual(self.check()["signature"], {"compiler_generated": 2})
        self.method.pop("artificial")
        self.method["name"] = "F<int>"
        self.write("methods.tsv", (self.path / "methods.tsv").read_text().replace(
            "\tF\t", "\tF<int>\t"))
        summary = self.check()
        self.assertEqual(summary["signature"], {"template_instance": 1, "missing": 1})
        self.assertEqual(summary["failed_owners"], ["X"])
        self.args.declarations_only = False
        self.assertEqual(self.check()["signature"], {"missing": 2})

    def test_generated_and_diagnostics(self):
        self.args.declarations_only = True
        self.facts("functions")
        self.facts("declarations", dict(self.fn, rva=None))
        self.assertEqual(self.check()["methods"], {"exact": 2})
        self.facts("diagnostics", dict(severity=3))
        self.assertEqual(self.check()["failed_owners"], ["X"])

    def test_template_and_body_dependency(self):
        errors = ["owner"]
        self.assertEqual(audit.classify("mismatch", errors, [self.fn], "X<int>", "F", "exact"),
                         "unverified")
        self.facts("functions", dict(self.fn, rva=16, body_simulation=["Simulation::Turn"]))
        self.assertEqual(self.check()["methods"]["synthetic"], 1)


if __name__ == "__main__":
    unittest.main()
