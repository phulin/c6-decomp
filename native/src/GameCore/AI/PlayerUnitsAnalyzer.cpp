#include "GameCore/AI/PlayerUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bccc0
void PlayerUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    if (analysis.Player) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bcd70
void PlayerUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
