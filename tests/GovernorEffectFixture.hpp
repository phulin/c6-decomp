#pragma once

#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/Governors.hpp"

#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Governor.hpp"

#include <stdexcept>

namespace Simulation::Test {

struct PlayerGovernorEffectFixture : PlayerAmountFixture {
    Components::Context context;
    Components::Game components{context, {}};

    explicit PlayerGovernorEffectFixture(GameCore::Player::Governors& state) {
        auto& manager = components.CreatePlayerManager();
        GameCore::Player::Governors::Register(manager, "Governors", [&state] {
            return new Governors::GovernorComponent(state);
        });
        manager.roster[0].AddComponent(manager.entries.at(manager.governors_index).m_kCreator());
        game.components = &components;
        game.players[0].game = &game;
    }

    ~PlayerGovernorEffectFixture() { game.components = nullptr; }
};

struct GovernorEffectFixture {
    GameEffects::ObjectPool pool;
    GameEffects::Instance game{pool};
    std::shared_ptr<GameEffects::Objects::Governor> subject;

    GovernorEffectFixture(GameCore::Player::Governors& manager, GameCore::Governor::Instance& governor)
        : subject(std::make_shared<GameEffects::Objects::Governor>(manager, &governor, 0, 0)) {
        if (subject->EditGovernor() != &governor) throw std::runtime_error("unresolved governor subject");
    }

    template<class Product>
    std::shared_ptr<Product> Create(const char* amount) {
        return CreateWith<Product>(amount ? GameEffects::ArgumentList{{"Amount", amount}} : GameEffects::ArgumentList{});
    }

    template<class Product>
    std::shared_ptr<Product> CreateWith(GameEffects::ArgumentList arguments) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->arguments = std::move(arguments);
        auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
        GameEffects::Factories::EffectFactory<Product> factory;
        auto product = factory.Create({game, std::make_shared<Modifiers::DefinitionRef>(definition), owner});
        if (!product || owner.use_count() != 1 || definition.use_count() != 1 ||
            product->Apply(owner, 41) || product->Remove(owner, 41))
            throw std::runtime_error("governor product retained parameters or accepted unsupported subject");
        return std::static_pointer_cast<Product>(product);
    }
};

} // namespace Simulation::Test
