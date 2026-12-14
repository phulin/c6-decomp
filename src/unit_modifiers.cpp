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
AutoVariableString c6::combat::CombatModifiers::toString() const {
    /* XP2 assembly
    0x2c2c780: push   rbp
    0x2c2c781: push   r15
    0x2c2c783: push   r14
    0x2c2c785: push   r13
    0x2c2c787: push   r12
    0x2c2c789: push   rbx
    0x2c2c78a: sub    rsp,0xe8
    0x2c2c791: mov    rbx,rsi
    0x2c2c794: mov    rbp,rdi
    0x2c2c797: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2c79c: mov    esi,0x80
    0x2c2c7a1: mov    QWORD PTR [rsp],rbp
    0x2c2c7a5: mov    rdi,rbp
    0x2c2c7a8: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2c7ad: mov    eax,DWORD PTR [rbx]
    0x2c2c7af: mov    QWORD PTR [rsp+0xa8],rax
    0x2c2c7b7: mov    edx,DWORD PTR [rbx+0x4]
    0x2c2c7ba: movzx  ecx,BYTE PTR [rbx+0x78]
    0x2c2c7be: movzx  r8d,BYTE PTR [rbx+0x79]
    0x2c2c7c3: mov    r9d,DWORD PTR [rbx+0x8]
    0x2c2c7c7: movzx  eax,BYTE PTR [rbx+0x7a]
    0x2c2c7cb: mov    QWORD PTR [rsp+0xe0],rax
    0x2c2c7d3: mov    eax,DWORD PTR [rbx+0xc]
    0x2c2c7d6: mov    QWORD PTR [rsp+0xd8],rax
    0x2c2c7de: mov    eax,DWORD PTR [rbx+0x10]
    0x2c2c7e1: mov    QWORD PTR [rsp+0xd0],rax
    0x2c2c7e9: mov    eax,DWORD PTR [rbx+0x14]
    0x2c2c7ec: mov    QWORD PTR [rsp+0xc8],rax
    0x2c2c7f4: movzx  eax,BYTE PTR [rbx+0x7b]
    0x2c2c7f8: mov    QWORD PTR [rsp+0xc0],rax
    0x2c2c800: mov    eax,DWORD PTR [rbx+0x18]
    0x2c2c803: mov    QWORD PTR [rsp+0xb8],rax
    0x2c2c80b: movzx  eax,BYTE PTR [rbx+0x7c]
    0x2c2c80f: mov    QWORD PTR [rsp+0xb0],rax
    0x2c2c817: mov    eax,DWORD PTR [rbx+0x20]
    0x2c2c81a: mov    QWORD PTR [rsp+0xa0],rax
    0x2c2c822: movzx  eax,BYTE PTR [rbx+0x7e]
    0x2c2c826: mov    QWORD PTR [rsp+0x98],rax
    0x2c2c82e: movzx  eax,BYTE PTR [rbx+0x7f]
    0x2c2c832: mov    QWORD PTR [rsp+0x90],rax
    0x2c2c83a: mov    eax,DWORD PTR [rbx+0x24]
    0x2c2c83d: mov    QWORD PTR [rsp+0x88],rax
    0x2c2c845: movzx  eax,BYTE PTR [rbx+0x7d]
    0x2c2c849: mov    QWORD PTR [rsp+0x80],rax
    0x2c2c851: mov    eax,DWORD PTR [rbx+0x1c]
    0x2c2c854: mov    QWORD PTR [rsp+0x78],rax
    0x2c2c859: mov    eax,DWORD PTR [rbx+0x28]
    0x2c2c85c: mov    QWORD PTR [rsp+0x70],rax
    0x2c2c861: movzx  eax,BYTE PTR [rbx+0x80]
    0x2c2c868: mov    QWORD PTR [rsp+0x68],rax
    0x2c2c86d: mov    eax,DWORD PTR [rbx+0x58]
    0x2c2c870: mov    QWORD PTR [rsp+0x60],rax
    0x2c2c875: mov    eax,DWORD PTR [rbx+0x5c]
    0x2c2c878: mov    QWORD PTR [rsp+0x58],rax
    0x2c2c87d: mov    eax,DWORD PTR [rbx+0x60]
    0x2c2c880: mov    QWORD PTR [rsp+0x50],rax
    0x2c2c885: mov    eax,DWORD PTR [rbx+0x2c]
    0x2c2c888: mov    QWORD PTR [rsp+0x48],rax
    0x2c2c88d: mov    eax,DWORD PTR [rbx+0x30]
    0x2c2c890: mov    QWORD PTR [rsp+0x40],rax
    0x2c2c895: mov    eax,DWORD PTR [rbx+0x34]
    0x2c2c898: mov    QWORD PTR [rsp+0x38],rax
    0x2c2c89d: mov    eax,DWORD PTR [rbx+0x38]
    0x2c2c8a0: mov    QWORD PTR [rsp+0x30],rax
    0x2c2c8a5: mov    eax,DWORD PTR [rbx+0x3c]
    0x2c2c8a8: mov    QWORD PTR [rsp+0x28],rax
    0x2c2c8ad: mov    eax,DWORD PTR [rbx+0x40]
    0x2c2c8b0: mov    QWORD PTR [rsp+0x20],rax
    0x2c2c8b5: mov    eax,DWORD PTR [rbx+0x44]
    0x2c2c8b8: mov    QWORD PTR [rsp+0x18],rax
    0x2c2c8bd: mov    eax,DWORD PTR [rbx+0x48]
    0x2c2c8c0: mov    QWORD PTR [rsp+0x10],rax
    0x2c2c8c5: movzx  eax,BYTE PTR [rbx+0x81]
    0x2c2c8cc: mov    QWORD PTR [rsp+0x8],rax
    0x2c2c8d1: mov    r13d,DWORD PTR [rbx+0x4c]
    0x2c2c8d5: mov    ebp,DWORD PTR [rbx+0x50]
    0x2c2c8d8: movzx  r14d,BYTE PTR [rbx+0x82]
    0x2c2c8e0: mov    r10d,DWORD PTR [rbx+0x68]
    0x2c2c8e4: mov    r11d,DWORD PTR [rbx+0x6c]
    0x2c2c8e8: mov    r15d,DWORD PTR [rbx+0x70]
    0x2c2c8ec: mov    r12d,DWORD PTR [rbx+0x74]
    0x2c2c8f0: mov    ebx,DWORD PTR [rbx+0x64]
    0x2c2c8f3: lea    rsi,[rip+0x345956]        # 2f72250 <typeinfo name for GameCore::Unit::Instance+0x460>
    0x2c2c8fa: mov    eax,0x0
    0x2c2c8ff: mov    rdi,QWORD PTR [rsp]
    0x2c2c903: push   rbx
    0x2c2c904: push   r12
    0x2c2c906: push   r15
    0x2c2c908: push   r11
    0x2c2c90a: push   r10
    0x2c2c90c: push   r14
    0x2c2c90e: push   rbp
    0x2c2c90f: push   r13
    0x2c2c911: push   QWORD PTR [rsp+0x48]
    0x2c2c915: push   QWORD PTR [rsp+0x58]
    0x2c2c919: push   QWORD PTR [rsp+0x68]
    0x2c2c91d: push   QWORD PTR [rsp+0x78]
    0x2c2c921: push   QWORD PTR [rsp+0x88]
    0x2c2c928: push   QWORD PTR [rsp+0x98]
    0x2c2c92f: push   QWORD PTR [rsp+0xa8]
    0x2c2c936: push   QWORD PTR [rsp+0xb8]
    0x2c2c93d: push   QWORD PTR [rsp+0xc8]
    0x2c2c944: push   QWORD PTR [rsp+0xd8]
    0x2c2c94b: push   QWORD PTR [rsp+0xe8]
    0x2c2c952: push   QWORD PTR [rsp+0xf8]
    0x2c2c959: push   QWORD PTR [rsp+0x108]
    0x2c2c960: push   QWORD PTR [rsp+0x118]
    0x2c2c967: push   QWORD PTR [rsp+0x128]
    0x2c2c96e: push   QWORD PTR [rsp+0x138]
    0x2c2c975: push   QWORD PTR [rsp+0x168]
    0x2c2c97c: push   QWORD PTR [rsp+0x150]
    0x2c2c983: push   QWORD PTR [rsp+0x160]
    0x2c2c98a: push   QWORD PTR [rsp+0x170]
    0x2c2c991: push   QWORD PTR [rsp+0x180]
    0x2c2c998: push   QWORD PTR [rsp+0x198]
    0x2c2c99f: push   QWORD PTR [rsp+0x1a8]
    0x2c2c9a6: push   QWORD PTR [rsp+0x1b8]
    0x2c2c9ad: push   QWORD PTR [rsp+0x1c8]
    0x2c2c9b4: push   QWORD PTR [rsp+0x1d8]
    0x2c2c9bb: push   QWORD PTR [rsp+0x1e8]
    0x2c2c9c2: push   QWORD PTR [rsp+0x1f8]
    0x2c2c9c9: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2c9ce: add    rsp,0x120
    0x2c2c9d5: mov    rax,QWORD PTR [rsp]
    0x2c2c9d9: add    rsp,0xe8
    0x2c2c9e0: pop    rbx
    0x2c2c9e1: pop    r12
    0x2c2c9e3: pop    r13
    0x2c2c9e5: pop    r14
    0x2c2c9e7: pop    r15
    0x2c2c9e9: pop    rbp
    0x2c2c9ea: ret
    0x2c2c9eb: mov    rbx,rax
    0x2c2c9ee: mov    rdi,QWORD PTR [rsp]
    0x2c2c9f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2c9f7: mov    rdi,rbx
    0x2c2c9fa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c2c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentLevyCombatBonus
// XP2 pending 0x2437360
c6::combat::AdjustAdjacentLevyCombatBonus::~AdjustAdjacentLevyCombatBonus() {
    /* XP2 assembly
    0x2437360: push   rbx
    0x2437361: mov    rbx,rdi
    0x2437364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437369: mov    rdi,rbx
    0x243736c: pop    rbx
    0x243736d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437360";
}
// XP2 pending 0x25e3920
c6::combat::AdjustAdjacentLevyCombatBonus::AdjustAdjacentLevyCombatBonus() {
    /* XP2 assembly
    0x25e3920: push   rbx
    0x25e3921: mov    rbx,rdi
    0x25e3924: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25e3929: mov    rax,QWORD PTR [rip+0x1525c68]        # 3b09598 <vtable for GameEffects::Effects::AdjustAdjacentLevyCombatBonus+0xb1780>
    0x25e3930: add    rax,0x10
    0x25e3934: mov    QWORD PTR [rbx],rax
    0x25e3937: pop    rbx
    0x25e3938: ret
    */
    throw "TODO: reconstruct 0x25e3920";
}
// XP2 pending 0x23cd050
const char * c6::combat::AdjustAdjacentLevyCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23cd050: lea    rax,[rip+0xad4f90]        # 2ea1fe7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b7>
    0x23cd057: ret
    */
    throw "TODO: reconstruct 0x23cd050";
}
// XP2 pending 0x23cd060
void c6::combat::AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd060: ret
    */
    throw "TODO: reconstruct 0x23cd060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumberAlliesCombatBonus
