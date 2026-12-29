#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x285fc70
inline int GameCore::Game::GlobalParameters::COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() const {
    return m_COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN;
}
