#include "AutoVariableString.hpp"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "au/GameCore/Player/ResolutionEffectRefund.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a67840
AutoVariableString ResolutionEffectRefund::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("eResolution = %i, iWhichEffect = %i, iRefundPercent = %i",
        eResolution, iWhichEffect, iRefundPercent);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a671b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
