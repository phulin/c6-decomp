#pragma once

// The inline half of Civ6's Data_Variant.h. Civ6 exports these as weak symbols.
// Callers need the bodies: Clang drops exception cleanup around calls that it
// can see do not throw, which changes the code of the caller.

#include "Data/ArrayVariant.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/Variant.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantType.hpp"
#include "Data/VariantValueType.hpp"

// Variant.cpp emits every function so that each one can be compared.
#ifndef DATA_INLINE
#define DATA_INLINE inline
#endif

namespace Data {

using Flags = ArrayVariant::ElementFlags;

// Linux Civ6 VA 0x2f63810
DATA_INLINE VariantType::VariantType() : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}

// Linux Civ6 VA 0x396b090
DATA_INLINE VariantType::VariantType(VariantValueType type, VariantModifierType modifiers)
    : m_type(type), m_modifiers(modifiers) {}

// Linux Civ6 VA 0x2f63c20
DATA_INLINE VariantValueType VariantType::GetType() const { return m_type; }

// Linux Civ6 VA 0x3962330
DATA_INLINE VariantModifierType VariantType::GetModifiers() const { return m_modifiers; }

// Linux Civ6 VA 0x395e170
DATA_INLINE void VariantType::Clear() {
    m_type = VariantValueType::dvt_None;
    m_modifiers = VariantModifierType::dvt_NoModifiers;
}

// Linux Civ6 VA 0x2f63820
DATA_INLINE ArrayVariant::ArrayVariant() : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}

// Linux Civ6 VA 0x2f63c30
DATA_INLINE bool ArrayVariant::HasFlag(ElementFlags flags) const { return (m_uiElementCount & static_cast<uint>(flags)) != 0; }

// Linux Civ6 VA 0x2f63c50
DATA_INLINE uint ArrayVariant::GetElementSize() const { return m_uiElementSize; }

// Linux Civ6 VA 0x2f63c40
DATA_INLINE uint ArrayVariant::GetElementCount() const { return m_uiElementCount & static_cast<uint>(Flags::ElementMask); }

// Linux Civ6 VA 0x3246a40
DATA_INLINE void ArrayVariant::SetFlags(ElementFlags flags) {
    m_uiElementCount |= static_cast<uint>(flags) & static_cast<uint>(Flags::FlagsMask);
}

// Linux Civ6 VA 0x3246a20
DATA_INLINE void ArrayVariant::Set(uint size, uint count, void* buffer, uint flags) {
    m_uiElementSize = size;
    m_uiElementCount = count;
    m_pBuffer = buffer;
    SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::ValueIsArray)));
}

// Linux Civ6 VA 0x31d5a00
DATA_INLINE void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}

// Linux Civ6 VA 0x31d5a20
DATA_INLINE void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}

// Linux Civ6 VA 0x31ed0b0
DATA_INLINE void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}

// Linux Civ6 VA 0x31f8990
DATA_INLINE void ArrayVariant::Set(float value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_fValue = value;
}

// Linux Civ6 VA 0x3962610
DATA_INLINE void ArrayVariant::Set(int64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(Flags::ValueIsLong);
    m_ilValue = value;
}

// Linux Civ6 VA 0x3962630
DATA_INLINE void ArrayVariant::Set(uint64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(Flags::ValueIsLong);
    m_uilValue = value;
}

// Linux Civ6 VA 0x395e1d0
DATA_INLINE void ArrayVariant::Set(TypedVariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantMap)));
}

// Linux Civ6 VA 0x395e1f0
DATA_INLINE void ArrayVariant::Set(TypedVariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVector)));
}

// Linux Civ6 VA 0x395e210
DATA_INLINE void ArrayVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVectorMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVectorMap)));
}

// Linux Civ6 VA 0x395ee70
DATA_INLINE void ArrayVariant::Set(VariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantMap)));
}

// Linux Civ6 VA 0x395ee90
DATA_INLINE void ArrayVariant::Set(VariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantVector)));
}

