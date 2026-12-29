#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1110
inline const GameCore::Definition::UnitPromotionClass * Unit::GetPromotionClassReference() const { return m_PromotionClassReference; }

} // namespace GameCore::Definition
