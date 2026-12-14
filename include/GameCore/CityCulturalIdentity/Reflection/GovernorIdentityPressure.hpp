#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

class GovernorIdentityPressure {
public:
    // XP2 declaration 0x2713180
    GovernorIdentityPressure();
    // XP2 declaration 0x2714150
    GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &);
    // XP2 declaration 0x2714280
    GovernorIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &);
    // XP2 declaration 0x2714e30
    GovernorIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&);
    // XP2 declaration 0x2714f60
    GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&);
private:
    GameCore::Player::CityID kCityID;  // 0x0
    GameCore::PlayerTypes eGovernorOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGovernor;  // 0xc
};

} // namespace GameCore::CityCulturalIdentity::Reflection
