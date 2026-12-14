#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::CityCombat;

void check(bool value, const char* label) {
    if (!value) throw std::runtime_error(label);
}

void state() {
    Test::ConstructionFixture f;
    auto& c = f.city.EditCombat();
    check(&c == &f.city.GetCombat() && &c.EditCity() == &f.city && &c.GetCity() == &f.city,
          "live city combat parent");
    c.ChangeAttacksPerTurn(4);
    c.ChangeOuterDefenseStrengthModifier(INT32_MAX);
    c.ChangeOuterDefenseStrengthModifier(1);
    c.ChangeInnerDefenseStrengthModifier(-7);
    c.ChangeRangedStrikeStrengthModifier(6);
    c.ChangeHitPointsModifier(-9);
    c.ChangeAntiAirDefenseBonus(-4);
    c.ChangeCityCombatBonus(5);
    c.ChangeCityFriendlyCombatBonus(-6);
    c.ChangeAttackRangeModifier(8);
    c.siege_protection = true;
    check(c.GetOuterDefenseStrengthModifier() == INT32_MIN && c.GetInnerDefenseStrengthModifier() == -7 &&
          c.GetAntiAirDefenseBonus() == -4 && c.GetCityCombatBonus() == 5 &&
          c.GetCityFriendlyCombatBonus() == -6 && c.GetAttackRangeModifier() == 8 &&
          c.HasSiegeProtection(), "independent wrapping strength, range and protection state");
    c.Initialize(f.city);
    check(!c.GetOuterDefenseStrengthModifier() && !c.GetInnerDefenseStrengthModifier() &&
          !c.GetAntiAirDefenseBonus() && !c.GetCityCombatBonus() && !c.GetCityFriendlyCombatBonus() &&
          !c.GetAttackRangeModifier() && !c.HasSiegeProtection() && !c.GetRangedStrikeStrengthModifier() &&
          !c.GetHitPointsModifier() && &c.GetCity() == &f.city && c.GetAttacksPerTurn() == 5,
          "component initialization preserves the separate city attack count");
}

void numeric_effects() {
    Test::ConstructionFixture f;
    auto& city = f.city;
    const auto& c = city.GetCombat();
    const auto test = [&](auto effect, auto get) {
        check(effect.Initialize(-257) && effect.amount == -2, "arithmetic Q8 shift");
        check(effect.Apply(city) && effect.Apply(city) && (c.*get)() == -4, "stack signed amount");
        check(effect.Remove(city) && (c.*get)() == -2 && effect.Remove(city) && (c.*get)() == 0,
              "remove each grant independently");
        check(effect.Initialize() && !effect.amount && effect.Apply(city) && !(c.*get)(),
              "missing amount resets to zero");
    };
    test(GameEffects::Effects::AdjustCityHitPoints{}, &GameCore::City::Combat::GetHitPointsModifier);
    test(GameEffects::Effects::AdjustCityInnerDefense{}, &GameCore::City::Combat::GetInnerDefenseStrengthModifier);
    test(GameEffects::Effects::AdjustCityOuterDefense{}, &GameCore::City::Combat::GetOuterDefenseStrengthModifier);
    test(GameEffects::Effects::AdjustCityRangedStrike{}, &GameCore::City::Combat::GetRangedStrikeStrengthModifier);
    test(GameEffects::Effects::AdjustCityAirDefenseBonus{}, &GameCore::City::Combat::GetAntiAirDefenseBonus);
    test(GameEffects::Effects::AdjustCityCombatBonus{}, &GameCore::City::Combat::GetCityCombatBonus);
    test(GameEffects::Effects::AdjustCityFriendlyCombatBonus{}, &GameCore::City::Combat::GetCityFriendlyCombatBonus);
}

