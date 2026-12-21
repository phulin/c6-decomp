#pragma once

#include "String/Buffer.hpp"
#include "String/Base.inl"

#include <cstring>
#include <string>
#include <type_traits>

namespace String {

// XP2 0x2c6a040 in Deal_Instance.cpp. Each translation unit has a
// local copy of the character-count helper.
static std::size_t Length(const char* text) {
    return std::strlen(text);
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
    if constexpr (std::is_same<CharType, char>::value)
        m_pBuffer->m_uiLength = static_cast<uint32>(Length(m_pBuffer->m_szBuffer));
    else
        m_pBuffer->m_uiLength = static_cast<uint32>(std::char_traits<CharType>::length(m_pBuffer->m_szBuffer));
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
    return Assign(text, text ? std::char_traits<CharType>::length(text) : 0);
}

// Linux XP2 RVA 0x2694a50
template<unsigned N, Encoding E>
const bool Buffer<N, E>::Assign(const CharType* text, size_t length) {
    const size_t copied = length < N ? length : N;
    if (copied) std::memmove(m_szBuffer, text, copied * sizeof(CharType));
    const auto stored = length < N ? length : N - 1;
    m_szBuffer[stored] = 0;
    m_uiLength = static_cast<uint32>(stored);
    return length < N;
}

// Linux XP2 RVA 0x2694ab0
template<unsigned N, Encoding E>
const size_t Buffer<N, E>::GetLength() const { return m_uiLength; }

// Linux XP2 RVA 0x2781480
template<unsigned N, Encoding E>
const size_t Buffer<N, E>::GetBufferSize() const { return N; }

} // namespace String
