#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "au/GameCore/AI/SinglePlotYieldsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcd80
void SinglePlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Plot) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcda0
bool SinglePlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Plot || analysis.CollectionIndex.IteratorIndex > 0) return false;
    analysis.CollectionIndex.IteratorIndex = 1;
    return true;
}

} // namespace GameCore::AI
