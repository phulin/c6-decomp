#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x27b3a70
inline float GlobalParameters::UNIT_CORPS_COST_MODIFIER() const {
    return m_UNIT_CORPS_COST_MODIFIER;
}

// Linux XP2 RVA 0x27b3a80
inline float GlobalParameters::UNIT_ARMY_COST_MODIFIER() const {
    return m_UNIT_ARMY_COST_MODIFIER;
}

// Linux XP2 RVA 0x2b9c890
inline int GlobalParameters::NATIONAL_PARK_GOLD_YIELD_PER_TOURISM() const {
    return m_NATIONAL_PARK_GOLD_YIELD_PER_TOURISM;
}

// Linux XP2 RVA 0x2b9c980
inline int GlobalParameters::GOLD_INTEREST_MAX_PER_TURN() const {
    return m_GOLD_INTEREST_MAX_PER_TURN;
}

} // namespace GameCore::Game
