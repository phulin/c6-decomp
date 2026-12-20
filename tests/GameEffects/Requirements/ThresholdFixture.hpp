#pragma once

#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

namespace Simulation::Test {

struct ThresholdFixture : ConstructionFixture {
    using Globals = GameCore::Context::Globals;
    GameCore::Context::Instance* previous_context = Globals::GetContext();
    GameCore::Game::Instance* previous_game = Globals::GetGame();
    DefinitionContext catalog{game};
    Components::Context parent;
    Components::Game components{parent, {}};
    GameCore::Game::Instance active;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool};

    ThresholdFixture() {
        active.components = game.components = &components;
        active.effects = &effects;
        Globals::ms_pkCurrentGame = &active;
    }

    ~ThresholdFixture() {
        game.components = nullptr;
        Globals::ms_pkCurrentGame = previous_game;
        Globals::ms_pkCurrentContext = previous_context;
    }
};

} // namespace Simulation::Test
