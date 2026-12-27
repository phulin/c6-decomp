#include "FixedPointT.inl"
#include "GameCore/AI/MountainTunnelEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "au/GameCore/AI/MountainTunnelEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d71a0
GameCore::AI::GameEffectAnalysis::AnalysisData * MountainTunnelEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d71b0
bool MountainTunnelEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return true;

    int numAdjacentRoads = 0;
    const auto& map = Context::Globals::GetMap();
    const auto& routeManager = Map::Route::Manager::Get(*map);
    bool hasNeighborPortal = false;
    bool hasNeighborMountain = false;
    // Linux XP2 RVA 0x20dca90
    const auto adjacentRoads = [&](const Map::Plot::Instance* plot) {
        if (plot->IsRoute()) {
            ++numAdjacentRoads;
        } else if (routeManager.GetPortalAtPlot(plot)) {
            hasNeighborPortal = true;
        }
        if (plot->IsMountain()) hasNeighborMountain = true;
    };
    map->IterateRing(analysis.Plot, 1, adjacentRoads);

    if (!hasNeighborPortal && hasNeighborMountain) {
        const FixedPoint tradeValuePerTurn =
            ValueManager::GetBestTradeRouteValue(analysis.Player) *
            FixedPoint{numAdjacentRoads} * FixedPoint{0.5f};
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            tradeValuePerTurn, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