// XP2 pending 0x2437be0
c6::combat::AdjustNumberAlliesCombatBonus::~AdjustNumberAlliesCombatBonus() {
    /* XP2 assembly
    0x2437be0: push   rbx
    0x2437be1: mov    rbx,rdi
    0x2437be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437be9: mov    rdi,rbx
    0x2437bec: pop    rbx
    0x2437bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437be0";
}
// XP2 pending 0x25f9970
c6::combat::AdjustNumberAlliesCombatBonus::AdjustNumberAlliesCombatBonus() {
    /* XP2 assembly
    0x25f9970: push   rbx
    0x25f9971: mov    rbx,rdi
    0x25f9974: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25f9979: mov    rax,QWORD PTR [rip+0x1521588]        # 3b1af08 <vtable for GameEffects::Effects::AdjustNumberAlliesCombatBonus+0xc0880>
    0x25f9980: add    rax,0x10
    0x25f9984: mov    QWORD PTR [rbx],rax
    0x25f9987: pop    rbx
    0x25f9988: ret
    */
    throw "TODO: reconstruct 0x25f9970";
}
// XP2 pending 0x23d2360
const char * c6::combat::AdjustNumberAlliesCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d2360: lea    rax,[rip+0xad0a16]        # 2ea2d7d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd64d>
    0x23d2367: ret
    */
    throw "TODO: reconstruct 0x23d2360";
}
// XP2 pending 0x23d2370
void c6::combat::AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2370: ret
    */
    throw "TODO: reconstruct 0x23d2370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedPillaging
// XP2 pending 0x2432b70
c6::combat::AdjustUnitAdvancedPillaging::~AdjustUnitAdvancedPillaging() {
    /* XP2 assembly
    0x2432b70: push   rbx
    0x2432b71: mov    rbx,rdi
    0x2432b74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b79: mov    rdi,rbx
    0x2432b7c: pop    rbx
    0x2432b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432b70";
}
// XP2 pending 0x24b0120
c6::combat::AdjustUnitAdvancedPillaging::AdjustUnitAdvancedPillaging() {
    /* XP2 assembly
    0x24b0120: push   rbx
    0x24b0121: mov    rbx,rdi
    0x24b0124: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0129: mov    rax,QWORD PTR [rip+0x1662550]        # 3b12680 <vtable for GameEffects::Effects::AdjustUnitAdvancedPillaging+0xd0ae8>
    0x24b0130: add    rax,0x10
    0x24b0134: mov    QWORD PTR [rbx],rax
    0x24b0137: pop    rbx
    0x24b0138: ret
    */
    throw "TODO: reconstruct 0x24b0120";
}
// XP2 pending 0x2355260
const char * c6::combat::AdjustUnitAdvancedPillaging::GetTypeName() {
    /* XP2 assembly
    0x2355260: lea    rax,[rip+0xb4377e]        # 2e989e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32b5>
    0x2355267: ret
    */
    throw "TODO: reconstruct 0x2355260";
}
// XP2 pending 0x2355270
void c6::combat::AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355270: ret
    */
    throw "TODO: reconstruct 0x2355270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus
// XP2 pending 0x2438460
c6::combat::AdjustUnitAgainstDistrictCombatBonus::~AdjustUnitAgainstDistrictCombatBonus() {
    /* XP2 assembly
    0x2438460: push   rbx
    0x2438461: mov    rbx,rdi
    0x2438464: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438469: mov    rdi,rbx
    0x243846c: pop    rbx
    0x243846d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438460";
}
// XP2 pending 0x26102e0
c6::combat::AdjustUnitAgainstDistrictCombatBonus::AdjustUnitAgainstDistrictCombatBonus() {
    /* XP2 assembly
    0x26102e0: push   rbx
    0x26102e1: mov    rbx,rdi
    0x26102e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26102e9: mov    rax,QWORD PTR [rip+0x15006a0]        # 3b10990 <vtable for GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus+0xb3908>
    0x26102f0: add    rax,0x10
    0x26102f4: mov    QWORD PTR [rbx],rax
    0x26102f7: pop    rbx
    0x26102f8: ret
    */
    throw "TODO: reconstruct 0x26102e0";
}
// XP2 pending 0x23d76d0
const char * c6::combat::AdjustUnitAgainstDistrictCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d76d0: lea    rax,[rip+0xacc4d5]        # 2ea3bac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe47c>
    0x23d76d7: ret
    */
    throw "TODO: reconstruct 0x23d76d0";
}
// XP2 pending 0x23d76e0
void c6::combat::AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d76e0: ret
    */
    throw "TODO: reconstruct 0x23d76e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAntiAirStrength
// XP2 pending 0x2438480
c6::combat::AdjustUnitAntiAirStrength::~AdjustUnitAntiAirStrength() {
    /* XP2 assembly
    0x2438480: push   rbx
    0x2438481: mov    rbx,rdi
    0x2438484: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438489: mov    rdi,rbx
    0x243848c: pop    rbx
    0x243848d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438480";
}
// XP2 pending 0x2610840
c6::combat::AdjustUnitAntiAirStrength::AdjustUnitAntiAirStrength() {
    /* XP2 assembly
    0x2610840: push   rbx
    0x2610841: mov    rbx,rdi
    0x2610844: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2610849: mov    rax,QWORD PTR [rip+0x150bbe0]        # 3b1c430 <vtable for GameEffects::Effects::AdjustUnitAntiAirStrength+0xbf308>
    0x2610850: add    rax,0x10
    0x2610854: mov    QWORD PTR [rbx],rax
    0x2610857: pop    rbx
    0x2610858: ret
    */
    throw "TODO: reconstruct 0x2610840";
}
// XP2 pending 0x23d77b0
const char * c6::combat::AdjustUnitAntiAirStrength::GetTypeName() {
    /* XP2 assembly
    0x23d77b0: lea    rax,[rip+0xacc426]        # 2ea3bdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4ad>
    0x23d77b7: ret
    */
    throw "TODO: reconstruct 0x23d77b0";
}
// XP2 pending 0x23d77c0
void c6::combat::AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d77c0: ret
    */
    throw "TODO: reconstruct 0x23d77c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBarbarianCombat
// XP2 pending 0x2432bf0
c6::combat::AdjustUnitBarbarianCombat::~AdjustUnitBarbarianCombat() {
    /* XP2 assembly
    0x2432bf0: push   rbx
    0x2432bf1: mov    rbx,rdi
    0x2432bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bf9: mov    rdi,rbx
    0x2432bfc: pop    rbx
    0x2432bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432bf0";
}
// XP2 pending 0x24b16a0
c6::combat::AdjustUnitBarbarianCombat::AdjustUnitBarbarianCombat() {
    /* XP2 assembly
    0x24b16a0: push   rbx
    0x24b16a1: mov    rbx,rdi
    0x24b16a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b16a9: mov    rax,QWORD PTR [rip+0x16672a0]        # 3b18950 <vtable for GameEffects::Effects::AdjustUnitBarbarianCombat+0xd6b38>
    0x24b16b0: add    rax,0x10
    0x24b16b4: mov    QWORD PTR [rbx],rax
    0x24b16b7: pop    rbx
    0x24b16b8: ret
    */
    throw "TODO: reconstruct 0x24b16a0";
}
// XP2 pending 0x23555b0
const char * c6::combat::AdjustUnitBarbarianCombat::GetTypeName() {
    /* XP2 assembly
    0x23555b0: lea    rax,[rip+0xabdb12]        # 2e130c9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1619>
    0x23555b7: ret
    */
    throw "TODO: reconstruct 0x23555b0";
}
// XP2 pending 0x23555c0
void c6::combat::AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23555c0: ret
    */
    throw "TODO: reconstruct 0x23555c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWalls
// XP2 pending 0x2432c80
c6::combat::AdjustUnitBypassWalls::~AdjustUnitBypassWalls() {
    /* XP2 assembly
    0x2432c80: push   rbx
    0x2432c81: mov    rbx,rdi
    0x2432c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432c89: mov    rdi,rbx
    0x2432c8c: pop    rbx
    0x2432c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432c80";
}
// XP2 pending 0x24b26c0
c6::combat::AdjustUnitBypassWalls::AdjustUnitBypassWalls() {
    /* XP2 assembly
    0x24b26c0: push   rbx
    0x24b26c1: mov    rbx,rdi
    0x24b26c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b26c9: mov    rax,QWORD PTR [rip+0x16686f8]        # 3b1adc8 <vtable for GameEffects::Effects::AdjustUnitBypassWalls+0xd8dd0>
    0x24b26d0: add    rax,0x10
    0x24b26d4: mov    QWORD PTR [rbx],rax
    0x24b26d7: pop    rbx
    0x24b26d8: ret
    */
    throw "TODO: reconstruct 0x24b26c0";
}
// XP2 pending 0x2355a40
const char * c6::combat::AdjustUnitBypassWalls::GetTypeName() {
    /* XP2 assembly
    0x2355a40: lea    rax,[rip+0xabd6ee]        # 2e13135 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1685>
    0x2355a47: ret
    */
    throw "TODO: reconstruct 0x2355a40";
}
// XP2 pending 0x2355a50
void c6::combat::AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355a50: ret
    */
    throw "TODO: reconstruct 0x2355a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCannotAttack
// XP2 pending 0x2432ca0
c6::combat::AdjustUnitCannotAttack::~AdjustUnitCannotAttack() {
    /* XP2 assembly
    0x2432ca0: push   rbx
    0x2432ca1: mov    rbx,rdi
    0x2432ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ca9: mov    rdi,rbx
    0x2432cac: pop    rbx
    0x2432cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432ca0";
}
// XP2 pending 0x24b2c20
c6::combat::AdjustUnitCannotAttack::AdjustUnitCannotAttack() {
    /* XP2 assembly
    0x24b2c20: push   rbx
    0x24b2c21: mov    rbx,rdi
    0x24b2c24: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b2c29: mov    rax,QWORD PTR [rip+0x1656a68]        # 3b09698 <vtable for GameEffects::Effects::AdjustUnitCannotAttack+0xc7600>
    0x24b2c30: add    rax,0x10
    0x24b2c34: mov    QWORD PTR [rbx],rax
    0x24b2c37: pop    rbx
    0x24b2c38: ret
    */
    throw "TODO: reconstruct 0x24b2c20";
}
// XP2 pending 0x2355b10
const char * c6::combat::AdjustUnitCannotAttack::GetTypeName() {
    /* XP2 assembly
    0x2355b10: lea    rax,[rip+0xabd63e]        # 2e13155 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16a5>
    0x2355b17: ret
    */
    throw "TODO: reconstruct 0x2355b10";
}
// XP2 pending 0x2355b20
void c6::combat::AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355b20: ret
    */
    throw "TODO: reconstruct 0x2355b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitClearTerrainStartMovement
// XP2 pending 0x2432cc0
c6::movement::AdjustUnitClearTerrainStartMovement::~AdjustUnitClearTerrainStartMovement() {
    /* XP2 assembly
    0x2432cc0: push   rbx
    0x2432cc1: mov    rbx,rdi
    0x2432cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432cc9: mov    rdi,rbx
    0x2432ccc: pop    rbx
    0x2432ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432cc0";
}
// XP2 pending 0x24b3180
c6::movement::AdjustUnitClearTerrainStartMovement::AdjustUnitClearTerrainStartMovement() {
    /* XP2 assembly
    0x24b3180: push   rbx
    0x24b3181: mov    rbx,rdi
    0x24b3184: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b3189: mov    rax,QWORD PTR [rip+0x166ba20]        # 3b1ebb0 <vtable for GameEffects::Effects::AdjustUnitClearTerrainStartMovement+0xdca78>
    0x24b3190: add    rax,0x10
    0x24b3194: mov    QWORD PTR [rbx],rax
    0x24b3197: pop    rbx
    0x24b3198: ret
    */
    throw "TODO: reconstruct 0x24b3180";
}
// XP2 pending 0x2355be0
const char * c6::movement::AdjustUnitClearTerrainStartMovement::GetTypeName() {
    /* XP2 assembly
    0x2355be0: lea    rax,[rip+0xabd58f]        # 2e13176 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16c6>
    0x2355be7: ret
    */
    throw "TODO: reconstruct 0x2355be0";
}
// XP2 pending 0x2355bf0
void c6::movement::AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355bf0: ret
    */
    throw "TODO: reconstruct 0x2355bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrength
