#include "c6/religion_effects.hpp"
#include "unit_owner_fixture.hpp"

#include <iostream>
#include <limits>

namespace {
using namespace owner_tests;
using namespace c6::religion_effects;

void unit_modifiers() {
    UnitReligion unit;
    unit.SetEvictPercent(22);
    AdjustUnitEvictPercent evict;
    check(evict.Initialize(-257) && evict.Apply(unit) && unit.GetEvictPercent() == 20 &&
          evict.Remove(unit) && unit.GetEvictPercent() == 22, "eviction signed Q8");
    AdjustUnitForeignSpread foreign;
    check(foreign.Initialize(33 * 256 + 1) && foreign.Apply(unit) &&
          unit.GetForeignSpreadModifier() == 33 && foreign.Remove(unit) &&
          unit.GetForeignSpreadModifier() == 0, "foreign pressure");
    AdjustUnitNoForeignSpread domestic;
    check(domestic.Initialize() && domestic.Apply(unit) && !unit.IsNoForeignSpread() &&
          domestic.Remove(unit) && unit.IsNoForeignSpread(), "inverse of configured flag on removal");
    AdjustUnitLandVictorySpread victory;
    check(victory.Initialize(false) && !victory.enable && victory.Apply(unit) &&
          victory.Apply(unit) && victory.Remove(unit) && unit.IsLandVictorySpread() &&
          victory.Remove(unit) && !unit.IsLandVictorySpread(), "counter independent of argument");

    AdjustUnitInitiationYield flat;
    unit.SetInitiationAmount(3);
    check(flat.Initialize(-257, 5) && flat.Apply(unit) && unit.GetInitiationYield() == 5 &&
          unit.GetInitiationAmount() == -2 && flat.Remove(unit) && unit.GetInitiationYield() == -1 &&
          unit.GetInitiationAmount() == 0, "flat removal clears both fields");
    AdjustUnitInitiationYieldPopulation scaled;
    check(scaled.Initialize(513, 2) && scaled.Apply(unit) && scaled.Apply(unit) &&
          unit.GetInitiationYieldPopulation(2) == 4 && scaled.Remove(unit) &&
          unit.GetInitiationYieldPopulation(2) == 0, "population removal erases every match");
    check(scaled.Initialize() && scaled.yield == -1 && scaled.amount == 0 &&
          flat.Initialize() && flat.yield == -1 && flat.amount == 0, "missing yield and amount");
}

void charges() {
    Fixture f;
    auto& actor = *f.grants.InitUnit(0, apostle, center);
    auto& unit = actor.religion;
    PlayerUnits units;
    units.ChangeExtraSpreadCharges(-1);
    AdjustUnitSpreadCharges spread;
    const auto owner = std::make_shared<requirements::ModifierObject>(8);
    const auto resolve = [&](const auto& object) { return object == owner ? &units : nullptr; };
    check(spread.Initialize(owner, 3 * 256 + 17) && spread.amount == 3, "retain owner, shift amount");
    spread.AttachModifier(1, resolve);
    check(units.extra_spread_charges == 2, "attached to player units");
    spread.DetachModifier(9, resolve);
    check(units.extra_spread_charges == -1, "detached without checking modifier id");
    check(spread.Initialize({}, 3 * 256), "absent player interface");
    spread.AttachModifier(1, resolve);
    spread.DetachModifier(1, resolve);
    check(units.extra_spread_charges == -1, "no player change");
    check(spread.Apply(unit, f) && unit.GetSpreadCharges() == 6 &&
          spread.Remove(actor, f, f.lifetime) && unit.GetSpreadCharges() == 3 &&
          !actor.health.delayed_death, "unit effect while charges positive");
    f.trace.clear();
    check(spread.Remove(actor, f, f.lifetime) && actor.health.delayed_death &&
          unit.GetSpreadCharges() == 0 && f.trace == "event death sight ", "zero after removal kills");
    f.trace.clear();
    check(spread.Apply(unit, f) && spread.Remove(actor, f, f.lifetime) && f.trace.empty(),
          "zero charges skip both updates");
    auto& second = *f.grants.InitUnit(0, warrior, center);
    AdjustBuildingSpreadCharges building;
    check(building.Initialize(257) && building.Apply(second.religion, f) &&
          second.religion.GetSpreadCharges() == 1 && building.Remove(second.religion, f) &&
          second.religion.GetSpreadCharges() == 0 && !second.health.delayed_death,
          "building changes uncharged unit and leaves it alive");
    check(building.Apply(second.religion, f) && spread.Remove(second, f, f.lifetime) &&
          second.religion.GetSpreadCharges() == -2 && !second.health.delayed_death,
          "negative result bypasses exact zero kill");
    f.unchanged_rng();
}

void beliefs() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, center}, {2, 1, {0, 2}}};
    AdjustFaithPeacefulReligionFounders income;
    const rel::MajorDiplomacy majors[]{{0, false, false}, {1, true, false}};
    check(income.Initialize(767) && income.Apply(p) &&
          p.GetFaithFromPeacefulReligionFounders(game, majors) == 4 &&
          income.Remove(p) && p.faith_per_peaceful_founder == 0, "faith per peaceful founder");
    AdjustGainsAllFollowerBeliefs all;
    p.SetGainsAllFollowerBeliefs(false);
    check(all.Initialize(true) && all.Apply(p) && p.GainsAllFollowerBeliefs() &&
          all.Remove(p) && !p.GainsAllFollowerBeliefs(), "all follower beliefs");
    AdjustGainsFounderBeliefMajorityReligion majority;
    p.SetFounderBeliefOfMajorityReligion(false);
    check(majority.Initialize(true) && majority.Apply(p) && p.GainsFounderBeliefOfMajorityReligion() &&
          majority.Remove(p) && !p.GainsFounderBeliefOfMajorityReligion(), "majority founder benefit");
    AdoptAllyFoundedReligions adopt;
    p.SetAdoptsAllyFoundedReligions(false);
    p.suzerain = 1;
    City city{1, 0};
    rel::CityView view{city, p, center};
    CityReligion local{&view};
    check(adopt.Initialize(true) && adopt.Apply(p) && p.AdoptsAllyFoundedReligions() &&
          local.ComputeReligiousMajority(game) == 2 && adopt.Remove(p) &&
          !p.AdoptsAllyFoundedReligions() && local.ComputeReligiousMajority(game) == -1,
          "suzerain adoption and removal");

    AdjustReligionAwardsEnvoy envoy;
    AdjustReligionEnableAutoSpread automatic;
    auto* row = game.EditReligion(2);
    row->SetAwardsEnvoy(false);
    row->SetAutoSpreadsToNewCities(false);
    check(envoy.Initialize(true) && !envoy.Apply(game, -1) && envoy.Apply(game, 2) &&
          !envoy.Remove(game, 2) && row->IsAwardsEnvoy(), "envoy survives failed remove");
    check(automatic.Initialize(true) && !automatic.Apply(game, 8) && automatic.Apply(game, 2) &&
          !automatic.Remove(game, 2) && row->IsAutoSpreadsToNewCities(), "auto spread survives remove");
    check(!game.GetReligion(1)->IsAwardsEnvoy() && !game.GetReligion(1)->IsAutoSpreadsToNewCities(),
          "other religion unchanged");
    f.unchanged_rng();
}

void pressure() {
    Fixture f;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, {2, 1}}, {2, 1, {0, 2}}};
    PlayerReligion player{0}, rival{1};
    City city{2, 0};
    rel::CityView first{city, player, center}, second{city, rival, {2, 4}};
    CityReligion source{&first}, target{&second};
    source.majority = 1;
    target.majority = 2;
    const auto pressure = [&] { return player.GetAdjacentCityReligiousPressure(1, source, target, game); };
    player.ChangeSpreadDistance(-9);
    check(player.GetSpreadDistance() == 1 && pressure() == 0, "out of range");
    AdjustReligiousSpreadDistance distance;
    check(distance.Initialize(511) && !distance.SupportsRemove() && distance.Apply(player) &&
          player.GetSpreadDistance() == 2 && pressure() == 256, "inclusive distance");
    AdjustReligiousSpreadStrength strength;
    player.SetSpreadModifier(7, 8, 9);
    check(strength.Initialize(25 * 256, 3, 25 * 256 + 1) && strength.Apply(player) &&
          player.spread_tech == 3 && pressure() == 320, "replace prior spread strength");
    player.has_spread_tech = true;
    check(pressure() == 384, "enhancing technology");
    AdjustCityReligionPressure city_bonus;
    check(city_bonus.Initialize(-1) && city_bonus.Apply(source) && pressure() == 381 &&
          city_bonus.Remove(source) && pressure() == 384, "city pressure stacks before division");
    AdjustCityReligionIgnorePressure ignore;
    check(ignore.Initialize(true) && ignore.Apply(target) && pressure() == 0 &&
          ignore.Remove(target) && pressure() == 384, "foreign pressure blocked");
    check(strength.Remove(player) && player.spread_tech == -1 && player.tech_modifier == 0 &&
          pressure() == 256 && distance.Remove(player) && pressure() == 0,
          "reset strength and directly reverse distance");
    player.spread_distance = std::numeric_limits<Id>::max();
    player.ChangeSpreadDistance(1);
    check(player.GetSpreadDistance() == std::numeric_limits<Id>::min(), "signed distance wraps");
    f.unchanged_rng();
}
} // namespace

int main() {
    try {
        unit_modifiers();
        charges();
        beliefs();
        pressure();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
