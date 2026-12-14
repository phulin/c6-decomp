#pragma once

#include "GameCore/Definition/Collections.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {
struct ScenarioBindings;

// Bind the same object pool, movement dispatcher and XP2 definition collections
// for the lifetime of the registered factories and their leaves.
struct Scenario {
    Modifiers::Events::Objects& objects;
    Modifiers::GameEventHandler& movement;
    const GameCore::Tag::Repository& tags;
    const GameCore::Definition::LeaderCollection& leaders;
    const GameCore::Definition::DifficultyCollection& difficulties;
    const GameCore::Definition::BuildingCollection& buildings;
    const GameCore::Definition::GreatPersonIndividualCollection& individuals;
    const GameCore::Definition::GreatPersonClassCollection& classes;
    const GameCore::Definition::UnitAbilityCollection& abilities;
    std::span<const GameEffects::ArgumentFunction> functions{};
    ScenarioBindings* victories = nullptr;

    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
    Initialization::Initializer& Game() const { return objects.world.grants.game; }
    Modifiers::Object Resolve(const Object&) const;
    GameEffects::ArgumentProcessor Arguments(const Parameters&) const;
    template<class Interface>
    Interface* Query(const Object& ref) const {
        return dynamic_cast<Interface*>(Resolve(ref).get());
    }
};

} // namespace Simulation::Requirements
