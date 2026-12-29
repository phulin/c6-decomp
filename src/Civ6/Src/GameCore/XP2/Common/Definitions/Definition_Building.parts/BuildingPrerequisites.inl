#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe26e0
inline const GameCore::Definition::Technology * Building::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe26f0
inline const GameCore::Definition::Civic * Building::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition
