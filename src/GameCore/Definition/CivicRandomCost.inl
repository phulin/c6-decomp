#pragma once

#include "GameCore/Definition/CivicRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297acc0
inline const GameCore::Definition::Civic * CivicRandomCost::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x297ace0
inline int32 CivicRandomCost::GetCost() const {
    return m_Cost;
}

} // namespace GameCore::Definition
