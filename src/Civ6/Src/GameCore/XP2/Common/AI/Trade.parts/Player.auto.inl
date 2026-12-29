#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI::Trade {
inline AutoVariableString Player::toString() const {
    AutoVariableString text("");
    return text;
}
}
