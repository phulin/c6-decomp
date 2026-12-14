#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include <algorithm>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int add(Int left, Int right) {
    return Int(std::uint32_t(left) + std::uint32_t(right));
}

Int negate(Int value) {
    return Int(0u - std::uint32_t(value));
}
} // namespace

namespace Movement {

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

} // namespace Movement
} // namespace Simulation

namespace GameCore::Unit {

// Linux XP2 RVA 0x2422cc0
void MovementModifiers::ChangeExtraMoves(Simulation::Int delta) { extra_moves = Simulation::add(extra_moves, delta); }

// Linux XP2 RVA 0x2c2c390
Simulation::Int MovementModifiers::GetExtraMoves() const { return extra_moves; }

// Linux XP2 RVA 0x2422640
void MovementModifiers::ChangeClearTerrainStartMovement(Simulation::Int delta) {
    clear_terrain_bonus = std::max(0, Simulation::add(clear_terrain_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3a0
Simulation::Int MovementModifiers::GetClearTerrainStartMovement() const { return clear_terrain_bonus; }

// Linux XP2 RVA 0x2422960
void MovementModifiers::ChangeFriendlyTerritoryStartMovement(Simulation::Int delta) {
    friendly_bonus = std::max(0, Simulation::add(friendly_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3b0
Simulation::Int MovementModifiers::GetFriendlyTerritoryStartMovement() const { return friendly_bonus; }

// Linux XP2 RVA 0x242ced0
void MovementModifiers::ChangeEnemyTerritoryStartMovement(Simulation::Int delta) {
    enemy_bonus = std::max(0, Simulation::add(enemy_bonus, delta));
}

// Linux XP2 RVA 0x2c2c3c0
Simulation::Int MovementModifiers::GetEnemyTerritoryStartMovement() const { return enemy_bonus; }

} // namespace GameCore::Unit

namespace Simulation {

namespace Movement {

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

} // namespace Movement

namespace RangedOperations {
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

} // namespace RangedOperations

}

namespace GameCore::Unit {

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

} // namespace GameCore::Unit

namespace Simulation {

namespace Combat {

// Linux XP2 RVA 0x24224e0
void SetAdvancedPillaging(UnitPillage::Modifiers& pillage, bool value) { pillage.advanced = value; }

// Linux XP2 RVA 0x2422660
void SetCaptureCombatUnits(CoastalRaid::Modifiers& raid, bool value) { raid.capture_combat = value; }

// Linux XP2 RVA 0x2422670
void MeleeUnit::SetCapturedCombatUnitType(Int type) { captured_combat_unit_type = type; }

// Linux XP2 RVA 0x24225f0
void SetBypassWalls(RangedOperations::Actor& actor, bool value) { actor.bypass_walls = value; }

// Linux XP2 RVA 0x2422740
void SetEnableWallAttack(RangedOperations::Actor& actor, bool value) { actor.enable_wall_attack = value; }

// Linux XP2 RVA 0x2422610
void SetCannotAttack(RangedOperations::Actor& actor, bool value) { actor.cannot_attack = value; }

// Linux XP2 RVA 0x242cf10
void SetIgnoreRangedVsDistrictPenalty(RangedOperations::Actor& actor, bool value) {
    actor.ignore_district_penalty = value;
}

// Linux XP2 RVA 0x2422900
void SetForceRetreat(RangedOperations::Actor& actor, bool value) { actor.force_retreat = value; }

// Linux XP2 RVA 0x28e0810
bool CanForceRetreat(const RangedOperations::Actor& actor) { return actor.force_retreat; }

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
void ChangeAntiAirStrengthModifier(RangedOperations::Actor& actor, Int delta) {
    actor.anti_air_modifier = add(actor.anti_air_modifier, delta);
}

// Linux XP2 RVA 0x2c2c520
Int GetAntiAirStrengthModifier(const RangedOperations::Actor& actor) { return actor.anti_air_modifier; }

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

} // namespace Combat
} // namespace Simulation

// Movement effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23599b0
bool AdjustUnitMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359a30
bool AdjustUnitMovement::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeExtraMoves(amount);
    return true;
}

// Linux XP2 RVA 0x2359a50
bool AdjustUnitMovement::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeExtraMoves(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355c00
bool AdjustUnitClearTerrainStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355c80
bool AdjustUnitClearTerrainStartMovement::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeClearTerrainStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x2355ca0
bool AdjustUnitClearTerrainStartMovement::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeClearTerrainStartMovement(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357af0
bool AdjustUnitFriendlyTerritoryStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357b70
bool AdjustUnitFriendlyTerritoryStartMovement::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeFriendlyTerritoryStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x2357b90
bool AdjustUnitFriendlyTerritoryStartMovement::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeFriendlyTerritoryStartMovement(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d7d90
bool AdjustUnitEnemyTerritoryStartMovement::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7e10
bool AdjustUnitEnemyTerritoryStartMovement::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeEnemyTerritoryStartMovement(amount);
    return true;
}

// Linux XP2 RVA 0x23d7e30
bool AdjustUnitEnemyTerritoryStartMovement::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.ChangeEnemyTerritoryStartMovement(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357060
bool AdjustUnitEnterForeignLands::Initialize(bool enter) {
    enabled = enter;
    return true;
}

// Linux XP2 RVA 0x23570c0
bool AdjustUnitEnterForeignLands::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetEnterForeignLands(enabled);
    return true;
}

// Linux XP2 RVA 0x23570e0
bool AdjustUnitEnterForeignLands::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetEnterForeignLands(!enabled);
    return true;
}

// Linux XP2 RVA 0x2357240
bool AdjustUnitEscortMobility::Initialize(bool escort_mobility) {
    enabled = escort_mobility;
    return true;
}

// Linux XP2 RVA 0x23572a0
bool AdjustUnitEscortMobility::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetEscortMobility(enabled);
    return true;
}

// Linux XP2 RVA 0x23572c0
bool AdjustUnitEscortMobility::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetEscortMobility(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358870
bool AdjustUnitIgnoreCliffWalls::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23588d0
bool AdjustUnitIgnoreCliffWalls::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreCliffs(enabled);
    return true;
}

// Linux XP2 RVA 0x23588f0
bool AdjustUnitIgnoreCliffWalls::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreCliffs(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358a60
bool AdjustUnitIgnoreRivers::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x2358ad0
bool AdjustUnitIgnoreRivers::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreRivers(enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2358b00
bool AdjustUnitIgnoreRivers::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreRivers(!enabled);
    return true;
}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x2358bb0
bool AdjustUnitIgnoreShores::Apply(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreShores(enabled);
    return true;
}

// Linux XP2 RVA 0x2358bd0
bool AdjustUnitIgnoreShores::Remove(Simulation::Movement::Unit& unit) const {
    unit.SetIgnoreShores(!enabled);
    return true;
}

// Linux XP2 RVA 0x2359e00
bool AdjustUnitNumAttacks::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359e80
bool AdjustUnitNumAttacks::Apply(Simulation::Movement::Unit& unit) const {
    unit.ChangeBonusAttacks(amount);
    return true;
}

// Linux XP2 RVA 0x2359ea0
bool AdjustUnitNumAttacks::Remove(Simulation::Movement::Unit& unit) const {
    unit.ChangeBonusAttacks(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23555d0
bool AdjustUnitBarbarianCombat::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355650
bool AdjustUnitBarbarianCombat::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeVersusBarbarian(amount);
    return true;
}

// Linux XP2 RVA 0x2355670
bool AdjustUnitBarbarianCombat::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeVersusBarbarian(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357a10
bool AdjustUnitFriendlyTerritoryCombat::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357a90
bool AdjustUnitFriendlyTerritoryCombat::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeFriendlyTerritoryCombatMod(amount);
    return true;
}

// Linux XP2 RVA 0x2357ab0
bool AdjustUnitFriendlyTerritoryCombat::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeFriendlyTerritoryCombatMod(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2358790
bool AdjustUnitHolyCitiesCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2358810
bool AdjustUnitHolyCitiesCombatModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberHolyCitiesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2358830
bool AdjustUnitHolyCitiesCombatModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberHolyCitiesCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359810
bool AdjustUnitMilitaryPoliciesCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359890
bool AdjustUnitMilitaryPoliciesCombatModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberMilitaryPoliciesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23598b0
bool AdjustUnitMilitaryPoliciesCombatModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberMilitaryPoliciesCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359b70
bool AdjustUnitNeighborCombatModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2359bf0
bool AdjustUnitNeighborCombatModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberNeighborCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2359c10
bool AdjustUnitNeighborCombatModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberNeighborCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359f90
bool AdjustUnitPerLuxuryAttackModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235a010
bool AdjustUnitPerLuxuryAttackModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePerLuxuryAttackModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235a030
bool AdjustUnitPerLuxuryAttackModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePerLuxuryAttackModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235a070
bool AdjustUnitPlunderYields::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235a0f0
bool AdjustUnitPlunderYields::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePlunderYieldModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235a110
bool AdjustUnitPlunderYields::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePlunderYieldModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235b790
bool AdjustUnitStrengthReductionForDamageModifier::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235b810
bool AdjustUnitStrengthReductionForDamageModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeStrengthReductionForDamageModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235b830
bool AdjustUnitStrengthReductionForDamageModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeStrengthReductionForDamageModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235c1a0
bool AdjustUnitWaterProtection::Initialize(std::int32_t water_damage_q8) {
    amount = water_damage_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c220
bool AdjustUnitWaterProtection::Apply(Simulation::TurnUnit& unit) const {
    Simulation::Combat::ChangeWaterDamageResistance(unit, amount);
    return true;
}

// Linux XP2 RVA 0x235c240
bool AdjustUnitWaterProtection::Remove(Simulation::TurnUnit& unit) const {
    Simulation::Combat::ChangeWaterDamageResistance(unit, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd070
bool AdjustAdjacentLevyCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd0f0
bool AdjustAdjacentLevyCombatBonus::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeAdjacentLevyCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cd110
bool AdjustAdjacentLevyCombatBonus::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeAdjacentLevyCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d2380
bool AdjustNumberAlliesCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2400
bool AdjustNumberAlliesCombatBonus::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberAlliesCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2420
bool AdjustNumberAlliesCombatBonus::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeNumberAlliesCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d76f0
bool AdjustUnitAgainstDistrictCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7770
bool AdjustUnitAgainstDistrictCombatBonus::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeCombatBonusAgainstDistrict(amount);
    return true;
}

// Linux XP2 RVA 0x23d7790
bool AdjustUnitAgainstDistrictCombatBonus::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangeCombatBonusAgainstDistrict(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d77d0
bool AdjustUnitAntiAirStrength::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d7850
bool AdjustUnitAntiAirStrength::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::ChangeAntiAirStrengthModifier(unit, amount);
    return true;
}

// Linux XP2 RVA 0x23d7870
bool AdjustUnitAntiAirStrength::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::ChangeAntiAirStrengthModifier(unit, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8320
bool AdjustUnitPerUnusedMovementCombatBonus::Initialize(std::int32_t amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d83a0
bool AdjustUnitPerUnusedMovementCombatBonus::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePerUnusedMovementCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d83c0
bool AdjustUnitPerUnusedMovementCombatBonus::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.ChangePerUnusedMovementCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355280
bool AdjustUnitAdvancedPillaging::Initialize(bool use_advanced_pillaging) {
    enabled = use_advanced_pillaging;
    return true;
}

// Linux XP2 RVA 0x23552e0
bool AdjustUnitAdvancedPillaging::Apply(Simulation::UnitPillage::Modifiers& unit) const {
    Simulation::Combat::SetAdvancedPillaging(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355300
bool AdjustUnitAdvancedPillaging::Remove(Simulation::UnitPillage::Modifiers& unit) const {
    Simulation::Combat::SetAdvancedPillaging(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2355a60
bool AdjustUnitBypassWalls::Initialize(bool enable) {
    enabled = enable;
    return true;
}

// Linux XP2 RVA 0x2355ac0
bool AdjustUnitBypassWalls::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetBypassWalls(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355ae0
bool AdjustUnitBypassWalls::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetBypassWalls(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(bool disable) {
    enabled = disable;
    return true;
}

// Linux XP2 RVA 0x2355b90
bool AdjustUnitCannotAttack::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetCannotAttack(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x2355bb0
bool AdjustUnitCannotAttack::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetCannotAttack(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2356e20
bool AdjustUnitEnableWallAttack::Initialize(bool enable) {
    enabled = enable;
    return true;
}

// Linux XP2 RVA 0x2356e90
bool AdjustUnitEnableWallAttack::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetEnableWallAttack(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2356ec0
bool AdjustUnitEnableWallAttack::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetEnableWallAttack(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2357860
bool AdjustUnitForceRetreat::Initialize(bool force_retreat) {
    enabled = force_retreat;
    return true;
}

// Linux XP2 RVA 0x23578c0
bool AdjustUnitForceRetreat::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetForceRetreat(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x23578e0
bool AdjustUnitForceRetreat::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetForceRetreat(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x2359d20
bool AdjustUnitNoReductionForDamage::Initialize(bool no_reduction) {
    enabled = no_reduction;
    return true;
}

// Linux XP2 RVA 0x2359d90
bool AdjustUnitNoReductionForDamage::Apply(Simulation::Combat::MeleeUnit& unit) const {
    unit.SetNoReductionForDamage(enabled);
    return true;
}

// Linux XP2 RVA 0x2359db0
bool AdjustUnitNoReductionForDamage::Remove(Simulation::Combat::MeleeUnit& unit) const {
    unit.SetNoReductionForDamage(!enabled);
    return true;
}

// Linux XP2 RVA 0x23d7f60
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Initialize(bool ignore) {
    enabled = ignore;
    return true;
}

// Linux XP2 RVA 0x23d7fc0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Apply(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetIgnoreRangedVsDistrictPenalty(unit, enabled);
    return true;
}

// Linux XP2 RVA 0x23d7fe0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Remove(Simulation::RangedOperations::Actor& unit) const {
    Simulation::Combat::SetIgnoreRangedVsDistrictPenalty(unit, !enabled);
    return true;
}

// Linux XP2 RVA 0x235bfe0
bool AdjustUnitWMDProtection::Initialize(Simulation::Int blast_q8, Simulation::Int fallout_q8) {
    blast = blast_q8 >> 8;
    fallout = fallout_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c0b0
bool AdjustUnitWMDProtection::Apply(Simulation::TurnUnit& unit) const {
    unit.health.ChangeWMDBlastResistance(blast);
    Simulation::Combat::ChangeWMDFalloutResistance(unit, fallout);
    return true;
}

// Linux XP2 RVA 0x235c0f0
bool AdjustUnitWMDProtection::Remove(Simulation::TurnUnit& unit) const {
    unit.health.ChangeWMDBlastResistance(Simulation::negate(blast));
    Simulation::Combat::ChangeWMDFalloutResistance(unit, Simulation::negate(fallout));
    return true;
}

// Linux XP2 RVA 0x23a9220
bool AdjustUnitDiploVizCombatModifier::Initialize(Simulation::Int amount_q8, bool delta_with_opponent) {
    amount = amount_q8 >> 8;
    delta = delta_with_opponent;
    return true;
}

// Linux XP2 RVA 0x23a92d0
bool AdjustUnitDiploVizCombatModifier::Apply(Simulation::Combat::MeleeUnit& unit) const {
    if (delta) unit.ChangeHigherDiploVizCombatModifier(amount);
    else unit.ChangeEachDiploVizCombatModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a9310
bool AdjustUnitDiploVizCombatModifier::Remove(Simulation::Combat::MeleeUnit& unit) const {
    if (delta) unit.ChangeHigherDiploVizCombatModifier(Simulation::negate(amount));
    else unit.ChangeEachDiploVizCombatModifier(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355e60
bool AdjustUnitCombatStrength::Initialize(Simulation::Int amount_q8, std::string_view kind) {
    amount = amount_q8 >> 8;
    if (kind == "RANGED") type = Type::ranged;
    else if (kind == "BOMBARD") type = Type::bombard;
    else if (kind == "ANTIAIR") type = Type::anti_air;
    else type = Type::melee;
    return true;
}

void AdjustUnitCombatStrength::change(Simulation::RangedOperations::Actor& actor, Simulation::Int delta) const {
    auto& unit = actor.maintenance.unit;
    switch (type) {
    case Type::melee: unit.ChangeCombatStrengthModifier(delta); break;
    case Type::ranged: unit.ChangeRangedStrengthModifier(delta); break;
    case Type::bombard: unit.health.ChangeBombardStrengthModifier(delta); break;
    case Type::anti_air: Simulation::Combat::ChangeAntiAirStrengthModifier(actor, delta); break;
    case Type::none: break;
    }
}

// Linux XP2 RVA 0x23560a0
bool AdjustUnitCombatStrength::Apply(Simulation::RangedOperations::Actor& actor) const {
    change(actor, amount);
    return true;
}

// Linux XP2 RVA 0x2356120
bool AdjustUnitCombatStrength::Remove(Simulation::RangedOperations::Actor& actor) const {
    change(actor, Simulation::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Unit {

// XP2 pending 0x2c2c780
AutoVariableString CombatModifiers::toString() const {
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
    ::xp2::unimplemented(0x2c2c780);
}

} // namespace GameCore::Unit

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd050
const char* AdjustAdjacentLevyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_LEVIED_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e3920
void AdjustAdjacentLevyCombatBonus::Construct() {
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
    ::xp2::unimplemented(0x25e3920);
}

// Linux XP2 RVA 0x23d2360
const char* AdjustNumberAlliesCombatBonus::GetTypeName() { return "EFFECT_ADJUST_NUMBER_ALLIES_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d2370
void AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f9970
void AdjustNumberAlliesCombatBonus::Construct() {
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
    ::xp2::unimplemented(0x25f9970);
}

// Linux XP2 RVA 0x2355260
const char* AdjustUnitAdvancedPillaging::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_PILLAGING"; }

// Linux XP2 RVA 0x2355270
void AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b0120
void AdjustUnitAdvancedPillaging::Construct() {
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
    ::xp2::unimplemented(0x24b0120);
}

// Linux XP2 RVA 0x23d76d0
const char* AdjustUnitAgainstDistrictCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_AGAINST_DISTRICT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d76e0
void AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26102e0
void AdjustUnitAgainstDistrictCombatBonus::Construct() {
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
    ::xp2::unimplemented(0x26102e0);
}

// Linux XP2 RVA 0x23d77b0
const char* AdjustUnitAntiAirStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_ANTI_AIR_STRENGTH"; }

// Linux XP2 RVA 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2610840
void AdjustUnitAntiAirStrength::Construct() {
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
    ::xp2::unimplemented(0x2610840);
}

// Linux XP2 RVA 0x23555b0
const char* AdjustUnitBarbarianCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT"; }

// Linux XP2 RVA 0x23555c0
void AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b16a0
void AdjustUnitBarbarianCombat::Construct() {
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
    ::xp2::unimplemented(0x24b16a0);
}

// Linux XP2 RVA 0x2355a40
const char* AdjustUnitBypassWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS"; }

// Linux XP2 RVA 0x2355a50
void AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b26c0
void AdjustUnitBypassWalls::Construct() {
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
    ::xp2::unimplemented(0x24b26c0);
}

// Linux XP2 RVA 0x2355b10
const char* AdjustUnitCannotAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_CANNOT_ATTACK"; }

// Linux XP2 RVA 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b2c20
void AdjustUnitCannotAttack::Construct() {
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
    ::xp2::unimplemented(0x24b2c20);
}

// Linux XP2 RVA 0x2355be0
const char* AdjustUnitClearTerrainStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT"; }

// Linux XP2 RVA 0x2355bf0
void AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b3180
void AdjustUnitClearTerrainStartMovement::Construct() {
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
    ::xp2::unimplemented(0x24b3180);
}

// Linux XP2 RVA 0x2355e40
const char* AdjustUnitCombatStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_STRENGTH"; }

// Linux XP2 RVA 0x2355e50
void AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b3c40
void AdjustUnitCombatStrength::Construct() {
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
    ::xp2::unimplemented(0x24b3c40);
}

// Linux XP2 RVA 0x23a9200
const char* AdjustUnitDiploVizCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIPLO_VISIBILITY_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2594320
void AdjustUnitDiploVizCombatModifier::Construct() {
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
    ::xp2::unimplemented(0x2594320);
}

// Linux XP2 RVA 0x2356e00
const char* AdjustUnitEnableWallAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK"; }

// Linux XP2 RVA 0x2356e10
void AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b5760
void AdjustUnitEnableWallAttack::Construct() {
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
    ::xp2::unimplemented(0x24b5760);
}

// Linux XP2 RVA 0x23d7d70
const char* AdjustUnitEnemyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENEMY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x23d7d80
void AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2612880
void AdjustUnitEnemyTerritoryStartMovement::Construct() {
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
    ::xp2::unimplemented(0x2612880);
}

// Linux XP2 RVA 0x2357040
const char* AdjustUnitEnterForeignLands::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENTER_FOREIGN_LANDS"; }

// Linux XP2 RVA 0x2357050
void AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b6770
void AdjustUnitEnterForeignLands::Construct() {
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
    ::xp2::unimplemented(0x24b6770);
}

// Linux XP2 RVA 0x2357220
const char* AdjustUnitEscortMobility::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCORT_MOBILITY"; }

// Linux XP2 RVA 0x2357230
void AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b7230
void AdjustUnitEscortMobility::Construct() {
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
    ::xp2::unimplemented(0x24b7230);
}

// Linux XP2 RVA 0x2357840
const char* AdjustUnitForceRetreat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FORCE_RETREAT"; }

// Linux XP2 RVA 0x2357850
void AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b97d0
void AdjustUnitForceRetreat::Construct() {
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
    ::xp2::unimplemented(0x24b97d0);
}

// Linux XP2 RVA 0x23579f0
const char* AdjustUnitFriendlyTerritoryCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_COMBAT"; }

// Linux XP2 RVA 0x2357a00
void AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ba290
void AdjustUnitFriendlyTerritoryCombat::Construct() {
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
    ::xp2::unimplemented(0x24ba290);
}

// Linux XP2 RVA 0x2357ad0
const char* AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x2357ae0
void AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ba7f0
void AdjustUnitFriendlyTerritoryStartMovement::Construct() {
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
    ::xp2::unimplemented(0x24ba7f0);
}

// Linux XP2 RVA 0x2358770
const char* AdjustUnitHolyCitiesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_HOLY_CITIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bd850
void AdjustUnitHolyCitiesCombatModifier::Construct() {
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
    ::xp2::unimplemented(0x24bd850);
}

// Linux XP2 RVA 0x2358850
const char* AdjustUnitIgnoreCliffWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS"; }

// Linux XP2 RVA 0x2358860
void AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bddb0
void AdjustUnitIgnoreCliffWalls::Construct() {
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
    ::xp2::unimplemented(0x24bddb0);
}

// Linux XP2 RVA 0x23d7f40
const char* AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RANGED_VS_DISTRICT_PENALTY"; }

// Linux XP2 RVA 0x23d7f50
void AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2613340
void AdjustUnitIgnoreRangedVsDistrictPenalty::Construct() {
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
    ::xp2::unimplemented(0x2613340);
}

// Linux XP2 RVA 0x2358a40
const char* AdjustUnitIgnoreRivers::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RIVERS"; }

// Linux XP2 RVA 0x2358a50
void AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24be870
void AdjustUnitIgnoreRivers::Construct() {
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
    ::xp2::unimplemented(0x24be870);
}

// Linux XP2 RVA 0x2358b30
const char* AdjustUnitIgnoreShores::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_SHORES"; }

// Linux XP2 RVA 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bedd0
void AdjustUnitIgnoreShores::Construct() {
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
    ::xp2::unimplemented(0x24bedd0);
}

// Linux XP2 RVA 0x23597f0
const char* AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_POLICIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359800
void AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c18e0
void AdjustUnitMilitaryPoliciesCombatModifier::Construct() {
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
    ::xp2::unimplemented(0x24c18e0);
}

// Linux XP2 RVA 0x2359990
const char* AdjustUnitMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c23a0
void AdjustUnitMovement::Construct() {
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
    ::xp2::unimplemented(0x24c23a0);
}

// Linux XP2 RVA 0x2359b50
const char* AdjustUnitNeighborCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_NEIGHBOR_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359b60
void AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c2e60
void AdjustUnitNeighborCombatModifier::Construct() {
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
    ::xp2::unimplemented(0x24c2e60);
}

// Linux XP2 RVA 0x2359d00
const char* AdjustUnitNoReductionForDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_REDUCTION_DAMAGE"; }

// Linux XP2 RVA 0x2359d10
void AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c3920
void AdjustUnitNoReductionForDamage::Construct() {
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
    ::xp2::unimplemented(0x24c3920);
}

// Linux XP2 RVA 0x2359de0
const char* AdjustUnitNumAttacks::GetTypeName() { return "EFFECT_ADJUST_UNIT_NUM_ATTACKS"; }

// Linux XP2 RVA 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c3e80
void AdjustUnitNumAttacks::Construct() {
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
    ::xp2::unimplemented(0x24c3e80);
}

// Linux XP2 RVA 0x2359f70
const char* AdjustUnitPerLuxuryAttackModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_LUXURY_ATTACK_MODIFIER"; }

// Linux XP2 RVA 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c4940
void AdjustUnitPerLuxuryAttackModifier::Construct() {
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
    ::xp2::unimplemented(0x24c4940);
}

// Linux XP2 RVA 0x23d8300
const char* AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_UNUSED_MOVEMENT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d8310
void AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26148c0
void AdjustUnitPerUnusedMovementCombatBonus::Construct() {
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
    ::xp2::unimplemented(0x26148c0);
}

// Linux XP2 RVA 0x235a050
const char* AdjustUnitPlunderYields::GetTypeName() { return "EFFECT_ADJUST_UNIT_PLUNDER_YIELDS"; }

// Linux XP2 RVA 0x235a060
void AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c4ea0
void AdjustUnitPlunderYields::Construct() {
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
    ::xp2::unimplemented(0x24c4ea0);
}

// Linux XP2 RVA 0x235b770
const char* AdjustUnitStrengthReductionForDamageModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"; }

// Linux XP2 RVA 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c9b10
void AdjustUnitStrengthReductionForDamageModifier::Construct() {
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
    ::xp2::unimplemented(0x24c9b10);
}

// Linux XP2 RVA 0x235bf30
const char* AdjustUnitWMDProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WMD_PROTECTION"; }

// Linux XP2 RVA 0x235bf40
void AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustUnitWMDProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to WMD detonations and subsequent fallout");
    info.Argument("Blast")
        .Description("The integer percent value of resistance to damage from a WMD blast.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("Fallout")
        .Description("The integer percent value of resistance to damage from WMD fallout.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x24cb620
void AdjustUnitWMDProtection::Construct() {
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
    ::xp2::unimplemented(0x24cb620);
}

// Linux XP2 RVA 0x235c130
const char* AdjustUnitWaterProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WATER_DAMAGE_PROTECTION"; }

// Linux XP2 RVA 0x235c140
void AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustUnitWaterProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to water damage");
    info.Argument("WaterDamage")
        .Description("The integer percent value of resistance to damage from water")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x24cbb80
void AdjustUnitWaterProtection::Construct() {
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
    ::xp2::unimplemented(0x24cbb80);
}

} // namespace GameEffects::Effects
