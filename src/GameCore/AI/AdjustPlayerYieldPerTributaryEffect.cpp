#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerYieldPerTributaryEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d7f70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerTributaryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7675, 0x33, 0) YieldChangeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d80a0
bool AdjustPlayerYieldPerTributaryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;
    const int count = analysis.Player->GetInfluence().CountTributaries();
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, analysis.Player);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
