#include "Data/VariantType.hpp"

namespace Data {

// Linux XP2 RVA 0x206fd40
VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}

// Linux XP2 RVA 0x206fd20
VariantValueType VariantType::GetType() const { return m_type; }

} // namespace Data
