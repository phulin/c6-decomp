#pragma once

#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameCore::Map::Improvement { struct Builder; }
namespace GameEffects { class RequirementSystem; }

namespace Simulation::Modifiers::Events {

// The registries and their instances borrow the same object pool and builder.
struct SocietyBindings {
    Objects& objects;
    GameCore::Map::Improvement::Builder& builder;
    Object Resolve(const Requirements::Object&) const;
    GameCore::Game::Signals& Signals() const;
    std::optional<CollectionFactory> Collection(Hash, std::string_view);
    bool Register(GameEffects::RequirementSystem&, Hash, std::string_view);
};

} // namespace Simulation::Modifiers::Events
