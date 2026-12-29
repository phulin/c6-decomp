#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI::Operation {
inline AutoVariableString OperationDef::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("op %s", OpName.c_str());
    return text;
}
}
