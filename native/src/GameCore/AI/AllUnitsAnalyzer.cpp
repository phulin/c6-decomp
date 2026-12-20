#include "GameCore/AI/AllUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbcb0
void AllUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) cursor.IteratorIndex = cursor.IteratorIndex2 = cursor.IteratorIndex3 = 0;
}

// Linux XP2 RVA 0x20bbe30
void AllUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
