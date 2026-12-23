#pragma once

#include "GameCore/AI/Planning/Instance.hpp"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21a39d0
inline const GameCore::AI::Planning::Instance::TargetPlanning & Instance::GetPotentialTargets() const {
    return m_availableTargets;
}

} // namespace GameCore::AI::Planning
