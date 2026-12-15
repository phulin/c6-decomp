#pragma once

#include "CityProductionFixture.hpp"
#include "GameEffects/IModifierEffect.hpp"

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
        throw std::runtime_error("Scalar effect creation or invalid subject dispatch");
    return product;
}

template<class Effect>
void CheckBoolean(auto& f, const GameEffects::ModifierObjectReference& subject, const char* key,
                  bool fallback, auto read, bool* dirty = nullptr) {
    for (const char* value : {static_cast<const char*>(nullptr), "false", "true"}) {
        auto effect = CreateAmount<Effect>(f, value, key);
        const bool expected = value ? *value == 't' : fallback;
        if (dirty) *dirty = false;
        if (!effect->SupportsRemove() || !effect->Apply(subject, 0) || read() != expected || (dirty && !*dirty))
            throw std::runtime_error(Effect::GetTypeName());
        if (dirty) *dirty = false;
        if (!effect->Remove(subject, 0) || read() == expected || (dirty && !*dirty))
            throw std::runtime_error(Effect::GetTypeName());
        std::weak_ptr<GameEffects::IModifierEffect> observer = effect;
        effect.reset();
        if (!observer.expired()) throw std::runtime_error("Scalar effect retained after last release");
    }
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
