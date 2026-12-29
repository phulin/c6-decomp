#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
namespace Data {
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
namespace Data {
inline TypedVariant::operator bool() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8)
            return m_value.m_bValue;
        else if (m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_iValue != 0;
        else if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_ilValue != 0;
    }
    return false;
}
}
namespace Data {
inline TypedVariant::operator float() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Float)
            return m_value.m_fValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32)
            return static_cast<float>(m_value.m_uiValue);
        else if (m_type.GetType() == VariantValueType::dvt_Int32)
            return static_cast<float>(m_value.m_iValue);
        else if (m_type.GetType() == VariantValueType::dvt_UInt64)
            return static_cast<float>(m_value.m_uilValue);
        else if (m_type.GetType() == VariantValueType::dvt_Int64)
            return static_cast<float>(m_value.m_ilValue);
    }
    return 0.0f;
}
}
namespace Data {
inline TypedVariant::operator const char*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char8) {
        return m_value.m_pchBuffer;
    }
    return nullptr;
}
}
namespace Data {
inline TypedVariant::operator TypedVariantMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator const char16*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char16) {
        return m_value.m_pch16Buffer;
    }
    return nullptr;
}
}
namespace Data {
inline TypedVariant::operator TypedVariantVectorMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator const TypedVariantVectorMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator uint64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_uiValue;
    }
    return 0;
}
}
namespace Data {
inline TypedVariant::operator int64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_ilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_iValue;
    }
    return 0;
}
}
