#include "GameCore/AI/ResolutionAnalyzer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202b600
ResolutionAnalyzer::ResolutionAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b630
void ResolutionAnalyzer::Initialize(ResolutionAnalysis::Rows & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b640
void ResolutionAnalyzer::Execute(const uint32_t) {
    if (m_analyzers)
        for (auto& row : *m_analyzers) row.Execute();
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2036290
void ResolutionAnalyzer::ResetTurn() {
    m_isUpdated = false;
}

// Linux XP2 RVA 0x203bc60
ResolutionAnalyzer::~ResolutionAnalyzer() = default;

} // namespace GameCore::AI
