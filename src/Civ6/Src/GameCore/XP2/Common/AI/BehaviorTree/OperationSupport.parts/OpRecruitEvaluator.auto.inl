#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.parts/OpRecruitEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
namespace GameCore::AI::BehaviorTree {
inline OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range)
    : m_operation(op), m_ongoingRecruitment(ongoing), m_range(range) {}
}
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::AI::BehaviorTree {
inline bool OpRecruitEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    return m_operation.ChooseForRecruiting(availableUnits, m_ongoingRecruitment, m_range);
}
}
