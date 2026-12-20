#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustTradeRouteYieldEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc7e0
GameEffectAnalysis::AnalysisData* AdjustTradeRouteYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<TradeData>();
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    data->m_onOrigin = processor.GetBooleanValue("AffectOrigin", true);
    data->m_onDestination = processor.GetBooleanValue("AffectDestination", false);
    return data.release();
}

// Linux XP2 RVA 0x20cc980
bool AdjustTradeRouteYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* trade = analysis.Player->GetTrade();
    if (!trade) return true;
    const int amount = int(unsigned(trade->GetOutgoingRouteCapacity()) * unsigned(data->m_amount));
    const auto income = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, analysis.Player);
    const bool opponent = analysis.Opponent != PlayerTypes{-1};
    if (data->m_onOrigin || (data->m_onDestination && opponent)) {
        auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                            analysis.StartTurn, analysis.TimeHorizon);
        if (!data->m_onOrigin) value *= FixedPoint{0.5f};
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    // The opponent divisor applies to the running total even when neither end pays.
    if (opponent) {
        const int majors = int(analysis.Player->game->GetAliveMajorsCount());
        analysis.ExpectedBonusValue = majors > 0 ? analysis.ExpectedBonusValue / majors : 0;
    }
    return true;
}

// Linux XP2 RVA 0x20dee20
AdjustTradeRouteYieldEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e1910
AdjustTradeRouteYieldEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
