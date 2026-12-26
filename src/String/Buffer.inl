#pragma once

#include "String/Buffer.hpp"
#include "String/Base.inl"

#include <cstring>
#include <cwchar>

namespace Platform {
void* memcpy(void*, const void*, std::size_t);
int wcscmp(const wchar_t*, const wchar_t*);
}

namespace String {

// XP2 0x2c6a040 in Deal_Instance.cpp. Each translation unit has a
// local copy of the character-count helper.
static std::size_t Length(const char* text) {
    return std::strlen(text);
}

// Linux XP2 RVA 0x28eaaf0
static std::size_t Length(const wchar_t* text) {
    return std::wcslen(text);
}

// Linux XP2 RVA 0x21643d0
static std::size_t SafeLength(const char* text) {
    return text ? std::strlen(text) : 0;
}

// Linux XP2 RVA 0x2d735f0
static std::size_t SafeLength(const wchar_t* text) {
    return text ? std::wcslen(text) : 0;
}

// Linux XP2 RVA 0x2905630
static bool Equals(const wchar_t* left, const wchar_t* right) {
    return Platform::wcscmp(left, right) == 0;
}

// Linux XP2 RVA 0x2c6af90
template<unsigned N, Encoding E>
Buffer<N, E>::Writer::Writer(Buffer* buffer) : m_pBuffer(buffer) {}

// Linux XP2 RVA 0x2c6a3c0
template<unsigned N, Encoding E>
Buffer<N, E>::Writer::operator CharType*() {
    return m_pBuffer->m_szBuffer;
}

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
    m_szBuffer[0] = 0;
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
    const std::size_t length = SafeLength(text);
    const std::size_t size = length + 1;
    if (size > N) {
        Platform::memcpy(m_szBuffer, text, N * sizeof(CharType));
        m_szBuffer[N - 1] = 0;
        m_uiLength = N - 1;
        return false;
    }
    if (size > 1) {
        Platform::memcpy(m_szBuffer, text, size * sizeof(CharType));
        m_uiLength = static_cast<uint32>(length);
        return true;
    }
    m_szBuffer[0] = 0;
    m_uiLength = 0;
    return true;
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
    m_szBuffer[0] = 0;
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
    return Equals(this->m_sz, other.m_sz);
}

// Linux XP2 RVA 0x2907480
template<unsigned N, Encoding E>
const bool Buffer<N, E>::operator==(const CharType* text) const {
    return text && Equals(this->m_sz, text);
}

} // namespace String
