#pragma once

#include <cstdarg>
#include <cstddef>
#include <cstring>

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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
        operator CharType *() { return m_pBuffer->m_szBuffer; }
        // XP2 declaration 0x2a46bd0
        CharType * GetBuffer();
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
    CharType m_szBuffer[SIZE];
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
    Buffer(const CharType * szRhs);
    Buffer(const CharType *, const size_t);
    // XP2 declaration 0x2d69e40
    Buffer(::String::CtorType, const CharType * szFormat, ...);
protected:
    // XP2 declaration 0x2d6a370
    void FormatCtorBodyV(const CharType * szFormat, va_list  vaArgs);
public:
    // XP2 declaration 0x2907360
    const bool operator==(const Buffer & sRhs) const;
    const bool operator!=(const Buffer &) const;
    const bool operator==(const Base &) const;
    const bool operator!=(const Base &) const;
    // XP2 declaration 0x2907480
    const bool operator==(const CharType * szRhs) const;
    const bool operator!=(const CharType *) const;
    // XP2 declaration 0x2915890
    // XP2 declaration 0x2d4d9c0
    const Buffer & operator=(const Buffer & sRhs);
    // XP2 declaration 0x2694800
    const Buffer & operator=(const CharType * sz);
    // XP2 declaration 0x29fb970
    const Buffer & operator+=(const CharType * sz);
    const Buffer & operator+=(CharType);
    // XP2 declaration 0x2694860
    // XP2 declaration 0x29079e0
    const bool Assign(const CharType * sz);
    // XP2 declaration 0x2694a50
    // XP2 declaration 0x2907b60
    // XP2 declaration 0x2d45b00
    // XP2 declaration 0x2d45c30
    // XP2 declaration 0x2d45c90
    // XP2 declaration 0x2d45e90
    const bool Assign(const CharType * sz, size_t uiLength);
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
    void Resize(uint, CharType);
    const CharType * Substring(uint) const;
    ::String::TempT<TEncoding> Substring(uint, uint) const;
    CharType & operator[](uint);
    CharType & operator[](int);
    const CharType operator[](uint) const;
    const CharType operator[](int) const;
    // XP2 declaration 0x27953a0
    const bool Append(const CharType * szAppend, size_t uiLength);
    void AppendF(const CharType *, ...);
    const bool Append(const CharType *);
    const bool Append(CharType);
    const bool Prepend(const CharType *, size_t);
    const bool Prepend(const CharType *);
    const bool Prepend(CharType);
    const bool Insert(uint, const CharType *);
    void Replace(CharType, CharType);
    // XP2 declaration 0x2915850
    const bool Replace(const CharType * szOld, const CharType * szNew);
    // XP2 declaration 0x29158d0
    // XP2 declaration 0x29650b0
    // XP2 declaration 0x2c72a60
    // XP2 declaration 0x2cfbee0
    const bool Format(const CharType * szFormat, ...);
    // XP2 declaration 0x2915960
    // XP2 declaration 0x2965240
    // XP2 declaration 0x2c72b20
    // XP2 declaration 0x2cfe860
    // XP2 declaration 0x2d6a390
    const bool FormatV(const CharType * szFormat, va_list  vaArgs);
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
    Writer GetBufferWriter();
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
    const bool AppendLiteral(const CharType (& sz)[Count]);
    // XP2 declaration 0x2792a70
    template<::String::Encoding OtherEncoding>
    ::Platform::ConvertStringResult TranslateTo(typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount, size_t * puiConvertedStrLen) const;
};

} // namespace String

#include "CivTech/Libs/Types/Types_IOPath.h"

namespace String {

template<unsigned int SIZE>
class BufferIOPath : public ::String::Buffer<SIZE, ::String::IOPathEncoding> {
public:
    // XP2 declaration 0x2792990
    BufferIOPath();
    // XP2 declaration 0x2907b00
    BufferIOPath(const BufferIOPath & sRhs);
    // XP2 declaration 0x2907990
    BufferIOPath(const ::Types::IOPath * szRhs);
    BufferIOPath(const ::Types::IOPath *, const uint);
};

// Linux XP2 RVA 0x2792990
template<unsigned N>
BufferIOPath<N>::BufferIOPath() = default;

// Linux XP2 RVA 0x2907b00
template<unsigned N>
BufferIOPath<N>::BufferIOPath(const BufferIOPath& other) = default;

// Linux XP2 RVA 0x2907990
template<unsigned N>
BufferIOPath<N>::BufferIOPath(const ::Types::IOPath* text)
    : Buffer<N, IOPathEncoding>(text) {}

} // namespace String

