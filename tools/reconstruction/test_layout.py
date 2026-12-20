import io
import unittest

import layout


DUMP = """
*** Dumping AST Record Layout
         0 | class X
         0 |   class A (primary base)
         0 |     (A vtable pointer)
         8 |     long x
        16 |   struct B (base) (empty)
    16:0-0 |   _Bool enabled
    16:1-7 |   unsigned int code
        24 |   class V (virtual base)
           | [sizeof=32, dsize=32, align=8,
           |  nvsize=24, nvalign=8]
"""


class LayoutTest(unittest.TestCase):
    def setUp(self):
        self.actual = layout.layouts(io.StringIO(DUMP), {"X"})["X"]
        self.native = dict(name="X", size=32, bases=[
            dict(name="B", decl="public B", offset=16),
            dict(name="A", decl="public A", offset=0)],
            members=[dict(name="enabled", type="bool", kind="field", offset=16,
                          bit_size=1, bit_offset=7),
                     dict(name="code", type="unsigned int", kind="field", offset=16,
                          bit_size=7, bit_offset=24),
                     dict(name="constant", kind="field", static=True)])

    def test_primary_reordering_and_bitfields(self):
        result = layout.check(self.native, self.actual)
        self.assertEqual(result["status"], "exact")
        self.assertEqual(self.actual["fields"][1]["bits"], 129)
        self.assertEqual(result["bases"][0]["measured"]["bits"], 128)

    def test_multiple_layout_errors(self):
        self.native["size"] = 40
        self.native["bases"][0]["offset"] = 8
        self.native["members"][1]["data_bit_offset"] = 140
        result = layout.check(self.native, self.actual)
        self.assertEqual(result["status"], "mismatch")
        self.assertEqual(result["mismatches"], ["size", "base B offset", "field[1] code offset"])

    def test_virtual_base_expression(self):
        self.native["bases"].append(dict(name="V", decl="public virtual V"))
        result = layout.check(self.native, self.actual)
        self.assertEqual(result["status"], "unverified")
        self.assertEqual(result["bases"][2]["measured"]["bits"], 192)

    def test_alias_pairing(self):
        self.native["bases"][0]["name"] = "Other"
        self.assertEqual(layout.check(self.native, self.actual)["status"], "unverified")
        self.native["bases"].pop()
        self.actual["bases"].pop(0)
        result = layout.check(self.native, self.actual)
        self.assertEqual(result["bases"][0]["pairing"], "sole_nonvirtual")
        self.assertEqual(result["status"], "exact")

    def test_missing_measurement(self):
        self.assertEqual(layout.check(self.native, None)["status"], "unverified")
        self.assertFalse(layout.addressable("(anonymous class in File.h:4)"))


if __name__ == "__main__":
    unittest.main()
