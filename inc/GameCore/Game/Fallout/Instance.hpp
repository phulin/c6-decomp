#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Game::Fallout {

class Instance {
public:
    int iTurnsRemaining;
    bool bPreventWork;
    // XP2 declaration 0x2752880
    Instance();
    // XP2 declaration 0x29aacc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Fallout
