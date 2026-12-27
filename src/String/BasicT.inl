#pragma once

#include "String/BasicT.hpp"
#include "String/Base.inl"
#include "String/Details/BasicStringHeader.inl"
#include "Platform/StaticHeapAllocator.inl"

#include <cstring>
#include <limits>
#include <new>
#include <utility>

namespace Platform { void* memcpy(void*, const void*, std::size_t); }
namespace String {

// Linux Civ6 VA 0x3c789d6
template<class A, Encoding E>
const typename BasicT<A, E>::CharType* BasicT<A, E>::GetEmptyString() {
    static_assert(E == ASCII || E == UTF8, "Only byte strings have been reconstructed");
    return Details::GetUniversalEmptyBasicString();
}

// Linux Civ6 VA 0x3c789c0
template<class A, Encoding E>
BasicT<A, E>::BasicT() : Base(GetEmptyString()) {}

// Linux Civ6 VA 0x3c789e6
template<class A, Encoding E>
BasicT<A, E>::BasicT(const BasicT& other) : Base(GetEmptyString()) {
    Assign(other.c_str(), other.GetLength());
}

// Linux Civ6 VA 0x3c78af4
template<class A, Encoding E>
BasicT<A, E>::BasicT(BasicT&& other) : Base(other.c_str()) {
    other.m_sz = GetEmptyString();
}

// Linux Civ6 VA 0x3c78b10
template<class A, Encoding E>
BasicT<A, E>::BasicT(const CharType* text) : Base(GetEmptyString()) {
    Assign(text);
}

// Linux Civ6 VA 0x3c78c10
template<class A, Encoding E>
BasicT<A, E>::BasicT(const CharType* text, size_t length) : Base(GetEmptyString()) {
    Assign(text, length);
}

// Linux Civ6 VA 0x3c78de4
template<class A, Encoding E>
__declspec(noinline) BasicT<A, E>::~BasicT() { Free(this->m_sz); }

// Linux Civ6 VA 0x3c78e10
template<class A, Encoding E>
void BasicT<A, E>::Free(const CharType* text) {
    if (text != GetEmptyString())
        A::StaticFree(reinterpret_cast<Details::BasicStringHeader*>(const_cast<CharType*>(text)) - 1);
}

// Linux Civ6 VA 0x3c78efe
template<class A, Encoding E>
__declspec(noinline) typename BasicT<A, E>::CharType* BasicT<A, E>::Alloc(size_t bytes) {
    using Header = Details::BasicStringHeader;
    void* storage = A::StaticAlloc(sizeof(Header) + bytes, STRING_DATA_ALIGNMENT);
    if (storage) {
        auto* header = new (storage) Header;
        header->uiAllocSize = static_cast<uint32>(bytes);
        return reinterpret_cast<CharType*>(header + 1);
    }
    return nullptr;
}

// Linux Civ6 VA 0x3c79a44
template<class A, Encoding E>
Details::BasicStringHeader* BasicT<A, E>::GetHeader() {
    return reinterpret_cast<Details::BasicStringHeader*>(str()) - 1;
}

// Linux Civ6 VA 0x3c78eb8
template<class A, Encoding E>
const Details::BasicStringHeader* BasicT<A, E>::GetHeader() const {
    return reinterpret_cast<const Details::BasicStringHeader*>(*this->m_sz.ReferencePtr()) - 1;
}

// Linux Civ6 VA 0x3c78eea
template<class A, Encoding E>
typename BasicT<A, E>::CharType* const BasicT<A, E>::str() {
    return const_cast<CharType*>(*this->m_sz.ReferencePtr());
}

// Linux Civ6 VA 0x3c78ef6
template<class A, Encoding E>
const size_t BasicT<A, E>::GetAllocSize() const { return GetHeader()->uiAllocSize; }

// Linux Civ6 VA 0x3c78aec
template<class A, Encoding E>
const size_t BasicT<A, E>::GetLength() const { return GetHeader()->uiLength; }

// Linux Civ6 VA 0x3c78eee
template<class A, Encoding E>
void BasicT<A, E>::UpdateLength(size_t length) {
    GetHeader()->uiLength = static_cast<uint32>(length);
}

// Linux Civ6 VA 0x3c79094
template<class A, Encoding E>
void BasicT<A, E>::Empty() {
    Free(this->m_sz);
    this->m_sz = GetEmptyString();
}

// Linux Civ6 VA 0x3c78a14
template<class A, Encoding E>
__declspec(noinline) const bool BasicT<A, E>::Assign(const CharType* text, size_t length) {
    if (text && *text && length) {
        if (length + 1 > GetAllocSize()) {
            Free(this->m_sz);
            auto* data = Alloc(length + 1);
            if (!data) {
                this->m_sz = GetEmptyString();
                return false;
            }
            this->m_sz = data;
        }
        Platform::memcpy(str(), text, length);
        str()[length] = 0;
        UpdateLength(length);
    } else if (this->c_str() != GetEmptyString()) {
        str()[0] = 0;
        UpdateLength(0);
    }
    return true;
}

// Linux Civ6 VA 0x3c78b3c
template<class A, Encoding E>
__declspec(noinline) const bool BasicT<A, E>::Assign(const CharType* text) {
    return Assign(text, text ? std::strlen(text) : 0);
}

// Linux XP2 RVA 0x26e2d40
template<class A, Encoding E>
template<class OtherAlloc>
const bool BasicT<A, E>::Assign(const BasicT<OtherAlloc, E>& other) {
    return Assign(other.c_str(), other.GetLength());
}

// Linux Civ6 VA 0x3c78ecc
template<class A, Encoding E>
__declspec(noinline) void BasicT<A, E>::Swap(BasicT& other) { std::swap(this->m_sz, other.m_sz); }

// Linux Civ6 VA 0x3c78eda
template<class A, Encoding E>
const bool BasicT<A, E>::Assign(BasicT&& other) {
    Swap(other);
    return true;
}

// Linux Civ6 VA 0x3c78f32
template<class A, Encoding E>
__declspec(noinline) const BasicT<A, E>& BasicT<A, E>::operator=(BasicT&& other) {
    Swap(other);
    return *this;
}

// Linux Civ6 VA 0x3c78f42
template<class A, Encoding E>
const BasicT<A, E>& BasicT<A, E>::operator=(const BasicT& other) {
    Assign(other.c_str(), other.GetLength());
    return *this;
}

// Linux Civ6 VA 0x3c78f56
template<class A, Encoding E>
const BasicT<A, E>& BasicT<A, E>::operator=(const CharType* text) {
    Assign(text);
    return *this;
}

// Linux Civ6 VA 0x3c78ec0
template<class A, Encoding E>
const uint32 BasicT<A, E>::Hash() const {
    // String::Hash (0x3c80cf3) passes signed bytes to Platform::strhash (0x3c426d9).
    uint32 hash = 0x811c9dc5u;
    const auto length = GetLength();
    const auto* text = this->c_str();
    for (size_t i = 0; i < length; ++i)
        hash = (hash ^ static_cast<signed char>(text[i])) * 0x1000193u;
    return hash;
}

// Linux Civ6 VA 0x3c78e84
template<class A, Encoding E>
const bool BasicT<A, E>::operator==(const CharType* text) const {
    return text && std::strcmp(this->c_str(), text) == 0;
}

// Linux Civ6 VA 0x3c78e34
template<class A, Encoding E>
const bool BasicT<A, E>::operator==(const BasicT& other) const {
    return *this == other.c_str();
}

// XP2 imports the complete-object destructor for String::Basic from Civ6.
// Keep this host instantiation outside the calling translation units.
extern template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();

// Linux XP2 RVA 0x20b42f0
template<class A, Encoding E>
template<class OtherAlloc>
void BasicT<A, E>::Append(const BasicT<OtherAlloc, E>& sRhs) { Append(sRhs.c_str(), sRhs.GetLength()); }

// Linux XP2 RVA 0x2cfc430
template<class A, Encoding E>
template<unsigned OtherSize>
void BasicT<A, E>::Append(const Buffer<OtherSize, E>& sRhs) { Append(sRhs.c_str(), sRhs.GetLength()); }

} // namespace String
