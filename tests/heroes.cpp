#include "c6/heroes.hpp"
#include "c6/turn.hpp"
#include "c6/archaeology.hpp"
#include "c6/city_transfer.hpp"
#include "c6/discovery.hpp"
#include "c6/player_grants.hpp"
#include "c6/training.hpp"
#include "c6/village.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void test_allowance() {
    identity::Context context;
    heroes::Manager m{context};
    check(!m.IsActive() && !m.IsAllowedToUse(1), "capability disabled");
    m.enabled = true;
    check(m.IsActive() && m.IsAllowedToUse(1), "no local player");
    m.local = 0;
    m.allowances = {{1, 2}, {2, 1}, {3, 3}};
    check(!m.IsAllowedToUse(0) && !m.IsAllowedToUse(1) && m.IsAllowedToUse(2),
          "single player checks the unit owner");
    m.multiplayer = true;
    m.human = {1, 2, 3, 4};
    check(m.IsAllowedToUse(0) && m.IsAllowedToUse(1) && m.IsAllowedToUse(2) &&
          !m.IsAllowedToUse(3) && !m.IsAllowedToUse(4), "multiplayer allowance and AI exemption");
}

void test_hero() {
    Map map{44, 26, true, false};
    City local{3, 0}, foreign{3, 0}, capital{3, 0};
    identity::CulturalIdentity a{local, 0, {2, 12}, 0}, b{foreign, 1, {43, 12}, 1},
                               c{capital, 1, {1, 12}, 1};
    identity::Player owners[]{{.id=1}, {.id=0}};
    const identity::CulturalIdentity* cities[]{&a, &b, &c};
    identity::Context ctx{.map=&map, .alive=owners, .cities=cities};
    heroes::Manager m{ctx};
    m.enabled = true;
    m.cities = {{0, {&a}}, {1, {&b, &c}}};
    movement::Unit unit{};
    combat::MeleeUnit health{};
    skip_turn::Operations operations{};
    TurnUnit state{unit, health, operations};
    state.location = {0, 12};
    state.hero_class = 3;
    heroes::Hero hero{&state, m};
    heroes::Hero{nullptr, m}.DoEndTurn();
    check(hero.GetClass() == 3 && !hero.GetClassDefinition() &&
          !m.CalculateLoyaltyChangePerTurn(a, nullptr), "absent parent or definition");
    m.classes[3] = {1, -3};
    check(hero.GetClassDefinition() == &m.classes.at(3) &&
          !m.CalculateLoyaltyChangePerTurn(b, &state), "ordinary unit");
    health.hero = true;
    check(!m.CalculateLoyaltyChangePerTurn(a, &state) &&
          m.CalculateLoyaltyChangePerTurn(b, &state) == -3 * 256, "wrap and inclusive radius");
    m.classes[3].radius = 0;
    check(!m.CalculateLoyaltyChangePerTurn(b, &state), "disabled radius");
    m.classes[3].radius = 2;
    a.loyalty_q8 = 90 * 256;
    b.loyalty_q8 = 50 * 256;
    c.loyalty_q8 = 80 * 256;
    c.always_loyal = 1;
    std::vector<int> reports;
    m.report = [&](const auto& city, int amount) {
        check(city.last_change_q8 == amount * 256, "report follows live loyalty change");
        reports.push_back(city.owner);
    };
    health.combat_modifier = std::numeric_limits<int>::max();
    state.ChangeCombatStrengthModifier(1);
    state.ChangeRangedStrengthModifier(-3);
    check(health.combat_modifier == std::numeric_limits<int>::min() &&
          state.ranged_modifier == -3, "signed modifier wrap");
    health.combat_modifier = 0;
    state.hero_strength_per_turn = 2;
    hero.DoEndTurn();
    check(reports == std::vector<int>{1, 0} && a.loyalty_q8 == 87 * 256 &&
          b.loyalty_q8 == 47 * 256 && c.loyalty_q8 == 80 * 256 &&
          health.combat_modifier == 2 && state.ranged_modifier == -3, "ordered end-turn effects");
    reports.clear();
    b.loyalty_q8 = 100 * 256;
    hero.DoEndTurn();
    check(reports == std::vector<int>{0} && b.loyalty_q8 == 100 * 256,
          "full loyalty skips even a negative effect");
    reports.clear();
    m.classes[3].loyalty = 20;
    state.hero_fortify = true;
    unit.ranged_combat = 1;
    hero.DoEndTurn();
    check(reports == std::vector<int>{0} && a.loyalty_q8 == 100 * 256 &&
          health.combat_modifier == 6 && state.ranged_modifier == -1 &&
          operations.fortify_turns == 2, "clamp, ranged change and fortification");
}
struct Fixture : test::ConstructionFixture {
    city_transfer::World transfer{cities};
    heroes::Manager m{transfer.pressure};
    player_effects::Grants projects{game.players[0]}, other_projects{game.players[1]};
    congress::Player congress{};
    std::array<stats::UnitDefinition, 4> definitions{};
    stats::Stats stats{grants.State(0).treasury, congress, {}, {}, definitions};
    stats::Stats other_stats{grants.State(1).treasury, congress, {}, {}, definitions};
    heroes::Player& owner = m.players.try_emplace(0, m, 0, projects, stats).first->second;
    heroes::Player& other_player = m.players.try_emplace(1, m, 1, other_projects, other_stats).first->second;
    found_city::Record& rival = cities.players[1].cities.try_emplace(45, WorkerCityID{1, 45},
        grants.State(1).religion).first->second;
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, 4> units{};
    UnitTraining training{units, costs, &city.city};
    CityTraining creation{grants, stats, 0, 42, city.GetLocation()};
    std::array<BuildingDefinition, 2> buildings{};
    BuildingProduction production{buildings};
    PlayerBuildingProduction replacements{};
    relics::Rules slots{};
    relics::Culture works{gameplay, slots};

