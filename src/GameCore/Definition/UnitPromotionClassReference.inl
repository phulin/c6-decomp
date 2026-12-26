#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1110
inline const GameCore::Definition::UnitPromotionClass * Unit::GetPromotionClassReference() const { return m_PromotionClassReference; }

} // namespace GameCore::Definition
