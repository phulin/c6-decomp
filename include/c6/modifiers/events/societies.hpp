#pragma once

#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::builder { struct World; }
namespace c6::modifiers { class RequirementSystem; }

namespace c6::modifiers::events {

// The registries and their instances borrow the same object pool and builder.
struct SocietyBindings {
    Objects& objects;
    builder::World& builder;
    Object Resolve(const requirements::Object&) const;
    initialization::GameSignals& Signals() const;
    std::optional<CollectionFactory> Collection(Hash, std::string_view);
    bool Register(RequirementSystem&, Hash, std::string_view);
};

} // namespace c6::modifiers::events
