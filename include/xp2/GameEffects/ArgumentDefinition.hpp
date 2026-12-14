#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ArgumentDefinition {
public:
    // XP2 declaration 0x2439be0
    ~ArgumentDefinition();
    // XP2 declaration 0x2456060
    GameEffects::ArgumentDefinition & operator=(GameEffects::ArgumentDefinition &&);
    // XP2 declaration 0x24d0f70
    GameEffects::ArgumentDefinition & operator=(const GameEffects::ArgumentDefinition &);
private:
    GameEffects::ArgumentString Name;  // 0x0
    GameEffects::ArgumentString Value;  // 0x18
    GameEffects::ArgumentString Function;  // 0x30
    GameEffects::ArgumentString Extra;  // 0x48
    GameEffects::ArgumentString SecondExtra;  // 0x60
};

} // namespace xp2::GameEffects
