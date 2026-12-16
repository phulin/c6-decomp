#pragma once

namespace GameCore::Exports { struct Context; }
namespace Simulation { class TurnEffects; }

namespace Simulation::Initialization {

struct GameState;

// Call after each message manager initialization. The returned context and
// its local delivery callbacks borrow the game, queue and turn host.
[[nodiscard]] GameCore::Exports::Context BindLocalCommands(GameState&, TurnEffects&);

}
