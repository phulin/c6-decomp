#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x206dfc0
inline const GameCore::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.get().Location;
}

} // namespace GameCore::AI::Operation
