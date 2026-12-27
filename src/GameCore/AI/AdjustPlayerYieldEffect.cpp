#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d7a40
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7598, 0x33, 0) YieldChangeData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d7b70
bool AdjustPlayerYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_yield) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_multiplier}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
