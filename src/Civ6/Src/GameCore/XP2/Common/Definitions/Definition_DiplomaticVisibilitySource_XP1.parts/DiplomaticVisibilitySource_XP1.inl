#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21b6f90
inline const GameCore::Definition::Trait * DiplomaticVisibilitySource_XP1::GetTradePostTraitReference() const { return m_TradePostTraitReference; }

} // namespace GameCore::Definition
