#pragma once

#include "Libraries.hpp"

#include "GameEffects/ArgumentString.hpp"

namespace GameEffects {

struct ArgumentDefinition {
    GameEffects::ArgumentString Name;
    GameEffects::ArgumentString Value;
    GameEffects::ArgumentString Function;
    GameEffects::ArgumentString Extra;
    GameEffects::ArgumentString SecondExtra;
    // XP2 declaration 0x2325d50
    ArgumentDefinition() = default;
    // XP2 declaration 0x2325d80
    ArgumentDefinition(GameEffects::ArgumentString name, GameEffects::ArgumentString value);
    // XP2 declaration 0x2325dd0
    ArgumentDefinition(GameEffects::ArgumentString name, GameEffects::ArgumentString value, GameEffects::ArgumentString function, GameEffects::ArgumentString extra, GameEffects::ArgumentString secondExtra);
    // XP2 declaration 0x2325e60
    bool operator==(const GameEffects::ArgumentDefinition & rhs) const;
};

} // namespace GameEffects
