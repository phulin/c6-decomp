#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <set>
#include <vector>

namespace Simulation::UnitUpgrade {
using Initialization::Id;
using Initialization::Hash;

struct Ability {
    bool permanent = false, all_units = false, all_combat_units = false;
    std::set<Hash> tags{};
    bool inactive = false;
    Hash hash = UINT32_MAX;
};

struct Veteran {
    Id discount = 0;
    std::vector<Id> abilities{};
    [[nodiscard]] Id GetUpgradeDiscount() const;
    [[nodiscard]] std::vector<Id> GetAbilities() const;
    [[nodiscard]] bool HasAbility(Id index) const;
};

} // namespace Simulation::UnitUpgrade
