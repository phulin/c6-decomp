#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class OpRecruitEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x2702b80
    OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range);
    // XP2 declaration 0x2702ee0
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
private:
    xp2::Type<"GameCore::AI::Operation::Operation &"> m_operation;  // 0x8
    bool m_ongoingRecruitment;  // 0x10
    int m_range;  // 0x14
};

} // namespace xp2::GameCore::AI::BehaviorTree
