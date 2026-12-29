#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x20044f0
inline int GameCore::Game::GlobalParameters::COMBAT_WOUNDED_DAMAGE_MULTIPLIER() const {
    return m_COMBAT_WOUNDED_DAMAGE_MULTIPLIER;
}

// Linux XP2 RVA 0x2004500
inline int GameCore::Game::GlobalParameters::COMBAT_CORPS_STRENGTH_MODIFIER() const {
    return m_COMBAT_CORPS_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2004510
inline int GameCore::Game::GlobalParameters::COMBAT_ARMY_STRENGTH_MODIFIER() const {
    return m_COMBAT_ARMY_STRENGTH_MODIFIER;
}

// Linux XP2 RVA 0x2127be0
inline int GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_CITY() const {
    return m_THRESHOLD_SHIFT_PER_CITY;
}
