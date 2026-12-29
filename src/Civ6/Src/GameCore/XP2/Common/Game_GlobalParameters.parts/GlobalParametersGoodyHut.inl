#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2b07d30
inline int GlobalParameters::EXPERIENCE_ACTIVATE_GOODY_HUT() const {
    return m_EXPERIENCE_ACTIVATE_GOODY_HUT;
}

} // namespace GameCore::Game
