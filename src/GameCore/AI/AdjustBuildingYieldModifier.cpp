#include "GameCore/AI/AdjustBuildingYieldModifier.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bea50
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldModifier::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<BuildingYieldData>();
    data->m_building = BuildingTypes(int(building));
    data->m_yield = YieldTypes(int(yield));
    data->m_amount = amount / 100;
    return data.release();
}

// Linux XP2 RVA 0x20bec20
bool AdjustBuildingYieldModifier::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City || !analysis.City->GetBuildings().HasBuilding(int(data->m_building))) return true;
    const auto& city = *analysis.City;
    const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
    if (!rates) return false;
    const auto base = rates->CalculateYieldFromOwnedBuilding(int(data->m_building), int(data->m_yield));
    const auto income = ValueManager::NormalizeYields(FixedPoint::FromRaw(base) * data->m_amount,
                                                       data->m_yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dd8c0
AdjustBuildingYieldModifier::BuildingYieldData::BuildingYieldData() = default;

// Linux XP2 RVA 0x20e0d90
AdjustBuildingYieldModifier::BuildingYieldData::~BuildingYieldData() = default;

} // namespace GameCore::AI
