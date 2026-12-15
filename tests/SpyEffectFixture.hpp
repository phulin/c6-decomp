#pragma once

#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/Effects/Espionage.hpp"

namespace Simulation::Test {

template<class Product>
GameEffects::ModifierEffectReference SpyEffect(auto& live, GameEffects::ArgumentList arguments = {}) {
    live.definition->arguments = std::move(arguments);
    const auto owners = live.owner.use_count();
    auto effect = GameEffects::Factories::EffectFactory<Product>().Create(live.params);
    live.definition->arguments.clear();
    if (!effect || live.owner.use_count() != owners ||
        effect->Apply(live.owner, 0) || effect->Remove(live.owner, 0))
        throw std::runtime_error(Product::GetTypeName());
    return effect;
}

struct PromotionEffects {
    PlayerUnitProduction production;
    UnitTraining training{{}, production, nullptr};
    Initialization::UnitManager manager;

    PromotionEffects(Initialization::GrantPlayer& player, PlayerPromotions& pool, unsigned index)
        : manager{player, training, pool} {
        auto& rows = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetUnitType("UNIT_SPY");
        row->SetCollectionIndex(index);
        rows.push_back(std::move(row));
        player.unit_manager = &manager;
    }

    ~PromotionEffects() { manager.owner.unit_manager = nullptr; }
};

} // namespace Simulation::Test
