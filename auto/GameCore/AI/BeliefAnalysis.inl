#pragma once
#include "GameCore/AI/BeliefAnalysis.hpp"
inline bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    return m_isTaken;
}
namespace GameCore::AI {
inline GameCore::BeliefTypes BeliefAnalysis::GetBelief() const { return m_belief; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    return m_expectedBonusValue;
}
}
namespace GameCore::AI {
inline GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    return m_beliefClass;
}
}
namespace GameCore::AI {
inline GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) = default;
}
