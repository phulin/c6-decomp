#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2705ce0
inline const GameCore::Definition::Resource * Building_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
