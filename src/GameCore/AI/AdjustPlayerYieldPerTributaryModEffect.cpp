#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da000
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerTributaryModEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8277, 0x33, 0) YieldChangeData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20da170
bool AdjustPlayerYieldPerTributaryModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;

    const auto currentIncome = analysis.Player->GetStats().GetYield(data->m_yield, true);
    const int numTributaries = analysis.Player->GetInfluence().CountTributaries();
    const auto value = ValueManager::NormalizeYields(
        data->m_multiplier * currentIncome * FixedPoint{numTributaries}, data->m_yield, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
