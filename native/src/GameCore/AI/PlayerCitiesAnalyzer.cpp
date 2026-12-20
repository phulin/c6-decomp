#include "GameCore/AI/PlayerCitiesAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bca60
void PlayerCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.IteratorIndex2 = 0;
    }
}

// Linux XP2 RVA 0x20bcb40
void PlayerCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
