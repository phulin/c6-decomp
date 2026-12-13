#include "c6/unit_modifiers.hpp"

#include "c6/coastal_raid.hpp"
#include "c6/ranged_operations.hpp"

#include <algorithm>

namespace c6 {
namespace {
using Int = std::int32_t;

Int add(Int left, Int right) {
    return Int(std::uint32_t(left) + std::uint32_t(right));
}

Int negate(Int value) {
    return Int(0u - std::uint32_t(value));
}
} // namespace

namespace movement {

// Linux XP2 RVA 0x2c2c050
void Unit::ResetMovementModifiers() {
    modifiers.extra_moves = 0;
    modifiers.clear_terrain_bonus = 0;
    modifiers.friendly_bonus = 0;
    modifiers.enemy_bonus = 0;
    modifiers.jump_range = 0;
    enter_foreign = false;
    ignore_rivers = false;
    ignore_cliffs = false;
    ignore_shores = false;
    escort_mobility = false;
    modifiers.can_paradrop = false;
}

// Linux XP2 RVA 0x2422cc0
void MovementModifiers::ChangeExtraMoves(Int delta) { extra_moves = add(extra_moves, delta); }

// Linux XP2 RVA 0x2c2c390
Int MovementModifiers::GetExtraMoves() const { return extra_moves; }

// Linux XP2 RVA 0x2422640
void MovementModifiers::ChangeClearTerrainStartMovement(Int delta) {
    clear_terrain_bonus = std::max(0, add(clear_terrain_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3a0
Int MovementModifiers::GetClearTerrainStartMovement() const { return clear_terrain_bonus; }

// Linux XP2 RVA 0x2422960
void MovementModifiers::ChangeFriendlyTerritoryStartMovement(Int delta) {
    friendly_bonus = std::max(0, add(friendly_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3b0
Int MovementModifiers::GetFriendlyTerritoryStartMovement() const { return friendly_bonus; }

// Linux XP2 RVA 0x242ced0
void MovementModifiers::ChangeEnemyTerritoryStartMovement(Int delta) {
    enemy_bonus = std::max(0, add(enemy_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3c0
Int MovementModifiers::GetEnemyTerritoryStartMovement() const { return enemy_bonus; }

// Linux XP2 RVA 0x24227d0
void Unit::SetEnterForeignLands(bool value) { enter_foreign = value; }

// Linux XP2 RVA 0x2ad8180
bool Unit::IsEnterForeignLands() const { return enter_foreign; }

// Linux XP2 RVA 0x2422820
void Unit::SetEscortMobility(bool value) { escort_mobility = value; }

// Linux XP2 RVA 0x2422ab0
void Unit::SetIgnoreRivers(bool value) { ignore_rivers = value; }

// Linux XP2 RVA 0x293ea20
bool Unit::CanIgnoreRivers() const { return ignore_rivers; }

// Linux XP2 RVA 0x2422a60
void Unit::SetIgnoreCliffs(bool value) { ignore_cliffs = value; }

// Linux XP2 RVA 0x293ea10
bool Unit::CanIgnoreCliffs() const { return ignore_cliffs; }

// Linux XP2 RVA 0x2422ad0
void Unit::SetIgnoreShores(bool value) { ignore_shores = value; }

// Linux XP2 RVA 0x293ea00
bool Unit::CanIgnoreShores() const { return ignore_shores; }

// Linux XP2 RVA 0x2422d60
void Unit::ChangeBonusAttacks(Int delta) { bonus_attacks = add(bonus_attacks, delta); }

// Linux XP2 RVA 0x2c2c490
Int Unit::GetBonusAttacks() const { return bonus_attacks; }

} // namespace movement

namespace ranged_operations {
namespace {

void remove_class(std::map<Hash, std::uint8_t>& counts, Hash type, const PromotionClasses& classes) {
    const auto* key = classes.Find(type);
    if (!key || counts.empty()) return;
    const auto it = counts.find(*key);
    if (it != counts.end() && --it->second == 0) counts.erase(it);
}

} // namespace

// Linux XP2 RVA 0x2c240f0
void Actor::AddBypassWallsPromotionClass(Hash type, const PromotionClasses& classes) {
    if (const auto* key = classes.Find(type)) ++bypass_classes[*key];
}

// Linux XP2 RVA 0x2c24160
void Actor::AddEnableWallAttackPromotionClass(Hash type, const PromotionClasses& classes) {
    if (const auto* key = classes.Find(type)) ++wall_attack_classes[*key];
}

// Linux XP2 RVA 0x2c29600
void Actor::RemoveBypassWallsPromotionClass(Hash type, const PromotionClasses& classes) {
    remove_class(bypass_classes, type, classes);
}

// Linux XP2 RVA 0x2c296d0
bool Actor::HasAnyBypassWallsPromotionClass() const {
    return !bypass_classes.empty();
}

// Linux XP2 RVA 0x2c296f0
void Actor::RemoveEnableWallAttackPromotionClass(Hash type, const PromotionClasses& classes) {
    remove_class(wall_attack_classes, type, classes);
}

// Linux XP2 RVA 0x2c297c0
bool Actor::HasAnyEnableWallAttackPromotionClass() const {
    return !wall_attack_classes.empty();
}

// Linux XP2 RVA 0x2c29160
void Actor::ChangeBonusPointsPerKillStrength(Id type, Id delta) {
    if (type >= 0 && type < std::ssize(points_per_strength))
        points_per_strength[type] = add(points_per_strength[type], delta);
}

// Linux XP2 RVA 0x2c290d0
void Actor::ChangeBonusPointsPerKill(Id type, Id delta) {
    if (type >= 0 && type < std::ssize(points_per_kill)) {
        points_per_kill[type] = add(points_per_kill[type], delta);
    }
}

} // namespace ranged_operations

namespace combat {

// Linux XP2 RVA 0x2c2c000
void CombatModifiers::Reset() {
    auto& turn = actor.maintenance.unit;
    auto& unit = turn.health;
    auto& move = turn.movement;
    unit.attack_per_luxury = 0;
    unit.plunder_percent = 0;
    raid.bonus = 0;
    actor.post_combat_heal = 0;
    unit.versus_barbarian = 0;
    unit.friendly_territory = 0;
    unit.flanking_percent = 0;
    unit.support_percent = 0;
    actor.bypass_walls = false;
    actor.enable_wall_attack = false;
    actor.cannot_attack = false;
    pillage.advanced = false;
    move.bypass_combat = false;
    raid.conduct = false;
    unit.no_reduction_for_damage = false;
    raid.capture_combat = false;
    unit.captured_combat_unit_type = -1;
    move.bonus_attacks = 0;
    actor.force_retreat = false;
    actor.ignore_district_penalty = false;
    move.fight_while_embarked = unit.can_fight_embarked = false;
    unit.combat_modifier = 0;
    turn.ranged_modifier = 0;
    unit.bombard_modifier = 0;
    actor.anti_air_modifier = 0;
    unit.per_holy_city = 0;
    unit.per_military_policy = 0;
    unit.per_neighbor = 0;
    move.modifiers.direct_loyalty_damage = 0;
    unit.attack_district = 0;
    unit.blast_resistance = 0;
    turn.fallout_resistance = 0;
    turn.water_resistance = 0;
    unit.per_ally = 0;
    unit.fuel_reduction = 0;
    unit.per_unused_move = 0;
    raid.advanced = 0;
    unit.reduction_percent = 0;
    unit.higher_visibility = 0;
    unit.each_visibility = 0;
    unit.per_adjacent_levy = 0;
}

// Linux XP2 RVA 0x24224e0
void SetAdvancedPillaging(unit_pillage::Modifiers& pillage, bool value) { pillage.advanced = value; }

// Linux XP2 RVA 0x2422660
void SetCaptureCombatUnits(coastal_raid::Modifiers& raid, bool value) { raid.capture_combat = value; }

// Linux XP2 RVA 0x2422670
void MeleeUnit::SetCapturedCombatUnitType(Int type) { captured_combat_unit_type = type; }

// Linux XP2 RVA 0x24225f0
void SetBypassWalls(ranged_operations::Actor& actor, bool value) { actor.bypass_walls = value; }

// Linux XP2 RVA 0x2422740
void SetEnableWallAttack(ranged_operations::Actor& actor, bool value) { actor.enable_wall_attack = value; }

// Linux XP2 RVA 0x2422610
void SetCannotAttack(ranged_operations::Actor& actor, bool value) { actor.cannot_attack = value; }

// Linux XP2 RVA 0x242cf10
void SetIgnoreRangedVsDistrictPenalty(ranged_operations::Actor& actor, bool value) {
    actor.ignore_district_penalty = value;
}

// Linux XP2 RVA 0x2422900
void SetForceRetreat(ranged_operations::Actor& actor, bool value) { actor.force_retreat = value; }

// Linux XP2 RVA 0x28e0810
bool CanForceRetreat(const ranged_operations::Actor& actor) { return actor.force_retreat; }

// Linux XP2 RVA 0x2c2c4d0
Int MeleeUnit::GetCombatStrengthModifier() const { return combat_modifier; }

// Linux XP2 RVA 0x2c2c4e0
Int GetRangedStrengthModifier(const TurnUnit& turn) { return turn.ranged_modifier; }

// Linux XP2 RVA 0x24226b0
void MeleeUnit::ChangeBombardStrengthModifier(Int delta) {
    bombard_modifier = add(bombard_modifier, delta);
}

// Linux XP2 RVA 0x2c2c4f0
Int MeleeUnit::GetBombardStrengthModifier() const { return bombard_modifier; }

// Linux XP2 RVA 0x24226c0
void ChangeAntiAirStrengthModifier(ranged_operations::Actor& actor, Int delta) {
    actor.anti_air_modifier = add(actor.anti_air_modifier, delta);
}

// Linux XP2 RVA 0x2c2c520
Int GetAntiAirStrengthModifier(const ranged_operations::Actor& actor) { return actor.anti_air_modifier; }

// Linux XP2 RVA 0x2422d40
void MeleeUnit::SetNoReductionForDamage(bool value) { no_reduction_for_damage = value; }

// Linux XP2 RVA 0x28e07b0
bool MeleeUnit::IsNoReductionForDamage() const { return no_reduction_for_damage; }

// Linux XP2 RVA 0x2423120
void MeleeUnit::ChangeStrengthReductionForDamageModifier(Int delta) {
    reduction_percent = std::clamp(add(reduction_percent, delta), 0, 100);
}

// Linux XP2 RVA 0x28e07a0
Int MeleeUnit::GetStrengthReductionForDamageModifier() const { return reduction_percent; }

// Linux XP2 RVA 0x2428f30
void MeleeUnit::ChangeHigherDiploVizCombatModifier(Int delta) {
    higher_visibility = std::clamp(add(higher_visibility, delta), 0, 100);
}

// Linux XP2 RVA 0x2be23e0
Int MeleeUnit::GetHigherDiploVizCombatModifier() const { return higher_visibility; }

// Linux XP2 RVA 0x2428f50
void MeleeUnit::ChangeEachDiploVizCombatModifier(Int delta) {
    each_visibility = std::clamp(add(each_visibility, delta), 0, 100);
}

// Linux XP2 RVA 0x2be23d0
Int MeleeUnit::GetEachDiploVizCombatModifier() const { return each_visibility; }

// Linux XP2 RVA 0x2422530
void MeleeUnit::ChangeVersusBarbarian(Int delta) { versus_barbarian = add(versus_barbarian, delta); }

// Linux XP2 RVA 0x2be22c0
Int MeleeUnit::GetVersusBarbarian() const { return versus_barbarian; }

// Linux XP2 RVA 0x2422940
void MeleeUnit::ChangeFriendlyTerritoryCombatMod(Int delta) {
    friendly_territory = add(friendly_territory, delta);
}

// Linux XP2 RVA 0x2be22d0
Int MeleeUnit::GetFriendlyTerritoryCombatMod() const { return friendly_territory; }

// Linux XP2 RVA 0x2be2350
Int MeleeUnit::GetFlankingBonusModifier() const { return flanking_percent; }

// Linux XP2 RVA 0x2be2370
Int MeleeUnit::GetSupportBonusModifier() const { return support_percent; }

// Linux XP2 RVA 0x2422d90
void MeleeUnit::ChangePerLuxuryAttackModifier(Int delta) {
    attack_per_luxury = add(attack_per_luxury, delta);
}

// Linux XP2 RVA 0x2907720
Int MeleeUnit::GetPerLuxuryAttackModifier() const { return attack_per_luxury; }

// Linux XP2 RVA 0x2422db0
void MeleeUnit::ChangePlunderYieldModifier(Int delta) { plunder_percent = add(plunder_percent, delta); }

// Linux XP2 RVA 0x2c0d5e0
Int MeleeUnit::GetPlunderYieldModifier() const { return plunder_percent; }

// Linux XP2 RVA 0x242ae20
void MeleeUnit::ChangeAdjacentLevyCombatModifier(Int delta) {
    per_adjacent_levy = add(per_adjacent_levy, delta);
}

// Linux XP2 RVA 0x2be2400
Int MeleeUnit::GetAdjacentLevyCombatModifier() const { return per_adjacent_levy; }

// Linux XP2 RVA 0x242bfe0
void MeleeUnit::ChangeNumberAlliesCombatModifier(Int delta) { per_ally = add(per_ally, delta); }

// Linux XP2 RVA 0x2be2410
Int MeleeUnit::GetNumberAlliesCombatModifier() const { return per_ally; }

// Linux XP2 RVA 0x242cf90
void MeleeUnit::ChangePerUnusedMovementCombatModifier(Int delta) {
    per_unused_move = add(per_unused_move, delta);
}

// Linux XP2 RVA 0x2be2420
Int MeleeUnit::GetPerUnusedMovementCombatModifier() const { return per_unused_move; }

// Linux XP2 RVA 0x242cdf0
void MeleeUnit::ChangeCombatBonusAgainstDistrict(Int delta) { attack_district = add(attack_district, delta); }

// Linux XP2 RVA 0x2be2440
Int MeleeUnit::GetCombatBonusAgainstDistrict() const { return attack_district; }

// Linux XP2 RVA 0x24231b0
void MeleeUnit::ChangeWMDBlastResistance(Int delta) { blast_resistance = add(blast_resistance, delta); }

// Linux XP2 RVA 0x28e0ed0
Int MeleeUnit::GetWMDBlastResistance() const { return blast_resistance; }

// Linux XP2 RVA 0x24231c0
void ChangeWMDFalloutResistance(TurnUnit& turn, Int delta) {
    turn.fallout_resistance = add(turn.fallout_resistance, delta);
}

// Linux XP2 RVA 0x24231e0
void ChangeWaterDamageResistance(TurnUnit& turn, Int delta) {
    turn.water_resistance = add(turn.water_resistance, delta);
}

// Linux XP2 RVA 0x2422a40
void MeleeUnit::ChangeNumberHolyCitiesCombatModifier(Int delta) {
    per_holy_city = add(per_holy_city, delta);
}

// Linux XP2 RVA 0x217a2a0
Int MeleeUnit::GetNumberHolyCitiesCombatModifier() const { return per_holy_city; }

// Linux XP2 RVA 0x2422c70
void MeleeUnit::ChangeNumberMilitaryPoliciesCombatModifier(Int delta) {
    per_military_policy = add(per_military_policy, delta);
}

// Linux XP2 RVA 0x26acd40
Int MeleeUnit::GetNumberMilitaryPoliciesCombatModifier() const { return per_military_policy; }

// Linux XP2 RVA 0x2422d00
void MeleeUnit::ChangeNumberNeighborCombatModifier(Int delta) { per_neighbor = add(per_neighbor, delta); }

// Linux XP2 RVA 0x26acd30
Int MeleeUnit::GetNumberNeighborCombatModifier() const { return per_neighbor; }

} // namespace combat
} // namespace c6

// Movement effects

namespace c6::movement {

// Linux XP2 RVA 0x23599b0
bool AdjustUnitMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359a30
bool AdjustUnitMovement::Apply(Unit& unit) const {
    unit.modifiers.ChangeExtraMoves(amount);
    return true;
}

// Linux XP2 RVA 0x2359a50
bool AdjustUnitMovement::Remove(Unit& unit) const {
    unit.modifiers.ChangeExtraMoves(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355c00
bool AdjustUnitClearTerrainStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355c80
bool AdjustUnitClearTerrainStartMovement::Apply(Unit& unit) const {
    unit.modifiers.ChangeClearTerrainStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x2355ca0
bool AdjustUnitClearTerrainStartMovement::Remove(Unit& unit) const {
    unit.modifiers.ChangeClearTerrainStartMovement(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357af0
bool AdjustUnitFriendlyTerritoryStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357b70
bool AdjustUnitFriendlyTerritoryStartMovement::Apply(Unit& unit) const {
    unit.modifiers.ChangeFriendlyTerritoryStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x2357b90
bool AdjustUnitFriendlyTerritoryStartMovement::Remove(Unit& unit) const {
    unit.modifiers.ChangeFriendlyTerritoryStartMovement(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d7d90
bool AdjustUnitEnemyTerritoryStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7e10
bool AdjustUnitEnemyTerritoryStartMovement::Apply(Unit& unit) const {
    unit.modifiers.ChangeEnemyTerritoryStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x23d7e30
bool AdjustUnitEnemyTerritoryStartMovement::Remove(Unit& unit) const {
    unit.modifiers.ChangeEnemyTerritoryStartMovement(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357060
bool AdjustUnitEnterForeignLands::Initialize(bool enter) {
    enabled = enter;
    return true;
}

// Linux XP2 RVA 0x23570c0
bool AdjustUnitEnterForeignLands::Apply(Unit& unit) const {
    unit.SetEnterForeignLands(enabled);
    return true;
}

// Linux XP2 RVA 0x23570e0
bool AdjustUnitEnterForeignLands::Remove(Unit& unit) const {
    unit.SetEnterForeignLands(!enabled);
    return true;
}

// Linux XP2 RVA 0x2357240
bool AdjustUnitEscortMobility::Initialize(bool escort_mobility) {
    enabled = escort_mobility;
    return true;
}

// Linux XP2 RVA 0x23572a0
bool AdjustUnitEscortMobility::Apply(Unit& unit) const {
    unit.SetEscortMobility(enabled);
    return true;
}

// Linux XP2 RVA 0x23572c0
bool AdjustUnitEscortMobility::Remove(Unit& unit) const {
    unit.SetEscortMobility(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358870
bool AdjustUnitIgnoreCliffWalls::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23588d0
bool AdjustUnitIgnoreCliffWalls::Apply(Unit& unit) const {
    unit.SetIgnoreCliffs(enabled);
    return true;
}

// Linux XP2 RVA 0x23588f0
bool AdjustUnitIgnoreCliffWalls::Remove(Unit& unit) const {
    unit.SetIgnoreCliffs(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358a60
bool AdjustUnitIgnoreRivers::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x2358ad0
bool AdjustUnitIgnoreRivers::Apply(Unit& unit) const {
    unit.SetIgnoreRivers(enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2358b00
bool AdjustUnitIgnoreRivers::Remove(Unit& unit) const {
    unit.SetIgnoreRivers(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x2358bb0
bool AdjustUnitIgnoreShores::Apply(Unit& unit) const {
    unit.SetIgnoreShores(enabled);
    return true;
}

// Linux XP2 RVA 0x2358bd0
bool AdjustUnitIgnoreShores::Remove(Unit& unit) const {
    unit.SetIgnoreShores(!enabled);
    return true;
}

} // namespace c6::movement

namespace c6::combat {

// Linux XP2 RVA 0x2359e00
bool AdjustUnitNumAttacks::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359e80
bool AdjustUnitNumAttacks::Apply(movement::Unit& unit) const {
    unit.ChangeBonusAttacks(amount);
    return true;
}

// Linux XP2 RVA 0x2359ea0
bool AdjustUnitNumAttacks::Remove(movement::Unit& unit) const {
    unit.ChangeBonusAttacks(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23555d0
bool AdjustUnitBarbarianCombat::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355650
bool AdjustUnitBarbarianCombat::Apply(MeleeUnit& unit) const {
    unit.ChangeVersusBarbarian(amount);
    return true;
}

// Linux XP2 RVA 0x2355670
bool AdjustUnitBarbarianCombat::Remove(MeleeUnit& unit) const {
    unit.ChangeVersusBarbarian(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357a10
bool AdjustUnitFriendlyTerritoryCombat::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357a90
bool AdjustUnitFriendlyTerritoryCombat::Apply(MeleeUnit& unit) const {
    unit.ChangeFriendlyTerritoryCombatMod(amount);
    return true;
}

// Linux XP2 RVA 0x2357ab0
bool AdjustUnitFriendlyTerritoryCombat::Remove(MeleeUnit& unit) const {
    unit.ChangeFriendlyTerritoryCombatMod(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2358790
bool AdjustUnitHolyCitiesCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2358810
bool AdjustUnitHolyCitiesCombatModifier::Apply(MeleeUnit& unit) const {
    unit.ChangeNumberHolyCitiesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2358830
bool AdjustUnitHolyCitiesCombatModifier::Remove(MeleeUnit& unit) const {
    unit.ChangeNumberHolyCitiesCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359810
bool AdjustUnitMilitaryPoliciesCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359890
bool AdjustUnitMilitaryPoliciesCombatModifier::Apply(MeleeUnit& unit) const {
    unit.ChangeNumberMilitaryPoliciesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23598b0
bool AdjustUnitMilitaryPoliciesCombatModifier::Remove(MeleeUnit& unit) const {
    unit.ChangeNumberMilitaryPoliciesCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359b70
bool AdjustUnitNeighborCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359bf0
bool AdjustUnitNeighborCombatModifier::Apply(MeleeUnit& unit) const {
    unit.ChangeNumberNeighborCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2359c10
bool AdjustUnitNeighborCombatModifier::Remove(MeleeUnit& unit) const {
    unit.ChangeNumberNeighborCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359f90
bool AdjustUnitPerLuxuryAttackModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235a010
bool AdjustUnitPerLuxuryAttackModifier::Apply(MeleeUnit& unit) const {
    unit.ChangePerLuxuryAttackModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235a030
bool AdjustUnitPerLuxuryAttackModifier::Remove(MeleeUnit& unit) const {
    unit.ChangePerLuxuryAttackModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x235a070
bool AdjustUnitPlunderYields::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235a0f0
bool AdjustUnitPlunderYields::Apply(MeleeUnit& unit) const {
    unit.ChangePlunderYieldModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235a110
bool AdjustUnitPlunderYields::Remove(MeleeUnit& unit) const {
    unit.ChangePlunderYieldModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x235b790
bool AdjustUnitStrengthReductionForDamageModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b810
bool AdjustUnitStrengthReductionForDamageModifier::Apply(MeleeUnit& unit) const {
    unit.ChangeStrengthReductionForDamageModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235b830
bool AdjustUnitStrengthReductionForDamageModifier::Remove(MeleeUnit& unit) const {
    unit.ChangeStrengthReductionForDamageModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x235c1a0
bool AdjustUnitWaterProtection::Initialize(std::int32_t water_damage_q8) {
    amount = water_damage_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c220
bool AdjustUnitWaterProtection::Apply(TurnUnit& unit) const {
    ChangeWaterDamageResistance(unit, amount);
    return true;
}

// Linux XP2 RVA 0x235c240
bool AdjustUnitWaterProtection::Remove(TurnUnit& unit) const {
    ChangeWaterDamageResistance(unit, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd070
bool AdjustAdjacentLevyCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd0f0
bool AdjustAdjacentLevyCombatBonus::Apply(MeleeUnit& unit) const {
    unit.ChangeAdjacentLevyCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cd110
bool AdjustAdjacentLevyCombatBonus::Remove(MeleeUnit& unit) const {
    unit.ChangeAdjacentLevyCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d2380
bool AdjustNumberAlliesCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2400
bool AdjustNumberAlliesCombatBonus::Apply(MeleeUnit& unit) const {
    unit.ChangeNumberAlliesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2420
bool AdjustNumberAlliesCombatBonus::Remove(MeleeUnit& unit) const {
    unit.ChangeNumberAlliesCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d76f0
bool AdjustUnitAgainstDistrictCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7770
bool AdjustUnitAgainstDistrictCombatBonus::Apply(MeleeUnit& unit) const {
    unit.ChangeCombatBonusAgainstDistrict(amount);
    return true;
}

// Linux XP2 RVA 0x23d7790
bool AdjustUnitAgainstDistrictCombatBonus::Remove(MeleeUnit& unit) const {
    unit.ChangeCombatBonusAgainstDistrict(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d77d0
bool AdjustUnitAntiAirStrength::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7850
bool AdjustUnitAntiAirStrength::Apply(ranged_operations::Actor& unit) const {
    ChangeAntiAirStrengthModifier(unit, amount);
    return true;
}

// Linux XP2 RVA 0x23d7870
bool AdjustUnitAntiAirStrength::Remove(ranged_operations::Actor& unit) const {
    ChangeAntiAirStrengthModifier(unit, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8320
bool AdjustUnitPerUnusedMovementCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d83a0
bool AdjustUnitPerUnusedMovementCombatBonus::Apply(MeleeUnit& unit) const {
    unit.ChangePerUnusedMovementCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d83c0
bool AdjustUnitPerUnusedMovementCombatBonus::Remove(MeleeUnit& unit) const {
    unit.ChangePerUnusedMovementCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355280
bool AdjustUnitAdvancedPillaging::Initialize(bool use_advanced_pillaging) {
    enabled = use_advanced_pillaging;
    return true;
}

// Linux XP2 RVA 0x23552e0
bool AdjustUnitAdvancedPillaging::Apply(unit_pillage::Modifiers& unit) const {
    SetAdvancedPillaging(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355300
bool AdjustUnitAdvancedPillaging::Remove(unit_pillage::Modifiers& unit) const {
    SetAdvancedPillaging(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2355a60
bool AdjustUnitBypassWalls::Initialize(bool enable) {
    enabled = enable;
    return true;
}

// Linux XP2 RVA 0x2355ac0
bool AdjustUnitBypassWalls::Apply(ranged_operations::Actor& unit) const {
    SetBypassWalls(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355ae0
bool AdjustUnitBypassWalls::Remove(ranged_operations::Actor& unit) const {
    SetBypassWalls(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(bool disable) {
    enabled = disable;
    return true;
}

// Linux XP2 RVA 0x2355b90
bool AdjustUnitCannotAttack::Apply(ranged_operations::Actor& unit) const {
    SetCannotAttack(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355bb0
bool AdjustUnitCannotAttack::Remove(ranged_operations::Actor& unit) const {
    SetCannotAttack(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2356e20
bool AdjustUnitEnableWallAttack::Initialize(bool enable) {
    enabled = enable;
    return true;
}

// Linux XP2 RVA 0x2356e90
bool AdjustUnitEnableWallAttack::Apply(ranged_operations::Actor& unit) const {
    SetEnableWallAttack(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2356ec0
bool AdjustUnitEnableWallAttack::Remove(ranged_operations::Actor& unit) const {
    SetEnableWallAttack(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2357860
bool AdjustUnitForceRetreat::Initialize(bool force_retreat) {
    enabled = force_retreat;
    return true;
}

// Linux XP2 RVA 0x23578c0
bool AdjustUnitForceRetreat::Apply(ranged_operations::Actor& unit) const {
    SetForceRetreat(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x23578e0
bool AdjustUnitForceRetreat::Remove(ranged_operations::Actor& unit) const {
    SetForceRetreat(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2359d20
bool AdjustUnitNoReductionForDamage::Initialize(bool no_reduction) {
    enabled = no_reduction;
    return true;
}

// Linux XP2 RVA 0x2359d90
bool AdjustUnitNoReductionForDamage::Apply(MeleeUnit& unit) const {
    unit.SetNoReductionForDamage(enabled);
    return true;
}

// Linux XP2 RVA 0x2359db0
bool AdjustUnitNoReductionForDamage::Remove(MeleeUnit& unit) const {
    unit.SetNoReductionForDamage(!enabled);
    return true;
}

// Linux XP2 RVA 0x23d7f60
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23d7fc0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Apply(ranged_operations::Actor& unit) const {
    SetIgnoreRangedVsDistrictPenalty(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x23d7fe0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Remove(ranged_operations::Actor& unit) const {
    SetIgnoreRangedVsDistrictPenalty(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x235bfe0
bool AdjustUnitWMDProtection::Initialize(Int blast_q8, Int fallout_q8) {
    blast = blast_q8 >> 8;
    fallout = fallout_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c0b0
bool AdjustUnitWMDProtection::Apply(TurnUnit& unit) const {
    unit.health.ChangeWMDBlastResistance(blast);
    ChangeWMDFalloutResistance(unit, fallout);
    return true;
}

// Linux XP2 RVA 0x235c0f0
bool AdjustUnitWMDProtection::Remove(TurnUnit& unit) const {
    unit.health.ChangeWMDBlastResistance(negate(blast));
    ChangeWMDFalloutResistance(unit, negate(fallout));
    return true;
}

// Linux XP2 RVA 0x23a9220
bool AdjustUnitDiploVizCombatModifier::Initialize(Int amount_q8, bool delta_with_opponent) {
    amount = amount_q8 >> 8;
    delta = delta_with_opponent;
    return true;
}

// Linux XP2 RVA 0x23a92d0
bool AdjustUnitDiploVizCombatModifier::Apply(MeleeUnit& unit) const {
    if (delta) unit.ChangeHigherDiploVizCombatModifier(amount);
    else unit.ChangeEachDiploVizCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a9310
bool AdjustUnitDiploVizCombatModifier::Remove(MeleeUnit& unit) const {
    if (delta) unit.ChangeHigherDiploVizCombatModifier(negate(amount));
    else unit.ChangeEachDiploVizCombatModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355e60
bool AdjustUnitCombatStrength::Initialize(Int amount_q8, std::string_view kind) {
    amount = amount_q8 >> 8;
    if (kind == "RANGED") type = Type::ranged;
    else if (kind == "BOMBARD") type = Type::bombard;
    else if (kind == "ANTIAIR") type = Type::anti_air;
    else type = Type::melee;
    return true;
}

void AdjustUnitCombatStrength::change(ranged_operations::Actor& actor, Int delta) const {
    auto& unit = actor.maintenance.unit;
    switch (type) {
    case Type::melee: unit.ChangeCombatStrengthModifier(delta); break;
    case Type::ranged: unit.ChangeRangedStrengthModifier(delta); break;
    case Type::bombard: unit.health.ChangeBombardStrengthModifier(delta); break;
    case Type::anti_air: ChangeAntiAirStrengthModifier(actor, delta); break;
    case Type::none: break;
    }
}

// Linux XP2 RVA 0x23560a0
bool AdjustUnitCombatStrength::Apply(ranged_operations::Actor& actor) const {
    change(actor, amount);
    return true;
}

// Linux XP2 RVA 0x2356120
bool AdjustUnitCombatStrength::Remove(ranged_operations::Actor& actor) const {
    change(actor, negate(amount));
    return true;
}

} // namespace c6::combat

#if 0 // XP2 scaffold
// GameCore::Unit::CombatModifiers
// XP2 pending 0x2c2c780
AutoVariableString GameCore::Unit::CombatModifiers::toString() const {
    throw "TODO: reconstruct 0x2c2c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentLevyCombatBonus
// XP2 pending 0x2437360
c6::combat::AdjustAdjacentLevyCombatBonus::~AdjustAdjacentLevyCombatBonus() {
    throw "TODO: reconstruct 0x2437360";
}
// XP2 pending 0x25e3920
c6::combat::AdjustAdjacentLevyCombatBonus::AdjustAdjacentLevyCombatBonus() {
    throw "TODO: reconstruct 0x25e3920";
}
// XP2 pending 0x23cd050
const char * c6::combat::AdjustAdjacentLevyCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23cd050";
}
// XP2 pending 0x23cd060
void c6::combat::AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumberAlliesCombatBonus
// XP2 pending 0x2437be0
c6::combat::AdjustNumberAlliesCombatBonus::~AdjustNumberAlliesCombatBonus() {
    throw "TODO: reconstruct 0x2437be0";
}
// XP2 pending 0x25f9970
c6::combat::AdjustNumberAlliesCombatBonus::AdjustNumberAlliesCombatBonus() {
    throw "TODO: reconstruct 0x25f9970";
}
// XP2 pending 0x23d2360
const char * c6::combat::AdjustNumberAlliesCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23d2360";
}
// XP2 pending 0x23d2370
void c6::combat::AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedPillaging
// XP2 pending 0x2432b70
c6::combat::AdjustUnitAdvancedPillaging::~AdjustUnitAdvancedPillaging() {
    throw "TODO: reconstruct 0x2432b70";
}
// XP2 pending 0x24b0120
c6::combat::AdjustUnitAdvancedPillaging::AdjustUnitAdvancedPillaging() {
    throw "TODO: reconstruct 0x24b0120";
}
// XP2 pending 0x2355260
const char * c6::combat::AdjustUnitAdvancedPillaging::GetTypeName() {
    throw "TODO: reconstruct 0x2355260";
}
// XP2 pending 0x2355270
void c6::combat::AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus
// XP2 pending 0x2438460
c6::combat::AdjustUnitAgainstDistrictCombatBonus::~AdjustUnitAgainstDistrictCombatBonus() {
    throw "TODO: reconstruct 0x2438460";
}
// XP2 pending 0x26102e0
c6::combat::AdjustUnitAgainstDistrictCombatBonus::AdjustUnitAgainstDistrictCombatBonus() {
    throw "TODO: reconstruct 0x26102e0";
}
// XP2 pending 0x23d76d0
const char * c6::combat::AdjustUnitAgainstDistrictCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23d76d0";
}
// XP2 pending 0x23d76e0
void c6::combat::AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d76e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAntiAirStrength
// XP2 pending 0x2438480
c6::combat::AdjustUnitAntiAirStrength::~AdjustUnitAntiAirStrength() {
    throw "TODO: reconstruct 0x2438480";
}
// XP2 pending 0x2610840
c6::combat::AdjustUnitAntiAirStrength::AdjustUnitAntiAirStrength() {
    throw "TODO: reconstruct 0x2610840";
}
// XP2 pending 0x23d77b0
const char * c6::combat::AdjustUnitAntiAirStrength::GetTypeName() {
    throw "TODO: reconstruct 0x23d77b0";
}
// XP2 pending 0x23d77c0
void c6::combat::AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d77c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBarbarianCombat
// XP2 pending 0x2432bf0
c6::combat::AdjustUnitBarbarianCombat::~AdjustUnitBarbarianCombat() {
    throw "TODO: reconstruct 0x2432bf0";
}
// XP2 pending 0x24b16a0
c6::combat::AdjustUnitBarbarianCombat::AdjustUnitBarbarianCombat() {
    throw "TODO: reconstruct 0x24b16a0";
}
// XP2 pending 0x23555b0
const char * c6::combat::AdjustUnitBarbarianCombat::GetTypeName() {
    throw "TODO: reconstruct 0x23555b0";
}
// XP2 pending 0x23555c0
void c6::combat::AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23555c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWalls
// XP2 pending 0x2432c80
c6::combat::AdjustUnitBypassWalls::~AdjustUnitBypassWalls() {
    throw "TODO: reconstruct 0x2432c80";
}
// XP2 pending 0x24b26c0
c6::combat::AdjustUnitBypassWalls::AdjustUnitBypassWalls() {
    throw "TODO: reconstruct 0x24b26c0";
}
// XP2 pending 0x2355a40
const char * c6::combat::AdjustUnitBypassWalls::GetTypeName() {
    throw "TODO: reconstruct 0x2355a40";
}
// XP2 pending 0x2355a50
void c6::combat::AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCannotAttack
// XP2 pending 0x2432ca0
c6::combat::AdjustUnitCannotAttack::~AdjustUnitCannotAttack() {
    throw "TODO: reconstruct 0x2432ca0";
}
// XP2 pending 0x24b2c20
c6::combat::AdjustUnitCannotAttack::AdjustUnitCannotAttack() {
    throw "TODO: reconstruct 0x24b2c20";
}
// XP2 pending 0x2355b10
const char * c6::combat::AdjustUnitCannotAttack::GetTypeName() {
    throw "TODO: reconstruct 0x2355b10";
}
// XP2 pending 0x2355b20
void c6::combat::AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitClearTerrainStartMovement
// XP2 pending 0x2432cc0
c6::movement::AdjustUnitClearTerrainStartMovement::~AdjustUnitClearTerrainStartMovement() {
    throw "TODO: reconstruct 0x2432cc0";
}
// XP2 pending 0x24b3180
c6::movement::AdjustUnitClearTerrainStartMovement::AdjustUnitClearTerrainStartMovement() {
    throw "TODO: reconstruct 0x24b3180";
}
// XP2 pending 0x2355be0
const char * c6::movement::AdjustUnitClearTerrainStartMovement::GetTypeName() {
    throw "TODO: reconstruct 0x2355be0";
}
// XP2 pending 0x2355bf0
void c6::movement::AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrength
// XP2 pending 0x2432d00
c6::combat::AdjustUnitCombatStrength::~AdjustUnitCombatStrength() {
    throw "TODO: reconstruct 0x2432d00";
}
// XP2 pending 0x24b3c40
c6::combat::AdjustUnitCombatStrength::AdjustUnitCombatStrength() {
    throw "TODO: reconstruct 0x24b3c40";
}
// XP2 pending 0x2355e40
const char * c6::combat::AdjustUnitCombatStrength::GetTypeName() {
    throw "TODO: reconstruct 0x2355e40";
}
// XP2 pending 0x2355e50
void c6::combat::AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDiploVizCombatModifier
// XP2 pending 0x2436500
c6::combat::AdjustUnitDiploVizCombatModifier::~AdjustUnitDiploVizCombatModifier() {
    throw "TODO: reconstruct 0x2436500";
}
// XP2 pending 0x2594320
c6::combat::AdjustUnitDiploVizCombatModifier::AdjustUnitDiploVizCombatModifier() {
    throw "TODO: reconstruct 0x2594320";
}
// XP2 pending 0x23a9200
const char * c6::combat::AdjustUnitDiploVizCombatModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a9200";
}
// XP2 pending 0x23a9210
void c6::combat::AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttack
// XP2 pending 0x2432e00
c6::combat::AdjustUnitEnableWallAttack::~AdjustUnitEnableWallAttack() {
    throw "TODO: reconstruct 0x2432e00";
}
// XP2 pending 0x24b5760
c6::combat::AdjustUnitEnableWallAttack::AdjustUnitEnableWallAttack() {
    throw "TODO: reconstruct 0x24b5760";
}
// XP2 pending 0x2356e00
const char * c6::combat::AdjustUnitEnableWallAttack::GetTypeName() {
    throw "TODO: reconstruct 0x2356e00";
}
// XP2 pending 0x2356e10
void c6::combat::AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2356e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement
// XP2 pending 0x2438570
c6::movement::AdjustUnitEnemyTerritoryStartMovement::~AdjustUnitEnemyTerritoryStartMovement() {
    throw "TODO: reconstruct 0x2438570";
}
// XP2 pending 0x2612880
c6::movement::AdjustUnitEnemyTerritoryStartMovement::AdjustUnitEnemyTerritoryStartMovement() {
    throw "TODO: reconstruct 0x2612880";
}
// XP2 pending 0x23d7d70
const char * c6::movement::AdjustUnitEnemyTerritoryStartMovement::GetTypeName() {
    throw "TODO: reconstruct 0x23d7d70";
}
// XP2 pending 0x23d7d80
void c6::movement::AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnterForeignLands
// XP2 pending 0x2432e60
c6::movement::AdjustUnitEnterForeignLands::~AdjustUnitEnterForeignLands() {
    throw "TODO: reconstruct 0x2432e60";
}
// XP2 pending 0x24b6770
c6::movement::AdjustUnitEnterForeignLands::AdjustUnitEnterForeignLands() {
    throw "TODO: reconstruct 0x24b6770";
}
// XP2 pending 0x2357040
const char * c6::movement::AdjustUnitEnterForeignLands::GetTypeName() {
    throw "TODO: reconstruct 0x2357040";
}
// XP2 pending 0x2357050
void c6::movement::AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEscortMobility
// XP2 pending 0x2432ea0
c6::movement::AdjustUnitEscortMobility::~AdjustUnitEscortMobility() {
    throw "TODO: reconstruct 0x2432ea0";
}
// XP2 pending 0x24b7230
c6::movement::AdjustUnitEscortMobility::AdjustUnitEscortMobility() {
    throw "TODO: reconstruct 0x24b7230";
}
// XP2 pending 0x2357220
const char * c6::movement::AdjustUnitEscortMobility::GetTypeName() {
    throw "TODO: reconstruct 0x2357220";
}
// XP2 pending 0x2357230
void c6::movement::AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForceRetreat
// XP2 pending 0x2432fb0
c6::combat::AdjustUnitForceRetreat::~AdjustUnitForceRetreat() {
    throw "TODO: reconstruct 0x2432fb0";
}
// XP2 pending 0x24b97d0
c6::combat::AdjustUnitForceRetreat::AdjustUnitForceRetreat() {
    throw "TODO: reconstruct 0x24b97d0";
}
// XP2 pending 0x2357840
const char * c6::combat::AdjustUnitForceRetreat::GetTypeName() {
    throw "TODO: reconstruct 0x2357840";
}
// XP2 pending 0x2357850
void c6::combat::AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat
// XP2 pending 0x2433020
c6::combat::AdjustUnitFriendlyTerritoryCombat::~AdjustUnitFriendlyTerritoryCombat() {
    throw "TODO: reconstruct 0x2433020";
}
// XP2 pending 0x24ba290
c6::combat::AdjustUnitFriendlyTerritoryCombat::AdjustUnitFriendlyTerritoryCombat() {
    throw "TODO: reconstruct 0x24ba290";
}
// XP2 pending 0x23579f0
const char * c6::combat::AdjustUnitFriendlyTerritoryCombat::GetTypeName() {
    throw "TODO: reconstruct 0x23579f0";
}
// XP2 pending 0x2357a00
void c6::combat::AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement
// XP2 pending 0x2433040
c6::movement::AdjustUnitFriendlyTerritoryStartMovement::~AdjustUnitFriendlyTerritoryStartMovement() {
    throw "TODO: reconstruct 0x2433040";
}
// XP2 pending 0x24ba7f0
c6::movement::AdjustUnitFriendlyTerritoryStartMovement::AdjustUnitFriendlyTerritoryStartMovement() {
    throw "TODO: reconstruct 0x24ba7f0";
}
// XP2 pending 0x2357ad0
const char * c6::movement::AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() {
    throw "TODO: reconstruct 0x2357ad0";
}
// XP2 pending 0x2357ae0
void c6::movement::AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier
// XP2 pending 0x2433160
c6::combat::AdjustUnitHolyCitiesCombatModifier::~AdjustUnitHolyCitiesCombatModifier() {
    throw "TODO: reconstruct 0x2433160";
}
// XP2 pending 0x24bd850
c6::combat::AdjustUnitHolyCitiesCombatModifier::AdjustUnitHolyCitiesCombatModifier() {
    throw "TODO: reconstruct 0x24bd850";
}
// XP2 pending 0x2358770
const char * c6::combat::AdjustUnitHolyCitiesCombatModifier::GetTypeName() {
    throw "TODO: reconstruct 0x2358770";
}
// XP2 pending 0x2358780
void c6::combat::AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreCliffWalls
// XP2 pending 0x2433180
c6::movement::AdjustUnitIgnoreCliffWalls::~AdjustUnitIgnoreCliffWalls() {
    throw "TODO: reconstruct 0x2433180";
}
// XP2 pending 0x24bddb0
c6::movement::AdjustUnitIgnoreCliffWalls::AdjustUnitIgnoreCliffWalls() {
    throw "TODO: reconstruct 0x24bddb0";
}
// XP2 pending 0x2358850
const char * c6::movement::AdjustUnitIgnoreCliffWalls::GetTypeName() {
    throw "TODO: reconstruct 0x2358850";
}
// XP2 pending 0x2358860
void c6::movement::AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty
// XP2 pending 0x24385b0
c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::~AdjustUnitIgnoreRangedVsDistrictPenalty() {
    throw "TODO: reconstruct 0x24385b0";
}
// XP2 pending 0x2613340
c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::AdjustUnitIgnoreRangedVsDistrictPenalty() {
    throw "TODO: reconstruct 0x2613340";
}
// XP2 pending 0x23d7f40
const char * c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() {
    throw "TODO: reconstruct 0x23d7f40";
}
// XP2 pending 0x23d7f50
void c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRivers
// XP2 pending 0x24331c0
c6::movement::AdjustUnitIgnoreRivers::~AdjustUnitIgnoreRivers() {
    throw "TODO: reconstruct 0x24331c0";
}
// XP2 pending 0x24be870
c6::movement::AdjustUnitIgnoreRivers::AdjustUnitIgnoreRivers() {
    throw "TODO: reconstruct 0x24be870";
}
// XP2 pending 0x2358a40
const char * c6::movement::AdjustUnitIgnoreRivers::GetTypeName() {
    throw "TODO: reconstruct 0x2358a40";
}
// XP2 pending 0x2358a50
void c6::movement::AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreShores
// XP2 pending 0x24331e0
c6::movement::AdjustUnitIgnoreShores::~AdjustUnitIgnoreShores() {
    throw "TODO: reconstruct 0x24331e0";
}
// XP2 pending 0x24bedd0
c6::movement::AdjustUnitIgnoreShores::AdjustUnitIgnoreShores() {
    throw "TODO: reconstruct 0x24bedd0";
}
// XP2 pending 0x2358b30
const char * c6::movement::AdjustUnitIgnoreShores::GetTypeName() {
    throw "TODO: reconstruct 0x2358b30";
}
// XP2 pending 0x2358b40
void c6::movement::AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier
// XP2 pending 0x2433310
c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::~AdjustUnitMilitaryPoliciesCombatModifier() {
    throw "TODO: reconstruct 0x2433310";
}
// XP2 pending 0x24c18e0
c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::AdjustUnitMilitaryPoliciesCombatModifier() {
    throw "TODO: reconstruct 0x24c18e0";
}
// XP2 pending 0x23597f0
const char * c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23597f0";
}
// XP2 pending 0x2359800
void c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMovement
// XP2 pending 0x2433350
c6::movement::AdjustUnitMovement::~AdjustUnitMovement() {
    throw "TODO: reconstruct 0x2433350";
}
// XP2 pending 0x24c23a0
c6::movement::AdjustUnitMovement::AdjustUnitMovement() {
    throw "TODO: reconstruct 0x24c23a0";
}
// XP2 pending 0x2359990
const char * c6::movement::AdjustUnitMovement::GetTypeName() {
    throw "TODO: reconstruct 0x2359990";
}
// XP2 pending 0x23599a0
void c6::movement::AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23599a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNeighborCombatModifier
// XP2 pending 0x24333c0
c6::combat::AdjustUnitNeighborCombatModifier::~AdjustUnitNeighborCombatModifier() {
    throw "TODO: reconstruct 0x24333c0";
}
// XP2 pending 0x24c2e60
c6::combat::AdjustUnitNeighborCombatModifier::AdjustUnitNeighborCombatModifier() {
    throw "TODO: reconstruct 0x24c2e60";
}
// XP2 pending 0x2359b50
const char * c6::combat::AdjustUnitNeighborCombatModifier::GetTypeName() {
    throw "TODO: reconstruct 0x2359b50";
}
// XP2 pending 0x2359b60
void c6::combat::AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoReductionForDamage
// XP2 pending 0x2433430
c6::combat::AdjustUnitNoReductionForDamage::~AdjustUnitNoReductionForDamage() {
    throw "TODO: reconstruct 0x2433430";
}
// XP2 pending 0x24c3920
c6::combat::AdjustUnitNoReductionForDamage::AdjustUnitNoReductionForDamage() {
    throw "TODO: reconstruct 0x24c3920";
}
// XP2 pending 0x2359d00
const char * c6::combat::AdjustUnitNoReductionForDamage::GetTypeName() {
    throw "TODO: reconstruct 0x2359d00";
}
// XP2 pending 0x2359d10
void c6::combat::AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNumAttacks
// XP2 pending 0x2433450
c6::combat::AdjustUnitNumAttacks::~AdjustUnitNumAttacks() {
    throw "TODO: reconstruct 0x2433450";
}
// XP2 pending 0x24c3e80
c6::combat::AdjustUnitNumAttacks::AdjustUnitNumAttacks() {
    throw "TODO: reconstruct 0x24c3e80";
}
// XP2 pending 0x2359de0
const char * c6::combat::AdjustUnitNumAttacks::GetTypeName() {
    throw "TODO: reconstruct 0x2359de0";
}
// XP2 pending 0x2359df0
void c6::combat::AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier
// XP2 pending 0x2433490
c6::combat::AdjustUnitPerLuxuryAttackModifier::~AdjustUnitPerLuxuryAttackModifier() {
    throw "TODO: reconstruct 0x2433490";
}
// XP2 pending 0x24c4940
c6::combat::AdjustUnitPerLuxuryAttackModifier::AdjustUnitPerLuxuryAttackModifier() {
    throw "TODO: reconstruct 0x24c4940";
}
// XP2 pending 0x2359f70
const char * c6::combat::AdjustUnitPerLuxuryAttackModifier::GetTypeName() {
    throw "TODO: reconstruct 0x2359f70";
}
// XP2 pending 0x2359f80
void c6::combat::AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus
// XP2 pending 0x2438630
c6::combat::AdjustUnitPerUnusedMovementCombatBonus::~AdjustUnitPerUnusedMovementCombatBonus() {
    throw "TODO: reconstruct 0x2438630";
}
// XP2 pending 0x26148c0
c6::combat::AdjustUnitPerUnusedMovementCombatBonus::AdjustUnitPerUnusedMovementCombatBonus() {
    throw "TODO: reconstruct 0x26148c0";
}
// XP2 pending 0x23d8300
const char * c6::combat::AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23d8300";
}
// XP2 pending 0x23d8310
void c6::combat::AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPlunderYields
// XP2 pending 0x24334b0
c6::combat::AdjustUnitPlunderYields::~AdjustUnitPlunderYields() {
    throw "TODO: reconstruct 0x24334b0";
}
// XP2 pending 0x24c4ea0
c6::combat::AdjustUnitPlunderYields::AdjustUnitPlunderYields() {
    throw "TODO: reconstruct 0x24c4ea0";
}
// XP2 pending 0x235a050
const char * c6::combat::AdjustUnitPlunderYields::GetTypeName() {
    throw "TODO: reconstruct 0x235a050";
}
// XP2 pending 0x235a060
void c6::combat::AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235a060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier
// XP2 pending 0x2433730
c6::combat::AdjustUnitStrengthReductionForDamageModifier::~AdjustUnitStrengthReductionForDamageModifier() {
    throw "TODO: reconstruct 0x2433730";
}
// XP2 pending 0x24c9b10
c6::combat::AdjustUnitStrengthReductionForDamageModifier::AdjustUnitStrengthReductionForDamageModifier() {
    throw "TODO: reconstruct 0x24c9b10";
}
// XP2 pending 0x235b770
const char * c6::combat::AdjustUnitStrengthReductionForDamageModifier::GetTypeName() {
    throw "TODO: reconstruct 0x235b770";
}
// XP2 pending 0x235b780
void c6::combat::AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWMDProtection
// XP2 pending 0x2433800
c6::combat::AdjustUnitWMDProtection::~AdjustUnitWMDProtection() {
    throw "TODO: reconstruct 0x2433800";
}
// XP2 pending 0x24cb620
c6::combat::AdjustUnitWMDProtection::AdjustUnitWMDProtection() {
    throw "TODO: reconstruct 0x24cb620";
}
// XP2 pending 0x235bf30
const char * c6::combat::AdjustUnitWMDProtection::GetTypeName() {
    throw "TODO: reconstruct 0x235bf30";
}
// XP2 pending 0x235bf40
void c6::combat::AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235bf40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWaterProtection
// XP2 pending 0x2433820
c6::combat::AdjustUnitWaterProtection::~AdjustUnitWaterProtection() {
    throw "TODO: reconstruct 0x2433820";
}
// XP2 pending 0x24cbb80
c6::combat::AdjustUnitWaterProtection::AdjustUnitWaterProtection() {
    throw "TODO: reconstruct 0x24cbb80";
}
// XP2 pending 0x235c130
const char * c6::combat::AdjustUnitWaterProtection::GetTypeName() {
    throw "TODO: reconstruct 0x235c130";
}
// XP2 pending 0x235c140
void c6::combat::AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235c140";
}
#endif // XP2 scaffold
