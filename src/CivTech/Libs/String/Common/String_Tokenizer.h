#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace String {

class Tokenizer {
    class iterator;
    enum ITERATION_TYPE { ITER_TYPE_DEFAULT = 0, ITER_TYPE_VERBOSE = 1, };
    class iterator {
        friend class Tokenizer;
        char * m_szStart;
        char * m_szEnd;
        const ::String::Tokenizer * m_pTokenizer;
        ::String::Tokenizer::ITERATION_TYPE m_eIterType;
    public:
        iterator();
        // XP2 declaration 0x2d70c10
        char * operator*() const;
        const bool operator==(const ::String::Tokenizer::iterator &) const;
        // XP2 declaration 0x2d70be0
        const bool operator!=(const ::String::Tokenizer::iterator & kRhs) const;
        const ::String::Tokenizer::iterator operator++(int);
        const ::String::Tokenizer::iterator & operator++();
        const ::String::Tokenizer::iterator operator--(int);
        const ::String::Tokenizer::iterator & operator--();
    private:
        // XP2 declaration 0x2d70c20
        iterator(char * szStart, char * szEnd, const ::String::Tokenizer * pTokenizer, ::String::Tokenizer::ITERATION_TYPE eIterType);
    };
    char * m_acBuffer;
    const char * m_szSeparators;
    uint32 m_uiBufferLength;
    uint32 m_uiBufferSize;
    ::String::Basic m_sSeparators;
    bool m_bOwnsStringBuffer;
public:
    Tokenizer();
    ~Tokenizer();
    void SetString(char *, bool);
    void SetString(char *, size_t, bool);
    void SetString(const char *);
    void SetString(const char *, size_t);
    void SetSeparatorCharacters(const char *, bool);
    void SetSeparatorCharacters(const char *);
    uint GetCount(::String::Tokenizer::ITERATION_TYPE);
    ::String::Tokenizer::iterator Begin(::String::Tokenizer::ITERATION_TYPE);
    // XP2 declaration 0x2d70bf0
    ::String::Tokenizer::iterator End(::String::Tokenizer::ITERATION_TYPE eIterType);
private:
    Tokenizer(const ::String::Tokenizer &);
    const ::String::Tokenizer & operator=(const ::String::Tokenizer &);
    void Terminate(char *);
};

} // namespace String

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
