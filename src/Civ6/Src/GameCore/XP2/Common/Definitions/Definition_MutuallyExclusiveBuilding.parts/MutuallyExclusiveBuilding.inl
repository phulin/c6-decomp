#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe5320
inline const GameCore::Definition::Building * MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

} // namespace GameCore::Definition
