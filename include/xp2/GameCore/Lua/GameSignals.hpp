#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

class GameSignals {
public:
    // XP2 declaration 0x2c9b320
    static void Subscribe();
    // XP2 declaration 0x2c9c370
    static void Unsubscribe();
};

} // namespace xp2::GameCore::Lua