#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"

namespace Platform {
void* memcpy(void*, const void*, std::size_t);
int wcscmp(const wchar_t*, const wchar_t*);
}

namespace String {

// Linux XP2 RVA 0x2795340
template<unsigned N, Encoding E>
template<Encoding OtherEncoding>
Platform::ConvertStringResult Buffer<N, E>::TranslateFrom(
    const typename EncodingTraits<OtherEncoding>::CharacterType * szFrom, size_t uiFromLength) {
    size_t n;
    const auto r = Translator::Translate<E, OtherEncoding>(m_szBuffer, N, szFrom, uiFromLength, &n);
    m_uiLength = static_cast<uint32>(n);
    return r;
}

// Linux XP2 RVA 0x27929a0
template<unsigned N, Encoding E>
template<Encoding OtherEncoding>
Platform::ConvertStringResult Buffer<N, E>::TranslateFrom(
    const typename EncodingTraits<OtherEncoding>::CharacterType * szFrom) {
    return TranslateFrom<OtherEncoding>(szFrom, SafeLength(szFrom));
}

// Linux XP2 RVA 0x2d327f0
template<unsigned N, Encoding E>
template<Encoding OtherEncoding, unsigned OtherSize>
Platform::ConvertStringResult Buffer<N, E>::TranslateFrom(const Buffer<OtherSize, OtherEncoding> & sRhs) {
    return TranslateFrom<OtherEncoding>(sRhs.c_str(), sRhs.GetLength());
}

// Linux XP2 RVA 0x2c6af90
template<unsigned N, Encoding E>
Buffer<N, E>::Writer::Writer(Buffer* buffer) : m_pBuffer(buffer) {}

// Linux XP2 RVA 0x2c6a3c0

// Linux XP2 RVA 0x2a46bd0
template<unsigned N, Encoding E>
typename Buffer<N, E>::CharType* Buffer<N, E>::Writer::GetBuffer() {
    return m_pBuffer->m_szBuffer;
}

// Linux XP2 RVA 0x2c6a3e0
template<unsigned N, Encoding E>
Buffer<N, E>::Writer::~Writer() {
    m_pBuffer->m_uiLength = static_cast<uint32>(Length(m_pBuffer->m_szBuffer));
}

// Linux XP2 RVA 0x2c6a3b0
template<unsigned N, Encoding E>
typename Buffer<N, E>::Writer Buffer<N, E>::GetBufferWriter() {
    return Writer(this);
}

// Linux XP2 RVA 0x2694840
template<unsigned N, Encoding E>
Buffer<N, E>::Buffer() : Base(m_szBuffer), m_uiLength(0) {
    m_szBuffer[0] = Base::Terminator;
}

// Linux XP2 RVA 0x2694a00
template<unsigned N, Encoding E>
Buffer<N, E>::Buffer(const Buffer& other) : Base(m_szBuffer) {
    Assign(other.m_sz, other.GetLength());
}

// Linux XP2 RVA 0x29079a0
// Linux XP2 RVA 0x2915610
template<unsigned N, Encoding E>
Buffer<N, E>::Buffer(const CharType* text) : Base(m_szBuffer) {
    Assign(text);
}

// Linux XP2 RVA 0x2915890
template<unsigned N, Encoding E>
const Buffer<N, E>& Buffer<N, E>::operator=(const Buffer& other) {
    Assign(other.m_sz, other.GetLength());
    return *this;
}

// Linux XP2 RVA 0x2694800
template<unsigned N, Encoding E>
const Buffer<N, E>& Buffer<N, E>::operator=(const CharType* text) {
    Assign(text);
    return *this;
}

// Linux XP2 RVA 0x2694860
template<unsigned N, Encoding E>
const bool Buffer<N, E>::Assign(const CharType* text) {
    const std::size_t size = SafeLength(text) + 1;
    if (size > N) {
        Platform::memcpy(m_szBuffer, text, N * sizeof(CharType));
        m_szBuffer[N - 1] = 0;
        m_uiLength = N - 1;
        return false;
    }
    if (size > 1) {
        Platform::memcpy(m_szBuffer, text, size * sizeof(CharType));
        m_uiLength = static_cast<uint32>(size - 1);
        return true;
    }
    m_szBuffer[0] = Base::Terminator;
    m_uiLength = 0;
    return true;
}

// Linux XP2 RVA 0x2915850
template<unsigned N, Encoding E>
const bool Buffer<N, E>::Replace(const CharType* oldText, const CharType* newText) {
    const bool result = ::String::Replace(m_szBuffer, N, oldText, newText);
    m_uiLength = static_cast<uint32>(Length(m_szBuffer));
    return result;
}

// Linux XP2 RVA 0x2694a50
template<unsigned N, Encoding E>
const bool Buffer<N, E>::Assign(const CharType* text, size_t length) {
    if (length >= N) {
        Platform::memcpy(m_szBuffer, text, N * sizeof(CharType));
        m_szBuffer[N - 1] = 0;
        m_uiLength = N - 1;
        return false;
    }
    if (length > 0) {
        Platform::memcpy(m_szBuffer, text, length * sizeof(CharType));
        m_szBuffer[length] = 0;
        m_uiLength = static_cast<uint32>(length);
        return true;
    }
    m_szBuffer[0] = Base::Terminator;
    m_uiLength = 0;
    return true;
}

// Linux XP2 RVA 0x2694ab0
template<unsigned N, Encoding E>
const size_t Buffer<N, E>::GetLength() const { return m_uiLength; }

// Linux XP2 RVA 0x2781480
template<unsigned N, Encoding E>
const size_t Buffer<N, E>::GetBufferSize() const { return N; }

// Linux XP2 RVA 0x2907360
template<unsigned N, Encoding E>
const bool Buffer<N, E>::operator==(const Buffer& other) const {
    return ::String::Equals(this->m_sz, other.m_sz);
}

// Linux XP2 RVA 0x2907480
template<unsigned N, Encoding E>
const bool Buffer<N, E>::operator==(const CharType* text) const {
    return text && ::String::Equals(this->m_sz, text);
}

} // namespace String

