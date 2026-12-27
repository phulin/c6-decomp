#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerToken.hpp"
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
#include "au/GameCore/AI/AdjustPlayerYieldPerToken.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9e00
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerToken::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PlayerYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8244, 0x33, 0) PlayerYieldData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d9f30
bool AdjustPlayerYieldPerToken::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_Yield) return true;

    const int amount = analysis.Player->GetInfluence().CountTokensGivenToAnyPlayer() * data->m_amount;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(FixedPoint{amount}, data->m_Yield, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