    Fixture() {
        config.eras = {{100, 3}, {101, 0}, {102, 2}, {103, 2}};
        game.lists.majors = {1, 0};
        game.lists.minors = {2};
        for (int id : game.lists.majors) {
            config.slots[id] = {3, 1, 2, initialization::major};
            processor.players[id].valid = true;
            game.players[id].allowed_projects.resize(5);
            game.players[id].encountered_units.resize(4);
        }
        game.players[0].city_order = {42};
        game.players[1].city_order = {45};
        projects.city = [&](Id id) -> CityBuildQueue& { return cities.players.at(0).cities.at(id).queue; };
        other_projects.city = [&](Id id) -> CityBuildQueue& { return cities.players.at(1).cities.at(id).queue; };
        game.grants = &grants;
        processor.turn = 17;
        m.enabled = true;
        m.world = &transfer;
        transfer.culture = &works;
        grants.hero_manager = &m;
        grants.types.resize(4);
        costs.entries.resize(4);
        stats.player = &grants.State(0);
        for (int i = 0; i < 4; ++i) {
            auto& def = grants.types[i];
            def.hash = 0x8000 + i;
            def.combat = 10;
            def.ranged = 8;
            def.base_moves = 2;
            def.formation_class = 2;
            def.base_lifespan = 10;
            units[i].domain = 2;
            units[i].hero_class = i;
            m.classes[i] = {.unit=i, .project=i};
        }
        grants.plot = [](const auto&, const auto&) { return initialization::PlacementPlot{}; };
        city.gold.unit_faith.resize(4);
        rival.gold.unit_faith.resize(4);
        city.buildings.entries.resize(2);
        city.buildings.entries[1].location = 12;
        slots.buildings.resize(2);
        slots.definitions = {{9}};
        slots.valid = {{8, 9}};
        m.hero_slot = 8;
        replacements.build_buildings = {1, 1};
        production.player = &replacements;
        queue.effects.buildings = &production;
        queue.effects.units = &training;
        training.creation = &creation;
        training.hero_can_train = [&](Id type, bool preview, ProductionDiagnostics* d) {
            return m.CanTrain(city, type, preview, d);
        };
        queue.projects_q8.resize(5);
        rival.queue.projects_q8.resize(5);
        cities.plots[map.GetPlotIndex(city.GetLocation())].purchased = city.key;
        gameplay.Initialize(1);
        m.Reset(-5);
        owner.Reset();
        other_player.Reset();
    }
};

