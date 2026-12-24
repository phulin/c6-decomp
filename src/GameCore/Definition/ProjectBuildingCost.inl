#pragma once

#include "GameCore/Definition/Project_BuildingCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6200
inline const GameCore::Definition::Building * Project_BuildingCost::GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

} // namespace GameCore::Definition
