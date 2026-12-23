#include "GameCore/AI/BeliefAnalysisJob.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"

// Linux XP2 RVA 0x21813e0
void GameCore::AI::BeliefAnalysisJob::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172410
void BeliefAnalysisJob::Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations) { m_evaluations = &evaluations; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21723e0
BeliefAnalysisJob::BeliefAnalysisJob() : m_evaluations(nullptr), m_isUpdated(false) {}

} // namespace GameCore::AI
