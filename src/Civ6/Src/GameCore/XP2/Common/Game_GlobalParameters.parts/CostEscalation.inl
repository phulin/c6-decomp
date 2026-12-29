#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x21d67d0
inline int GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const {
    return m_GAME_COST_ESCALATION;
}
