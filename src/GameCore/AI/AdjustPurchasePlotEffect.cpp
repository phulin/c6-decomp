#include "GameCore/AI/AdjustPurchasePlotEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include <cmath>

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6a60
GameEffectAnalysis::AnalysisData* AdjustPurchasePlotEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PurchasePlotData>();
    data->m_multiplier = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d6b50
bool AdjustPurchasePlotEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    analysis.Yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    if (!analysis.City || !analysis.City->m_pCityBuildAI) return true;
    const auto& site = analysis.City->GetCityBuildAI().GetBestPlotToBuy();
    if (!site.IsValid()) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const int cost = analysis.City->GetGold().GetPlotPurchaseCost(
        site, false, *analysis.City, map->GetImprovementBuilder());
    const auto* upkeep = analysis.Player ? analysis.Player->active_upkeep() : nullptr;
    if (!upkeep || !analysis.Player->GetTreasury()) return false;
    const auto income = FixedPoint::FromRaw(analysis.Player->GetTreasury()->GetGoldYield(upkeep->gold)).AsInt();
    if (income <= 0) return true;
    const float divisor = std::pow(1.0f + analysis.DiscountRate, float(cost / income));
    if (divisor != 0) Simulation::YieldAnalysis::Accumulate(analysis, int(float(cost) / divisor));
    return true;
}

// Linux XP2 RVA 0x20e01e0
AdjustPurchasePlotEffect::PurchasePlotData::PurchasePlotData() = default;

// Linux XP2 RVA 0x20e2280
AdjustPurchasePlotEffect::PurchasePlotData::~PurchasePlotData() = default;

} // namespace GameCore::AI
