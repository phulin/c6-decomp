#include "GameCore/AI/AdjustTradeRouteYieldOtherEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccb10
GameEffectAnalysis::AnalysisData* AdjustTradeRouteYieldOtherEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &TradeData::m_amount);
}

// Linux XP2 RVA 0x20ccc40
bool AdjustTradeRouteYieldOtherEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* trade = analysis.Player->GetTrade();
    if (!trade) return false;
    const int amount = int(unsigned(trade->GetOutgoingRouteCapacity()) * unsigned(data->m_amount));
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{amount}, data->m_yield, analysis.Player);
    return true;
}

// Linux XP2 RVA 0x20dee40
AdjustTradeRouteYieldOtherEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e1930
AdjustTradeRouteYieldOtherEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
