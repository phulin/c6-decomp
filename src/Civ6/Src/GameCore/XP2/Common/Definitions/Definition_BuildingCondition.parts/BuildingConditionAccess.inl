#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a5d240
inline uint32 BuildingCondition::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2a5d250
inline bool BuildingCondition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

} // namespace GameCore::Definition
