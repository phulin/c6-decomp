#pragma once

#include "String/Base.hpp"
#include "Types/ptr64.inl"

namespace String {

// Linux Civ6 VA 0x3c77874
template<Encoding E>
Base<E>::Base() {
    static const CharType terminator{};
    m_sz = &terminator;
}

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

} // namespace String
