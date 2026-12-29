#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x20f3740
inline City::const_iterator City::begin() const {
    return m_tradeConnectedCities.begin();
}

// Linux XP2 RVA 0x20f3750
inline City::const_iterator City::end() const {
    return m_tradeConnectedCities.end();
}

} // namespace GameCore::AI::Trade
