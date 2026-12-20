#pragma once

#include "XP2/Types.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Lua {

class GameSignals {
public:
    // XP2 declaration 0x2c9b320
    static void Subscribe(Simulation::Initialization::Initializer*);
    // XP2 declaration 0x2c9c370
    static void Unsubscribe();
};

} // namespace GameCore::Lua
