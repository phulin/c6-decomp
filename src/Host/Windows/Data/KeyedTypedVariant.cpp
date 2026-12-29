#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include <utility>

namespace Data {

// Linux Civ6 VA 0x3964a00
KeyedTypedVariant::KeyedTypedVariant() : m_key(0) {}

// Linux Civ6 VA 0x3964a10
KeyedTypedVariant::KeyedTypedVariant(const KeyedTypedVariant& source)
    : m_key(source.m_key), m_kVariant(source.m_kVariant) {}

// Linux Civ6 VA 0x3964a90
KeyedTypedVariant::KeyedTypedVariant(VariantKey key, const TypedVariant& value) : m_key(key), m_kVariant(value) {}

// Linux Civ6 VA 0x3964ac0
KeyedTypedVariant& KeyedTypedVariant::operator=(const KeyedTypedVariant& source) {
    m_key = source.m_key;
    m_kVariant = source.m_kVariant;
    return *this;
}

} // namespace Data
