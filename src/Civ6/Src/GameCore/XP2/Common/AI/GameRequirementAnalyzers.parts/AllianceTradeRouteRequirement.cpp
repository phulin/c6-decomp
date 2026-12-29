#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/AllianceTradeRouteRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1d10
GameRequirementAnalysis::DataPtr AllianceTradeRouteRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1d20
bool AllianceTradeRouteRequirement::MeetsRequirement(
    GameModifierAnalysis & analysis, GameRequirementAnalysis::DataPtr,
    AiMapChanges &) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes::NO_PLAYER) return false;

    for (const auto & city : analysis.Player->GetCities()) {
        for (const auto & connectedCityId : city.GetCityBuildAI().GetTrade()) {
            if (connectedCityId.TradeCity.GetOwner() == analysis.Opponent) return true;
        }
    }

    return false;
}

} // namespace GameCore::AI
