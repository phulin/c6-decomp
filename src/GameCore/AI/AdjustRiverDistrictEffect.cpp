#include "GameCore/AI/AdjustRiverDistrictEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbc10
GameEffectAnalysis::AnalysisData* AdjustRiverDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<AdjustCostData>();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20cbd50
bool AdjustRiverDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjustCostData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player || !analysis.City->m_pCityBuildAI) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    FixedPoint best{0};
    const auto* districts = analysis.Player->GetDistricts();
    const auto* map = Context::Globals::GetMap();
    if (!districts || !map || !analysis.City->queue.effects.districts) return true;
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        const int index = int(row->GetCollectionIndex());
        const auto* site = build.GetBestLocationFor(DistrictTypes(index), false);
        const auto* plot = site ? map->BorrowPlot(site->index) : nullptr;
        if (!plot || !plot->IsRiver()) continue;
        const int cost = districts->GetCost(index);
        const auto amount = FixedPoint{cost} * data->m_amount;
        if (amount > best) best = amount;
    }
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto income = ValueManager::NormalizeYields(best, production, nullptr);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ded60
AdjustRiverDistrictEffect::AdjustCostData::AdjustCostData() = default;

// Linux XP2 RVA 0x20e1890
AdjustRiverDistrictEffect::AdjustCostData::~AdjustCostData() = default;

} // namespace GameCore::AI
