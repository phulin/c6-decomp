#include "GameCore/AI/MajorPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc5f0
void MajorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc6a0
void MajorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Opponent = PlayerTypes{-1};
}

} // namespace GameCore::AI
