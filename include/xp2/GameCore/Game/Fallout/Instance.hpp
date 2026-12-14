#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Fallout {

class Instance {
public:
    // XP2 declaration 0x29aacc0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int iTurnsRemaining;  // 0x0
    bool bPreventWork;  // 0x4
};

} // namespace xp2::GameCore::Game::Fallout
