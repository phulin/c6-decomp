#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictYieldModifierEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictYieldModifierEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5e90
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2877, 0x33, 0) YieldModifierData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5fc0
bool AdjustDistrictYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (!analysis.DistrictInstance) return true;
    const float scale = float(data->m_multiplier) * 0.01f;
    const int current = analysis.DistrictInstance->GetYield(data->m_yield);
    const auto stream = ValueManager::NormalizeYields(FixedPoint{float(current) * scale}, data->m_yield, nullptr);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
