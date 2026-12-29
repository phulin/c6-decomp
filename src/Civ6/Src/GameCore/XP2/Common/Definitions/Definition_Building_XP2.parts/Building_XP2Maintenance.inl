#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x285f820
inline int32 Building_XP2::GetCostMultiplierPerTile() const {
    return m_CostMultiplierPerTile;
}

// Linux XP2 RVA 0x285f830
inline int32 Building_XP2::GetCostMultiplierPerSeaLevel() const {
    return m_CostMultiplierPerSeaLevel;
}

} // namespace GameCore::Definition
