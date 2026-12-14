#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Operation/Operation.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2702b80
OpRecruitEvaluator::OpRecruitEvaluator(Operation::Operation& op, bool ongoing, int range)
    : m_operation(op), m_ongoingRecruitment(ongoing), m_range(range) {}

// Linux XP2 RVA 0x2702ee0
bool OpRecruitEvaluator::ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) {
    return m_operation.ChooseForRecruiting(availableUnits, m_ongoingRecruitment, m_range);
}

} // namespace GameCore::AI::BehaviorTree
