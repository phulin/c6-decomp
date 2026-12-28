#pragma once
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::AI::Operation {
inline AutoVariableString OperationDef::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("op %s", OpName.c_str());
    return text;
}
}
