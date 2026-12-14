#pragma once

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

namespace c6::combat { struct CombatProposals; }
namespace c6::modifiers { class RequirementSystem; }
namespace c6::stats { struct GameStats; }

namespace c6::modifiers::events {

// Borrow the same world, global stats and tag repository as combat. Bindings
// outlive the registered factories, collections, effects and requirements.
struct PlotEvents {
    Objects& objects;
    unit_lifetime::Manager& units;
    const TagRepository& tags;
    const stats::GameStats* standalone_stats = nullptr;
    const combat::CombatProposals* proposals = nullptr;
    std::function<const PopulationEffects*(City&)> population{};
    std::span<const ArgumentFunction> functions{};

    const GameCore::Definition::UnitCollection* unit_definitions = nullptr;

    std::optional<CollectionFactory> Collection(Hash, std::string_view);
    std::optional<EffectFactory> Effect(Hash, std::string_view);
    bool Register(RequirementSystem&, Hash, std::string_view);

    initialization::StartingGrants& Grants() const { return objects.world.grants; }
    const stats::GameStats* Stats() const;
    Object Resolve(const requirements::Object&) const;
    ArgumentProcessor Arguments(const requirements::Parameters&) const;
    Id UnitType(const ArgumentProcessor&) const;
    City* OwningCity(const PlotInterface&) const;
    Id Scale(Id, Hash) const;
    bool Spawn(const Object& context, const Object& subject, Id type, bool unique,
               bool alternative, std::optional<Id> population_cost) const;
};

} // namespace c6::modifiers::events
