#pragma once

#include "String/Base.hpp"

#include <cstdint>
#include <string_view>

namespace String {

// The external wide Base takes a const wchar_t*. XP2 DWARF records its
// CharType and the derived buffer's first member at 0x8, but no field name.
template<>
class Base<WIDE_CHAR> {
protected:
    using CharType = wchar_t;
    const CharType* text;
};

template<unsigned int SIZE, Encoding TEncoding>
class Buffer;

template<unsigned int SIZE>
class Buffer<SIZE, WIDE_CHAR> : public Base<WIDE_CHAR> {
    std::uint32_t m_uiLength = 0;
    CharType m_szBuffer[SIZE]{};
public:
    Buffer() noexcept { text = m_szBuffer; }
    Buffer(const Buffer& source) noexcept : Buffer() { *this = source; }
    Buffer& operator=(const Buffer& source) noexcept {
        if (this != &source) assign({source.text, source.m_uiLength});
        return *this;
    }
    void assign(std::wstring_view value) noexcept {
        m_uiLength = value.copy(m_szBuffer, SIZE - 1);
        m_szBuffer[m_uiLength] = L'\0';
    }
    const wchar_t* c_str() const noexcept { return text; }
};

template<unsigned int SIZE>
class BufferIOPath : public Buffer<SIZE, WIDE_CHAR> {};

} // namespace String

namespace Path {

// XP2 DWARF 0x0b5d4e28, 0x0b5c9eac, 0x0b5c936b.
class FixedBuffer : public String::BufferIOPath<260> {
public:
    // Linux XP2 RVA 0x28e8b00
    FixedBuffer() = default;
    // Linux XP2 RVA 0x2907af0
    FixedBuffer(const FixedBuffer&) = default;
    // Linux XP2 RVA 0x2d4d820
    FixedBuffer& operator=(const FixedBuffer&) = default;
};
static_assert(sizeof(FixedBuffer) == 0x420);

} // namespace Path
