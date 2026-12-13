#pragma once

#include "c6/city_range_attack.hpp"
#include "c6/ranged_operations.hpp"

namespace c6::melee_operations {

using ranged_operations::Actor;
using ranged_operations::Hash;
using ranged_operations::Id;
using ranged_operations::Results;
using ranged_operations::Unit;
using ranged_operations::World;

[[nodiscard]] bool IsBetterReligiousDefenderThan(const Unit*, const Unit*, const Unit* attacker);
[[nodiscard]] bool IsEnemyDefensibleDistrict(const movement::Placement&, PlotCoord, Id player);
[[nodiscard]] Hash GetDefenderCount(const movement::Placement&, PlotCoord, Id player,
                                    bool religious, std::span<const Id> layers);

// Bind the same diplomacy state as the city ranged attack manager.
struct War {
    std::function<city_range_attack::Weariness(Id, Id)> weariness;
    Id era_warmonger_points = 0;

    void ApplyWarWeariness(const Results&, const movement::Placement&) const;
};

} // namespace c6::melee_operations
