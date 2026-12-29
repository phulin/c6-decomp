#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "au/GameCore/AI/PlayerPlotYieldsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcc60
void PlayerPlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Plot) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcc80
bool PlayerPlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Plot || analysis.CollectionIndex.IteratorIndex > 0) return false;
    analysis.CollectionIndex.IteratorIndex = 1;
    return true;
}

} // namespace GameCore::AI
