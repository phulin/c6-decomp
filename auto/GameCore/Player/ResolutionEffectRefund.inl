#pragma once
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString ResolutionEffectRefund::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("eResolution = %i, iWhichEffect = %i, iRefundPercent = %i",
        eResolution, iWhichEffect, iRefundPercent);
    return text;
}
}
