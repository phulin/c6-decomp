#pragma once

#include "GameCore/Definition/Building_XP2.hpp"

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
