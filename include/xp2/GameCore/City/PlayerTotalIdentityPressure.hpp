#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class PlayerTotalIdentityPressure {
public:
    // XP2 declaration 0x28792a0
    PlayerTotalIdentityPressure();
    // XP2 declaration 0x287f550
    PlayerTotalIdentityPressure(GameCore::City::PlayerTotalIdentityPressure &&);
    // XP2 declaration 0x287f580
    PlayerTotalIdentityPressure(const GameCore::City::PlayerTotalIdentityPressure &);
    // XP2 declaration 0x287f6c0
    GameCore::City::PlayerTotalIdentityPressure & operator=(const GameCore::City::PlayerTotalIdentityPressure &);
    // XP2 declaration 0x287f760
    GameCore::City::PlayerTotalIdentityPressure & operator=(GameCore::City::PlayerTotalIdentityPressure &&);
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    GameCore::FixedPoint xIdentityPressure;  // 0x4
};

} // namespace xp2::GameCore::City
