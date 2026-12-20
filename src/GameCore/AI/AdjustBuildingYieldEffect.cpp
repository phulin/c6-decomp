#include "GameCore/AI/AdjustBuildingYieldEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20be770
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new BuildingYieldData;
    data->m_amount = amount;
    data->m_building = BuildingTypes{static_cast<int>(building)};
    data->m_yield = YieldTypes{static_cast<int>(yield)};
    return data;
}

// Linux XP2 RVA 0x20be900
bool AdjustBuildingYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City) return true;
    auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, analysis.Player);
    if (!analysis.City->GetBuildings().HasBuilding(int(data->m_building))) income *= FixedPoint{0.5f};
    const FixedPoint rate{analysis.DiscountRate};
    auto value = ValueManager::DiscountIncomeStream(income, rate, analysis.TimeHorizon);
    value -= ValueManager::DiscountIncomeStream(income, rate, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20dd8a0
AdjustBuildingYieldEffect::BuildingYieldData::BuildingYieldData() = default;

// Linux XP2 RVA 0x20e0d70
AdjustBuildingYieldEffect::BuildingYieldData::~BuildingYieldData() = default;

} // namespace GameCore::AI
