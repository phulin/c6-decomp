#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"

namespace Data {

// Linux XP2 RVA 0x2c4f1c0
inline TypedVariant::operator TypedVariantVector*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

} // namespace Data
