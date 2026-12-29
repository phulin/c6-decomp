#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"

#include <cstring>

namespace Data {

// Linux XP2 RVA 0x2c729e0
template<class T>
TypedVariant::operator T*() {
    return GetAs<T>();
}

// Linux XP2 RVA 0x2c72af0
template<class T>
T* TypedVariant::GetAs() {
    return IsArray() ? static_cast<T*>(m_value.m_pBuffer) : nullptr;
}

// Linux XP2 RVA 0x2702d10
// Linux XP2 RVA 0x27ffcf0
// Linux XP2 RVA 0x281c730
// Linux XP2 RVA 0x28e3d30
// Linux XP2 RVA 0x28ec3c0
// Linux XP2 RVA 0x2b59630
// Linux XP2 RVA 0x2b59650
// Linux XP2 RVA 0x2c6a540
template<class T>
const T* TypedVariant::GetAs() const {
    return IsArray() ? static_cast<const T*>(m_value.m_pBuffer) : nullptr;
}

// Linux XP2 RVA 0x206f270
inline TypedVariant::operator unsigned int() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uiValue;
    }
    return 0;
}

// Linux XP2 RVA 0x28e3e40
inline TypedVariant::operator const TypedVariantMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}

// Linux XP2 RVA 0x28e5dd0
inline TypedVariant::operator const TypedVariantVector*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

} // namespace Data
