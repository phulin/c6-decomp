#pragma once

#include "Libraries.hpp"

#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"

namespace Data {

struct VariantType {
    ::Data::VariantValueType m_type;
    ::Data::VariantModifierType m_modifiers;
    // XP2 declaration 0x206fd40
    VariantType();
    VariantType(::Data::VariantValueType, ::Data::VariantModifierType);
    // XP2 declaration 0x206fd20
    ::Data::VariantValueType GetType() const;
    ::Data::VariantModifierType GetModifiers() const;
    void Clear();
};

} // namespace Data
