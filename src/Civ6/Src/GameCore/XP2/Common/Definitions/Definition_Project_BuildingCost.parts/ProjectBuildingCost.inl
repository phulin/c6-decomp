#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6200
inline const GameCore::Definition::Building * Project_BuildingCost::GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

} // namespace GameCore::Definition
