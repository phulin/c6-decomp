#pragma once

#include "c6/city_combat/city_range_attack.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"

namespace c6::city_combat {
using ranged_operations::Actor;
using ranged_operations::Hash;
using ranged_operations::Id;
using ranged_operations::Results;
using ranged_operations::Type;
using ranged_operations::Unit;
using ranged_operations::World;

struct ExperienceMember {
    const village::Experience& xp;
    const Unit& movement;
    bool barbarian, free_cities;
};

Id CalculateExperienceEarned(bool attacking, const ExperienceMember* attacker, const ExperienceMember* defender,
                             Type type, Hash versus, bool kill, bool free_district);

void AdjustRetreats(const city_range_attack::Manager&, city_range_attack::Results&);
void AdjustRetreats(const World&, Results&);

struct Side {
    Id owner = -1;
    bool major = false;
    const combat::MeleeUnit* unit = nullptr;
};
using WearinessLookup = std::function<city_range_attack::Weariness(Id, Id)>;
void ApplyWarWeariness(const WearinessLookup&, Id era_points, const movement::Placement&, PlotCoord,
                       Type type, Hash versus, bool special, Side attacker, Side defender,
                       const std::function<bool(Id)>& is_major);

} // namespace c6::city_combat
