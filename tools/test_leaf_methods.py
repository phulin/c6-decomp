import unittest

from leaf_methods import translate


class LeafMethods(unittest.TestCase):
    field = dict(kind="field", name="m_count", offset=8, type="int", decl="int m_count;", static=False)
    owner = dict(members=[field])
    getter = dict(type="int", const=True, params=[])
    setter = dict(type="void", const=False, params=[dict(type="int", name="count")])

    def test_exact_access(self):
        get = ("mov eax,DWORD PTR [rdi+0x8]", "ret")
        put = ("mov DWORD PTR [rdi+0x8],esi", "ret")
        self.assertEqual(translate(self.owner, self.getter, get, set()), ("return m_count;", self.field))
        self.assertEqual(translate(self.owner, self.setter, put, set()), ("this->m_count = count;", self.field))
        self.assertIsNone(translate(dict(members=[self.field, self.field]), self.getter, get, set()))
        self.assertIsNone(translate(self.owner, dict(self.getter, type="unsigned int"), get, set()))
        self.assertIsNone(translate(self.owner, self.setter, ("mov DWORD PTR [rdi+0x8],edx", "ret"), set()))

    def test_reject_inexact_load(self):
        for op in ("mov eax,DWORD PTR [rsi+0x8]", "mov eax,DWORD PTR [rdi+0xc]",
                   "mov al,BYTE PTR [rdi+0x8]", "mov eax,DWORD PTR [rdi+rax*4+0x8]"):
            self.assertIsNone(translate(self.owner, self.getter, (op, "ret"), set()), op)

    def test_full_extent_and_return_type(self):
        for code in (("ret",), ("mov al,0x1", "ret"), ("xor eax,eax", "ret", "nop"),
                     ("mov eax,DWORD PTR [rdi+0x8]", "call 1", "ret")):
            self.assertIsNone(translate(self.owner, self.getter, code, set()), code)


if __name__ == "__main__":
    unittest.main()