namespace String {

template<unsigned Size, Encoding E>
void Buffer<Size, E>::FormatCtorBodyV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length < Size) {
        FormatBufferV(m_szBuffer, Size, format, arguments);
        m_uiLength = static_cast<uint32>(length);
    } else {
        m_uiLength = 0;
        m_szBuffer[0] = Base::Terminator;
    }
}

template<unsigned Size, Encoding E>
Buffer<Size, E>::Buffer(::String::CtorType, const CharType* format, ...) : Base(m_szBuffer) {
    va_list arguments;
    va_start(arguments, format);
    FormatCtorBodyV(format, arguments);
    va_end(arguments);
}

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length < Size) {
        FormatBufferV(m_szBuffer, Size, format, arguments);
        m_uiLength = static_cast<uint32>(length);
        return true;
    }
    return false;
}

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::Format(const CharType* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const bool result = FormatV(format, arguments);
    va_end(arguments);
    return result;
}

template<unsigned Size, Encoding E>
template<unsigned OtherSize>
const bool Buffer<Size, E>::Assign(const Buffer<OtherSize, E>& text) { return Assign(text.c_str(), text.GetLength()); }

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::Append(const CharType* text, size_t length) {
    if (length > 0) {
        const size_t total = m_uiLength + length;
        if (total < Size) {
            Platform::memcpy(m_szBuffer + m_uiLength, text, length * sizeof(CharType));
            m_szBuffer[total] = Base::Terminator;
            m_uiLength = static_cast<uint32>(total);
            return true;
        } else {
            if (m_uiLength + 1 < Size) {
                Platform::memcpy(m_szBuffer + m_uiLength, text, (Size - m_uiLength) * sizeof(CharType));
                m_szBuffer[Size - 1] = Base::Terminator;
                m_uiLength = Size - 1;
            }
            return false;
        }
    }
    return true;
}

template<unsigned Size, Encoding E>
const Buffer<Size, E>& Buffer<Size, E>::operator+=(const CharType* text) {
    Append(text, SafeLength(text));
    return *this;
}

} // namespace String
