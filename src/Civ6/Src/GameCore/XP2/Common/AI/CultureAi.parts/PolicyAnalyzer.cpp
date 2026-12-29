#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "au/GameCore/AI/PolicyAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x202b590
void PolicyAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (auto& analysis : *m_analyzers) analysis.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI
