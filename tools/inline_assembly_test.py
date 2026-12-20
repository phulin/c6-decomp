import unittest

from inline_assembly import Listings


class RetainedAssembly(unittest.TestCase):
    def setUp(self):
        self.listings = Listings.__new__(Listings)
        self.listings.data = b"    0x10: ret\n"
        self.listings.index = {"0x10": (0, len(self.listings.data))}
        self.body = "// Linux XP2 RVA 0x10\nvoid f() {\n    run();\n}\n"

    def test_partial(self):
        seen = set()
        rendered = self.listings.render(self.body, "test", {"0x10"}, seen)
        self.assertEqual(seen, {"0x10"})
        self.assertIn("    0x10: ret\n    */\n    run();", rendered)
        self.assertEqual(rendered, self.listings.render(rendered.replace("ret", "nop"), "test", {"0x10"}))
        with self.assertRaises(ValueError):
            self.listings.render(rendered, "test", {"0x10"}, seen)
        with self.assertRaises(ValueError):
            self.listings.render(rendered, "test")

    def test_pending(self):
        stub = "// XP2 pending 0x10\nvoid f() {\n    xp2::unimplemented(0x10);\n}\n"
        self.assertIn("    0x10: ret", self.listings.render(stub, "test"))
        with self.assertRaises(ValueError):
            self.listings.render(stub.replace("unimplemented(0x10)", "unimplemented(0x11)"), "test")

    def test_defaulted_destructor_partial(self):
        source = ("// Linux XP2 RVA 0x10\n"
                  "GameCore::Outer::Thing::~Thing() = default;\n")
        rendered = self.listings.render(source, "test", {"0x10"})
        self.assertTrue(rendered.startswith(source + "    /* XP2 assembly\n"))
        self.assertEqual(rendered, self.listings.render(rendered, "test", {"0x10"}))

    def test_defaulted_destructor_pair(self):
        chunks = [b"    0x10: ret\n", b"    0x20: nop\n"]
        data, index = b"", {}
        for address, chunk in zip(("0x10", "0x20"), chunks):
            index[address] = (len(data), len(chunk))
            data += chunk
        self.listings.data, self.listings.index = data, index
        source = ("// Linux XP2 RVA 0x10\n// Linux XP2 RVA 0x20\n"
                  "Outer::Thing::~Thing() = default;\n")
        partials = {"0x10": "GameCore::Outer::Thing::~Thing",
                    "0x20": "GameCore::Outer::Thing::~Thing"}
        rendered = self.listings.render(source, "test", partials)
        self.assertLess(rendered.index("0x10: ret"), rendered.index("0x20: nop"))
        self.assertEqual(rendered, self.listings.render(rendered, "test", partials))

    def test_defaulted_destructor_rejects_wrong_qualified_owner(self):
        source = ("// Linux XP2 RVA 0x10\n"
                  "GameCore::Target::Thing::~Thing() = default;\n")
        partials = {"0x10": "GameCore::Other::Thing::~Thing"}
        with self.assertRaises(ValueError):
            self.listings.render(source, "test", partials)

    def test_defaulted_destructor_rejects_non_partial_listing(self):
        source = ("// Linux XP2 RVA 0x20\nThing::~Thing() = default;\n"
                  "    /* XP2 assembly\n    0x20: nop\n    */\n")
        with self.assertRaises(ValueError):
            self.listings.render(source, "test", {"0x10"})

    def test_defaulted_destructor_rejects_duplicate_partial_rva(self):
        source = ("// Linux XP2 RVA 0x10\n// Linux XP2 RVA 0x10\n"
                  "Thing::~Thing() = default;\n")
        with self.assertRaises(ValueError):
            self.listings.render(source, "test", {"0x10"})


if __name__ == "__main__":
    unittest.main()
