#include "GameCore/AI/AdjustOpenBordersInfluenceEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8ef0
GameEffectAnalysis::AnalysisData* AdjustOpenBordersInfluenceEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d8f00
bool AdjustOpenBordersInfluenceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Player) return true;
    const auto* game = analysis.Player->game;
    if (!game) return false;
    const auto* orders = Simulation::InfluenceAnalysis::Orders(*analysis.Player);
    for (int minor : game->GetAliveMinors()) {
        if (!orders || !orders->players.contains(minor)) return false;
        if (orders->GetSuzerain(minor) != analysis.Player->GetID())
            Simulation::YieldAnalysis::Accumulate(analysis, 10);
    }
    return true;
}

} // namespace GameCore::AI