void test_order() {
    Fixture f;
    auto& p = f.owner;
    auto& m = f.m;
    check(m.low_lifespan_threshold == 0 && !m.IsHeroClassValid(-1) && m.IsHeroClassValid(3) &&
          p.IsAllowedToUse() && p.GetCurrentEra() == 1, "reset and first chronological era");
    m.classes[1].min_minor_ratio = 0.5f;
    m.classes[2].min_minor_ratio = 0.51f;
    m.classes[3].min_chronology = 2;
    m.OnGameStarted();
    check(m.IsHeroClassValid(1) && !m.IsHeroClassValid(2) && !p.CouldClaimHeroNow(2),
          "minimum city state ratio equality");
    f.grants.types[0].domain = 0;
    check(!p.CouldClaimHeroNow(0), "no naval city");
    f.training.sea_domain_valid = true;
    check(p.CouldClaimHeroNow(0), "eligible city supplies domain");
    m.classes[0].district = 3;
    check(!p.CouldClaimHeroNow(0), "missing project district");
    m.classes[0].district = -1;
    p.RebuildHeroDiscoveryOrder();
    check(p.order == std::vector<heroes::Weight>{{1,101},{0,95},{2,0},{3,0}} &&
          f.gameplay.calls == 2 && f.gameplay.seed == 2524885223u, "weights and ordered zero tail");
    m.ValidatePlayerHeroDiscoveryOrders(false);
    check(f.gameplay.calls == 3 && f.other_player.order.front() == heroes::Weight{1,93},
          "only missing order rebuilt");
    m.valid[2] = true;
    m.InitializePostLoad();
    check(!m.valid[2] && f.gameplay.calls == 3, "post-load refresh preserves populated orders");
    m.ValidatePlayerHeroDiscoveryOrders(true);
    check(f.gameplay.calls == 6 && p.order.front() == heroes::Weight{0,109}, "forced in roster order");
    f.game.lists.minors.push_back(3);
    m.RebuildValidHeroClasses();
    check(m.IsHeroClassValid(2), "minor ratio refreshed");
    f.cities.game_era = 2;
    m.OnPlayerChangedEra(0);
    m.OnTechnologyResearched(&p);
    m.OnDistrictConstructed(0);
    check(f.gameplay.calls == 18, "three event rerolls include newly eligible era");
    m.OnTechnologyResearched(nullptr);
    m.OnPlayerChangedEra(-1);
    m.OnDistrictConstructed(-1);
    m.enabled = false;
    p.RebuildHeroDiscoveryOrder();
    check(p.order.empty() && f.gameplay.calls == 18, "disabled rebuild clears before return");
    m.Reset(4);
    p.hut_chance = p.suzerain_count[63] = p.influence_chance[4] = 9;
    p.Reset();
    check(m.low_lifespan_threshold == 4 && !p.hut_chance && !p.suzerain_count[63] &&
          !p.influence_chance[4] && p.claims.empty() && !p.IsHeroDiscovered(0), "reset counters");
}

void test_discovery() {
    Fixture f;
    auto& m = f.m;
    auto& p = f.owner;
    p.order = {{-1, 7}, {0, 0}, {1, 0}};
    p.discovery_project = 4;
    p.RefreshHeroDiscoveryProject();
    p.RefreshHeroDiscoveryProject();
    check(p.CanDiscoverHeroes() && p.GetNextHeroClassDiscovery() == 0 &&
          f.projects.player.allowed_projects[4] == 1, "discovery project not stacked");
    p.order.erase(p.order.begin());
    std::string trace;
    m.discovered_signal = [&](int id, int hero) {
        check(id == 0 && p.IsHeroDiscovered(hero) && f.projects.GetSpecialAllowedProject(hero),
              "project and discovery precede signal");
        trace += 'S';
    };
    m.discovered_report = [&](int, int, heroes::Source s) {
        check(s == heroes::Source{7, -1}, "encounter source");
        trace += 'R';
    };
    m.discovered_notice = [&](int, int, auto) { trace += 'N'; };
    check(m.GetUnitHeroClassType(1) == 1 && m.GetUnitHeroClassType(-1) == -1 &&
          m.GetHeroClassUnitType(0) == 0 && m.GetHeroClassUnitType(7) == -1, "unit mappings");
    m.OnEncounterUnit(0, -1);
    m.OnEncounterUnit(0, 0);
    m.OnEncounterUnit(0, 0);
    check(trace == "SRN" && p.GetNextHeroClassDiscovery() == 1, "single encounter");
    p.DiscoverHeroOnEncounter(1);
    check(trace == "SRNSRN" && !f.projects.GetSpecialAllowedProject(4) &&
          !p.CanDiscoverHeroes(), "discovery grant removed on exhaustion");
    p.order = {{1, 5}, {1, 2}, {2, 0}};
    p.SetHeroDiscovered(1, true, {});
    m.classes[2].project = -1;
    p.SetHeroDiscovered(2, true, {});
    check(p.order == std::vector<heroes::Weight>{{1,2}} && !p.IsHeroDiscovered(2),
          "erase first before duplicate and missing-project exits");
    p.SetHeroDiscovered(1, false, {});
    check(!p.IsHeroDiscovered(1) && !f.projects.GetSpecialAllowedProject(1) &&
          trace == "SRNSRN" && !f.gameplay.calls, "removal has no discovery event or RNG");
    f.config.slots[0].level = 0;
    p.order = {{3, 0}};
    p.SetHeroDiscovered(3, true, {});
    p.SetHeroDiscovered(-1, true, {});
    check(!p.IsHeroDiscovered(-1) && p.order.size() == 1, "minor and sentinel ignored before erase");
}

void test_rolls() {
    Fixture f;
    auto& p = f.owner;
    auto& m = f.m;
    p.order = {{1,0},{3,0},{2,0},{0,0}};
    std::vector<heroes::Source> events;
    m.discovered_report = [&](int, int, auto source) { events.push_back(source); };
    f.processor.turn = 1;
    check(p.NewContinentAttemptDiscoverHero(4, true) == -1 && !f.gameplay.calls,
          "early continent even when forced");
    f.religions.rules.speed_percent = 200;
    m.hut_percent = 49;
    check(p.GoodyHutAttemptDiscoverHero(false) == -1 && p.hut_chance == 24 && f.gameplay.calls == 1,
          "inverted percentage truncated and retained");
    check(p.GoodyHutAttemptDiscoverHero(true) == 1 && p.hut_chance == 24 && f.gameplay.calls == 1,
          "forced hut preserves accumulator");
    m.hut_percent = 68;
    check(p.GoodyHutAttemptDiscoverHero(false) == 3 && p.hut_chance == 0 &&
          f.gameplay.calls == 2, "inclusive hut threshold");
    m.attempt = [](int) { return false; };
    check(p.NaturalWonderAttemptDiscoverHero(6, true) == -1 && f.gameplay.calls == 2,
          "external decision veto");
    m.attempt = {};
    f.processor.turn = 2;
    m.continent_percent = 30;
    m.OnFindNewContinent(0, 7);
    m.wonder_percent = 200;
    m.OnFindWonder(0, -1);
    m.OnFindWonder(0, 5);
    check(events == std::vector<heroes::Source>{{2,-1},{2,-1},{5,7},{6,5}} &&
          f.gameplay.calls == 3 && f.gameplay.seed == 662824084 && p.order.empty(),
          "continent inclusive draw, certain wonder skips draw");
    p.order = {{1,0}};
    f.gameplay.Initialize(0);
    m.wonder_percent = -9;
    check(p.NaturalWonderAttemptDiscoverHero(0, false) == 1 && f.gameplay.calls == 1,
          "zero chance still succeeds on zero draw");
}

void test_discovery_signals() {
    Fixture f;
    auto& m = f.m;
    f.owner.order = {{0, 0}, {1, 0}, {2, 0}, {3, 0}};
    m.continent_percent = m.wonder_percent = m.hut_percent = 100;
    visibility::Manager sight{f.game};
    visibility::Discovery rules{f.grants, f.yields, 2};
    sight.discovery = &rules;
    f.game.allocation = {0};
    sight.Initialize(16, 12, true, false);
    auto& player = f.game.players[0];
    player.found_continents.resize(2);
    player.revealed_features.resize(3);
    player.circumnavigated = true;
    f.plot.feature = f.plot.continent = 1;
    std::vector<int> events;
    m.discovered_report = [&](int, int, auto source) { events.push_back(source.type); };
    sight.ViewPlotContents(0, f.p->index, -1, true, visibility::State::visible, visibility::no_source);
    auto& unit = *f.grants.State(0).CreateAt(2);
    unit.type = 3;
    unit.operations.location = f.p->location;
    TurnUnit view{f.grants.State(0).movement.units.at(unit.id), unit.health, unit.operations};
    view.type = unit.type;
    rules.ViewUnit(0, view);
    rules.ViewUnit(0, view);
    village::GoodyHut hut{f.grants};
    hut.plots = &f.yields;
    hut.types = {{1, -1, {{1, 1}}}};
    hut.player_goodies.resize(1);
    f.defs.improvements = {{1}, {initialization::MakeHash("IMPROVEMENT_GOODY_HUT")}};
    f.plot.improvement = 0;
    m.OnUnitTriggerGoodyHut(&unit, 1, f.yields);
    f.plot.improvement = 1;
    m.OnUnitTriggerGoodyHut(&unit, -1, f.yields);
    check(events == std::vector<int>{5,6,7} && !f.gameplay.calls, "live plot and unit signals");
    hut.ApplyGoodyHut(&unit, nullptr, 1);
    check(events == std::vector<int>{5,6,7,2} && f.gameplay.calls == 2, "village after reward draws");
}

void test_claims() {
    Fixture f;
    auto& p = f.owner;
    auto& m = f.m;
    p.RegisterClaimData(2);
    p.RegisterClaimData(2);
    p.SetHeroLastAppearanceEra(2, 3);
    p.SetHeroLastAppearanceEra(0, 3);
    check(p.claims == std::vector<heroes::Claim>{{2,1,17,3},{2,1,17,1}} &&
          p.GetHeroLastAppearanceEra(2) == 3 && p.GetHeroLastAppearanceEra(0) == -1,
          "claim timestamp and first-match appearance");
    m.SetHeroClaimPlayer(-1, 0);
    m.SetHeroClaimPlayer(4, 0);
    m.SetHeroClaimPlayer(0, 0);
    check(m.GetHeroClaimPlayer(4) == -1 && m.GetHeroClaimPlayer(0) == 0 &&
          p.claims.size() == 3 && !m.GetHeroOriginCityID(0).IsValid(), "claim bounds");
    check(m.IsHeroProject(0) && !m.IsHeroProject(-1) && m.GetProjectHeroClass(2) == 2 &&
          m.CanAdvanceProject(f.city, 0), "hero project resolved");
    m.claim_allowed = [](int, int) { return false; };
    check(!m.CanAdvanceProject(f.city, 0) && m.CanAdvanceProject(f.city, 8), "external claim gate");
    m.claim_allowed = {};
    f.city.properties[0x64a77ab9].Set(0);
    f.city.properties[0xabe36d13].Set(33);
    f.projects.player.properties[0x625f6199].Set(-5);
    check(m.GetHeroOriginCityID(0) == f.city.GetComponentID() && !m.CanAdvanceProject(f.city, 0) &&
          p.GetHeroTotalLifespanMod(0) == 28 && p.GetHeroTotalLifespanMod(2) == -5,
          "origin claim property and signed lifespan contributions");
    auto& gold = f.city.gold;
    gold.SetUnitFaithPurchaseEnabled(-1, true);
    gold.SetUnitFaithPurchaseEnabled(0, true);
    gold.SetUnitFaithPurchaseEnabled(0, false);
    check(!gold.IsUnitFaithPurchaseEnabled(0) && !m.CanTrain(f.city, 0, true, nullptr) &&
          m.CanTrain(f.city, 10, false, nullptr), "faith grant and nonhero");
    m.OnCityConquered(&f.city);
    m.OnCityConquered(&f.city);
    ProductionDiagnostics reasons;
    check(gold.unit_faith[0] == 1 && m.CanTrain(f.city, 0, true, &reasons) &&
          reasons.values.empty() && !m.CanTrain(f.city, 0, false, &reasons) &&
          reasons.values.contains(ProductionDiagnostics::failure), "same era preview and rejection");
    f.cities.game_era = 2;
    check(m.CanTrain(f.city, 0, false, nullptr), "later era permits recall");
    p.SetHeroDiscovered(0, true, {});
    f.other_player.SetHeroDiscovered(0, true, {});
    f.stats.constructed[0] = 3;
    m.track = [&](int turn, auto totals, auto heroes) {
        check(turn == 17 && totals[0] == heroes::PlayerTotals{1,1,0,0} &&
              totals[1] == heroes::PlayerTotals{0,1,1,2} &&
              heroes[0] == heroes::HeroTotals{0,2,3,0} &&
              heroes[1] == heroes::HeroTotals{1,0,0,-1}, "tracking aggregates");
    };
    m.DoTurn(17, f.game.lists.majors);
    check(!f.gameplay.calls, "world tracking consumes no random draw");
}

void test_creation() {
    Fixture f;
    auto& m = f.m;
    auto& p = f.owner;
    const auto location = f.city.GetLocation();
    check(!m.CreateHero(-1, 0, location, 0) && !m.CreateHero(0, -1, location, 0) &&
          !m.CreateHero(0, 0, {3,3}, 0) && p.claims.empty(), "early rejection has no claim");
    f.training.city = nullptr;
    check(!m.CreateHero(0, 3, location, 0) && m.GetHeroClaimPlayer(3) == 0 &&
          m.GetHeroOriginCityID(3) == f.city.GetComponentID() && !f.gameplay.calls &&
          f.transfer.GreatWorks(f.city).GetExtraGreatWorkSlots(1, 8) == 2,
          "failed allocation retains claim, city property and slots");
    f.training.city = &f.city.city;
    f.city.properties[0xabe36d13].Set(5);
    f.projects.player.properties[0x625f6199].Set(20);
    m.progression = {{0,2,80,70,4}, {0,1,20,13,6}, {0,1,91,92,93}};
    m.lost_claim_percent = 50;
    m.classes[0].epic = 0;
    for (auto* queue : {&f.queue, &f.rival.queue}) {
        queue->entries.emplace_back(ProductionItem{ProductionKind::project, 0});
        queue->projects_q8[0] = 11*256 + 255;
    }
    p.SetHeroDiscovered(0, true, {});
    f.other_player.SetHeroDiscovered(0, true, {});
    std::string order;
    m.name_override = [&](auto& city, int building, int hero) {
        check(&city == &f.city && building == 1 && hero == 0 &&
              f.transfer.GreatWorks(city).GetExtraGreatWorkSlots(1, 8) == 4, "replacement and slots");
        order += 'B';
    };
    m.claimed_notice = [&](auto& unit, int) {
        check(unit.hero_origin == f.city.GetComponentID() && unit.lifespan == 13 &&
              unit.operations.location == location && unit.GetActionCharges() == 6,
              "origin, progression and half-up lifespan after placement");
        order += 'N';
    };
    m.initialized_signal = [&](auto&, int) { order += 'S'; };
    m.initialized_report = [&](auto&, int) { order += 'R'; };
    m.salvage_notice = [&](auto& city, int hero, int amount) {
        check(&city == &f.rival && hero == 0 && amount == 5 && city.queue.IsEmpty() &&
              f.gameplay.calls == 2 && f.other_projects.GetSpecialAllowedProject(0),
              "losing owner rebuild before salvage and grant removal");
        order += 'L';
    };
    check(m.CreateHero(0, 0, location, 0) && order == "BNSRL" &&
          f.gameplay.calls == 4 && f.gameplay.seed == 3295386429u, "claim event and RNG order");
    check(f.rival.queue.salvage_q8 == 1408 && f.queue.salvage_q8 == 0 &&
          f.queue.IsEmpty() && !f.other_projects.GetSpecialAllowedProject(0) &&
          !f.projects.GetSpecialAllowedProject(0), "whole project progress, fractional salvage");
    auto& roster = f.grants.State(0);
    auto& unit = roster.units.begin()->second;
    check(p.IsHeroUnitAlive(0) && !p.IsHeroUnitAlive(-1) && unit.hero_class == 0 &&
          unit.health.GetCombat() == 20 && unit.hero_ranged_modifier == 5 &&
          unit.properties.at(0xb16c65f9).AsInt() == 13, "live trained unit");
    m.ApplyHeroClassProgression(nullptr, {});
    m.ApplyHeroClassProgression(&unit, {0,1,22,14,0});
    check(unit.health.GetCombat() == 22 && unit.hero_ranged_modifier == 6 &&
          !unit.GetActionCharges(), "relative adjustment and explicit zero charges");
    TurnUnit view{roster.movement.units.at(unit.id), unit.health, unit.operations};
    unit.properties[0xa5429035].Set(3);
    check(m.LoadTurnUnit(view) == &unit && view.lifespan == 13 &&
          view.hero_strength_per_turn == 3 && view.ranged_modifier == 6, "live upkeep binding");
    m.OnCityConquered(&f.city);
    check(!f.city.gold.IsUnitFaithPurchaseEnabled(0), "living hero suppresses faith enable");
    m.OnUnitInitialized(nullptr, &f.city);
    m.OnUnitInitialized(&unit, nullptr);
    m.OnUnitDestroyed(nullptr);
    int reports = 0;
    f.works.report = [&](const auto& report) {
        check(report.unit == UINT32_MAX && report.building == 1 && report.city == location &&
              !f.city.gold.IsUnitFaithPurchaseEnabled(0), "epic placed before recall grant");
        ++reports;
    };
    f.cities.DelayedDestroy(&unit);
    check(f.city.gold.IsUnitFaithPurchaseEnabled(0) && p.IsHeroUnitAlive(0) &&
          f.works.works.size() == 1 && f.transfer.GreatWorks(f.city).GetGreatWorkInSlot(1,0) == 0 &&
          reports == 1, "first hero loss and delayed removal");
    f.cities.Destroy(&unit);
    check(!p.IsHeroUnitAlive(0) && reports == 1, "cleanup does not repeat destruction");
    f.cities.game_era = 2;
    m.claimed_notice = {};
    auto* recalled = f.creation.CreateUnit(&f.training, nullptr, 0, location, 0, false);
    check(recalled && p.GetHeroLastAppearanceEra(0) == 2 && f.stats.constructed[0] == 2 &&
          !f.city.gold.IsUnitFaithPurchaseEnabled(0), "recall consumes faith permission and stamps era");
    f.cities.Destroy(recalled);
    check(reports == 1 && f.city.gold.IsUnitFaithPurchaseEnabled(0), "no second epic");
}

void test_rewards() {
    Fixture f;
    auto& m = f.m;
    auto& unit = *f.grants.State(0).CreateAt(2);
    unit.type = 0;
    heroes::RosterHero hero{&unit};
    f.grants.types[0].action_charges = 3;
    check(m.GetHeroClassBaseCharges(0) == 3 && !m.GetHeroClassBaseCharges(-1), "base charges");
    hero.Set(0, m);
    check(hero.IsHero() && unit.GetActionCharges() == 3, "hero grants positive charges");
    hero.Set(-1, m);
    check(!hero.IsHero() && unit.GetActionCharges() == 3, "clearing class preserves charges");
    hero.Set(0, m);
    hero.SetOriginCityID({0,2,99});
    hero.SetOriginCityID({});
    check(hero.GetOriginCityID() == NotificationTarget{0,2,99}, "invalid origin ignored");
    unit.operations.location = f.city.GetLocation();
    check(!m.TryPlaceHeroEpic(nullptr, 0), "missing parent");
    m.classes[0].epic = 0;
    m.CreateHeroEpicGreatWork(unit);
    check(f.works.works.at(0).player == 0 && !m.TryPlaceHeroEpic(&unit, 0),
          "unplaced epic retained");
    auto& slots = f.transfer.GreatWorks(f.city);
    slots.ChangeExtraGreatWorkSlots(1,8,2,f.slots);
    check(m.TryPlaceHeroEpic(&unit, 0) && slots.GetGreatWorkInSlot(1,0) == 0, "fallback city");
    visibility::Manager sight{f.game};
    harvest::World harvest{f.builder, sight};
    archaeology::World archaeology{harvest, f.works, 7};
    m.archaeology = &archaeology;
    m.classes[0].artifact_hash = 0xdeadbeef;
    f.game.local_observer = 0;
    f.game.allocation = {0};
    f.game.lists.alive = {0};
    sight.Initialize(16, 12, true, false);
    f.defs.resources = {{initialization::MakeHash("RESOURCE_ANTIQUITY_SITE"), plot_yield::artifact_class, "artifact"}};
    harvest.resource_count = harvest.land_resource_count = {0};
    for (auto& tile : f.yields.plots) tile.impassable = true;
    world::EventChoices choices;
    m.ConsiderAntiquitySite(choices, unit.operations.location, *f.p);
    f.plot.impassable = false;
    m.ConsiderAntiquitySite(choices, unit.operations.location, *f.p);
    check(choices.weights.size() == 1 && choices.weights.front().weight == 9,
          "skip impassable, weight by distance");
    m.CreateHeroAntiquitySite(0, 0, unit.operations.location);
    check(f.gameplay.calls == 1 && archaeology.records.size() == 1 &&
          archaeology.records[0].location == f.p->location && archaeology.records[0].type == 5 &&
          archaeology.plot_override.at(f.p->index) == 0xdeadbeef, "single candidate still draws");
    m.CreateHeroAntiquitySite(0, 0, unit.operations.location);
    check(f.gameplay.calls == 1 && archaeology.records.size() == 2 &&
          archaeology.records.back().location == unit.operations.location, "empty falls back without draw");
}
}

int main() {
    try {
        test_allowance();
        test_hero();
        test_order();
        test_discovery();
        test_rolls();
        test_discovery_signals();
        test_claims();
        test_creation();
        test_rewards();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager
// XP2 test 0x2654b60
void test_0x2654b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2654b60";
}
// XP2 test 0x2654c20
void test_0x2654c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2654c20";
}
// XP2 test 0x2654c90
void test_0x2654c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2654c90";
}
// XP2 test 0x26550c0
void test_0x26550c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26550c0";
}
// XP2 test 0x26551e0
void test_0x26551e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26551e0";
}
// XP2 test 0x2655220
void test_0x2655220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2655220";
}
// XP2 test 0x2655da0
void test_0x2655da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2655da0";
}
// XP2 test 0x2656090
void test_0x2656090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2656090";
}
// XP2 test 0x26560a0
void test_0x26560a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26560a0";
}
// XP2 test 0x2657a00
void test_0x2657a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657a00";
}
// XP2 test 0x2658c00
void test_0x2658c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658c00";
}
// XP2 test 0x2659750
void test_0x2659750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2659750";
}
// XP2 test 0x2659c60
void test_0x2659c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2659c60";
}
// XP2 test 0x2658660
void test_0x2658660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658660";
}
// XP2 test 0x26586f0
void test_0x26586f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26586f0";
}
// XP2 test 0x2655360
void test_0x2655360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2655360";
}
// XP2 test 0x2655df0
void test_0x2655df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2655df0";
}
// XP2 test 0x2658530
void test_0x2658530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658530";
}
// XP2 test 0x26585d0
void test_0x26585d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26585d0";
}
// XP2 test 0x2657370
void test_0x2657370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657370";
}
// XP2 test 0x2657600
void test_0x2657600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657600";
}
// XP2 test 0x2657720
void test_0x2657720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657720";
}
// XP2 test 0x2657840
void test_0x2657840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657840";
}
// XP2 test 0x2655c50
void test_0x2655c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2655c50";
}
// XP2 test 0x2657c60
void test_0x2657c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2657c60";
}
// XP2 test 0x2658930
void test_0x2658930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658930";
}
// XP2 test 0x2658210
void test_0x2658210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658210";
}
// XP2 test 0x2658840
void test_0x2658840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2658840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::HeroTrackingData
// XP2 test 0x265a680
void test_0x265a680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265a680";
}
// XP2 test 0x265a700
void test_0x265a700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265a700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::PlayerHeroesTrackingData
// XP2 test 0x265a630
void test_0x265a630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265a630";
}
// XP2 test 0x265a670
void test_0x265a670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265a670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::HeroClaimData
// XP2 test 0x269df60
void test_0x269df60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269df60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Heroes
// XP2 test 0x269b610
void test_0x269b610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269b610";
}
// XP2 test 0x269b910
void test_0x269b910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269b910";
}
// XP2 test 0x269b9a0
void test_0x269b9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269b9a0";
}
// XP2 test 0x269bdb0
void test_0x269bdb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269bdb0";
}
// XP2 test 0x265b010
void test_0x265b010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265b010";
}
// XP2 test 0x269c3c0
void test_0x269c3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269c3c0";
}
// XP2 test 0x269cad0
void test_0x269cad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269cad0";
}
// XP2 test 0x269cf90
void test_0x269cf90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269cf90";
}
// XP2 test 0x269d7f0
void test_0x269d7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269d7f0";
}
// XP2 test 0x269bb90
void test_0x269bb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269bb90";
}
// XP2 test 0x269be30
void test_0x269be30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269be30";
}
// XP2 test 0x269da30
void test_0x269da30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269da30";
}
// XP2 test 0x269da70
void test_0x269da70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269da70";
}
// XP2 test 0x269dc40
void test_0x269dc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269dc40";
}
// XP2 test 0x269de80
void test_0x269de80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x269de80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Hero
// XP2 test 0x265af40
void test_0x265af40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265af40";
}
// XP2 test 0x265afb0
void test_0x265afb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265afb0";
}
// XP2 test 0x2c2d5d0
void test_0x2c2d5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2d5d0";
}
// XP2 test 0x2c40820
void test_0x2c40820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c40820";
}
// XP2 test 0x2c1bbe0
void test_0x2c1bbe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c1bbe0";
}
// XP2 test 0x265b2c0
void test_0x265b2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265b2c0";
}
// XP2 test 0x2c1bd40
void test_0x2c1bd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c1bd40";
}
#endif // XP2 scaffold
