#pragma once

#include "c6/identity.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <vector>

namespace c6 {
struct TurnUnit;

namespace heroes {
using Int = std::int32_t;

struct Definition {
    Int radius = 0, loyalty = 0; // Properties 0x11953d5c and 0x86fe4a9d.
};

struct Manager {
    const identity::Context& context;
    bool enabled = false, multiplayer = false;
    Int local = -1, fortify_max = 2;
    std::set<Int> human{};
    std::map<Int, Int> allowances{};
    std::map<Int, Definition> classes{};
    std::map<Int, std::vector<identity::CulturalIdentity*>> cities{};
    std::function<void(const identity::CulturalIdentity&, Int)> report{}; // 0x45b517d6
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Int player) const;
    [[nodiscard]] Int CalculateLoyaltyChangePerTurn(const identity::CulturalIdentity& city,
                                                    TurnUnit* unit) const;
};

struct Hero {
    TurnUnit* unit;
    const Manager& manager;
    [[nodiscard]] Int GetClass() const;
    [[nodiscard]] const Definition* GetClassDefinition() const;
    void DoEndTurn();
};

} // namespace heroes
} // namespace c6
