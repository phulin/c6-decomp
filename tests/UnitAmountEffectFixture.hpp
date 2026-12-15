#pragma once

#include "AmountEffectFixture.hpp"

namespace Simulation::Test {

struct UnitAmountFixture {
    GameCore::AI::ValueManager values{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots;
    Modifiers::Events::Objects objects;
    GameEffects::Instance effects;
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    Modifiers::Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), owner};
    Modifiers::Object subject;

    UnitAmountFixture(GameCore::City::Placement& cities, GameCore::Unit::Instance& unit)
        : plots{*cities.grants.game.map, values}, objects{cities, plots, {}},
          effects{objects.pool, {.unit_grants = &cities.grants}} {
        auto& game = cities.grants.game;
        const auto id = unit.GetOwner();
        game.player_to_index[id] = game.player_to_id[id] = game.players[id].id = id;
        subject = objects.MakeObject(&unit, 0, 0);
    }
};

} // namespace Simulation::Test
