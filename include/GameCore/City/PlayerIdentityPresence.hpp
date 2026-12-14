#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class PlayerIdentityPresence {
public:
    // XP2 declaration 0x28791d0
    PlayerIdentityPresence();
    // XP2 declaration 0x28793f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x287bec0
    PlayerIdentityPresence(GameCore::City::PlayerIdentityPresence &&);
    // XP2 declaration 0x287c030
    GameCore::City::PlayerIdentityPresence & operator=(GameCore::City::PlayerIdentityPresence &&);
    // XP2 declaration 0x287e720
    GameCore::City::PlayerIdentityPresence & operator=(const GameCore::City::PlayerIdentityPresence &);
    // XP2 declaration 0x287e7e0
    PlayerIdentityPresence(const GameCore::City::PlayerIdentityPresence &);
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    GameCore::FixedPoint xIdentityTotal;  // 0x4
    bool bRejectedCity;  // 0x8
};

} // namespace GameCore::City
