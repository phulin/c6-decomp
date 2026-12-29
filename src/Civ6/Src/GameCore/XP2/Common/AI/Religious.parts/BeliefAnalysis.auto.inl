#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
inline bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    return m_isTaken;
}
namespace GameCore::AI {
inline BeliefAnalysis::BeliefAnalysis()
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {}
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString BeliefAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Belief %d, Player %d, Taken: %d, Value %3.1f",
        m_belief, m_player, m_isTaken, m_expectedBonusValue.AsFloat());
    return text;
}
}