// XP2 pending 0x2432d00
c6::combat::AdjustUnitCombatStrength::~AdjustUnitCombatStrength() {
    /* XP2 assembly
    0x2432d00: push   rbx
    0x2432d01: mov    rbx,rdi
    0x2432d04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432d09: mov    rdi,rbx
    0x2432d0c: pop    rbx
    0x2432d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432d00";
}
// XP2 pending 0x24b3c40
c6::combat::AdjustUnitCombatStrength::AdjustUnitCombatStrength() {
    /* XP2 assembly
    0x24b3c40: push   rbx
    0x24b3c41: mov    rbx,rdi
    0x24b3c44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b3c49: mov    rax,QWORD PTR [rip+0x1657388]        # 3b0afd8 <vtable for GameEffects::Effects::AdjustUnitCombatStrength+0xc8d60>
    0x24b3c50: add    rax,0x10
    0x24b3c54: mov    QWORD PTR [rbx],rax
    0x24b3c57: pop    rbx
    0x24b3c58: ret
    */
    throw "TODO: reconstruct 0x24b3c40";
}
// XP2 pending 0x2355e40
const char * c6::combat::AdjustUnitCombatStrength::GetTypeName() {
    /* XP2 assembly
    0x2355e40: lea    rax,[rip+0xb42ca1]        # 2e98ae8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33b8>
    0x2355e47: ret
    */
    throw "TODO: reconstruct 0x2355e40";
}
// XP2 pending 0x2355e50
void c6::combat::AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355e50: ret
    */
    throw "TODO: reconstruct 0x2355e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDiploVizCombatModifier
// XP2 pending 0x2436500
c6::combat::AdjustUnitDiploVizCombatModifier::~AdjustUnitDiploVizCombatModifier() {
    /* XP2 assembly
    0x2436500: push   rbx
    0x2436501: mov    rbx,rdi
    0x2436504: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436509: mov    rdi,rbx
    0x243650c: pop    rbx
    0x243650d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436500";
}
// XP2 pending 0x2594320
c6::combat::AdjustUnitDiploVizCombatModifier::AdjustUnitDiploVizCombatModifier() {
    /* XP2 assembly
    0x2594320: push   rbx
    0x2594321: mov    rbx,rdi
    0x2594324: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594329: mov    rax,QWORD PTR [rip+0x1573de0]        # 3b08110 <vtable for GameEffects::Effects::AdjustUnitDiploVizCombatModifier+0xb46a8>
    0x2594330: add    rax,0x10
    0x2594334: mov    QWORD PTR [rbx],rax
    0x2594337: pop    rbx
    0x2594338: ret
    */
    throw "TODO: reconstruct 0x2594320";
}
// XP2 pending 0x23a9200
const char * c6::combat::AdjustUnitDiploVizCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9200: lea    rax,[rip+0xaf5c19]        # 2e9ee20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96f0>
    0x23a9207: ret
    */
    throw "TODO: reconstruct 0x23a9200";
}
// XP2 pending 0x23a9210
void c6::combat::AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9210: ret
    */
    throw "TODO: reconstruct 0x23a9210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttack
// XP2 pending 0x2432e00
c6::combat::AdjustUnitEnableWallAttack::~AdjustUnitEnableWallAttack() {
    /* XP2 assembly
    0x2432e00: push   rbx
    0x2432e01: mov    rbx,rdi
    0x2432e04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e09: mov    rdi,rbx
    0x2432e0c: pop    rbx
    0x2432e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432e00";
}
// XP2 pending 0x24b5760
c6::combat::AdjustUnitEnableWallAttack::AdjustUnitEnableWallAttack() {
    /* XP2 assembly
    0x24b5760: push   rbx
    0x24b5761: mov    rbx,rdi
    0x24b5764: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b5769: mov    rax,QWORD PTR [rip+0x1656178]        # 3b0b8e8 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttack+0xc9350>
    0x24b5770: add    rax,0x10
    0x24b5774: mov    QWORD PTR [rbx],rax
    0x24b5777: pop    rbx
    0x24b5778: ret
    */
    throw "TODO: reconstruct 0x24b5760";
}
// XP2 pending 0x2356e00
const char * c6::combat::AdjustUnitEnableWallAttack::GetTypeName() {
    /* XP2 assembly
    0x2356e00: lea    rax,[rip+0xabc3c8]        # 2e131cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x171f>
    0x2356e07: ret
    */
    throw "TODO: reconstruct 0x2356e00";
}
// XP2 pending 0x2356e10
void c6::combat::AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356e10: ret
    */
    throw "TODO: reconstruct 0x2356e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement
// XP2 pending 0x2438570
c6::movement::AdjustUnitEnemyTerritoryStartMovement::~AdjustUnitEnemyTerritoryStartMovement() {
    /* XP2 assembly
    0x2438570: push   rbx
    0x2438571: mov    rbx,rdi
    0x2438574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438579: mov    rdi,rbx
    0x243857c: pop    rbx
    0x243857d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438570";
}
// XP2 pending 0x2612880
c6::movement::AdjustUnitEnemyTerritoryStartMovement::AdjustUnitEnemyTerritoryStartMovement() {
    /* XP2 assembly
    0x2612880: push   rbx
    0x2612881: mov    rbx,rdi
    0x2612884: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2612889: mov    rax,QWORD PTR [rip+0x1506438]        # 3b18cc8 <vtable for GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement+0xbb7e0>
    0x2612890: add    rax,0x10
    0x2612894: mov    QWORD PTR [rbx],rax
    0x2612897: pop    rbx
    0x2612898: ret
    */
    throw "TODO: reconstruct 0x2612880";
}
// XP2 pending 0x23d7d70
const char * c6::movement::AdjustUnitEnemyTerritoryStartMovement::GetTypeName() {
    /* XP2 assembly
    0x23d7d70: lea    rax,[rip+0xacbf46]        # 2ea3cbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe58d>
    0x23d7d77: ret
    */
    throw "TODO: reconstruct 0x23d7d70";
}
// XP2 pending 0x23d7d80
void c6::movement::AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7d80: ret
    */
    throw "TODO: reconstruct 0x23d7d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnterForeignLands
// XP2 pending 0x2432e60
c6::movement::AdjustUnitEnterForeignLands::~AdjustUnitEnterForeignLands() {
    /* XP2 assembly
    0x2432e60: push   rbx
    0x2432e61: mov    rbx,rdi
    0x2432e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e69: mov    rdi,rbx
    0x2432e6c: pop    rbx
    0x2432e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432e60";
}
// XP2 pending 0x24b6770
c6::movement::AdjustUnitEnterForeignLands::AdjustUnitEnterForeignLands() {
    /* XP2 assembly
    0x24b6770: push   rbx
    0x24b6771: mov    rbx,rdi
    0x24b6774: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b6779: mov    rax,QWORD PTR [rip+0x1668a70]        # 3b1f1f0 <vtable for GameEffects::Effects::AdjustUnitEnterForeignLands+0xdca78>
    0x24b6780: add    rax,0x10
    0x24b6784: mov    QWORD PTR [rbx],rax
    0x24b6787: pop    rbx
    0x24b6788: ret
    */
    throw "TODO: reconstruct 0x24b6770";
}
// XP2 pending 0x2357040
const char * c6::movement::AdjustUnitEnterForeignLands::GetTypeName() {
    /* XP2 assembly
    0x2357040: lea    rax,[rip+0xb41c73]        # 2e98cba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x358a>
    0x2357047: ret
    */
    throw "TODO: reconstruct 0x2357040";
}
// XP2 pending 0x2357050
void c6::movement::AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357050: ret
    */
    throw "TODO: reconstruct 0x2357050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEscortMobility
// XP2 pending 0x2432ea0
c6::movement::AdjustUnitEscortMobility::~AdjustUnitEscortMobility() {
    /* XP2 assembly
    0x2432ea0: push   rbx
    0x2432ea1: mov    rbx,rdi
    0x2432ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ea9: mov    rdi,rbx
    0x2432eac: pop    rbx
    0x2432ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432ea0";
}
// XP2 pending 0x24b7230
c6::movement::AdjustUnitEscortMobility::AdjustUnitEscortMobility() {
    /* XP2 assembly
    0x24b7230: push   rbx
    0x24b7231: mov    rbx,rdi
    0x24b7234: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7239: mov    rax,QWORD PTR [rip+0x166a298]        # 3b214d8 <vtable for GameEffects::Effects::AdjustUnitEscortMobility+0xdec20>
    0x24b7240: add    rax,0x10
    0x24b7244: mov    QWORD PTR [rbx],rax
    0x24b7247: pop    rbx
    0x24b7248: ret
    */
    throw "TODO: reconstruct 0x24b7230";
}
// XP2 pending 0x2357220
const char * c6::movement::AdjustUnitEscortMobility::GetTypeName() {
    /* XP2 assembly
    0x2357220: lea    rax,[rip+0xb41ae9]        # 2e98d10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35e0>
    0x2357227: ret
    */
    throw "TODO: reconstruct 0x2357220";
}
// XP2 pending 0x2357230
void c6::movement::AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357230: ret
    */
    throw "TODO: reconstruct 0x2357230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForceRetreat
