#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21a39d0
inline const GameCore::AI::Planning::Instance::TargetPlanning & Instance::GetPotentialTargets() const {
    return m_availableTargets;
}

// Linux XP2 RVA 0x21b9d90
inline size_t Instance::size() const { return m_availablePlots.size(); }

} // namespace GameCore::AI::Planning
