#pragma once
#include "GameCore/Unit/Operations/Node.hpp"
namespace GameCore::Unit::Operations {
inline Node::Node() : iPushTurn(0) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Unit::Operations {
inline AutoVariableString Node::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("iPushTurn: %i ", iPushTurn);
    text += Operation::toString();
    return text;
}
}
