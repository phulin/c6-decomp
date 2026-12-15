#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include <algorithm>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int add(Int left, Int right) {
    return Int(std::uint32_t(left) + std::uint32_t(right));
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

} // namespace Movement

} // namespace Simulation

namespace GameCore::Unit {
namespace {

void remove_class(std::map<std::uint32_t, std::uint8_t>& counts, UnitPromotionClassTypes type) {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(std::uint32_t(type));
    if (!row || counts.empty()) return;
    const auto it = counts.find(row->GetTypeHash());
    if (it != counts.end() && --it->second == 0) counts.erase(it);
}

} // namespace

// Linux XP2 RVA 0x2c240f0
void Instance::AddBypassWallsPromotionClass(UnitPromotionClassTypes type) {
    if (const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(std::uint32_t(type)))
        ++bypass_classes[row->GetTypeHash()];
}

// Linux XP2 RVA 0x2c24160
void Instance::AddEnableWallAttackPromotionClass(UnitPromotionClassTypes type) {
    if (const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(std::uint32_t(type)))
        ++wall_attack_classes[row->GetTypeHash()];
}

// Linux XP2 RVA 0x2c29600
void Instance::RemoveBypassWallsPromotionClass(UnitPromotionClassTypes type) {
    remove_class(bypass_classes, type);
}

// Linux XP2 RVA 0x2c296f0
void Instance::RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes type) {
    remove_class(wall_attack_classes, type);
}

// Linux XP2 RVA 0x2c29160
void Instance::ChangeBonusPointsPerKillStrength(GreatPersonClassTypes personClass, int delta) {
    const auto type = int(personClass);
    if (type >= 0 && type < std::ssize(points_per_strength))
        points_per_strength[type] = Simulation::add(points_per_strength[type], delta);
}

// Linux XP2 RVA 0x2c290d0
void Instance::ChangeBonusPointsPerKill(GreatPersonClassTypes personClass, int delta) {
    const auto type = int(personClass);
    if (type >= 0 && type < std::ssize(points_per_kill)) {
        points_per_kill[type] = Simulation::add(points_per_kill[type], delta);
    }
}

} // namespace GameCore::Unit

namespace Simulation {
namespace RangedOperations {

// Linux XP2 RVA 0x2c296d0
bool Actor::HasAnyBypassWallsPromotionClass() const {
    return !bypass_classes.empty();
}

// Linux XP2 RVA 0x2c297c0
bool Actor::HasAnyEnableWallAttackPromotionClass() const {
    return !wall_attack_classes.empty();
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
    auto& raid = unit.raid;
    raid.bonus = 0;
    actor.post_combat_heal = 0;
    unit.versus_barbarian = 0;
    unit.friendly_territory = 0;
    unit.flanking_percent = 0;
    unit.support_percent = 0;
    actor.bypass_walls = false;
    actor.enable_wall_attack = false;
    actor.cannot_attack = false;
    unit.advanced_pillaging = false;
    move.bypass_combat = false;
    raid.conduct = false;
    unit.no_reduction_for_damage = false;
    raid.capture_combat = false;
    unit.captured_combat_unit_type = -1;
    unit.bonus_attacks = 0;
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
    unit.direct_loyalty_damage = 0;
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

// Linux XP2 RVA 0x2422d60
void MeleeUnit::ChangeBonusAttacks(Int delta) { bonus_attacks = add(bonus_attacks, delta); }

// Linux XP2 RVA 0x2c2c490
Int MeleeUnit::GetBonusAttacks() const { return bonus_attacks; }

// Linux XP2 RVA 0x24224e0
void MeleeUnit::SetAdvancedPillaging(bool value) { advanced_pillaging = value; }

// Linux XP2 RVA 0x2be2480
bool MeleeUnit::GetAdvancedPillaging() const { return advanced_pillaging; }

// Linux XP2 RVA 0x2422660
void SetCaptureCombatUnits(CoastalRaid::Modifiers& raid, bool value) { raid.capture_combat = value; }

// Linux XP2 RVA 0x2422670
void MeleeUnit::SetCapturedCombatUnitType(Int type) { captured_combat_unit_type = type; }

// Linux XP2 RVA 0x24225f0
void MeleeUnit::SetBypassWalls(bool value) { bypass_walls = value; }

// Linux XP2 RVA 0x2422740
void MeleeUnit::SetEnableWallAttack(bool value) { enable_wall_attack = value; }

// Linux XP2 RVA 0x2422610
void MeleeUnit::SetCannotAttack(bool value) { cannot_attack = value; }

// Linux XP2 RVA 0x242cf10
void MeleeUnit::SetIgnoreRangedVsDistrictPenalty(bool value) {
    ignore_district_penalty = value;
}

// Linux XP2 RVA 0x2422900
void MeleeUnit::SetForceRetreat(bool value) { force_retreat = value; }

// Linux XP2 RVA 0x28e0810
bool CanForceRetreat(const RangedOperations::Actor& actor) { return actor.force_retreat; }

// Linux XP2 RVA 0x2c2c4d0
Int MeleeUnit::GetCombatStrengthModifier() const { return combat_modifier; }

// Linux XP2 RVA 0x2c2c4e0
Int GetRangedStrengthModifier(const TurnUnit& turn) { return turn.ranged_modifier; }

// Linux XP2 RVA 0x2422690
void MeleeUnit::ChangeCombatStrengthModifier(Int amount) { combat_modifier = add(combat_modifier, amount); }

// Linux XP2 RVA 0x24226a0
void MeleeUnit::ChangeRangedStrengthModifier(Int amount) { ranged_modifier = add(ranged_modifier, amount); }

// Linux XP2 RVA 0x24226b0
void MeleeUnit::ChangeBombardStrengthModifier(Int delta) {
    bombard_modifier = add(bombard_modifier, delta);
}

// Linux XP2 RVA 0x2c2c4f0
Int MeleeUnit::GetBombardStrengthModifier() const { return bombard_modifier; }

// Linux XP2 RVA 0x24226c0
void MeleeUnit::ChangeAntiAirStrengthModifier(Int delta) {
    anti_air_modifier = add(anti_air_modifier, delta);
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
void MeleeUnit::ChangeWMDFalloutResistance(Int delta) {
    fallout_resistance = add(fallout_resistance, delta);
}

// Linux XP2 RVA 0x24231e0
void MeleeUnit::ChangeWaterDamageResistance(Int delta) {
    water_resistance = add(water_resistance, delta);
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
