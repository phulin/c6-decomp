#pragma once

#include "Data/TypedVariant.inl"

namespace Data {

// Linux XP2 RVA 0x2c4f1c0
inline TypedVariant::operator TypedVariantVector*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

} // namespace Data
