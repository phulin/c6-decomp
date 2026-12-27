#include "GameCore/AI/TechAnalyzer.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"

// Linux XP2 RVA 0x1fe7210
bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x218a3f0
void GameCore::AI::TechAnalyzer::SetUpdated() {
    this->m_isUpdated = true;
}

// Linux XP2 RVA 0x2191740
void GameCore::AI::TechAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21849d0
TechAnalyzer::TechAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x2184a00
void TechAnalyzer::Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }

// Linux XP2 RVA 0x2184a10
void TechAnalyzer::Execute(const uint32) {
    if (m_analyzers) {
        for (GameCore::AI::TechTreeAnalysis &analyzer : *m_analyzers) {
            analyzer.Evaluate();
        }
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI
