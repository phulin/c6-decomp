#pragma once

#include "c6/religious_units.hpp"
#include "c6/requirements.hpp"

namespace c6::unit_lifetime { struct Manager; }

namespace c6::religion_effects {

using religion::CityReligion;
using religion::GameReligion;
using religion::PlayerReligion;
using religion::Id;
using religion::Q8;
using religious_units::UnitReligion;
namespace ops = skip_turn;

struct AdjustUnitEvictPercent {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustUnitForeignSpread {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustUnitNoForeignSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustUnitLandVictorySpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustUnitInitiationYield {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustUnitInitiationYieldPopulation {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;
};

struct AdjustBuildingSpreadCharges {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject, ops::Effects& reports) const;
    bool Remove(UnitReligion& subject, ops::Effects& reports) const;
};

// Bind the player's existing unit manager to its per-player charge counter.
struct PlayerUnits {
    Id extra_spread_charges = 0;
    void ChangeExtraSpreadCharges(Id delta);
};

struct AdjustUnitSpreadCharges {
    using Resolve = std::function<PlayerUnits*(const requirements::Object&)>;
    requirements::Object owner{};
    Id amount = 0;
    bool Initialize(requirements::Object context, Q8 amount_q8 = 0);
    void AttachModifier(Id modifier, const Resolve&) const;
    void DetachModifier(Id modifier, const Resolve&) const;
    bool Apply(UnitReligion&, ops::Effects&) const;
    bool Remove(initialization::StartingUnit&, ops::Effects&, unit_lifetime::Manager&) const;
};

struct AdjustCityReligionPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;
};

struct AdjustCityReligionIgnorePressure {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;
};

struct AdjustFaithPeacefulReligionFounders {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
};

struct AdjustGainsAllFollowerBeliefs {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
};

struct AdjustGainsFounderBeliefMajorityReligion {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
};

struct AdoptAllyFoundedReligions {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
};

struct AdjustReligiousSpreadDistance {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;
};

struct AdjustReligiousSpreadStrength {
    Id amount = 0, technology = -1, extra = 0;
    bool Initialize(Q8 amount_q8 = 0, Id tech_index = -1, Q8 extra_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
};

struct AdjustReligionAwardsEnvoy {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
};

struct AdjustReligionEnableAutoSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
};

} // namespace c6::religion_effects
