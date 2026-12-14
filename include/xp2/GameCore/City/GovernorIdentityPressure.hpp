#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class GovernorIdentityPressure {
public:
    // XP2 declaration 0x2879450
    GovernorIdentityPressure();
    // XP2 declaration 0x28794e0
    GovernorIdentityPressure(const GameCore::City::GovernorIdentityPressure &);
    // XP2 declaration 0x2879620
    GovernorIdentityPressure(GameCore::City::GovernorIdentityPressure &&);
    // XP2 declaration 0x2879660
    GameCore::City::GovernorIdentityPressure & operator=(const GameCore::City::GovernorIdentityPressure &);
    // XP2 declaration 0x28797e0
    GameCore::City::GovernorIdentityPressure & operator=(GameCore::City::GovernorIdentityPressure &&);
private:
    xp2::Type<"GameCore::Player::CityID"> kCityID;  // 0x0
    GameCore::PlayerTypes eGovernorOwner;  // 0x8
    GameCore::FixedPoint xIdentityPressureFromGovernor;  // 0xc
};

} // namespace xp2::GameCore::City
