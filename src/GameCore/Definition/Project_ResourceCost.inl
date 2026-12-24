#pragma once

#include "GameCore/Definition/Project_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x285f6a0
inline const GameCore::Definition::Resource * Project_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
