#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantCityYieldEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GrandStrategicUnitProduction.inl"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantCityYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4b70
GameEffectAnalysis::AnalysisData* GrantCityYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantCityYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("UnitProductionPercent", 0).AsInt();
    if (amount <= 0) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6760, 0x33, 0) GrantCityYieldData;
    data->m_unitCostPercentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20d4ce0
bool GrantCityYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantCityYieldData*>(baseData);
    if (!analysis.City || !analysis.Player) return true;

    const UnitProduction& unitProduction = analysis.Player->GetGrandStrategicAI().GetUnitProduction();
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    int bestCost = 0;
    for (const UnitEfficiencyInfo& unit : unitProduction) {
        const int cost = unitDefs.At(static_cast<unsigned int>(unit.UnitType))->GetCost();
        bestCost = cost < bestCost ? bestCost : cost;
    }

    FixedPoint bonus = data->m_unitCostPercentage * FixedPoint{bestCost};
    FixedPoint bonusValue = ValueManager::NormalizeYields(bonus, data->m_yield, nullptr);
    (void)bonusValue;
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bonus * FixedPoint{0.1f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
