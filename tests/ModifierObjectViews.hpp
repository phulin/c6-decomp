#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ObjectInterfaces.hpp"

namespace Simulation::Test {

inline bool UsesCurrentGame(GameEffects::IGameInterface& view) {
    GameCore::Game::Instance current;
    auto*& global = GameCore::Context::Globals::ms_pkCurrentGame;
    auto* saved = global;
    global = &current;
    const bool bound = view.GetGame() == &current && view.EditGame() == &current;
    global = saved;
    return bound && view.GetGame() == saved && view.EditGame() == saved;
}

} // namespace Simulation::Test
