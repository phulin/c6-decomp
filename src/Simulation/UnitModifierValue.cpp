#include "Simulation/UnitModifierValue.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace Simulation::UnitModifierValue {

int Cost(const GameCore::AI::GameModifierAnalysis& analysis, int type) {
    const auto* player = analysis.Player;
    if (!player || !player->game || !player->game->commands || !player->game->commands->worlds.formation)
        throw std::logic_error("unit modifier analysis needs the active player's unit costs");
    const auto& military = player->game->commands->worlds.formation->military(player->GetID());
    return military.RequireExecution(player->GetID()).training.player.GetCost(type);
}

int Cost(const GameCore::AI::GameModifierAnalysis& analysis) {
    return Cost(analysis, analysis.Unit->GetType());
}

} // namespace Simulation::UnitModifierValue
