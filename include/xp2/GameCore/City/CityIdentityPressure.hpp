#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class CityIdentityPressure {
public:
    // XP2 declaration 0x287ec60
    CityIdentityPressure();
    // XP2 declaration 0x287eec0
    GameCore::City::CityIdentityPressure & operator=(const GameCore::City::CityIdentityPressure &);
    // XP2 declaration 0x287f070
    GameCore::City::CityIdentityPressure & operator=(GameCore::City::CityIdentityPressure &&);
private:
    xp2::Type<"GameCore::Player::CityID"> kCityID;  // 0x0
    GameCore::FixedPoint xIdentityPressureFromOwnership;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromPopulation;  // 0xc
    GameCore::FixedPoint xIdentityPressureFromAges;  // 0x10
    GameCore::FixedPoint xIdentityPressureFromModifiers;  // 0x14
};

} // namespace xp2::GameCore::City
