#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"

namespace Data {

using Flags = ArrayVariant::ElementFlags;

// Linux Civ6 VA 0x396b090
inline VariantType::VariantType(VariantValueType type, VariantModifierType modifiers)
    : m_type(type), m_modifiers(modifiers) {}

// Linux Civ6 VA 0x3962330
inline VariantModifierType VariantType::GetModifiers() const { return m_modifiers; }

// Linux Civ6 VA 0x395e170
inline void VariantType::Clear() {
    m_type = VariantValueType::dvt_None;
    m_modifiers = VariantModifierType::dvt_NoModifiers;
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

// Linux Civ6 VA 0x395e180
inline void TypedVariant::SetType(VariantValueType type) { m_type.m_type = type; }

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

} // namespace Data
