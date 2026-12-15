#pragma once

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"

#include <algorithm>

namespace Simulation::Modifiers {

// Only the registry uses simulator callables. Creation, initialization and
// dispatch all go through the native factory and the shared effect interface.
inline EffectFactory BindEffectFactory(GameEffects::Instance& game,
                                       const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory) {
    EffectFactory binding;
    binding.type = factory->GetTypeId();
    binding.create = [&game, factory](const Definition& definition, const Object& owner) -> std::optional<Effect> {
        if (!definition) return {};
        auto product = factory->Create({game, std::make_shared<DefinitionRef>(definition), owner});
        if (!product) return {};
        return BindEffect(product);
    };
    binding.validate = [factory](const Definition& definition) {
        return int(factory->ValidateDefinition(definition ? std::make_shared<DefinitionRef>(definition) : nullptr));
    };
    return binding;
}

inline void BindFactory(ModifierRegistry& registry, GameEffects::Instance& game,
                        const std::shared_ptr<GameEffects::IModifierEffectFactory>& factory) {
    registry.effects.push_back(std::make_shared<EffectFactory>(BindEffectFactory(game, factory)));
}

template<class Product>
void RegisterEffect(ModifierRegistry& registry, GameEffects::Instance& game) {
    const auto type = GameCore::Utilities::MakeHash(Product::GetTypeName());
    if (std::ranges::none_of(registry.rows, [type](const auto& row) { return row.effect == type; }) ||
        std::ranges::any_of(registry.effects, [type](const auto& item) { return item->type == type; })) return;

    BindFactory(registry, game, std::make_shared<GameEffects::Factories::EffectFactory<Product>>());
}

} // namespace Simulation::Modifiers
