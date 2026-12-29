#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1530
inline const GameCore::Definition::Technology * Resource_Harvest::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition
