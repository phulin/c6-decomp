#pragma once

#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Player/Governors.hpp"

namespace Simulation::Test {

struct GovernorEffectFixture : PlayerAmountFixture {
    Components::Context context;
    Components::Game components{context, {}};

    explicit GovernorEffectFixture(GameCore::Player::Governors& state) {
        auto& manager = components.CreatePlayerManager();
        GameCore::Player::Governors::Register(manager, "Governors", [&state] {
            return std::make_unique<Governors::GovernorComponent>(state);
        });
        manager.roster[0].AddComponent(manager.entries.at(manager.governors_index).create());
        game.components = &components;
        game.players[0].game = &game;
    }

    ~GovernorEffectFixture() { game.components = nullptr; }
};

} // namespace Simulation::Test
