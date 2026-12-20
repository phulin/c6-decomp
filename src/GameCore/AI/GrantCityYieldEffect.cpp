#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantCityYieldEffect.hpp"

#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4b70
GameEffectAnalysis::AnalysisData* GrantCityYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("UnitProductionPercent", 0)).AsInt();
    if (amount <= 0) return nullptr;
    auto data = std::make_unique<GrantCityYieldData>();
    data->m_unitCostPercentage = FixedPoint{float(amount) * 0.01f};
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20d4ce0
bool GrantCityYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantCityYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    if (!analysis.Player->grand_strategic_ai) return false;
    const auto& production = analysis.Player->GetGrandStrategicAI().GetUnitProduction();
    const auto& units = Definitions::GetUnitDefinitions();
    int cost = 0;
    for (const auto& candidate : production) {
        const auto* unit = units.At(unsigned(candidate.UnitType));
        if (!unit) return false;
        cost = std::max(cost, unit->GetCost());
    }
    const auto amount = data->m_unitCostPercentage * FixedPoint{cost};
    // XP2 calls NormalizeYields but multiplies its original input by 0.1.
    (void)ValueManager::NormalizeYields(amount, data->m_yield, nullptr);
    const auto value = ValueManager::DiscountTimedIncomeStream(amount * FixedPoint{0.1f},
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dffc0
GrantCityYieldEffect::GrantCityYieldData::GrantCityYieldData() = default;

// Linux XP2 RVA 0x20e20c0
GrantCityYieldEffect::GrantCityYieldData::~GrantCityYieldData() = default;

} // namespace GameCore::AI
