#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "au/GameCore/AI/TechAnalyzer.cpp.h"

namespace GameCore::AI {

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
