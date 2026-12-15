#pragma once

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Formation/Instance.hpp"

namespace Simulation::UnitModifierValue {

inline int Cost(const GameCore::AI::GameModifierAnalysis& analysis, int type) {
    const auto* player = analysis.Player;
    if (!player || !player->game || !player->game->commands || !player->game->commands->worlds.formation)
        throw std::logic_error("unit modifier analysis needs the active player's unit costs");
    const auto& military = player->game->commands->worlds.formation->military(player->GetID());
    return military.training.player.GetCost(type);
}

inline int Cost(const GameCore::AI::GameModifierAnalysis& analysis) {
    return Cost(analysis, analysis.Unit->GetType());
}

} // namespace Simulation::UnitModifierValue
