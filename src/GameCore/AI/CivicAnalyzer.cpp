#include "GameCore/AI/CivicAnalyzer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202b490
CivicAnalyzer::CivicAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b4c0
void CivicAnalyzer::Initialize(CivicAnalysis::Rows& analyzers) { m_analyzers = &analyzers; }

// Linux XP2 RVA 0x202b4d0
void CivicAnalyzer::Execute(uint32_t nThreadID) {
    if (m_analyzers) {
        for (auto& row : *m_analyzers) row.Execute(nThreadID);
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2036270
void CivicAnalyzer::ResetTurn() { m_isUpdated = false; }

// Linux XP2 RVA 0x203bc20
CivicAnalyzer::~CivicAnalyzer() = default;

// Linux XP2 RVA 0x203bd60
bool CivicAnalyzer::IsUpdated() const { return m_isUpdated; }

} // namespace GameCore::AI
