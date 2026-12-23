#include "GameCore/AI/CivicAnalyzer.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"

// Linux XP2 RVA 0x2036270
void GameCore::AI::CivicAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

// Linux XP2 RVA 0x203bd60
bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    return m_isUpdated;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b490
CivicAnalyzer::CivicAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b4c0
void CivicAnalyzer::Initialize(::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }

// Linux XP2 RVA 0x202b4d0
void CivicAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (GameCore::AI::CivicAnalysis & analyzer : *m_analyzers) analyzer.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI
