#pragma once

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include <utility>

namespace Simulation::Test {

// Give the prototype array a game lifetime and restore the enclosing game on exit.
struct BehaviorTreeGame {
    Components::Context context;
    Components::Game components{context, {}};
    GameCore::Game::Instance game;
    struct RestoreGame {
        GameCore::Game::Instance* previous;
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
    } restore{std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game)};

    explicit BehaviorTreeGame(GameCore::AI::GlobalAi* ai = nullptr) {
        using Factory = GameCore::AI::BehaviorTree::Factory;
        game.components = &components;
        game.global_ai = ai;
        components.RegisterComponent("GameStats", [] { return std::make_unique<Components::Component>(); });
        Factory::RegisterComponent("BehaviorTreeFactory", &Factory::CreateComponent);
        for (auto& entry : components.factories)
            components.AddComponent(entry.create(), entry.name.c_str());
    }
};

} // namespace Simulation::Test
