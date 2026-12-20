#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "AmountEffectFixture.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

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
    GameCore::City::Combat assigned;
    check(assigned.parent.IsNULL() && &(assigned = std::move(c)) == &assigned &&
          &assigned.GetCity() == &f.city && &c.GetCity() == &f.city &&
          assigned.GetInnerDefenseStrengthModifier() == -7 && assigned.GetAttackRangeModifier() == 8 &&
          assigned.HasSiegeProtection() && assigned.GetAttacksPerTurn() == 1 && c.GetAttacksPerTurn() == 5, "move copies modifiers and keeps both parent links");
    c.Initialize(&f.city);
    check(!c.GetOuterDefenseStrengthModifier() && !c.GetInnerDefenseStrengthModifier() &&
          !c.GetAntiAirDefenseBonus() && !c.GetCityCombatBonus() && !c.GetCityFriendlyCombatBonus() &&
          !c.GetAttackRangeModifier() && !c.HasSiegeProtection() && !c.GetRangedStrikeStrengthModifier() &&
          !c.GetHitPointsModifier() && &c.GetCity() == &f.city && c.GetAttacksPerTurn() == 5,
          "component initialization preserves the separate city attack count");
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
        strength_queries();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
