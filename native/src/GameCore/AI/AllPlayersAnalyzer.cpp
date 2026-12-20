#include "GameCore/AI/AllPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbbc0
void AllPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = analysis.Player != nullptr;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbca0
void AllPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI
