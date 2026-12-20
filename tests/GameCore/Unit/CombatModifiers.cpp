#include "Simulation/CityTransfer/Roster.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameEffects/Instance.hpp"
#include "CityProductionFixture.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameEffects/Effects/UnitCombat.hpp"
#include "UnitCombatFixture.hpp"
#include "GameEffects/Effects/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"

#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using unit_combat_tests::Fixture;
using namespace Simulation;
using namespace Simulation::Combat;
using Int = std::int32_t;
constexpr Int high = std::numeric_limits<Int>::max();
constexpr Int low = std::numeric_limits<Int>::min();

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void movement_state() {
    using namespace Simulation::Movement;
    Unit unit;
    auto& m = unit.modifiers;
    unit.base_moves = 3;
    unit.remaining_q8 = 123;
    m.embarked_base = 4;
    m.embarked_bonus = 5;
    m.diplomatic_bonus = 1;
    m.plot_cost = 1;
    m.territory = Simulation::Movement::Territory::friendly;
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
    m.territory = Simulation::Movement::Territory::enemy;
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
    unit.bonus_attacks = 9;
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
    check(unit.GetMaxNumAttacks() == 10 && unit.remaining_q8 == 123
        && m.embarked_base == 4 && m.embarked_bonus == 5 && m.plot_cost == 1
        && m.territory == Simulation::Movement::Territory::enemy && unit.GetMaxMoves() == 4, "unrelated inputs survive");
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
    GameCore::Unit::AttackRangeModifiers modifiers{f.unit};
    f.unit.range = 3;
    modifiers.Reset();
    check(a.GetRange() == 0, "range reset");
    modifiers.ChangeAttackRange(-1);
    check(a.GetRange() == -1, "range has no floor");
    f.unit.ChangeAttackRange(low);
    check(a.GetRange() == high, "unit delegates wrapping range addition");

    a.points_per_kill = {7, low};
    a.points_per_strength = {9, 11};
    f.unit.ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes(-1), 4);
    f.unit.ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes(2), 4);
    f.unit.ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes(1), -1);
    check(a.GetBonusPointsPerKill(0) == 7 && a.GetBonusPointsPerKill(1) == high &&
          a.GetBonusPointsPerKillStrength(1) == 11, "bounded class changes preserve strength points");
}

void kill_bonuses() {
    Fixture f;
    auto& a = f.actor;
    a.points_per_kill = {0, 7};
    a.points_per_strength = {1, high};
    f.unit.ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes(-1), 3);
    f.unit.ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes(2), 3);
    f.unit.ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes(1), 1);
    check(a.points_per_strength == std::vector<Int>{1, low}, "bounded, wrapping kill strength change");
    Test::CityProductionFixture live;
    live.game.players[0].id = 0;
    auto& unit = live.roster.grants.units.try_emplace(7, 0, 0, 7).first->second;
    unit.points_per_kill = a.points_per_kill;
    unit.points_per_strength = a.points_per_strength;
    auto subject = live.objects.MakeObject(&unit);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> flat;
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> strength;
    check(!flat.Create(live.params) && !strength.Create(live.params), "missing class rejected");
    auto row = std::make_unique<GameCore::Definition::GreatPersonClass>();
    row->SetGreatPersonClassType("GENERAL");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::GreatPersonClassCollection&>(
        GameCore::Definitions::GetGreatPersonClassDefinitions()).push_back(std::move(row));
    live.definition->arguments = {{"GreatPersonClassType", "GENERAL"}, {"Amount", "1.99609375"}};
    auto bonus = flat.Create(live.params);
    live.definition->arguments.back().value = "-0.00390625";
    auto scaled = strength.Create(live.params);
    check(bonus && scaled && !bonus->Apply(live.owner, 1) && !scaled->Remove(live.owner, 2) &&
          bonus->Apply(subject, 1) && unit.points_per_kill[1] == 8 &&
          scaled->Apply(subject, 2) && unit.points_per_strength[1] == high,
          "flat and strength amounts from floored Q8 values");
    check(bonus->Remove(subject, 1) && scaled->Remove(subject, 2) && unit.points_per_kill[1] == 7 &&
          unit.points_per_strength[1] == low, "independent removals");
}

