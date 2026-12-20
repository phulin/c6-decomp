#include "Simulation/LocalCommands.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/Manager.hpp"

#include "GameCore/Game/Instance/Initialization.hpp"
#include "Simulation/TurnEffects.hpp"

#include <stdexcept>

namespace Simulation::Initialization {

GameCore::Exports::Context BindLocalCommands(GameState& state, TurnEffects& turns) {
    auto& game = state.game;
    if (!game.messages) throw std::logic_error("local commands require the game's message manager");
    if (turns.world && turns.world != &state.world)
        throw std::invalid_argument("turn host bound to a different game");
    if (game.diplomacy_setup && &game.diplomacy_setup->turns != &turns)
        throw std::invalid_argument("diplomacy bound to a different turn host");
    auto& queue = *game.messages;
    auto& processor = state.processor;
    turns.autoplay_effects.config = &game.config;
    queue.BindTurns(processor, turns, [&state] { return state.pause.IsPaused(); });
    queue.BindPause(state.pause);
    if (auto* setup = game.diplomacy_setup)
        Messages::BindDiplomacy(queue, setup->sessions, processor, turns);
    GameCore::Exports::Context context{queue, processor, turns};
    context.broadcast = context.local = [&processor, &queue](std::string_view bytes) {
        queue.QueueMessage(processor.local_player, bytes);
    };
    return context;
}

} // namespace Simulation::Initialization
