#pragma once

#include "Libraries.hpp"

namespace String::Details { struct BasicStringHeader; }

#include "Platform/ConvertStringResult.hpp"
#include "String/Base.hpp"
#include "String/Buffer.hpp"
#include "String/CtorType.hpp"
#include "String/Encoding.hpp"
#include "String/EncodingTraits.hpp"
#include "String/TempT.hpp"
#include "uint32.hpp"

namespace String {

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
    BasicT(const BasicT::CharType * sz);
    BasicT(const BasicT::CharType *, size_t);
    BasicT(::String::CtorType, const BasicT::CharType *, ...);
    // XP2 declaration 0x2d47bb0
    ~BasicT();
    const bool operator==(const BasicT &) const;
    const bool operator!=(const BasicT &) const;
    const bool operator==(const BasicT::Base &) const;
    const bool operator!=(const BasicT::Base &) const;
    const bool operator==(const BasicT::CharType *) const;
    const bool operator!=(const BasicT::CharType *) const;
    const size_t GetLength() const;
    const uint32 Hash() const;
    void Swap(BasicT &);
    const bool Assign(BasicT &&);
    // XP2 declaration 0x2d47c60
    const bool Assign(const BasicT::CharType * sz);
    const bool Assign(const BasicT::CharType *, size_t);
    const BasicT & operator=(BasicT &&);
    const BasicT & operator=(const BasicT &);
    const BasicT & operator=(const BasicT::CharType *);
    const BasicT & operator+=(const BasicT::CharType *);
    const BasicT & operator+=(BasicT::CharType);
    void Empty();
    void Reserve(size_t);
    void Resize(size_t, BasicT::CharType);
    const BasicT::CharType * Substring(size_t) const;
    ::String::TempT<TEncoding> Substring(size_t, size_t) const;
    BasicT::CharType & operator[](size_t);
    BasicT::CharType & operator[](int);
    const BasicT::CharType operator[](size_t) const;
    const BasicT::CharType operator[](int) const;
    void Append(const BasicT::CharType *, size_t);
    void AppendF(const BasicT::CharType *, ...);
    void Append(const BasicT::CharType *);
    void Append(BasicT::CharType);
    void Prepend(const BasicT::CharType *, size_t);
    void Prepend(const BasicT::CharType *);
    void Prepend(BasicT::CharType);
    void Insert(size_t, const BasicT::CharType *);
    void Replace(BasicT::CharType, BasicT::CharType);
    void Replace(const BasicT::CharType *, const BasicT::CharType *);
    void Remove(size_t);
    void Remove(size_t, size_t);
    void Format(const BasicT::CharType *, ...);
    void FormatV(const BasicT::CharType *, va_list );
    void Trim();
    void TrimStart();
    void TrimEnd();
    void MakeUpper();
    void MakeLower();
    BasicT::Writer GetBufferWriter(size_t);
    BasicT(const BasicT::CharType *, const BasicT::CharType *);
    BasicT(const BasicT::CharType *, size_t, const BasicT::CharType *, size_t);
protected:
    static const BasicT::CharType * GetEmptyString();
    ::String::Details::BasicStringHeader * GetHeader();
    const ::String::Details::BasicStringHeader * GetHeader() const;
    BasicT::CharType *const str();
    // XP2 declaration 0x2d47d60
    static BasicT::CharType * Alloc(const size_t uiBytes);
    // XP2 declaration 0x2d47bf0
    static void Free(const BasicT::CharType * sz);
    // XP2 declaration 0x2d47d50
    const size_t GetAllocSize() const;
    // XP2 declaration 0x2d47d30
    void UpdateLength(size_t uiLength);
    static const BasicT::CharType * Join(const BasicT::CharType *, size_t, const BasicT::CharType *, size_t);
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
    void AppendLiteral(const BasicT::CharType (& sz)[Count]);
    // XP2 declaration 0x2d73890
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom, size_t uiFromLength);
    // XP2 declaration 0x2d73700
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom);
};

} // namespace String
