#pragma once

#include "c6/game_components.hpp"
#include "c6/initialization.hpp"
#include "c6/map_signal.hpp"
#include "c6/messages.hpp"
#include "c6/modifiers.hpp"

namespace c6::initialization {

// The ordinary simulator bindings borrow their receiver. Keep those references
// stable for the lifetime of a game, including during GameStream::Reset.
struct GameState {
    GameState(components::Game&, Configuration&, Random& map_random, Effects&);
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    Processor processor;
    Random gameplay;
    bool gameplay_changed = false;
    std::uint64_t archive_id = 0;
    messages::PauseState pause;
    Initializer game;
    std::unique_ptr<modifiers::ModifierSystem> effects;
    MessageHandle map_initialized;

    void OnMapInitialized(map::Instance*);
};

// A registry can also be used by a standalone initializer.
GameState* OwnedState(Initializer&);
Random& EditGameplay(Initializer&) noexcept;

} // namespace c6::initialization
