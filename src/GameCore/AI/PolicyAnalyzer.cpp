#include "GameCore/AI/PolicyAnalyzer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe7220
bool PolicyAnalyzer::IsUpdated() const { return m_isUpdated; }

// Linux XP2 RVA 0x202b550
PolicyAnalyzer::PolicyAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b580
void PolicyAnalyzer::Initialize(std::vector<GameCore::AI::PolicyAnalysis> & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b590
void PolicyAnalyzer::Execute(const uint32_t nThreadID) {
    if (m_analyzers)
        for (auto& analysis : *m_analyzers) analysis.Execute(nThreadID);
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2036280
void PolicyAnalyzer::ResetTurn() {
    m_isUpdated = false;
}

// Linux XP2 RVA 0x203bc40
PolicyAnalyzer::~PolicyAnalyzer() = default;

} // namespace GameCore::AI
