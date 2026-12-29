#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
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
