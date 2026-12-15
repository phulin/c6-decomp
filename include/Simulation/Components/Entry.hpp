#pragma once

#include "Simulation/Component.hpp"

#include <string>
#include <string_view>

namespace Simulation::Components {

enum class Group { game, rule, service };
using Resolve = std::function<Factory(Group, std::string_view)>;

// The game factory table copies the identifier and callable, independently of
// the arrays that own the objects produced by those factories.
struct Entry {
    Hash hash;
    std::string name;
    Factory create;

    Entry(Hash hash, std::string name, Factory create);
    // Linux XP2 RVA 0x26950f0
    Entry(const Entry&) = default;
    Entry(Entry&&) noexcept = default;
};

} // namespace Simulation::Components
