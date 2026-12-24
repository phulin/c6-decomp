#include "Data/VariantType.inl"

namespace Data {

// Linux XP2 RVA 0x206fd40
VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}

} // namespace Data
