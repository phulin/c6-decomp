#pragma once

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "CivTech/Libs/Types/Types_ptr64.h"

namespace String {

template<::String::Encoding TEncoding>
class Base {
public:
    using CharType = typename ::String::EncodingTraits<TEncoding>::CharacterType;
    static const CharType * const EmptyString;
protected:
    static const CharType Terminator;
    ::Types::ptr64<const CharType> m_sz;
public:
    Base();
    Base(const CharType *);
    ~Base();
    operator const CharType *() const;
    const CharType * c_str() const;
    bool IsEmpty() const;
    bool Equals(const CharType * text) const;
    int Compare(const CharType * text) const;
    int CompareNoCase(const CharType * text) const;
};

} // namespace String

#include <cstring>

namespace String {

// Linux Civ6 VA 0x468f900 (ASCII), 0x468f908 (UTF8)
template<Encoding E>
const typename Base<E>::CharType Base<E>::Terminator = 0;

// The instances live in String_Basic.cpp; MSVC reads them instead of folding the value.
extern template const char Base<ASCII>::Terminator;
extern template const char Base<UTF8>::Terminator;
#ifdef _WIN32
extern template const char16_t Base<UTF16>::Terminator;
extern template const wchar_t Base<WIDE_CHAR>::Terminator;
#endif
extern template const char* const Base<ASCII>::EmptyString;
extern template const char* const Base<UTF8>::EmptyString;

// Linux Civ6 VA 0x3c77874 (ASCII), 0x3c7805e (UTF8)
template<Encoding E>
Base<E>::Base() : m_sz(&Terminator) {}

// Linux Civ6 VA 0x3c77880
template<Encoding E>
Base<E>::Base(const CharType* text) : m_sz(text) {}

// Linux Civ6 VA 0x3c77884
template<Encoding E>
Base<E>::~Base() = default;

// Linux Civ6 VA 0x3c774f8
template<Encoding E>
Base<E>::operator const CharType*() const { return m_sz; }

// Linux Civ6 VA 0x3c774fc
template<Encoding E>
const typename Base<E>::CharType* Base<E>::c_str() const { return m_sz; }

// Linux Civ6 VA 0x3c776f4 (ASCII), 0x3c77ede (UTF8)
template<Encoding E>
bool Base<E>::IsEmpty() const { return *m_sz == Terminator; }

// Linux Civ6 VA 0x3c775e8 (ASCII), 0x3c77dd2 (UTF8)
template<Encoding E>
int Base<E>::Compare(const CharType* text) const {
    static_assert(E == ASCII || E == UTF8, "Only byte strings have been reconstructed");
    return text ? Platform::strcmp(m_sz, text) : 1;
}

// XP2 declaration 0x20f3400
const bool operator==(const ::String::Base<::String::ASCII>::CharType * szLhs, const ::String::Base<::String::ASCII> & sRhs);

enum CtorType { FORMAT = 0, };

template<::String::Encoding TEncoding> class TempT;

} // namespace String

#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"

namespace String {

template<Encoding E>
int Base<E>::CompareNoCase(const CharType* text) const {
    return text ? ::String::CompareNoCase(m_sz, text) : 1;
}

extern template int Base<WIDE_CHAR>::CompareNoCase(const wchar_t*) const;

// Linux XP2 RVA 0x20f3400
inline const bool operator==(const Base<ASCII>::CharType* szLhs, const Base<ASCII>& sRhs) {
    // The string's only member is this pointer.
    return szLhs && Equals(szLhs, reinterpret_cast<const Types::ptr64<const char>&>(sRhs));
}

} // namespace String
