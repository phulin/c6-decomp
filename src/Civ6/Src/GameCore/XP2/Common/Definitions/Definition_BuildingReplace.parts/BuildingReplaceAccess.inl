#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26ac200
inline const Building * BuildingReplace::GetBaseBuildingReference() const { return m_BaseBuildingReference; }

} // namespace GameCore::Definition
