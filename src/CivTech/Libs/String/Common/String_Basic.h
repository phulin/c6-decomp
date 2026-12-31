#pragma once

#include <cstdarg>
#include <cstddef>

namespace String::Details { struct BasicStringHeader; }

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace String {

const uint32 Hash(const char* text);
// Linux Civ6 VA 0x3c80cf3
const uint32 Hash(const char* text, size_t length);

template<class STRING_ALLOC, ::String::Encoding TEncoding>
class BasicT : public ::String::Base<TEncoding> {
    class Writer;
    using Base = ::String::Base<TEncoding>;
    using CharType = typename ::String::Base<TEncoding>::CharType;
    enum  { STRING_DATA_ALIGNMENT = 4, };
public:
    BasicT();
    BasicT(const BasicT &);
    BasicT(BasicT &&);
    // XP2 declaration 0x2d47c20
    BasicT(const CharType * sz);
    BasicT(const CharType *, size_t);
    BasicT(::String::CtorType, const CharType *, ...);
    // XP2 declaration 0x2d47bb0
    ~BasicT();
    const bool operator==(const BasicT &) const;
    const bool operator!=(const BasicT &) const;
    const bool operator==(const Base &) const;
    const bool operator!=(const Base &) const;
    const bool operator==(const CharType *) const;
    const bool operator!=(const CharType *) const;
    const size_t GetLength() const;
    const uint32 Hash() const;
    void Swap(BasicT &);
    const bool Assign(BasicT &&);
    // XP2 declaration 0x2d47c60
    const bool Assign(const CharType * sz);
    const bool Assign(const CharType *, size_t);
    const BasicT & operator=(BasicT &&);
    const BasicT & operator=(const BasicT &);
    const BasicT & operator=(const CharType *);
    const BasicT & operator+=(const CharType *);
    const BasicT & operator+=(CharType);
    void Empty();
    void Reserve(size_t);
    void Resize(size_t, CharType);
    const CharType * Substring(size_t) const;
    ::String::TempT<TEncoding> Substring(size_t, size_t) const;
    CharType & operator[](size_t);
    CharType & operator[](int);
    const CharType operator[](size_t) const;
    const CharType operator[](int) const;
    void Append(const CharType *, size_t);
    void AppendF(const CharType *, ...);
    void Append(const CharType *);
    void Append(CharType);
    void Prepend(const CharType *, size_t);
    void Prepend(const CharType *);
    void Prepend(CharType);
    void Insert(size_t, const CharType *);
    void Replace(CharType, CharType);
    void Replace(const CharType *, const CharType *);
    void Remove(size_t);
    void Remove(size_t, size_t);
    void Format(const CharType *, ...);
    void FormatV(const CharType *, va_list );
    void Trim();
    void TrimStart();
    void TrimEnd();
    void MakeUpper();
    void MakeLower();
    Writer GetBufferWriter(size_t);
    BasicT(const CharType *, const CharType *);
    BasicT(const CharType *, size_t, const CharType *, size_t);
protected:
    static const CharType * GetEmptyString();
    ::String::Details::BasicStringHeader * GetHeader();
    const ::String::Details::BasicStringHeader * GetHeader() const;
    CharType *const str();
    // XP2 declaration 0x2d47d60
    static CharType * Alloc(const size_t uiBytes);
    // XP2 declaration 0x2d47bf0
    static void Free(const CharType * sz);
    // XP2 declaration 0x2d47d50
    const size_t GetAllocSize() const;
    // XP2 declaration 0x2d47d30
    void UpdateLength(size_t uiLength);
    static const CharType * Join(const CharType *, size_t, const CharType *, size_t);
public:
    // XP2 declaration 0x26e2d40
    template<class OtherAlloc>
    const bool Assign(const ::String::BasicT<OtherAlloc, TEncoding> & sRhs);
    // XP2 declaration 0x1fe47d0
    template<class OtherAlloc>
    const BasicT & operator+=(const ::String::BasicT<OtherAlloc, TEncoding> & sRhs);
    // XP2 declaration 0x20b42f0
    template<class OtherAlloc>
    void Append(const ::String::BasicT<OtherAlloc, TEncoding> & sRhs);
    // XP2 declaration 0x2cfc430
    template<unsigned int OtherSize>
    void Append(const ::String::Buffer<OtherSize, TEncoding> & sRhs);
    // XP2 declaration 0x264cad0
    template<size_t Count>
    void AppendLiteral(const CharType (& sz)[Count]);
    // XP2 declaration 0x2d73890
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom, size_t uiFromLength);
    // XP2 declaration 0x2d73700
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom);
};

} // namespace String

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

namespace String {

using Basic = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>;

using BasicA = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>;

using BasicU8 = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::UTF8>;

} // namespace String

namespace String::Details {

struct BasicStringHeader {
    uint32 uiAllocSize;
    uint32 uiLength;
    BasicStringHeader();
};

inline BasicStringHeader::BasicStringHeader() : uiAllocSize(0), uiLength(0) {}

// Linux Civ6 VA 0x3c78930
const char* GetUniversalEmptyBasicString();

} // namespace String::Details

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
    return String::Hash(this->c_str(), GetLength());
}

// Linux Civ6 VA 0x3c78e84
template<class A, Encoding E>
const bool BasicT<A, E>::operator==(const CharType* text) const {
    return text && std::strcmp(this->c_str(), text) == 0;
}

// Linux Civ6 VA 0x3c78e34
template<class A, Encoding E>
const bool BasicT<A, E>::operator==(const BasicT& other) const {
    return String::Equals(this->c_str(), other.c_str());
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

#include "CivTech/Libs/String/Common/String_ForwardDeclarations.h"

namespace String {

// Civ6 0x3c7f0f4 constructs the BasicT base. XP2 0x2d72e05 destroys it.
template<Encoding E>
class TempT : public BasicT<Platform::StaticTempAllocator<5, 0>, E> {
public:
    explicit TempT(const typename ::String::Base<E>::CharType*);
};

Temp Format(const char*, ...);

} // namespace String

#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"

namespace String {

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text, size_t count) {
    if (count) {
        const size_t capacity = GetAllocSize();
        const size_t length = GetLength();
        const size_t total = length + count;
        if (length + count + 1 > capacity) {
            CharType* data = Alloc(length + count + 1 > capacity * 2 ? length + count + 1 : capacity * 2);
            Platform::memcpy(data, this->m_sz, length);
            // The appended range may come from this string.
            Platform::memcpy(data + length, text, count);
            Free(this->m_sz);
            this->m_sz = data;
        } else {
            std::memmove(str() + length, text, count);
        }
        str()[total] = 0;
        UpdateLength(total);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text) {
    if (text) Append(text, SafeLength(text));
}

// Linux Civ6 VA 0x3c793cc
template<class A, Encoding E>
inline void BasicT<A, E>::Append(CharType character) { Append(&character, 1); }

template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator+=(const CharType* text) {
    Append(text, SafeLength(text));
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

} // namespace String
