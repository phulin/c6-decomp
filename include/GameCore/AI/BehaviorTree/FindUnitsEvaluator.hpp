#pragma once

#include "Types/Vector.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/PlotCoord.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::AI::BehaviorTree {

using UnitPriorityList = ::Types::Vector<BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0>>;

class FindUnitsEvaluator : public Control::UnitEvaluator {
public:
    bool ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) override;
    FindUnitsEvaluator(const UnitPriorityList& list, const GameCore::PlotCoord& location,
                       bool getUpgradeable, const Simulation::Initialization::Initializer& game);
private:
    const UnitPriorityList& m_list;
    const GameCore::PlotCoord& m_location;
    bool m_getUpgradeable;
    const Simulation::Initialization::Initializer& game; // XP2 global map and component access
};

} // namespace GameCore::AI::BehaviorTree
