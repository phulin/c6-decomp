#pragma once

#include "BehaviorTreeGame.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace Simulation::Test {

struct EnvoyRequirementFixture : ConstructionFixture {
    DefinitionContext catalog{game};
    BehaviorTreeGame active;
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameEffects::Instance effects;
    GameCore::Game::Signals& signals = game.GetSignals();

    explicit EnvoyRequirementFixture(Influence::EnvoyOrders& orders, Modifiers::EffectBindings bindings = {})
        : effects(objects.pool, std::move(bindings)) {
        game.components = &active.components;
        active.game.effects = &effects;
        for (int id : orders.alive) {
            processor.players[id].valid = processor.players[id].alive = true;
            game.players[id].id = game.player_to_index[id] = game.player_to_id[id] = id;
            config.slots[id].level = id < 3 ? Initialization::major : Religion::minor_level;
        }
        orders.BindGame(game);
    }

    Modifiers::Object player(int id) { return objects.MakeObject(game.GetPlayer(id)); }

    GameEffects::RequirementParameters parameters(int context, int subject) {
        return {effects, std::make_shared<GameEffects::SimpleRequirementDefinition>(), player(context), player(subject)};
    }
};

} // namespace Simulation::Test
