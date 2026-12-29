#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x1fcceb0
inline GameCore::IDType Operation::GetTreeManagerId() const {
    return m_treeManagerId.get();
}

// Linux XP2 RVA 0x1fccea0
inline GameCore::IDType Operation::GetTreeControlId() const {
    return m_treeControlId.get();
}

} // namespace GameCore::AI::Operation
