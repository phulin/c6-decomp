from stream_operators import instructions, statements
import unittest


class StreamOperators(unittest.TestCase):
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

    def test_forwarding_requires_owner_and_order(self):
        calls = [(("object", 0), ("stream", 0), "A::Read(Serialization::IStream&)")]
        self.assertEqual(statements(calls, False, "A", {}, {}), ["value.Read(stream);"])
        self.assertIsNone(statements(calls, False, "B", {}, {}))
        self.assertIsNone(statements(calls, True, "A", {}, {}))


if __name__ == "__main__":
    unittest.main()