void walls() {
    Test::ConstructionFixture f;
    auto& city = f.city;
    RangedOperations::CityWalls walls{city};
    GameEffects::Effects::AdjustCityPreventBypassOuterDefenses bypass;
    GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses melee;
    check(bypass.Initialize() && melee.Initialize(), "argument-free protection effects");
    check(bypass.Apply(city) && bypass.Apply(city) && melee.Apply(city) &&
          bypass.Remove(city) && walls.GetPreventBypassOuterDefenses() &&
          walls.GetPreventMeleeAttackOuterDefenses(), "stacked city protections feed the live wall view");
    check(bypass.Remove(city) && !walls.GetPreventBypassOuterDefenses() &&
          walls.GetPreventMeleeAttackOuterDefenses(), "independent protections");
    check(melee.Remove(city) && melee.Remove(city) && city.prevent_melee == -1 &&
          !walls.GetPreventMeleeAttackOuterDefenses(), "signed count below zero");
}

void urban() {
    Test::ConstructionFixture f;
    auto& player = f.cities.players.at(0);
    player.owner = &f.game.players.at(0);
    player.owner->id = 0;
    PlayerBuildingProduction buildings;
    CityTransfer::CityRules rules;
    rules.buildings = &buildings;
    BuildingProduction production{};
    production.player = &buildings;
    f.queue.effects.buildings = &production;
    std::optional<Int> hp[] = {100};
    f.city.buildings.SetBuildingLocation(0, f.p->index);
    CityDefenses defenses{.urban_defenses = 999, .building_hit_points = hp};
    const auto outer = [&] { return f.city.GetCombat().GetOuterDefenseHitPoints(defenses, f.city.buildings); };
    std::vector<Int> reports;
    rules.report = [&](auto event, auto owner, auto value) {
        check(event == 0x93556d2d && owner == 0 && buildings.GetCityUrbanDefenses() == value,
              "urban write before report");
        reports.push_back(value);
    };
    GameEffects::Effects::AdjustCitiesUrbanDefenses effect;
    GameEffects::Effects::AdjustCityHitPoints hit;
    check(hit.Initialize(2 * 256) && hit.Apply(f.city) && outer() == 102, "building plus city modifier");
    check(effect.Initialize(400 * 256 + 255) && effect.defense_value == 400 &&
          effect.Apply(rules, player) && outer() == 402, "urban defenses replace building sum");
    defenses.free_cities = true;
    defenses.free_city_defenses = 30;
    check(outer() == 32, "free cities use local defenses");
    defenses.free_cities = false;
    check(effect.Remove(rules, player) && outer() == 102 &&
          effect.Initialize() && effect.Apply(rules, player) && effect.Remove(rules, player) &&
          outer() == 3, "removing zero gives one");
    check(effect.Initialize(-1) && effect.Apply(rules, player) && outer() == 102 &&
          effect.Remove(rules, player) && reports == std::vector<Int>{400, 0, 0, 1, -1, 0},
          "negative urban defense falls back to buildings and clears on removal");
}

void attacks() {
    Test::ConstructionFixture f;
    GameCore::District::Combat first{200}, second{100};
    const std::uint32_t ids[] = {2, 4};
    CityDefenses defs{.urban_defenses = 30, .max_ranged_strength_trained = 10, .districts = ids,
        .find_district = [&](auto id) { return id == 2 ? &first : &second; }};
    CityRangeAttack::District center{{0, 2}, f.city.GetLocation(), f.city, first, defs, 2, true};
    CityRangeAttack::District other{{0, 4}, f.p->location, f.city, second, defs, 3, true};
    const auto& c = f.city.GetCombat();
    GameEffects::Effects::AdjustCityAttacksPerTurn count;
    check(count.Initialize(513) && count.Apply(center) && c.GetAttacksPerTurn() == 3 &&
          first.attacks_remaining == 2 && !second.attacks_remaining, "immediate change only at center");
    c.Restore(defs, f.city.buildings);
    check(first.attacks_remaining == 3 && second.attacks_remaining == 3, "allowance on next restoration");
    center.ChangeRemainingAttackCount(-2);
    check(count.Remove(center) && !first.attacks_remaining && second.attacks_remaining == 3 &&
          c.GetAttacksPerTurn() == 1, "center count floors after expenditure");
    check(count.Initialize(-257) && count.Apply(center) && c.GetAttacksPerTurn() == -1 &&
          !first.attacks_remaining && count.Remove(center) && first.attacks_remaining == 2,
          "allowance is signed but remaining count clamps");
    GameEffects::Effects::AdjustDistrictAttackRange range;
    check(range.Initialize(511) && !range.Apply(nullptr) && !range.Remove(nullptr) &&
          !c.GetAttackRangeModifier(), "missing district city rejects effect");
    check(range.Apply(&f.city) && center.GetAttackRange() == 3 && other.GetAttackRange() == 4,
          "one city range shared by both districts");
    GameEffects::Effects::AdjustCityRangedStrike strength;
    check(strength.Initialize(-10 * 256) && strength.Apply(f.city) && !center.Strength() &&
          !center.GetAttackRange() && !other.GetAttackRange(), "strength gates modified range");
    check(strength.Remove(f.city) && range.Remove(&f.city) && center.Strength() == 10 * 256 &&
          center.GetAttackRange() == 2 && other.GetAttackRange() == 3, "restored definition ranges");
}

