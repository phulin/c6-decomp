#include "GameCore/AI/AdjustTradeRouteImmunityEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc6f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteImmunityEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
