#include "GameCore/Player/CultureRows.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Trade.hpp"

#include <iostream>
#include <ranges>
#include <stdexcept>

namespace {
using Simulation::Test::CultureRows::Unlock;
using namespace Simulation::PlayerEffects;

void check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

void district_traits() {
    const std::string features[]{"FEATURE_MARSH", "FEATURE_FOREST", "FEATURE_JUNGLE"};
    const std::string civics[]{"CIVIC_MEDIEVAL_FAIRES"};
    Simulation::Modifiers::ModifierArguments values{{"FeatureType", "FEATURE_FOREST"}};
    GameEffects::ArgumentProcessor args(values, {});
    GameCore::Player::Culture culture{nullptr};
    GameEffects::Effects::AdjustFeaturePrereq unlock;
    check(unlock.Initialize(args, features, civics) && unlock.civic == -1 && unlock.Apply(culture) &&
          culture.feature_unlocks.empty(), "missing civic succeeds without changing unlocks");
    values.emplace_back("CivicType", "CIVIC_MEDIEVAL_FAIRES");
    check(unlock.Initialize(args, features, civics) && unlock.Apply(culture) && !unlock.SupportsRemove() &&
          !unlock.Remove() && culture.feature_unlocks == decltype(culture.feature_unlocks){Unlock(1, 0)},
          "Vietnam woods unlock is permanent");
    values.front().value = "UNKNOWN";
    check(unlock.Initialize(args, features, civics) && unlock.Apply(culture) &&
          culture.feature_unlocks == decltype(culture.feature_unlocks){Unlock(1, 0), Unlock(-1, 0)},
          "only the civic sentinel suppresses the append");

    GameCore::Player::Districts districts{};
    Simulation::ZoningDefinition definitions[4]{};
    for (Id id : {0, 2, 3}) definitions[id].requires_population = true;
    definitions[2].present = false;
    districts.definitions = definitions;
    districts.required_features.resize(3);
    GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts restriction;
    check(restriction.Initialize(args, features) && restriction.feature == -1, "unresolved feature sentinel");
    for (const auto& feature : features) {
        values.front().value = feature;
        check(restriction.Initialize(args, features) && restriction.Apply(districts), "Vietnam feature allowance");
    }
    check(districts.required_features == std::vector<Id>{1, 1, 1} && restriction.Apply(districts) &&
          restriction.Remove(districts) && districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 0) &&
          !districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 1) && restriction.Remove(districts) &&
          districts.required_features == std::vector<Id>{1, 1, 0}, "independent feature counts and specialty gate");

    GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity gaul;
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
    GameCore::Map::IInstance map{8, 1, false, false};
    Simulation::Movement::Player owner, other;
    GameCore::Rules::Players::Shared::Instance rules{map, owner.formations[1], owner.units, 0, 3};
    rules.definitions[32] = {"UNIT_TRADER"};
    auto& units = rules.players[0];
    units.player = &owner;
    rules.players[1].player = &other;
    GameCore::Trade::Manager game{map};
    game.trader_type = 32;
    game.players[0].embark_rules = &rules;
    game.players[1].embark_rules = &rules;
    Simulation::Modifiers::ModifierArguments values{{"UnitType", "UNKNOWN"}};
    GameEffects::ArgumentProcessor args(values, {});
    GameEffects::Effects::AdjustPlayerEmbarkUnitPass effect;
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
    GameCore::Configuration::Game::Instance config;
    GameCore::Player::Instance p;
    p.id = 5;
    config.slots[5].civilization = 0x81234567;
    check(!p.IsValid(config) && static_cast<Hash>(p.GetCivilizationType(config)) == 0x81234567,
          "uninitialized player");
    p.initialized = true;
    check(p.IsValid(config) && !p.IsParticipant(), "civilization independent of alive state");
    config.slots[5].civilization = Simulation::Initialization::none;
    check(!p.IsValid(config), "live configuration change");
    p.id = 64;
    config.fallback.civilization = 0;
    check(p.IsValid(config) && p.GetCivilizationType(config) == 0, "fallback configuration");
}

void district_registry() {
    using namespace Simulation::Modifiers;
    Simulation::Test::ConstructionFixture f;
    Simulation::Test::DistrictAmountFixture live(f);
    auto& district = live.site.instance;
    constexpr std::array names{
        "EFFECT_ADJUST_PLAYER_DISTRICT_AIR_SLOTS", "EFFECT_ADJUST_DISTRICT_EXTRA_ENTERTAINMENT",
        "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT", "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE",
        "EFFECT_ADJUST_DISTRICT_PROPERTY", "EFFECT_ADJUST_DISTRICT_TOURISM_CHANGE",
        "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS", "EFFECT_ASSIGN_DISTRICT_PROPERTY"
    };
    ModifierRegistry registry;
    for (auto name : names | std::views::reverse)
        registry.rows.push_back({0, GameCore::Utilities::MakeHash(name), 1});
    RegisterEffects(registry, live.effects);
    RegisterEffects(registry, live.effects);
    check(registry.effects.size() == names.size(), "one factory for each district effect");
    std::vector<Effect> active;
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == GameCore::Utilities::MakeHash(names[i]), "XP2 startup order");
        live.definition->arguments = {{"Amount", std::to_string(i + 1)}, {"Amount", "99"},
                                      {"Key", i == 4 ? "counter" : "label"}, {"Value", "district"}};
        auto effect = factory->create(live.definition, live.owner);
        check(effect && !effect->apply(live.objects.MakeObject(&f.city), i) &&
              effect->apply(live.subject, i), "registered district subject dispatch");
        active.push_back(std::move(*effect));
    }
    const auto counter = GameCore::Utilities::MakeHash("counter");
    const auto label = GameCore::Utilities::MakeHash("label");
    const auto& properties = district.GetDynamicProperties();
    check(district.GetAirSlotsModifier() == 1 && district.GetExtraEntertainment() == 2 &&
          district.GetExtraRegionalEntertainment() == 3 && district.GetExtraRegionalRange() == 4 &&
          properties.at(counter).AsInt() == 5 && district.GetTourismChange() == 6 &&
          district.GetWithinOneHexEspionageDefenseBonus() == 7 &&
          std::string_view(properties.at(label).AsString()) == "district", "independent live district state");
    for (unsigned i = 0; i < active.size(); ++i)
        check(active[i].remove(live.subject, i), "registered district removal");
    check(!district.GetAirSlotsModifier() && !district.GetExtraEntertainment() &&
          !district.GetExtraRegionalEntertainment() && !district.GetExtraRegionalRange() &&
          !properties.at(counter).AsInt() && !district.GetTourismChange() &&
          !district.GetWithinOneHexEspionageDefenseBonus() && !properties.contains(label), "undo district state");
}

void air_slots() {
    Simulation::Test::ConstructionFixture f;
    Simulation::Test::DistrictAmountFixture live(f);
    auto& district = live.site.work;
    Simulation::CaptureDistrict view{district.GetComponentID(f.yields), district.plot, 5};
    view.district = &district;
    auto adjust = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustDistrictAirSlots>(live, "-1.00390625");
    auto& dirty = live.Dirty("m_iAirSlotsModifier");
    dirty = false;
    check(adjust->Apply(live.subject, 1) && dirty && adjust->Apply(live.subject, 2) && view.GetAirSlots() == 1 &&
          adjust->Remove(live.subject, 1) && view.GetAirSlots() == 3, "district modifiers accumulate on the placement");
    dirty = false;
    ++district.id;
    check(!adjust->Apply(live.subject, 1) && !adjust->Remove(live.subject, 1) && !dirty && view.GetAirSlots() == 3,
          "stale component rejects both edits");
    --district.id;
    check(adjust->Remove(live.subject, 2) && view.GetAirSlots() == 5, "remaining modifier unwinds");
    dirty = false;
    live.definition->arguments.clear();
    check(adjust->Initialize(live.params) && adjust->Remove(live.subject, 3) && dirty && view.GetAirSlots() == 5,
          "missing Amount resets to zero but still assigns the archived field");

    Simulation::Movement::Unit movement;
    Simulation::Combat::MeleeUnit health;
    Simulation::SkipTurn::Operations operations;
    Simulation::TurnUnit unit{movement, health, operations};
    Simulation::RebaseMember member{unit, nullptr, 2};
    GameEffects::Effects::GrantAirSlots grant;
    check(grant.Initialize({.amount_q8 = 767}) && grant.amount == 2 && grant.Apply(member) &&
          member.GetAirSlots() == 4 && grant.Remove(member) && member.GetAirSlots() == 2,
          "unit slot count uses whole signed amount");
    check(grant.Initialize({.amount_q8 = -1}) && grant.Apply(member) && member.extra_air_slots == -1 &&
          grant.Initialize({}) && grant.Remove(member) && member.extra_air_slots == -1,
          "negative unit amounts round down and defaults clear the previous amount");
}

void recommission() {
    GameCore::Map::IInstance map{6, 5, false, false};
    GameCore::Game::Fallout::Manager manager{map};
    manager.buildings = {{false, 0}, {true, {}}, {true, 1}, {true, 2}, {true, 3}};
    GameCore::Player::Religion religion{0};
    GameCore::City::Instance city{{0, 12}, religion};
    city.buildings.entries = {{0}, {}, {3, -1, true}, {4}};
    manager.AddNuclearReactor(3, 0);
    manager.AddNuclearReactor(4, 0);
    manager.UpdateNuclearReactorStatus();
    std::vector<Id> reports;
    manager.report_reset = [&](Id plot) { reports.push_back(plot); };
    GameEffects::Effects::CityRecommissionReactor effect;
    city.identity.location = Simulation::PlotCoord::Default();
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
    GameCore::Player::Instance p;
    using GameCore::RandomEventTypes;
    p.SetAvoidedRandomEvents(RandomEventTypes(-1));
    check(p.avoided_events.empty(), "sentinel rejected");
    p.SetAvoidedRandomEvents(RandomEventTypes(32));
    p.SetAvoidedRandomEvents(RandomEventTypes(32));
    p.SetAvoidedRandomEvents(RandomEventTypes(-7));
    p.RemoveAvoidedRandomEvents(RandomEventTypes(9));
    check(p.GetAvoidedRandomEvents(RandomEventTypes(-7)) && p.avoided_events.size() == 3, "non-sentinel negative");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(p.avoided_events == std::vector<Id>{32,32}, "pop tail on non-tail match");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(p.GetAvoidedRandomEvents(RandomEventTypes(32)), "one entry remains");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(!p.GetAvoidedRandomEvents(RandomEventTypes(32)), "each removal pops one entry");
}

void terrain() {
    GameCore::Player::Instance p;
    p.terrain_work_impassable.resize(2);
    Simulation::PlotYield::Player view;
    view.terrain_work_source = &p.terrain_work_impassable;
    GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier plus, minus;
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
    GameCore::Player::Instance p;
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
    GameEffects::Effects::AdjustRandomEventNoUnitDamage protect, expose;
    check(protect.Initialize({.random_event_type = -42, .no_damage = true}) &&
          expose.Initialize({.random_event_type = 1}) && expose.Apply(p) &&
          protect.Apply(p, lookup) && !p.GetRandomEventNoUnitDamage(1) &&
          expose.Remove(p) && p.GetRandomEventNoUnitDamage(-42, lookup) &&
          protect.Remove(p, lookup) && !p.GetRandomEventNoUnitDamage(1), "signed immunity count");
    GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer change;
    check(AsInt(-1) == -1 && AsInt(511) == 1 && change.Initialize({.random_event_type = -42,
          .amount_q8 = -257}) && change.Apply(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(1) == -2 && change.Remove(p, lookup) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(-42, lookup) == 0, "signed Q8 opposing bonus");
    p.ChangeRandomEventModifiedDamageOpposingPlayer(INT32_MIN, 2);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(-1, 2);
    check(p.GetRandomEventModifiedDamageOpposingPlayer(2) == INT32_MAX, "opposing counter wrap");
}

void carbon() {
    GameCore::Player::Instance p;
    Id type = 0;
    for (const char* name : {"RESOURCE_USAGE_BUILDING", "RESOURCE_USAGE_PROJECT",
                             "RESOURCE_USAGE_ROUTE", "RESOURCE_USAGE_UNIT"}) {
        GameEffects::Effects::AdjustCO2GenerationReduction effect;
        check(NameToResourceUsageType(GameCore::Utilities::MakeHash(name)) == type &&
              effect.Initialize({.amount_q8 = 777, .resource_usage_type = name}) &&
              effect.Apply(p) && p.co2_reductions[type] == 3 &&
              effect.Remove(p) && !p.co2_reductions[type], "usage lookup and round trip");
        ++type;
    }
    p.ChangeCO2GenerationReduction(4, 10);
    GameEffects::Effects::AdjustCO2GenerationReduction missing;
    check(NameToResourceUsageType(0) == -1 && missing.Initialize({.amount_q8 = 512}) &&
          missing.Apply(p) && p.co2_reductions == std::array<Id,4>{}, "invalid resource usage");
}
} // namespace

int main() try {
    district_traits();
    embark_pass();
    validity();
    district_registry();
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

// XP2 test 0x25e7f40 AdjustCO2GenerationReduction::AdjustCO2GenerationReduction

// XP2 test 0x2489a40 AdjustFeaturePrereq::AdjustFeaturePrereq

// XP2 test 0x2494180 AdjustPlayerEmbarkUnitPass::AdjustPlayerEmbarkUnitPass

// XP2 test 0x2606700 AdjustPlayerTerrainWorkImpassableModifier::AdjustPlayerTerrainWorkImpassableModifier

// XP2 test 0x2609cc0 AdjustRandomEventModifiedDamageOpposingPlayer::AdjustRandomEventModifiedDamageOpposingPlayer

// XP2 test 0x260a220 AdjustRandomEventNoUnitDamage::AdjustRandomEventNoUnitDamage

// XP2 test 0x2618430 CityRecommissionReactor::CityRecommissionReactor

// XP2 test 0x24e1f00 GrantAirSlots::GrantAirSlots

// XP2 test 0x24f5bd0 PlayerAdjustFeatureRequiredForSpecialtyDistricts::PlayerAdjustFeatureRequiredForSpecialtyDistricts

// XP2 test 0x24f6bd0 PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity
