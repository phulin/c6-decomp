#pragma once

#include "GameCore/Definition/BuildingReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26ac200
inline const Building * BuildingReplace::GetBaseBuildingReference() const { return m_BaseBuildingReference; }

} // namespace GameCore::Definition
