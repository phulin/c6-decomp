#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::UnitTrade::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2809c90
    Variants1();
    // XP2 declaration 0x2809cb0
    GameCore::UnitTrade::Reflection::Variants1 & operator=(const GameCore::UnitTrade::Reflection::Variants1 &);
private:
    xp2::Type<"GameCore::Player::CityID"> m_kOriginTradeCity;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> m_kDestinationTradeCity;  // 0x8
};

} // namespace xp2::GameCore::UnitTrade::Reflection
