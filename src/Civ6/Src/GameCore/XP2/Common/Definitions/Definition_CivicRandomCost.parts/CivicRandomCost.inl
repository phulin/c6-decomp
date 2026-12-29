#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297acc0
inline const GameCore::Definition::Civic * CivicRandomCost::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x297ace0
inline int32 CivicRandomCost::GetCost() const {
    return m_Cost;
}

} // namespace GameCore::Definition