void siege() {
    Test::ConstructionFixture f;
    Int inner = 0, outer = 0, queries = 0;
    TurnDistrict state{3, inner, outer};
    GameCore::Unit::Manager manager{f.cities};
    auto& c = f.city.EditCombat();
    const auto location = f.city.GetLocation();
    manager.districts.emplace(f.map.GetPlotIndex(location), UnitLifetime::District{f.city.key, state});
    std::vector<bool> reports;
    manager.report_siege = [&](WorkerCityID key, bool value) {
        check(key == f.city.key && state.besieged == value && c.HasSiegeProtection() != value,
              "protection committed before recomputation and siege report");
        reports.push_back(value);
    };
    manager.best_defender = [&](Int owner, PlotCoord at) {
        check(!c.HasSiegeProtection() && owner == 0 && at == location, "query follows unprotection");
        ++queries;
        return true;
    };
    c.SetSiegeProtection(false, manager);
    c.SetSiegeProtection(false, manager);
    check(queries == 2 && reports == std::vector<bool>{true}, "equal protection still recomputes");
    GameEffects::Effects::AdjustCitySiegeProtection effect;
    check(effect.Initialize(true) && effect.Apply(f.city, manager) && !state.besieged &&
          effect.Remove(f.city, manager) && state.besieged, "remove inverts true");
    check(effect.Initialize() && effect.Apply(f.city, manager) && effect.Remove(f.city, manager) &&
          c.HasSiegeProtection() && !state.besieged && queries == 4 &&
          reports == std::vector<bool>{true, false, true, false}, "missing flag defaults false");
}

