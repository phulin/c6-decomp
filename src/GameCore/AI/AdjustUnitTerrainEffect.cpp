#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce260
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    return new GameEffectAnalysis::AnalysisData;
}

// Linux XP2 RVA 0x20ce2a0
bool AdjustUnitTerrainEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    const auto* unit = analysis.Unit;
    if (!unit || unit->operations.IsDelayedDeath()) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) throw std::logic_error("unit terrain analysis needs the active map");
    const auto* plot = unit->GetPlot(map->grid);
    if (!plot) return true;

    const auto* player = analysis.Player;
    if (!player || player->game != &map->game || !player->game->commands ||
        !player->game->commands->worlds.formation)
        throw std::logic_error("unit terrain analysis needs the active player's unit costs");
    const auto& military = player->game->commands->worlds.formation->military(player->GetID());
    const int cost = military.training.player.GetCost(unit->GetType());
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto value = ValueManager::NormalizeYields(FixedPoint{float(cost) * 0.33f}, production, nullptr);
    auto& bonus = analysis.ExpectedBonusValue;
    bonus = int(unsigned(bonus) + unsigned(value.AsInt()));
    const auto* area = map->View(plot->index).GetArea();
    if (!area) throw std::logic_error("unit terrain analysis needs an area for the current plot");
    if (player->GetTargets().GetAreaPercentRevealed(area->first) <= 0.25f)
        bonus = int(unsigned(bonus) * 2u);
    return true;
}

} // namespace GameCore::AI
