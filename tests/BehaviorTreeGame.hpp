#pragma once

#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Game/Stats.hpp"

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
    GameCore::Game::Instance& game = components;
    struct RestoreGame {
        GameCore::Game::Instance* previous;
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
    } restore{std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game)};

    explicit BehaviorTreeGame(GameCore::AI::GlobalAi* ai = nullptr) {
        using Factory = GameCore::AI::BehaviorTree::Factory;
        game.global_ai = ai;
        components.RegisterComponent("GameStats", [] { return new GameCore::Game::Stats; });
        Factory::RegisterComponent("BehaviorTreeFactory", &Factory::CreateComponent);
        for (const auto& entry : game.m_kComponentRegistry)
            game.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    }
};

} // namespace Simulation::Test
