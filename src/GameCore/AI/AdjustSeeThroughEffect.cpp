#include "GameCore/AI/AdjustSeeThroughEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "Simulation/UnitModifierValue.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce8f0
GameEffectAnalysis::AnalysisData* AdjustSeeThroughEffect::InitializeData(const GameEffects::ArgumentList&) const {
    return new AnalysisData;
}

// Linux XP2 RVA 0x20ce930
bool AdjustSeeThroughEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (!analysis.Unit) return true;
    const auto cost = Simulation::UnitModifierValue::Cost(analysis);
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto value = ValueManager::NormalizeYields(FixedPoint{float(cost) * 0.25f}, production, nullptr);
    auto& bonus = analysis.ExpectedBonusValue;
    bonus = int(unsigned(bonus) + unsigned(value.AsInt()));
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map ? analysis.Unit->GetPlot(map->grid) : nullptr;
    const auto* area = plot ? map->View(plot->index).GetArea() : nullptr;
    if (!area) throw std::logic_error("unit feature analysis needs the current area");
    if (analysis.Player->GetTargets().GetAreaPercentRevealed(area->first) > 0.75f)
        bonus = int(unsigned(bonus) * 2u);
    return true;
}

} // namespace GameCore::AI
