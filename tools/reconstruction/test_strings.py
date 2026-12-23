"""String declaration regressions for XP2's incomplete and collapsed templates."""
import unittest

if __package__:
    from .render import render
    from .strings import refine
else:
    from render import render
    from strings import refine


def method(name, decl, **kwargs):
    return dict(kind="method", name=name, decl=decl, access="public", **kwargs)


def family(name, *members, **kwargs):
    return dict(kind="class", name="String::" + name, short_name=name, members=list(members), **kwargs)


class StringTest(unittest.TestCase):
    def test_traits_and_base(self):
        encodings = ["ASCII", "UTF8", "UTF16", "WIDE_CHAR"]
        traits = family("EncodingTraits", instances=[f"String::EncodingTraits<String::{e}>" for e in encodings])
        records = [traits]
        refine(records, [family("Base<String::ASCII>"), family("TempT<String::ASCII>")], [])
        self.assertEqual(traits["decl"].count("using CharacterType = char;"), 2)
        self.assertIn("using CharacterType = char16;", traits["decl"])
        self.assertIn("using CharacterType = wchar_t;", traits["decl"])
        self.assertNotIn("UTF32", traits["decl"])
        base = render(records[1], {}, [])
        self.assertIn("using CharType = typename String::EncodingTraits<TEncoding>::CharacterType;", base)
        self.assertIn("Types::ptr64<const CharType> m_sz;", base)
        self.assertIn("static const CharType * const EmptyString;", base)
        self.assertIn("static const CharType Terminator;", base)
        self.assertIn("bool IsEmpty() const;", base)
        self.assertIn("bool Equals(const CharType * text) const;", base)
        self.assertIn("int Compare(const CharType * text) const;", base)
        self.assertIn("int CompareNoCase(const CharType * text) const;", base)
        self.assertEqual(records[2]["decl"], "template<String::Encoding TEncoding> class TempT;")

    def test_buffer_method_extent(self):
        buf = family("Buffer",
                     method("Assign<SIZE>", "const bool Assign<SIZE>(const Buffer & sRhs);"),
                     method("TranslateFrom<String::WIDE_CHAR, SIZE>",
                            "Platform::ConvertStringResult TranslateFrom<String::WIDE_CHAR, SIZE>"
                            "(const String::Buffer<SIZE, String::WIDE_CHAR> & sRhs);"))
        refine([buf], [], [])
        text = render(buf, {}, [])
        self.assertIn("Assign(const String::Buffer<OtherSize, TEncoding> & sRhs);", text)
        self.assertIn("template<String::Encoding OtherEncoding, unsigned int OtherSize>", text)
        self.assertIn("TranslateFrom(const String::Buffer<OtherSize, OtherEncoding> & sRhs);", text)

    def test_incomplete_heap_methods(self):
        basic = family("BasicT")
        heap = family("BasicT<Platform::StaticHeapAllocator<5, 0>, String::UTF8>",
                      method("TranslateFrom<String::WIDE_CHAR>",
                             "Platform::ConvertStringResult TranslateFrom<String::WIDE_CHAR>"
                             "(const String::EncodingTraits<String::WIDE_CHAR>::CharacterType * szFrom);",
                             rva=0x2d73700))
        refine([basic], [heap], [])
        text = render(basic, {}, [])
        self.assertIn("// XP2 declaration 0x2d73700", text)
        self.assertIn("template<String::Encoding OtherEncoding>", text)
        self.assertIn("const typename String::EncodingTraits<OtherEncoding>::CharacterType *", text)
        self.assertEqual(heap["members"][0]["name"], "TranslateFrom<String::WIDE_CHAR>")


if __name__ == "__main__":
    unittest.main()
