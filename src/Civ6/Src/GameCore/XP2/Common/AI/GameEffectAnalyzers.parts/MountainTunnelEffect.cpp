#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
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
