#include "GameCore/AI/TechAnalyzer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe7210
bool TechAnalyzer::IsUpdated() const { return m_isUpdated; }

// Linux XP2 RVA 0x21849d0
TechAnalyzer::TechAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x2184a00
void TechAnalyzer::Initialize(TechTreeAnalysis::Rows& analyzers) { m_analyzers = &analyzers; }

// Linux XP2 RVA 0x2184a10
void TechAnalyzer::Execute(uint32_t) {
    if (m_analyzers) {
        for (auto& row : *m_analyzers) row.Evaluate();
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x218a3f0
void TechAnalyzer::SetUpdated() { m_isUpdated = true; }

// Linux XP2 RVA 0x218a5d0
TechAnalyzer::~TechAnalyzer() = default;

// Linux XP2 RVA 0x2191740
void TechAnalyzer::ResetTurn() { m_isUpdated = false; }

} // namespace GameCore::AI
