#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x20df1a0
inline float GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const {
    return m_AI_ZONE_OF_CONTROL_DISCOUNT;
}

} // namespace GameCore::Game
