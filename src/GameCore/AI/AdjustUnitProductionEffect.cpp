#include "GameCore/AI/AdjustUnitProductionEffect.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Simulation/UnitModifierValue.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf3a0
GameEffectAnalysis::AnalysisData* AdjustUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto& units = Definitions::GetUnitDefinitions();
    const auto type = processor.GetDefinitionIndex("UnitType", units, UINT32_MAX);
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (type == UINT32_MAX || !amount) return nullptr;
    auto data = std::make_unique<UnitProductionData>();
    data->m_multiplier = float(amount) * 0.01f;
    data->m_unit = UnitTypes(int(type));
    const auto* tech = units.At(type)->GetPrereqTechReference();
    data->m_requiredTech = TechTypes(tech ? int(tech->GetCollectionIndex()) : -1);
    return data.release();
}

// Linux XP2 RVA 0x20cf560
bool AdjustUnitProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const UnitProductionData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const int type = int(data->m_unit);
    (void)Simulation::UnitModifierValue::Cost(analysis, type);
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    for (const auto& [id, city] : analysis.Player->GetCities()->GetList()) {
        if (analysis.City && analysis.City != &city) continue;
        const auto* build = city.m_pCityBuildAI;
        const auto* rates = city.yields ? &*city.yields : build ? build->yields : nullptr;
        if (!build || !rates) throw std::logic_error("unit production analysis needs city AI and production rates");
        const auto turns = [&](FixedPoint adjustment) {
            const auto rate = rates->GetProductionYield(0x15d11e18u);
            const auto cost = city.queue.GetUnitProductionCost(type, 0);
            return city.queue.GetTurnsLeft({Simulation::ProductionKind::unit, type}, {.cost = cost},
                                           rate, adjustment.GetRaw());
        };
        // The baseline query precedes the adjusted estimate. Only the latter limits the stream.
        (void)turns(FixedPoint{});
        const int finish = int(unsigned(analysis.StartTurn) + unsigned(turns(data->m_multiplier)));
        const auto odds = build->OddsOfBuilding(data->m_unit, analysis.TimeHorizon);
        const auto income = odds * build->GetCityYield(production) * data->m_multiplier;
        const FixedPoint rate{analysis.DiscountRate};
        const auto end = ValueManager::DiscountIncomeStream(income, rate, std::min(analysis.TimeHorizon, finish));
        const auto start = ValueManager::DiscountIncomeStream(income, rate, analysis.StartTurn);
        const auto value = ValueManager::NormalizeYields(end - start, production, nullptr);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20df330
AdjustUnitProductionEffect::UnitProductionData::UnitProductionData() = default;

// Linux XP2 RVA 0x20e1b40
AdjustUnitProductionEffect::UnitProductionData::~UnitProductionData() = default;

} // namespace GameCore::AI
