#include "Data/KeyedTypedVariant.hpp"

#include "Data/Variant.inl"
#include <utility>

namespace Data {

// Linux Civ6 VA 0x3964a00
KeyedTypedVariant::KeyedTypedVariant() : m_key(0) {}

// Linux Civ6 VA 0x3964a10
KeyedTypedVariant::KeyedTypedVariant(const KeyedTypedVariant& source)
    : m_key(source.m_key), m_kVariant(source.m_kVariant) {}

// Linux Civ6 VA 0x3964a30
KeyedTypedVariant::KeyedTypedVariant(KeyedTypedVariant&& source)
    : m_key(source.m_key), m_kVariant(std::move(source.m_kVariant)) {
    source.m_kVariant.Clear();
}

// Linux Civ6 VA 0x3964a80
KeyedTypedVariant::KeyedTypedVariant(VariantKey key) : m_key(key) {}

// Linux Civ6 VA 0x3964a90
KeyedTypedVariant::KeyedTypedVariant(VariantKey key, const TypedVariant& value) : m_key(key), m_kVariant(value) {}

// Linux Civ6 VA 0x3964aa0
KeyedTypedVariant& KeyedTypedVariant::operator=(KeyedTypedVariant&& source) {
    m_key = source.m_key;
    m_kVariant = std::move(source.m_kVariant);
    return *this;
}

// Linux Civ6 VA 0x3964ac0
KeyedTypedVariant& KeyedTypedVariant::operator=(const KeyedTypedVariant& source) {
    m_key = source.m_key;
    m_kVariant = source.m_kVariant;
    return *this;
}

} // namespace Data
