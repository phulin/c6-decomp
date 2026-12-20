#include "GameCore/AI/AdjustBanResourceEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3af0
bool AdjustBanResourceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Player || analysis.Resource == ResourceTypes{-1}) return false;
    const auto& player = *analysis.Player;
    const auto* stock = player.GetResources();
    if (!stock) return false;
    if (stock->GetAvailableResourceAmount(int(analysis.Resource), true)) return true;
    if (!player.game) return false;
    for (int id : player.game->GetAliveMajors()) {
        const auto& other = player.game->players[id];
        if (&other == &player) continue;
        const auto* diplomacy = player.GetDiplomacy();
        const auto* relations = Simulation::WarEvaluation::Relations(player);
        if (!diplomacy || !relations) return false;
        if (diplomacy->HasAllied(other.GetID(), *relations)) continue;
        const int weight = Simulation::WarEvaluation::AtWar(player, other.GetID(), relations) ? 100 :
                           diplomacy->HasDenounced(other.GetID()) ? 60 : 25;
        const auto* resources = other.GetResources();
        if (!resources) return false;
        const int amount = resources->GetAvailableResourceAmount(int(analysis.Resource), true);
        Simulation::YieldAnalysis::Accumulate(analysis, int(unsigned(amount) * unsigned(weight)));
    }
    return true;
}

// Linux XP2 RVA 0x20e0c10
GameEffectAnalysis::AnalysisData* AdjustBanResourceEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

} // namespace GameCore::AI
