#pragma once

#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <stdexcept>

namespace Simulation::Test {

template<class Product>
Modifiers::Effect RegisteredEffect(auto& live, const Modifiers::Object& owner, GameEffects::ArgumentList arguments) {
    Modifiers::ModifierRegistry registry;
    const auto type = GameCore::Utilities::MakeHash(Product::GetTypeName());
    registry.rows.push_back({0, type, 1});
    Modifiers::RegisterEffects(registry, live.effects);
    if (registry.effects.size() != 1 || registry.effects.front()->type != type)
        throw std::runtime_error(Product::GetTypeName());
    live.definition->arguments = std::move(arguments);
    auto product = registry.effects.front()->create(live.definition, owner);
    live.definition->arguments.clear();
    auto invalid = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    if (!product || product->apply(invalid, 1) || product->remove(invalid, 1))
        throw std::runtime_error(Product::GetTypeName());
    return std::move(*product);
}

} // namespace Simulation::Test
