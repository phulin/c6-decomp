#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcb50
void PlayerDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
    } else if (analysis.District != DistrictTypes{-1}) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.FoundItem = false;
    }
}

// Linux XP2 RVA 0x20bcc50
void PlayerDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
}

} // namespace GameCore::AI
