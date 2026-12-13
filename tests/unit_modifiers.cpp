#include "c6/combat_effects.hpp"
#include "c6/unit_modifiers.hpp"
#include "c6/great_effects.hpp"
#include "c6/unit_state.hpp"

#include "c6/coastal_raid.hpp"
#include "c6/combat_strength.hpp"
#include "c6/espionage.hpp"
#include "c6/policies.hpp"
#include "c6/random.hpp"
#include "c6/ranged_operations.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::combat;
using Int = std::int32_t;
constexpr Int high = std::numeric_limits<Int>::max();
constexpr Int low = std::numeric_limits<Int>::min();

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : skip_turn::Effects {
    Random random;
    initialization::StartingUnit unit{0, 0, 7};
    MeleeUnit& health = unit.health;
    movement::Unit move;
    skip_turn::Context context{};
    skip_turn::Manager manager{move, unit.operations, nullptr, context, *this};
    TurnUnit turn{move, health, unit.operations};
    UnitMaintenance maintenance{turn};
    PlayerPromotions promotions{random, 5, {}, {}};
    bool promote = false, notice = false;
    UnitExperience xp{unit, health, promotions, promote, notice};
    ranged_operations::Actor actor{manager, maintenance, {xp}};
    coastal_raid::Modifiers raid;
    unit_pillage::Modifiers pillage;
    CombatModifiers modifiers{actor, raid, pillage};

    std::optional<bool> CanStartOperation(Int, Int, Int) override { throw std::logic_error("operation"); }
    void Send(Int, movement::Id, skip_turn::Event) override { throw std::logic_error("send"); }
    void ProcessPending() override { throw std::logic_error("pending"); }
    void UpdateEndTurnBlockingState(Int) override { throw std::logic_error("blocking"); }
};

void movement_state() {
    using namespace c6::movement;
    Unit unit;
    auto& m = unit.modifiers;
    unit.base_moves = 3;
    unit.remaining_q8 = 123;
    m.embarked_base = 4;
    m.embarked_bonus = 5;
    m.diplomatic_bonus = 1;
    m.plot_cost = 1;
    m.territory = movement::Territory::friendly;
    m.ChangeExtraMoves(-2);
    m.ChangeClearTerrainStartMovement(-1);
    m.ChangeFriendlyTerritoryStartMovement(-2);
    m.ChangeEnemyTerritoryStartMovement(-3);
    check(m.GetExtraMoves() == -2 && !m.GetClearTerrainStartMovement()
        && !m.GetFriendlyTerritoryStartMovement() && !m.GetEnemyTerritoryStartMovement(),
        "only the conditional movement bonuses have a floor");
    m.ChangeClearTerrainStartMovement(2);
    m.ChangeFriendlyTerritoryStartMovement(3);
    m.ChangeEnemyTerritoryStartMovement(4);
    check(m.GetClearTerrainStartMovement() == 2 && m.GetFriendlyTerritoryStartMovement() == 3
        && m.GetEnemyTerritoryStartMovement() == 4 && unit.GetMaxMoves() == 7, "friendly and clear");
    m.territory = movement::Territory::enemy;
    check(unit.GetMaxMoves() == 8, "enemy and clear");
    m.ChangeClearTerrainStartMovement(high);
    m.ChangeFriendlyTerritoryStartMovement(high);
    m.ChangeEnemyTerritoryStartMovement(high);
    m.ChangeExtraMoves(low);
    check(!m.GetClearTerrainStartMovement() && !m.GetFriendlyTerritoryStartMovement()
        && !m.GetEnemyTerritoryStartMovement() && m.GetExtraMoves() == high - 1, "wrap before floor");

    m.ChangeClearTerrainStartMovement(2);
    m.ChangeFriendlyTerritoryStartMovement(3);
    m.ChangeEnemyTerritoryStartMovement(4);
    m.SetCanParadrop(true);
    m.SetJumpRange(8);
    m.ChangeDirectLoyaltyDamage(7);
    unit.ChangeBonusAttacks(9);
    unit.SetEnterForeignLands(true);
    unit.SetEscortMobility(true);
    unit.SetIgnoreRivers(true);
    unit.SetIgnoreCliffs(true);
    unit.SetIgnoreShores(true);
    check(unit.IsEnterForeignLands() && unit.HasEscortMobility() && unit.CanIgnoreRivers()
        && unit.CanIgnoreCliffs() && unit.CanIgnoreShores(), "movement flags set");
    unit.ResetMovementModifiers();
    check(!unit.IsEnterForeignLands() && !unit.HasEscortMobility() && !unit.CanIgnoreRivers()
        && !unit.CanIgnoreCliffs() && !unit.CanIgnoreShores() && !m.CanParadrop(), "movement flags reset");
    check(!m.GetExtraMoves() && !m.GetClearTerrainStartMovement() && !m.GetFriendlyTerritoryStartMovement()
        && !m.GetEnemyTerritoryStartMovement() && !m.GetJumpRange(), "movement amounts reset");
    check(m.GetDirectLoyaltyDamage() == 7 && unit.GetBonusAttacks() == 9 && unit.remaining_q8 == 123
        && m.embarked_base == 4 && m.embarked_bonus == 5 && m.plot_cost == 1
        && m.territory == movement::Territory::enemy && unit.GetMaxMoves() == 4, "unrelated inputs survive");
}

