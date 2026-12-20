#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/MountainTunnelEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"
#include "Simulation/PlotRequirements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d71a0
GameEffectAnalysis::AnalysisData* MountainTunnelEffect::InitializeData(const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d71b0
bool MountainTunnelEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map || !map->GetRouteBuilder()) return false;
    const auto* game = map->GetGame();
    const auto* manager = game && game->components ? Map::Route::Manager::Get(game->components->map.get()) : nullptr;
    if (!manager) return false;
    const auto& roads = map->GetRouteBuilder()->map.routes;
    int routes = 0;
    bool portal = false;
    bool mountain = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20dca90
        [&](const Map::Plot::Instance* neighbor) {
            if (roads.at(neighbor->plot.index).IsRoute()) ++routes;
            else if (manager->GetPortalAtPlot(&neighbor->plot)) portal = true;
            if (Simulation::Stats::IsMountain(neighbor->tile())) mountain = true;
        });
    if (portal || !mountain) return true;
    if (!analysis.Player->external_targets) return false;
    const auto income = ValueManager::GetBestTradeRouteValue(analysis.Player) * FixedPoint{routes} * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

} // namespace GameCore::AI
