#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::City {

class WonderIdentityPressure {
public:
    // XP2 declaration 0x2879e70
    WonderIdentityPressure();
    // XP2 declaration 0x2879ec0
    WonderIdentityPressure(const GameCore::City::WonderIdentityPressure &);
    // XP2 declaration 0x287a000
    WonderIdentityPressure(GameCore::City::WonderIdentityPressure &&);
    // XP2 declaration 0x287a040
    GameCore::City::WonderIdentityPressure & operator=(const GameCore::City::WonderIdentityPressure &);
    // XP2 declaration 0x287a1d0
    GameCore::City::WonderIdentityPressure & operator=(GameCore::City::WonderIdentityPressure &&);
private:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eWonderOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromWonder;  // 0xc
};

} // namespace GameCore::City
