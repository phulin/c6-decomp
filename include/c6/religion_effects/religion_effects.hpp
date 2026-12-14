#pragma once

#include "c6/religious_units/religious_units.hpp"
#include "c6/requirements/requirements.hpp"

namespace c6::requirements { struct EmergencyQueries; }
namespace c6::unit_lifetime { struct Manager; }

namespace c6::religion_effects {

using religion::CityReligion;
using religion::GameReligion;
using religion::PlayerReligion;
using religion::Id;
using religion::Q8;
using religious_units::UnitReligion;
namespace ops = skip_turn;

struct AdjustUnitFaithOnDistrictPlunder {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

};

struct AdjustUnitFaithOnImprovementPlunder {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

};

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

struct AdjustCityReligionExtraPromotions {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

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

struct AdjustReligionAwardsEnvoyReligiousPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

};

struct GrantReligiousPressureVersusEmergencyMembers {
    requirements::Object owner{};
    Id amount = 0, range = 0;
    bool Initialize(requirements::Object context, Q8 amount_q8 = 0, Q8 range_q8 = 0);
    bool Apply(const CityReligion& subject, const GameReligion&, const requirements::EmergencyQueries&) const;
    bool Remove(const CityReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustReligionEnableAutoSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

};

[[nodiscard]] religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name);

struct AddPlayerBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AddReligiousBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AddReligiousBuilding {
    Id building = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AddReligiousUnit {
    Id unit = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AddReligiousBuildingMultiplier {
    Id yield = -1, percent = 0;
    bool founder_only = false;
    bool Initialize(Q8 multiplier_q8 = 0, Id index = -1, bool founder = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerFaithFromDispersal {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

struct AdjustReligionBuildingDiscount {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

struct GrantPlayerFaithFromHarvest {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerFaithFromRemoveFeature {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerReligiousPressureGreatPersonActivated {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

struct NaturalWonderRelic {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct TreatCapitalAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

struct TreatHolySiteAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

struct AdjustPlayerTradeRouteReligiousPressure {
    Id amount = 0;
    bool origin = false, destination = false;
    bool Initialize(Q8 amount_q8 = 0, bool from = false, bool to = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

};

// The combat manager already owns both counters used by the matching getters.
using ranged_operations::PlayerWalls;
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls&, Id delta);
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls&, Id delta, Id index);

struct AdjustUnitEnableWallAttackWholeGameSameReligion {
    bool Initialize();
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

};

struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass {
    Id index = -1;
    bool Initialize(Id promotion_class = -1);
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

};

} // namespace c6::religion_effects
