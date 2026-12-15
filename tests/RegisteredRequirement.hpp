#pragma once

#include "RequirementFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace Simulation::Test {

inline std::string& Argument(GameEffects::SimpleRequirementDefinition& definition, std::string_view name) {
    for (auto& argument : definition.arguments)
        if (argument.name == name) return argument.value;
    throw std::runtime_error("missing argument " + std::string(name));
}

template<class T, class Fixture>
void CheckRegistration(Fixture& f, std::string_view name) {
    auto& system = f.effects.GetRequirementSystem();
    const auto type = GameCore::Utilities::MakeHash(std::string(name).c_str());
    if (name != T::GetTypeName() || !f.data.Register(system, type, name))
        throw std::runtime_error("unregistered " + std::string(name));
    if constexpr (std::is_default_constructible_v<T>) {
        CheckFreshRequirement(T{});
        auto* factory = system.library.GetRequirementFactoryByType(type);
        if (!factory || name != factory->GetTypeName())
            throw std::runtime_error("missing native factory " + std::string(name));
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(*f.definition);
        def->id = name;
        def->type = type;
        system.AddRequirementDefinition(def);
        const auto params = f.native();
        auto owner = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(params.Context);
        auto target = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(params.Subject);
        const auto leaf = system.GetRequirement(owner, target, def->id);
        if (!std::dynamic_pointer_cast<T>(leaf) || leaf->GetDefinition() != def ||
            leaf->GetContext() != owner || leaf->GetSubject() != target ||
            system.GetRequirement(owner, target, def->id) != leaf)
            throw std::runtime_error("invalid cached product " + def->id);
    } else {
        auto leaf = system.leaf_types.at(type).create();
        if (!std::dynamic_pointer_cast<T>(leaf) || !leaf->Initialize(f.params))
            throw std::runtime_error("invalid bound product " + std::string(name));
    }
}

} // namespace Simulation::Test