// XP2 pending 0x2432fb0
c6::combat::AdjustUnitForceRetreat::~AdjustUnitForceRetreat() {
    /* XP2 assembly
    0x2432fb0: push   rbx
    0x2432fb1: mov    rbx,rdi
    0x2432fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432fb9: mov    rdi,rbx
    0x2432fbc: pop    rbx
    0x2432fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432fb0";
}
// XP2 pending 0x24b97d0
c6::combat::AdjustUnitForceRetreat::AdjustUnitForceRetreat() {
    /* XP2 assembly
    0x24b97d0: push   rbx
    0x24b97d1: mov    rbx,rdi
    0x24b97d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b97d9: mov    rax,QWORD PTR [rip+0x164f1c0]        # 3b089a0 <vtable for GameEffects::Effects::AdjustUnitForceRetreat+0xc5c88>
    0x24b97e0: add    rax,0x10
    0x24b97e4: mov    QWORD PTR [rbx],rax
    0x24b97e7: pop    rbx
    0x24b97e8: ret
    */
    throw "TODO: reconstruct 0x24b97d0";
}
// XP2 pending 0x2357840
const char * c6::combat::AdjustUnitForceRetreat::GetTypeName() {
    /* XP2 assembly
    0x2357840: lea    rax,[rip+0xb415bf]        # 2e98e06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36d6>
    0x2357847: ret
    */
    throw "TODO: reconstruct 0x2357840";
}
// XP2 pending 0x2357850
void c6::combat::AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357850: ret
    */
    throw "TODO: reconstruct 0x2357850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat
// XP2 pending 0x2433020
c6::combat::AdjustUnitFriendlyTerritoryCombat::~AdjustUnitFriendlyTerritoryCombat() {
    /* XP2 assembly
    0x2433020: push   rbx
    0x2433021: mov    rbx,rdi
    0x2433024: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433029: mov    rdi,rbx
    0x243302c: pop    rbx
    0x243302d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433020";
}
// XP2 pending 0x24ba290
c6::combat::AdjustUnitFriendlyTerritoryCombat::AdjustUnitFriendlyTerritoryCombat() {
    /* XP2 assembly
    0x24ba290: push   rbx
    0x24ba291: mov    rbx,rdi
    0x24ba294: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ba299: mov    rax,QWORD PTR [rip+0x1666020]        # 3b202c0 <vtable for GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat+0xdd468>
    0x24ba2a0: add    rax,0x10
    0x24ba2a4: mov    QWORD PTR [rbx],rax
    0x24ba2a7: pop    rbx
    0x24ba2a8: ret
    */
    throw "TODO: reconstruct 0x24ba290";
}
// XP2 pending 0x23579f0
const char * c6::combat::AdjustUnitFriendlyTerritoryCombat::GetTypeName() {
    /* XP2 assembly
    0x23579f0: lea    rax,[rip+0xb41468]        # 2e98e5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x372f>
    0x23579f7: ret
    */
    throw "TODO: reconstruct 0x23579f0";
}
// XP2 pending 0x2357a00
void c6::combat::AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357a00: ret
    */
    throw "TODO: reconstruct 0x2357a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement
// XP2 pending 0x2433040
c6::movement::AdjustUnitFriendlyTerritoryStartMovement::~AdjustUnitFriendlyTerritoryStartMovement() {
    /* XP2 assembly
    0x2433040: push   rbx
    0x2433041: mov    rbx,rdi
    0x2433044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433049: mov    rdi,rbx
    0x243304c: pop    rbx
    0x243304d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433040";
}
// XP2 pending 0x24ba7f0
c6::movement::AdjustUnitFriendlyTerritoryStartMovement::AdjustUnitFriendlyTerritoryStartMovement() {
    /* XP2 assembly
    0x24ba7f0: push   rbx
    0x24ba7f1: mov    rbx,rdi
    0x24ba7f4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ba7f9: mov    rax,QWORD PTR [rip+0x1666ce0]        # 3b214e0 <vtable for GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement+0xde5e8>
    0x24ba800: add    rax,0x10
    0x24ba804: mov    QWORD PTR [rbx],rax
    0x24ba807: pop    rbx
    0x24ba808: ret
    */
    throw "TODO: reconstruct 0x24ba7f0";
}
// XP2 pending 0x2357ad0
const char * c6::movement::AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() {
    /* XP2 assembly
    0x2357ad0: lea    rax,[rip+0xabb75f]        # 2e13236 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1786>
    0x2357ad7: ret
    */
    throw "TODO: reconstruct 0x2357ad0";
}
// XP2 pending 0x2357ae0
void c6::movement::AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357ae0: ret
    */
    throw "TODO: reconstruct 0x2357ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier
// XP2 pending 0x2433160
c6::combat::AdjustUnitHolyCitiesCombatModifier::~AdjustUnitHolyCitiesCombatModifier() {
    /* XP2 assembly
    0x2433160: push   rbx
    0x2433161: mov    rbx,rdi
    0x2433164: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433169: mov    rdi,rbx
    0x243316c: pop    rbx
    0x243316d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433160";
}
// XP2 pending 0x24bd850
c6::combat::AdjustUnitHolyCitiesCombatModifier::AdjustUnitHolyCitiesCombatModifier() {
    /* XP2 assembly
    0x24bd850: push   rbx
    0x24bd851: mov    rbx,rdi
    0x24bd854: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bd859: mov    rax,QWORD PTR [rip+0x1652710]        # 3b0ff70 <vtable for GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier+0xccad8>
    0x24bd860: add    rax,0x10
    0x24bd864: mov    QWORD PTR [rbx],rax
    0x24bd867: pop    rbx
    0x24bd868: ret
    */
    throw "TODO: reconstruct 0x24bd850";
}
// XP2 pending 0x2358770
const char * c6::combat::AdjustUnitHolyCitiesCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x2358770: lea    rax,[rip+0xb40850]        # 2e98fc7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3897>
    0x2358777: ret
    */
    throw "TODO: reconstruct 0x2358770";
}
// XP2 pending 0x2358780
void c6::combat::AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358780: ret
    */
    throw "TODO: reconstruct 0x2358780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreCliffWalls
// XP2 pending 0x2433180
c6::movement::AdjustUnitIgnoreCliffWalls::~AdjustUnitIgnoreCliffWalls() {
    /* XP2 assembly
    0x2433180: push   rbx
    0x2433181: mov    rbx,rdi
    0x2433184: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433189: mov    rdi,rbx
    0x243318c: pop    rbx
    0x243318d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433180";
}
// XP2 pending 0x24bddb0
c6::movement::AdjustUnitIgnoreCliffWalls::AdjustUnitIgnoreCliffWalls() {
    /* XP2 assembly
    0x24bddb0: push   rbx
    0x24bddb1: mov    rbx,rdi
    0x24bddb4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bddb9: mov    rax,QWORD PTR [rip+0x165b038]        # 3b18df8 <vtable for GameEffects::Effects::AdjustUnitIgnoreCliffWalls+0xd58c0>
    0x24bddc0: add    rax,0x10
    0x24bddc4: mov    QWORD PTR [rbx],rax
    0x24bddc7: pop    rbx
    0x24bddc8: ret
    */
    throw "TODO: reconstruct 0x24bddb0";
}
// XP2 pending 0x2358850
const char * c6::movement::AdjustUnitIgnoreCliffWalls::GetTypeName() {
    /* XP2 assembly
    0x2358850: lea    rax,[rip+0xb4079f]        # 2e98ff6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38c6>
    0x2358857: ret
    */
    throw "TODO: reconstruct 0x2358850";
}
// XP2 pending 0x2358860
void c6::movement::AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358860: ret
    */
    throw "TODO: reconstruct 0x2358860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty
