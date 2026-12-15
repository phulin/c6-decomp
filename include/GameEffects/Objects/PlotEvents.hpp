#pragma once

#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects {

struct CombatProposals;

class RequirementSystem;

} // namespace GameEffects

namespace GameCore::Game { struct Stats; }
namespace Simulation { struct PopulationEffects; }
namespace Simulation::Initialization { struct StartingGrants; }

namespace Simulation::Modifiers::Events {

// Borrow the same world, global stats and tag repository as combat. Bindings
// outlive the registered factories, collections, effects and requirements.
struct PlotEvents {
    Objects& objects;
    GameCore::Unit::Manager& units;
    const GameCore::Tag::Repository& tags;
    const GameCore::Game::Stats* standalone_stats = nullptr;
    const GameEffects::CombatProposals* proposals = nullptr;
    std::function<const PopulationEffects*(City&)> population{};
    std::span<const GameEffects::ArgumentFunction> functions{};

    const GameCore::Definition::UnitCollection* unit_definitions = nullptr;

    std::optional<CollectionFactory> Collection(Hash, std::string_view);
    std::optional<EffectFactory> Effect(Hash, std::string_view);
    bool Register(GameEffects::RequirementSystem&, Hash, std::string_view);

    Initialization::StartingGrants& Grants() const;
    const GameCore::Game::Stats* Stats() const;
    Object Resolve(const Requirements::Object&) const;
    GameEffects::ArgumentProcessor Arguments(const Requirements::Parameters&) const;
    Id UnitType(const GameEffects::ArgumentProcessor&) const;
    City* OwningCity(const GameEffects::IPlotInterface&) const;
    Id Scale(Id, Hash) const;
    bool Spawn(const Object& context, const Object& subject, Id type, bool unique,
               bool alternative, std::optional<Id> population_cost) const;
};

} // namespace Simulation::Modifiers::Events
