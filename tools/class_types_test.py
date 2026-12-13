"""Offline fixture for the LLVM 18 reader. Requires clang++-18 and llvm-config-18."""

import json
from pathlib import Path
import subprocess
import tempfile
import unittest


SOURCE = Path(__file__).with_name("class_types.cpp")


class ClassTypesTest(unittest.TestCase):
    def test_two_compilation_units(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory)
            reader = path / "class_types"
            flags = subprocess.check_output(
                ["llvm-config-18", "--cxxflags", "--ldflags", "--libs", "--system-libs"], text=True)
            subprocess.run(["c++", SOURCE, *flags.split(), "-std=c++20", "-o", reader], check=True)
            (path / "fixture.h").write_text("""
namespace Sample {
enum class State : int { cold = -2, warm = 5 };
struct Opaque;
struct Base { virtual int read(int) const = 0; };
class Example : public Base {
public:
    using Word = unsigned int;
    struct Nested { int value; };
    enum Color { red, green };
    int read(int) const override;
    static int read();
private:
    Word counters[3];
    Nested nested;
    Opaque *opaque;
    int (*callback)(int);
};
}
""")
            (path / "first.cpp").write_text("""
#include "fixture.h"
int Sample::Example::read(int index) const { return counters[index]; }
Sample::State state;
""")
            (path / "second.cpp").write_text("""
#include "fixture.h"
int Sample::Example::read() { return 42; }
Sample::Example other;
""")
            subprocess.run(["clang++-18", "-g", "-gdwarf-4", "-fstandalone-debug",
                            "-shared", "-fPIC", "first.cpp", "second.cpp", "-o", "fixture.so"],
                           cwd=path, check=True)
            result = subprocess.check_output([reader, "fixture.so", "--namespace", "Sample",
                                              "--incomplete", "forward.jsonl", "--enums", "enums.jsonl"],
                                             cwd=path, text=True)
            records = [json.loads(line) for line in result.splitlines()]
            by_name = {c["name"]: c for c in records}
            self.assertEqual(len(by_name), len(records))
            self.assertIn("Sample::Example::Nested", by_name)
            example = by_name["Sample::Example"]
            self.assertGreaterEqual(example["copies"], 2)
            self.assertEqual(example["bases"][0]["decl"], "public Sample::Base")
            members = example["members"]
            methods = [m for m in members if m["name"] == "read"]
            self.assertEqual(len(methods), 2)
            self.assertEqual(len({m["rva"] for m in methods}), 2)
            self.assertTrue(all(m["linkage"] and m["definitions"] for m in methods))
            instance = next(m for m in methods if not m["static"])
            self.assertEqual(instance["slot"], 0)
            self.assertTrue(instance["const"])
            self.assertEqual(instance["params"], [{"type": "int", "name": "index"}])
            fields = {m["name"]: m for m in members if m["kind"] == "field"}
            self.assertEqual(fields["counters"]["access"], "private")
            self.assertEqual(fields["counters"]["decl"], "Sample::Example::Word counters[3];")
            self.assertLess(fields["counters"]["offset"], fields["nested"]["offset"])
            self.assertIn("callback)(int)", fields["callback"]["decl"])
            self.assertIn("cold = -2", json.loads((path / "enums.jsonl").read_text())["decl"])
            forward = json.loads((path / "forward.jsonl").read_text())
            self.assertEqual(forward["name"], "Sample::Opaque")
            self.assertTrue(forward["incomplete"])
            self.assertNotIn("size", forward)


if __name__ == "__main__":
    unittest.main()
