#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
