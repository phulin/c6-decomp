#pragma once
#include "Data/VariantType.hpp"
#include "Data/VariantType.inl"
namespace Data {
inline VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}
}
