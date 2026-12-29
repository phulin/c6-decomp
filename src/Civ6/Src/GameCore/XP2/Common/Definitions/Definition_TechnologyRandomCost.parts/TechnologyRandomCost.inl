#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a2e550
inline const GameCore::Definition::Technology * TechnologyRandomCost::GetTechnologyReference() const { return m_TechnologyReference; }

// Linux XP2 RVA 0x2a2e570
inline int32 TechnologyRandomCost::GetCost() const {
    return m_Cost;
}

} // namespace GameCore::Definition
