#pragma once
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
namespace Data {
inline VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}
}
