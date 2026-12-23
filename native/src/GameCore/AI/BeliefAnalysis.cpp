#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Instance.hpp"

// Linux XP2 RVA 0x2179f10
bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    return m_isTaken;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172130
BeliefAnalysis::BeliefAnalysis()
    : m_player(nullptr), m_belief{-1}, m_beliefClass{-1}, m_isTaken(false), m_expectedBonusValue{-1} {}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs)
    : BeliefAnalysis() {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// Linux XP2 RVA 0x2179f00
GameCore::BeliefTypes BeliefAnalysis::GetBelief() const { return m_belief; }

// Linux XP2 RVA 0x2179f20
GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    return m_expectedBonusValue;
}

// Linux XP2 RVA 0x217a5b0
GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    return m_beliefClass;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x217a9e0
GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) {
    m_isTaken = rhs.m_isTaken;
    m_player = rhs.m_player;
    m_belief = rhs.m_belief;
    m_beliefClass = rhs.m_beliefClass;
    m_expectedBonusValue = rhs.m_expectedBonusValue;
    m_modAnalyzers = rhs.m_modAnalyzers;
    return *this;
}

} // namespace GameCore::AI
