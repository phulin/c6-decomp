#pragma once

#include <cstdint>
#include <string_view>

namespace c6 {
struct TurnUnit;
namespace ranged_operations { struct Actor; }
namespace coastal_raid { struct Modifiers; }
namespace unit_pillage { struct Modifiers; }
namespace movement { struct Unit; }
namespace combat { struct MeleeUnit; }
}

namespace c6::combat {

// Borrow all parts of a single unit's combat modifiers for the full reset.
// The actor's maintenance record supplies the turn, health and movement views.
struct CombatModifiers {
    ranged_operations::Actor& actor;
    coastal_raid::Modifiers& raid;
    unit_pillage::Modifiers& pillage;
    void Reset();

};

void SetAdvancedPillaging(unit_pillage::Modifiers&, bool);
void SetCaptureCombatUnits(coastal_raid::Modifiers&, bool);
void SetBypassWalls(ranged_operations::Actor&, bool);
void SetEnableWallAttack(ranged_operations::Actor&, bool);
void SetCannotAttack(ranged_operations::Actor&, bool);
void SetIgnoreRangedVsDistrictPenalty(ranged_operations::Actor&, bool);
void SetForceRetreat(ranged_operations::Actor&, bool);
[[nodiscard]] bool CanForceRetreat(const ranged_operations::Actor&);
void ChangeAntiAirStrengthModifier(ranged_operations::Actor&, std::int32_t delta);
[[nodiscard]] std::int32_t GetAntiAirStrengthModifier(const ranged_operations::Actor&);
[[nodiscard]] std::int32_t GetRangedStrengthModifier(const TurnUnit&);
void ChangeWMDFalloutResistance(TurnUnit&, std::int32_t delta);
void ChangeWaterDamageResistance(TurnUnit&, std::int32_t delta);

} // namespace c6::combat

// Effect arguments are resolved by the caller. Numeric values are signed Q8.

namespace c6::movement {

struct AdjustUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitClearTerrainStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitFriendlyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitEnemyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitEnterForeignLands {
    bool enabled = false;
    bool Initialize(bool enter = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitEscortMobility {
    bool enabled = false;
    bool Initialize(bool escort_mobility = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitIgnoreCliffWalls {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitIgnoreRivers {
    std::int32_t enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitIgnoreShores {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

} // namespace c6::movement

namespace c6::combat {

struct AdjustUnitNumAttacks {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

};

struct AdjustUnitBarbarianCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitFriendlyTerritoryCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitHolyCitiesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitMilitaryPoliciesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitNeighborCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitPerLuxuryAttackModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitPlunderYields {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitStrengthReductionForDamageModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitWaterProtection {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t water_damage_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

};

struct AdjustAdjacentLevyCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustNumberAlliesCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitAgainstDistrictCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitAntiAirStrength {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitPerUnusedMovementCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitAdvancedPillaging {
    bool enabled = false;
    bool Initialize(bool use_advanced_pillaging = false);
    bool Apply(unit_pillage::Modifiers&) const;
    bool Remove(unit_pillage::Modifiers&) const;

};

struct AdjustUnitBypassWalls {
    bool enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitCannotAttack {
    bool enabled = false;
    bool Initialize(bool disable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitEnableWallAttack {
    std::int32_t enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitForceRetreat {
    bool enabled = false;
    bool Initialize(bool force_retreat = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitNoReductionForDamage {
    bool enabled = true;
    bool Initialize(bool no_reduction = true);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitIgnoreRangedVsDistrictPenalty {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

};

struct AdjustUnitWMDProtection {
    std::int32_t blast = 0, fallout = 0;
    bool Initialize(std::int32_t blast_q8 = 0, std::int32_t fallout_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

};

struct AdjustUnitDiploVizCombatModifier {
    std::int32_t amount = 0;
    bool delta = false;
    bool Initialize(std::int32_t amount_q8 = 0, bool delta_with_opponent = false);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

};

struct AdjustUnitCombatStrength {
    enum class Type : std::int32_t { none, melee, ranged, bombard, anti_air };
    std::int32_t amount = 0;
    Type type = Type::none;
    bool Initialize(std::int32_t amount_q8 = 0, std::string_view kind = {});
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

private:
    void change(ranged_operations::Actor&, std::int32_t delta) const;

};

} // namespace c6::combat
