#pragma once

#include "GameCore/Definition/Building_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2705ce0
inline const GameCore::Definition::Resource * Building_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
