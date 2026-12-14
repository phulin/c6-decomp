#pragma once

#include "Platform/StaticHeapAllocator.hpp"
#include "String/Base.hpp"

#include <cstdint>
#include <cstring>
#include <limits>
#include <new>
#include <utility>

namespace String {

namespace Details {

// XP2 DWARF 0x00260845. The pointer held by Base points just past this header.
struct BasicStringHeader {
    std::uint32_t uiAllocSize;
    std::uint32_t uiLength;
};
static_assert(sizeof(BasicStringHeader) == 8);

// The external Civ6 implementation shares this zero-length buffer across encodings.
inline const char* GetUniversalEmptyBasicString() noexcept {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace Details

// These are Civ6 imports. The executable's UTF-8 Assign, move assignment and
// Empty are at 0x3c7b326, 0x3c7b844 and 0x3c7b9a6 respectively.
template<class TAlloc, Encoding TEncoding>
class BasicT : public Base<TEncoding> {
    using Header = Details::BasicStringHeader;
    using Base<TEncoding>::text;

    static const char* GetEmptyString() noexcept { return Details::GetUniversalEmptyBasicString(); }
    Header* GetHeader() noexcept { return reinterpret_cast<Header*>(const_cast<char*>(text)) - 1; }
    const Header* GetHeader() const noexcept {
        return text == GetEmptyString() ? nullptr : reinterpret_cast<const Header*>(text) - 1;
    }
    void Free() noexcept {
        if (text != GetEmptyString()) TAlloc::StaticFree(GetHeader());
    }

public:
    using CharType = typename Base<TEncoding>::CharType;

    BasicT() noexcept : Base<TEncoding>(GetEmptyString()) {}
    BasicT(const CharType* value) : BasicT() { Assign(value); }
    BasicT(const BasicT& other) : BasicT() { Assign(other.text, other.GetLength()); }
    BasicT(BasicT&& other) noexcept : Base<TEncoding>(std::exchange(other.text, GetEmptyString())) {}
    ~BasicT() { Free(); }

    BasicT& operator=(const CharType* value) {
        Assign(value);
        return *this;
    }
    BasicT& operator=(const BasicT& other) {
        Assign(other.text, other.GetLength());
        return *this;
    }
    BasicT& operator=(BasicT&& other) noexcept {
        std::swap(text, other.text);
        return *this;
    }

    bool Assign(const CharType* value) {
        return Assign(value, value ? std::strlen(value) : 0);
    }
    bool Assign(const CharType* value, std::size_t length) {
        if (!value || !length || !*value) {
            if (text == GetEmptyString()) return true;
            length = 0;
        }
        if (length >= std::numeric_limits<std::uint32_t>::max()) throw std::bad_array_new_length();
        if (length + 1 > GetAllocSize()) {
            Free();
            text = GetEmptyString();
            void* storage = TAlloc::StaticAlloc(sizeof(Header) + length + 1, alignof(Header));
            auto* header = new (storage) Header{static_cast<std::uint32_t>(length + 1), 0};
            text = reinterpret_cast<char*>(header + 1);
        }
        auto* buffer = const_cast<char*>(text);
        if (length) std::memmove(buffer, value, length);
        buffer[length] = '\0';
        GetHeader()->uiLength = static_cast<std::uint32_t>(length);
        return true;
    }
    void Empty() noexcept {
        Free();
        text = GetEmptyString();
    }
    std::size_t GetLength() const noexcept {
        const Header* header = GetHeader();
        return header ? header->uiLength : 0;
    }
    // Civ6 import 0x3c78ec0 -> String::Hash 0x3c80cf3 -> Platform::strhash
    // 0x3c426d9. The case-sensitive path sign-extends each byte before XOR.
    std::uint32_t Hash() const noexcept {
        std::uint32_t hash = 0x811c9dc5u;
        const auto length = GetLength();
        for (std::size_t i = 0; i < length; ++i)
            hash = (hash ^ static_cast<signed char>(text[i])) * 0x1000193u;
        return hash;
    }
    std::size_t GetAllocSize() const noexcept {
        const Header* header = GetHeader();
        return header ? header->uiAllocSize : 0;
    }
    bool operator==(const CharType* other) const noexcept {
        return other && std::strcmp(text, other) == 0;
    }
    bool operator==(const BasicT& other) const noexcept { return *this == other.text; }
};

// XP2 DWARF 0x002607aa and 0x00260874.
using BasicStringAlloc = Platform::StaticHeapAllocator<5, 0>;
using Basic = BasicT<BasicStringAlloc, ASCII>;
using BasicA = BasicT<BasicStringAlloc, ASCII>;
using BasicU8 = BasicT<BasicStringAlloc, UTF8>;
static_assert(sizeof(Basic) == 8 && sizeof(BasicU8) == 8);

} // namespace String
