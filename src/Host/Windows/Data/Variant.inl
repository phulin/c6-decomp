#pragma once

// The inline half of Civ6's Data_Variant.h. Civ6 exports these as weak symbols.
// Callers need the bodies: Clang drops exception cleanup around calls that it
// can see do not throw, which changes the code of the caller.

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"


namespace Data {

using Flags = ArrayVariant::ElementFlags;

// Linux Civ6 VA 0x2f63810
inline VariantType::VariantType() : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}

// Linux Civ6 VA 0x396b090
inline VariantType::VariantType(VariantValueType type, VariantModifierType modifiers)
    : m_type(type), m_modifiers(modifiers) {}

// Linux Civ6 VA 0x2f63c20
inline VariantValueType VariantType::GetType() const { return m_type; }

// Linux Civ6 VA 0x3962330
inline VariantModifierType VariantType::GetModifiers() const { return m_modifiers; }

// Linux Civ6 VA 0x395e170
inline void VariantType::Clear() {
    m_type = VariantValueType::dvt_None;
    m_modifiers = VariantModifierType::dvt_NoModifiers;
}

// Linux Civ6 VA 0x2f63820
inline ArrayVariant::ArrayVariant() : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}

// Linux Civ6 VA 0x2f63c30
inline bool ArrayVariant::HasFlag(ElementFlags flags) const { return (m_uiElementCount & static_cast<uint>(flags)) != 0; }

// Linux Civ6 VA 0x2f63c50
inline uint ArrayVariant::GetElementSize() const { return m_uiElementSize; }

// Linux Civ6 VA 0x2f63c40
inline uint ArrayVariant::GetElementCount() const { return m_uiElementCount & static_cast<uint>(Flags::ElementMask); }

// Linux Civ6 VA 0x3246a40
inline void ArrayVariant::SetFlags(ElementFlags flags) {
    m_uiElementCount |= static_cast<uint>(flags) & static_cast<uint>(Flags::FlagsMask);
}

// Linux Civ6 VA 0x3246a20
inline void ArrayVariant::Set(uint size, uint count, void* buffer, uint flags) {
    m_uiElementSize = size;
    m_uiElementCount = count;
    m_pBuffer = buffer;
    SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::ValueIsArray)));
}

// Linux Civ6 VA 0x31d5a00
inline void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}

// Linux Civ6 VA 0x31d5a20
inline void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}

// Linux Civ6 VA 0x31ed0b0
inline void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}

// Linux Civ6 VA 0x31f8990
inline void ArrayVariant::Set(float value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_fValue = value;
}

// Linux Civ6 VA 0x3962610
inline void ArrayVariant::Set(int64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(Flags::ValueIsLong);
    m_ilValue = value;
}

// Linux Civ6 VA 0x3962630
inline void ArrayVariant::Set(uint64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(Flags::ValueIsLong);
    m_uilValue = value;
}

// Linux Civ6 VA 0x395e1d0
inline void ArrayVariant::Set(TypedVariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantMap)));
}

// Linux Civ6 VA 0x395e1f0
inline void ArrayVariant::Set(TypedVariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVector)));
}

// Linux Civ6 VA 0x395e210
inline void ArrayVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVectorMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVectorMap)));
}

// Linux Civ6 VA 0x395ee70
inline void ArrayVariant::Set(VariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantMap)));
}

// Linux Civ6 VA 0x395ee90
inline void ArrayVariant::Set(VariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantVector)));
}

// Linux Civ6 VA 0x2f63330
inline VariantValueType TypedVariant::GetType() const { return m_type.GetType(); }

// Linux Civ6 VA 0x2f634d0
inline uint TypedVariant::GetElementSize() const { return m_value.GetElementSize(); }

// Linux Civ6 VA 0x2f634c0
inline uint TypedVariant::GetElementCount() const { return m_value.GetElementCount(); }

// Linux Civ6 VA 0x2f634a0
inline bool TypedVariant::IsArray() const { return m_value.HasFlag(Flags::ValueIsArray); }

// Linux Civ6 VA 0x31a2d10
inline const ArrayVariant& TypedVariant::GetValue() const { return m_value; }

// Linux Civ6 VA 0x395e180
inline void TypedVariant::SetType(VariantValueType type) { m_type.m_type = type; }

// Linux Civ6 VA 0x31d59f0
inline void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31d5a10
inline void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31ed0a0
inline void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31f8980
inline void TypedVariant::Set(float value) {
    m_type.m_type = VariantValueType::dvt_Float;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x3962240
inline void TypedVariant::Set(int64 value) {
    m_type.m_type = VariantValueType::dvt_Int64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x3962280
inline void TypedVariant::Set(uint64 value) {
    m_type.m_type = VariantValueType::dvt_UInt64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x395e190
inline void TypedVariant::Set(TypedVariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395e1b0
inline void TypedVariant::Set(TypedVariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVector;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(vector, flags);
}

// Linux Civ6 VA 0x395e1c0
inline void TypedVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395ecb0
inline void TypedVariant::Set(VariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x31d5150
inline TypedVariant::TypedVariant(bool value) { Set(value); }

// Linux Civ6 VA 0x31d5180
inline TypedVariant::TypedVariant(int32 value) { Set(value); }

// Linux Civ6 VA 0x31ec730
inline TypedVariant::TypedVariant(uint32 value) { Set(value); }

// Linux Civ6 VA 0x31f8930
inline TypedVariant::TypedVariant(float value) { Set(value); }

// Linux Civ6 VA 0x3962250
inline TypedVariant::TypedVariant(int64 value) { Set(value); }

// Linux Civ6 VA 0x3962290
inline TypedVariant::TypedVariant(uint64 value) { Set(value); }

// Linux Civ6 VA 0x3964ae0
inline TypedVariant::TypedVariant(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x31cdec0
inline TypedVariant::operator const TypedVariantVectorMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap ? m_value.m_pkTypedVariantVectorMap : nullptr;
}

// Linux Civ6 VA 0x396a6e0
inline Variant::Variant() : m_uiValue(0) {}

// Linux Civ6 VA 0x396aaf0
inline Variant::Variant(bool value) : m_bValue(value) {}

// Linux Civ6 VA 0x396ab10
inline Variant::Variant(int32 value) : m_iValue(value) {}

// Linux Civ6 VA 0x396ab20
inline Variant::Variant(uint32 value) : m_uiValue(value) {}

// Linux Civ6 VA 0x396ab30
inline Variant::Variant(float value) : m_fValue(value) {}

// Linux Civ6 VA 0x39624b0
template<>
inline void* const* TypedVariant::GetAs<void*>() const {
    return IsArray() ? static_cast<void* const*>(m_value.m_pBuffer) : nullptr;
}

inline TypedVariant::operator uint64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_uiValue;
    }
    return 0;
}

inline TypedVariant::operator int64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_ilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_iValue;
    }
    return 0;
}

} // namespace Data
