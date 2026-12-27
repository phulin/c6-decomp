#pragma once
#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
namespace GameCore::AI::BehaviorTree {
inline OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range)
    : m_operation(op), m_ongoingRecruitment(ongoing), m_range(range) {}
}
