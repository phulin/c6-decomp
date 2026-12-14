#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::UnitTrade::Reflection {

// Linux XP2 RVA 0x2809c90 (implicit default constructor)
// Linux XP2 RVA 0x2809cb0 (implicit copy assignment)
class Variants1 {
public:
    GameCore::Player::CityID m_kOriginTradeCity;  // 0x0
    GameCore::Player::CityID m_kDestinationTradeCity;  // 0x8
};

} // namespace GameCore::UnitTrade::Reflection
