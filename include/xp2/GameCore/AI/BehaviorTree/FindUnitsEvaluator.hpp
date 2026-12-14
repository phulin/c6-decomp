#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class FindUnitsEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x26d5220
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
    // XP2 declaration 0x26d7280
    FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable);
private:
    xp2::Type<"const GameCore::AI::BehaviorTree::UnitPriorityList &"> m_list;  // 0x8
    xp2::Type<"const GameCore::PlotCoord &"> m_location;  // 0x10
    bool m_getUpgradeable;  // 0x18
};

} // namespace xp2::GameCore::AI::BehaviorTree