void attack_state() {
    Fixture f;
    auto& a = f.actor;
    f.unit.SetCanAttackAfterMoving(true);
    check(a.GetCanAttackAfterMoving(), "roster setter reaches the active ranged actor");
    f.unit.SetCanAttackAfterMoving(false);
    check(!a.GetCanAttackAfterMoving(), "no override or movement bonus");
    f.move.SetCanMoveAfterAttacking(3);
    f.move.SetCanMoveAfterAttacking(-2);
    check(a.GetCanMoveAfterAttacking() && f.move.move_after_attacking == 1, "additive move allowance");
    f.move.SetCanMoveAfterAttacking(-2);
    check(!a.GetCanMoveAfterAttacking() && !f.move.move_after_attacking, "negative count floors at zero");
    f.move.SetCanMoveAfterAttacking(high);
    f.move.SetCanMoveAfterAttacking(1);
    check(!f.move.move_after_attacking, "wrap before floor");
    unit_state::AttackRangeModifiers modifiers{f.unit};
    f.unit.range = 3;
    modifiers.Reset();
    check(a.GetRange() == 0, "range reset");
    modifiers.ChangeAttackRange(-1);
    check(a.GetRange() == -1, "range has no floor");
    f.unit.ChangeAttackRange(low);
    check(a.GetRange() == high, "unit delegates wrapping range addition");

    a.points_per_kill = {7, low};
    a.points_per_strength = {9, 11};
    a.ChangeBonusPointsPerKill(-1, 4);
    a.ChangeBonusPointsPerKill(2, 4);
    a.ChangeBonusPointsPerKill(1, -1);
    check(a.GetBonusPointsPerKill(0) == 7 && a.GetBonusPointsPerKill(1) == high &&
          a.GetBonusPointsPerKillStrength(1) == 11, "bounded class changes preserve strength points");
}

void kill_bonuses() {
    Fixture f;
    auto& a = f.actor;
    a.points_per_kill = {0, 7};
    a.points_per_strength = {1, high};
    a.ChangeBonusPointsPerKillStrength(-1, 3);
    a.ChangeBonusPointsPerKillStrength(2, 3);
    a.ChangeBonusPointsPerKillStrength(1, 1);
    check(a.points_per_strength == std::vector<Int>{1, low}, "bounded, wrapping kill strength change");
    great_people::AdjustUnitGreatPeoplePointsPerKill flat;
    great_people::AdjustUnitGreatPeoplePointsPerKillStrength strength;
    check(!flat.Initialize() && !strength.Initialize() && flat.Apply(nullptr) && flat.Remove(nullptr) &&
          strength.Apply(nullptr) && strength.Remove(nullptr), "missing class and null units");
    check(flat.Initialize(1, 511) && flat.Apply(&a) && a.GetBonusPointsPerKill(1) == 8 &&
          strength.Initialize(1, -1) && strength.Apply(&a) && a.GetBonusPointsPerKillStrength(1) == high,
          "flat and strength amounts from floored Q8 values");
    check(flat.Remove(&a) && strength.Remove(&a) && a.GetBonusPointsPerKill(1) == 7 &&
          a.GetBonusPointsPerKillStrength(1) == low, "independent removals");
}

void range_and_walls() {
    Fixture f;
    auto& a = f.actor;
    AdjustUnitAttackRange range;
    f.unit.range = low;
    check(range.Initialize(-257) && range.Apply(f.unit) && a.GetRange() == high - 1 &&
          range.Remove(f.unit) && a.GetRange() == low && range.Initialize() && !range.amount,
          "attack range floors the Q8 amount and wraps both writes");

    const ranged_operations::PromotionClasses classes{{0xf0001234, 0x10002}};
    AdjustUnitBypassWallsPromotionClass bypass;
    AdjustUnitEnableWallAttackPromotionClass attack;
    check(bypass.Initialize() && attack.Initialize() && bypass.Apply(a, classes) && attack.Apply(a, classes) &&
          !a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "missing promotion classes have no effect");
    check(bypass.Initialize(1) && attack.Initialize(0) && bypass.Apply(a, classes) &&
          attack.Apply(a, classes) && bypass.Apply(a, classes) && attack.Apply(a, classes) &&
          bypass.Remove(a, classes) && attack.Remove(a, classes) &&
          a.HasBypassWallsPromotionClass(0x10002, classes) && a.HasEnableWallAttackPromotionClass(0, classes) &&
          !a.IsBypassWalls() && !a.IsEnableWallAttack(), "class counters stack independently of flags");
    check(bypass.Remove(a, classes) && attack.Remove(a, classes) &&
          !a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "last grant removed");
}

void wall_classes() {
    Fixture f;
    auto& a = f.actor;
    const ranged_operations::PromotionClasses classes{{0xf0001234, 0x10002}};
    a.AddBypassWallsPromotionClass(9, classes);
    a.AddEnableWallAttackPromotionClass(9, classes);
    check(!a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "unknown classes ignored");
    a.AddBypassWallsPromotionClass(0, classes);
    a.AddBypassWallsPromotionClass(0xf0001234, classes);
    a.AddEnableWallAttackPromotionClass(1, classes);
    a.AddEnableWallAttackPromotionClass(0x10002, classes);
    check(a.bypass_classes.at(0xf0001234) == 2 && a.wall_attack_classes.at(0x10002) == 2 &&
          a.HasAnyBypassWallsPromotionClass() && a.HasAnyEnableWallAttackPromotionClass(),
          "index and hash share each count");
    a.RemoveBypassWallsPromotionClass(0, classes);
    a.RemoveEnableWallAttackPromotionClass(0x10002, classes);
    a.RemoveBypassWallsPromotionClass(9, classes);
    a.RemoveEnableWallAttackPromotionClass(0, classes);
    check(a.HasBypassWallsPromotionClass(0, classes) && a.HasEnableWallAttackPromotionClass(1, classes),
          "partial removals retain both classes");
    a.RemoveBypassWallsPromotionClass(0xf0001234, classes);
    a.RemoveEnableWallAttackPromotionClass(1, classes);
    check(!a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "last removal erases the key");

    for (int i = 0; i < 256; ++i) {
        a.AddBypassWallsPromotionClass(0, classes);
        a.AddEnableWallAttackPromotionClass(1, classes);
    }
    check(a.bypass_classes.at(0xf0001234) == 0 && a.wall_attack_classes.at(0x10002) == 0 &&
          a.HasAnyBypassWallsPromotionClass() && a.HasAnyEnableWallAttackPromotionClass(),
          "wrapping byte increment retains zero keys");
    a.RemoveBypassWallsPromotionClass(0, classes);
    a.RemoveEnableWallAttackPromotionClass(1, classes);
    check(a.bypass_classes.at(0xf0001234) == 255 && a.wall_attack_classes.at(0x10002) == 255,
          "zero count decrements to 255");
}

void combat_state() {
    Fixture f;
    auto& h = f.health;
    auto& a = f.actor;
    auto& u = f.move;
    auto& turn = f.turn;
    h.combat = 20;
    h.damage = 23;
    h.anti_air_combat = 30;
    h.alliances = 3;
    u.remaining_q8 = 256;
    u.attacks_remaining = 2;
    u.SetIgnoreShores(true);
    u.modifiers.ChangeExtraMoves(1);
    u.modifiers.ChangeDirectLoyaltyDamage(3);
    f.pillage.heal = 8;
    a.attack_after_moving = true;

    u.ChangeBonusAttacks(high);
    u.ChangeBonusAttacks(1);
    check(u.GetBonusAttacks() == low && u.GetMaxNumAttacks() == low + 1, "bonus attacks wrap");
    turn.ChangeCombatStrengthModifier(4);
    turn.ChangeRangedStrengthModifier(-5);
    h.ChangeBombardStrengthModifier(6);
    ChangeAntiAirStrengthModifier(a, 7);
    check(h.GetCombatStrengthModifier() == 4 && h.GetCombat() == 24 && GetRangedStrengthModifier(turn) == -5
        && h.GetBombardStrengthModifier() == 6 && GetAntiAirStrengthModifier(a) == 7
        && a.GetAntiAirCombat() == 37, "four independent strength modifiers");

    h.ChangeVersusBarbarian(-2);
    h.ChangeFriendlyTerritoryCombatMod(3);
    h.ChangeFlankingBonusModifier(4);
    h.ChangeSupportBonusModifier(-5);
    h.ChangePerLuxuryAttackModifier(6);
    h.ChangePlunderYieldModifier(high);
    h.ChangePlunderYieldModifier(2);
    h.ChangeAdjacentLevyCombatModifier(8);
    h.ChangeNumberAlliesCombatModifier(9);
    h.ChangePerUnusedMovementCombatModifier(10);
    h.ChangeCombatBonusAgainstDistrict(11);
    h.ChangeNumberHolyCitiesCombatModifier(12);
    h.ChangeNumberMilitaryPoliciesCombatModifier(-13);
    h.ChangeNumberNeighborCombatModifier(14);
    h.ChangeWMDBlastResistance(130);
    ChangeWMDFalloutResistance(turn, -200);
    ChangeWaterDamageResistance(turn, 300);
    check(h.GetVersusBarbarian() == -2 && h.GetFriendlyTerritoryCombatMod() == 3
        && h.GetFlankingBonusModifier() == 4 && h.GetSupportBonusModifier() == -5
        && h.GetPerLuxuryAttackModifier() == 6 && h.GetPlunderYieldModifier() == low + 1,
        "combat counters are independent and signed");
    check(h.GetAdjacentLevyCombatModifier() == 8 && h.GetNumberAlliesCombatModifier() == 9
        && h.GetPerUnusedMovementCombatModifier() == 10 && h.GetCombatBonusAgainstDistrict() == 11
        && h.GetNumberHolyCitiesCombatModifier() == 12 && h.GetNumberMilitaryPoliciesCombatModifier() == -13
        && h.GetNumberNeighborCombatModifier() == 14, "conditional bonuses");
    check(h.GetWMDBlastResistance() == 130 && turn.GetWMDFalloutResistance() == -200
        && turn.GetWaterDamageResistance() == 300, "resistance counters are unbounded");
    h.ChangeStrengthReductionForDamageModifier(102);
    h.ChangeHigherDiploVizCombatModifier(101);
    h.ChangeEachDiploVizCombatModifier(100);
    check(h.GetStrengthReductionForDamageModifier() == 100 && h.GetHigherDiploVizCombatModifier() == 100
        && h.GetEachDiploVizCombatModifier() == 100, "percent caps");
    h.ChangeStrengthReductionForDamageModifier(high);
    h.ChangeHigherDiploVizCombatModifier(-101);
    h.ChangeEachDiploVizCombatModifier(high);
    check(!h.GetStrengthReductionForDamageModifier() && !h.GetHigherDiploVizCombatModifier()
        && !h.GetEachDiploVizCombatModifier(), "percent floor after addition");
    h.ChangeStrengthReductionForDamageModifier(12);
    h.ChangeHigherDiploVizCombatModifier(13);
    h.ChangeEachDiploVizCombatModifier(14);
    check(h.GetStrengthReductionForDamageModifier() == 12 && h.GetHigherDiploVizCombatModifier() == 13
        && h.GetEachDiploVizCombatModifier() == 14, "independent percentages");

    h.SetCapturedCombatUnitType(17);
    h.SetNoReductionForDamage(true);
    SetForceRetreat(a, true);
    SetIgnoreRangedVsDistrictPenalty(a, true);
    SetCannotAttack(a, true);
    SetBypassWalls(a, true);
    SetEnableWallAttack(a, true);
    SetCaptureCombatUnits(f.raid, true);
    SetAdvancedPillaging(f.pillage, true);
    check(h.captured_combat_unit_type == 17 && h.IsNoReductionForDamage() && CanForceRetreat(a)
        && a.GetIgnoreRangedVsDistrictPenalty() && a.IsCannotAttack() && a.IsBypassWalls()
        && a.IsEnableWallAttack() && f.raid.CanCaptureCombatUnits() && f.pillage.GetAdvancedPillaging(),
        "flags visible through original owners");
    f.maintenance.SetFuelStrengthReductionModifier(4);
    f.raid.SetConductRaid(true);
    f.raid.ChangeRaidBonus(7);
    f.raid.ChangeAdvancedCoastalRaid(1);
    a.post_combat_heal = 2;
    u.bypass_combat = u.fight_while_embarked = h.can_fight_embarked = true;
    f.modifiers.Reset();
    check(!h.GetVersusBarbarian() && !h.GetFriendlyTerritoryCombatMod() && !h.GetFlankingBonusModifier()
        && !h.GetSupportBonusModifier() && !h.GetPerLuxuryAttackModifier() && !h.GetPlunderYieldModifier()
        && !f.raid.GetRaidBonus() && !a.GetPostCombatHeal() && h.captured_combat_unit_type == -1
        && !u.GetBonusAttacks(), "reset ordinary bonuses and capture sentinel");
    check(!a.IsBypassWalls() && !a.IsEnableWallAttack() && !a.IsCannotAttack()
        && !f.pillage.GetAdvancedPillaging() && !u.bypass_combat && !f.raid.CanConductRaid()
        && !h.IsNoReductionForDamage() && !f.raid.CanCaptureCombatUnits() && !CanForceRetreat(a)
        && !a.GetIgnoreRangedVsDistrictPenalty() && !u.fight_while_embarked && !h.can_fight_embarked,
        "reset combat flags");
    check(!h.GetStrengthReductionForDamageModifier() && !h.GetHigherDiploVizCombatModifier()
        && !h.GetEachDiploVizCombatModifier() && !h.GetAdjacentLevyCombatModifier()
        && !h.GetNumberAlliesCombatModifier() && !f.maintenance.GetFuelStrengthReductionModifier()
        && !h.GetPerUnusedMovementCombatModifier() && !f.raid.GetAdvancedCoastalRaid()
        && !h.GetCombatBonusAgainstDistrict() && !h.GetWMDBlastResistance()
        && !turn.GetWMDFalloutResistance() && !turn.GetWaterDamageResistance(), "reset conditional bonuses");
    check(!h.GetNumberHolyCitiesCombatModifier() && !h.GetNumberMilitaryPoliciesCombatModifier()
        && !h.GetNumberNeighborCombatModifier() && !u.modifiers.GetDirectLoyaltyDamage()
        && !h.GetCombatStrengthModifier() && !GetRangedStrengthModifier(turn)
        && !h.GetBombardStrengthModifier() && !GetAntiAirStrengthModifier(a), "reset counters and strengths");
    check(h.GetCombat() == 20 && h.damage == 23 && h.alliances == 3 && a.GetAntiAirCombat() == 30
        && u.remaining_q8 == 256 && u.GetAttacksRemaining() == 2 && u.CanIgnoreShores()
        && u.modifiers.GetExtraMoves() == 1 && f.pillage.heal == 8 && a.attack_after_moving
        && !f.random.GetCallCount(), "combat reset preserves inputs, movement and unrelated abilities");
}

template<class Effect, class Unit, class Read>
void amount_effect(Unit& unit, Read read, const char* why) {
    Effect effect;
    check(effect.Initialize(-257) && effect.amount == -2, why);
    check(effect.Initialize() && effect.amount == 0 && effect.Apply(unit) && read() == 0, why);
    check(effect.Initialize(3 * 256 + 255) && effect.amount == 3 && effect.Apply(unit) && read() == 3, why);
    check(effect.Apply(unit) && read() == 6 && effect.Remove(unit) && read() == 3, why);
    check(effect.Remove(unit) && read() == 0, why);
}

template<class Effect, class Unit, class Read>
void flag_effect(Unit& unit, Read read, const char* why, bool default_value = false) {
    Effect effect;
    check(effect.Initialize() && effect.Apply(unit) && read() == default_value, why);
    check(effect.Remove(unit) && read() != default_value, why);
    check(effect.Initialize(false) && effect.Apply(unit) && !read() && effect.Remove(unit) && read(), why);
    check(effect.Initialize(true) && effect.Apply(unit) && read() && effect.Remove(unit) && !read(), why);
}

void movement_effects() {
    using namespace c6::movement;
    Unit u;
    auto& m = u.modifiers;
    amount_effect<AdjustUnitMovement>(u, [&] { return m.GetExtraMoves(); }, "extra moves");
    amount_effect<AdjustUnitClearTerrainStartMovement>(u, [&] { return m.GetClearTerrainStartMovement(); },
                                                       "clear terrain");
    amount_effect<AdjustUnitFriendlyTerritoryStartMovement>(u, [&] { return m.GetFriendlyTerritoryStartMovement(); },
                                                            "friendly territory");
    amount_effect<AdjustUnitEnemyTerritoryStartMovement>(u, [&] { return m.GetEnemyTerritoryStartMovement(); },
                                                         "enemy territory");
    flag_effect<AdjustUnitEnterForeignLands>(u, [&] { return u.IsEnterForeignLands(); }, "foreign lands");
    flag_effect<AdjustUnitEscortMobility>(u, [&] { return u.HasEscortMobility(); }, "escort mobility");
    flag_effect<AdjustUnitIgnoreRivers>(u, [&] { return u.CanIgnoreRivers(); }, "rivers");
    flag_effect<AdjustUnitIgnoreShores>(u, [&] { return u.CanIgnoreShores(); }, "shores");
    flag_effect<AdjustUnitIgnoreCliffWalls>(u, [&] { return u.CanIgnoreCliffs(); }, "cliffs");

    AdjustUnitMovement extra;
    AdjustUnitClearTerrainStartMovement clear;
    u.base_moves = 4;
    u.remaining_q8 = 500;
    m.plot_cost = 1;
    check(extra.Initialize(-1) && extra.Apply(u) && clear.Initialize(-1) && clear.Apply(u)
        && u.GetMaxMoves() == 3 && u.remaining_q8 == 500, "negative movement and floor");
    check(extra.Remove(u) && clear.Remove(u) && u.GetMaxMoves() == 5,
          "removal adds one even when application hit the floor");
}

