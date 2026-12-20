"""Focused tests for grouping XP2 instantiated class records."""
import unittest

if __package__:
    from .templates import canonicalize
else:
    from templates import canonicalize


def parameter(name, ty, kind="type"):
    return dict(kind="template", type=ty, name=name, parameter_kind=kind)


def field(name, ty):
    return dict(kind="field", name=name, type=ty, decl=f"{ty} {name};")


def record(name, *members):
    return dict(name=name, kind="class", bases=[], members=list(members))


class TemplateTest(unittest.TestCase):
    def test_payload_and_unrelated_int(self):
        plain = record("FAutoVariableBase")
        rows = [plain]
        for index, (spelling, ty) in enumerate([("int", "int"), ("Alias", "A::List<B, C>")]):
            row = record(f"FAutoVariable<{spelling}>", parameter("ObjectType", ty),
                         field("value", ty), field("count", "int"),
                         dict(kind="method", name="get", decl=f"{ty} get();", type=ty,
                              params=[], rva=100 + index))
            row["bases"] = [dict(name="FAutoVariableBase", decl="public FAutoVariableBase")]
            rows.append(row)
        result, issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(result[0], plain)
        self.assertEqual(len(result), 2)
        generic = result[1]
        self.assertEqual(generic["template_decl"], "template<class ObjectType>")
        self.assertEqual(generic["instances"], [r["name"] for r in rows[1:]])
        self.assertEqual([m["decl"] for m in generic["members"]],
                         ["ObjectType value;", "int count;", "ObjectType get();"])
        self.assertEqual(generic["members"][-1]["rvas"], [100, 101])
        self.assertEqual(rows[1]["members"][1]["type"], "int")

    def test_nested_owner_and_dependent_typename(self):
        rows = []
        for ty, n in [("Map<B, C>", 3), ("Y", 4)]:
            owner = f"Q::Outer<{ty}, {n}>"
            child = owner + "::Entry"
            rows.append(record(owner, parameter("T", ty), parameter("N", "unsigned int", "value"),
                               dict(kind="nested", name="Entry", qualified=child, decl="class Entry;"),
                               field("item", child)))
            rows.append(record(child, dict(kind="field", name="values", type=f"{ty}[{n}]",
                                           decl=f"{ty} values[{n}];"),
                               field("it", f"Vector<{ty}>::iterator")))
        (outer, child), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(outer["template_decl"], "template<class T, unsigned int N>")
        self.assertEqual(outer["members"][0]["qualified"], "Q::Outer::Entry")
        self.assertEqual(outer["members"][1]["type"], "Outer::Entry")
        self.assertEqual(child["name"], "Q::Outer::Entry")
        self.assertEqual(child["template_decl"], "")
        self.assertEqual(child["members"][0]["decl"], "T values[N];")
        self.assertEqual(child["members"][1]["type"], "typename Vector<T>::iterator")

    def test_allocator_iterator_bases(self):
        owner = "Types::CustomIterableBlockAllocator<X>"
        aliases = []
        for name in ("iterator", "const_iterator"):
            ty = f"{owner}::iterator_mixin<{owner}::{name}_base>"
            aliases.append(dict(kind="typedef", name=name, type=ty, decl=f"using {name} = {ty};"))
        (result,), _ = canonicalize([record(owner, parameter("T", "X"), *aliases)])
        self.assertEqual([m["decl"] for m in result["members"] if m["kind"] == "nested"],
                         ["class iterator_base;", "class const_iterator_base;"])

    def test_nested_template(self):
        outer = record("Allocator<X>", parameter("T", "X"))
        child = record("Allocator<X>::rebind<Y>", parameter("U", "Y"), field("a", "X"), field("b", "Y"))
        (_, generic), issues = canonicalize([outer, child])
        self.assertTrue(issues)
        self.assertEqual(generic["template_decl"], "template<class U>")
        self.assertEqual([m["type"] for m in generic["members"]], ["T", "U"])

    def test_function_pointer_parameter(self):
        rows = [record(f"Index<{ty}, &get{ty}>", parameter("C", ty),
                       parameter("F", f"const {ty} &(*)()", "value")) for ty in ("A", "B")]
        (index,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(index["template_decl"], "template<class C, const C &(*F)()>")

    def test_function_pointer_inside_declarator(self):
        rows = [record("Store<int>", parameter("T", "int"), field("ptr", "int *")),
                record("Store<void (*)(int, int)>", parameter("T", "void (*)(int, int)"),
                       dict(kind="field", name="ptr", type="void (**)(int, int)",
                            decl="void (** ptr)(int, int);"))]
        (store,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(store["members"][0]["decl"], "T * ptr;")

    def test_reconcile_declarator_names(self):
        rows = []
        for index, ty in enumerate(("A", "B")):
            label = "func" if index else ""
            cb = f"void ({ty}::*)()"
            decl = cb.replace("*)", "* func)") if label else cb
            rows.append(record(f"Box<{ty}>", parameter("T", ty),
                               dict(kind="method", name="Bind", type="void", rva=10 + index,
                                    params=[dict(type=cb, name=label)], decl=f"void Bind({decl}, ...);")))
        (box,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(box["members"][0]["decl"], "void Bind(void (T::* func)(), ...);")
        self.assertEqual(box["members"][0]["rvas"], [10, 11])

    def test_pointer_assignment_and_result(self):
        rows = []
        for index, ty in enumerate(("A", "int (*)(int)")):
            owner = f"Ptr<{ty}>"
            arg = "int (** ptr)(int)" if index else "A * ptr"
            result = "int (** get())(int)" if index else "A * get()"
            abstract = "int (**)(int)" if index else "A *"
            rows.append(record(owner, parameter("T", ty),
                               dict(kind="method", name="operator=", type=owner + " &", rva=20 + index,
                                    params=[dict(type=abstract, name="ptr")],
                                    decl=f"{owner} & operator=({arg});"),
                               dict(kind="method", name="get", type=abstract, params=[], decl=result + ";")))
        (ptr,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual([m["decl"] for m in ptr["members"]], ["Ptr & operator=(T * ptr);", "T * get();"])
        self.assertEqual(ptr["members"][0]["rvas"], [20, 21])
        rows[1]["members"][2]["decl"] = "int (** get())(float);"
        (_,), issues = canonicalize(rows)
        self.assertTrue(any("get omitted" in i["reason"] for i in issues))

    def test_redundant_const(self):
        rows = [record(f"Data<{ty}>", parameter("T", ty),
                       dict(kind="method", name="get", type="const A &", params=[],
                            decl="const A & get();")) for ty in ("A", "const A")]
        (data,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(data["members"][0]["decl"], "const T & get();")

    def test_member_pointer_result(self):
        rows = []
        for ty in ("A", "B"):
            ptr = f"void (X::*)({ty})"
            rows.append(record(f"Closure<{ptr}>", parameter("F", ptr),
                               dict(kind="method", name="get", type=ptr, const=True,
                                    params=[], decl=f"void (X::* get() const)({ty});")))
        (closure,), issues = canonicalize(rows)
        self.assertFalse(issues)
        self.assertEqual(closure["members"][0]["decl"], "F get() const;")

    def test_conflicting_layouts(self):
        rows = [record("Box<A>", parameter("T", "A"), field("x", "A")),
                record("Box<B>", parameter("T", "B"), field("x", "int"))]
        result, issues = canonicalize(rows)
        self.assertFalse(result)
        self.assertIn("omitted 2 instances", issues[0]["reason"])
        rows[1]["members"].pop()
        result, issues = canonicalize(rows)
        self.assertFalse(result)
        self.assertIn("inconsistent non-static fields", issues[0]["reason"])

    def test_inline_extent_validated(self):
        row = record("Types::LinearAlloc::DefaultInlineStatic<Node, 4, Pool>",
                     parameter("T", "Node"), parameter("BUFFER_ELEMENTS", "unsigned int", "value"),
                     parameter("STATIC_ALLOC", "Pool"),
                     dict(kind="field", name="m_aInlineBuffer", type="byte[32]",
                          decl="byte m_aInlineBuffer[32];"))
        row["size"] = 32
        node = dict(record("Node"), size=4)
        (_, generic), issues = canonicalize([node, row])
        self.assertIn("[sizeof(T) * BUFFER_ELEMENTS + 16]", generic["members"][0]["decl"])
        node["size"] = 8
        result, issues = canonicalize([node, row])
        self.assertEqual(result, [node])
        self.assertTrue(any("unexpected inline allocation size" in i["reason"] for i in issues))

    def test_signal_pack(self):
        rows = []
        for args in [[], ["int", "int"]]:
            sig = "bool (" + ", ".join(args) + ")"
            rows.append(record("GameCore::Message::SignalBase::ProtoSignal<" + sig + ", C>",
                               parameter("", sig), parameter("", "C"),
                               dict(kind="method", name="Dispatch", type="bool",
                                    params=[dict(name="args", type=ty) for ty in args],
                                    decl="bool Dispatch(" + ", ".join(args) + ");")))
        (signal,), issues = canonicalize(rows)
        self.assertEqual(signal["template_suffix"], "<Return(Args...), Arg1>")
        self.assertEqual(signal["template_forward"], "template<class, class> class ProtoSignal;")
        self.assertEqual([m["decl"] for m in signal["members"]], ["bool Dispatch(Args...);"])
        rows[1]["members"][-1]["params"][0]["type"] = "float"
        result, issues = canonicalize(rows)
        self.assertFalse(result)
        self.assertTrue(any("disagree" in i["reason"] for i in issues))

    def test_alias_before_inference(self):
        rows = [record(f"Queue<{t}>", parameter("T", t),
                       dict(kind="typedef", name="Storage", type=f"Inline<{t}>",
                            decl=f"using Storage = Inline<{t}>;")) for t in ("A", "B")]
        aliases = [dict(name=f"Inline<{t}>", type=f"Vec<{t}, Alloc<{t}>>") for t in ("A", "B")]
        (q,), issues = canonicalize(rows, aliases)
        self.assertFalse(issues)
        self.assertEqual(q["members"][0]["decl"], "using Storage = Vec<T, Alloc<T>>;")


if __name__ == "__main__":
    unittest.main()
