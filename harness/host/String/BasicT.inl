#pragma once

// Civ6's String::BasicT. XP2 has its own copy in src/String/BasicT.inl. Civ6
// defines these members in the class, so they are inline and Clang expands more
// of them. The tags are the addresses for the heap allocator and ASCII.

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "String/Base.inl"
#include "String/BasicT.hpp"
#include "String/Details/BasicStringHeader.inl"

#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <limits>
#include <new>
#include <utility>

// GetHeader and GetEmptyString are expanded even in files built with -O1.
#define FORCE_INLINE inline __attribute__((always_inline))

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
int strcmp(const char* left, const char* right);
void* memmove(void* destination, const void* source, std::size_t bytes);
const char* strstr(const char* text, const char* pattern);
} // namespace Platform

namespace String {

std::size_t GetFormatedLength(const char* format, va_list arguments);
uint32 Hash(const char* text, std::size_t length);

static inline std::size_t CharacterCount(const char* text) {
    return text ? std::strlen(text) : 0;
}

int FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments);

// Linux Civ6 VA 0x3c789d6
static inline int FindIndex(const char* text, const char* pattern) {
    const char* found = Platform::strstr(text, pattern);
    return found ? static_cast<int>(found - text) : -1;
}

// Other string types share this in Civ6, so it is never expanded in place.
__attribute__((noinline)) static std::size_t CountMatches(const char* text, const char* pattern) {
    const std::size_t length = std::strlen(pattern);
    std::size_t count = 0;
    for (const char* found = Platform::strstr(text, pattern); found; found = Platform::strstr(found + length, pattern))
        ++count;
    return count;
}

template<class A, Encoding E>
FORCE_INLINE const typename BasicT<A, E>::CharType* BasicT<A, E>::GetEmptyString() {
    static_assert(E == ASCII || E == UTF8, "Only byte strings have been reconstructed");
    return Details::GetUniversalEmptyBasicString();
}

// Linux Civ6 VA 0x3c789c0
template<class A, Encoding E>
inline BasicT<A, E>::BasicT() : Base(GetEmptyString()) {}

// Linux Civ6 VA 0x3c789e6
template<class A, Encoding E>
inline BasicT<A, E>::BasicT(const BasicT& other) : Base(GetEmptyString()) {
    Assign(other.c_str(), other.GetLength());
}

// Linux Civ6 VA 0x3c78af4
template<class A, Encoding E>
inline BasicT<A, E>::BasicT(BasicT&& other) : Base(other.c_str()) {
    other.m_sz = GetEmptyString();
}

// Linux Civ6 VA 0x3c78b10
template<class A, Encoding E>
inline BasicT<A, E>::BasicT(const CharType* text) : Base(GetEmptyString()) {
    Assign(text);
}

// Linux Civ6 VA 0x3c78c10
template<class A, Encoding E>
inline BasicT<A, E>::BasicT(const CharType* text, size_t length) : Base(GetEmptyString()) {
    Assign(text, length);
}

// Linux Civ6 VA 0x3c78de4
template<class A, Encoding E>
inline BasicT<A, E>::~BasicT() { Free(this->m_sz); }

// Linux Civ6 VA 0x3c78e10
template<class A, Encoding E>
inline void BasicT<A, E>::Free(const CharType* text) {
    if (text != GetEmptyString())
        A::StaticFree(reinterpret_cast<Details::BasicStringHeader*>(const_cast<CharType*>(text)) - 1);
}

// Linux Civ6 VA 0x3c78efe
template<class A, Encoding E>
inline typename BasicT<A, E>::CharType* BasicT<A, E>::Alloc(size_t bytes) {
    using Header = Details::BasicStringHeader;
    void* storage = A::StaticAlloc(sizeof(Header) + bytes, STRING_DATA_ALIGNMENT);
    // Civ6 does not check the result before it steps past the header.
    auto* header = static_cast<Header*>(storage);
    if (header) header->uiAllocSize = static_cast<uint32>(bytes);
    return reinterpret_cast<CharType*>(header + 1);
}

// Linux Civ6 VA 0x3c79a44
template<class A, Encoding E>
FORCE_INLINE Details::BasicStringHeader* BasicT<A, E>::GetHeader() {
    return reinterpret_cast<Details::BasicStringHeader*>(const_cast<CharType*>(*this->m_sz.ReferencePtr())) - 1;
}

// Linux Civ6 VA 0x3c78eb8
template<class A, Encoding E>
FORCE_INLINE const Details::BasicStringHeader* BasicT<A, E>::GetHeader() const {
    return reinterpret_cast<const Details::BasicStringHeader*>(*this->m_sz.ReferencePtr()) - 1;
}

