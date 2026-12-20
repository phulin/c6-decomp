#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "ResearchFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "ConstructionFixture.hpp"
#include "Simulation/BarbarianUnitEnd.hpp"
#include "GameCore/City/Transfer.hpp"

#include <fstream>
#include <iostream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using Health = Combat::MeleeUnit;
namespace op = SkipTurn;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture, Combat::HealthEffects {
    Simulation::Movement::Relations relations{3, {0, 0, 0}};
    ImprovementEntry::Rules entry{builder, relations, *this};
    GameCore::Game::DiplomaticRelations diplomacy{3};
    GameCore::Map::Player::Visibility::Manager sight{game};
    ClanReports reports{game, diplomacy};
    GameCore::Barbarian::ClansManager clans{100, 1, 0};
    std::vector<NpcUnitDefinition> definitions{{"first", {}, 10}, {"second", {}, 8}};
    NpcPlayer npc{2, yields, definitions};
    GameCore::Barbarian::Manager manager;
    ClanOperations rules{manager, builder};
    GameCore::Unit::Manager lifetime{cities};
    TribeLifecycle lifecycle{rules, lifetime};
    std::vector<ClanNotice> notices;
    std::string trace;

    Fixture() {
        game.lists.alive = game.lists.ever_alive = game.allocation = {2, 1, 0};
        for (auto id : game.lists.alive) {
            auto& player = processor.players[id];
            player.valid = player.alive = true;
            player.human = id != 2;
            config.slots[id].level = id == 2 ? Initialization::barbarian : Initialization::major;
            builder.players.try_emplace(id);
        }
        grants.types = {{.hash=5000, .base_moves=2, .combat=10}, {.hash=5001, .layer=7, .base_moves=2}};
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{.terrain=0, .revealed=true}; };
        defs.improvements = {{0x7000}, {0x7001}};
        builder.definitions.resize(2);
        builder.definitions[0].camp = true;
        manager.player = &npc;
        manager.improvement = 0;
        manager.clans = &clans;
        manager.boldness_per_kill = 15;
        manager.boldness_per_scout_lost = -5;
        manager.boldness_per_unit_lost = -10;
        manager.names = {{0}};
        manager.types = {{.bribe_cost=5, .bribe_interval=3}};
        auto& tribe = manager.tribes.emplace_back();
        tribe.index = tribe.name = 0;
        tribe.alive = true;
        tribe.camp = p->location;
        tribe.bribes.resize(64);
        tribe.stats.resize(64);
        manager.num_camps = manager.total_camps_placed = 1;
        manager.previous_camps = {GameCore::Barbarian::CampLocation{p->index}};
        plot.improvement = cities.plots[p->index].improvement = 0;
        clans.reports = &reports;
        reports.notify = [&](ClanNotice notice) { trace += 'N'; notices.push_back(notice); };
    }

    GameCore::Unit::Instance& place(Id owner, Id type, PlotCoord at) {
        auto* unit = grants.Create(owner, grants.types.at(type).hash);
        check(unit && grants.Set(*unit, at, false), "place unit");
        return *unit;
    }

    void reveal() {
        game.visibility = &sight;
        sight.Initialize(16, 12, true, false);
        for (auto id : game.lists.alive) sight.SetGroupRevealed(Visibility::combined, id, p->index, true);
    }

    void Kill(Health& unit, bool delay, Id by) override { lifetime.Kill(unit, delay, by); }
    void DamageChanged(const Health&, Id, Id, Id) override {}
    void ClearOperations(Health&) override {}
    bool HealOperationAtFront(const Health&) override { return false; }
    void UnitHealed(const Health&, Id, Id) override {}
};

