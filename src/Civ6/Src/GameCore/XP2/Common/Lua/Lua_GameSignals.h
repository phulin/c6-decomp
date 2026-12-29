#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua {

class GameSignals {
public:
    // XP2 declaration 0x2c9b320
    static void Subscribe();
    // XP2 declaration 0x2c9c370
    static void Unsubscribe();
};

} // namespace GameCore::Lua