void range_and_walls() {
    Test::CityProductionFixture live;
    live.game.players[0].id = 0;
    auto& unit = live.roster.grants.units.try_emplace(7, 0, 0, 7).first->second;
    auto subject = live.objects.MakeObject(&unit);
    auto range = Test::CreateAmount<GameEffects::Effects::AdjustUnitAttackRange>(live, "-1.00390625");
    unit.range = low;
    live.definition->arguments.clear();
    check(range->Apply(subject, 0) && unit.range == high - 1 && range->Remove(subject, 0) &&
          unit.range == low && range->Initialize(live.params) && range->Apply(subject, 0) && unit.range == low,
          "attack range floors the Q8 amount and wraps both writes");
}

void wall_classes() {
    using GameCore::UnitPromotionClassTypes;
    auto live = std::make_unique<Test::CityProductionFixture>();
    auto& defs = const_cast<GameCore::Definition::UnitPromotionClassCollection&>(
        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    for (auto hash : {0xf0001234u, 0x10002u}) {
        auto row = std::make_unique<GameCore::Definition::UnitPromotionClass>();
        row->SetCollectionIndex(defs.size());
        row->m_PromotionClassTypeHash = hash;
        defs.push_back(std::move(row));
    }
    Fixture f;
    auto& a = f.actor;
    const RangedOperations::PromotionClasses classes{{0xf0001234, 0x10002}};
    f.unit.AddBypassWallsPromotionClass(UnitPromotionClassTypes(9));
    f.unit.AddEnableWallAttackPromotionClass(UnitPromotionClassTypes(9));
    check(!a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "unknown classes ignored");
    f.unit.AddBypassWallsPromotionClass(UnitPromotionClassTypes(0));
    f.unit.AddBypassWallsPromotionClass(UnitPromotionClassTypes(0xf0001234));
    f.unit.AddEnableWallAttackPromotionClass(UnitPromotionClassTypes(1));
    f.unit.AddEnableWallAttackPromotionClass(UnitPromotionClassTypes(0x10002));
    check(a.bypass_classes.at(0xf0001234) == 2 && a.wall_attack_classes.at(0x10002) == 2 &&
          a.HasAnyBypassWallsPromotionClass() && a.HasAnyEnableWallAttackPromotionClass(),
          "index and hash share each count");
    f.unit.RemoveBypassWallsPromotionClass(UnitPromotionClassTypes(0));
    f.unit.RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes(0x10002));
    f.unit.RemoveBypassWallsPromotionClass(UnitPromotionClassTypes(9));
    f.unit.RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes(0));
    check(a.HasBypassWallsPromotionClass(0, classes) && a.HasEnableWallAttackPromotionClass(1, classes),
          "partial removals retain both classes");
    f.unit.RemoveBypassWallsPromotionClass(UnitPromotionClassTypes(0xf0001234));
    f.unit.RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes(1));
    check(!a.HasAnyBypassWallsPromotionClass() && !a.HasAnyEnableWallAttackPromotionClass(),
          "last removal erases the key");

    for (int i = 0; i < 256; ++i) {
        f.unit.AddBypassWallsPromotionClass(UnitPromotionClassTypes(0));
        f.unit.AddEnableWallAttackPromotionClass(UnitPromotionClassTypes(1));
    }
    check(a.bypass_classes.at(0xf0001234) == 0 && a.wall_attack_classes.at(0x10002) == 0 &&
          a.HasAnyBypassWallsPromotionClass() && a.HasAnyEnableWallAttackPromotionClass(),
          "wrapping byte increment retains zero keys");
    f.unit.RemoveBypassWallsPromotionClass(UnitPromotionClassTypes(0));
    f.unit.RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes(1));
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
    h.ChangeDirectLoyaltyDamage(3);
    f.pillage.heal = 8;
    a.attack_after_moving = true;

    h.ChangeBonusAttacks(high);
    h.ChangeBonusAttacks(1);
    check(h.GetBonusAttacks() == low, "bonus attacks wrap");
    h.ChangeCombatStrengthModifier(4);
    h.ChangeRangedStrengthModifier(-5);
    h.ChangeBombardStrengthModifier(6);
    h.ChangeAntiAirStrengthModifier(7);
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
    h.ChangeWMDFalloutResistance(-200);
    h.ChangeWaterDamageResistance(300);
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
    h.SetForceRetreat(true);
    h.SetIgnoreRangedVsDistrictPenalty(true);
    h.SetCannotAttack(true);
    h.SetBypassWalls(true);
    h.SetEnableWallAttack(true);
    SetCaptureCombatUnits(f.raid, true);
    h.SetAdvancedPillaging(true);
    check(h.captured_combat_unit_type == 17 && h.IsNoReductionForDamage() && CanForceRetreat(a)
        && a.GetIgnoreRangedVsDistrictPenalty() && a.IsCannotAttack() && a.IsBypassWalls()
        && a.IsEnableWallAttack() && f.raid.CanCaptureCombatUnits() && h.GetAdvancedPillaging(),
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
        && !h.GetBonusAttacks(), "reset ordinary bonuses and capture sentinel");
    check(!a.IsBypassWalls() && !a.IsEnableWallAttack() && !a.IsCannotAttack()
        && !h.GetAdvancedPillaging() && !u.bypass_combat && !f.raid.CanConductRaid()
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
        && !h.GetNumberNeighborCombatModifier() && !h.GetDirectLoyaltyDamage()
        && !h.GetCombatStrengthModifier() && !GetRangedStrengthModifier(turn)
        && !h.GetBombardStrengthModifier() && !GetAntiAirStrengthModifier(a), "reset counters and strengths");
    check(h.GetCombat() == 20 && h.damage == 23 && h.alliances == 3 && a.GetAntiAirCombat() == 30
        && u.remaining_q8 == 256 && u.GetAttacksRemaining() == 2 && u.CanIgnoreShores()
        && u.modifiers.GetExtraMoves() == 1 && f.pillage.heal == 8 && a.attack_after_moving
        && !f.random.GetCallCount(), "combat reset preserves inputs, movement and unrelated abilities");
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

    Policies::Rules rules{};
    rules.policies = {{0}, {1}, {0}};
    Policies::PlayerPolicies player{rules};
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
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool);
    auto params = [&](const char* amount) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->arguments = {{"Amount", amount}};
        return GameEffects::EffectParameters(effects, std::make_shared<Modifiers::DefinitionRef>(definition), {});
    };
    GameCore::Unit::Instance unit{1, 0, 7};
    auto& h = unit.EditCombatModifiers();
    h.combat = 20;
    h.damage = 50;
    MeleeUnit opponent{.owner = 2, .barbarian = true};
    h.owned_luxuries = 2;
    h.alliances = 3;
    h.remaining_moves_q8 = 384;
    GameEffects::Effects::AdjustUnitBarbarianCombat barb;
    GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier luxury;
    GameEffects::Effects::AdjustNumberAlliesCombatBonus allies;
    GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus moves;
    GameEffects::Effects::AdjustUnitNoReductionForDamage wounded;
    check(barb.Initialize(params("-1.00390625")) && barb.Apply(&unit) &&
          luxury.Initialize(params("3")) && luxury.Apply(&unit) &&
          allies.Initialize(params("1")) && allies.Apply(&unit) && moves.Initialize(params("2")) && moves.Apply(&unit)
        && wounded.Initialize(params("0")) && wounded.Apply(&unit), "apply combat effects");
    check(GetAttackStrengthModifier(h, opponent, {}) == (-2 + 6 + 3 + 3) * 256,
          "strength query reads modified counters");
    check(wounded.Remove(&unit) && GetAttackStrengthModifier(h, opponent, {}) == 10 * 256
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
        shared_bonuses();
        combat_integration();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c2c780 CombatModifiers::toString
