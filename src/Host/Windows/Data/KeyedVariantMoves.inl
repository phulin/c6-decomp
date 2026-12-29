#pragma once

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "VariantClear.inl"
#include <utility>

namespace Data {

// Linux Civ6 VA 0x3964a30
inline KeyedTypedVariant::KeyedTypedVariant(KeyedTypedVariant&& source)
    : m_key(source.m_key), m_kVariant(std::move(source.m_kVariant)) {
    source.m_kVariant.Clear();
}

// Linux Civ6 VA 0x3964a80
inline KeyedTypedVariant::KeyedTypedVariant(VariantKey key) : m_key(key) {}

// Linux Civ6 VA 0x3964aa0
inline KeyedTypedVariant& KeyedTypedVariant::operator=(KeyedTypedVariant&& source) {
    m_key = source.m_key;
    m_kVariant = std::move(source.m_kVariant);
    return *this;
}

} // namespace Data
