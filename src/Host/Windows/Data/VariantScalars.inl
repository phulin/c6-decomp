#pragma once

#include "Variant.inl"

namespace Data {

inline TypedVariant::operator unsigned int() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uiValue;
    }
    return 0;
}

inline TypedVariant::operator int() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_iValue;
    }
    return 0;
}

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

} // namespace Data