// Linux Civ6 VA 0x32b55e0
DATA_INLINE ArrayVariant::operator float() const { return m_fValue; }

// Linux Civ6 VA 0x2f62db0
DATA_INLINE TypedVariant::TypedVariant() {}

// Linux Civ6 VA 0x2f63330
DATA_INLINE VariantValueType TypedVariant::GetType() const { return m_type.GetType(); }

// Linux Civ6 VA 0x2f634d0
DATA_INLINE uint TypedVariant::GetElementSize() const { return m_value.GetElementSize(); }

// Linux Civ6 VA 0x2f634c0
DATA_INLINE uint TypedVariant::GetElementCount() const { return m_value.GetElementCount(); }

// Linux Civ6 VA 0x2f634a0
DATA_INLINE bool TypedVariant::IsArray() const { return m_value.HasFlag(Flags::ValueIsArray); }

// Linux Civ6 VA 0x31a2d10
DATA_INLINE const ArrayVariant& TypedVariant::GetValue() const { return m_value; }

// Linux Civ6 VA 0x395e180
DATA_INLINE void TypedVariant::SetType(VariantValueType type) { m_type.m_type = type; }

// Linux Civ6 VA 0x31d59f0
DATA_INLINE void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31d5a10
DATA_INLINE void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31ed0a0
DATA_INLINE void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x31f8980
DATA_INLINE void TypedVariant::Set(float value) {
    m_type.m_type = VariantValueType::dvt_Float;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x3962240
DATA_INLINE void TypedVariant::Set(int64 value) {
    m_type.m_type = VariantValueType::dvt_Int64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x3962280
DATA_INLINE void TypedVariant::Set(uint64 value) {
    m_type.m_type = VariantValueType::dvt_UInt64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux Civ6 VA 0x395e190
DATA_INLINE void TypedVariant::Set(TypedVariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395e1b0
DATA_INLINE void TypedVariant::Set(TypedVariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVector;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(vector, flags);
}

// Linux Civ6 VA 0x395e1c0
DATA_INLINE void TypedVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395ecb0
DATA_INLINE void TypedVariant::Set(VariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x31d5150
DATA_INLINE TypedVariant::TypedVariant(bool value) { Set(value); }

// Linux Civ6 VA 0x31d5180
DATA_INLINE TypedVariant::TypedVariant(int32 value) { Set(value); }

// Linux Civ6 VA 0x31ec730
DATA_INLINE TypedVariant::TypedVariant(uint32 value) { Set(value); }

// Linux Civ6 VA 0x31f8930
DATA_INLINE TypedVariant::TypedVariant(float value) { Set(value); }

// Linux Civ6 VA 0x3962250
DATA_INLINE TypedVariant::TypedVariant(int64 value) { Set(value); }

// Linux Civ6 VA 0x3962290
DATA_INLINE TypedVariant::TypedVariant(uint64 value) { Set(value); }

// Linux Civ6 VA 0x3964ae0
DATA_INLINE TypedVariant::TypedVariant(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x31cdec0
DATA_INLINE TypedVariant::operator const TypedVariantVectorMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap ? m_value.m_pkTypedVariantVectorMap : nullptr;
}

// Linux Civ6 VA 0x396a6e0
DATA_INLINE Variant::Variant() : m_uiValue(0) {}

// Linux Civ6 VA 0x396aaf0
DATA_INLINE Variant::Variant(bool value) : m_bValue(value) {}

// Linux Civ6 VA 0x396ab10
DATA_INLINE Variant::Variant(int32 value) : m_iValue(value) {}

// Linux Civ6 VA 0x396ab20
DATA_INLINE Variant::Variant(uint32 value) : m_uiValue(value) {}

// Linux Civ6 VA 0x396ab30
DATA_INLINE Variant::Variant(float value) : m_fValue(value) {}

// Linux Civ6 VA 0x39624b0
template<>
DATA_INLINE void* const* TypedVariant::GetAs<void*>() const {
    return IsArray() ? static_cast<void* const*>(m_value.m_pBuffer) : nullptr;
}

} // namespace Data
