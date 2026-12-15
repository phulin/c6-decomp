#include "GameCore/AI/PlayerPlotYieldsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcc60
void PlayerPlotYieldsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    if (analysis.Plot) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcc80
bool PlayerPlotYieldsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Plot || analysis.CollectionIndex.IteratorIndex > 0) return false;
    analysis.CollectionIndex.IteratorIndex = 1;
    return true;
}

// Linux XP2 RVA 0x20bccb0
void PlayerPlotYieldsAnalyzer::ClearCollection(GameModifierAnalysis&) const {}

} // namespace GameCore::AI
