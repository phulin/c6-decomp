#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

class GreatWorkIdentityPressure {
public:
    // XP2 declaration 0x2713220
    GreatWorkIdentityPressure();
    // XP2 declaration 0x2714440
    GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2714570
    GreatWorkIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &);
    // XP2 declaration 0x27151b0
    GreatWorkIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&);
    // XP2 declaration 0x27152e0
    GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&);
private:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGreatWork;  // 0xc
};

} // namespace GameCore::CityCulturalIdentity::Reflection
