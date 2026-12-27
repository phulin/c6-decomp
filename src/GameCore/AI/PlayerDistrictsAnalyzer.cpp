#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerDistrictsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcb50
void PlayerDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
    } else if (analysis.District != static_cast<DistrictTypes>(-1)) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.FoundItem = false;
    }
}

// Linux XP2 RVA 0x20bcb90
bool PlayerDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Player) {
        while (analysis.CollectionIndex.IteratorIndex <=
               analysis.Player->GetDistricts().GetList().GetLastIndex()) {
            analysis.DistrictInstance = analysis.Player->GetDistricts().GetList().GetAtIndex(
                analysis.CollectionIndex.IteratorIndex++);
            if (analysis.DistrictInstance) {
                return true;
            }
        }
        return false;
    }

    if (analysis.District != static_cast<DistrictTypes>(-1) && !analysis.CollectionIndex.FoundItem) {
        analysis.CollectionIndex.FoundItem = true;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bcc50
void PlayerDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
}

} // namespace GameCore::AI
