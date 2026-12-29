#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

// Linux XP2 RVA 0x2702d00
inline int GameCore::Game::GlobalParameters::PLOT_WATER_DAMAGE_BASE() const {
    return m_PLOT_WATER_DAMAGE_BASE;
}
