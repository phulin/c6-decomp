#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/ResolutionTypes.hpp"

namespace GameCore::Player {

struct ResolutionEffectRefund {
    GameCore::ResolutionTypes eResolution;
    int iWhichEffect;
    int iRefundPercent;
    // XP2 declaration 0x2a67840
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