// Linux Civ6 VA 0x3c78eea
template<class A, Encoding E>
inline typename BasicT<A, E>::CharType* const BasicT<A, E>::str() {
    return const_cast<CharType*>(*this->m_sz.ReferencePtr());
}

// Linux Civ6 VA 0x3c78ef6
template<class A, Encoding E>
inline const size_t BasicT<A, E>::GetAllocSize() const { return GetHeader()->uiAllocSize; }

// Linux Civ6 VA 0x3c78aec
template<class A, Encoding E>
inline const size_t BasicT<A, E>::GetLength() const { return GetHeader()->uiLength; }

// Linux Civ6 VA 0x3c78eee
template<class A, Encoding E>
inline void BasicT<A, E>::UpdateLength(size_t length) {
    GetHeader()->uiLength = static_cast<uint32>(length);
}

// Linux Civ6 VA 0x3c79094
template<class A, Encoding E>
inline void BasicT<A, E>::Empty() {
    Free(this->m_sz);
    this->m_sz = GetEmptyString();
}

// Linux Civ6 VA 0x3c78a14
template<class A, Encoding E>
inline const bool BasicT<A, E>::Assign(const CharType* text, size_t length) {
    if (text && length && *text) {
        const size_t bytes = length + 1;
        if (bytes > GetAllocSize()) {
            Free(this->m_sz);
            CharType* data = Alloc(static_cast<uint32>(bytes));
            if (!data) {
                this->m_sz = GetEmptyString();
                return false;
            }
            this->m_sz = data;
        }
        Platform::memcpy(str(), text, length);
        str()[length] = 0;
        UpdateLength(length);
    } else if (this->m_sz != GetEmptyString()) {
        str()[0] = 0;
        UpdateLength(0);
    }
    return true;
}

// Linux Civ6 VA 0x3c78b3c
template<class A, Encoding E>
inline const bool BasicT<A, E>::Assign(const CharType* text) {
    if (text && *text) {
        const size_t length = CharacterCount(text);
        const size_t bytes = length + 1;
        if (bytes > GetAllocSize()) {
            Free(this->m_sz);
            CharType* data = Alloc(static_cast<uint32>(bytes));
            if (!data) {
                this->m_sz = GetEmptyString();
                return false;
            }
            this->m_sz = data;
        }
        Platform::memcpy(str(), text, bytes);
        UpdateLength(length);
    } else if (this->m_sz != GetEmptyString()) {
        str()[0] = 0;
        UpdateLength(0);
    }
    return true;
}

template<class A, Encoding E>
template<class OtherAlloc>
inline const bool BasicT<A, E>::Assign(const BasicT<OtherAlloc, E>& other) {
    return Assign(other.c_str(), other.GetLength());
}

// Linux Civ6 VA 0x3c78ecc
template<class A, Encoding E>
inline void BasicT<A, E>::Swap(BasicT& other) { std::swap(this->m_sz, other.m_sz); }

// Linux Civ6 VA 0x3c78eda
template<class A, Encoding E>
inline const bool BasicT<A, E>::Assign(BasicT&& other) {
    Swap(other);
    return true;
}

// Linux Civ6 VA 0x3c78f32
template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator=(BasicT&& other) {
    Swap(other);
    return *this;
}

// Linux Civ6 VA 0x3c78f42
template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator=(const BasicT& other) {
    Assign(other.c_str(), other.GetLength());
    return *this;
}

// Linux Civ6 VA 0x3c78f56
template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator=(const CharType* text) {
    Assign(text);
    return *this;
}

// Linux Civ6 VA 0x3c78ec0
template<class A, Encoding E>
inline const uint32 BasicT<A, E>::Hash() const {
    return ::String::Hash(this->m_sz, GetLength());
}

// Linux Civ6 VA 0x3c78e84
template<class A, Encoding E>
inline const bool BasicT<A, E>::operator==(const CharType* text) const {
    return text ? Platform::strcmp(this->m_sz, text) == 0 : false;
}

