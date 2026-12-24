#pragma once

#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "Types/Vector.inl"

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