// XP2 pending 0x24385b0
c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::~AdjustUnitIgnoreRangedVsDistrictPenalty() {
    /* XP2 assembly
    0x24385b0: push   rbx
    0x24385b1: mov    rbx,rdi
    0x24385b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385b9: mov    rdi,rbx
    0x24385bc: pop    rbx
    0x24385bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24385b0";
}
// XP2 pending 0x2613340
c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::AdjustUnitIgnoreRangedVsDistrictPenalty() {
    /* XP2 assembly
    0x2613340: push   rbx
    0x2613341: mov    rbx,rdi
    0x2613344: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2613349: mov    rax,QWORD PTR [rip+0x14f37e0]        # 3b06b30 <vtable for GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty+0xa9508>
    0x2613350: add    rax,0x10
    0x2613354: mov    QWORD PTR [rbx],rax
    0x2613357: pop    rbx
    0x2613358: ret
    */
    throw "TODO: reconstruct 0x2613340";
}
// XP2 pending 0x23d7f40
const char * c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() {
    /* XP2 assembly
    0x23d7f40: lea    rax,[rip+0xacbdd9]        # 2ea3d20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5f0>
    0x23d7f47: ret
    */
    throw "TODO: reconstruct 0x23d7f40";
}
// XP2 pending 0x23d7f50
void c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7f50: ret
    */
    throw "TODO: reconstruct 0x23d7f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRivers
// XP2 pending 0x24331c0
c6::movement::AdjustUnitIgnoreRivers::~AdjustUnitIgnoreRivers() {
    /* XP2 assembly
    0x24331c0: push   rbx
    0x24331c1: mov    rbx,rdi
    0x24331c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331c9: mov    rdi,rbx
    0x24331cc: pop    rbx
    0x24331cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24331c0";
}
// XP2 pending 0x24be870
c6::movement::AdjustUnitIgnoreRivers::AdjustUnitIgnoreRivers() {
    /* XP2 assembly
    0x24be870: push   rbx
    0x24be871: mov    rbx,rdi
    0x24be874: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24be879: mov    rax,QWORD PTR [rip+0x164e350]        # 3b0cbd0 <vtable for GameEffects::Effects::AdjustUnitIgnoreRivers+0xc9558>
    0x24be880: add    rax,0x10
    0x24be884: mov    QWORD PTR [rbx],rax
    0x24be887: pop    rbx
    0x24be888: ret
    */
    throw "TODO: reconstruct 0x24be870";
}
// XP2 pending 0x2358a40
const char * c6::movement::AdjustUnitIgnoreRivers::GetTypeName() {
    /* XP2 assembly
    0x2358a40: lea    rax,[rip+0xb406af]        # 2e990f6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c6>
    0x2358a47: ret
    */
    throw "TODO: reconstruct 0x2358a40";
}
// XP2 pending 0x2358a50
void c6::movement::AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358a50: ret
    */
    throw "TODO: reconstruct 0x2358a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreShores
// XP2 pending 0x24331e0
c6::movement::AdjustUnitIgnoreShores::~AdjustUnitIgnoreShores() {
    /* XP2 assembly
    0x24331e0: push   rbx
    0x24331e1: mov    rbx,rdi
    0x24331e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331e9: mov    rdi,rbx
    0x24331ec: pop    rbx
    0x24331ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24331e0";
}
// XP2 pending 0x24bedd0
c6::movement::AdjustUnitIgnoreShores::AdjustUnitIgnoreShores() {
    /* XP2 assembly
    0x24bedd0: push   rbx
    0x24bedd1: mov    rbx,rdi
    0x24bedd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bedd9: mov    rax,QWORD PTR [rip+0x164add8]        # 3b09bb8 <vtable for GameEffects::Effects::AdjustUnitIgnoreShores+0xc64a0>
    0x24bede0: add    rax,0x10
    0x24bede4: mov    QWORD PTR [rbx],rax
    0x24bede7: pop    rbx
    0x24bede8: ret
    */
    throw "TODO: reconstruct 0x24bedd0";
}
// XP2 pending 0x2358b30
const char * c6::movement::AdjustUnitIgnoreShores::GetTypeName() {
    /* XP2 assembly
    0x2358b30: lea    rax,[rip+0xb405e0]        # 2e99117 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39e7>
    0x2358b37: ret
    */
    throw "TODO: reconstruct 0x2358b30";
}
// XP2 pending 0x2358b40
void c6::movement::AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358b40: ret
    */
    throw "TODO: reconstruct 0x2358b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier
// XP2 pending 0x2433310
c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::~AdjustUnitMilitaryPoliciesCombatModifier() {
    /* XP2 assembly
    0x2433310: push   rbx
    0x2433311: mov    rbx,rdi
    0x2433314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433319: mov    rdi,rbx
    0x243331c: pop    rbx
    0x243331d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433310";
}
// XP2 pending 0x24c18e0
c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::AdjustUnitMilitaryPoliciesCombatModifier() {
    /* XP2 assembly
    0x24c18e0: push   rbx
    0x24c18e1: mov    rbx,rdi
    0x24c18e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c18e9: mov    rax,QWORD PTR [rip+0x1652b38]        # 3b14428 <vtable for GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier+0xd0810>
    0x24c18f0: add    rax,0x10
    0x24c18f4: mov    QWORD PTR [rbx],rax
    0x24c18f7: pop    rbx
    0x24c18f8: ret
    */
    throw "TODO: reconstruct 0x24c18e0";
}
// XP2 pending 0x23597f0
const char * c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x23597f0: lea    rax,[rip+0xb3f9fc]        # 2e991f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ac3>
    0x23597f7: ret
    */
    throw "TODO: reconstruct 0x23597f0";
}
// XP2 pending 0x2359800
void c6::combat::AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359800: ret
    */
    throw "TODO: reconstruct 0x2359800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMovement
// XP2 pending 0x2433350
c6::movement::AdjustUnitMovement::~AdjustUnitMovement() {
    /* XP2 assembly
    0x2433350: push   rbx
    0x2433351: mov    rbx,rdi
    0x2433354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433359: mov    rdi,rbx
    0x243335c: pop    rbx
    0x243335d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433350";
}
// XP2 pending 0x24c23a0
c6::movement::AdjustUnitMovement::AdjustUnitMovement() {
    /* XP2 assembly
    0x24c23a0: push   rbx
    0x24c23a1: mov    rbx,rdi
    0x24c23a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c23a9: mov    rax,QWORD PTR [rip+0x16474a0]        # 3b09850 <vtable for GameEffects::Effects::AdjustUnitMovement+0xc5af8>
    0x24c23b0: add    rax,0x10
    0x24c23b4: mov    QWORD PTR [rbx],rax
    0x24c23b7: pop    rbx
    0x24c23b8: ret
    */
    throw "TODO: reconstruct 0x24c23a0";
}
// XP2 pending 0x2359990
const char * c6::movement::AdjustUnitMovement::GetTypeName() {
    /* XP2 assembly
    0x2359990: lea    rax,[rip+0xab991f]        # 2e132b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1806>
    0x2359997: ret
    */
    throw "TODO: reconstruct 0x2359990";
}
// XP2 pending 0x23599a0
void c6::movement::AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23599a0: ret
    */
    throw "TODO: reconstruct 0x23599a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNeighborCombatModifier
// XP2 pending 0x24333c0
c6::combat::AdjustUnitNeighborCombatModifier::~AdjustUnitNeighborCombatModifier() {
    /* XP2 assembly
    0x24333c0: push   rbx
    0x24333c1: mov    rbx,rdi
    0x24333c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24333c9: mov    rdi,rbx
    0x24333cc: pop    rbx
    0x24333cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24333c0";
}
// XP2 pending 0x24c2e60
c6::combat::AdjustUnitNeighborCombatModifier::AdjustUnitNeighborCombatModifier() {
    /* XP2 assembly
    0x24c2e60: push   rbx
    0x24c2e61: mov    rbx,rdi
    0x24c2e64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c2e69: mov    rax,QWORD PTR [rip+0x165ba08]        # 3b1e878 <vtable for GameEffects::Effects::AdjustUnitNeighborCombatModifier+0xda9e0>
    0x24c2e70: add    rax,0x10
    0x24c2e74: mov    QWORD PTR [rbx],rax
    0x24c2e77: pop    rbx
    0x24c2e78: ret
    */
    throw "TODO: reconstruct 0x24c2e60";
}
// XP2 pending 0x2359b50
const char * c6::combat::AdjustUnitNeighborCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x2359b50: lea    rax,[rip+0xb3f704]        # 2e9925b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b2b>
    0x2359b57: ret
    */
    throw "TODO: reconstruct 0x2359b50";
}
// XP2 pending 0x2359b60
void c6::combat::AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359b60: ret
    */
    throw "TODO: reconstruct 0x2359b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoReductionForDamage
// XP2 pending 0x2433430
c6::combat::AdjustUnitNoReductionForDamage::~AdjustUnitNoReductionForDamage() {
    /* XP2 assembly
    0x2433430: push   rbx
    0x2433431: mov    rbx,rdi
    0x2433434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433439: mov    rdi,rbx
    0x243343c: pop    rbx
    0x243343d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433430";
}
// XP2 pending 0x24c3920
c6::combat::AdjustUnitNoReductionForDamage::AdjustUnitNoReductionForDamage() {
    /* XP2 assembly
    0x24c3920: push   rbx
    0x24c3921: mov    rbx,rdi
    0x24c3924: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c3929: mov    rax,QWORD PTR [rip+0x164e028]        # 3b11958 <vtable for GameEffects::Effects::AdjustUnitNoReductionForDamage+0xcd980>
    0x24c3930: add    rax,0x10
    0x24c3934: mov    QWORD PTR [rbx],rax
    0x24c3937: pop    rbx
    0x24c3938: ret
    */
    throw "TODO: reconstruct 0x24c3920";
}
// XP2 pending 0x2359d00
const char * c6::combat::AdjustUnitNoReductionForDamage::GetTypeName() {
    /* XP2 assembly
    0x2359d00: lea    rax,[rip+0xb3f580]        # 2e99287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b57>
    0x2359d07: ret
    */
    throw "TODO: reconstruct 0x2359d00";
}
// XP2 pending 0x2359d10
void c6::combat::AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359d10: ret
    */
    throw "TODO: reconstruct 0x2359d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNumAttacks
// XP2 pending 0x2433450
c6::combat::AdjustUnitNumAttacks::~AdjustUnitNumAttacks() {
    /* XP2 assembly
    0x2433450: push   rbx
    0x2433451: mov    rbx,rdi
    0x2433454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433459: mov    rdi,rbx
    0x243345c: pop    rbx
    0x243345d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433450";
}
// XP2 pending 0x24c3e80
c6::combat::AdjustUnitNumAttacks::AdjustUnitNumAttacks() {
    /* XP2 assembly
    0x24c3e80: push   rbx
    0x24c3e81: mov    rbx,rdi
    0x24c3e84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c3e89: mov    rax,QWORD PTR [rip+0x164c978]        # 3b10808 <vtable for GameEffects::Effects::AdjustUnitNumAttacks+0xcc790>
    0x24c3e90: add    rax,0x10
    0x24c3e94: mov    QWORD PTR [rbx],rax
    0x24c3e97: pop    rbx
    0x24c3e98: ret
    */
    throw "TODO: reconstruct 0x24c3e80";
}
// XP2 pending 0x2359de0
const char * c6::combat::AdjustUnitNumAttacks::GetTypeName() {
    /* XP2 assembly
    0x2359de0: lea    rax,[rip+0xb3f4d3]        # 2e992ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b8a>
    0x2359de7: ret
    */
    throw "TODO: reconstruct 0x2359de0";
}
// XP2 pending 0x2359df0
void c6::combat::AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359df0: ret
    */
    throw "TODO: reconstruct 0x2359df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier
// XP2 pending 0x2433490
c6::combat::AdjustUnitPerLuxuryAttackModifier::~AdjustUnitPerLuxuryAttackModifier() {
    /* XP2 assembly
    0x2433490: push   rbx
    0x2433491: mov    rbx,rdi
    0x2433494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433499: mov    rdi,rbx
    0x243349c: pop    rbx
    0x243349d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433490";
}
// XP2 pending 0x24c4940
c6::combat::AdjustUnitPerLuxuryAttackModifier::AdjustUnitPerLuxuryAttackModifier() {
    /* XP2 assembly
    0x24c4940: push   rbx
    0x24c4941: mov    rbx,rdi
    0x24c4944: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c4949: mov    rax,QWORD PTR [rip+0x164c880]        # 3b111d0 <vtable for GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier+0xcd018>
    0x24c4950: add    rax,0x10
    0x24c4954: mov    QWORD PTR [rbx],rax
    0x24c4957: pop    rbx
    0x24c4958: ret
    */
    throw "TODO: reconstruct 0x24c4940";
}
// XP2 pending 0x2359f70
const char * c6::combat::AdjustUnitPerLuxuryAttackModifier::GetTypeName() {
    /* XP2 assembly
    0x2359f70: lea    rax,[rip+0xb3f37b]        # 2e992f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bc2>
    0x2359f77: ret
    */
    throw "TODO: reconstruct 0x2359f70";
}
// XP2 pending 0x2359f80
void c6::combat::AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359f80: ret
    */
    throw "TODO: reconstruct 0x2359f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus
// XP2 pending 0x2438630
c6::combat::AdjustUnitPerUnusedMovementCombatBonus::~AdjustUnitPerUnusedMovementCombatBonus() {
    /* XP2 assembly
    0x2438630: push   rbx
    0x2438631: mov    rbx,rdi
    0x2438634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438639: mov    rdi,rbx
    0x243863c: pop    rbx
    0x243863d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438630";
}
// XP2 pending 0x26148c0
c6::combat::AdjustUnitPerUnusedMovementCombatBonus::AdjustUnitPerUnusedMovementCombatBonus() {
    /* XP2 assembly
    0x26148c0: push   rbx
    0x26148c1: mov    rbx,rdi
    0x26148c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26148c9: mov    rax,QWORD PTR [rip+0x14f7440]        # 3b0bd10 <vtable for GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus+0xae468>
    0x26148d0: add    rax,0x10
    0x26148d4: mov    QWORD PTR [rbx],rax
    0x26148d7: pop    rbx
    0x26148d8: ret
    */
    throw "TODO: reconstruct 0x26148c0";
}
// XP2 pending 0x23d8300
const char * c6::combat::AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d8300: lea    rax,[rip+0xacbad1]        # 2ea3dd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6a8>
    0x23d8307: ret
    */
    throw "TODO: reconstruct 0x23d8300";
}
// XP2 pending 0x23d8310
void c6::combat::AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8310: ret
    */
    throw "TODO: reconstruct 0x23d8310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPlunderYields
// XP2 pending 0x24334b0
c6::combat::AdjustUnitPlunderYields::~AdjustUnitPlunderYields() {
    /* XP2 assembly
    0x24334b0: push   rbx
    0x24334b1: mov    rbx,rdi
    0x24334b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24334b9: mov    rdi,rbx
    0x24334bc: pop    rbx
    0x24334bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24334b0";
}
// XP2 pending 0x24c4ea0
c6::combat::AdjustUnitPlunderYields::AdjustUnitPlunderYields() {
    /* XP2 assembly
    0x24c4ea0: push   rbx
    0x24c4ea1: mov    rbx,rdi
    0x24c4ea4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c4ea9: mov    rax,QWORD PTR [rip+0x1641c98]        # 3b06b48 <vtable for GameEffects::Effects::AdjustUnitPlunderYields+0xc28f0>
    0x24c4eb0: add    rax,0x10
    0x24c4eb4: mov    QWORD PTR [rbx],rax
    0x24c4eb7: pop    rbx
    0x24c4eb8: ret
    */
    throw "TODO: reconstruct 0x24c4ea0";
}
// XP2 pending 0x235a050
const char * c6::combat::AdjustUnitPlunderYields::GetTypeName() {
    /* XP2 assembly
    0x235a050: lea    rax,[rip+0xb3f2c9]        # 2e99320 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bf0>
    0x235a057: ret
    */
    throw "TODO: reconstruct 0x235a050";
}
// XP2 pending 0x235a060
void c6::combat::AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a060: ret
    */
    throw "TODO: reconstruct 0x235a060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier
// XP2 pending 0x2433730
c6::combat::AdjustUnitStrengthReductionForDamageModifier::~AdjustUnitStrengthReductionForDamageModifier() {
    /* XP2 assembly
    0x2433730: push   rbx
    0x2433731: mov    rbx,rdi
    0x2433734: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433739: mov    rdi,rbx
    0x243373c: pop    rbx
    0x243373d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433730";
}
// XP2 pending 0x24c9b10
c6::combat::AdjustUnitStrengthReductionForDamageModifier::AdjustUnitStrengthReductionForDamageModifier() {
    /* XP2 assembly
    0x24c9b10: push   rbx
    0x24c9b11: mov    rbx,rdi
    0x24c9b14: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c9b19: mov    rax,QWORD PTR [rip+0x16468a8]        # 3b103c8 <vtable for GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier+0xcb8c0>
    0x24c9b20: add    rax,0x10
    0x24c9b24: mov    QWORD PTR [rbx],rax
    0x24c9b27: pop    rbx
    0x24c9b28: ret
    */
    throw "TODO: reconstruct 0x24c9b10";
}
// XP2 pending 0x235b770
const char * c6::combat::AdjustUnitStrengthReductionForDamageModifier::GetTypeName() {
    /* XP2 assembly
    0x235b770: lea    rax,[rip+0xab7c0c]        # 2e13383 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18d3>
    0x235b777: ret
    */
    throw "TODO: reconstruct 0x235b770";
}
// XP2 pending 0x235b780
void c6::combat::AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b780: ret
    */
    throw "TODO: reconstruct 0x235b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWMDProtection
// XP2 pending 0x2433800
c6::combat::AdjustUnitWMDProtection::~AdjustUnitWMDProtection() {
    /* XP2 assembly
    0x2433800: push   rbx
    0x2433801: mov    rbx,rdi
    0x2433804: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433809: mov    rdi,rbx
    0x243380c: pop    rbx
    0x243380d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433800";
}
// XP2 pending 0x24cb620
c6::combat::AdjustUnitWMDProtection::AdjustUnitWMDProtection() {
    /* XP2 assembly
    0x24cb620: push   rbx
    0x24cb621: mov    rbx,rdi
    0x24cb624: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cb629: mov    rax,QWORD PTR [rip+0x1655a00]        # 3b21030 <vtable for GameEffects::Effects::AdjustUnitWMDProtection+0xdc208>
    0x24cb630: add    rax,0x10
    0x24cb634: mov    QWORD PTR [rbx],rax
    0x24cb637: pop    rbx
    0x24cb638: ret
    */
    throw "TODO: reconstruct 0x24cb620";
}
// XP2 pending 0x235bf30
const char * c6::combat::AdjustUnitWMDProtection::GetTypeName() {
    /* XP2 assembly
    0x235bf30: lea    rax,[rip+0xb3d5a3]        # 2e994da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3daa>
    0x235bf37: ret
    */
    throw "TODO: reconstruct 0x235bf30";
}
// XP2 pending 0x235bf40
void c6::combat::AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235bf40: push   r14
    0x235bf42: push   rbx
    0x235bf43: push   rax
    0x235bf44: mov    rbx,rdi
    0x235bf47: lea    rsi,[rip+0xb3d5ae]        # 2e994fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3dcc>
    0x235bf4e: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235bf53: mov    rdi,rbx
    0x235bf56: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x235bf5b: lea    rsi,[rip+0xb3d5b2]        # 2e99514 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3de4>
    0x235bf62: mov    rdi,rbx
    0x235bf65: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235bf6a: lea    rsi,[rip+0xb3d5fb]        # 2e9956c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e3c>
    0x235bf71: mov    rdi,rbx
    0x235bf74: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235bf79: lea    rsi,[rip+0xb3d5f2]        # 2e99572 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e42>
    0x235bf80: mov    rdi,rax
    0x235bf83: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235bf88: lea    r14,[rip+0xc2455d]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235bf8f: mov    rdi,rax
    0x235bf92: mov    rsi,r14
    0x235bf95: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235bf9a: xor    esi,esi
    0x235bf9c: mov    rdi,rax
    0x235bf9f: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x235bfa4: lea    rsi,[rip+0xba8a97]        # 2f04a42 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x502>
    0x235bfab: mov    rdi,rbx
    0x235bfae: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235bfb3: lea    rsi,[rip+0xb3d5fc]        # 2e995b6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e86>
    0x235bfba: mov    rdi,rax
    0x235bfbd: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235bfc2: mov    rdi,rax
    0x235bfc5: mov    rsi,r14
    0x235bfc8: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235bfcd: xor    esi,esi
    0x235bfcf: mov    rdi,rax
    0x235bfd2: add    rsp,0x8
    0x235bfd6: pop    rbx
    0x235bfd7: pop    r14
    0x235bfd9: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x235bf40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWaterProtection
// XP2 pending 0x2433820
c6::combat::AdjustUnitWaterProtection::~AdjustUnitWaterProtection() {
    /* XP2 assembly
    0x2433820: push   rbx
    0x2433821: mov    rbx,rdi
    0x2433824: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433829: mov    rdi,rbx
    0x243382c: pop    rbx
    0x243382d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433820";
}
// XP2 pending 0x24cbb80
c6::combat::AdjustUnitWaterProtection::AdjustUnitWaterProtection() {
    /* XP2 assembly
    0x24cbb80: push   rbx
    0x24cbb81: mov    rbx,rdi
    0x24cbb84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cbb89: mov    rax,QWORD PTR [rip+0x163aa60]        # 3b065f0 <vtable for GameEffects::Effects::AdjustUnitWaterProtection+0xc1728>
    0x24cbb90: add    rax,0x10
    0x24cbb94: mov    QWORD PTR [rbx],rax
    0x24cbb97: pop    rbx
    0x24cbb98: ret
    */
    throw "TODO: reconstruct 0x24cbb80";
}
// XP2 pending 0x235c130
const char * c6::combat::AdjustUnitWaterProtection::GetTypeName() {
    /* XP2 assembly
    0x235c130: lea    rax,[rip+0xb3d4c3]        # 2e995fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3eca>
    0x235c137: ret
    */
    throw "TODO: reconstruct 0x235c130";
}
// XP2 pending 0x235c140
void c6::combat::AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c140: push   rbx
    0x235c141: mov    rbx,rdi
    0x235c144: lea    rsi,[rip+0xb3d4da]        # 2e99625 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ef5>
    0x235c14b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235c150: mov    rdi,rbx
    0x235c153: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x235c158: lea    rsi,[rip+0xb3cf10]        # 2e9906f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x393f>
    0x235c15f: mov    rdi,rbx
    0x235c162: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235c167: lea    rsi,[rip+0xb3d4d1]        # 2e9963f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f0f>
    0x235c16e: mov    rdi,rbx
    0x235c171: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235c176: lea    rsi,[rip+0xb3d4ce]        # 2e9964b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f1b>
    0x235c17d: mov    rdi,rax
    0x235c180: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235c185: lea    rsi,[rip+0xc24360]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235c18c: mov    rdi,rax
    0x235c18f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235c194: xor    esi,esi
    0x235c196: mov    rdi,rax
    0x235c199: pop    rbx
    0x235c19a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x235c140";
}
#endif // XP2 scaffold
