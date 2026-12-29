#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"

namespace Data {

// Linux XP2 RVA 0x206fd20
inline VariantValueType VariantType::GetType() const { return m_type; }

} // namespace Data
