#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustTradeRouteCapacityEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc580
GameEffectAnalysis::AnalysisData* AdjustTradeRouteCapacityEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &TradeData::m_amount);
}

// Linux XP2 RVA 0x20cc670
bool AdjustTradeRouteCapacityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto value = ValueManager::TradeRouteValue(analysis.Player, FixedPoint{analysis.DiscountRate},
                                                      analysis.StartTurn, analysis.TimeHorizon, data->m_amount);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dee00
AdjustTradeRouteCapacityEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e18f0
AdjustTradeRouteCapacityEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
