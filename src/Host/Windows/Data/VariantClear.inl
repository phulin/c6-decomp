#pragma once

#include "Variant.inl"

namespace Data {

inline void ArrayVariant::Clear() {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pBuffer = nullptr;
}

inline void TypedVariant::Clear() {
    m_type.Clear();
    m_value.Clear();
}

} // namespace Data
