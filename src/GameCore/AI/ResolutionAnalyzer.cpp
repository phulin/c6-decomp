#include "GameCore/AI/ResolutionAnalyzer.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"

// Linux XP2 RVA 0x2036290
void GameCore::AI::ResolutionAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b600
ResolutionAnalyzer::ResolutionAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b630
void ResolutionAnalyzer::Initialize(::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b640
void ResolutionAnalyzer::Execute(const uint32) {
    if (m_analyzers)
        for (auto& row : *m_analyzers) row.Execute();
    m_isUpdated = true;
}

} // namespace GameCore::AI