void clan_sites() {
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto context = std::make_unique<Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto& tribes = const_cast<def::BarbarianTribeCollection&>(rows::GetBarbarianTribeDefinitions());
    auto& sets = const_cast<def::BarbarianTribe_MapConditionSetCollection&>(
        rows::GetBarbarianTribe_MapConditionSetDefinitions());
    auto& conditions = const_cast<def::BarbarianTribe_MapConditionCollection&>(
        rows::GetBarbarianTribe_MapConditionDefinitions());
    for (const auto* name : {"LAND", "SEA"}) {
        auto row = std::make_unique<def::BarbarianTribe>();
        row->SetCollectionIndex(tribes.size());
        row->SetTribeType(name);
        row->SetIsIsCoastal(tribes.size() == 1);
        tribes.push_back(std::move(row));
    }
    auto terrain = std::make_unique<def::Terrain>();
    terrain->SetTerrainType("GRASS");
    terrain->SetCollectionIndex(0);
    const_cast<def::TerrainCollection&>(rows::GetTerrainDefinitions()).push_back(std::move(terrain));
    auto feature = std::make_unique<def::Feature>();
    feature->SetFeatureType("WOODS");
    feature->SetCollectionIndex(2);
    const_cast<def::FeatureCollection&>(rows::GetFeatureDefinitions()).push_back(std::move(feature));
    auto resource = std::make_unique<def::Resource>();
    resource->SetResourceType("HORSES");
    resource->SetCollectionIndex(1);
    const_cast<def::ResourceCollection&>(rows::GetResourceDefinitions()).push_back(std::move(resource));

    Fixture f;
    auto& m = f.manager;
    auto& clans = f.clans;
    clans.manager = &m;
    m.types = {{.names={0}}, {.names={1}, .coastal=true}};
    m.names = {{0}, {1}};
    m.tribes.clear();
    m.previous_camps.clear();
    m.num_camps = m.total_camps_placed = 0;
    m.create_initial_units = false;
    f.game.GetSignals().build = &f.builder;
    m.BindCamps(f.builder);
    f.gameplay.Initialize(1);
    check(clans.SelectTribeTypeForPlot(nullptr, f.gameplay) == -1 && !f.gameplay.calls &&
          !clans.GetTribePriorityForPlot(-1, f.p) && !clans.GetTribePriorityForPlot(2, f.p) &&
          !clans.GetTribePriorityForPlot(0, nullptr), "invalid selection inputs");
    check(clans.GetTribePriorityForPlot(0, f.p) == 1 && !clans.GetTribePriorityForPlot(1, f.p) &&
          clans.SelectTribeTypeForPlot(f.p, f.gameplay) == 0 && f.gameplay.calls == 3 &&
          f.gameplay.seed == 662824084u, "probe both names before rejecting the inland sea clan");
    auto& water = f.cities.plots[f.neighbor(0)->index];
    water.water = true;
    water.landmass = 7;
    f.cities.landmass_sizes[7] = 9;
    check(!clans.GetTribePriorityForPlot(1, f.p), "lake below ocean threshold");
    f.cities.landmass_sizes[7] = 10;
    check(clans.GetTribePriorityForPlot(1, f.p) == 3, "coastal default tripled");
    auto add_set = [&](const char* name, int priority) {
        auto row = std::make_unique<def::BarbarianTribe_MapConditionSet>();
        row->SetMapConditionSetType(name);
        row->SetTribeType("SEA");
        row->SetPriority(priority);
        sets.push_back(std::move(row));
    };
    add_set("RICH", 7);
    auto* set = sets.At(0);
    auto test = [&] { return GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(set, f.p, f.yields); };
    check(test() && !GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(nullptr, f.p, f.yields) &&
          !GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(set, nullptr, f.yields), "empty and missing sets");
    auto row = std::make_unique<def::BarbarianTribe_MapCondition>();
    row->SetMapConditionSetType("RICH");
    row->SetTerrainType("GRASS");
    row->SetFeatureType("WOODS");
    row->SetResourceType("HORSES");
    row->SetRange(0);
    row->SetIsInvert(false);
    auto& condition = *row;
    conditions.push_back(std::move(row));
    check(!test() && !clans.GetTribePriorityForPlot(1, f.p), "matching failed set suppresses default");
    f.plot.feature = 2;
    f.plot.resource = 1;
    check(test() && f.plot.owner == 0, "range zero inspects owned center");
    condition.SetRange(1);
    f.other(1).terrain = 0;
    f.other(2).feature = 2;
    f.other(3).resource = 1;
    check(test(), "three independent searches may match different plots");
    for (int i : {1, 2, 3}) {
        f.other(i).owner = 1;
        check(!test(), "ignore owned neighbors for each field");
        f.other(i).owner = -1;
    }
    condition.SetIsInvert(true);
    f.other(1).owner = 1;
    check(!test(), "invert each specified field independently");
    f.other(2).owner = f.other(3).owner = 1;
    check(test(), "all matches owned");
    condition.SetIsInvert(false);
    f.other(1).owner = f.other(2).owner = f.other(3).owner = -1;
    auto extra = std::make_unique<def::BarbarianTribe_MapCondition>();
    extra->SetMapConditionSetType("RICH");
    extra->SetResourceType("HORSES");
    extra->SetRange(-1);
    extra->SetIsInvert(true);
    conditions.push_back(std::move(extra));
    add_set("LOW", 2);
    check(!test() && clans.GetTribePriorityForPlot(1, f.p) == 6, "all rows required within each set");
    f.plot.resource = f.plot.feature = -1;
    check(test() && clans.GetTribePriorityForPlot(1, f.p) == 21 &&
          clans.GetTribePriorityForPlot(0, f.p) == 1, "best passing priority and independent tribe default");

    f.plot.owner = -1;
    f.cities.plots[f.p->index].improvement = f.plot.improvement = -1;
    f.yields.players.slots[2] = {2, &f.viewer};
    f.builder.definitions[0].terrains = {{0}};
    f.gameplay.Initialize(1);
    m.set_improvement(f.p->index, 0, 2);
    check(m.num_camps == 1 && m.tribes.size() == 1 && m.tribes[0].name == 1 &&
          m.tribes[0].camp == f.p->location && f.gameplay.calls == 4 &&
          f.gameplay.seed == 3295386429u, "builder signal probes, weights and resolves the chosen name");
    check(clans.SelectTribeTypeForPlot(f.p, f.gameplay) == 0 &&
          f.gameplay.calls == 6 && f.gameplay.seed == 2516284547u, "living name excluded before draw");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void live_camps() {
    Fixture f;
    auto& m = f.manager;
    auto& game = f.game;
    m.clans = nullptr;
    m.create_initial_units = false;
    m.types[0].names = {0};
    m.tribes.clear();
    m.previous_camps.clear();
    m.num_camps = m.total_camps_placed = 0;
    m.desired_camps = 1;
    m.first_percent = 100;
    f.plot.owner = -1;
    f.cities.plots[f.p->index].improvement = f.plot.improvement = -1;
    f.yields.players.slots[2] = {2, &f.viewer};
    f.builder.definitions[0].terrains = {{0}};
    game.GetSignals().build = &f.builder;
    m.BindCamps(f.builder);
    m.plots.resize(f.map.GetPlotCount());
    auto& data = m.plots[f.p->index];
    data.region = 3;
    data.area_size = 12;
    data.visible = data.visible_to_major = true;
    data.can_have_camp = false;
    m.InitializeCampEvaluators(std::array{3});
    f.reveal();
    f.sight.ChangeVisibilityCount(0, f.p->index, 1, -1, true);
    f.gameplay.Initialize(1);
    m.CreateCamps(f.gameplay);
    check(!f.gameplay.calls && !m.num_camps, "visible site rejected using current visibility");
    f.sight.ChangeVisibilityCount(0, f.p->index, -1, -1, true);
    f.tile.national_park = true;
    m.CreateCamps(f.gameplay);
    check(!f.gameplay.calls && !m.num_camps, "live builder rejection");
    f.tile.national_park = false;
    m.tribe_created = [&](auto& t) {
        check(f.plot.improvement == 0 && f.cities.plots[f.p->index].improvement_owner == 2 &&
              t.camp == f.p->location && m.previous_camps[0].GetPlotIndex() == f.p->index &&
              m.num_camps == 1 && f.gameplay.calls == 3, "builder signal after ownership and placement");
        f.trace += 'T';
    };
    f.builder.constructed = [&](const auto&, const auto&) { f.trace += 'C'; };
    m.CreateCamps(f.gameplay);
    check(f.trace == "TC" && m.tribes.size() == 1 && f.gameplay.calls == 3 &&
          f.gameplay.seed == 662824084u && f.sight.IsVisibleToAnyPlayer(f.p->index),
          "one shared sequence for region, site and name");
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, f.npc.id};
    CityTransfer::Roster roster{owner};
    BarbarianUnitEnd end{f.lifetime, f.npc};
    f.definitions[0].tags = {"spawn"};
    const auto key = f.p->index;
    check(m.CreateTribeUnits(0, "spawn", 1, key, 0), "place affiliated unit");
    const auto* view = f.npc.units.at(0);
    auto* record = view->record;
    check(record && record->GetLocation() == f.p->location && record->GetBarbarianTribeIndex() == 0 &&
          f.lifetime.EditUnit({PlayerTypes(2), record->id, ComponentID::UNIT}) == record && f.npc.occupied(key) &&
          !m.CreateTribeUnits(0, "spawn", 1, key, 0) && f.npc.units.size() == 1,
          "live roster and occupancy prevent second spawn");
    GameCore::FreeCities::Instance free;
    free.index = 7;
    free.buildable_units = {true};
    const auto result = free.CreateUnits(f.npc, "spawn", f.neighbor(0)->location, 0, 1);
    check(result.size() == 1 && result[0]->record->GetBarbarianTribeIndex() == 7 &&
          result[0]->record->GetLocation() == f.neighbor(0)->location && f.gameplay.calls == 3,
          "direct Free Cities placement persists affiliation in the unit record");
    f.grants.plot = [](const auto&, const auto&) {
        return Initialization::PlacementPlot{.terrain=0, .impassable=true};
    };
    check(!m.CreateTribeUnits(0, "spawn", 1, f.neighbor(2)->index, 0) &&
          f.npc.units.back()->record->operations.IsDelayedDeath() &&
          !f.npc.occupied(f.neighbor(2)->index) && f.gameplay.calls == 3,
          "failed live placement requests delayed destruction without a draw");
    const auto failed = f.npc.units.back()->record->GetID();
    roster.manager.UnitsDoEndTurn(1, end, nullptr);
    check(!f.lifetime.EditUnit({PlayerTypes(2), failed, ComponentID::UNIT}) && !end.views.contains(failed) &&
          f.npc.units.size() == 2 && roster.grants.units.size() == 2 &&
          f.lifetime.EditUnit({PlayerTypes(2), record->id, ComponentID::UNIT}) == record && f.npc.occupied(key),
          "deferred failure releases only its own slot and NPC view");
    f.npc.remove_tree = [](unsigned) {};
    m.Reset();
    check(game.GetSignals().improvement_constructed.Empty() && !m.build, "release live signal");
}

