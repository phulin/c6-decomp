#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/OpRecruitEvaluator.cpp.h"

namespace GameCore::AI::BehaviorTree {



// Linux XP2 RVA 0x2702ee0
bool OpRecruitEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    return m_operation.ChooseForRecruiting(availableUnits, m_ongoingRecruitment, m_range);
}

} // namespace GameCore::AI::BehaviorTree
