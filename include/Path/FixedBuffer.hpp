#pragma once

#include "String/Base.hpp"

#include <cstdint>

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
    std::uint32_t m_uiLength;
    CharType m_szBuffer[SIZE];
};

template<unsigned int SIZE>
class BufferIOPath : public Buffer<SIZE, WIDE_CHAR> {};

} // namespace String

namespace Path {

// XP2 DWARF 0x0b5d4e28, 0x0b5c9eac, 0x0b5c936b.
class FixedBuffer : public String::BufferIOPath<260> {};
static_assert(sizeof(FixedBuffer) == 0x420);

} // namespace Path
