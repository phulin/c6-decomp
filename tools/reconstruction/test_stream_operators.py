from stream_operators import index_transfer, reflected_fields, writable_fields
from stream_operators import enum_body, instructions, statements, versioned_field, versioned_reader
import unittest


class StreamOperators(unittest.TestCase):
    def test_reflected_member_uses_outer_and_inner_offsets(self):
        owner = "GameCore::UnitArchaeology::Reflection::Variants1"
        nested = {0: [dict(name="id", type="uint", access="public")],
                  4: [dict(name="building", type="int", access="public")],
                  8: [dict(name="hidden", type="bool", access="private")]}
        fields = {8: [dict(name="variants", type="Alias")]}
        expanded = reflected_fields(fields, {owner: nested}, {"Alias": owner})
        self.assertEqual(expanded[8], [dict(name="variants.id", type="uint")])
        self.assertEqual(expanded[12], [dict(name="variants.building", type="int")])
        self.assertNotIn(16, expanded)

    def test_signed_byte_displacement_applies_only_to_object_pointer(self):
        code = ("push rbx", "mov rbx,rdi", "sub rsi,0xffffffffffffff80",
                "call 1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>",
                "mov rax,rbx", "pop rbx", "ret")
        calls = instructions(code, True, b"")
        self.assertEqual(calls[0][1], ("object", 128))
        self.assertIsNone(instructions(code[:2] + ("mov rsi,rdi",) + code[2:], True, b""))

    def test_index_array_pointer_and_collection_must_agree(self):
        vector = "eastl::vector<bool, eastl::allocator>"
        collection = "GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>"
        code = ("push r15", "push r14", "push rbx", "mov rbx,rsi", "mov r14,rdi", "lea rdi,[rbx+0xc8]",
                f"call 1e21010 <{vector}::data() const@plt>", "mov r15,rax",
                "call 1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>",
                "mov rdi,r14", "mov rsi,r15", "mov rdx,rax",
                f"call 1fa1830 <bool Serialization::WriteIndexHashArray<bool, {collection} >"
                f"(Serialization::OStream&, bool const*, {collection} const&)@plt>",
                "mov rax,r14", "pop rbx", "pop r14", "pop r15", "ret")
        fields = {0xc8: [dict(name="heroes.get()", type=vector)]}
        calls = instructions(code, True, b"")
        self.assertEqual(statements(calls, True, "Player", fields, {}),
                         ["WriteIndexHashArray(stream, value.heroes.get().data(),",
                          "                    GameCore::Definitions::GetHeroClassDefinitions());"])
        wrong = {0xc8: [dict(name="heroes.get()", type="eastl::vector<int, eastl::allocator>")]}
        self.assertIsNone(statements(calls, True, "Player", wrong, {}))
        for old, new in (("mov rsi,r15", "mov rsi,rbx"), ("GetHeroClass", "GetUnit"),
                         ("bool const*", "int const*"), ("mov r15,rax", "mov r14,rax")):
            self.assertIsNone(instructions(tuple(i.replace(old, new) for i in code), True, b""))

    def test_versioned_fallback_and_stack_slots(self):
        code = ("push r14", "push rbx", "sub rsp,0x18", "mov rbx,rsi", "mov r14,rdi",
                "lea rsi,[rsp+0x14]",
                "call 1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>",
                "add rbx,0x4", "mov edx,DWORD PTR [rsp+0x14]", "mov DWORD PTR [rsp+0x10],0x5",
                "mov DWORD PTR [rsp+0xc],0xffffffff", "lea rcx,[rsp+0x10]", "lea r8,[rsp+0xc]",
                "mov rdi,r14", "mov rsi,rbx",
                "call 1 <Serialization::IStream& Serialization::ReadVersioned<unsigned int, int>"
                "(Serialization::IStream&, unsigned int&, int, int&&, int&&)@plt>",
                "mov rax,r14", "add rsp,0x18", "pop rbx", "pop r14", "ret")
        fields = {4: [dict(name="count", type="unsigned int")]}

        def decode(seq):
            return versioned_reader(seq, "Counts", fields, {}, set())

        self.assertEqual(decode(code), ["int version;", "stream >> version;",
                                        "ReadVersioned(stream, value.count, version, 5, -1);"])
        minimum = tuple(i.replace("0xffffffff", "0x80000000") for i in code)
        self.assertEqual(decode(minimum)[-1], "ReadVersioned(stream, value.count, version, 5, INT_MIN);")
        for before, after in (("edx,DWORD PTR [rsp+0x14]", "edx,DWORD PTR [rsp+0x10]"),
                              ("rsp+0xc", "rsp+0x14"), ("rsp+0xc", "rsp+0x10"),
                              ("rsp+0xc", "rsp+0x18"), ("r8,[rsp+0xc]", "r8,[rsp+0x8]"),
                              ("int&&, int&&", "int&&, bool&&"), ("add rbx,0x4", "add rbx,0x8")):
            with self.subTest(after=after):
                self.assertIsNone(decode(tuple(i.replace(before, after) for i in code)))

    def test_packed_bool_default(self):
        code = ("push r14", "push rbx", "sub rsp,0x18", "mov rbx,rsi", "mov r14,rdi",
                "lea rsi,[rsp+0x14]",
                "call 1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>",
                "add rbx,0x8", "mov edx,DWORD PTR [rsp+0x14]", "mov DWORD PTR [rsp+0x10],0x2",
                "mov BYTE PTR [rsp+0xf],0x0", "lea rcx,[rsp+0x10]", "lea r8,[rsp+0xf]",
                "mov rdi,r14", "mov rsi,rbx",
                "call 1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>"
                "(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>",
                "mov rax,r14", "add rsp,0x18", "pop rbx", "pop r14", "ret")
        fields = {8: [dict(name="disabled", type="bool")]}
        self.assertEqual(versioned_reader(code, "Industry", fields, {}, set())[-1],
                         "ReadVersioned(stream, value.disabled, version, 2, false);")
        for position in ("0x11", "0x17", "0x18"):
            overlap = tuple(i.replace("0xf", position) for i in code)
            self.assertIsNone(versioned_reader(overlap, "Industry", fields, {}, set()))

    def test_enum_field_as_signed_temporary(self):
        code = ("push r14", "push rbx", "push rax", "mov rbx,rsi", "mov r14,rdi",
                "mov eax,DWORD PTR [rbx+0x4]", "mov DWORD PTR [rsp+0x4],eax", "lea rsi,[rsp+0x4]",
                "call 1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>",
                "mov rax,r14", "add rsp,0x8", "pop rbx", "pop r14", "ret")
        fields = {4: [dict(name="type", type="Kind")]}
        calls = instructions(code, True, b"")
        self.assertEqual(statements(calls, True, "Owner", fields, {}, {"Kind"}),
                         ["stream << static_cast<int>(value.type);"])
        self.assertIsNone(statements(calls, True, "Owner", fields, {}))
        for old, new in (("rsp+0x4", "rsp+0x8"), ("rsi,[rsp+0x4]", "rsi,[rsp+0x8]"),
                         ("<int>", "<unsigned int>"), ("[rbx+", "[r14+")):
            self.assertIsNone(instructions(tuple(i.replace(old, new) for i in code), True, b""))

    def test_versioned_self_default_needs_lvalue_reference(self):
        field = dict(name="values", type="Keys")
        target = ("Serialization::IStream& Serialization::ReadVersioned<Keys, Keys&>"
                  "(Serialization::IStream&, Keys&, int, int&&, Keys&)")
        self.assertEqual(versioned_field(field, target, 2, None, {}, set()),
                         "ReadVersioned(stream, value.values, version, 2, value.values);")
        self.assertIsNone(versioned_field(field, target.replace("Keys&>", "Keys>"), 2, None, {}, set()))
        self.assertIsNone(versioned_field(field, target, 2, (4, 0), {}, set()))

    def test_index_fields_require_the_same_collection(self):
        collection = "GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"
        getter = "call 1 <GameCore::Definitions::GetYieldDefinitions()@plt>"
        read = (getter, "mov rdi,r14", "mov rsi,rax",
                f"call 2 <int Serialization::ReadHashToIndex<{collection} >(Serialization::IStream&, {collection} const&)@plt>",
                "mov DWORD PTR [rbx+0x4],eax")
        write = ("mov ebp,DWORD PTR [rbx+0x4]", getter, "mov rdi,r14", "mov esi,ebp", "mov rdx,rax",
                 f"call 3 <void Serialization::WriteIndexToHash<{collection} >(Serialization::OStream&, unsigned int, {collection} const&)@plt>")
        regs = {"r14": ("stream", 0), "rbx": ("object", 8)}
        fields = {12: [dict(name="yieldType", type="YieldTypes")]}
        for seq, writing in ((read, False), (write, True)):
            length, call = index_transfer(seq, writing, regs)
            self.assertEqual(length, len(seq))
            self.assertEqual(call, (("stream", 0), ("index", 12), "Yield"))
            self.assertIsNone(statements([call], writing, "Owner", fields, {}))
            statement, = statements([call], writing, "Owner", fields, {}, {"YieldTypes"})
            self.assertIn("value.yieldType", statement)
            self.assertIn("GetYieldDefinitions()", statement)
            wrong = tuple(i.replace("GetYield", "GetTech") for i in seq)
            self.assertIsNone(index_transfer(wrong, writing, regs))
            self.assertIsNone(index_transfer(seq, writing, {"rbx": ("object", 8)}))

    def test_archived_value_uses_nested_member_location(self):
        fields = {24: [dict(name="turn", type="FAutoVariable<int, Owner>")]}
        nested = {"FAutoVariable<int, Owner>": {16: [dict(name="m_value", type="int")]}}
        layout = writable_fields(fields, nested)
        self.assertEqual(layout[40], [dict(name="turn.get()", type="int")])
        self.assertNotIn(40, fields)
        self.assertNotIn(40, writable_fields(fields, {}))

    def test_unsigned_enum(self):
        read = ("push r14", "push rbx", "push rax", "mov r14,rsi", "mov rbx,rdi", "lea rsi,[rsp+0x4]",
                "call 1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>",
                "mov eax,DWORD PTR [rsp+0x4]", "mov DWORD PTR [r14],eax", "mov rax,rbx", "add rsp,0x8",
                "pop rbx", "pop r14", "ret")
        write = ("push rbx", "sub rsp,0x10", "mov rbx,rdi", "mov eax,DWORD PTR [rsi]",
                 "mov DWORD PTR [rsp+0xc],eax", "lea rsi,[rsp+0xc]",
                 "call 1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>",
                 "mov rax,rbx", "add rsp,0x10", "pop rbx", "ret")
        self.assertEqual(enum_body(read, "Key", False),
                         ["unsigned int raw;", "stream >> raw;", "value = static_cast<Key>(raw);"])
        self.assertEqual(enum_body(write, "Key", True),
                         ["const unsigned int raw = static_cast<unsigned int>(value);", "stream << raw;"])

    def test_indexed_enum_requires_matching_collection(self):
        read = ("push rbp", "push r14", "push rbx", "sub rsp,0x10", "mov r14,rsi", "mov rbx,rdi",
                "lea rsi,[rsp+0xc]",
                "call 1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>",
                "mov ebp,DWORD PTR [rsp+0xc]",
                "call 1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>", "mov edi,ebp",
                "mov rsi,rax",
                "call 1e9b120 <int Serialization::HashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>",
                "mov DWORD PTR [r14],eax", "mov rax,rbx", "add rsp,0x10", "pop rbx", "pop r14",
                "pop rbp", "ret")
        write = ("push rbp", "push rbx", "push rax", "mov rbx,rdi", "mov ebp,DWORD PTR [rsi]",
                 "call 1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>", "mov rdi,rbx",
                 "mov esi,ebp", "mov rdx,rax",
                 "call 1e64da0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>",
                 "mov rax,rbx", "add rsp,0x8", "pop rbx", "pop rbp", "ret")
        definitions = "GameCore::Definitions::GetDifficultyDefinitions()"
        self.assertEqual(enum_body(write, "HandicapTypes", True),
                         [f"WriteIndexToHash(stream, static_cast<unsigned int>(value), {definitions});"])
        self.assertEqual(enum_body(read, "HandicapTypes", False),
                         ["unsigned int hash;", "stream >> hash;",
                          f"value = static_cast<HandicapTypes>(HashToIndex(hash, {definitions}));"])
        for code, writing in ((read, False), (write, True)):
            wrong = tuple(op.replace("GetDifficulty", "GetCivic") for op in code)
            self.assertIsNone(enum_body(wrong, "HandicapTypes", writing))
            self.assertIsNone(enum_body(code[:-1] + ("jne 0", "ret"), "HandicapTypes", writing))

    def test_version_and_field(self):
        code = ("push r14", "push rbx", "push rax", "mov rbx,rsi", "mov r14,rdi",
                "mov DWORD PTR [rsp+0x4],0x2", "lea rsi,[rsp+0x4]",
                "call 1 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>",
                "mov rdi,r14", "lea rsi,[rbx+0x4]",
                "call 2 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>",
                "mov rax,r14", "add rsp,0x8", "pop rbx", "pop r14", "ret")
        calls = instructions(code, True, b"")
        fields = {4: [dict(name="tile", type="GameCore::PlotCoord")]}
        self.assertEqual(statements(calls, True, "Owner", fields, {}),
                         ["const int version = 2;", "stream << version;", "stream << value.tile;"])
        self.assertIsNone(statements(calls, True, "Owner", {}, {}))
        fields[4].append(dict(name="alternate", type="int"))
        self.assertIsNone(statements(calls, True, "Owner", fields, {}))
        self.assertIsNone(instructions(code[:-1], True, b""))
        self.assertIsNone(instructions(("jne 0",) + code, True, b""))

    def test_archived_field_requires_the_exact_owner_and_global_overload(self):
        fields = {16: [dict(name="turn", type="FAutoVariable<int, GameCore::Game::Instance>")]}
        target = ("Serialization::OStream& operator<< <int, GameCore::Game::Instance>"
                  "(Serialization::OStream&, FAutoVariable<int, GameCore::Game::Instance> const&)")
        def transfer(symbol):
            calls = [(("stream", 0), ("object", 16), symbol)]
            return statements(calls, True, "GameCore::Game::Instance", fields, {})
        self.assertEqual(transfer(target), ["stream << value.turn;"])
        self.assertIsNone(transfer(target.replace("Instance", "Other", 1)))
        self.assertIsNone(transfer(target.replace("operator", "Serialization::operator")))
        self.assertIsNone(transfer(target.replace(" const&", "&")))

    def test_vector_alias_and_enum_fields(self):
        fields = {4: [dict(name="units", type="UnitList")], 12: [dict(name="type", type="Key")]}
        aliases = {"UnitList": "eastl::vector<Unit, eastl::allocator>"}
        target = ("Serialization::IStream& Serialization::operator>><Unit>"
                  "(Serialization::IStream&, eastl::vector<Unit, eastl::allocator>&)")
        calls = [(("stream", 0), ("object", 4), target),
                 (("stream", 0), ("object", 12), "void Serialization::EnumFromStream<Key>(Serialization::IStream&, Key&)")]
        self.assertEqual(statements(calls, False, "A", fields, aliases),
                         ["stream >> value.units;", "EnumFromStream(stream, value.type);"])
        self.assertIsNone(statements(calls, False, "A", fields, {"UnitList": "eastl::vector<Unit, Other>"}))
        fields[12][0]["type"] = "Other"
        self.assertIsNone(statements(calls, False, "A", fields, aliases))

    def test_forwarding_requires_owner_and_order(self):
        calls = [(("object", 0), ("stream", 0), "A::Read(Serialization::IStream&)")]
        self.assertEqual(statements(calls, False, "A", {}, {}), ["value.Read(stream);"])
        self.assertIsNone(statements(calls, False, "B", {}, {}))
        self.assertIsNone(statements(calls, True, "A", {}, {}))


if __name__ == "__main__":
    unittest.main()
