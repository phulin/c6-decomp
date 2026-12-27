#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictBaseYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictBaseYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5a50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictBaseYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2800, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5b80
bool AdjustDistrictBaseYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                  analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    } else if (analysis.Plot) {
        analysis.Yield = data->m_yield;
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(data->m_amount));
    }
    return true;
}

} // namespace GameCore::AI
