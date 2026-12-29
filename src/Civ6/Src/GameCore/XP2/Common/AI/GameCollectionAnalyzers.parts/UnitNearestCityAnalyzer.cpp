#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/AI/UnitNearestCityAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bced0
void UnitNearestCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.Unit) {
        analysis.CollectionIndex.IteratorIndex = 0;
    }
}

// Linux XP2 RVA 0x20bcef0
bool UnitNearestCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Unit || analysis.CollectionIndex.IteratorIndex > 0) {
        return false;
    }

    const GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(analysis.Unit->GetOwner());
    analysis.City = player.GetCities().FindClosest(
        analysis.Unit->GetPlot(), true, analysis.Unit->GetOwner());
    analysis.CollectionIndex.IteratorIndex = 1;
    return true;
}

// Linux XP2 RVA 0x20bcf70
void UnitNearestCityAnalyzer::ClearCollection(
    GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI
