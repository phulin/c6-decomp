#include "c6/player_effects.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/plot_yield.hpp"
#include "c6/fallout.hpp"
#include "c6/found_city.hpp"
#include "c6/rebase.hpp"
#include "c6/starting_grants.hpp"
#include "c6/trade.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::player_effects;

void check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

void district_traits() {
    const std::string features[]{"FEATURE_MARSH", "FEATURE_FOREST", "FEATURE_JUNGLE"};
    const std::string civics[]{"CIVIC_MEDIEVAL_FAIRES"};
    c6::modifiers::ModifierArguments values{{"FeatureType", "FEATURE_FOREST"}};
    c6::modifiers::ArgumentProcessor args(values, {});
    c6::civics::PlayerCulture culture{nullptr};
    AdjustFeaturePrereq unlock;
    check(unlock.Initialize(args, features, civics) && unlock.civic == -1 && unlock.Apply(culture) &&
          culture.feature_unlocks.empty(), "missing civic succeeds without changing unlocks");
    values.emplace_back("CivicType", "CIVIC_MEDIEVAL_FAIRES");
    check(unlock.Initialize(args, features, civics) && unlock.Apply(culture) && !unlock.SupportsRemove() &&
          !unlock.Remove() && culture.feature_unlocks == decltype(culture.feature_unlocks){{1, 0}},
          "Vietnam woods unlock is permanent");
    values.front().value = "UNKNOWN";
    check(unlock.Initialize(args, features, civics) && unlock.Apply(culture) &&
          culture.feature_unlocks == decltype(culture.feature_unlocks){{1, 0}, {-1, 0}},
          "only the civic sentinel suppresses the append");

    c6::PlayerDistrictProduction districts{};
    c6::ZoningDefinition definitions[4]{};
    for (Id id : {0, 2, 3}) definitions[id].requires_population = true;
    definitions[2].present = false;
    districts.definitions = definitions;
    districts.required_features.resize(3);
    PlayerAdjustFeatureRequiredForSpecialtyDistricts restriction;
    check(restriction.Initialize(args, features) && restriction.feature == -1, "unresolved feature sentinel");
    for (const auto& feature : features) {
        values.front().value = feature;
        check(restriction.Initialize(args, features) && restriction.Apply(districts), "Vietnam feature allowance");
    }
    check(districts.required_features == std::vector<Id>{1, 1, 1} && restriction.Apply(districts) &&
          restriction.Remove(districts) && districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 0) &&
          !districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 1) && restriction.Remove(districts) &&
          districts.required_features == std::vector<Id>{1, 1, 0}, "independent feature counts and specialty gate");

    PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity gaul;
    values.clear();
    districts.no_adjacent_city.resize(4);
    check(gaul.Initialize(args) && gaul.Apply(districts) && gaul.Apply(districts) &&
          districts.no_adjacent_city == std::vector<Id>{2, 0, 0, 2}, "Gaul skips absent and ordinary districts");
    definitions[2].present = true;
    check(gaul.Remove(districts) && districts.no_adjacent_city == std::vector<Id>{1, 0, -1, 1},
          "removal visits the live definitions again");
    districts.definitions = {};
    check(gaul.Apply(districts) && gaul.Remove(districts) &&
          districts.no_adjacent_city == std::vector<Id>{1, 0, -1, 1}, "empty definition collection succeeds");
}

void embark_pass() {
    c6::Map map{8, 1, false, false};
    c6::movement::Player owner, other;
    c6::movement::Placement rules{map, owner.formations[1], owner.units, 0, 3};
    rules.definitions[32] = {"UNIT_TRADER"};
    auto& units = rules.players[0];
    units.player = &owner;
    rules.players[1].player = &other;
    c6::trade::Manager game{map};
    game.trader_type = 32;
    game.players[0].embark_rules = &rules;
    game.players[1].embark_rules = &rules;
    c6::modifiers::ModifierArguments values{{"UnitType", "UNKNOWN"}};
    c6::modifiers::ArgumentProcessor args(values, {});
    AdjustPlayerEmbarkUnitPass effect;
    check(effect.Initialize(args, rules) && effect.unit == -1 && effect.Apply(units) && effect.Remove(units) &&
          units.embark_passes.empty() && !game.IsWaterRouteAllowed(0), "unknown unit is a successful no-op");
    values.front().value = "UNIT_TRADER";
    check(effect.Initialize(args, rules) && effect.unit == 32 && effect.Apply(units) && effect.Apply(units) &&
          game.IsWaterRouteAllowed(0) && !game.IsWaterRouteAllowed(1), "trader pass is owner-specific");
    owner.civilization_level = 0xd959ec24;
    check(!game.IsWaterRouteAllowed(0), "live embarkation veto precedes the trader pass");
    owner.civilization_level = 0;
    check(effect.Remove(units) && game.IsWaterRouteAllowed(0) && effect.Remove(units) &&
          !game.IsWaterRouteAllowed(0), "water route loses eligibility after the last pass");
    values.clear();
    check(effect.Initialize(args, rules) && effect.unit == -1, "absent UnitType resets previous index");
}

void validity() {
    c6::initialization::Configuration config;
    Player p;
    p.id = 5;
    config.slots[5].civilization = 0x81234567;
    check(!p.IsValid(config) && static_cast<Hash>(p.GetCivilizationType(config)) == 0x81234567,
          "uninitialized player");
    p.initialized = true;
    check(p.IsValid(config) && !p.IsParticipant(), "civilization independent of alive state");
    config.slots[5].civilization = c6::initialization::none;
    check(!p.IsValid(config), "live configuration change");
    p.id = 64;
    config.fallback.civilization = 0;
    check(p.IsValid(config) && p.GetCivilizationType(config) == 0, "fallback configuration");
}

void air_slots() {
    c6::plot_yield::DistrictState state{2};
    c6::DistrictWork district{state, 12};
    c6::CaptureDistrict view{{3, 3, 19}, 12, 5};
    view.district = &district;
    AdjustDistrictAirSlots adjust;
    check(adjust.Initialize({.amount_q8 = -257}) && adjust.amount == -2 &&
          adjust.Apply(district) && adjust.Apply(district) && view.GetAirSlots() == 1 &&
          adjust.Remove(district) && view.GetAirSlots() == 3, "district modifiers accumulate on the placement");
    check(adjust.Initialize({}) && adjust.Remove(district) && view.GetAirSlots() == 3,
          "missing amount resets the effect to zero");

    c6::movement::Unit movement;
    c6::combat::MeleeUnit health;
    c6::skip_turn::Operations operations;
    c6::TurnUnit unit{movement, health, operations};
    c6::RebaseMember member{unit, nullptr, 2};
    GrantAirSlots grant;
    check(grant.Initialize({.amount_q8 = 767}) && grant.amount == 2 && grant.Apply(member) &&
          member.GetAirSlots() == 4 && grant.Remove(member) && member.GetAirSlots() == 2,
          "unit slot count uses whole signed amount");
    check(grant.Initialize({.amount_q8 = -1}) && grant.Apply(member) && member.extra_air_slots == -1 &&
          grant.Initialize({}) && grant.Remove(member) && member.extra_air_slots == -1,
          "negative unit amounts round down and defaults clear the previous amount");
}

void recommission() {
    c6::Map map{6, 5, false, false};
    c6::world::Fallout manager{map};
    manager.buildings = {{false, 0}, {true, {}}, {true, 1}, {true, 2}, {true, 3}};
    c6::religion::PlayerReligion religion{0};
    c6::found_city::Record city{{0, 12}, religion};
    city.buildings.entries = {{0}, {}, {3, -1, true}, {4}};
    manager.AddNuclearReactor(3, 0);
    manager.AddNuclearReactor(4, 0);
    manager.UpdateNuclearReactorStatus();
    std::vector<Id> reports;
    manager.report_reset = [&](Id plot) { reports.push_back(plot); };
    CityRecommissionReactor effect;
    city.identity.location = c6::PlotCoord::Default();
    check(effect.Initialize() && !effect.Apply(city, manager) && manager.GetReactorAge(3) == 1,
          "invalid city location bypasses building lookup");
    city.identity.location = {1, 1};
    check(effect.Apply(city, manager) && !manager.GetReactorAge(3) && manager.GetReactorAge(4) == 1 &&
          reports == std::vector<Id>{3}, "first located reactor only, including a pillaged one");
    check(!effect.Remove(city) && !manager.GetReactorAge(3), "removal cannot undo age reset");
    manager.RemoveNuclearReactor(3);
    check(effect.Apply(city, manager) && reports.size() == 1 && manager.GetReactorAge(4) == 1,
          "success depends on the building location even if the age record is absent");
    city.buildings.entries.resize(2);
    check(!effect.Apply(city, manager), "no located reactor");
}

void avoidance() {
    Player p;
    AdjustPlayerRandomEventsAvoided avoid;
    check(avoid.Initialize({}) && avoid.Apply(p) && p.avoided_events.empty(), "sentinel rejected");
    check(avoid.Initialize({.random_event_type = 32}) && avoid.Apply(p) && avoid.Apply(p),
          "duplicate entries");
    p.SetAvoidedRandomEvents(-7);
    p.RemoveAvoidedRandomEvents(9);
    check(p.GetAvoidedRandomEvents(-7) && p.avoided_events.size() == 3 &&
          avoid.Remove(p) && p.avoided_events == std::vector<Id>{32,32},
          "pop tail on non-tail match");
    p.RemoveAvoidedRandomEvents(32);
    check(p.GetAvoidedRandomEvents(32) && avoid.Remove(p) && !p.GetAvoidedRandomEvents(32),
          "each removal pops one entry");
}

void terrain() {
    Player p;
    p.terrain_work_impassable.resize(2);
    c6::plot_yield::Player view;
    view.terrain_work_source = &p.terrain_work_impassable;
    AdjustPlayerTerrainWorkImpassableModifier plus, minus;
    check(plus.Initialize({.terrain_type = 1, .ignore = true}) &&
          minus.Initialize({.terrain_type = 1}) && minus.Apply(p) && p.terrain_work_impassable[1] == -1,
          "false reduces work permission");
    check(plus.Apply(p) && !view.GetTerrainWorkImpassable(1) &&
          minus.Remove(p) && view.GetTerrainWorkImpassable(1) &&
          plus.Remove(p) && !view.GetTerrainWorkImpassable(1), "live terrain counter");
    p.ChangeTerrainWorkImpassable(INT32_MAX, 0);
    p.ChangeTerrainWorkImpassable(1, 0);
    check(p.terrain_work_impassable[0] == INT32_MIN, "signed counter wraps");
}

void hazards() {
    Player p;
    p.random_event_no_unit_damage.resize(3);
    p.opposing_damage.resize(3);
    Id calls = 0;
    auto lookup = [&](Id key) {
        ++calls;
        return key == -42 ? 1 : key == 123 ? -2 : key;
    };
    p.ChangeRandomEventNoUnitDamage(1, -1, lookup);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(10, -1, lookup);
    check(!p.GetRandomEventNoUnitDamage(-1, lookup) &&
          !p.GetRandomEventModifiedDamageOpposingPlayer(-1, lookup) && calls == 0, "skip sentinel");
    for (Id key : {3, 123}) {
        p.ChangeRandomEventNoUnitDamage(5, key, lookup);
        p.ChangeRandomEventModifiedDamageOpposingPlayer(7, key, lookup);
        check(!p.GetRandomEventNoUnitDamage(key, lookup) &&
              !p.GetRandomEventModifiedDamageOpposingPlayer(key, lookup), "index out of bounds");
    }
    AdjustRandomEventNoUnitDamage protect, expose;
    check(protect.Initialize({.random_event_type = -42, .no_damage = true}) &&
          expose.Initialize({.random_event_type = 1}) && expose.Apply(p) &&
          protect.Apply(p, lookup) && !p.GetRandomEventNoUnitDamage(1) &&
          expose.Remove(p) && p.GetRandomEventNoUnitDamage(-42, lookup) &&
          protect.Remove(p, lookup) && !p.GetRandomEventNoUnitDamage(1), "signed immunity count");
    AdjustRandomEventModifiedDamageOpposingPlayer change;
    check(AsInt(-1) == -1 && AsInt(511) == 1 && change.Initialize({.random_event_type = -42,
          .amount_q8 = -257}) && change.Apply(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(1) == -2 && change.Remove(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(-42, lookup) == 0, "signed Q8 opposing bonus");
    p.ChangeRandomEventModifiedDamageOpposingPlayer(INT32_MIN, 2);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(-1, 2);
    check(p.GetRandomEventModifiedDamageOpposingPlayer(2) == INT32_MAX, "opposing counter wrap");
}

void carbon() {
    Player p;
    Id type = 0;
    for (const char* name : {"RESOURCE_USAGE_BUILDING", "RESOURCE_USAGE_PROJECT",
                             "RESOURCE_USAGE_ROUTE", "RESOURCE_USAGE_UNIT"}) {
        AdjustCO2GenerationReduction effect;
        check(NameToResourceUsageType(c6::initialization::MakeHash(name)) == type &&
              effect.Initialize({.amount_q8 = 777, .resource_usage_type = name}) &&
              effect.Apply(p) && p.co2_reductions[type] == 3 &&
              effect.Remove(p) && !p.co2_reductions[type], "usage lookup and round trip");
        ++type;
    }
    p.ChangeCO2GenerationReduction(4, 10);
    AdjustCO2GenerationReduction missing;
    check(NameToResourceUsageType(0) == -1 && missing.Initialize({.amount_q8 = 512}) &&
          missing.Apply(p) && p.co2_reductions == std::array<Id,4>{}, "invalid resource usage");
}
} // namespace

int main() try {
    district_traits();
    embark_pass();
    validity();
    air_slots();
    recommission();
    avoidance();
    terrain();
    hazards();
    carbon();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCO2GenerationReduction
// XP2 test 0x2437530
void test_0x2437530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437530";
}
// XP2 test 0x25e7f40
void test_0x25e7f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e7f40";
}
// XP2 test 0x23ce2f0
void test_0x23ce2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce2f0";
}
// XP2 test 0x23ce300
void test_0x23ce300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAirSlots
// XP2 test 0x2431860
void test_0x2431860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431860";
}
// XP2 test 0x2480e30
void test_0x2480e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2480e30";
}
// XP2 test 0x234a0c0
void test_0x234a0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a0c0";
}
// XP2 test 0x234a0d0
void test_0x234a0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomEventsAvoided
// XP2 test 0x2437f40
void test_0x2437f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437f40";
}
// XP2 test 0x26025d0
void test_0x26025d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26025d0";
}
// XP2 test 0x23d4220
void test_0x23d4220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4220";
}
// XP2 test 0x23d4230
void test_0x23d4230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier
// XP2 test 0x24380c0
void test_0x24380c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24380c0";
}
// XP2 test 0x2606700
void test_0x2606700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2606700";
}
// XP2 test 0x23d53f0
void test_0x23d53f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d53f0";
}
// XP2 test 0x23d5400
void test_0x23d5400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer
// XP2 test 0x2438200
void test_0x2438200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438200";
}
// XP2 test 0x2609cc0
void test_0x2609cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2609cc0";
}
// XP2 test 0x23d62b0
void test_0x23d62b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d62b0";
}
// XP2 test 0x23d62c0
void test_0x23d62c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d62c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventNoUnitDamage
// XP2 test 0x2438220
void test_0x2438220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438220";
}
// XP2 test 0x260a220
void test_0x260a220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260a220";
}
// XP2 test 0x23d63d0
void test_0x23d63d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d63d0";
}
// XP2 test 0x23d63e0
void test_0x23d63e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d63e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityRecommissionReactor
// XP2 test 0x2438850
void test_0x2438850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438850";
}
// XP2 test 0x2618430
void test_0x2618430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2618430";
}
// XP2 test 0x23d98e0
void test_0x23d98e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d98e0";
}
// XP2 test 0x23d98f0
void test_0x23d98f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d98f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAirSlots
// XP2 test 0x2434350
void test_0x2434350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434350";
}
// XP2 test 0x24e1f00
void test_0x24e1f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e1f00";
}
// XP2 test 0x23699e0
void test_0x23699e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23699e0";
}
// XP2 test 0x23699f0
void test_0x23699f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23699f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEmbarkUnitPass
// XP2 test 0x2432020
void test_0x2432020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432020";
}
// XP2 test 0x2494180
void test_0x2494180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2494180";
}
// XP2 test 0x234e4e0
void test_0x234e4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e4e0";
}
// XP2 test 0x234e4f0
void test_0x234e4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e4f0";
}
#endif // XP2 scaffold
