#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2702b80
OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range)
    : m_operation(op), m_ongoingRecruitment(ongoing), m_range(range) {}

} // namespace GameCore::AI::BehaviorTree
