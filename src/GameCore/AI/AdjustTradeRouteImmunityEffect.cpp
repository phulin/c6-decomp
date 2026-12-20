#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc6f0
GameEffectAnalysis::AnalysisData* AdjustTradeRouteImmunityEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cc700
bool AdjustTradeRouteImmunityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    const auto* player = analysis.Player;
    if (!player || analysis.Unit1 == UnitTypes{-1}) return true;
    const auto* trade = player->GetTrade();
    const auto* units = player->GetUnits();
    if (!trade || !units) return false;
    if (trade->GetOutgoingRouteCapacity() > units->GetNumUnitsOfType(int(analysis.Unit1))) {
        const auto value = ValueManager::TradeRouteValue(player, FixedPoint{analysis.DiscountRate},
                                                         analysis.StartTurn, analysis.TimeHorizon, 1);
        Simulation::YieldAnalysis::Accumulate(analysis, (value * FixedPoint{0.01f}).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
