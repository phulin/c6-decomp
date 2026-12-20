#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AllianceTradeRouteRequirement.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1d10
GameRequirementAnalysis::DataPtr AllianceTradeRouteRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1d20
bool AllianceTradeRouteRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [slot, city] : cities->GetList()) {
        if (!city.HasCityBuildAI()) continue;
        for (const auto& connection : city.GetCityBuildAI().GetTrade())
            if (connection.TradeCity.GetOwner() == analysis.Opponent) return true;
    }
    return false;
}

} // namespace GameCore::AI
