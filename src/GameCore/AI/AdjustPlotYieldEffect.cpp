#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlotYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlotYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb200
GameEffectAnalysis::AnalysisData* AdjustPlotYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    AdjustYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4202, 0x33, 0) AdjustYieldData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20cb330
bool AdjustPlotYieldEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const AdjustYieldData*>(baseData);
    if (!data || !analysis.Plot) return false;
    if (!analysis.Plot->IsImpassable()) {
        const auto normalBonus = ValueManager::DiscountIncomeStream(
                                     FixedPoint{data->m_amount},
                                     FixedPoint{analysis.DiscountRate},
                                     analysis.TimeHorizon) -
                                 ValueManager::DiscountIncomeStream(
                                     FixedPoint{data->m_amount},
                                     FixedPoint{analysis.DiscountRate},
                                     analysis.StartTurn);
        const auto value = ValueManager::NormalizeYields(
            normalBonus * FixedPoint{0.5f}, data->m_yield, nullptr);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
