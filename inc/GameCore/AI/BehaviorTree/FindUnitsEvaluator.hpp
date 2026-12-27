#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

class FindUnitsEvaluator : public GameCore::AI::Control::UnitEvaluator {
    const GameCore::AI::BehaviorTree::UnitPriorityList & m_list;
    const GameCore::PlotCoord & m_location;
    bool m_getUpgradeable;
public:
    // XP2 declaration 0x26d7280
    FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable);
    // XP2 declaration 0x26d5220
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree
