#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "au/GameCore/AI/AdjustCityYieldPerTerrainClassEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4870
GameEffectAnalysis::AnalysisData* AdjustCityYieldPerTerrainClassEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    YieldTerrainClassData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto improvement = processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || improvement == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2461, 0x33, 0) YieldTerrainClassData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    data->m_improvement = ImprovementTypes(improvement);
    return data;
}

// Linux XP2 RVA 0x20c49f0
bool AdjustCityYieldPerTerrainClassEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const int count = analysis.Player->GetStats().GetNumDifferentTerrainTypesForCities();
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(count));
    } else {
        const auto* data = static_cast<const YieldTerrainClassData*>(baseData);
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        const auto income = ValueManager::NormalizeYields(FixedPoint{total}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
