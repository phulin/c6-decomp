#pragma once

#include "Libraries.hpp"

#include "Platform/ConvertStringResult.hpp"
#include "String/Base.hpp"
#include "String/CtorType.hpp"
#include "String/Encoding.hpp"
#include "String/EncodingTraits.hpp"
#include "String/TempT.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace String {

template<unsigned int SIZE, ::String::Encoding TEncoding>
class Buffer : public ::String::Base<TEncoding> {
    class Writer;
    using Base = ::String::Base<TEncoding>;
    using CharType = typename ::String::Base<TEncoding>::CharType;
    enum  { BufferSize = SIZE, };
    class Writer {
        friend class Buffer;
        Buffer * m_pBuffer;
    public:
        // XP2 declaration 0x2781470
        // XP2 declaration 0x28e8b20
        // XP2 declaration 0x2c6a3c0
        // XP2 declaration 0x2c72a20
        // XP2 declaration 0x2d40a20
        // XP2 declaration 0x2d45670
        // XP2 declaration 0x2d683c0
        operator Buffer::CharType *();
        // XP2 declaration 0x2a46bd0
        Buffer::CharType * GetBuffer();
        // XP2 declaration 0x2781490
        // XP2 declaration 0x28e8b40
        // XP2 declaration 0x2c6a3e0
        // XP2 declaration 0x2c72a40
        // XP2 declaration 0x2d40a40
        // XP2 declaration 0x2d45690
        // XP2 declaration 0x2d683e0
        ~Writer();
    private:
        // XP2 declaration 0x2781590
        // XP2 declaration 0x28e8e10
        // XP2 declaration 0x2c6af90
        // XP2 declaration 0x2c72b10
        // XP2 declaration 0x2d40a70
        // XP2 declaration 0x2d459a0
        // XP2 declaration 0x2d68610
        Writer(Buffer * pBuffer);
    };
protected:
    uint32 m_uiLength;
    Buffer::CharType m_szBuffer[SIZE];
public:
    // XP2 declaration 0x2694840
    // XP2 declaration 0x2792c10
    // XP2 declaration 0x28e8b60
    // XP2 declaration 0x28eab40
    // XP2 declaration 0x2965090
    // XP2 declaration 0x29fb9a0
    // XP2 declaration 0x2c6a390
    // XP2 declaration 0x2c729f0
    // XP2 declaration 0x2d45640
    // XP2 declaration 0x2d45810
    // XP2 declaration 0x2d45840
    // XP2 declaration 0x2d45930
    Buffer();
    // XP2 declaration 0x2694a00
    // XP2 declaration 0x2907b10
    Buffer(const Buffer & sRhs);
    // XP2 declaration 0x29079a0
    // XP2 declaration 0x2915610
    Buffer(const Buffer::CharType * szRhs);
    Buffer(const Buffer::CharType *, const size_t);
    // XP2 declaration 0x2d69e40
    Buffer(::String::CtorType, const Buffer::CharType * szFormat, ...);
protected:
    // XP2 declaration 0x2d6a370
    void FormatCtorBodyV(const Buffer::CharType * szFormat, va_list  vaArgs);
public:
    // XP2 declaration 0x2907360
    const bool operator==(const Buffer & sRhs) const;
    const bool operator!=(const Buffer &) const;
    const bool operator==(const Buffer::Base &) const;
    const bool operator!=(const Buffer::Base &) const;
    // XP2 declaration 0x2907480
    const bool operator==(const Buffer::CharType * szRhs) const;
    const bool operator!=(const Buffer::CharType *) const;
    // XP2 declaration 0x2915890
    // XP2 declaration 0x2d4d9c0
    const Buffer & operator=(const Buffer & sRhs);
    // XP2 declaration 0x2694800
    const Buffer & operator=(const Buffer::CharType * sz);
    // XP2 declaration 0x29fb970
    const Buffer & operator+=(const Buffer::CharType * sz);
    const Buffer & operator+=(Buffer::CharType);
    // XP2 declaration 0x2694860
    // XP2 declaration 0x29079e0
    const bool Assign(const Buffer::CharType * sz);
    // XP2 declaration 0x2694a50
    // XP2 declaration 0x2907b60
    // XP2 declaration 0x2d45b00
    // XP2 declaration 0x2d45c30
    // XP2 declaration 0x2d45c90
    // XP2 declaration 0x2d45e90
    const bool Assign(const Buffer::CharType * sz, size_t uiLength);
    // XP2 declaration 0x2694ab0
    // XP2 declaration 0x2795420
    // XP2 declaration 0x2cfbf80
    const size_t GetLength() const;
    // XP2 declaration 0x2781480
    // XP2 declaration 0x28e8b30
    // XP2 declaration 0x2c6a3d0
    // XP2 declaration 0x2c72a30
    // XP2 declaration 0x2d40a30
    // XP2 declaration 0x2d45680
    // XP2 declaration 0x2d683d0
    const size_t GetBufferSize() const;
    const uint32 Hash() const;
    void Empty();
    void Resize(uint, Buffer::CharType);
    const Buffer::CharType * Substring(uint) const;
    ::String::TempT<TEncoding> Substring(uint, uint) const;
    Buffer::CharType & operator[](uint);
    Buffer::CharType & operator[](int);
    const Buffer::CharType operator[](uint) const;
    const Buffer::CharType operator[](int) const;
    // XP2 declaration 0x27953a0
    const bool Append(const Buffer::CharType * szAppend, size_t uiLength);
    void AppendF(const Buffer::CharType *, ...);
    const bool Append(const Buffer::CharType *);
    const bool Append(Buffer::CharType);
    const bool Prepend(const Buffer::CharType *, size_t);
    const bool Prepend(const Buffer::CharType *);
    const bool Prepend(Buffer::CharType);
    const bool Insert(uint, const Buffer::CharType *);
    void Replace(Buffer::CharType, Buffer::CharType);
    // XP2 declaration 0x2915850
    const bool Replace(const Buffer::CharType * szOld, const Buffer::CharType * szNew);
    // XP2 declaration 0x29158d0
    // XP2 declaration 0x29650b0
    // XP2 declaration 0x2c72a60
    // XP2 declaration 0x2cfbee0
    const bool Format(const Buffer::CharType * szFormat, ...);
    // XP2 declaration 0x2915960
    // XP2 declaration 0x2965240
    // XP2 declaration 0x2c72b20
    // XP2 declaration 0x2cfe860
    // XP2 declaration 0x2d6a390
    const bool FormatV(const Buffer::CharType * szFormat, va_list  vaArgs);
    void Trim();
    void TrimStart();
    void TrimEnd();
    void MakeUpper();
    void MakeLower();
    // XP2 declaration 0x2781460
    // XP2 declaration 0x28e8b10
    // XP2 declaration 0x2c6a3b0
    // XP2 declaration 0x2c72a10
    // XP2 declaration 0x2d40a10
    // XP2 declaration 0x2d45660
    // XP2 declaration 0x2d683b0
    Buffer::Writer GetBufferWriter();
    // XP2 declaration 0x2795340
    // XP2 declaration 0x28e8e20
    // XP2 declaration 0x28eac30
    // XP2 declaration 0x28eaca0
    // XP2 declaration 0x28ead00
    // XP2 declaration 0x29ff4c0
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom, size_t uiFromLength);
    // XP2 declaration 0x27929a0
    // XP2 declaration 0x28e8b80
    // XP2 declaration 0x28eab60
    // XP2 declaration 0x28eab90
    // XP2 declaration 0x28eabc0
    // XP2 declaration 0x29fb9c0
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateFrom(const typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szFrom);
    // XP2 declaration 0x2d327f0
    template<::String::Encoding OtherEncoding, unsigned int OtherSize>
    ::Platform::ConvertStringResult TranslateFrom(const ::String::Buffer<OtherSize, OtherEncoding> & sRhs);
    // XP2 declaration 0x29fb6e0
    template<unsigned int OtherSize>
    const bool Assign(const ::String::Buffer<OtherSize, TEncoding> & sRhs);
    // XP2 declaration 0x27929d0
    template<unsigned int OtherSize>
    const bool Append(const ::String::Buffer<OtherSize, TEncoding> & sRhs);
    // XP2 declaration 0x2792a10
    // XP2 declaration 0x2792a50
    template<unsigned int Count>
    const bool AppendLiteral(const Buffer::CharType (& sz)[Count]);
    // XP2 declaration 0x2792a70
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateTo(typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount, size_t * puiConvertedStrLen) const;
};

} // namespace String
