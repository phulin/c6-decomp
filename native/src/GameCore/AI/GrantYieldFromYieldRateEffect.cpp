#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantYieldFromYieldRateEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6800
GameEffectAnalysis::AnalysisData* GrantYieldFromYieldRateEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Multiplier", 0).AsInt();
    const auto granted = processor.GetDefinitionIndex("YieldToGrant", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto based = processor.GetDefinitionIndex("YieldToBaseOn", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || granted == UINT32_MAX || based == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7312, 0x33, 0) GrantYieldData;
    data->m_multiplier = amount;
    data->m_yieldGranted = YieldTypes(granted);
    data->m_yieldBased = YieldTypes(based);
    return data;
}

// Linux XP2 RVA 0x20d6980
bool GrantYieldFromYieldRateEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto rate = analysis.Player->GetYieldRate(data->m_yieldBased);
    const auto amount = ValueManager::NormalizeYields(rate * FixedPoint{data->m_multiplier},
        data->m_yieldGranted, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
