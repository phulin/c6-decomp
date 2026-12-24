#include "GameCore/AI/PolicyAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"

// Linux XP2 RVA 0x1fe7220
bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x2036280
void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b550
PolicyAnalyzer::PolicyAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b580
void PolicyAnalyzer::Initialize(::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b590
void PolicyAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (auto& analysis : *m_analyzers) analysis.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI
