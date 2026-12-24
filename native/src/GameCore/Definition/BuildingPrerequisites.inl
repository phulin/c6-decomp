#pragma once

#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe26e0
inline const GameCore::Definition::Technology * Building::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe26f0
inline const GameCore::Definition::Civic * Building::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition
