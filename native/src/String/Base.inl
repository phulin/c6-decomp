#pragma once

#include "String/Base.hpp"
#include "Types/ptr64.inl"

#include <cstring>

namespace String {

// Linux Civ6 VA 0x468f900 (ASCII), 0x468f908 (UTF8)
template<Encoding E>
const typename Base<E>::CharType Base<E>::Terminator{};

// Linux Civ6 VA 0x53d2900 (ASCII), 0x53d2910 (UTF8)
template<Encoding E>
const typename Base<E>::CharType* const Base<E>::EmptyString = &Terminator;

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
bool Base<E>::IsEmpty() const { return *m_sz == CharType{}; }

// Linux Civ6 VA 0x3c775e8 (ASCII), 0x3c77dd2 (UTF8)
template<Encoding E>
int Base<E>::Compare(const CharType* text) const {
    static_assert(E == ASCII || E == UTF8, "Only byte strings have been reconstructed");
    return text ? std::strcmp(m_sz, text) : 1;
}

} // namespace String
