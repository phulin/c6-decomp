#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Operation/Operation.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x206dfc0
inline const GameCore::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.get().Location;
}

} // namespace GameCore::AI::Operation
