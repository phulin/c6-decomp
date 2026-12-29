#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "au/GameCore/AI/ResolutionAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x202b640
void ResolutionAnalyzer::Execute(const uint32) {
    if (m_analyzers)
        for (auto& row : *m_analyzers) row.Execute();
    m_isUpdated = true;
}

} // namespace GameCore::AI
