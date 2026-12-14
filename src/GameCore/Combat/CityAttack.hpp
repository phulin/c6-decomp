#pragma once

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace Simulation::CityCombat {
using RangedOperations::Actor;
using RangedOperations::Hash;
using RangedOperations::Id;
using RangedOperations::Type;
using RangedOperations::Unit;

struct ExperienceMember {
    const Village::Experience& xp;
    const Unit& movement;
    bool barbarian, free_cities;
};

Id CalculateExperienceEarned(bool attacking, const ExperienceMember* attacker, const ExperienceMember* defender,
                             Type type, Hash versus, bool kill, bool free_district);

void AdjustRetreats(const CityRangeAttack::Manager&, CityRangeAttack::Results&);
void AdjustRetreats(const GameCore::Combat::Manager&, GameCore::Combat::Results&);

struct Side {
    Id owner = -1;
    bool major = false;
    const Combat::MeleeUnit* unit = nullptr;
};
using WearinessLookup = std::function<CityRangeAttack::Weariness(Id, Id)>;
void ApplyWarWeariness(const WearinessLookup&, Id era_points, const GameCore::Rules::Players::Shared::Instance&, PlotCoord,
                       Type type, Hash versus, bool special, Side attacker, Side defender,
                       const std::function<bool(Id)>& is_major);

} // namespace Simulation::CityCombat
