#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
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
namespace Data {
inline void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}
}
namespace Data {
inline void ArrayVariant::SetFlags(ElementFlags flags) {
    m_uiElementCount |= static_cast<uint>(flags) & static_cast<uint>(ElementFlags::FlagsMask);
}
}
namespace Data {
inline void ArrayVariant::Set(uint size, uint count, void* buffer, uint flags) {
    m_uiElementSize = size;
    m_uiElementCount = count;
    m_pBuffer = buffer;
    SetFlags(static_cast<ElementFlags>(flags | static_cast<uint>(ElementFlags::ValueIsArray)));
}
}
namespace Data {
inline void ArrayVariant::Set(float value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_fValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(int64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_ilValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(uint64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_uilValue = value;
}
}
namespace Data {
inline ArrayVariant::operator int() const { return m_iValue; }
}
namespace Data {
inline ArrayVariant::operator unsigned int() const { return m_uiValue; }
}
namespace Data {
inline ArrayVariant::operator const char*() const { return m_pchBuffer; }
}
