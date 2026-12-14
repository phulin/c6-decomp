#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI::BehaviorTree {

using UnitPriorityList = ::Types::Vector<BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0>>;

class FindUnitsEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x26d5220
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits);
    // XP2 declaration 0x26d7280
    FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable);
private:
    const GameCore::AI::BehaviorTree::UnitPriorityList & m_list;  // 0x8
    const GameCore::PlotCoord & m_location;  // 0x10
    bool m_getUpgradeable;  // 0x18
};

} // namespace GameCore::AI::BehaviorTree
