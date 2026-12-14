#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class GreatWorkIdentityPressure {
public:
    // XP2 declaration 0x2879980
    GreatWorkIdentityPressure();
    // XP2 declaration 0x28799d0
    GreatWorkIdentityPressure(const GameCore::City::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2879b10
    GreatWorkIdentityPressure(GameCore::City::GreatWorkIdentityPressure &&);
    // XP2 declaration 0x2879b50
    GameCore::City::GreatWorkIdentityPressure & operator=(const GameCore::City::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2879cd0
    GameCore::City::GreatWorkIdentityPressure & operator=(GameCore::City::GreatWorkIdentityPressure &&);
private:
    xp2::Type<"GameCore::Player::CityID"> kCityID;  // 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGreatWork;  // 0xc
};

} // namespace xp2::GameCore::City
