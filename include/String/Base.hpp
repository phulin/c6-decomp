#pragma once

namespace String {

// XP2 DWARF 0x002607ea and 0x00260816.
enum Encoding { ASCII, UTF8, UTF16, UTF32, WIDE_CHAR };

template<Encoding TEncoding>
class Base;

template<Encoding TEncoding>
    requires (TEncoding == ASCII || TEncoding == UTF8)
class Base<TEncoding> {
public:
    using CharType = char;
    const CharType* c_str() const noexcept { return text; }
    bool IsEmpty() const noexcept { return *text == '\0'; }
protected:
    explicit Base(const CharType* value) noexcept : text(value) {}
    const CharType* text;
};

} // namespace String
