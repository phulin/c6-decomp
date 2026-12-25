#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "String/Tokenizer.inl"

#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
}

namespace String {

static inline bool Contains(const char* characters, const char& character) {
    for (; *characters; ++characters)
        if (character == *characters) return true;
    return false;
}

// Linux Civ6 VA 0x3c84fbc
Tokenizer::Tokenizer()
    : m_acBuffer(nullptr), m_szSeparators(Base<ASCII>::EmptyString), m_uiBufferLength(0), m_uiBufferSize(0), m_bOwnsStringBuffer(false) {}

// Linux Civ6 VA 0x3c84fe6
Tokenizer::~Tokenizer() {
    if (m_bOwnsStringBuffer) Platform::FreeAligned(m_acBuffer);
}

// Linux Civ6 VA 0x3c850aa
void Tokenizer::SetString(const char* text, size_t length) {
    const size_t size = length + 1;
    if (!m_bOwnsStringBuffer || size > m_uiBufferSize) {
        if (m_bOwnsStringBuffer) Platform::FreeAligned(m_acBuffer);
        m_acBuffer = static_cast<char*>(
            Platform::MallocAligned(size, 16, "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h", 159, 5, 0));
        m_uiBufferSize = static_cast<uint32>(size);
    }
    Platform::memcpy(m_acBuffer, text, length);
    m_acBuffer[length] = 0;
    m_uiBufferLength = static_cast<uint32>(length);
    m_bOwnsStringBuffer = true;
}

// Linux Civ6 VA 0x3c85128
void Tokenizer::SetString(const char* text) { SetString(text, CharacterCount(text)); }

// Linux Civ6 VA 0x3c8517e
void Tokenizer::SetSeparatorCharacters(const char* separators) {
    m_sSeparators.Assign(separators);
    m_szSeparators = m_sSeparators.c_str();
}

// Linux Civ6 VA 0x3c85210
Tokenizer::iterator Tokenizer::Begin(ITERATION_TYPE type) {
    if (!m_acBuffer) return End(type);
    return ++iterator(nullptr, m_acBuffer - 1, this, type);
}

// Linux Civ6 VA 0x3c85264
const Tokenizer::iterator& Tokenizer::iterator::operator++() {
    if (m_pTokenizer && m_pTokenizer->m_acBuffer && (m_szStart || m_szEnd)) {
        const char* const end = m_pTokenizer->m_acBuffer + m_pTokenizer->m_uiBufferLength;
        const char* const separators = m_pTokenizer->m_szSeparators;
        m_szStart = m_szEnd + 1;
        while (m_szStart < end) {
            bool skip = true;
            if (!Contains(separators, *m_szStart)) skip = false;
            // Verbose iteration returns empty tokens too.
            if (m_eIterType == ITER_TYPE_VERBOSE) skip = false;
            if (!skip) break;
            ++m_szStart;
        }
        if (m_szStart >= end) {
            m_szStart = nullptr;
            m_szEnd = nullptr;
            return *this;
        }
        m_szEnd = m_szStart + 1;
        if (m_eIterType == ITER_TYPE_VERBOSE) m_szEnd = m_szStart;
        for (; *m_szEnd; ++m_szEnd) {
            if (Contains(separators, *m_szEnd)) {
                *m_szEnd = 0;
                break;
            }
        }
    }
    return *this;
}

} // namespace String