void combat_effects() {
    Fixture f;
    auto& h = f.health;
    auto& a = f.actor;
    auto& u = f.move;
    amount_effect<AdjustUnitNumAttacks>(u, [&] { return u.GetBonusAttacks(); }, "attacks");
    amount_effect<AdjustUnitBarbarianCombat>(h, [&] { return h.GetVersusBarbarian(); }, "barbarians");
    amount_effect<AdjustUnitFriendlyTerritoryCombat>(h, [&] { return h.GetFriendlyTerritoryCombatMod(); },
                                                    "friendly combat");
    amount_effect<AdjustUnitHolyCitiesCombatModifier>(h, [&] { return h.GetNumberHolyCitiesCombatModifier(); },
                                                      "holy cities");
    amount_effect<AdjustUnitMilitaryPoliciesCombatModifier>(h,
        [&] { return h.GetNumberMilitaryPoliciesCombatModifier(); }, "military policies");
    amount_effect<AdjustUnitNeighborCombatModifier>(h, [&] { return h.GetNumberNeighborCombatModifier(); },
                                                   "neighbors");
    amount_effect<AdjustUnitPerLuxuryAttackModifier>(h, [&] { return h.GetPerLuxuryAttackModifier(); }, "luxury");
    amount_effect<AdjustUnitPlunderYields>(h, [&] { return h.GetPlunderYieldModifier(); }, "plunder");
    amount_effect<AdjustUnitStrengthReductionForDamageModifier>(h,
        [&] { return h.GetStrengthReductionForDamageModifier(); }, "damage reduction");
    amount_effect<AdjustUnitWaterProtection>(f.turn, [&] { return f.turn.GetWaterDamageResistance(); }, "water");
    amount_effect<AdjustAdjacentLevyCombatBonus>(h, [&] { return h.GetAdjacentLevyCombatModifier(); }, "levies");
    amount_effect<AdjustNumberAlliesCombatBonus>(h, [&] { return h.GetNumberAlliesCombatModifier(); }, "allies");
    amount_effect<AdjustUnitAgainstDistrictCombatBonus>(h, [&] { return h.GetCombatBonusAgainstDistrict(); },
                                                        "district");
    amount_effect<AdjustUnitAntiAirStrength>(a, [&] { return GetAntiAirStrengthModifier(a); }, "anti air");
    amount_effect<AdjustUnitPerUnusedMovementCombatBonus>(h,
        [&] { return h.GetPerUnusedMovementCombatModifier(); }, "unused moves");
    flag_effect<AdjustUnitAdvancedPillaging>(f.pillage, [&] { return f.pillage.GetAdvancedPillaging(); },
                                            "advanced pillage");
    flag_effect<AdjustUnitBypassWalls>(a, [&] { return a.IsBypassWalls(); }, "bypass");
    flag_effect<AdjustUnitCannotAttack>(a, [&] { return a.IsCannotAttack(); }, "cannot attack");
    flag_effect<AdjustUnitEnableWallAttack>(a, [&] { return a.IsEnableWallAttack(); }, "wall attack");
    flag_effect<AdjustUnitForceRetreat>(a, [&] { return CanForceRetreat(a); }, "retreat");
    flag_effect<AdjustUnitNoReductionForDamage>(h, [&] { return h.IsNoReductionForDamage(); }, "no reduction", true);
    flag_effect<AdjustUnitIgnoreRangedVsDistrictPenalty>(a,
        [&] { return a.GetIgnoreRangedVsDistrictPenalty(); }, "district penalty");

    AdjustUnitWMDProtection protection;
    check(protection.Initialize(-257, 513) && protection.Apply(f.turn) && h.GetWMDBlastResistance() == -2
        && f.turn.GetWMDFalloutResistance() == 2, "independent Q8 resistance amounts");
    check(protection.Remove(f.turn) && !h.GetWMDBlastResistance() && !f.turn.GetWMDFalloutResistance()
        && protection.Initialize() && !protection.blast && !protection.fallout, "resistance removal and defaults");

    AdjustUnitDiploVizCombatModifier visibility;
    check(visibility.Initialize(1025) && visibility.Apply(h) && h.GetEachDiploVizCombatModifier() == 4
        && !h.GetHigherDiploVizCombatModifier() && visibility.Remove(h) && !h.GetEachDiploVizCombatModifier(),
        "default visibility branch");
    check(visibility.Initialize(60 * 256, true) && visibility.Apply(h) && visibility.Apply(h)
        && !h.GetEachDiploVizCombatModifier() && h.GetHigherDiploVizCombatModifier() == 100
        && visibility.Remove(h) && h.GetHigherDiploVizCombatModifier() == 40,
        "opponent delta branch and non-invertible cap");
    check(visibility.Initialize() && !visibility.delta && !visibility.amount, "visibility defaults");

    AdjustUnitCombatStrength strength;
    auto values = [&] {
        return std::array{h.GetCombatStrengthModifier(), GetRangedStrengthModifier(f.turn),
                          h.GetBombardStrengthModifier(), GetAntiAirStrengthModifier(a)};
    };
    const std::array<Int, 4> zero{};
    strength.amount = 8;
    check(strength.Apply(a) && values() == zero && strength.Remove(a) && values() == zero, "unknown strength id");
    for (const auto& [name, index] : std::array<std::pair<const char*, int>, 6>{
             {{"MELEE", 0}, {"RANGED", 1}, {"BOMBARD", 2}, {"ANTIAIR", 3}, {"ranged", 0}, {"", 0}}}) {
        auto expected = zero;
        expected[index] = -2;
        check(strength.Initialize(-257, name) && strength.Apply(a) && values() == expected
            && strength.Remove(a) && values() == zero, "combat strength selector");
    }
    check(strength.Initialize() && !strength.amount && strength.type == AdjustUnitCombatStrength::Type::melee,
          "default melee");
    check(!f.random.GetCallCount(), "effects do not draw randomness");
}

