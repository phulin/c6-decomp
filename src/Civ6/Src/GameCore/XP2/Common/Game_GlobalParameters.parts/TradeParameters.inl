#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a81330
inline int GlobalParameters::GOLD_EQUIVALENT_OTHER_YIELDS() const {
    return m_GOLD_EQUIVALENT_OTHER_YIELDS;
}

// Linux XP2 RVA 0x2c0d510
inline int GlobalParameters::TRADE_ROUTE_TURN_DURATION_BASE() const {
    return m_TRADE_ROUTE_TURN_DURATION_BASE;
}

} // namespace GameCore::Game
