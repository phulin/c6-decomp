#pragma once
#include "Data/ArrayVariant.hpp"
namespace Data {
inline ArrayVariant::ArrayVariant()
    : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}
}
namespace Data {
inline bool ArrayVariant::HasFlag(ElementFlags flags) const {
    return (m_uiElementCount & static_cast<uint>(flags)) != 0;
}
}
namespace Data {
inline uint ArrayVariant::GetElementSize() const { return m_uiElementSize; }
}
namespace Data {
inline uint ArrayVariant::GetElementCount() const {
    return m_uiElementCount & static_cast<uint>(ElementFlags::ElementMask);
}
}
namespace Data {
inline void ArrayVariant::Clear() {
    m_pBuffer = nullptr;
    m_uiElementSize = 0;
    m_uiElementCount = 0;
}
}
