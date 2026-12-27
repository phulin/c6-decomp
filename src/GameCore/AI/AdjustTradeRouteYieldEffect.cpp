#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc7e0
GameEffectAnalysis::AnalysisData* AdjustTradeRouteYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4556, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    data->m_onOrigin = processor.GetBooleanValue("AffectOrigin", true);
    data->m_onDestination = processor.GetBooleanValue("AffectDestination", false);
    return data;
}

// Linux XP2 RVA 0x20cc980
bool AdjustTradeRouteYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const FixedPoint income = ValueManager::NormalizeYields(
        FixedPoint{analysis.Player->GetTrade().GetOutgoingRouteCapacity() * data->m_amount}, data->m_yield,
        analysis.Player);
    if (data->m_onOrigin) {
        const auto discounted = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += discounted.AsInt();
    } else if (data->m_onDestination && analysis.Opponent != static_cast<PlayerTypes>(-1)) {
        analysis.ExpectedBonusValue +=
            (ValueManager::DiscountTimedIncomeStream(
                 income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon) *
             FixedPoint{0.5f})
                .AsInt();
    }

    if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
        const int iAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
        if (iAliveMajors > 0) {
            analysis.ExpectedBonusValue /= iAliveMajors;
        } else {
            analysis.ExpectedBonusValue = 0;
        }
    }
    return true;
}

} // namespace GameCore::AI
