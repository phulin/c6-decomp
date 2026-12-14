#pragma once

#include "GameCore/Definition/collections.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

namespace c6::modifiers { class RequirementSystem; }

namespace c6::requirements {
struct ScenarioBindings;

// Bind the same object pool, movement dispatcher and XP2 definition collections
// for the lifetime of the registered factories and their leaves.
struct Scenario {
    modifiers::events::Objects& objects;
    modifiers::GameEventHandler& movement;
    const TagRepository& tags;
    const GameCore::Definition::LeaderCollection& leaders;
    const GameCore::Definition::DifficultyCollection& difficulties;
    const GameCore::Definition::BuildingCollection& buildings;
    const GameCore::Definition::GreatPersonIndividualCollection& individuals;
    const GameCore::Definition::GreatPersonClassCollection& classes;
    const GameCore::Definition::UnitAbilityCollection& abilities;
    std::span<const modifiers::ArgumentFunction> functions{};
    ScenarioBindings* victories = nullptr;

    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
    initialization::Initializer& Game() const { return objects.world.grants.game; }
    modifiers::Object Resolve(const Object&) const;
    modifiers::ArgumentProcessor Arguments(const Parameters&) const;
    template<class Interface>
    Interface* Query(const Object& ref) const {
        return dynamic_cast<Interface*>(Resolve(ref).get());
    }
};

} // namespace c6::requirements