void shared_bonuses() {
    MeleeUnit unit{.owner = 2, .id = 7};
    MeleeUnit other{.owner = 3, .id = 7};
    MeleeUnit missing{.owner = -1};
    MeleeContext context;
    context.adjacent_to_attacker = {
        {2, 7, true, false, false}, {2, 8, true, true, false}, {3, 7, true, false, true},
        {3, 7, true, false, true}, {3, 9, false, false, false}
    };
    context.adjacent_to_defender = {{3, 7, true, false, false}};
    unit.ChangeNumberNeighborCombatModifier(-1);
    missing.ChangeNumberNeighborCombatModifier(1);
    check(!GetNeighborCombatBonus(nullptr, context, true) && !GetNeighborCombatBonus(&missing, context, true)
        && !GetNeighborCombatBonus(&unit, context, true), "neighbor gates");
    unit.ChangeNumberNeighborCombatModifier(3);
    check(GetNeighborCombatBonus(&unit, context, true) == 6 * 256 &&
        GetNeighborCombatBonus(&unit, context, false) == 2 * 256,
        "neighbor counts combat occurrences of either owner except self");
    check(GetAttackStrengthModifier(unit, other, context) == 6 * 256
        && GetDefenseStrengthModifier(unit, other, context) == 2 * 256, "participant's own neighborhood");

    unit.ChangeNumberHolyCitiesCombatModifier(-3);
    missing.ChangeNumberHolyCitiesCombatModifier(-3);
    check(!GetNumberHolyCitiesCombatBonus(nullptr, 0, 5) && !GetNumberHolyCitiesCombatBonus(&missing, 0, 5)
        && !GetNumberHolyCitiesCombatBonus(&unit, -1, 5)
        && GetNumberHolyCitiesCombatBonus(&unit, 0, 5) == -15 * 256, "created religion and signed holy sites");

    policies::Rules rules{};
    rules.policies = {{0}, {1}, {0}};
    policies::PlayerPolicies player{rules};
    player.slots = {{0, 0}, {1, 1}, {4, 2}, {0, -1}};
    unit.ChangeNumberMilitaryPoliciesCombatModifier(4);
    missing.ChangeNumberMilitaryPoliciesCombatModifier(4);
    check(!GetNumberMilitaryPoliciesCombatBonus(nullptr, rules, player, 0)
        && !GetNumberMilitaryPoliciesCombatBonus(&missing, rules, player, 0)
        && !GetNumberMilitaryPoliciesCombatBonus(&unit, rules, player, {})
        && GetNumberMilitaryPoliciesCombatBonus(&unit, rules, player, 0) == 8 * 256,
        "military cards include a wildcard slot and skip empty slots");
    context.bonus = [&](Bonus kind, const MeleeUnit& current, const MeleeUnit&, CombatType, bool attacking) {
        if (kind == Bonus::holy_cities) return GetNumberHolyCitiesCombatBonus(&current, 0, 5);
        if (kind == Bonus::neighbor) return GetNeighborCombatBonus(&current, context, attacking);
        if (kind == Bonus::military_policies)
            return GetNumberMilitaryPoliciesCombatBonus(&current, rules, player, 0);
        return 0;
    };
    check(GetAttackStrengthModifier(unit, other, context) == (-15 + 6 + 8) * 256, "hook supplies each bonus once");
    player.slots.pop_back();
    player.slots.pop_back();
    check(GetDefenseStrengthModifier(unit, other, context) == (-15 + 2 + 4) * 256, "live policy removal");
}

void combat_integration() {
    MeleeUnit h{.owner = 1, .combat = 20, .damage = 50};
    MeleeUnit opponent{.owner = 2, .barbarian = true};
    h.owned_luxuries = 2;
    h.alliances = 3;
    h.remaining_moves_q8 = 384;
    AdjustUnitBarbarianCombat barb;
    AdjustUnitPerLuxuryAttackModifier luxury;
    AdjustNumberAlliesCombatBonus allies;
    AdjustUnitPerUnusedMovementCombatBonus moves;
    AdjustUnitNoReductionForDamage wounded;
    check(barb.Initialize(-257) && barb.Apply(h) && luxury.Initialize(3 * 256) && luxury.Apply(h)
        && allies.Initialize(256) && allies.Apply(h) && moves.Initialize(2 * 256) && moves.Apply(h)
        && wounded.Initialize() && wounded.Apply(h), "apply combat effects");
    check(GetAttackStrengthModifier(h, opponent, {}) == (-2 + 6 + 3 + 3) * 256,
          "strength query reads modified counters");
    check(wounded.Remove(h) && GetAttackStrengthModifier(h, opponent, {}) == 10 * 256
        - GetStrengthReductionForDamage(50, 0), "wounded penalty returns");
}
} // namespace

