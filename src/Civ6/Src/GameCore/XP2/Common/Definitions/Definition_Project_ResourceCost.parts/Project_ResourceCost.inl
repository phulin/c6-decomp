#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x285f6a0
inline const GameCore::Definition::Resource * Project_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
