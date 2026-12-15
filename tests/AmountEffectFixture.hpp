#pragma once

#include "CityProductionFixture.hpp"

#include <algorithm>

namespace Simulation::Test {

inline bool& ComponentDirty(CityProductionFixture& f, std::string_view name) {
    auto& fields = f.city.archive.variables;
    auto it = std::ranges::find(fields, name, &FAutoArchive::Variable::name);
    if (it == fields.end()) throw std::runtime_error("missing city archive variable");
    return it->dirty;
}

template<class Effect>
GameEffects::ModifierEffectReference CreateAmount(auto& f, const char* amount, const char* key = "Amount") {
    f.definition->arguments.clear();
    if (amount) f.definition->arguments = {{key, amount}};
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto product = factory.Create(f.params);
    if (!product || product->Apply(f.owner, 0) || product->Remove(f.owner, 0))
        throw std::runtime_error("Numeric effect creation or invalid subject dispatch");
    return product;
}

inline bool ApplyAmount(CityProductionFixture& f, const GameEffects::ModifierEffectReference& product,
                        std::string_view component) {
    auto& dirty = ComponentDirty(f, component);
    dirty = false;
    return product->Apply(f.subject, 0) && dirty;
}

inline bool RemoveAmount(CityProductionFixture& f, const GameEffects::ModifierEffectReference& product,
                         std::string_view component) {
    auto& dirty = ComponentDirty(f, component);
    dirty = false;
    return product->Remove(f.subject, 0) && dirty;
}

} // namespace Simulation::Test
