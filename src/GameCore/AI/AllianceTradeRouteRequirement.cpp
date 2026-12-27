#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Trade/City.inl"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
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
