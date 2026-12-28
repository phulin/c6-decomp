#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictYieldAppealEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictYieldAppealEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5770
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldAppealEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("YieldChange", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const int requiredAppeal = processor.GetNumericValue("RequiredAppeal", 0).AsInt();
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2754, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_requiredAppeal = requiredAppeal;
    data->m_yield = YieldTypes(int(yield));
    return data;
}

// Linux XP2 RVA 0x20c5900
bool AdjustDistrictYieldAppealEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance &&
        analysis.DistrictInstance->GetPlot()->GetAppeal() >= data->m_requiredAppeal) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    } else if (analysis.Plot && analysis.Plot->GetAppeal() >= data->m_requiredAppeal) {
        analysis.Yield = data->m_yield;
        analysis.ExpectedBonusValue += data->m_amount;
    }
    return true;
}

} // namespace GameCore::AI
