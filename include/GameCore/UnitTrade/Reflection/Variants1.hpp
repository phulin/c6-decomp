#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::UnitTrade::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2809c90
    Variants1();
    // XP2 declaration 0x2809cb0
    GameCore::UnitTrade::Reflection::Variants1 & operator=(const GameCore::UnitTrade::Reflection::Variants1 &);
private:
    GameCore::Player::CityID m_kOriginTradeCity;  // 0x0
    GameCore::Player::CityID m_kDestinationTradeCity;  // 0x8
};

} // namespace GameCore::UnitTrade::Reflection
