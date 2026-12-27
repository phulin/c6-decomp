#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/CityID.hpp"

namespace GameCore::UnitTrade::Reflection {

struct Variants1 {
    GameCore::Player::CityID m_kOriginTradeCity;
    GameCore::Player::CityID m_kDestinationTradeCity;
    bool operator==(const GameCore::UnitTrade::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitTrade::Reflection
