#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class ResolutionEffectRefund {
public:
    // XP2 declaration 0x2a67840
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::ResolutionTypes eResolution;  // 0x0
    int iWhichEffect;  // 0x4
    int iRefundPercent;  // 0x8
};

} // namespace GameCore::Player
