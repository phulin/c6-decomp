#pragma once
#include "Data/TypedVariant.hpp"
namespace Data {
inline TypedVariant::TypedVariant() = default;
}
namespace Data {
inline TypedVariant::TypedVariant(bool value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline TypedVariant::TypedVariant(int32 value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline TypedVariant::TypedVariant(uint32 value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline VariantValueType TypedVariant::GetType() const { return m_type.GetType(); }
}
namespace Data {
inline uint TypedVariant::GetElementCount() const { return m_value.GetElementCount(); }
}
namespace Data {
inline uint TypedVariant::GetElementSize() const { return m_value.GetElementSize(); }
}
namespace Data {
inline void TypedVariant::Clear() {
    m_type.m_type = VariantValueType::dvt_None;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Clear();
}
}
namespace Data {
inline void TypedVariant::Set(float value) {
    m_type.m_type = VariantValueType::dvt_Float;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(int64 value) {
    m_type.m_type = VariantValueType::dvt_Int64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(uint64 value) {
    m_type.m_type = VariantValueType::dvt_UInt64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(const char* value) {
    m_type.m_type = VariantValueType::dvt_char8;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value, 0);
}
}
namespace Data {
inline bool TypedVariant::IsArray() const {
    return m_value.HasFlag(ArrayVariant::ElementFlags::ValueIsArray);
}
}