// Linux Civ6 VA 0x3c78e34
template<class A, Encoding E>
inline const bool BasicT<A, E>::operator==(const BasicT& other) const {
    return Platform::strcmp(this->m_sz, other.m_sz) == 0;
}

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text, size_t count) {
    if (count) {
        const size_t capacity = GetAllocSize();
        const size_t length = GetLength();
        const size_t total = length + count;
        if (length + count + 1 > capacity) {
            CharType* data = Alloc(length + count + 1 > capacity * 2 ? length + count + 1 : capacity * 2);
            Platform::memcpy(data, this->m_sz, length);
            Free(this->m_sz);
            this->m_sz = data;
        }
        Platform::memcpy(str() + length, text, count);
        str()[total] = 0;
        UpdateLength(total);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text) {
    if (text) Append(text, CharacterCount(text));
}

// Linux Civ6 VA 0x3c793cc
template<class A, Encoding E>
inline void BasicT<A, E>::Append(CharType character) { Append(&character, 1); }

template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator+=(const CharType* text) {
    Append(text, CharacterCount(text));
    return *this;
}

template<class A, Encoding E>
template<class OtherAlloc>
inline const BasicT<A, E>& BasicT<A, E>::operator+=(const BasicT<OtherAlloc, E>& other) {
    Append(other.c_str(), other.GetLength());
    return *this;
}

template<class A, Encoding E>
template<size_t Count>
inline void BasicT<A, E>::AppendLiteral(const CharType (&text)[Count]) {
    Append(text, Count - 1);
}

template<class A, Encoding E>
inline const bool BasicT<A, E>::operator!=(const CharType* text) const {
    return text ? Platform::strcmp(this->m_sz, text) != 0 : true;
}

template<class A, Encoding E>
inline void BasicT<A, E>::Reserve(size_t size) {
    if (size + 1 > GetAllocSize()) {
        CharType* data = Alloc(size + 1);
        const uint32 length = static_cast<uint32>(GetLength());
        Platform::memcpy(data, this->m_sz, size_t(length) + 1);
        Free(this->m_sz);
        this->m_sz = data;
        UpdateLength(length);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length) {
        const uint32 bytes = static_cast<uint32>(length + 1);
        if (bytes > GetAllocSize()) {
            Free(this->m_sz);
            CharType* data = Alloc(bytes);
            if (!data) {
                this->m_sz = GetEmptyString();
                return;
            }
            this->m_sz = data;
        }
        FormatBufferV(const_cast<CharType*>(static_cast<const CharType*>(this->m_sz)), length + 1, format, arguments);
        UpdateLength(length);
    } else if (this->m_sz != GetEmptyString()) {
        const_cast<CharType*>(static_cast<const CharType*>(this->m_sz))[0] = 0;
        UpdateLength(0);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::Format(const CharType* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    FormatV(format, arguments);
    va_end(arguments);
}

// Linux Civ6 VA 0x3c796fe
template<class A, Encoding E>
inline void BasicT<A, E>::Replace(const CharType* from, const CharType* to) {
    if (!from || !*from) return;
    int index = FindIndex(this->m_sz, from);
    if (index == -1) return;
    const size_t fromLength = std::strlen(from);
    const size_t toLength = CharacterCount(to);
    if (toLength == 0) {
        CharType* at = str();
        int change = 0;
        do {
            at += index;
            CharType* rest = at + fromLength;
            Platform::memmove(at, rest, std::strlen(rest) + 1);
            index = FindIndex(at, from);
            change -= static_cast<int>(fromLength);
        } while (index != -1);
        GetHeader()->uiLength += change;
    } else if (fromLength == toLength) {
        CharType* at = str();
        do {
            Platform::memcpy(at + index, to, fromLength);
            at += index + fromLength;
            index = FindIndex(at, from);
        } while (index != -1);
    } else if (fromLength > toLength) {
        CharType* at = str();
        int change = 0;
        const int shorter = static_cast<int>(fromLength - toLength);
        do {
            at += index;
            Platform::memcpy(at, to, toLength);
            CharType* rest = at + fromLength;
            const size_t restLength = std::strlen(rest);
            at += toLength;
            Platform::memmove(at, rest, restLength + 1);
            index = FindIndex(at, from);
            change -= shorter;
        } while (index != -1);
        GetHeader()->uiLength += change;
    } else {
        const size_t count = *from ? CountMatches(this->m_sz, from) : 0;
        const size_t capacity = GetAllocSize();
        const size_t length = GetLength();
        const size_t growth = (toLength - fromLength) * count;
        if (length + growth + 1 > capacity) {
            CharType* data = Alloc(length + growth + 1);
            CharType* target = data;
            const CharType* source = this->m_sz;
            do {
                Platform::memcpy(target, source, index);
                target += index;
                source += index + fromLength;
                Platform::memcpy(target, to, toLength);
                target += toLength;
                index = FindIndex(source, from);
            } while (index != -1);
            Platform::memcpy(target, source, std::strlen(source) + 1);
            const size_t total = GetLength() + growth;
            Free(this->m_sz);
            this->m_sz = data;
            UpdateLength(total);
        } else {
            CharType* at = str();
            do {
                at += index;
                CharType* rest = at + fromLength;
                const size_t restLength = std::strlen(rest);
                CharType* next = at + toLength;
                Platform::memmove(next, rest, restLength + 1);
                Platform::memcpy(at, to, toLength);
                at = next;
                index = FindIndex(at, from);
            } while (index != -1);
            GetHeader()->uiLength += static_cast<uint32>(growth);
        }
    }
}

} // namespace String

#undef FORCE_INLINE
