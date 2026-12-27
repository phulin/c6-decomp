#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "au/GameCore/AI/AdjustTradeRouteImmunityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc6f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteImmunityEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cc700
bool AdjustTradeRouteImmunityEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Player && analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1) &&
        analysis.Player->GetTrade().GetOutgoingRouteCapacity() >
            analysis.Player->GetUnits().GetNumUnitsOfType(analysis.Unit1)) {
        analysis.ExpectedBonusValue += unsigned((ValueManager::TradeRouteValue(
            analysis.Player, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon, 1) * GameCore::FixedPoint{0.01f}).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
