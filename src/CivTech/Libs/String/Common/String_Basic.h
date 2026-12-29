#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace String::Details { struct BasicStringHeader; }

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "Reconstruction/inc/String/TempT.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace String {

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

} // namespace String

namespace String {

using BasicA = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>;

} // namespace String

namespace String {

using BasicU8 = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::UTF8>;

} // namespace String

namespace String::Details {

struct BasicStringHeader {
    uint32 uiAllocSize;
    uint32 uiLength;
    BasicStringHeader();
};

} // namespace String::Details
