#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x29889f0
inline int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_CAPITAL_PER_TURN() const {
    return m_GRIEVANCES_POSSESS_CAPITAL_PER_TURN;
}

// Linux XP2 RVA 0x2988a00
inline int GameCore::Game::GlobalParameters::GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN() const {
    return m_GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN;
}
