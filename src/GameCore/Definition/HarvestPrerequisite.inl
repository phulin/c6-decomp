#pragma once

#include "GameCore/Definition/Resource_Harvest.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1530
inline const GameCore::Definition::Technology * Resource_Harvest::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition
