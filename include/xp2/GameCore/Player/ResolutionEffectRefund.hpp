#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ResolutionEffectRefund {
public:
    // XP2 declaration 0x2a67840
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::ResolutionTypes eResolution;  // 0x0
    int iWhichEffect;  // 0x4
    int iRefundPercent;  // 0x8
};

} // namespace xp2::GameCore::Player
