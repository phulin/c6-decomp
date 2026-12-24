#pragma once

#include "Data/TypedVariant.inl"

namespace Data {

// Linux XP2 RVA 0x206f150
inline const ArrayVariant& TypedVariant::GetValue() const { return m_value; }

// Linux XP2 RVA 0x29fc1b0
inline ArrayVariant::operator bool() const { return m_bValue; }

// Linux XP2 RVA 0x206f0d0
inline TypedVariant::operator int() const {
    int32 value = 0;
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64) {
            std::memcpy(&value, &m_value, sizeof(value));
        }
    }
    return value;
}

} // namespace Data