int main() {
    try {
        movement_state();
        attack_state();
        kill_bonuses();
        range_and_walls();
        wall_classes();
        combat_state();
        movement_effects();
        combat_effects();
        shared_bonuses();
        combat_integration();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Unit::CombatModifiers
// XP2 test 0x2c2c780
void test_0x2c2c780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentLevyCombatBonus
// XP2 test 0x2437360
void test_0x2437360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437360";
}
// XP2 test 0x25e3920
void test_0x25e3920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e3920";
}
// XP2 test 0x23cd050
void test_0x23cd050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd050";
}
// XP2 test 0x23cd060
void test_0x23cd060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumberAlliesCombatBonus
// XP2 test 0x2437be0
void test_0x2437be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437be0";
}
// XP2 test 0x25f9970
void test_0x25f9970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f9970";
}
// XP2 test 0x23d2360
void test_0x23d2360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2360";
}
// XP2 test 0x23d2370
void test_0x23d2370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedPillaging
// XP2 test 0x2432b70
void test_0x2432b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432b70";
}
// XP2 test 0x24b0120
void test_0x24b0120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b0120";
}
// XP2 test 0x2355260
void test_0x2355260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355260";
}
// XP2 test 0x2355270
void test_0x2355270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus
// XP2 test 0x2438460
void test_0x2438460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438460";
}
// XP2 test 0x26102e0
void test_0x26102e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26102e0";
}
// XP2 test 0x23d76d0
void test_0x23d76d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d76d0";
}
// XP2 test 0x23d76e0
void test_0x23d76e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d76e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAntiAirStrength
// XP2 test 0x2438480
void test_0x2438480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438480";
}
// XP2 test 0x2610840
void test_0x2610840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2610840";
}
// XP2 test 0x23d77b0
void test_0x23d77b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d77b0";
}
// XP2 test 0x23d77c0
void test_0x23d77c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d77c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBarbarianCombat
// XP2 test 0x2432bf0
void test_0x2432bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432bf0";
}
// XP2 test 0x24b16a0
void test_0x24b16a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b16a0";
}
// XP2 test 0x23555b0
void test_0x23555b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23555b0";
}
// XP2 test 0x23555c0
void test_0x23555c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23555c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWalls
// XP2 test 0x2432c80
void test_0x2432c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432c80";
}
// XP2 test 0x24b26c0
void test_0x24b26c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b26c0";
}
// XP2 test 0x2355a40
void test_0x2355a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355a40";
}
// XP2 test 0x2355a50
void test_0x2355a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCannotAttack
// XP2 test 0x2432ca0
void test_0x2432ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432ca0";
}
// XP2 test 0x24b2c20
void test_0x24b2c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b2c20";
}
// XP2 test 0x2355b10
void test_0x2355b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355b10";
}
// XP2 test 0x2355b20
void test_0x2355b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitClearTerrainStartMovement
// XP2 test 0x2432cc0
void test_0x2432cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432cc0";
}
// XP2 test 0x24b3180
void test_0x24b3180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b3180";
}
// XP2 test 0x2355be0
void test_0x2355be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355be0";
}
// XP2 test 0x2355bf0
void test_0x2355bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrength
// XP2 test 0x2432d00
void test_0x2432d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432d00";
}
// XP2 test 0x24b3c40
void test_0x24b3c40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b3c40";
}
// XP2 test 0x2355e40
void test_0x2355e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355e40";
}
// XP2 test 0x2355e50
void test_0x2355e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDiploVizCombatModifier
// XP2 test 0x2436500
void test_0x2436500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436500";
}
// XP2 test 0x2594320
void test_0x2594320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2594320";
}
// XP2 test 0x23a9200
void test_0x23a9200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9200";
}
// XP2 test 0x23a9210
void test_0x23a9210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttack
// XP2 test 0x2432e00
void test_0x2432e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432e00";
}
// XP2 test 0x24b5760
void test_0x24b5760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b5760";
}
// XP2 test 0x2356e00
void test_0x2356e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2356e00";
}
// XP2 test 0x2356e10
void test_0x2356e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2356e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement
// XP2 test 0x2438570
void test_0x2438570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438570";
}
// XP2 test 0x2612880
void test_0x2612880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2612880";
}
// XP2 test 0x23d7d70
void test_0x23d7d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7d70";
}
// XP2 test 0x23d7d80
void test_0x23d7d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnterForeignLands
// XP2 test 0x2432e60
void test_0x2432e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432e60";
}
// XP2 test 0x24b6770
void test_0x24b6770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b6770";
}
// XP2 test 0x2357040
void test_0x2357040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357040";
}
// XP2 test 0x2357050
void test_0x2357050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEscortMobility
// XP2 test 0x2432ea0
void test_0x2432ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432ea0";
}
// XP2 test 0x24b7230
void test_0x24b7230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b7230";
}
// XP2 test 0x2357220
void test_0x2357220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357220";
}
// XP2 test 0x2357230
void test_0x2357230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForceRetreat
// XP2 test 0x2432fb0
void test_0x2432fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432fb0";
}
// XP2 test 0x24b97d0
void test_0x24b97d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b97d0";
}
// XP2 test 0x2357840
void test_0x2357840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357840";
}
// XP2 test 0x2357850
void test_0x2357850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat
// XP2 test 0x2433020
void test_0x2433020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433020";
}
// XP2 test 0x24ba290
void test_0x24ba290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ba290";
}
// XP2 test 0x23579f0
void test_0x23579f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23579f0";
}
// XP2 test 0x2357a00
void test_0x2357a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement
// XP2 test 0x2433040
void test_0x2433040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433040";
}
// XP2 test 0x24ba7f0
void test_0x24ba7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ba7f0";
}
// XP2 test 0x2357ad0
void test_0x2357ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357ad0";
}
// XP2 test 0x2357ae0
void test_0x2357ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier
// XP2 test 0x2433160
void test_0x2433160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433160";
}
// XP2 test 0x24bd850
void test_0x24bd850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bd850";
}
// XP2 test 0x2358770
void test_0x2358770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358770";
}
// XP2 test 0x2358780
void test_0x2358780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreCliffWalls
// XP2 test 0x2433180
void test_0x2433180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433180";
}
// XP2 test 0x24bddb0
void test_0x24bddb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bddb0";
}
// XP2 test 0x2358850
void test_0x2358850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358850";
}
// XP2 test 0x2358860
void test_0x2358860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty
// XP2 test 0x24385b0
void test_0x24385b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24385b0";
}
// XP2 test 0x2613340
void test_0x2613340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2613340";
}
// XP2 test 0x23d7f40
void test_0x23d7f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7f40";
}
// XP2 test 0x23d7f50
void test_0x23d7f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRivers
// XP2 test 0x24331c0
void test_0x24331c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24331c0";
}
// XP2 test 0x24be870
void test_0x24be870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24be870";
}
// XP2 test 0x2358a40
void test_0x2358a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358a40";
}
// XP2 test 0x2358a50
void test_0x2358a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreShores
// XP2 test 0x24331e0
void test_0x24331e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24331e0";
}
// XP2 test 0x24bedd0
void test_0x24bedd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bedd0";
}
// XP2 test 0x2358b30
void test_0x2358b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358b30";
}
// XP2 test 0x2358b40
void test_0x2358b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier
// XP2 test 0x2433310
void test_0x2433310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433310";
}
// XP2 test 0x24c18e0
void test_0x24c18e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c18e0";
}
// XP2 test 0x23597f0
void test_0x23597f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23597f0";
}
// XP2 test 0x2359800
void test_0x2359800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMovement
// XP2 test 0x2433350
void test_0x2433350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433350";
}
// XP2 test 0x24c23a0
void test_0x24c23a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c23a0";
}
// XP2 test 0x2359990
void test_0x2359990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359990";
}
// XP2 test 0x23599a0
void test_0x23599a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23599a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNeighborCombatModifier
// XP2 test 0x24333c0
void test_0x24333c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24333c0";
}
// XP2 test 0x24c2e60
void test_0x24c2e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c2e60";
}
// XP2 test 0x2359b50
void test_0x2359b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359b50";
}
// XP2 test 0x2359b60
void test_0x2359b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoReductionForDamage
// XP2 test 0x2433430
void test_0x2433430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433430";
}
// XP2 test 0x24c3920
void test_0x24c3920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c3920";
}
// XP2 test 0x2359d00
void test_0x2359d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359d00";
}
// XP2 test 0x2359d10
void test_0x2359d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNumAttacks
// XP2 test 0x2433450
void test_0x2433450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433450";
}
// XP2 test 0x24c3e80
void test_0x24c3e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c3e80";
}
// XP2 test 0x2359de0
void test_0x2359de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359de0";
}
// XP2 test 0x2359df0
void test_0x2359df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier
// XP2 test 0x2433490
void test_0x2433490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433490";
}
// XP2 test 0x24c4940
void test_0x24c4940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c4940";
}
// XP2 test 0x2359f70
void test_0x2359f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359f70";
}
// XP2 test 0x2359f80
void test_0x2359f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus
// XP2 test 0x2438630
void test_0x2438630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438630";
}
// XP2 test 0x26148c0
void test_0x26148c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26148c0";
}
// XP2 test 0x23d8300
void test_0x23d8300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8300";
}
// XP2 test 0x23d8310
void test_0x23d8310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPlunderYields
// XP2 test 0x24334b0
void test_0x24334b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24334b0";
}
// XP2 test 0x24c4ea0
void test_0x24c4ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c4ea0";
}
// XP2 test 0x235a050
void test_0x235a050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a050";
}
// XP2 test 0x235a060
void test_0x235a060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier
// XP2 test 0x2433730
void test_0x2433730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433730";
}
// XP2 test 0x24c9b10
void test_0x24c9b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c9b10";
}
// XP2 test 0x235b770
void test_0x235b770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b770";
}
// XP2 test 0x235b780
void test_0x235b780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWMDProtection
// XP2 test 0x2433800
void test_0x2433800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433800";
}
// XP2 test 0x24cb620
void test_0x24cb620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24cb620";
}
// XP2 test 0x235bf30
void test_0x235bf30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235bf30";
}
// XP2 test 0x235bf40
void test_0x235bf40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235bf40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWaterProtection
// XP2 test 0x2433820
void test_0x2433820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433820";
}
// XP2 test 0x24cbb80
void test_0x24cbb80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24cbb80";
}
// XP2 test 0x235c130
void test_0x235c130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c130";
}
// XP2 test 0x235c140
void test_0x235c140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c140";
}
#endif // XP2 scaffold