void combat_events() {
    Fixture f;
    auto& manager = f.manager;
    auto& tribe = manager.tribes[0];
    auto& scout = f.place(2, 0, tribe.camp);
    auto& enemy = f.place(0, 0, f.neighbor(0)->location);
    NpcUnit ai{.record=&scout};
    f.npc.units = {&ai};
    ai.SetAIType(2);
    ai.SetBarbarianTribeIndex(0);
    check(ai.GetAIType() == 2 && scout.ai_type == 2 && ai.tribe == 0 && scout.GetBarbarianTribeIndex() == 0, "NPC affiliation");
    tribe.scouts = 1;
    tribe.turns_since_scout_death = 4;
    manager.OnCombatOccurred(nullptr, &scout);
    manager.OnCombatOccurred(&scout, nullptr);
    manager.OnCombatOccurred(&enemy, &enemy);
    manager.OnCombatOccurred(&scout, &enemy);
    check(!tribe.boldness && tribe.scouts == 1, "no unit casualty");
    tribe.OnUnitDied(manager, scout);
    check(tribe.boldness == -5 && !tribe.scouts && !tribe.turns_since_scout_death, "scout loss");
    enemy.health.damage = 100;
    manager.OnCombatOccurred(&enemy, &scout);
    check(tribe.boldness == 10, "barbarian defender kill");
    scout.health.damage = 100;
    manager.OnCombatOccurred(&scout, &enemy);
    check(tribe.boldness == 25 && !tribe.scouts, "defender death takes priority");
    ai.SetAIType(4);
    f.definitions[0].formation_class = 1;
    manager.OnCombatOccurred(&enemy, &scout);
    check(tribe.boldness == 15 && !tribe.military, "class 1 does not decrement military");
    f.definitions[0].formation_class = 0;
    enemy.health.damage = 0;
    manager.OnCombatOccurred(&scout, &enemy);
    check(tribe.boldness == 5 && tribe.military == -1, "attacker loss unbounded");
    ai.SetBarbarianTribeIndex(-1);
    manager.OnCombatOccurred(&enemy, &scout);
    manager.OnPillage(&scout, 0, 1, 2, 3);
    manager.OnPillage(nullptr, 0, 1, 2, 3);
    manager.OnPillage(&enemy, 0, 1, 2, 3);
    check(!tribe.raid_score && tribe.boldness == 5, "unaffiliated and foreign actors");
    ai.SetBarbarianTribeIndex(0);
    tribe.raid_score = INT32_MAX;
    manager.OnPillage(&scout, -1, -1, -1, 0);
    check(tribe.raid_score == INT32_MIN + 4, "pillage wraps signed score");
    UnitPillage::World pillage{f.builder, f};
    pillage.on_pillage = [&](auto&, auto, auto, auto, auto) { tribe.ResetRaidScore(); };
    f.lifecycle.Bind(&pillage);
    pillage.on_pillage(scout, 0, -1, -1, 5);
    check(tribe.raid_score == 5, "pillage listener order");
}

