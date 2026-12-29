#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree {

class OpRecruitEvaluator : public GameCore::AI::Control::UnitEvaluator {
    GameCore::AI::Operation::Operation & m_operation;
    bool m_ongoingRecruitment;
    int m_range;
public:
    // XP2 declaration 0x2702b80
    OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range);
    // XP2 declaration 0x2702ee0
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree
