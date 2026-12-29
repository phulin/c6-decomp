#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/FindUnitsEvaluator.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7280
inline FindUnitsEvaluator::FindUnitsEvaluator(
    const UnitPriorityList & list, const GameCore::PlotCoord & location,
    bool getUpgradeable)
    : m_list(list),
      m_location(location),
      m_getUpgradeable(getUpgradeable) {}

} // namespace GameCore::AI::BehaviorTree
