#pragma once

#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242fa10
inline const GameCore::Definition::District * GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const { return m_ActionRequiresCompletedDistrictReference; }

} // namespace GameCore::Definition
