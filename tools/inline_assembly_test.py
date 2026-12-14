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


if __name__ == "__main__":
    unittest.main()
