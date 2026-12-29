#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/PlayerCapitalCityAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc7b0
void PlayerCapitalCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
    analysis.CollectionIndex.FoundItem = false;
}

// Linux XP2 RVA 0x20bc7c0
bool PlayerCapitalCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.CollectionIndex.FoundItem || !analysis.Player) {
        return false;
    }

    for (auto city = analysis.Player->GetCities().Begin();
         city != analysis.Player->GetCities().End(); ++city) {
        if (city->IsCapital()) {
            analysis.City = &*city;
            analysis.CollectionIndex.FoundItem = true;
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bc8b0
void PlayerCapitalCityAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