void destruction() {
    Fixture f;
    auto& m = f.manager;
    auto& t = m.tribes.front();
    t.name = 7;
    check(t.GetTribeNameType() == 7 && t.IsAlive() && m.GetCampForTribe(2, 0) == t.camp &&
          !m.GetCampForTribe(1, 0).IsValid() && !m.GetCampForTribe(2, -1).IsValid() &&
          !m.GetCampForTribe(2, 1).IsValid(), "camp location owner and slot");
    t.SetAlive(false);
    check(!t.IsAlive() && !m.GetCampForTribe(2, 0).IsValid(), "dead slot");
    f.reveal();
    f.clans.destroyed_log = [&](int i) { check(!i, "logged index"); f.trace += 'L'; };
    f.clans.OnTribeDestroyed(nullptr);
    check(f.trace.empty(), "missing tribe");
    f.clans.OnTribeDestroyed(&t);
    check(f.trace == "NNL" && f.notices == std::vector<ClanNotice>{
        {0x413b5499, 1, 7, t.camp}, {0x413b5499, 0, 7, t.camp}}, "revealed humans in order, then log");
    f.sight.SetGroupRevealed(Visibility::combined, 1, f.p->index, false);
    f.trace.clear();
    f.notices.clear();
    m.OnImprovementDestroyed(f.lifetime, *f.p, 2, 1, false);
    m.ignore_improvement = true;
    m.OnImprovementDestroyed(f.lifetime, *f.p, 0, 0, true);
    check(m.num_camps == 1 && f.trace.empty(), "guard or wrong type");
    m.ignore_improvement = false;
    t.rampage_target = 9;
    f.place(1, 1, t.camp);
    m.OnImprovementDestroyed(f.lifetime, *f.p, 2, 0, false);
    check(!m.num_camps && t.rampage_target == 9 && f.trace == "NL" && !f.notices[0].player,
          "repeated dead slot, layer zero only, preserve old target");
    m.OnImprovementDestroyed(f.lifetime, *f.neighbor(0), 2, 0, false);
    check(m.num_camps == UINT32_MAX && f.trace == "NL", "unmatched location still decrements");
    m.clans = nullptr;
    m.num_camps = 2;
    m.tribes.push_back(m.tribes.front());
    m.tribes.back().index = 1;
    m.tribes.back().SetAlive(true);
    f.grants.occupants.AddUnit({PlayerTypes(1), 0xffee, ComponentID::UNIT}, f.p->location, 0, f.map);
    auto& defender = f.place(2, 0, f.p->location);
    defender.barbarian_tribe = 0;
    f.place(0, 0, f.p->location);
    f.place(1, 0, f.p->location);
    NpcUnit first{.ai_type=4, .record=&defender}, second{.tribe=1, .ai_type=4}, scout{.tribe=1, .ai_type=2};
    f.npc.units = {&first, &second, &scout};
    std::vector<int> events;
    m.tribe_destroyed = [&](auto& tribe) {
        check(!tribe.IsAlive() && tribe.rampage_target == 0 && first.ai_type == 3 &&
              second.ai_type == (events.empty() ? 4 : 3), "per-tribe signal order");
        events.push_back(tribe.index);
    };
    m.OnImprovementDestroyed(f.lifetime, *f.p, 1, 0, true);
    check(events == std::vector{0,1} && m.num_camps == 1 && scout.ai_type == 2 &&
          m.total_camps_placed == 1 && m.previous_camps == std::vector{GameCore::Barbarian::CampLocation{f.p->index}}, "all matching slots");
}

