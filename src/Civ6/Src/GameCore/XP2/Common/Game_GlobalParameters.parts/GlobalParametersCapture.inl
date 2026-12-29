#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x28bcf10
inline int GlobalParameters::CITY_CAPTURED_DAMAGE_PERCENTAGE() const {
    return m_CITY_CAPTURED_DAMAGE_PERCENTAGE;
}

} // namespace GameCore::Game
