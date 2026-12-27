#include "GameCore/AI/UnitNearestCityAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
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
