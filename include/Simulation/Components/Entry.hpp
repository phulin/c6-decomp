#pragma once

#include "Simulation/Component.hpp"

#include <string>
#include <string_view>

namespace Simulation::Components {

enum class Group { game, rule, player, player_ai, service };
using Resolve = std::function<Factory(Group, std::string_view)>;

// The three factory tables copy the identifier and callable, independently of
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

struct PlayerComponentEntry : Entry {
    using Entry::Entry;
    // Linux XP2 RVA 0x2b549a0
    PlayerComponentEntry(const PlayerComponentEntry&) = default;
    PlayerComponentEntry(PlayerComponentEntry&&) noexcept = default;
};

struct AIPlayerComponentEntry : Entry {
    using Entry::Entry;
    // Linux XP2 RVA 0x2b54e60
    AIPlayerComponentEntry(const AIPlayerComponentEntry&) = default;
    AIPlayerComponentEntry(AIPlayerComponentEntry&&) noexcept = default;
};

} // namespace Simulation::Components
