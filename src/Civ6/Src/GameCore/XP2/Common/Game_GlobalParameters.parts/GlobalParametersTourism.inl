#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2882d60
inline int GlobalParameters::TOURISM_FROM_HOLY_CITY() const {
    return m_TOURISM_FROM_HOLY_CITY;
}

} // namespace GameCore::Game
