#include "GameCore/AI/AllianceUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc190
void AllianceUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) cursor.IteratorIndex = cursor.IteratorIndex2 = cursor.IteratorIndex3 = 0;
}

// Linux XP2 RVA 0x20bc2a0
void AllianceUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI
