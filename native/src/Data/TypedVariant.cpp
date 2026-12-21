#include "Data/TypedVariant.hpp"

namespace Data {

// Linux XP2 RVA 0x2429580
TypedVariant::TypedVariant() = default;

// Linux XP2 RVA 0x2d40340
TypedVariant::TypedVariant(bool value) {
    Set(value);
}

// Linux XP2 RVA 0x2d40370
void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x206f170
TypedVariant::TypedVariant(int32 value) {
    Set(value);
}

// Linux XP2 RVA 0x206fd60
void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2c6dac0
TypedVariant::TypedVariant(uint32 value) {
    Set(value);
}

// Linux XP2 RVA 0x28ec590
void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x28e5dd0
TypedVariant::operator const TypedVariantVector*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

} // namespace Data
