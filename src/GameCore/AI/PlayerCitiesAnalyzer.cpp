#include "GameCore/AI/PlayerCitiesAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerCitiesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bca60
void PlayerCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.IteratorIndex2 = 0;
    }
}

// Linux XP2 RVA 0x20bca80
bool PlayerCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Player) {
        while (analysis.CollectionIndex.IteratorIndex <=
               analysis.Player->GetCities().GetList().GetLastIndex()) {
            analysis.City = analysis.Player->GetCities().GetList().GetAtIndex(
                analysis.CollectionIndex.IteratorIndex++);
            if (analysis.City && !analysis.City->IsDelayedDeath()) {
                ++analysis.CollectionIndex.IteratorIndex2;
                return true;
            }
        }

        const int DESIRED_NUM_CITIES = 5;
        if (analysis.CollectionIndex.IteratorIndex2++ < DESIRED_NUM_CITIES) {
            analysis.City = nullptr;
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bcb40
void PlayerCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
