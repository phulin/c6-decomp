#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
namespace GameCore::Pathfinder {
inline AutoVariableString ResultNodeArray::toString() const {
    AutoVariableString text;
    AutoVariable::toStringVec(text, *this);
    return text;
}
}
