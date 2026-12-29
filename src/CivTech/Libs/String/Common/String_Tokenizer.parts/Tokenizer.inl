#pragma once

#include "CivTech/Libs/String/Common/String_Tokenizer.h"

namespace String {

// Linux XP2 RVA 0x2d70bf0
inline Tokenizer::iterator Tokenizer::End(ITERATION_TYPE type) { return iterator(nullptr, nullptr, this, type); }

// Linux XP2 RVA 0x2d70c20
inline Tokenizer::iterator::iterator(char* start, char* end, const Tokenizer* tokenizer, ITERATION_TYPE type)
    : m_szStart(start), m_szEnd(end), m_pTokenizer(tokenizer), m_eIterType(type) {}

// Linux XP2 RVA 0x2d70c10
inline char* Tokenizer::iterator::operator*() const { return m_szStart; }

// Linux XP2 RVA 0x2d70be0
inline const bool Tokenizer::iterator::operator!=(const iterator& other) const { return m_szStart != other.m_szStart; }

} // namespace String
