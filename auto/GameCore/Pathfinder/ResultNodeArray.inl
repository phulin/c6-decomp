#pragma once
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
namespace GameCore::Pathfinder {
inline AutoVariableString ResultNodeArray::toString() const {
    AutoVariableString text;
    AutoVariable::toStringVec(text, *this);
    return text;
}
}
