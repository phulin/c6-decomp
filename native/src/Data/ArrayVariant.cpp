#include "Data/ArrayVariant.hpp"

namespace Data {

// Linux XP2 RVA 0x206fd50
ArrayVariant::ArrayVariant()
    : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}

// Linux XP2 RVA 0x206fd30
bool ArrayVariant::HasFlag(ElementFlags flags) const {
    return (m_uiElementCount & static_cast<uint>(flags)) != 0;
}

// Linux XP2 RVA 0x2d40380
void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}

// Linux XP2 RVA 0x206fd70
void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}

// Linux XP2 RVA 0x28ec5b0
void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}

} // namespace Data
