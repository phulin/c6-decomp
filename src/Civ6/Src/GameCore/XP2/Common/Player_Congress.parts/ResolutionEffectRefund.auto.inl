#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString ResolutionEffectRefund::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("eResolution = %i, iWhichEffect = %i, iRefundPercent = %i",
        eResolution, iWhichEffect, iRefundPercent);
    return text;
}
}