void removal() {
    Fixture f;
    auto& m = f.manager;
    m.tribes[0].index = 1;
    m.tribes.emplace_back().index = 5;
    m.tribes[1].alive = true;
    NpcUnit guard{.tribe=1, .ai_type=4};
    f.npc.units = {&guard};
    m.tribe_destroyed = [&](auto&) { f.trace += 'D'; };
    f.builder.destroyed = [&](const auto&, int, int, bool) {
        check(m.ignore_improvement && m.num_camps == 1 && m.tribes[0].alive, "removal guard timing");
        f.trace += 'G';
    };
    f.lifecycle.Bind();
    for (int id : {-1, 0, 2, 5}) m.RemoveTribe(f.builder, id);
    check(m.num_camps == 1 && f.trace.empty(), "bounds then index search");
    m.RemoveTribe(f.builder, 1);
    check(!m.num_camps && !m.tribes[0].alive && m.tribes[1].alive && !m.ignore_improvement &&
          f.plot.improvement == -1 && f.trace == "G" && guard.ai_type == 4, "guarded silent removal");
    m.RemoveTribe(f.builder, 1);
    check(m.num_camps == UINT32_MAX && !m.ignore_improvement, "no alive or improvement guard on removal");
}

void clear_camp() {
    Fixture f;
    f.reveal();
    auto& tribe = f.manager.tribes[0];
    auto& actor = f.place(0, 0, tribe.camp);
    auto& player = f.grants.players.at(0);
    GameCore::Player::Congress delegate{};
    GameCore::Player::Stats stats{player.treasury, delegate};
    f.entry.stats[0] = &stats;
    tribe.clan_techs = {0};
    f.techs.definitions = {{40}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    f.techs.boosts = {{0, 40}};
    player.techs = GameCore::Player::Techs(f.techs);
    f.builder.definitions[0].on_remove = 0x7001;
    f.manager.tribe_destroyed = [&](auto& t) {
        check(!t.alive && t.rampage_target == 0 && f.plot.improvement == -1 &&
              !stats.GetBarbarianCampsCleared(), "NPC signal during builder removal");
        f.trace += 'D';
    };
    f.lifecycle.Bind();
    ClanDispersal clear{f.rules, f.entry};
    clear.destroyed = [&](int type, auto* unit) {
        check(!type && unit == &actor && f.plot.improvement == 1 && !stats.GetBarbarianCampsCleared(),
              "replacement before command signal");
        f.trace += 'C';
    };
    f.rules.report = [&](auto event, auto, auto, auto) {
        check(event == 0xe30b97a5 && player.techs.boost_triggered[0] &&
              stats.GetBarbarianCampsCleared() == 1, "dead tribe still grants stolen technology");
        f.trace += 'R';
    };
    clear.ClearCamp(tribe.camp, 0, &actor);
    clear.ClearCamp(tribe.camp, 0, &actor);
    check(f.trace == "NNDCR" && !f.manager.num_camps && !f.gameplay.calls, "clear then rejected repeat");
}

void expel_camp() {
    Fixture f;
    auto& t = f.manager.tribes.front();
    auto& own = f.place(2, 0, t.camp);
    own.barbarian_tribe = 0;
    auto& other = f.place(2, 0, t.camp);
    other.barbarian_tribe = 1;
    auto& first = f.place(0, 0, t.camp);
    first.barbarian_tribe = 0;
    const auto second = f.place(1, 0, t.camp).id;
    const auto third = f.place(0, 1, t.camp).id;
    const auto to = f.neighbor(3)->location;
    const auto another = f.neighbor(4)->location;
    f.grants.plot = [&](const GameCore::Unit::Instance& unit, const auto& plot) {
        const auto candidate = unit.owner == 2 ? another : to;
        return Initialization::PlacementPlot{.terrain=0, .revealed=unit.type == 0 && plot.location == candidate};
    };
    f.reports.notify = [&](ClanNotice notice) {
        if (notice.type == 0x3f11d594) {
            const ComponentID key{PlayerTypes(notice.player), notice.player == 1 ? second : third, ComponentID::UNIT};
            check(f.lifetime.EditUnit(key), "notice before immediate death");
        } else {
            check(!f.grants.State(0).movement.units.at(first.id).remaining_q8, "moves finished before notice");
        }
        f.notices.push_back(notice);
    };
    t.ExpelForeignUnitsFromCamp(f.lifecycle);
    check(own.operations.location == t.camp && other.operations.location == another &&
          !f.grants.State(2).movement.units.at(other.id).remaining_q8 && first.operations.location == to,
          "same tribe protected, other tribe and foreign units moved");
    check(!f.lifetime.EditUnit({PlayerTypes(1), second, ComponentID::UNIT}) && !f.lifetime.EditUnit({PlayerTypes(0), third, ComponentID::UNIT}) &&
          f.grants.occupants.GetUnitCount(t.camp, 0) == 1 && !f.grants.occupants.GetUnitCount(t.camp, 7),
          "failure removes live units across layers");
    check(f.notices == std::vector<ClanNotice>{
        {0x1ed7d191, 0, 0, to, -1, 0, 0}, {0x3f11d594, 1, 0, t.camp, -1, 0, 0},
        {0x3f11d594, 0, 0, t.camp, -1, 0, 1}}, "human reports in layer and component order");
}

struct Effects : op::Effects {
    std::vector<op::EventType> events;
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, unsigned, op::Event event) override { events.push_back(event.type); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
};

void bribe() {
    Fixture f;
    auto& t = f.manager.tribes.front();
    f.definitions[1].clan_excluded = true;
    check(f.clans.IsClanExcludeUnitType(f.npc, -1) && f.clans.IsClanExcludeUnitType(f.npc, 1) &&
          !f.clans.IsClanExcludeUnitType(f.npc, 0), "unit definition exclusions");
    Simulation::Movement::Plot territory;
    territory.owner = 0;
    check(BribedTerritory{0}(&territory, nullptr, nullptr) &&
          !BribedTerritory{1}(&territory, nullptr, nullptr), "owner equality rejects candidate");
    f.place(2, 0, t.camp).barbarian_tribe = 1;
    f.place(2, 1, t.camp).barbarian_tribe = 0;
    f.place(2, 0, f.neighbor(0)->location).barbarian_tribe = 0;
    f.grants.Create(2, 5000)->barbarian_tribe = 0;
    auto& unit = f.place(2, 0, t.camp);
    unit.barbarian_tribe = 0;
    auto& player = f.grants.State(2).movement;
    auto& moving = player.units.at(unit.id);
    moving.activity = op::sleep;
    unit.operations.queue.emplace_back(7, 0, op::hold, -1);
    op::Context ctx{};
    ctx.owner = 2;
    ctx.unit_id = unit.id;
    ctx.map = &f.map;
    ctx.skip_id = 7;
    GameCore::Pathfinder::ResultNodeArray cache;
    Effects effects;
    op::MoveServices services{player, f};
    op::FormationState group{player.formations.at(*moving.formation), t.camp, {}};
    GameCore::Unit::Operations::Manager actor{moving, unit.operations, &cache, ctx, effects, &group, &services};
    group.find = [&](unsigned id) { return id == unit.id ? &actor : nullptr; };
    f.lifecycle.operations = [&](GameCore::Unit::Instance& found) -> GameCore::Unit::Operations::Manager& {
        check(&found == &unit, "only eligible unit reaches placement");
        return actor;
    };
    const auto to = f.neighbor(2)->location;
    int status = 0;
    services.validate = [&](const auto& member, auto from, unsigned options, PlotCoord* dest, int range, auto filter) {
        check(&member == &moving && options == 0x20 && range == INT32_MAX && from == t.camp &&
              filter(&territory, nullptr, nullptr), "formation alternate search");
        *dest = to;
        f.trace += 'V';
        return status;
    };
    services.placement = [&](auto& member, auto dest, auto options, auto validate) {
        check(&member == &actor && dest == to && options == 1 && !validate && !t.last_bribe &&
              t.bribes[0] == 3 && !unit.operations.queue.empty(), "place after bribe, before queue and statistics");
        f.trace += 'P';
        return f.grants.Set(unit, dest, true);
    };
    t.ExpelTribeUnitsFromPlayerTerritory(f.lifecycle, 0);
    status = 1;
    t.ExpelTribeUnitsFromPlayerTerritory(f.lifecycle, 0);
    check(f.trace == "VV" && unit.operations.location == t.camp && moving.activity == op::sleep &&
          unit.operations.queue.size() == 1, "no alternate leaves unit alone");
    status = 2;
    f.lifecycle.Bind();
    GameCore::Player::Operations::BribeClan command{f.rules};
    GameCore::Player::Operations::Request request;
    command.MakeRequest(0, {{command.plot_key, unsigned(f.p->index)}}, &request);
    command.Initialize(0, request);
    auto& gold = f.grants.State(0).treasury;
    gold.SetGoldBalance(5 * 256);
    check(command.CanStart(false, nullptr), "eligible bribe");
    command.Start();
    check(f.trace == "VVVPN" && t.last_bribe == 1 && !gold.GetGoldBalance() && !f.gameplay.calls &&
          moving.activity == op::awake && unit.operations.queue.empty() && moving.remaining_q8 > 0 &&
          unit.operations.location == to && f.grants.occupants.IsUnitAt({PlayerTypes(2), unit.id, ComponentID::UNIT}, to.x, to.y, 0),
          "bribe moves formation, clears and wakes without exhausting movement");
    check(effects.events.size() >= 2 && effects.events.back() == op::EventType::activity &&
          effects.events[effects.events.size()-2] == op::EventType::emptied, "clear before awake");
    f.grants.Set(unit, t.camp, false);
    moving.activity = op::sleep;
    services.placement = [](auto&, auto, auto, auto) { return 0; };
    t.ExpelTribeUnitsFromPlayerTerritory(f.lifecycle, 0);
    check(unit.operations.location == t.camp && moving.activity == op::awake,
          "a failed Set after alternate selection still wakes the actor");
}

// Optional check of supplied small-map captures, manager v5 / single tribe v15.
// The caller provides an action directory. The combat outcome and occupancy
// after the move are inputs to these two listeners.
void archived(const std::string& directory) {
    auto read = [&](const char* stage) {
        std::ifstream stream(directory + "/" + stage + "-barbarian.bin", std::ios::binary);
        std::array<unsigned char, 346> bytes{};
        check(bool(stream.read(reinterpret_cast<char*>(bytes.data()), bytes.size())), "archive prefix");
        auto word = [&](int offset) {
            unsigned result = 0;
            for (int i = 0; i < 4; ++i) result |= unsigned(bytes[offset + i]) << (8 * i);
            return static_cast<int>(result);
        };
        check(word(0) == 5 && word(4) == 63 && word(29) == 64 && word(289) == 1 &&
              word(293) == 15 && word(297) == 63 && !word(305), "expected single-tribe archive");
        return std::array{word(12), word(16), word(309), word(313), int(bytes[317]),
                          word(318), word(322), word(330), word(334), word(342)};
    };
    const auto [count, total, x, y, alive, target, boldness, scouts, timer, military] = read("before");
    Simulation::Map::LiveCityMap grid{44, 26, true, false};
    Fixture f;
    auto& m = f.manager;
    m.clans = nullptr;
    f.npc.id = 63;
    m.num_camps = count;
    m.total_camps_placed = total;
    auto& t = m.tribes.front();
    t.camp = {x, y};
    t.alive = alive;
    t.rampage_target = target;
    t.boldness = boldness;
    t.scouts = scouts;
    t.turns_since_scout_death = timer;
    t.military = military;
    auto& attacker = f.grants.State(0).units.emplace(131073, GameCore::Unit::Instance{0, 0, 131073}).first->second;
    GameCore::Unit::Instance scout{63, 0, 65536};
    scout.health.damage = scout.health.max_damage;
    NpcUnit ai{.ai_type=2, .record=&scout};
    ai.SetBarbarianTribeIndex(0);
    f.npc.units = {&ai};
    m.OnCombatOccurred(&attacker, &scout);
    f.grants.occupants.AddUnit({PlayerTypes(0), attacker.id, ComponentID::UNIT}, t.camp, 0, grid);
    m.OnImprovementDestroyed(f.lifetime, *grid.GetPlot(t.camp), 63, 0, false);
    check(read("after") == std::array{int(m.num_camps), int(m.total_camps_placed), t.camp.x, t.camp.y,
          int(t.alive), t.rampage_target, t.boldness, t.scouts, t.turns_since_scout_death, t.military},
          "archived manager and tribe fields");
    std::cout << "matched 10 fields in " << directory << '\n';
}

} // namespace

int main(int argc, char** argv) {
    clan_sites();
    live_camps();
    combat_events();
    destruction();
    removal();
    clear_camp();
    expel_camp();
    bribe();
    for (int i = 1; i < argc; ++i) archived(argv[i]);
    std::cout << "tribe_lifecycle checks passed\n";
}
