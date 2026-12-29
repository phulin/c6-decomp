#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x28e1170
inline bool GameCore::Game::GlobalParameters::COMBAT_KEEP_ALL_CITIES_ON_CAPTURE() const {
    return m_COMBAT_KEEP_ALL_CITIES_ON_CAPTURE;
}
