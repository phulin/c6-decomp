#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
namespace GameCore::Unit::Operations {
inline Node::Node() : iPushTurn(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit::Operations {
inline AutoVariableString Node::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("iPushTurn: %i ", iPushTurn);
    text += Operation::toString();
    return text;
}
}
