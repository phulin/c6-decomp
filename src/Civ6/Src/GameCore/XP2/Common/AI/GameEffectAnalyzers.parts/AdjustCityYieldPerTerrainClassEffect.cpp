#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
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
