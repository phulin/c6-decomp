#pragma once

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"

#include <algorithm>

namespace Simulation::Modifiers {

// Only the registry uses simulator callables. Creation, initialization and
// dispatch all go through the native factory and the shared effect interface.
EffectFactory BindEffectFactory(GameEffects::Instance& game,
                                       const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory);

void BindFactory(ModifierRegistry& registry, GameEffects::Instance& game,
                        const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory);

template<class Product>
void RegisterEffect(ModifierRegistry& registry, GameEffects::Instance& game) {
    const auto type = GameCore::Utilities::MakeHash(Product::GetTypeName());
    if (std::ranges::none_of(registry.rows, [type](const auto& row) { return row.effect == type; }) ||
        std::ranges::any_of(registry.effects, [type](const auto& item) { return item->type == type; })) return;

    BindFactory(registry, game, std::make_shared<GameEffects::Factories::EffectFactory<Product>>());
}

} // namespace Simulation::Modifiers
