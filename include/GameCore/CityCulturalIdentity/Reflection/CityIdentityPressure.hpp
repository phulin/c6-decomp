#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

class CityIdentityPressure {
public:
    // XP2 declaration 0x2713060
    CityIdentityPressure();
    // XP2 declaration 0x2713e10
    GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &);
    // XP2 declaration 0x2713f60
    CityIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &);
    // XP2 declaration 0x2714a60
    CityIdentityPressure(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&);
    // XP2 declaration 0x2714bc0
    GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&);
private:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::FixedPoint xIdentityPressureTotal;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromOwnership;  // 0xc
    GameCore::FixedPoint xIdentityPressureFromPopulation;  // 0x10
    GameCore::FixedPoint xIdentityPressureFromAges;  // 0x14
    GameCore::FixedPoint xIdentityPressureFromModifiers;  // 0x18
};

} // namespace GameCore::CityCulturalIdentity::Reflection
