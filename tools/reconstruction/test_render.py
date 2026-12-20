"""Small class_types fixtures for the declaration renderer."""
import unittest

if __package__:
    from .render import render
else:
    from render import render


def member(kind, name, decl, access="public", **kwargs):
    return dict(kind=kind, name=name, decl=decl, access=access, **kwargs)


def record(name, *members, kind="class", **kwargs):
    return dict(name=name, short_name=name.rsplit("::", 1)[-1], kind=kind,
                members=members, **kwargs)


class RenderTest(unittest.TestCase):
    def setUp(self):
        self.problems = []

    def draw(self, root, *children):
        return render(root, {r["name"]: r for r in (root, *children)}, self.problems)

    def test_access_virtual_order_and_artificials(self):
        root = record("A::B",
                      member("field", "_vptr$B", "int (** _vptr$B)();", artificial=True),
                      member("method", "~B", "virtual ~B();", artificial=True, rva=12),
                      member("method", "F", "virtual int F() const = 0;", rvas=[15, 20], rva=15),
                      member("field", "n", "int n[3];", "private"),
                      member("field", "b", "bool b : 1;", "protected"),
                      member("method", "F", "virtual int F(int (*fn)());"),
                      bases=[{"decl": "public virtual A::I"}])
        self.assertEqual(self.draw(root), """class B : public virtual A::I {
    int n[3];
protected:
    bool b : 1;
public:
    // XP2 declaration 0xf
    // XP2 declaration 0x14
    virtual int F() const = 0;
    virtual int F(int (*fn)());
};""")
        self.assertFalse(self.problems)

    def test_nested_and_anonymous(self):
        root = record("A::B",
                      member("nested", "C", "struct C;", qualified="A::B::C"),
                      member("field", "", "union /* anonymous */;"),
                      member("nested", "", "union (anonymous);", qualified="A::B::(anonymous)"),
                      template_decl="template<class T>")
        child = record("A::B::C", member("typedef", "Alias", "using Alias = T;"), kind="struct")
        anon = record("A::B::(anonymous)", member("field", "v", "C v;"), kind="union")
        result = self.draw(root, child, anon)
        self.assertIn("template<class T>\nclass B {", result)
        self.assertIn("struct C {\n        using Alias = T;\n    };", result)
        self.assertIn("union {\n        C v;\n    };", result)
        self.assertNotIn("anonymous", result)
        self.assertFalse(self.problems)

    def test_unsigned_anonymous_enum(self):
        root = record("A", member("enum", "", "enum class  : uint { INVALID = -1, };"))
        self.assertIn("enum : uint { INVALID = static_cast<uint>(-1), };", self.draw(root))

    def test_missing_child_keeps_forward(self):
        root = record("A", member("nested", "B", "class B;", qualified="A::B"))
        self.assertIn("class B;", self.draw(root))
        self.assertEqual(self.problems, [{"name": "A", "reason": "missing nested definition A::B"}])

    def test_conversions_and_less_than(self):
        root = record("A",
                      member("method", "operator Box", "operator Box() const;", type="N::Box<int>"),
                      member("method", "operator<", "bool operator<(const A &) const;"))
        result = self.draw(root)
        self.assertIn("operator N::Box<int>() const;", result)
        self.assertIn("bool operator<(const A &) const;", result)
        self.assertFalse(self.problems)

    def test_infer_from_instances(self):
        root = record("A",
                      member("method", "F<int>", "int F<int>(int x, int y);", rva=1),
                      member("method", "F<B<X, Y> >", "B<X, Y> F<B<X, Y> >(B<X, Y> x, int y);", rva=2))
        result = self.draw(root)
        self.assertIn("template<class MethodT0>\n    MethodT0 F(MethodT0 x, int y);", result)
        self.assertEqual(result.count("XP2 declaration"), 2)
        self.assertFalse(self.problems)

    def test_template_ctor(self):
        root = record("A", member("method", "A<int>", "void A<int>(const Box<int> & other);"))
        self.assertIn("A(const Box<MethodT0> & other);", self.draw(root))
        self.assertIn("ambiguous", self.problems[0]["reason"])

    def test_unresolved_templates_retain_evidence(self):
        root = record("A",
                      member("method", "F<int>", "void F<int>(double);"),
                      member("method", "F<char>", "int F<char>();"))
        result = self.draw(root)
        self.assertIn("void F<int>(double);", result)
        self.assertIn("int F<char>();", result)
        self.assertIn("unresolved", self.problems[0]["reason"])


if __name__ == "__main__":
    unittest.main()