void strength_queries() {
    Test::ConstructionFixture f;
    auto& owner = f.cities.players.at(0);
    auto& other = owner.cities.try_emplace(51, WorkerCityID{0, 51}, f.grants.State(0).religion).first->second;
    auto& tile = f.cities.EditCityAttributes(*f.p);
    tile.SetOwningCity(other.key);
    tile.SetWorkingCity(f.city.key);
    const auto* target = f.neighbor(1);
    f.cities.EditCityAttributes(*target).SetOwningCity(other.key);
    f.city.EditCombat().ChangeCityCombatBonus(-3);
    f.city.EditCombat().ChangeCityFriendlyCombatBonus(7);
    other.EditCombat().ChangeAntiAirDefenseBonus(12);
    Int suzerain = -1;
    bool friendly = false;
    std::string calls;
    Combat::CityCombatPlots plots{f.cities, f.p->location, target->location,
        [&](Int city_owner) {
            check(city_owner == 0, "influence of working city owner");
            calls += 's';
            return suzerain;
        },
        [&](Int from, Int to) {
            check(from == 0 && to == 2, "team query from city to unit");
            calls += 't';
            return friendly;
        }};
    Combat::MeleeContext ctx{};
    ctx.cities = &plots;
    Combat::MeleeUnit local{}, visitor{.owner = 2};
    check(Combat::GetCityCombatBonus(local, ctx) == -3 * 256 &&
          Combat::GetCityFriendlyCombatBonus(local, ctx) == 7 * 256 && calls == "s",
          "signed bonus and influence query before own-city check");
    check(!Combat::GetCityCombatBonus(visitor, ctx) && !Combat::GetCityFriendlyCombatBonus(visitor, ctx) &&
          calls == "sst", "foreign nonfriend");
    suzerain = 2;
    check(Combat::GetCityFriendlyCombatBonus(visitor, ctx) == 7 * 256 && calls == "sstst",
          "suzerain admitted after team check");
    friendly = true;
    suzerain = -1;
    check(Combat::GetCityFriendlyCombatBonus(visitor, ctx) == 7 * 256, "friendly team");
    local.religious_strength = 1;
    calls.clear();
    check(!Combat::GetCityCombatBonus(local, ctx) && !Combat::GetCityFriendlyCombatBonus(local, ctx) &&
          calls.empty(), "positive religious strength excludes both city bonuses");
    local.religious_strength = 0;
    check(Combat::GetAttackStrengthModifier(visitor, local, ctx) == 7 * 256 &&
          Combat::GetDefenseStrengthModifier(local, visitor, ctx) == 4 * 256,
          "both units use the defender's working city");
    local.anti_air_combat = 3;
    check(Combat::GetAntiAirDefenseBonus(local, ctx) == 12 * 256,
          "anti-air uses target owning city");
    visitor.anti_air_combat = 3;
    check(!Combat::GetAntiAirDefenseBonus(visitor, ctx), "foreign owning city");
    auto& unit = f.grants.State(0).units.try_emplace(8, GameCore::Unit::Instance{0, 0, 8}).first->second;
    CityRangeAttack::Modifiers mods;
    mods.terrain.cities = &plots;
    check(CityRangeAttack::Manager::GetDefenseStrengthModifier(unit, mods) == 7 * 256,
          "district attack includes only the friendly city bonus");
    ctx.has_defender_plot = false;
    check(!Combat::GetCityCombatBonus(local, ctx) && !Combat::GetCityFriendlyCombatBonus(local, ctx),
          "missing defender plot");
    ctx.has_defender_plot = true;
    tile.SetWorkingCity(UINT32_MAX);
    calls.clear();
    check(!Combat::GetCityCombatBonus(local, ctx) && !Combat::GetCityFriendlyCombatBonus(local, ctx) &&
          calls.empty(), "owning city cannot substitute for missing working city");
}
} // namespace

int main() {
    try {
        state();
        numeric_effects();
        walls();
        urban();
        attacks();
        siege();
        strength_queries();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x24701a0 AdjustCitiesUrbanDefenses::AdjustCitiesUrbanDefenses

// XP2 test 0x2576730 AdjustCityAirDefenseBonus::AdjustCityAirDefenseBonus

// XP2 test 0x2578770 AdjustCityAttacksPerTurn::AdjustCityAttacksPerTurn

// XP2 test 0x2579230 AdjustCityCombatBonus::AdjustCityCombatBonus

// XP2 test 0x25eafa0 AdjustCityFriendlyCombatBonus::AdjustCityFriendlyCombatBonus

// XP2 test 0x24684f0 AdjustCityHitPoints::AdjustCityHitPoints

// XP2 test 0x24752c0 AdjustCityInnerDefense::AdjustCityInnerDefense

// XP2 test 0x2475820 AdjustCityOuterDefense::AdjustCityOuterDefense

// XP2 test 0x25eca60 AdjustCityPreventBypassOuterDefenses::AdjustCityPreventBypassOuterDefenses

// XP2 test 0x25ecfa0 AdjustCityPreventMeleeAttackOuterDefenses::AdjustCityPreventMeleeAttackOuterDefenses

// XP2 test 0x24779d0 AdjustCityRangedStrike::AdjustCityRangedStrike

// XP2 test 0x257e870 AdjustCitySiegeProtection::AdjustCitySiegeProtection

// XP2 test 0x25f0ac0 AdjustDistrictAttackRange::AdjustDistrictAttackRange
