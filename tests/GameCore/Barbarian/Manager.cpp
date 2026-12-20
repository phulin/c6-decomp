#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameComponentFixture.hpp"
#include "PlotRows.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "DefinitionContext.hpp"
#include "ConstructionFixture.hpp"
#include "AssaultRules.hpp"
#include "ResearchFixture.hpp"
#include "CampAttackRules.hpp"
#include "BehaviorTreeGame.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Player/EventManager.hpp"
#include <cmath>
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <array>
#include <deque>
#include <iostream>
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace GameCore::AI {
bool GovernorJobUpdated(Player::Instance&);
void TestGovernorScheduler(Player::Instance&, GlobalAi&);
struct GrandStrategicTest {
    static bool Promote(GrandStrategic& strategy, unsigned id) { return strategy.AddPrimaryRegion(id); }
};

struct MilitaryTest {
    static const auto& Losses(const Military& military) { return military.m_turnsCitiesTaken; }
    static void ClearLossDirty(Military& military) { military.m_syncArchive.variables[8].dirty = false; }
    static auto& Definition(Military& military, unsigned slot) { return military.m_allowedOperations.at(slot); }
    static const auto& Defenses(const Military& military) { return military.m_civDefense; }
    static const auto& Jobs(const Military& military) { return military.m_opEvaluators; }
    static void Update(Military& military) { military.UpdateOps(); }
    static int Current(const Military& military, unsigned type) { return military.m_currentOperationTypes[type]; }
    static const auto& Evaluate(Military& military) {
        military.EvaluateNewOps();
        return military.m_opEvaluators;
    }
};
}

namespace {
using namespace Simulation;
using GameCore::UnitTypes;
constexpr auto none = 0xffffffffu;
constexpr PlotCoord center{6, 4};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

std::unique_ptr<GameCore::Game::Techs> tech_graph() {
    auto game = GameCore::Game::Techs::CreateComponent();
    game->definitions = {{1}, {2}, {3, -1, true}, {4}};
    Simulation::Test::SetResearchNodes(*game, {{0}, {1}, {2}, {3, false}});
    game->iteration = {GameCore::TechTypes{2}, GameCore::TechTypes{1}, GameCore::TechTypes{0}};
    return game;
}

std::unique_ptr<GameCore::Game::Culture> civic_graph() {
    auto game = GameCore::Game::Culture::CreateComponent();
    game->definitions = {{1}, {2}, {3, -1, true}, {4}};
    Simulation::Test::SetResearchNodes(*game, {{0}, {1}, {2}, {3, false}});
    return game;
}

struct Fixture {
    Simulation::Map::LiveCityMap map{14, 9, false, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields world{map, defs};
    std::vector<NpcUnitDefinition> units{
        {"one", {"CLASS_MELEE", "defender"}, 10},
        {"two", {"CLASS_RANGED"}, 30},
        {"three", {"CLASS_LIGHT_CAVALRY"}, 20},
        {"four", {"CLASS_BUILDER"}, 0},
        {"five", {"CLASS_MELEE"}, 10},
        {"boat", {"scout"}, 10, 0},
        {"six", {"CLASS_MELEE"}, 50, 1, true, false, 0, 0}
    };
    std::deque<NpcUnit> created{};
    std::vector<int> attempts{};
    NpcPlayer player{63, world, units};
    std::unique_ptr<GameCore::Game::Techs> techs_owner = tech_graph();
    GameCore::Game::Techs& techs = *techs_owner;
    std::unique_ptr<GameCore::Game::Culture> civics_owner = civic_graph();
    GameCore::Game::Culture& civics = *civics_owner;
    GameCore::Player::Techs owned{techs}, t1{techs}, t2{techs};
    GameCore::Player::Culture culture{civics}, c1{civics}, c2{civics};
    NpcKnowledge knowledge{techs, civics, owned, culture};
    GameCore::Barbarian::Manager m;
    GameCore::Random rng;

    Fixture() {
        defs.types = {0, 1, 2, 3, 4, 5};
        defs.terrains = PlotRows::terrains({{11}, {12, true}});
        defs.improvements = {{9}};
        defs.districts = {{PlotYield::city_center}};
        defs.terrain_changes = {{11, {PlotYield::food, 2}}};
        for (auto& plot : world.plots) plot.terrain = 0;
        player.occupied = [&](int i) {
            return std::ranges::any_of(player.units, [&](auto* unit) {
                return unit->location == map.GetPlotXY(i);
            });
        };
        player.tree_exists = [](auto id) { return id == 41; };
        player.create = [&](int type, PlotCoord p) {
            attempts.push_back(type);
            created.push_back({none, -1, type == 3 ? 3 : 0, -1, p});
            player.units.push_back(&created.back());
            return &created.back();
        };
        player.destroy = [&](NpcUnit& unit, bool immediate, int killer) {
            check(&unit == player.units.back() && immediate && killer == -1, "destruction arguments");
            player.units.pop_back();
            created.pop_back();
        };
        player.valid = [&](NpcUnit& unit, PlotCoord p, unsigned flags, PlotCoord& out, unsigned mode) {
            check(!unit.location.IsValid() && unit.tribe >= 0 && flags == 16 && mode == 2,
                "off-map validation follows tribe assignment");
            out = p;
            return true;
        };
        player.place = [](NpcUnit& unit, PlotCoord p, unsigned flags, unsigned extra) {
            check(flags == 1 && !extra, "placement flags");
            unit.location = p;
        };
        m.player = &player;
        m.knowledge = &knowledge;
        m.plots.resize(map.GetPlotCount());
        m.names = {{0}};
        auto& type = m.types.emplace_back();
        type.names = {0};
        type.melee = "CLASS_MELEE";
        type.ranged = "CLASS_RANGED";
        type.siege = "CLASS_LIGHT_CAVALRY";
        type.support = "CLASS_BUILDER";
        type.scout = "CLASS_LIGHT_CAVALRY";
        type.defender = "defender";
        m.set_improvement = [&](int i, int improvement, int owner) {
            check(owner == (improvement == -1 ? -1 : 63), "improvement owner");
            world.plots[i].improvement = static_cast<std::int16_t>(improvement);
            return true;
        };
    }

    GameCore::Barbarian::Instance& tribe() {
        auto& t = m.tribes.emplace_back();
        t.alive = true;
        t.camp = center;
        t.index = 0;
        t.name = 0;
        return t;
    }
};

using Signal = NpcGame::Signal;

void free_signals() {
    Fixture f;
    GameCore::FreeCities::Manager m;
    f.player.id = 62;
    std::vector<Signal> connected, removed;
    bool revealed = false;
    std::function<PlotCoord(int,int)> locate;
    NpcGame game;
    game.subscribe = [&](Signal signal, NpcGame::Receiver receiver) {
        check(revealed && std::get<GameCore::FreeCities::Manager*>(receiver) == &m && m.player == &f.player,
              "free signal recipient after reveal");
        if (signal == Signal::location) {
            check(!locate, "location disconnected before replacement");
            locate = [owner = std::get<GameCore::FreeCities::Manager*>(receiver)](int id, int index) {
                return owner->GetFreeCityLocation(id, index);
            };
        }
        connected.push_back(signal);
        return [&, signal] {
            removed.push_back(signal);
            if (signal == Signal::location) locate = {};
        };
    };
    m.archive_id = 51;
    m.cities.emplace_back().alive = true;
    m.cities[0].location = center;
    m.Initialize(game);
    check(m.game == &game && m.archive_id == 51 && !m.player && connected.empty(), "free parent link");
    m.InitializeSignals();
    check(connected.empty(), "absent player skips registration");
    GameCore::Configuration::Player::Instance slot;
    slot.level = Initialization::free_cities;
    m.InitializePlayer(f.player, slot, [&](int id) { revealed = id == 62; });
    check(&m.GetPlayer() == &f.player && m.GetPlayer().id == 62, "free cities borrows initialized player");
    const std::vector order{Signal::city_transferred, Signal::improvement_pillaged,
        Signal::building_pillaged, Signal::district_pillaged, Signal::combat, Signal::location};
    check(connected == order && removed.empty() && locate(62, 0) == center,
          "five game listeners then player location");
    connected.clear();
    m.InitializeSignals();
    check(connected == order && removed == order, "reinitialize disconnects all before rebinding");
    removed.clear();
    m.UninitializeSignals();
    m.UninitializeSignals();
    check(removed == order && m.player && !locate, "idempotent disconnect retains player");
    removed.clear();
    m.InitializeSignals();
    m.player = nullptr;
    m.InitializeSignals();
    check(removed == order && connected.size() == 2 * order.size(), "disconnect even without player");
    m.player = &f.player;
    m.InitializeSignals();
    removed.clear();
    m.Reset();
    check(!m.player && m.cities[0].alive && m.archive_id == 51 && removed == order,
          "manager reset preserves free city slots");
    m.player = &f.player;
    m.Uninitialize();
    check(!m.player && m.game == &game && m.archive_id == none && m.cities.size() == 1,
          "free uninitialize invalidates archive");
}

void component_constructors() {
    Fixture f;
    Components::Context context;
    Components::Game owner(context, {});
    check(!GameCore::FreeCities::Manager::Get(owner) && !GameCore::FreeCities::Manager::Edit(owner), "missing free cities");
    using FreeCities = GameCore::FreeCities::Manager;
    FreeCities::RegisterComponent(owner, "FreeCitiesManager", [] { return FreeCities::CreateComponent().release(); });
    check(owner.free_cities_index == 0 && owner.free_cities_hash == GameCore::Utilities::MakeHash("FreeCitiesManager") &&
          !FreeCities::Get(owner), "registration records index and hash before creation");
    auto fresh = FreeCities::CreateComponent();
    check(!fresh->player && !fresh->game && fresh->control_priority == 4 && fresh->cities.empty() &&
          std::ranges::none_of(fresh->handles, [](auto& h) { return h.get(); }), "manager defaults");
    owner.AddComponent(owner.m_kComponentRegistry.front().m_kCreator(), owner.m_kComponentRegistry.front().m_szID.c_str());
    auto* manager = GameCore::FreeCities::Manager::Edit(owner);
    check(manager && GameCore::FreeCities::Manager::Get(owner) == manager, "shared game component");
    manager->player = &f.player;
    GameCore::FreeCities::Instance city;
    check(!city.parent && !city.location.IsValid() && city.buildable_units.empty() &&
          city.buildable_walls.empty(), "fresh free city");
    city.parent = &f.player;
    city.location = center;
    city.index = 3;
    city.alive = true;
    city.turns_since_unit = 7;
    city.retaliation_target = 2;
    city.retaliation_tree = 32;
    city.urban_defenses = 77;
    city.buildable_units = {true, false};
    city.buildable_walls = {false, true};
    GameCore::FreeCities::Instance moved(std::move(city));
    check(city.parent == &f.player && moved.parent == city.parent && moved.alive &&
          moved.location == center && moved.index == 3 && moved.turns_since_unit == 7 &&
          moved.retaliation_target == 2 && moved.retaliation_tree == 32 && moved.urban_defenses == 77 &&
          moved.buildable_units == std::vector<bool>{true, false} &&
          moved.buildable_walls == std::vector<bool>{false, true}, "free city parent and build masks");
    manager->cities.push_back(std::move(moved));
    check(GameCore::FreeCities::Manager::Get(owner)->GetFreeCityAt(center) == &manager->cities.front(),
          "registered free city lookup");

    GameCore::Barbarian::Instance tribe;
    tribe.index = 5;
    tribe.camp = center;
    tribe.alive = true;
    tribe.scouted = {{2, 7}};
    tribe.raided = {{3, 9}};
    tribe.needed = {"scout"};
    tribe.last_raid = 13;
    tribe.clan_techs = {4};
    tribe.bribes = {5};
    tribe.stats.emplace_back().hired = {UnitTypes{2}};
    tribe.incite_targets = {{7, 100}};
    tribe.local_food = 42;
    const auto* scouted = tribe.scouted.data();
    GameCore::Barbarian::Instance camp(std::move(tribe));
    check(camp.index == 5 && camp.camp == center && camp.alive && camp.scouted.data() == scouted &&
          camp.scouted[0].id == 7 && camp.raided[0].owner == 3 && camp.needed[0] == "scout" &&
          camp.last_raid == 13 && camp.clan_techs[0] == 4 && camp.bribes[0] == 5 &&
          camp.stats[0].hired[0] == UnitTypes{2} && camp.incite_targets == InciteTargets{{7, 100}} &&
          tribe.incite_targets == camp.incite_targets && camp.local_food == 42,
          "tribe transfers containers but copies the weighted list");
    camp.incite_targets[0].second = 7;
    check(tribe.incite_targets[0].second == 100, "weighted targets have independent storage");
}

void free_events(Test::ConstructionFixture& world) {
    using GameCore::PlayerTypes;
    auto& owner = world.game.players[1];
    auto& military = owner.GetMilitaryAI();
    auto& trees = owner.GetBehaviorTreeManager();
    const auto& ops = military.GetAllOperations();
    const std::vector<NpcUnitDefinition> definitions;
    NpcPlayer npc{1, world.yields, definitions};
    npc.live = &owner;
    GameCore::FreeCities::Manager m;
    NpcGame game;
    game.occupants = &world.grants.occupants;
    m.Initialize(game);
    m.InitializePlayer(npc, world.config.slots[1], [](int) {});
    m.city_at = [](auto) -> FreeCitySite* { return nullptr; };
    m.cities.resize(4);
    for (int i = 0; i < 4; ++i) {
        auto& city = m.cities[i];
        city.parent = &npc;
        city.index = i;
        if (i != 3) city.location = center;
        city.alive = i != 0;
    }
    check(m.GetFreeCityLocation(1, 0) == center && !m.GetFreeCityLocation(0, 1).IsValid() &&
          !m.GetFreeCityLocation(1, -1).IsValid() && !m.GetFreeCityLocation(1, 4).IsValid(),
          "index lookup includes inactive slots");
    auto& first = m.cities[1];
    check(m.GetFreeCityAt(center) == &first && !m.GetFreeCityAt({1,1}) &&
          !m.GetFreeCityAt({-9999,-9999}), "coordinate lookup requires valid location and live slot");

    auto& attackers = world.cities.players.at(2).cities;
    const auto target = attackers.begin()->second.GetLocation();
    auto saved = std::exchange(attackers, {});
    check(!first.StartRetaliationBehaviorTree(PlayerTypes{2}) && !ops.size(),
          "no cities leave an invalid target without a matching wartime evaluator");
    attackers = std::move(saved);
    auto& destination = world.yields.plots.at(world.map.GetPlotIndex(target));
    destination.owner = 2;
    const auto* tile = world.map.GetPlot(4);
    auto& plot = world.yields.plots.at(4);
    plot.owner = 1;
    plot.city_id = 9;
    world.yields.cities.push_back({{1,9}, world.map.GetPlotIndex(center)});
    auto* city = &world.yields.cities.back();
    auto& occupants = world.grants.occupants;
    occupants.AddUnit({PlayerTypes(2), 110, ComponentID::UNIT}, tile->location, 1, world.map);
    m.RetaliateForCityAt({1, 1}, 2);
    m.OnImprovementPillaged(*tile);
    m.OnDistrictPillaged(tile);
    m.OnBuildingPillaged(city, true);
    check(!ops.size(), "absent layer zero or unmatched city");
    occupants.AddUnit({PlayerTypes(0), 111, ComponentID::UNIT}, tile->location, 0, world.map);
    occupants.AddUnit({PlayerTypes(2), 112, ComponentID::UNIT}, tile->location, 0, world.map);
    occupants.AddUnit({PlayerTypes(2), 113, ComponentID::UNIT}, center, 0, world.map);
    occupants.AddUnit({PlayerTypes(0), 114, ComponentID::UNIT}, center, 0, world.map);
    const PlotCoord other{3, 3};
    world.city.identity.location = other;
    world.yields.plots.at(world.map.GetPlotIndex(other)).owner = 0;
    first.retaliation_tree = 41;
    check(!first.StartRetaliationBehaviorTree(PlayerTypes{2}) && !ops.size(), "tree alone blocks a raid");
    first.retaliation_tree = none;
    auto& limits = military.GetAllowedOperationTypes();
    const auto limit = std::exchange(limits[1], 0);
    check(!first.StartRetaliationBehaviorTree(PlayerTypes{2}) && !ops.size() &&
          first.retaliation_tree == none && first.retaliation_target == -1, "raid quota rejection");
    limits[1] = limit;
    auto& def = GameCore::AI::MilitaryTest::Definition(military, 0);
    auto name = std::exchange(def.BehaviorTreeName, {});
    check(first.StartRetaliationBehaviorTree(PlayerTypes{2}) && ops.size() == 1 &&
          first.retaliation_tree == none && first.retaliation_target == -1,
          "operation creation succeeds without a tree and leaves both guards clear");
    military.EndOperation((*ops.begin()).GetControlId());
    def.BehaviorTreeName = std::move(name);
    auto& control = owner.GetAiControlManager();
    auto previous = none;
    const auto verify = [&](int attacker, PlotCoord point) {
        auto* tree = trees.FindById(first.retaliation_tree);
        check(tree && tree->ownerName() == "Free City 1" && tree->GetTreeName() == "Free Cities Assault" &&
              first.retaliation_target == attacker && m.cities[0].retaliation_tree == none &&
              m.cities[2].retaliation_tree == none && ops.size() == 1, "first living slot starts one assault");
        const auto* op = tree->GetOperation();
        check(op && op->IsActive() && op->GetEnemyPlayer() == PlayerTypes{-1} && op->GetTargetPoint() == point &&
              op->rallyPoint() == center && op->teams().at(0).m_opPositions[1] == point &&
              op->teams().at(0).m_opPositions[0] == center, "raid sets team points and leaves enemy unspecified");
        const auto id = tree->GetControlId();
        check(control.Find(id) && op->GetTreeControlId() == id &&
              (previous == none || (id == previous + 0x10000 && !control.Find(previous))),
              "successive assaults reuse the slot with a new controller generation");
        previous = id;
        m.OnCombatOccurred(0, 1, tile);
        check(ops.size() == 1 && first.retaliation_target == attacker, "no duplicate retaliation");
        trees.DestroyTree(first.retaliation_tree, op->GetControlId());
        check(!control.Find(id), "retiring the assault releases its controller");
        first.OnTurnActivate(m, world.gameplay);
        check(first.retaliation_tree == none && first.retaliation_target == attacker &&
              !first.StartRetaliationBehaviorTree(PlayerTypes{2}), "expired tree retains the target guard");
        first.Reset(npc);
        first.alive = true;
    };
    auto& signals = world.game.GetSignals();
    signals.improvement_pillaged.Emit(tile, 0);
    verify(2, target);
    PlotYield::DistrictState state{0};
    DistrictWork district{state, tile->index};
    signals.district_pillaged.Emit(&district);
    verify(2, target);
    auto& building = world.cities.players.at(1).cities.try_emplace(9, WorkerCityID{1, 9},
        world.grants.State(1).religion).first->second;
    building.identity.location = center;
    signals.building_pillage_changed.Emit(&building, 0, false);
    check(!ops.size(), "building repair is ignored");
    signals.building_pillage_changed.Emit(&building, 0, true);
    verify(0, other);
    m.OnCombatOccurred(2, 1, tile);
    verify(2, target);
    m.OnCombatOccurred(2, 0, tile);
    m.OnCombatOccurred(2, 1, nullptr);
    m.OnBuildingPillaged(nullptr, true);
    m.OnBuildingPillaged(city, false);
    m.OnDistrictPillaged(nullptr);
    plot.city_id = 10;
    m.OnCombatOccurred(2, 1, tile);
    m.OnImprovementPillaged(*tile);
    city->key.owner = plot.owner = 0;
    plot.city_id = 9;
    m.OnBuildingPillaged(city, true);
    m.OnDistrictPillaged(tile);
    m.OnImprovementPillaged(*tile);
    plot.owner = city->key.owner = 1;
    occupants.AddUnit({PlayerTypes(-1), 115, ComponentID::UNIT}, tile->location, 0, world.map);
    m.OnImprovementPillaged(*tile);
    m.OnDistrictPillaged(tile);
    check(!ops.size() && !world.gameplay.GetCallCount(), "foreign, repaired, missing and invalid owner cases");
    m.UninitializeSignals();
    m.UninitializeSignals();
    signals.building_pillage_changed.Emit(&building, 0, true);
    check(!ops.size(), "unsubscribed city ignores pillage");
}

void free_reset() {
    Fixture f;
    GameCore::FreeCities::Instance city;
    city.index = 8;
    city.location = center;
    city.alive = true;
    city.turns_since_unit = 4;
    city.urban_defenses = 5;
    city.retaliation_target = 2;
    city.retaliation_tree = 41;
    city.buildable_units = {true,false,true};
    city.buildable_walls = {true};
    f.defs.buildings = {{100},{101}};
    check(city.GetUrbanDefenses() == 5, "urban defense value");
    std::vector<unsigned> removed;
    f.player.remove_tree = [&](unsigned tree) {
        check(!city.alive && !city.turns_since_unit && !city.GetUrbanDefenses() &&
              city.retaliation_target == -1 && city.retaliation_tree == tree,
              "free reset state at removal");
        removed.push_back(tree);
    };
    city.Reset(f.player);
    check(city.index == 8 && city.location == center && city.retaliation_tree == none &&
          city.buildable_units == std::vector<bool>(f.units.size()) && city.buildable_walls == std::vector<bool>(2),
          "free reset preserves identity and rebuilds lists from definition counts");
    city.alive = true;
    city.Uninitialize(f.player);
    check(!city.alive && removed == std::vector<unsigned>{41, none}, "uninitialize resets invalid tree too");
}

void tribe_reset() {
    Fixture f;
    auto& t = f.tribe();
    t.scouting_tree = 11;
    t.attack_tree = 42;
    t.local_food = 8;
    t.bribes = {6};
    t.stats.resize(1);
    t.stats[0].hired = {UnitTypes{12}};
    t.incite_targets = {{2,1}};
    std::vector<unsigned> removed;
    f.player.remove_tree = [&](unsigned tree) { removed.push_back(tree); };
    t.Reset(f.player);
    check(removed == std::vector<unsigned>{11,none,42} && t.scouting_tree == none &&
          t.attack_tree == none && t.raiding_tree == none && t.bribes == std::vector<int>(64) &&
          t.stats.size() == 64 && t.stats.front().hired.empty() && t.stats.back().last_turns[0] == -1 &&
          t.incite_targets.empty() && !t.local_food && t.alive && t.camp == center, "tribe reset");
    t.incite_targets.emplace_back(3, 4);
    t.Uninitialize(f.player);
    check(removed.size() == 6 && t.bribes.empty() && t.stats.empty() && t.incite_targets.empty(),
          "tribe uninitialize releases player state");
}

void barbarian_signals() {
    Fixture f;
    auto& m = f.m;
    NpcGame game;
    GameCore::AI::Control::Manager control;
    std::vector<Signal> connected, removed;
    const std::vector order{Signal::tree_notice, Signal::location, Signal::combat, Signal::game_started,
        Signal::improvement_created, Signal::improvement_destroyed, Signal::city_spotted,
        Signal::pillage, Signal::turn_activate};
    game.subscribe = [&](Signal signal, NpcGame::Receiver receiver) {
        check(std::get<GameCore::Barbarian::Manager*>(receiver) == &m && m.archive_id == 0x44003f,
              "archive before registration");
        connected.push_back(signal);
        if (signal == Signal::turn_activate) control.listeners.emplace_back(&m);
        return [&, signal] {
            removed.push_back(signal);
            if (signal == Signal::turn_activate) control.listeners.pop_back();
        };
    };
    f.units[1].tags.push_back("CLASS_ANTI_CAVALRY");
    f.units[4].tags.push_back("CLASS_ANTI_CAVALRY");
    m.Initialize(game);
    check(m.game == &game && connected.empty(), "unmodded manager initialization");
    GameCore::Configuration::Player::Instance slot;
    slot.level = Initialization::barbarian;
    m.InitializePlayer(f.player, slot, 0, std::array{0}, 3);
    check(connected == order && m.defender_types == std::vector{1,4} &&
          std::get<GameCore::Barbarian::Manager*>(control.listeners.at(0)) == &m, "signal order and defender scan");
    f.knowledge.free_techs = {true};
    control.DoTurnActivate(false, f.rng);
    check(!f.owned.acquired[0], "registered listener skips repeat activation");
    control.DoTurnActivate(true, f.rng);
    check(f.owned.acquired[0] && !f.rng.calls, "registered listener acquires tech on first activation");
    m.num_camps = m.total_camps_placed = 3;
    m.desired_camps = 8;
    m.allowed_raid_turn[2] = 15;
    m.previous_camps.emplace_back(10);
    m.regions.push_back({2, {}});
    f.tribe();
    f.player.remove_tree = [&](unsigned) { check(removed.size() == 9, "disconnect before tribes"); };
    m.Reset();
    check(removed == std::vector{Signal::combat, Signal::game_started, Signal::improvement_created,
          Signal::improvement_destroyed, Signal::pillage, Signal::city_spotted, Signal::tree_notice,
          Signal::location, Signal::turn_activate} && control.listeners.empty(), "disconnect order");
    check(!m.player && m.tribes.empty() && m.regions.empty() && m.previous_camps.empty() &&
          m.defender_types.empty() && !m.num_camps && !m.total_camps_placed && m.improvement == -1 &&
          m.desired_camps == 8 && m.allowed_raid_turn[2] == 15 && m.archive_id == 0x44003f,
          "barbarian manager selective reset");
    m.player = &f.player;
    connected.clear();
    removed.clear();
    m.InitializeSignals();
    m.InitializeSignals();
    check(connected.size() == 18 && removed.empty() && m.defender_types == std::vector{1,4,1,4},
          "repeat barbarian setup appends defenders and overwrites handles");
    game.signals_available = false;
    f.player.initialized = false;
    control.listeners.clear();
    m.Uninitialize();
    check(!m.player && m.archive_id == none && removed.empty() && !m.handles[0] && !m.handles[8],
          "unavailable game and torn-down player");
}

void clan_lifetime() {
    using Tribe = GameCore::Barbarian::Instance;
    Tribe::ClanPlayerStats stats;
    stats.counts = {3, 4, 5, 6, 7};
    stats.last_turns = {-1, 20, 10, 30, 40};
    stats.AddHiredUnit(UnitTypes{3});
    stats.AddHiredUnit(UnitTypes{7});
    auto same = [&](const Tribe::ClanPlayerStats& other) {
        return stats.counts == other.counts && stats.last_turns == other.last_turns &&
               stats.hired == other.hired && stats.hired.data() != other.hired.data();
    };
    {
        Tribe tribe;
        auto& assigned = tribe.stats.emplace_back();
        assigned.AddHiredUnit(UnitTypes{11});
        Tribe::ClanPlayerStats copy(stats);
        check(same(copy) && &(assigned = stats) == &assigned && same(assigned) &&
              assigned.hired.data() != copy.hired.data(), "independent hired lists on both copies");
        const auto* storage = copy.hired.data();
        Tribe::ClanPlayerStats moved(std::move(copy));
        check(same(moved) && moved.hired.data() == storage, "move construction transfers the list");
        check(&(assigned = std::move(moved)) == &assigned && same(assigned) && assigned.hired.data() == storage,
              "move assignment replaces previous hires");
    }
    check(stats.hired.size() == 2 && stats.hired.back() == UnitTypes{7}, "source survives tribe destruction");

    auto owner = std::make_shared<int>(1);
    bool disconnected = false;
    Requirements::Signal<GameCore::City::Instance*, bool> built;
    {
        GameCore::Barbarian::ClansManager clans;
        check(clans.manager.IsNULL() && !clans.m_kOnCityBuilt.get() && clans.unique_claims.empty() &&
              std::ranges::none_of(clans.handles, [](const auto& h) { return bool(h); }),
              "empty clan handles, parent and claims");
        clans.unique_claims.emplace_back(UnitTypes{1}, 3, 4);
        clans.m_kOnCityBuilt = built.SubscribeHandle([](auto*, bool) {});
        clans.handles.back() = [owner, &disconnected] { disconnected = true; };
        check(!built.Empty() && owner.use_count() == 2, "native city handle and host capture are live");
    }
    check(built.Empty() && !disconnected && owner.use_count() == 1,
          "destruction disconnects the city handle and releases borrowed host callbacks");

    GameCore::Barbarian::Manager parent;
    GameCore::Barbarian::ClansManager source, target{25, 10, 5};
    source.manager = &parent;
    source.unique_claims.emplace_back(UnitTypes{7}, 12, 24);
    source.m_iUniqueUnitClaimCounter = 9;
    source.m_iConversionPointThreshold = 151;
    const auto* claims = source.unique_claims.data();
    source.m_kOnCityBuilt = built.SubscribeHandle([](auto*, bool) {});
    const auto token = source.m_kOnCityBuilt.get();
    std::vector<std::size_t> released;
    for (std::size_t i = 0; i < source.handles.size(); ++i)
        source.handles[i] = [&, i] { released.push_back(i); };
    target.handles[0] = [&] { disconnected = true; };
    target.unique_claims.emplace_back(UnitTypes{1}, 0, 0);
    check(&(target = std::move(source)) == &target && target.manager == &parent && source.manager == &parent &&
          target.unique_claims.data() == claims && target.unique_claims[0].m_iTurnClaimed == 24 &&
          target.m_iUniqueUnitClaimCounter == 9 && target.GetConversionPointThreshold() == 151 &&
          !source.m_kOnCityBuilt.get() && target.m_kOnCityBuilt.get() == token && token && !disconnected,
          "clan move copies parent and counters and transfers handles and claim storage");
    source.Uninitialize();
    check(released.empty() && !built.Empty(), "moved-from clan manager releases no listeners");
    target.Uninitialize();
    check(built.Empty() && released == std::vector<std::size_t>{0,1,2,3,4,5,6,7,8,9,10,11},
          "moved handles retain the original disconnect operations");
    target = GameCore::Barbarian::ClansManager{};
    check(target.manager.IsNULL() && target.unique_claims.empty() && target.increment_chance == 25 &&
          !target.m_iUniqueUnitClaimCounter && !target.GetConversionPointThreshold(),
          "archive reset clears native state and preserves host settings");
}

void clan_signals() {
    Fixture f;
    auto& m = f.m;
    GameCore::Barbarian::ClansManager clans{};
    NpcGame game;
    const std::vector order{Signal::tribe_created, Signal::tribe_destroyed, Signal::tech_stolen,
        Signal::unique_unit_claimed, Signal::converted, Signal::raided, Signal::hired, Signal::bribed,
        Signal::bribe_expired, Signal::ransomed, Signal::incited, Signal::turn_ended};
    std::vector<Signal> connected, removed;
    game.subscribe = [&](Signal signal, NpcGame::Receiver receiver) {
        check(m.game == &game && clans.manager == &m && std::get<GameCore::Barbarian::ClansManager*>(receiver) == &clans,
              "parent links before clan subscriptions");
        connected.push_back(signal);
        return [&, signal] { removed.push_back(signal); };
    };
    m.Initialize(game);
    clans.Initialize(m);
    check(clans.manager == &m && connected.empty(), "inactive clan capability");
    m.clans = &clans;
    clans.SubscribeToSignals();
    check(connected == order, "clan subscriptions");
    clans.UnsubscribeFromSignals();
    check(removed == order, "clan unsubscribe order");
    connected.clear();
    removed.clear();
    m.Initialize(game);
    check(connected == order, "barbarian initializes active clans");
    clans.Uninitialize();
    check(removed == order && clans.manager == &m, "clan cleanup preserves parent");
    removed.clear();
    clans.Initialize(m);
    m.Uninitialize();
    check(removed == order && !m.player, "manager delegates clan teardown");
    game.subscribe = {};
    m.Initialize(game);
    check(std::ranges::none_of(clans.handles, [](const auto& h) { return bool(h); }),
          "detached manager without a host signal adapter");
    clans.Uninitialize();
}

void barbarian_events() {
    Fixture f;
    auto& m = f.m;
    m.tribes.resize(2);
    auto& t = m.tribes.front();
    t.raiding_tree = 5;
    m.tribes[1].attack_tree = 8;
    f.player.tree_target = [](unsigned id) { return TreeTarget{int(id), 1 + int(id)}; };
    check(m.GetRaidingTribe(6) == &t && !m.GetRaidingTribe(9) &&
          m.GetAttackingTribe(9) == &m.tribes[1] && !m.GetAttackingTribe(6),
          "match resolved target even in inactive slots");
    int notices = 0;
    m.tree_notice = [&](GameCore::Barbarian::Instance& tribe, unsigned id) {
        check(&tribe == &t && id == 12, "notice receiver");
        ++notices;
    };
    for (auto index : {-1, 0, 2}) m.OnBehaviorTreeNotice(12, index);
    check(notices == 1, "notice bounds");
    GameCore::Barbarian::ClansManager clans{};
    m.clans = &clans;
    m.allowed_raid_turn.resize(64);
    m.max_throttle_per_raid = 10;
    m.lower_throttle_per_difficulty = 3;
    m.current_turn = 4;
    m.handicap = [&](int owner) { check(owner == 2, "spotted owner"); return 2; };
    const auto& tile = *f.map.GetPlot(4);
    auto& plot = f.world.plots.at(4);
    plot.owner = 2;
    GameCore::Unit::Instance record{1, 0, 14};
    NpcUnit scout;
    scout.record = &record;
    int alerts = 0;
    m.city_spotted = [&](GameCore::Barbarian::Instance& tribe, const NpcUnit& unit, const PlotYield::CityState* city) {
        check(&tribe == &t && &unit == &scout && (!alerts ? !city : city == &f.world.cities[0]),
              "forward resolved or missing city");
        ++alerts;
    };
    m.OnCitySpotted(scout, tile);
    record.owner = 63;
    m.OnCitySpotted(scout, tile);
    record.barbarian_tribe = 0;
    m.OnCitySpotted(scout, tile);
    scout.ai_type = 2;
    m.OnCitySpotted(scout, tile);
    check(!alerts && t.incite_targets == InciteTargets{{2,2}}, "incite before scout and improvement gates");
    plot.improvement = 0;
    m.OnCitySpotted(scout, tile);
    m.OnCitySpotted(scout, tile);
    check(alerts == 1 && m.allowed_raid_turn[2] == 8 && t.incite_targets == InciteTargets{{2,4}},
          "throttle even after missing city");
    m.current_turn = 8;
    m.handicap = [](int) { return 4; };
    m.clans = nullptr;
    plot.improvement = -1;
    PlotYield::DistrictState district{0};
    plot.district = &district;
    plot.city_id = 11;
    f.world.cities.push_back({{2,11}, 4});
    m.OnCitySpotted(scout, tile);
    check(alerts == 2 && m.allowed_raid_turn[2] == 8 && t.incite_targets == InciteTargets{{2,4}} &&
          !f.rng.calls, "district at threshold and zero-clamped delay");
}

void component_and_state() {
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](Components::Group, std::string_view) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    check(!GameCore::Barbarian::Manager::Get(game) && !GameCore::Barbarian::Manager::Edit(game), "no component yet");
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    check(game.barbarian_index == 13 && game.barbarian_hash == GameCore::Utilities::MakeHash("BarbarianManager"),
          "XP2 registration order and name");
    GameCore::Barbarian::Manager::RegisterComponent(game, "BarbarianManager", [] { return GameCore::Barbarian::Manager::CreateComponent().release(); });
    auto fresh = GameCore::Barbarian::Manager::CreateComponent();
    check(fresh && !fresh->player && fresh->control_priority == 4 && !fresh->desired_camps &&
          !fresh->total_camps_placed && fresh->improvement == -1, "empty component defaults");
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto& manager = *GameCore::Barbarian::Manager::Edit(game);
    check(&manager == GameCore::Barbarian::Manager::Get(game) &&
          manager.GetClansManager() == &manager.clan_state && manager.EditClansManager() == manager.GetClansManager() &&
          manager.GetClansManager() != fresh->GetClansManager(), "live component owns its clan state");
    GameCore::Barbarian::ClansManager clans{};
    manager.clans = &clans;
    check(manager.EditClansManager() == &clans && manager.GetClansManager() == &clans, "same clans");
    Fixture f;
    f.player.remove_tree = [](unsigned) {};
    manager.player = &f.player;
    auto& slots = manager.EditTribes();
    slots.resize(4);
    check(&manager.GetTribes() == &slots && !slots.front().camp.IsValid() &&
          slots.front().scouted.empty() && slots.front().bribes.empty(), "default tribe containers");
    auto& t = slots[0];
    t.name = 5;
    t.index = 8;
    t.raid_score = 9;
    t.InitializeSignals();
    t.EditDynamicProperties().inciter = 2;
    check(&t.GetDynamicProperties() == &t.EditDynamicProperties() &&
          t.GetDynamicProperties().inciter == 2 && !t.GetDynamicProperties().last_bribe,
          "optional properties alias the live slot");
    check(manager.GetTribeType(-1) == -1 && manager.GetTribeType(0) == 5 && manager.GetTribeType(4) == -1,
          "indexed query returns name even for dead tribe");
    manager.IncrementTurnsInTerritory(0, false);
    check(t.GetRaidScore() == 10 && manager.GetRaidScoreForTribe(0) == 10, "score includes territory");
    t.raid_score = INT32_MAX;
    check(t.GetRaidScore() == INT32_MIN, "signed score wraps");
    manager.IncrementTurnsInTerritory(0, true);
    check(!t.turns_in_enemy_territory && t.GetRaidScore() == INT32_MAX, "territory reset preserves score");
    t.SetRampageTarget(4);
    slots[1].alive = true;
    slots[1].SetRampageTarget(2);
    slots[3].index = 2;
    slots[3].SetRampageTarget(0);
    std::vector<int> out{9};
    manager.GetRampagingTribes(out);
    check(out == std::vector{8,2} && t.GetRampageTarget() == 4 && manager.GetRampageTarget(1) == 2 &&
          manager.GetRampageTarget(-1) == -1 && manager.GetRampageTarget(4) == -1,
          "dead rampagers in slot order, direct target query includes living");
    manager.defender_types = {7,9};
    check(manager.IsDefender(9) && !manager.IsDefender(2), "defender lookup");
    game.UninitializeComponents();
}

void placement_visitors() {
    Fixture f;
    auto& m = f.m;
    auto& t = f.tribe();
    const auto& plot = *f.map.GetPlot(center);
    auto& data = f.world.plots[plot.index];
    m.improvement = 0;
    m.min_camp = 0;
    m.plots[plot.index].can_have_camp = true;
    GameCore::Barbarian::CampLocation history;
    check(history.GetPlotIndex() == -1, "negative default");
    history.SetPlotIndex(plot.index);
    GameCore::Barbarian::CampLocation copied, moved;
    check(&(copied = history) == &copied && copied.GetPlotIndex() == plot.index &&
          &(moved = std::move(copied)) == &moved && moved == history && copied == history,
          "camp assignment returns the destination and preserves the source index");
    GameCore::Barbarian::CampLocationEvaluation site;
    int scratch = 7;
    check(site.Location == PlotCoord::Default() && site.Score.GetRaw() == -256 && m.EvaluateRegionPlot(plot, site, scratch) &&
          site.Location == plot.location && site.Score.IsZero() && scratch == 7, "delegate leaves scratch untouched");
    check(GameCore::Barbarian::CampLocationEvaluation::LowerScore(GameCore::Barbarian::CampLocationEvaluation{}, site) && !GameCore::Barbarian::CampLocationEvaluation::LowerScore(site, {{4,0},0}),
          "regional selection compares score alone");
    bool found = false;
    const GameCore::Map::IInstance::Plot* last = nullptr;
    data.resource = 3;
    data.owner = 2;
    m.VisitResource(plot, 3, found, last);
    check(!found && !last, "owned resource excluded");
    data.owner = -1;
    m.VisitResource(plot, 3, found, last);
    const auto* next = f.map.GetPlot(plot.index+1);
    f.world.plots[next->index].resource = 3;
    m.VisitResource(*next, 3, found, last);
    check(found && last == next, "last neutral resource retained");
    data.resource = -1;
    t.VisitFoodPlot(f.world, nullptr);
    t.VisitFoodPlot(f.world, &plot);
    data.owner = 2;
    t.VisitFoodPlot(f.world, &plot);
    check(t.GetLocalFoodYield() == 2, "null and owned plots skipped");
    m.alive_majors.push_back({2,f.t1,f.c1,true,2});
    PlotYield::DistrictState district{0};
    data.district = &district;
    int farthest = 0;
    bool blocked = false;
    m.VisitCampNeighbor(f.world.map, f.world.map.GetPlotXY(plot.index + 1), plot, 2, m.min_city,
                        m.min_camp, GameCore::ImprovementTypes(m.improvement), farthest, blocked);
    check(blocked && farthest == 1, "human city blocks inside special radius");
    m.VisitCampNeighbor(f.world.map, f.world.map.GetPlotXY(plot.index + 3), plot, 2, m.min_city,
                        m.min_camp, GameCore::ImprovementTypes(m.improvement), farthest, blocked);
    check(blocked && farthest == 3, "keep measuring after rejection");
    data.district = nullptr;
    data.owner = -1;
    int coast = 0;
    bool sea = false;
    data.terrain = 1;
    data.impassable = true;
    m.VisitCoast(plot, coast, sea);
    data.impassable = false;
    m.plots[plot.index].lake = true;
    m.VisitCoast(plot, coast, sea);
    check(!sea && coast == 1, "passable lake counts");
    m.plots[plot.index].lake = false;
    m.VisitCoast(plot, coast, sea);
    check(sea && coast == 2, "open water sets sea flag");
    std::vector<NpcUnit*> result;
    t.VisitUnitSite(f.player, plot, 0, 1, result);
    GameCore::FreeCities::Instance city;
    city.index = 3;
    city.VisitUnitSite(f.player, plot, 5, 1, result);
    check(f.attempts.empty(), "land domain required by Free Cities even for water definition");
    f.player.unit_initialized = [&](NpcUnit& unit) {
        check(result.size() == 1 && result[0] == &unit && unit.tribe == 0 && unit.location == center,
              "placement and append before signal");
    };
    t.VisitUnitSite(f.player, plot, 5, 1, result);
    t.VisitUnitSite(f.player, *next, 0, 1, result);
    city.VisitUnitSite(f.player, *next, 0, 2, result);
    check(result.size() == 2 && result.back()->tribe == 3 && result.back()->location == next->location &&
          f.attempts == std::vector{5,0} && !f.rng.calls, "limit and direct free placement");
}

void external_spawns() {
    Fixture f;
    auto& m = f.m;
    m.improvement = 0;
    m.create_initial_units = false;
    const auto site = f.map.GetPlotIndex(center);
    int signals = 0;
    auto set = m.set_improvement;
    m.set_improvement = [&](int i, int improvement, int owner) {
        check(m.ignore_improvement, "guard before builder");
        set(i, improvement, owner);
        m.OnImprovementCreated(i, improvement, f.rng);
        return true;
    };
    m.tribe_created = [&](const auto& tribe) {
        check(!m.ignore_improvement && tribe.alive && tribe.index == signals++, "initialized before signal");
    };
    f.rng.Initialize(1);
    check(m.CreateTribeOfType(0, 999, f.rng) == -1 && !f.rng.calls, "off map");
    check(m.CreateTribeOfType(-1, site, f.rng) == -1 && !f.rng.calls &&
          f.world.plots[site].improvement == 0 && !signals, "name failure retains improvement");
    check(m.CreateSpecificTribe(0, site) == -1 && m.CreateTribeOfType(0, site, f.rng) == -1 &&
          !f.rng.calls, "existing improvement blocks either request");
    f.world.plots[site].improvement = -1;
    check(m.CreateSpecificTribe(0, site) == 0 && !f.rng.calls && m.tribes[0].camp == center &&
          m.CreateTribeOfType(0, site + 1, f.rng) == 1 && f.rng.calls == 1 &&
          f.rng.seed == 1103527590 && m.tribes[1].name == 0, "specified name then reuse by type");
    check(m.CreateSpecificTribe(0, -1) == 2 && !m.tribes[2].camp.IsValid() &&
          m.tribes[2].GetLocalFoodYield() == 1 && signals == 3 &&
          !m.num_camps && !m.total_camps_placed && m.previous_camps.empty(), "unplaced explicit tribe");
    check(!m.CreateTribeUnits(9, "CLASS_MELEE", 1, -1, 0) &&
          !m.CreateTribeUnits(2, "CLASS_MELEE", 1, -1, 0) && f.created.empty(), "no slot or fallback");
    check(!m.CreateTribeUnits(0, "CLASS_MELEE", 2, -1, 0) && f.created.size() == 1 &&
          f.created.front().location == center, "partial request retains unit at fallback");
    check(m.CreateTribeUnits(2, "CLASS_RANGED", 1, site+1, 0) &&
          f.created.back().tribe == 2 && f.created.back().location == f.map.GetPlotXY(site+1),
          "explicit site supersedes missing camp");
    auto& t = m.tribes[0];
    t.SetRequiredSpawn({"old"});
    std::vector<std::string> tags{"CLASS_MELEE", "CLASS_RANGED"};
    m.SetNeededSpawns(0, tags);
    m.SetNeededSpawns(-1, {});
    m.SetNeededSpawns(4, {});
    tags.clear();
    m.ChangeSpawnRate(0, 1);
    m.ChangeSpawnRate(-1, 8);
    m.ChangeSpawnRate(4, 8);
    check(t.interval == 1 && t.needed.size() == 2 && t.needed.front() == "CLASS_MELEE", "copy ordered tags");
    t.OnTurnActivate(m, f.rng);
    check(t.needed == std::vector<std::string>{"CLASS_RANGED"} && f.rng.calls == 1,
          "external order advances queue without RNG");
    f.units[6].tags = {"late"};
    t.clan_techs = {0};
    check(!t.HasUnit(m, "") && !t.HasUnit(m, "late") && t.HasUnit(m, "CLASS_RANGED"),
          "tag eligibility uses player tech");
    f.owned.acquired[0] = true;
    check(!t.HasUnit(m, "late"), "also needs civic");
    f.culture.acquired[0] = true;
    check(t.HasUnit(m, "late"), "both prerequisites acquired");
    f.units[6].can_ever_train = false;
    check(!t.HasUnit(m, "late"), "training gate");
}

void external_city_orders() {
    Fixture f;
    auto& m = f.m;
    auto& t = f.tribe();
    m.alive_majors.push_back({1,f.t1,f.c1,true,2});
    f.world.cities.push_back({{1,19},12});
    auto* city = &f.world.cities.front();
    GameCore::Unit::Instance u{63,0,0x10001}, dying{63,0,0x20001}, other{63,0,8};
    NpcUnit scout{.controller=41, .record=&u}, second{.controller=41, .record=&dying},
        unrelated{.controller=12, .record=&other};
    GameCore::AI::Control::Manager control;
    control.units = f.player.units = {&second, &unrelated, &scout};
    m.control = &control;
    dying.operations.delayed_death = true;
    std::vector<unsigned> ids{5};
    control.GetMyUnits(41, ids);
    check(ids == std::vector<unsigned>{u.id}, "full unit IDs exclude delayed death");
    std::string trace;
    m.types[0].scouting_request = "type";
    m.spotted_signal = [&](int name, const auto& target) {
        check(u.barbarian_target == 1 && &target == city && !name, "live target before signal");
        trace += 'S';
    };
    m.spotted_report = [&](unsigned hash, WorkerCityID key, const auto& unit) {
        check(hash == 0xb19dd18b && key == city->key && &unit == &u, "report IDs");
        trace += 'R';
    };
    t.OnCitySpotted(m, scout, nullptr);
    city->key.owner = 2;
    t.OnCitySpotted(m, scout, city);
    check(trace.empty(), "missing and minor city");
    city->key.owner = 1;
    t.OnCitySpotted(m, scout, city);
    check(trace == "SR" && t.scouting_tree == none, "unaccepted order still reports");
    m.names[0].scouting_request = "name";
    m.alive_majors[0].human = false;
    t.scouting_tree = 41;
    t.OnCitySpotted(m, scout, city);
    check(trace == "SR", "active scout gate");
    dying.barbarian_target = other.barbarian_target = 1;
    m.notice_city = [&](unsigned id) { return id == 99 ? nullptr : city; };
    m.handicap = [](int owner) { check(owner == 1, "notice target"); return 5; };
    t.bribes = {0, 1};
    t.boldness = 3;
    m.names[0].raid_boldness = 3;
    m.types[0].raid_boldness = 20;
    t.OnBehaviorTreeNotice(m, 99);
    check(t.scouted.empty() && u.barbarian_target == 1, "unresolved notice");
    m.OnBehaviorTreeNotice(41,0);
    check(t.scouted.size() == 1 && t.scouted.front().id == 19 && t.scouted.front().owner == 1 &&
          u.barbarian_target == -1 && other.barbarian_target == 1 && dying.barbarian_target == 1,
          "bribe defers order and clears only live scouts");
    t.bribes[1] = 0;
    TribeOperation op;
    op.tree = 41;
    trace.clear();
    m.start = [&](unsigned, PlotCoord at, bool flag) {
        check(at == f.map.GetPlotXY(city->center) && flag, "resolved city");
        trace += 'O';
        return &op;
    };
    m.assign = [&](unsigned id, const auto& tribe, const auto& target) {
        check(id == 41 && &tribe == &t && target.handicap == 5, "notice uses actual handicap");
        return 54u;
    };
    t.OnBehaviorTreeNotice(m,41);
    check(t.raiding_tree == 54 && t.scouted.size() == 1 && trace == "O", "threshold equality starts raid");
    t.OnBehaviorTreeNotice(m,41);
    t.OnBehaviorTreeNotice(m,54);
    t.OnBehaviorTreeNotice(m,55);
    check(t.scouted.size() == 2 && t.raided.size() == 1 && trace == "O",
          "occupied slot defers, unrelated notice ignored");
    t.boldness = -2;
    t.OnBehaviorTreeNotice(m,55);
    check(t.scouted.size() == 3, "unmatched notice below minus one stores scouted city");

    check(!m.StartOperationWithCityTarget(-1,"order",1,19) &&
          !m.StartOperationWithCityTarget(0,"order",1,22) && !f.rng.calls,
          "invalid or unbound city order does not draw gameplay RNG");
}

void initialization_and_transfer() {
    Fixture f;
    GameCore::Barbarian::Manager m;
    GameCore::FreeCities::Manager free;
    GameCore::Configuration::Player::Instance slot;
    std::vector<int> steps;
    auto signals = [&] { steps.push_back(1); };
    auto reveal = [&](int id) { steps.push_back(id); };
    constexpr std::array improvements{2,0};
    m.InitializePlayer(f.player, slot, 0, improvements, 3, signals);
    free.InitializePlayer(f.player, slot, reveal, signals);
    check(steps.empty() && !m.player && !free.player, "initialization level gates");
    m.alive_majors.push_back({1,f.t1,f.c1});
    m.alive_majors.push_back({2,f.t2,f.c2});
    slot.level = Initialization::barbarian;
    m.total_camps_placed = 1;
    m.InitializePlayer(f.player, slot, 0, improvements, 3, signals);
    check(m.player == &f.player && m.desired_camps == 6 && m.improvement == 0 &&
          m.allowed_raid_turn == std::vector<int>(64) && !m.total_camps_placed,
          "last camp definition and initial major count");
    m.InitializePlayer(f.player, slot, GameCore::Utilities::MakeHash("NO_BARBARIAN_TRIBES"),
        improvements, 3, signals);
    check(!m.desired_camps, "disabled agenda");
    GameCore::Barbarian::ClansManager clans{};
    m.clans = &clans;
    m.plots.resize(f.map.GetPlotCount());
    m.plots[0].region = 5;
    m.plots[0].area_size = 11;
    clans.game_started = [&] { check(m.regions.size() == 1, "regions before clan start"); steps.push_back(2); };
    m.OnGameStarted(std::array{5});

    slot.level = Initialization::free_cities;
    f.player.id = 62;
    free.InitializePlayer(f.player, slot, reveal, signals);
    check(steps == std::vector<int>{1,1,2,62,1} && free.player == &f.player, "reveal then signals");
    f.units[1].religious_strength = 1;
    f.units[2].formation_class = 2;
    f.units[3].formation_class = 2;
    f.units[3].build_charges = 1;
    f.units[4].enabled_by_religion = true;
    f.units[5].major_only = true;
    f.units[6].has_trait = true;
    f.units[6].replaces = {-1,0,6};
    FreeCityTransfer transfer{1,center,100,{0,50,60}};
    std::vector<int> queries;
    transfer.can_train = [&](int i) { queries.push_back(i); return i != 0; };
    transfer.can_construct = [](int i) { return i == 1; };
    GameCore::FreeCities::Instance test;
    test.Initialize(f.player,transfer,8);
    check(test.parent == &f.player && test.urban_defenses == 100 && queries == std::vector<int>{0,3,6} &&
          test.buildable_units == std::vector<bool>{1,0,0,1,0,0,0} &&
          test.buildable_walls == std::vector<bool>{0,1,0} &&
          f.attempts == std::vector<int>{0,0}, "trait replacement, filters, initial defenders");
    free.OnCityTransferred(transfer,2);
    check(free.cities.empty(), "third party transfer");
    free.OnCityTransferred(transfer,62);
    auto& owned = free.cities.front();
    owned.retaliation_tree = 33;
    owned.SetAlive(f.player,true);
    check(owned.alive && owned.index == 0 && f.player.units.size() == 4, "appended free city");
    f.player.destroy = [&](auto& unit, bool immediate, int killer) {
        check(!owned.alive && immediate && killer == -1, "dead before removing associated units");
        std::erase(f.player.units,&unit);
    };
    f.player.destroy_tree = [&](unsigned id, unsigned reason) {
        check(f.player.units.size() == 2 && id == 33 && reason == none, "tree after units");
    };
    transfer.owner = 62;
    free.OnCityTransferred(transfer,1);
    check(!owned.alive && owned.retaliation_tree == none && f.player.units[0]->tribe == 8,
          "departure retains dead slot");
    test.SetAlive(f.player,false);
    check(!test.alive && f.player.units.empty(), "two-phase removal");
}

void controller_lifetime() {
    using namespace GameCore::AI::Control;
    Callbacks callbacks;
    GameCore::AI::Control::Manager ai;
    ai.player = 63;
    const auto& fields = ai.m_syncArchive.variables;
    check(ai.IsDoneTurn() && !ai.IsInitialized() && ai.removing == none && !ai.CreateController(&callbacks) &&
          fields.size() == 6 && fields.front().value == &ai.has_out_of_turn_processing &&
          fields.back().value == &ai.removing && !ai.controllers.Capacity(), "uninitialized manager rejects allocation");
    ai.initialized = true;
    auto* first = ai.CreateController(&callbacks);
    auto* invalid = ai.CreateController(&callbacks);
    auto* doomed = ai.CreateController(&callbacks);
    auto* fourth = ai.CreateController(&callbacks);
    auto* last = ai.CreateController(&callbacks);
    const auto firstId = first->GetID(), invalidId = invalid->GetID(), doomedId = doomed->GetID();
    const auto fourthId = fourth->GetID(), lastId = last->GetID();
    invalid->callbacks = nullptr;
    NpcUnit a{firstId}, b{invalidId}, c{doomedId}, d{fourthId}, e{lastId}, f{fourthId};
    ai.units = {&a,&b,&c,&d,&e,&f};
    check(ai.GetPlayer() == 63 && firstId == 0x10000 && invalidId == 0x20001 && doomedId == 0x30002 &&
          !doomed->ShouldDestroy() && doomed->IsValid() && !invalid->IsValid(), "controller identity and callbacks");
    doomed->MarkForDestroy();
    check(doomed->ShouldDestroy() && std::as_const(ai).Find(doomedId) == doomed, "deferred removal");
    ai.has_out_of_turn_processing = true;
    std::vector<GameCore::AI::Control::Manager::Step> events;
    ai.run = [&](auto step) { events.push_back(step); };
    ai.begin_signal = [&](int p) {
        check(p == -1 && !ai.HasOutOfTurnProcessing() && ai.Find(invalidId) == invalid, "begin signal order");
        return true;
    };
    ai.BeginTurn();
    check(ai.HasOutOfTurnProcessing() && ai.controllers.size() == 3 && !ai.Find(invalidId) &&
          !ai.Find(doomedId) && a.controller == firstId && b.controller == none && c.controller == none &&
          ai.removing == none && events == std::vector{GameCore::AI::Control::Manager::Step::process_ai,
          GameCore::AI::Control::Manager::Step::end_processing}, "invalid and marked controllers removed together");
    ai.FreeUnits(fourthId);
    check(ai.Find(fourthId) == fourth && d.controller == none && f.controller == none, "detach all units");
    ai.removing = lastId;
    ai.DestroyController(lastId);
    check(ai.Find(lastId) == last && e.controller == lastId, "guard during controller removal");
    ai.removing = none;
    ai.DestroyController(last);
    ai.DestroyController(firstId);
    check(!ai.Find(lastId) && e.controller == none && !ai.Find(firstId) && a.controller == none,
          "destroy by pointer and by ID");
    check(!ai.CreateController(nullptr) && ai.controllers.size() == 1, "failed initialization returns the slot");
    auto* replacement = ai.CreateController(&callbacks);
    check(replacement->GetID() == 0x70000 && ai.controllers.Find(firstId) == replacement &&
          !ai.Find(firstId) && !std::as_const(ai).Find(firstId) && !ai.Find(none),
          "failed creation consumes a generation and both lookups reject the stale ID");
    a.controller = firstId;
    b.controller = replacement->GetID();
    ai.DestroyController(firstId);
    check(a.controller == none && b.controller == 0x70000 && !ai.Find(b.controller),
          "destroy frees by full ID but removes by slot");
    for (unsigned i = 8; i <= 10; ++i) {
        auto* reused = ai.CreateController(&callbacks);
        check(reused->GetID() == (i << 16) && !reused->ShouldDestroy() && int(reused->GetRecruitPriority()) == 1,
              "reused slot constructs fresh controller state");
        reused->SetRunPriority(ControlPriority{0});
        reused->MarkForDestroy();
        ai.DestroyController(reused);
    }
    for (auto id : {0xb0000, 0xc0004, 0xd0002, 0xe0001, 0xf0005, 0x100006, 0x110007, 0x120008})
        check(ai.CreateController(&callbacks)->GetID() == unsigned(id), "LIFO reuse before block growth");
    unsigned slot = 0;
    for (const auto& item : ai.controllers)
        check((item.GetID() & 0xffff) == slot++, "iteration follows slot order after reuse");
    check(ai.Find(fourthId) == fourth && slot == 9, "growth preserves controller addresses");
    d.controller = fourthId;
    ai.Uninitialize();
    check(!ai.IsInitialized() && ai.controllers.empty() && d.controller == fourthId &&
          ai.controllers.Generation() == 0x120000 && ai.controllers.FirstFree() == 8 &&
          ai.m_syncArchive.GetID() == none, "teardown drains ascending slots without detaching units or resetting IDs");
}

void control_turn() {
    using enum GameCore::AI::Control::Manager::Step;
    GameCore::AI::Control::Manager ai;
    GameCore::Random rng;
    std::vector<GameCore::AI::Control::Manager::Step> events;
    ai.run = [&](auto event) { events.push_back(event); };
    int off = 0;
    ai.off_turn_signal = [&] { return ++off == 1; };
    ai.DoTurn(false, rng);
    ai.suppress_off_turn = true;
    ai.DoTurn(false, rng);
    check(ai.HasOutOfTurnProcessing() && off == 1 && events == std::vector{wait},
          "inactive processing gate");
    ai.suppress_off_turn = false;
    ai.DoTurn(false, rng);
    check(!ai.HasOutOfTurnProcessing() && off == 2 && events.size() == 2,
          "last inactive poll waits");
    std::vector<int> calls, finished;
    ai.priority = 4;
    ai.update = {[&](int p) { calls.push_back(p); return calls.size() != 1; },
                 [&](int p) { calls.push_back(10+p); return true; }};
    ai.finish = {[&](int p) { finished.push_back(p); }};
    events.clear();
    ai.DoTurn(true, rng);
    check(ai.IsDoneTurn() && calls == std::vector{4,14,4,14,3,13,2,12,1,11,0,10} &&
          finished == std::vector{4,3,2,1,0} && events == std::vector(6, wait),
          "poll all listeners before retry and wait per pass");
    ai.priority = -2;
    check(!ai.IsDoneTurn(), "only -1 denotes done");
    GameCore::AI::Control::Callbacks callbacks;
    ai.initialized = true;
    auto* retiring = ai.CreateController(&callbacks);
    const auto retiringId = retiring->GetID();
    retiring->MarkForDestroy();
    ai.priority = 1;
    events.clear();
    finished.clear();
    ai.DoTurnDeactivate(true);
    check(finished == std::vector{1,0,-1} && !ai.Find(retiringId) && events == std::vector{end_processing},
          "final deactivation drains without waiting");
    auto* retained = ai.CreateController(&callbacks);
    const auto retainedId = retained->GetID();
    retained->MarkForDestroy();
    ai.running_as_human = true;
    ai.priority = 2;
    events.clear();
    finished.clear();
    ai.listeners = {GameCore::AI::Control::Manager::Listener{[&](int p, bool first, GameCore::Random& stream) {
        check(!first && &stream == &rng && p == ai.priority, "control change flag");
    }}};
    ai.DoTurn(true, rng);
    check(!ai.running_as_human && ai.Find(retainedId) == retained && finished == std::vector{-1,4,3,2,1,0} &&
          events.front() == start_timer && std::ranges::count(events, process_ai) == 1,
          "human to AI reactivation skips drain and removal");
    ai.priority = 0;
    ai.human = true;
    events.clear();
    ai.DoTurn(true, rng);
    check(events == std::vector{wait,end_processing}, "human finishing active work");
}

void control() {
    Fixture f;
    GameCore::AI::Control::Manager control;
    control.player = f.player.id;
    control.has_out_of_turn_processing = true;
    NpcUnit stale{0x10001}, live{1}, idle{};
    GameCore::AI::Control::Callbacks callbacks;
    control.controllers.AddAt(1)->Initialize(1, &callbacks);
    control.units = {&stale, &live, &idle};
    check(control.Find(1) && !control.Find(0x10001), "full recycled IDs");
    auto& tribe = f.tribe();
    f.m.boldness_per_turn = 5;
    GameCore::FreeCities::Manager cities{&f.player};
    cities.cities.emplace_back().alive = true;
    cities.city_at = [](PlotCoord) { return nullptr; };
    std::vector<int> calls;
    using enum GameCore::AI::Control::Manager::Step;
    std::vector<GameCore::AI::Control::Manager::Step> steps;
    control.run = [&](auto step) {
        if (step == unlock) check(!control.has_out_of_turn_processing && stale.controller != none,
                                  "clear flag before unlock and before validating controllers");
        steps.push_back(step);
    };
    int signals = 0;
    control.off_turn_signal = [&] { return ++signals < 2; };
    control.listeners = {
        GameCore::AI::Control::Manager::Listener{[&](int p, bool first, GameCore::Random& stream) {
            check(p == control.priority && first && &stream == &f.rng, "listener arguments");
            check(stale.controller == none && live.controller == 1 && idle.controller == none,
                  "controller cleanup");
            if (p == 4) check(!tribe.boldness, "before concrete manager");
            calls.push_back(p);
        }},
        &f.m, &cities,
        GameCore::AI::Control::Manager::Listener{[&](int p, bool, GameCore::Random&) {
            check(tribe.boldness == 5 && cities.cities[0].turns_since_unit == 1, "single dispatch");
            calls.push_back(p + 10);
        }}
    };
    control.DoTurnActivate(true, f.rng);
    check(calls == std::vector<int>{4,14,3,13,2,12,1,11,0,10} && control.priority == 4,
        "activation order and reset");
    check(steps == std::vector{start_timer, lock, process_ai, wait, wait, wait, unlock, report},
        "preparation and report");
    stale.controller = 0x10001;
    control.human = true;
    steps.clear();
    signals = 0;
    control.off_turn_signal = [&] { ++signals; return true; };
    control.listeners = {&f.m, &cities};
    control.DoTurnActivate(false, f.rng);
    check(control.running_as_human && signals == 26 && std::ranges::count(steps, wait) == 27 &&
          std::ranges::count(steps, process_ai) == 0 && tribe.boldness == 5, "retry cap and human path");
}

void acquisition() {
    Fixture f;
    auto& m = f.m;
    m.alive_majors = std::vector<NpcMajor>{{0,f.t1,f.c1}, {1,f.t2,f.c2}, {2,f.t2,f.c2}};
    f.knowledge.tech_percent = 50;
    f.knowledge.free_techs = {false, false, true, true};
    f.knowledge.free_civics = f.knowledge.free_techs;
    f.t1.acquired[0] = true;
    f.t2.acquired[1] = true;
    f.c1.acquired[0] = true;
    std::vector<int> techs;
    f.knowledge.effects.dispatch = [&](auto step, int id) {
        if (step == Research::ResearchStep::player_acquired) {
            techs.push_back(id);
            f.c2.acquired[1] = true;
        }
    };
    m.AcquireTechsAndCivics();
    check(techs == std::vector<int>{1,2} && f.owned.acquired == std::vector<bool>{0,1,1,0} &&
          f.culture.acquired == std::vector<bool>{0,1,1,1}, "half rounds up, definition order, raw civic");
    m.AcquireTechsAndCivics();
    check(!f.owned.repeated && !f.culture.repeated && techs.size() == 2, "skip known repeatables");
    m.alive_majors.clear();
    m.AcquireTechsAndCivics();
    check(!f.owned.acquired[0] && !f.culture.acquired[0], "threshold at least one");
    m.alive_majors.push_back({0,f.t1,f.c1});
    m.control_priority = 2;
    m.DoTurnActivate(4, true, f.rng);
    m.DoTurnActivate(2, false, f.rng);
    m.player = nullptr;
    m.DoTurnActivate(2, true, f.rng);
    check(!f.owned.acquired[0] && !f.culture.acquired[0], "manager gates");
    m.player = &f.player;
    m.DoTurnActivate(2, true, f.rng);
    check(f.owned.acquired[0] && f.culture.acquired[0] && !f.rng.calls, "configured priority");
}

void free_units() {
    Fixture f;
    GameCore::FreeCities::Manager m;
    auto& city = m.cities.emplace_back();
    city.alive = true;
    city.location = center;
    city.index = 4;
    city.retaliation_tree = 12;
    city.buildable_units = {true,true,true,true,true,true,false};
    m.DoTurnActivate(4, true, f.rng);
    m.player = &f.player;
    m.DoTurnActivate(3, true, f.rng);
    m.DoTurnActivate(4, false, f.rng);
    check(!city.turns_since_unit && city.retaliation_tree == 12, "free city gates");
    GameCore::City::BuildQueue queue;
    GameCore::City::Buildings buildings;
    FreeCitySite site{queue, buildings, {-1, 0, 1}};
    m.city_at = [&](PlotCoord p) {
        check(p == center, "city lookup");
        return &site;
    };
    f.world.plots[1].improvement = 0;
    f.world.plots[1].pillaged = true;
    for (int i = 0; i < 4; ++i) m.DoTurnActivate(4, true, f.rng);
    check(city.turns_since_unit == 4 && city.retaliation_tree == none && !f.rng.calls, "four quiet ticks");
    m.DoTurnActivate(4, true, f.rng);
    check(f.attempts == std::vector<int>{3} && f.created[0].tribe == 4 &&
          !city.turns_since_unit && !f.rng.calls, "builder needs no draw");
    f.rng.Initialize(2);
    city.turns_since_unit = 4;
    city.OnTurnActivate(m, f.rng);
    check(f.attempts.back() == 1 && f.rng.seed == 2207042835u && f.rng.calls == 1,
          "builder already present, ranged draw");
    f.created[0].controller = 11;
    f.world.plots[1].pillaged = false;
    city.turns_since_unit = 5;
    city.buildable_units.clear();
    city.OnTurnActivate(m, f.rng);
    check(f.rng.calls == 2 && f.attempts.size() == 2 && !city.turns_since_unit,
          "no repairs remain, failed spawn resets timer");
    for (int i = 0; i < 5; ++i) {
        f.created.push_back({none,4});
        f.player.units.push_back(&f.created.back());
    }
    city.turns_since_unit = 4;
    city.OnTurnActivate(m, f.rng);
    check(f.rng.calls == 2 && city.turns_since_unit == 5, "standing force cap keeps overdue timer");
    city.alive = false;
    city.OnTurnActivate(m, f.rng);
    check(city.turns_since_unit == 5, "dead city");
    city.buildable_units = {true,true,true,true,true,true,false};
    f.world.plots[f.map.GetPlotIndex(center)].terrain = 1;
    auto original = f.player.create;
    int attempts = 0;
    f.player.create = [&](int type, PlotCoord p) {
        check(p != center, "water excluded");
        return original(type, attempts++ ? p : PlotCoord{-9999,-9999});
    };
    auto result = city.CreateUnits(f.player, "CLASS_MELEE", center, 1, 1);
    check(attempts == 2 && result.size() == 1 && f.attempts.back() == 0 && result[0]->tribe == 4,
          "invalid location destroyed, next plot, first equal combat");
    check(city.CreateUnits(f.player, "scout", center, 0, 1).empty(), "free city ignores naval domain");
}

void repairs() {
    Fixture f;
    GameCore::City::BuildQueue queue;
    GameCore::City::Buildings buildings;
    buildings.entries.resize(4);
    buildings.entries[2].pillaged = true;
    FreeCitySite site{queue, buildings};
    GameCore::FreeCities::Manager m{&f.player};
    m.city_at = [&](PlotCoord) { return &site; };
    GameCore::FreeCities::Instance city;
    city.alive = true;
    city.buildable_walls = {true, true, false, true};
    site.all_pillaged = {std::nullopt, PlotCoord{3,4}, PlotCoord{4,4}};
    site.can_build = [](ProductionItem) { return true; };
    std::vector<int> considered;
    site.can_request = [&](ProductionItem item, PlotCoord location) {
        check((item.kind == ProductionKind::district) == location.IsValid(), "request location");
        considered.push_back(item.index);
        return item.index != 1;
    };
    site.request = [&](ProductionItem item, PlotCoord) { queue.entries.push_back({item}); };
    city.OnTurnActivate(m, f.rng);
    city.OnTurnActivate(m, f.rng);
    check(considered == std::vector<int>{1,2} && queue.GetSize() == 1 &&
          queue.Front()->item == ProductionItem{ProductionKind::district,2},
          "first accepted district, busy queue stays unchanged");
    queue.entries.clear();
    site.all_pillaged.clear();
    city.OnTurnActivate(m, f.rng);
    check(queue.Front()->item == ProductionItem{ProductionKind::building,2}, "repair before walls");
    queue.entries.clear();
    site.can_request = [](ProductionItem item, PlotCoord) { return item.index != 2; };
    city.OnTurnActivate(m, f.rng);
    check(queue.Front()->item == ProductionItem{ProductionKind::building,3}, "last buildable wall");
}

void units() {
    Fixture f;
    auto& m = f.m;
    auto& t = f.tribe();
    check(!m.CanTribeTrainUnitNow(-1,0) && !m.CanTribeTrainUnitNow(1,0) &&
          !m.CanTribeTrainUnitNow(0,-1) && !m.CanTribeTrainUnitNow(0,6), "prerequisite gates");
    f.owned.acquired[0] = true;
    check(!m.CanTribeTrainUnitNow(0,6), "missing civic");
    f.culture.acquired[0] = true;
    check(t.FindBestAvailableUnit(m,"CLASS_MELEE") == 6, "best combat");
    f.units[6].major_only = true;
    check(t.FindBestAvailableUnit(m,"CLASS_MELEE") == 0, "major-only and tie");
    f.units[6].major_only = false;
    f.units[6].can_ever_train = false;
    check(!m.CanTribeTrainUnitNow(0,6), "ever train");
    auto valid = f.player.valid;
    int attempts = 0, signals = 0;
    f.player.valid = [&](auto& unit, auto p, auto flags, auto& out, auto mode) {
        return valid(unit, p, flags, out, mode) && attempts++ > 0;
    };
    f.player.unit_initialized = [&](auto& unit) {
        check(unit.tribe == 0 && unit.location.IsValid() && unit.ai_type == -1, "signal before role");
        ++signals;
    };
    auto created = t.CreateUnits(m, "six", center, 1, 1, true);
    check(created.size() == 1 && f.attempts == std::vector{6,6} && signals == 1 &&
          created[0]->location != center && f.player.units.size() == 1, "exact type and retry");
    check(t.CreateUnits(m, "missing", center, 0, 1, true).empty() &&
          t.CreateUnits(m, "scout", center, 0, 1).empty(), "missing type, water domain on land");
    check(t.CreateDefender(m, center) && f.created.back().ai_type == 4, "defender");
    check(!t.CreateDefender(m, center), "occupied center");
    check(t.CreateScouts(m, center, 2, 2) && t.scouts == 2 && f.created.back().ai_type == 2, "scouts");
    m.types[0].bonus = {{"six",2}};
    check(t.CreateBonusUnits(m, center, 2) && signals == 6 && f.attempts.back() == 6, "bonus exact");
    check(t.CreateMeleeUnit(m,center,3) && t.CreateRangedUnit(m,center,3) && t.military == 2,
          "standard military count");
    check(t.CreateSiegeUnit(m,center,3) && t.CreateSupportUnit(m,center,3) && t.military == 2,
          "specialists excluded");
    m.types[0].support.clear();
    check(!t.CreateSupportUnit(m,center,3), "missing support tag");
    t.SetWarriorSpawnRate(m, 0);
    check(t.interval == 15, "default interval");
    m.economic = Economic{150};
    m.names[0].interval = 5;
    t.SetWarriorSpawnRate(m, 4);
    check(t.interval == 6, "explicit scaled interval");
    GameCore::Barbarian::Instance::ClanPlayerStats empty;
    check(empty.hired.empty() && empty.counts == std::array{0,0,0,0,0} &&
          empty.last_turns == std::array{-1,-1,-1,-1,-1}, "new clan player stats");
    t.rampage_target = 2;
    t.turns_in_enemy_territory = 4;
    t.incite_targets.emplace_back(4, 3);
    m.create_initial_units = false;
    t.Initialize(m, 0, 0, center);
    check(t.alive && t.interval == 7 && !t.scouts && !t.military && t.bribes.size() == 64 &&
          t.stats.size() == 64 && t.incite_targets.empty() && t.rampage_target == -1 &&
          !t.turns_in_enemy_territory && t.local_food == 14, "initialization and name override");
}

void tribe_turn() {
    Fixture f;
    auto& t = f.tribe();
    auto& m = f.m;
    f.world.plots[f.map.GetPlotIndex(center)].owner = 1;
    t.RecalculateLocalFoodYield(f.world);
    check(t.local_food == 12, "unowned food only");
    f.defs.terrain_changes.clear();
    t.RecalculateLocalFoodYield(f.world);
    check(t.local_food == 1, "minimum food");
    t.scouting_tree = 42;
    t.raiding_tree = 41;
    t.turns_since_scout_death = 4;
    t.turns_since_spawn = 14;
    t.needed = {"no_tag", "CLASS_MELEE"};
    t.melee = 1;
    m.boldness_per_turn = 3;
    t.OnTurnActivate(m, f.rng);
    check(t.turns_since_scout_death == 4 && !t.turns_since_spawn && t.needed.size() == 1 &&
          f.attempts.empty() && t.scouting_tree == none && t.raiding_tree == 41 && t.boldness == 3,
          "tag consumed on failure, spawn blocks scout tick, tree cleanup");
    t.OnTurnActivate(m, f.rng);
    check(t.scouts == 1 && t.turns_since_scout_death == 0, "scout after five eligible turns");
    t.interval = 1;
    t.OnTurnActivate(m, f.rng);
    check(!t.military && t.melee && t.needed.empty(), "tag bypasses military accounting");
    m.types[0].melee = "none";
    t.ranged = t.siege = 1;
    t.OnTurnActivate(m, f.rng);
    check(t.melee && !t.ranged && t.siege && t.military == 1 && !f.rng.calls, "failed role falls through");
    t.OnTurnActivate(m, f.rng);
    check(!t.siege && t.military == 1 && !f.rng.calls, "siege before random");
    f.rng.Initialize(1);
    t.OnTurnActivate(m, f.rng);
    check(t.military == 1 && f.rng.seed == 1103527590u, "draw equal to percent goes melee");
    t.percent_ranged = 59;
    t.OnTurnActivate(m, f.rng);
    check(t.military == 2 && f.rng.seed == 2524885223u, "strict ranged threshold");
    t.max_military = 2;
    t.OnTurnActivate(m, f.rng);
    check(f.rng.calls == 2, "cap avoids RNG");
    t.alive = false;
    t.OnTurnActivate(m, f.rng);
    t.alive = true;
    t.camp = {-9999,-9999};
    t.OnTurnActivate(m, f.rng);
    check(t.boldness == 24 && f.rng.calls == 2, "dead and invalid camp gates");
}

void clan_technology() {
    Fixture f;
    auto& tribe = f.tribe();
    GameCore::Barbarian::ClansManager clans{25,10,5};
    clans.manager = &f.m;
    f.m.clans = &clans;
    auto choose = [&] { return clans.GetBestTechStealForTribe(&tribe, f.rng); };
    f.rng.Initialize(1);
    check(choose() == -1 && !f.rng.calls, "no alive majors, no choice");
    f.m.alive_majors.push_back({0, f.t1, f.c1});
    f.m.alive_majors.push_back({1, f.t2, f.c2});
    f.techs.iteration = {GameCore::TechTypes{99}, GameCore::TechTypes{2}, GameCore::TechTypes{1}, GameCore::TechTypes{0}};
    f.t1.acquired[2] = true;
    f.t1.boost_triggered[1] = true;
    f.owned.acquired[1] = true;
    check(choose() == -1 && !f.rng.calls, "missing, repeatable, owned and unknown techs excluded");
    f.owned.acquired[1] = false;
    tribe.SetHasClanTech(1, true);
    check(choose() == 1 && f.rng.calls == 1 && f.rng.seed == 1103527590u,
          "one boosted candidate, tribe knowledge does not exclude it");
    f.t1.acquired[1] = true;
    f.t1.acquired[0] = true;
    f.t2.boost_triggered[0] = true;
    f.techs.definitions[1].critical = true;
    // In iteration order the weights are 2 (one owner with a boost, critical)
    // and 2 (one owner, one boost). The seeds bracket the midpoint.
    f.rng.Initialize(13);
    check(clans.GetBestTechStealForTribe(nullptr, f.rng) == 1 && f.rng.calls == 1,
          "critical doubles weight, null tribe unused");
    f.rng.Initialize(2);
    check(choose() == 0 && f.rng.calls == 1, "owner and boost count once per major");
    f.techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
    f.rng.Initialize(2);
    check(choose() == 1, "game technology iteration controls the pool order");
}

void clans() {
    Fixture f;
    auto& t = f.tribe();
    auto& m = f.m;
    GameCore::Barbarian::ClansManager clans{25,10,5};
    m.clans = &clans;
    m.current_turn = 45;
    t.conversion = -1;
    check(!t.IsConversionEnabled(), "negative conversion disables");
    t.conversion = 21;
    check(t.IsConversionEnabled(), "positive conversion");
    t.SetHasClanTech(0,true);
    t.SetHasClanTech(0,true);
    check(t.HasClanTech(0) && t.clan_techs.size() == 1, "unique stolen tech");
    f.culture.acquired[0] = true;
    check(m.CanTribeTrainUnitNow(0,6), "clan tech qualifies");
    t.SetHasClanTech(0,false);
    int queries = 0;
    clans.can_train = [&](auto&, int unit) { ++queries; return unit == 6; };
    check(!t.HasClanTech(0) && t.FindBestAvailableUnit(m,"CLASS_MELEE") == 6 && queries == 3,
          "clans queried even for ordinarily available units");
    std::vector<int> events;
    clans.manager = &m;
    f.t1.boost_triggered[0] = true;
    m.alive_majors.push_back({0, f.t1, f.c1});
    t.StealTech(m,1);
    t.StealTech(m,1);
    check(t.steal_cooldown == 45 && t.clan_techs == std::vector<int>{1}, "duplicate theft ignored");
    t.bribes = {2,1,0,-1};
    t.steal_cooldown = 2;
    clans.expired = [&](auto&, int id) { events.push_back(10+id); };
    clans.activate = [&](bool first) { check(first, "clans activation argument"); events.push_back(20); };
    f.rng.Initialize(1);
    m.DoTurnActivate(4,true,f.rng);
    check(t.conversion == 21 && t.steal_cooldown == 1 && f.rng.calls == 1, "conversion equality and cooldown");
    m.DoTurnActivate(4,true,f.rng);
    check(t.conversion == 24 && t.steal_cooldown == 11 && f.rng.seed == 3295386429u && f.rng.calls == 4 &&
          t.HasClanTech(0) && !f.owned.acquired[0] && events == std::vector<int>{11,20,10,20},
          "logarithmic increment, theft jitter, signal order");
    t.steal_cooldown = 1;
    t.conversion = -1;
    f.rng.Initialize(1);
    t.OnTurnActivate(m, f.rng);
    check(t.clan_techs == std::vector<int>{1, 0} && t.steal_cooldown == 10 &&
          f.rng.calls == 2 && f.rng.seed == 2524885223u, "duplicate theft still rolls cooldown jitter");
}

void assault_decisions(Test::ConstructionFixture& world, GameCore::Game::DiplomaticRelations& relations) {
    namespace bt = GameCore::AI::BehaviorTree;
    using enum bt::ACTION_STATE;
    auto& game = world.game;
    auto& owner = game.players[2];
    auto& military = owner.GetMilitaryAI();
    auto& trees = owner.GetBehaviorTreeManager();
    auto def = military.allowedOperations()[3];
    check(def.OpName == "Wartime Attack Enemy City" && def.BehaviorTreeName == "Early City Assault",
          "stock wartime assault row");
    def.BehaviorTreeName = "Assault Decisions";
    auto* operation = military.StartMilitaryOperation(def, GameCore::PlayerTypes{1}, {6, 6}, {5, 6});
    check(operation && operation->IsActive(), "start the two assault decisions under a live controller");
    auto* tree = trees.FindById(operation->GetTreeManagerId());
    check(tree && tree->CanRecruit() && tree->nodeCount() == 3, "assault can recruit before the lock");
    for (int i : {1, 2}) {
        auto& node = tree->editDefinitions()[i];
        node.Data.SyncNodeData(node.NodeType, trees.EditBlackboard());
    }
    auto& lock = tree->editDefinitions()[1].Data.get<bt::LockUnitsData>();
    auto& war = tree->editDefinitions()[2].Data.get<bt::IsAtWarData>();
    auto decide = [&](unsigned slot) {
        return tree->UpdateNode(slot, owner, tree->editDefinitions()[slot], tree->editDecisions()[slot]);
    };
    int ready = 0;
    auto signal = game.GetSignals().ai_begin_military_operation.SubscribeHandle(
        [&](const auto& actor, int enemy, const char* name) {
            check(&actor == &owner && enemy == 1 && def.OpName == name && !tree->CanRecruit(),
                  "lock precedes the readiness notification with operation name and opponent");
            ++ready;
        });
    check(tree->Update(def.Priority) && tree->GetActionState() == BT_SUCCESS && ready == 1 &&
          !tree->CanRecruit() && war.CurrentWars == 1, "stock readiness fields permit the current war");
    const auto target = relations.index(2, 1);
    const auto barbarian = relations.index(2, 0);
    const int prior = std::exchange(relations.war_types[barbarian], 0);
    const int previous = std::exchange(relations.war_types[target], -1);
    check(decide(2) == BT_FAILURE && !war.CurrentWars, "war against barbarians does not satisfy the target gate");
    *war.IncludeBarbarians.Get() = true;
    check(decide(2) == BT_FAILURE && !war.CurrentWars, "no wars count until the selected opponent is at war");
    relations.war_types[target] = previous;
    *war.MinimumNeeded.Get() = 2;
    check(decide(2) == BT_SUCCESS && war.CurrentWars == 2, "later opponents count once the target matched");
    std::swap(game.lists.alive[0], game.lists.alive[1]);
    check(decide(2) == BT_FAILURE && war.CurrentWars == 1, "earlier opponents do not count retroactively");
    std::swap(game.lists.alive[0], game.lists.alive[1]);
    relations.war_types[barbarian] = prior;

    auto* flags = trees.EditBlackboard().GetList<bool>(bt::DataTypes::BOOL_DATA);
    const int boolean = int(bt::DataTypes::BOOL_DATA);
    war.SkipMinors.Initialize(flags, boolean, flags->emplace(false));
    check(decide(2) == BT_SUCCESS && !war.CurrentWars,
          "XP2 checks the fourth binding then rereads the third value for nonmajor opponents");
    flags->at(lock.Lock.Index()) = false;
    flags->at(lock.SendReadySignal.Index()) = false;
    check(decide(1) == BT_SUCCESS && tree->CanRecruit() && ready == 1, "explicit unlock without a readiness signal");
    const auto id = std::exchange(tree->editOperationId(), UINT32_MAX);
    flags->at(lock.Lock.Index()) = true;
    flags->at(lock.SendReadySignal.Index()) = true;
    check(decide(1) == BT_ERROR && !tree->CanRecruit() && ready == 1 && decide(2) == BT_ERROR,
          "missing operation still locks recruitment but cannot signal or test the selected opponent");
    tree->editOperationId() = id;
    trees.DoTurnEnd(def.Priority);
    check(!military.GetAllOperations().size(), "completed temporary decisions retire their operation");
}

void diplomatic_operations(Test::ConstructionFixture& world, Contact::Manager& contacts,
                           const GameCore::AI::Operation::OperationDef& camp) {
    using GameCore::PlayerTypes;
    using Priority = GameCore::AI::Control::ControlPriority;
    auto& game = world.game;
    auto& owner = game.players[2];
    auto& military = owner.GetMilitaryAI();
    auto& trees = owner.GetBehaviorTreeManager();
    auto& signals = game.GetSignals();
    auto& relations = contacts.relations;
    constexpr PlayerTypes neutral{0}, enemy{1};
    auto& ai = owner.GetDiplomaticAI();
    ai.Initialize(&owner);
    const auto seed = world.gameplay.GetSeed();
    const auto draws = world.gameplay.GetCallCount();

    // Reuse the loaded recruitment tree with synthetic opponents and priorities.
    auto start = [&](PlayerTypes other, int priority) {
        auto def = camp;
        def.OpType = -1;
        def.Priority = Priority{priority};
        auto* op = military.StartMilitaryOperation(def, other, {10, 6}, {5, 6});
        check(op && op->IsActive() && !op->IsReady(), "live recruiting operation");
        return op;
    };
    auto* ordinary = start(neutral, 3);
    auto* urgent = start(neutral, 4);
    auto* ready = start(neutral, 2);
    ready->ForceReadiness();
    auto* unopposed = start(PlayerTypes{-1}, 2);
    auto* assault = start(enemy, 3);
    auto* second = start(enemy, 4);
    second->ForceReadiness();
    auto* inactive = start(enemy, 3);
    owner.GetAiControlManager().DestroyController(inactive->GetTreeControlId());
    const unsigned ordinaryTree = ordinary->GetTreeManagerId();
    const unsigned assaultTree = assault->GetTreeManagerId();
    std::vector<int> preparations;
    auto preparation = signals.ai_begin_war_preparation.SubscribeHandle(
        [&](const auto& player, int target) {
            check(&player == &owner && !military.IsPreparingForWarWith(PlayerTypes{target}),
                  "preparation dispatch precedes the flag write");
            preparations.push_back(target);
        });
    military.PrepareForWarWith(neutral, true);
    military.PrepareForWarWith(enemy, true);
    military.PrepareForWarWith(enemy, true);
    signals.war_declared.Emit(0, 1, 0, false);
    check(ordinary->IsActive() && military.IsPreparingForWarWith(enemy) &&
          preparations == std::vector<int>{0, 1}, "unrelated war and duplicate preparation");
    signals.war_declared.Emit(1, 2, 0, false);
    check(!ordinary->IsActive() && ordinary->teams().empty() &&
          trees.FindById(ordinaryTree)->markedForDestroy() && military.GetAllOperations().size() == 7 &&
          urgent->IsActive() && ready->IsActive() && unopposed->IsActive() && assault->IsActive() &&
          second->IsActive() && !inactive->teams().empty() && !military.IsPreparingForWarWith(enemy) &&
          military.IsPreparingForWarWith(neutral), "war cancels only ordinary unready nonwar operations");

    Deals::Context deals;
    Deals::Treaties treaties{relations};
    deals.treaties = &treaties;
    Diplomacy::WarContext wars{deals};
    wars.contacts = &contacts;
    treaties.actions = &wars;
    GameCore::Player::Resources resources{Economic{100}, {}};
    TreasuryInputs gold[2];
    for (int id : {1, 2})
        deals.players.emplace(id, Deals::Player{game.players[id].roster->grants.treasury, gold[id - 1], resources});
    military.PrepareForWarWith(enemy, true);
    treaties.permanent_war = true;
    treaties.MakePeaceWith(deals, 2, 1, true);
    check(assault->IsActive() && military.IsPreparingForWarWith(enemy), "rejected peace preserves operations");
    treaties.permanent_war = false;
    relations.player(2).weariness[1] = 2001;
    int peace = 0;
    auto observer = signals.peace_declared.SubscribeHandle([&](int a, int b) {
        ++peace;
        check(a == 2 && b == 1 && !relations.IsAtWar(a, b) && relations.player(2).weariness[1] == 1 &&
              !assault->IsActive() && !second->IsActive() && !military.IsPreparingForWarWith(enemy),
              "peace follows bilateral decay and reaches earlier diplomatic subscriber first");
    });
    treaties.MakePeaceWith(deals, 2, 1, true);
    check(peace == 1 && trees.FindById(assaultTree)->markedForDestroy() &&
          military.GetAllOperations().size() == 7 && !inactive->teams().empty() && urgent->IsActive() &&
          ready->IsActive() && unopposed->IsActive() && preparations == std::vector<int>{0, 1, 1},
          "peace clears both matching active trees regardless of readiness or priority");
    observer.Unsubscribe();
    preparation.Unsubscribe();
    ai.Uninitialize();
    signals.peace_declared.Emit(0, 2);
    check(urgent->IsActive() && military.IsPreparingForWarWith(neutral), "detached diplomacy ignores peace");
    signals.player_destroyed.Emit(0);
    check(!urgent->IsActive() && !ready->IsActive() && unopposed->IsActive() &&
          !military.IsPreparingForWarWith(neutral) && military.GetAllOperations().size() == 7,
          "elimination cancels both enemy operations and preparation even with diplomacy detached");
    signals.player_connected.Emit(2);
    check(unopposed->IsActive(), "an AI connection preserves operations");
    auto& status = world.config.slots[2].status;
    const auto prior = std::exchange(status, 3);
    signals.player_disconnected.Emit(1);
    check(unopposed->IsActive(), "foreign disconnection leaves the new human's operations intact");
    const auto remainingTree = unopposed->GetTreeManagerId();
    const auto inactiveTree = inactive->GetTreeManagerId();
    signals.player_disconnected.Emit(2);
    check(!military.GetAllOperations().size() && !trees.FindById(remainingTree) && !trees.FindById(inactiveTree) &&
          owner.GetAiControlManager().controllers.empty(), "owner change cleans active and inactive trees and controllers");
    status = prior;
    for (int priority : {2, 3, 4}) trees.DoTurnEnd(Priority{priority});
    check(!military.GetAllOperations().size() && world.gameplay.GetSeed() == seed &&
          world.gameplay.GetCallCount() == draws, "tree sweep retires slots without gameplay draws");
}

void evaluate_operations(Test::ConstructionFixture& world, std::array<GameCore::AI::Military, 6>& controllers,
                         std::array<GameCore::AI::Control::Manager, 3>& controls,
                         std::array<GameCore::AI::BehaviorTree::Manager, 3>& trees, GameCore::AI::GlobalAi& ai) {
    using GameCore::PlayerTypes;
    using GameCore::AI::Operation::OperationEvaluator;
    using GameCore::AI::Operation::OperationDef;
    auto& game = world.game;
    game.grants = &world.grants;
    world.grants.types = {{.combat = 20}};
    CityTransfer::World transfers{world.cities};
    CityTransfer::Player barbarian{transfers, 0}, free{transfers, 1}, minor{transfers, 2};
    CityTransfer::Roster raiders{barbarian}, rebels{free}, defenders{minor};
    GameCore::Player::Congress voter;
    auto barbStats = GameCore::Player::Stats::Construct(raiders.grants, voter);
    auto freeStats = GameCore::Player::Stats::Construct(rebels.grants, voter);
    auto minorStats = GameCore::Player::Stats::Construct(defenders.grants, voter);
    raiders.grants.statistics = &barbStats;
    rebels.grants.statistics = &freeStats;
    defenders.grants.statistics = &minorStats;
    raiders.grants.max_melee = rebels.grants.max_melee = defenders.grants.max_melee = 20;

    GameCore::Map::Instance map{world.map, world.world};
    auto& sight = map.EditPlayerVisibility();
    game.map_instance = &map;
    game.visibility = &sight;
    game.allocation = {0, 1, 2};
    sight.Initialize(world.map.GetGridWidth(), world.map.GetGridHeight(), true, false);
    DistrictConstruction::World sites{world.world, {}};
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{world.map, formation, raiders.grants.movement.units, 0, 0};
    CityRangeAttack::DistrictStrength strength{world.grants, placement};
    GameCore::Game::GlobalParameters parameters;
    auto* priorParameters = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    GameCore::Game::DiplomaticRelations relations{3};
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{game, relations, sessions, 0};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    game.player_lifecycle.diplomacy = &diplomacy;
    game.lists.alive = {1, 0, 2};
    game.lists.barbarians = {0};
    relations.war_types[relations.index(1, 2)] = 0;
    relations.war_types[relations.index(1, 0)] = 0;
    auto& city = world.cities.players.at(2).cities.try_emplace(9, WorkerCityID{2, 9},
        defenders.grants.religion).first->second;
    const PlotCoord home{5, 6}, near{6, 6}, middle{10, 6}, last{11, 6};
    city.identity.location = home;
    world.builder.areas.try_emplace(4);
    world.builder.definitions.resize(1);
    world.builder.definitions[0].camp = true;
    auto warrior = std::make_unique<GameCore::Definition::Unit>();
    warrior->SetCollectionIndex(0);
    warrior->SetUnitType("UNIT_WARRIOR");
    warrior->SetIsCanTrain(true);
    warrior->SetCombat(20);
    warrior->SetBaseMoves(2);
    std::array<TrainingDefinition, 1> definitions{};
    definitions[0].hash = warrior->GetUnitTypeHash();
    definitions[0].domain = 2;
    definitions[0].combat = 20;
    auto& units = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    check(!units.GetCount(), "empty synthetic unit catalog");
    units.push_back(std::move(warrior));
    std::array<GameCore::AI::GrandStrategic, 3> strategies;
    std::array<GameCore::AI::CultureAi, 3> cultures;
    std::array<GameCore::AI::Targets, 3> targets;
    for (int id : game.lists.alive) {
        game.player_to_index[id] = id;
        game.turn_state(id).valid = game.turn_state(id).alive = true;
        sight.InitializePlayer(id);
        auto& player = game.players[id];
        player.external_targets = &targets[id];
        auto& knowledge = targets[id].EditKnowledgeBase();
        knowledge.game = &game;
        knowledge.parameters = &parameters;
        targets[id].relations = &relations;
        for (auto location : {home, near, middle, last}) {
            const auto index = world.map.GetPlotIndex(location);
            world.builder.tiles.at(index).area = 4;
            if (location != home) {
                world.yields.plots.at(index).improvement = 0;
                sight.EditVisibility(id).SetGroupRevealed(Visibility::combined, index, true);
            }
        }
        auto& control = controls[id];
        check(control.IsInitialized() && control.owner == &player && trees[id].GetOwner() == &player,
              "NPC startup attached control and the tree manager");
        player.roster->manager.ai_control = &control;
        player.grand_strategic_ai = &strategies[id];
        player.culture_ai = &cultures[id];
        control.BeginTurn();
        check(control.HasOutOfTurnProcessing() && !controllers[id].HasAnalyzedForces(),
              "military start signal requests off-turn work");
        control.DoTurn(false, world.gameplay);
        check(!control.HasOutOfTurnProcessing() && !controllers[id].HasAnalyzedForces(),
              "unfinished strategy blocks even barbarian analysis");

        // Calculate efficiencies before recording any army observations.
        PlayerUnitProduction prices;
        prices.entries.resize(1);
        prices.entries.front().cost = 40;
        prices.build_units = {0};
        UnitTraining available{definitions, prices, nullptr, false};
        PlayerPromotions promotions{world.gameplay, 1, {}, {}};
        auto& roster = player.roster->grants;
        Initialization::UnitManager manager{roster, available, promotions};
        roster.unit_manager = &manager;
        auto& production = strategies[id].GetUnitProduction();
        production.Initialize(&player);
        production.CalculateBestUnits();
        roster.unit_manager = nullptr;
        check(production.IsReady() && production.GetUnitEfficiency(GameCore::UnitTypes{0}).raw == 256,
              "unobserved warrior yields neutral production efficiency");
        if (id != 0) {
            control.DoTurn(false, world.gameplay);
            check(!controllers[id].HasAnalyzedForces(), "nonbarbarian analysis waits for policy readiness");
            JobSubmission submission(ai.m_aiJobList);
            cultures[id].SubmitPolicyAnalysis(ai);
            ai.RunJobs();
            ai.WaitForJobs();
            check(cultures[id].HasAnalyzedPolicyTree(), "empty policy analysis completes on the live job list");
        }
        if (id != 1) targets[id].UpdateKnowledgeBase({}, player, sites, strength);
        knowledge.m_playerArmies[id].m_armySize.resize(1);
        knowledge.UpdateUnit(PlayerTypes(id), GameCore::UnitTypes{0}, home, 0, GameCore::MilitaryFormationTypes{0}, 21);
    }
    const auto evaluate = [&](int id) -> const auto& {
        const auto& jobs = GameCore::AI::MilitaryTest::Evaluate(controllers[id]);
        check(ai.AreJobsRunning(), "operation evaluation runs until the caller barrier");
        ai.WaitForJobs();
        return jobs;
    };
    const auto& raids = evaluate(0);
    check(raids.size() == 6 && !raids[0].GetOp() && !raids[1].GetOp() && !raids[2].GetOp() &&
          raids[3].GetOp() == &controllers[0].allowedOperations()[0] && raids[3].IsValid() &&
          raids[3].GetTarget() == last && raids[3].GetRally() == middle &&
          raids[3].Value().raw == 150 * 256 && raids[3].GetOdds() == 0.9f &&
          !raids[4].IsValid() && !raids[5].IsValid() && raids[5].GetOdds() == -1.0f,
          "barbarian jobs keep empty war slots, ties favor later camps, explicit city orders need an enemy");
    const auto& freeJobs = evaluate(1);
    check(freeJobs.size() == 3 && freeJobs[0].GetEnemy() == PlayerTypes{0} &&
          freeJobs[1].GetEnemy() == PlayerTypes{2} && !freeJobs[2].GetOp() &&
          !freeJobs[0].IsValid() && !freeJobs[1].IsValid(), "Free Cities raids follow live enemy order");
    auto& knowledge = targets[2].EditKnowledgeBase();
    auto& known = knowledge.m_knownCities.emplace_back();
    known.m_id = GameCore::Player::CityID{PlayerTypes{2}, 9};
    known.m_location = home;
    const PlotCoord sea{5, 7};
    world.yields.plots.at(world.map.GetPlotIndex(sea)).terrain = 1;
    city.city.population = 3;
    PlayerUnitProduction costs;
    UnitTraining training{{}, costs, &city.city};
    CityTraining live{world.grants, minorStats, 2, 9, home};
    training.creation = &live;
    city.queue.effects.units = &training;
    GameCore::AI::CityManager citiesAI{defenders};
    auto& build = citiesAI.allocateBuild();
    build.BindCity(city);
    build.setThreatState(GameCore::AI::Control::ControlPriority{-1}, false);
    auto& owner = game.players[2];
    owner.owned_wmds.reset(new GameCore::Player::WMDs(&owner));
    owner.m_pkWMDs = owner.owned_wmds.get();
    owner.m_pkWMDs->Initialize(&owner);
    const auto& attacks = evaluate(2);
    check(attacks.size() == 24 && attacks[12].IsValid() && attacks[12].GetRally() == home &&
          attacks[12].GetTarget() == near && attacks[12].GetOdds() == 0.9f, "minor starts at its city");
    check(attacks[18].IsValid() && attacks[18].GetTarget() == home && attacks[18].GetRally() == home &&
          attacks[18].Value().raw == 0 && !attacks[19].IsValid(),
          "friendly city permits zero distance and settlement requires a positive regional score");
    knowledge.m_playerArmies[0].m_armySize.resize(1);
    knowledge.UpdateUnit(PlayerTypes{0}, GameCore::UnitTypes{0}, near, 0, GameCore::MilitaryFormationTypes{0}, 22);
    check(!attacks[23].IsValid(), "city has no sea production");
    // Exercise a joint war with the live relation table and no movement
    // table. The second group follows player 1's war slots in alive order.
    auto* previousRelations = std::exchange(targets[2].relations, nullptr);
    relations.SetJointWarTarget(2, 0, 1, game.GetCurrentGameTurn());
    known.m_id = GameCore::Player::CityID{PlayerTypes{1}, 9};
    known.m_location = near;
    const auto& joint = evaluate(2);
    check(joint.size() == 36 && joint[3].GetEnemy() == PlayerTypes{1} && !joint[9].GetOp() &&
          !joint[15].GetOp() && joint[21].GetOp() && joint[21].GetOp()->OpName == "Aid Ally" &&
          joint[21].GetEnemy() == PlayerTypes{0} && joint[21].IsValid() && joint[21].GetTarget() == near &&
          joint[21].Value().raw == 100 * 256 && joint[24].IsValid(), "war, support and independent jobs");
    controllers[2].PrepareForWarWith(PlayerTypes{0}, true);
    const auto& preparing = evaluate(2);
    check(preparing.size() == 36 && preparing[15].GetOp() && !preparing[15].IsValid() &&
          !preparing[21].GetOp(), "preparation takes precedence over joint-war support");
    controllers[2].PrepareForWarWith(PlayerTypes{0}, false);
    relations.SetJointWarTarget(2, 0, -1, game.GetCurrentGameTurn());
    targets[2].relations = previousRelations;
    known.m_id = GameCore::Player::CityID{PlayerTypes{2}, 9};
    known.m_location = home;

    // Stock operations have no ActiveEmergency. Qualify a WAR row to
    // isolate the alternate eligibility test in the final group.
    auto& definition = GameCore::AI::MilitaryTest::Definition(controllers[2], 3);
    definition.ActiveEmergency = "EMERGENCY_TEST";
    check(!evaluate(2)[15].GetOp(), "unknown emergency skips the opponent-free slot");
    auto type = std::make_unique<GameCore::Definition::EmergencyAlliance>();
    type->SetCollectionIndex(0);
    type->SetEmergencyType("EMERGENCY_TEST");
    auto& types = const_cast<GameCore::Definition::EmergencyAllianceCollection&>(
        GameCore::Definitions::GetEmergencyAllianceDefinitions());
    types.push_back(std::move(type));
    Congress::EmergencyStore store;
    diplomacy.emergencies = &store;
    auto& event = store.entries.emplace_back();
    event.type = 0;
    event.target = 2;
    const auto& qualified = evaluate(2);
    check(qualified[3].GetOp() == &definition && qualified[15].GetOp() == &definition &&
          !qualified[15].IsValid(), "qualified no-opponent slot still requires an enemy at execution");
    event.expired = true;
    check(!evaluate(2)[15].GetOp(), "expired emergency removes the extra slot");
    diplomacy.emergencies = nullptr;
    definition.ActiveEmergency.clear();

    training.sea_domain_valid = true;
    const auto& available = evaluate(2);
    check(available[23].IsValid() && available[23].GetTarget() == sea &&
          available[23].Value().raw == 100 * 256, "naval operation uses nearby water");
    const auto& guarded = available[12];
    const auto* campDef = guarded.GetOp();
    check(guarded.GetTarget() == middle && guarded.GetOdds() == 0.9f * std::pow(0.97f, 3.0f) &&
          guarded.Value().raw == 150 * 256, "a remembered defender shifts the attack to the next camp");
    OperationDef strict = *campDef;
    strict.MinOddsOfSuccess = guarded.GetOdds();
    OperationEvaluator rejected(&game.players[2]);
    rejected.Initialize(strict, PlayerTypes{-1});
    rejected.Execute(0);
    check(!rejected.IsValid() && rejected.GetOdds() == -1.0f, "minimum success is exclusive");
    strict.MustHaveMinUnits = 1;
    OperationEvaluator missing(&game.players[2]);
    missing.Initialize(strict, PlayerTypes{-1});
    missing.Execute(0);
    check(!missing.IsValid() && !missing.GetOdds(), "unit floor rejects before searching remembered armies");
    strict.MustHaveMinUnits = 0;
    strict.MustBeAtWar = true;
    missing.Initialize(strict, PlayerTypes{0});
    missing.Execute(0);
    check(!missing.IsValid() && !missing.GetOdds(), "at-peace enemy fails the war guard");
    namespace bt = GameCore::AI::BehaviorTree;
    using GameCore::AI::MilitaryTest;
    const auto seed = world.gameplay.GetSeed();
    world.cities.BindPlotYields(world.yields);
    using Status = GameCore::AI::OffTurnProcessingStatus;
    using Access = GameCore::DiplomaticVisibilityTypes;
    using Priority = GameCore::AI::Control::ControlPriority;
    std::array<GameCore::Player::Diplomacy, 3> relationsByPlayer;
    for (int id : game.lists.alive) {
        auto& row = relationsByPlayer[id];
        relations.players[id] = &row;
        row.player = id;
        row.m_pPlayer = &game.players[id];
        row.EditBlackboard().Initialize(row, world.gameplay, true, false);
        game.players[id].GetDiplomaticAI().Initialize(&game.players[id]);
    }
    using GameCore::AI::GovernorJobUpdated;
    auto& freeDiplomacy = game.players[1].GetDiplomaticAI();
    auto& cityDiplomacy = game.players[2].GetDiplomaticAI();
    auto& board = relationsByPlayer[2].EditBlackboard();
    board.Activate(1, 1, -320, -640, 0, 0, 0, 0, "limited", 1);
    board.Activate(1, 2, 512, 512, 0, 0, 0, 0, "secret", 4);
    cityDiplomacy.AdjustBaseDiplomacy(PlayerTypes{1}, 3);
    cityDiplomacy.AdjustDiplomaticScore(GameCore::FixedPoint{11}, PlayerTypes{1}, Access{2});
    int polls = 0;
    const auto stop = [&] {
        ++polls;
        check(!cityDiplomacy.HasAnalyzedDiplomaticRelations(), "continuation precedes completion");
        return Status::PROCESSED_STOP;
    };
    check(cityDiplomacy.DoOffTurn(stop) == Status::PROCESSED_CONTINUE && !polls &&
          !cityDiplomacy.HasAnalyzedDiplomaticRelations() &&
          cityDiplomacy.GetDiplomaticScore(PlayerTypes{1}) == 14 &&
          cityDiplomacy.GetKnownDiplomaticScore(PlayerTypes{1}, Access{2}) == 11,
          "military wait preserves prior adjustments without spending scheduler time");
    controls[0].DoTurnActivate(true, world.gameplay);
    controls[1].DoTurnActivate(true, world.gameplay);
    check(controllers[0].HasAnalyzedForces() && controllers[1].HasAnalyzedForces() &&
          !cultures[0].HasAnalyzedPolicyTree() && !ai.AreJobsRunning(), "only barbarians bypass policy analysis");
    check(!game.players[0].GetDiplomaticAI().HasAnalyzedDiplomaticRelations() &&
          freeDiplomacy.HasAnalyzedDiplomaticRelations() && !cityDiplomacy.HasAnalyzedDiplomaticRelations(),
          "Free Cities retry diplomacy after military while barbarians skip the listener");
    check(!GovernorJobUpdated(game.players[0]) && GovernorJobUpdated(game.players[1]) &&
          !GovernorJobUpdated(game.players[2]), "Free Cities retry Governors after diplomacy while barbarian policy is idle");
    check(!controllers[0].GetAllOperations().size() && !controllers[1].GetAllOperations().size() &&
          controls[0].controllers.empty() && controls[1].controllers.empty(),
          "valid explicit barbarian job and invalid Free Cities jobs do not self-start");

    {
        Test::CampAttackRules rules(true, true);
        Test::BehaviorTreeGame activeGame(&ai);
        bt::Factory::Edit().Initialize();
        bt::BehaviorTree::InitializeUpdateFunctions();
        auto& defense = controllers[2];
        auto& control = controls[2];
        auto& signals = game.players[2].GetSignals();
        city.identity.capital = true;
        city.districts.parent = &city;
        city.districts.world = &world.cities;
        GameCore::Player::Districts districts{{}, {}};
        GameCore::City::Districts zoning{districts, world.yields, {}};
        city.queue.effects.districts = &zoning;

        int tail = 0;
        auto after = signals.off_turn_processing.Subscribe([&](GameCore::AI::ShouldContinueFunction) {
            ++tail;
            return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
        });
        check(GameCore::Context::Globals::GetMap() == &map, "military uses the active map regions");
        control.suppress_off_turn = true;
        control.DoTurn(false, world.gameplay);
        check(!defense.HasAnalyzedForces() && !tail, "suppressed inactive poll skips all jobs");
        control.suppress_off_turn = false;
        control.DoTurn(false, world.gameplay);
        check(control.HasOutOfTurnProcessing() && defense.HasAnalyzedForces() && !ai.AreJobsRunning() && !tail &&
              MilitaryTest::Jobs(defense).at(12).GetTarget() == middle && !defense.GetAllOperations().size(),
              "inactive evaluation stops before the next signal, waits and defers self-start");
        const int combat = GameCore::Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_COMBAT");
        check(!defense.IsOnWarFooting() && !defense.IsPreparingForWarWith(PlayerTypes{1}) &&
              !defense.GetRegionalStrengthOf(PlayerTypes{2}) && defense.GetDesiredTech() == GameCore::TechTypes{-1} &&
              defense.GetLevyValues().size() == 64 && defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw == 256,
              "one minor capital without regional forces receives one combat preference point");
        check(cityDiplomacy.DoOffTurn(stop) == Status::PROCESSED_STOP && polls == 1 &&
              cityDiplomacy.HasAnalyzedDiplomaticRelations() &&
              cityDiplomacy.GetDiplomaticScore(PlayerTypes{1}) == 3 &&
              cityDiplomacy.GetKnownDiplomaticScore(PlayerTypes{1}, Access{0}) == 0 &&
              cityDiplomacy.GetKnownDiplomaticScore(PlayerTypes{1}, Access{1}) == -2 &&
              cityDiplomacy.GetKnownDiplomaticScore(PlayerTypes{1}, Access{4}) == 0 &&
              cityDiplomacy.GetNumMajorsMet() == 0 && !cityDiplomacy.IsMajorThreat(PlayerTypes{1}) &&
              !cityDiplomacy.GetThreatValue(PlayerTypes{1}).raw,
              "base and signed Q8 modifiers are recomputed separately for each visibility");
        check(cityDiplomacy.DoOffTurn(stop) == Status::NOT_PROCESSED && polls == 1,
              "completed diplomacy does not consume another continuation");
        check(!GovernorJobUpdated(game.players[2]), "military and diplomacy do not complete Governors");
        GameCore::AI::TestGovernorScheduler(game.players[2], ai);
        control.DoTurn(false, world.gameplay);
        check(control.HasOutOfTurnProcessing() && !tail && GovernorJobUpdated(game.players[2]) && !ai.AreJobsRunning(),
              "inactive Governor submission consumes one poll before the tail and joins at the barrier");
        control.DoTurn(false, world.gameplay);
        check(!control.HasOutOfTurnProcessing() && tail == 1, "completed off-turn work is not repeated");
        control.DoTurnActivate(false, world.gameplay);
        check(!defense.GetAllOperations().size(), "repeat activation skips operation selection");
        control.BeginTurn();
        check(!defense.HasAnalyzedForces() && !cityDiplomacy.HasAnalyzedDiplomaticRelations() &&
              !GovernorJobUpdated(game.players[2]), "next turn reopens military, diplomacy and Governors");
        board.Activate(1, 2, 1024, 1024, 0, 0, 0, 0, "secret", 4);
        const int before = tail;
        std::vector<int> order;
        auto observer = signals.turn_activate.SubscribeHandle([&](int priority, bool first) {
            order.push_back(priority);
            check(first && defense.HasAnalyzedForces() && GovernorJobUpdated(game.players[2]) && !ai.AreJobsRunning() &&
                  defense.GetAllOperations().size() == unsigned(priority <= 2),
                  "only priority two starts the operation after the job barrier");
        });
        defenders.manager.DoTurnActivate(false, {});
        check(cityDiplomacy.HasAnalyzedDiplomaticRelations() &&
              cityDiplomacy.GetDiplomaticScore(PlayerTypes{1}) == 5 &&
              cityDiplomacy.GetKnownDiplomaticScore(PlayerTypes{1}, Access{4}) == 2,
              "activation retry recomputes from the previous base and latest blackboard");
        check(tail == before + 3 && order == std::vector<int>{4, 3, 2, 1, 0} &&
              !world.gameplay.GetCallCount() && world.gameplay.GetSeed() == seed,
              "player activation drains the continue and idle passes before priorities without gameplay RNG");
        observer.Unsubscribe();
        // A fresh controller may receive activation before its first off-turn poll.
        // Only a first activation at priority three publishes the evaluator result.
        for (auto [priority, first] : {std::pair{2, true}, {3, false}, {3, true}}) {
            cityDiplomacy.Initialize(&game.players[2]);
            cityDiplomacy.AdjustDiplomaticScore(GameCore::FixedPoint{7}, PlayerTypes{1}, Access{0});
            cityDiplomacy.DoTurnActivate(Priority{priority}, first);
            check(cityDiplomacy.DoOffTurn(stop) == Status::PROCESSED_STOP &&
                  cityDiplomacy.GetDiplomaticScore(PlayerTypes{1}) == (priority == 3 && first ? 7 : 2),
                  "only a completed action job bypasses diplomatic score recomputation");
        }
        // Supply a major in the same opponent slot, with a nonidentity knowledge index.
        const auto oldLevel = std::exchange(world.config.slots[1].level, Initialization::major);
        const int oldStrength = std::exchange(freeStats.history.military, minorStats.history.military + 100);
        game.lists.majors = {1};
        game.player_to_index[1] = 4;
        knowledge.m_playerKnowledge.resize(64);
        knowledge.m_playerKnowledge[4].Initialize(PlayerTypes{1});
        cityDiplomacy.CalculateThreatAndTrust();
        check(!cityDiplomacy.GetNumMajorsMet() &&
              &knowledge.GetPlayerKnowledge(PlayerTypes{1}) == &knowledge.m_playerKnowledge[4],
              "unmet majors excluded and player knowledge follows the allocation table");
        relations.SetHasMet(2, 1, 1);
        cityDiplomacy.CalculateThreatAndTrust();
        check(cityDiplomacy.GetNumMajorsMet() == 1 && !cityDiplomacy.GetThreatValue(PlayerTypes{1}).raw,
              "a lead of exactly one hundred adds no military threat");
        ++freeStats.history.military;
        cityDiplomacy.CalculateThreatAndTrust();
        check(cityDiplomacy.GetThreatValue(PlayerTypes{1}) == GameCore::FixedPoint{101 * 0.05f} &&
              !cityDiplomacy.IsMajorThreat(PlayerTypes{1}), "full strength lead weighted beyond threshold");
        check(cityDiplomacy.GetThreatRanking(PlayerTypes{2}) == 2 &&
              cityDiplomacy.GetThreatRanking(PlayerTypes{1}) == 1,
              "rank one counts only strictly larger threats");
        const auto levelTwo = std::exchange(relations.level_two, 10);
        const auto levelThree = std::exchange(relations.level_three, 20);
        cityDiplomacy.AdjustTrustValue(PlayerTypes{1}, GameCore::FixedPoint{10});
        check(GameCore::AI::ValueManager::AllianceValue(0, 0, game.players[2], PlayerTypes{1}).raw == 250,
              "one met major and one rank difference scale positive trust by a quarter");
        relations.level_two = levelTwo;
        relations.level_three = levelThree;
        game.lists.majors.clear();
        game.player_to_index[1] = 1;
        world.config.slots[1].level = oldLevel;
        freeStats.history.military = oldStrength;
        relationsByPlayer[1].met[2] = relationsByPlayer[2].met[1] = false;
        relations.pairs.at(relations.index(2, 1)).met = false;
        relations.pairs.at(relations.index(2, 1)).met_turn = -1;
        cityDiplomacy.CalculateThreatAndTrust();
        check(!cityDiplomacy.GetNumMajorsMet() && !cityDiplomacy.GetThreatValue(PlayerTypes{1}).raw,
              "reanalysis clears a departed major's prior threat");
        cityDiplomacy.Uninitialize();
        freeDiplomacy.Uninitialize();
        auto* selected = defense.EditOperation(0x10000);
        check(selected && defense.GetAllOperations().size() == 1 && selected->GetOpDef().OpName == "Attack Barb Camp" &&
              selected->GetTargetPoint() == middle && selected->rallyPoint() == home &&
              selected->GetEnemyPlayer() == PlayerTypes{-1} && MilitaryTest::Current(defense, 0) == 1,
              "camp priority beats higher naval odds and starts one operation");
        check(selected->teams().size() == 1 && selected->teams()[0].m_teamDef == &selected->GetOpDef().Teams[0] &&
              selected->teams()[0].m_perRequirement.size() == 7 && !selected->MeetsMinimumRequirements() &&
              selected->teams()[0].m_opPositions[1] == middle && selected->IsActive(),
              "camp operation registers its controller before recruitment");
        auto* tree = trees[2].FindById(selected->GetTreeManagerId());
        check(tree && tree->GetTreeName() == "Simple Operation Attack" && tree->nodeCount() == 22 &&
              tree->temporary() && tree->ownerName() == "Military Op" && tree->GetTrigger().Count == 150,
              "self-started camp attack passes the integer evaluator score to the stock tree");
        check(tree->operationId() == selected->GetControlId() && tree->GetOperation() == selected &&
              tree->GetControlId() == selected->GetTreeControlId() && controls[2].controllers.size() == 1 &&
              controls[2].Find(tree->GetControlId()) && int(controls[2].controllers.at(0).run_priority) == 3,
              "camp tree links the selected operation and its priority-three controller");
        check(!defense.StartMilitaryOperation(*campDef, PlayerTypes{-1}, near, home) &&
              defense.GetAllOperations().size() == 1, "current type count blocks duplicate explicit start");

        OperationEvaluator backup(&game.players[2]);
        backup.Initialize(*campDef, PlayerTypes{-1});
        backup.SetBackupTargetSearch(middle, 20, selected);
        backup.Execute(0);
        check(backup.IsValid() && backup.GetTarget() == last && backup.GetRally() == middle &&
              backup.GetOdds() == 0.9f, "backup strength and search location override the ordinary origin");
        // The active camp occupies its quota. The next first activation
        // consumes the backup slot, then starts the stock naval operation.
        world.config.slots[1].level = Initialization::major;
        game.lists.majors = {1};
        // This fixture detached the diplomatic reset signal after completing its
        // analysis. Governors can now run before the military subscriber.
        const auto pollForces = [&] {
            control.BeginTurn();
            control.DoTurn(false, world.gameplay);
            check(cityDiplomacy.HasAnalyzedDiplomaticRelations() && GovernorJobUpdated(game.players[2]) &&
                  !defense.HasAnalyzedForces() && !ai.AreJobsRunning(),
                  "ready Governors consume the first inactive poll before Military");
            control.DoTurn(false, world.gameplay);
        };
        pollForces();
        const auto& batch = MilitaryTest::Jobs(defense);
        const auto nuclear = GameCore::PseudoYieldTypes{
            GameCore::Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_NUCLEAR_WEAPON")};
        check(!ai.AreJobsRunning() && batch.size() == 25 && batch[0].GetRunningOperation() == selected->GetControlId() &&
              !batch[1].GetOp() && batch[4].GetEnemy() == PlayerTypes{1} &&
              batch[4].GetOp()->OpName == "Wartime Attack Enemy City" && !batch[4].IsValid() &&
              batch[9].GetOp()->MustHaveNukes && !batch[9].IsValid() && !batch[10].GetOp() &&
              batch[13].GetOp() == campDef && batch[13].IsValid() && !batch[23].IsValid() &&
              batch[24].IsValid() && batch[24].GetOdds() == 0.5f && batch[24].GetTarget() == sea &&
              defense.PseudoYieldBonus(nuclear).raw == 128 && defense.GetAllOperations().size() == 1,
              "one backup, twelve war slots and twelve unopposed slots observe the living major before activation");
        control.DoTurnActivate(true, world.gameplay);
        auto* patrol = defense.EditOperation(0x20001);
        check(patrol && patrol->IsActive() && patrol->GetOpDef().OpName == "Naval Superiority" &&
              patrol->GetTargetPoint() == sea && patrol->rallyPoint() == home &&
              patrol->teams().size() == 1 && patrol->teams()[0].m_perRequirement.size() == 4 &&
              selected->IsActive() && MilitaryTest::Current(defense, 0) == 1 && MilitaryTest::Current(defense, 6) == 1,
              "camp quota leaves the naval force as the best eligible self-start");
        auto* navalTree = trees[2].FindById(patrol->GetTreeManagerId());
        check(navalTree && navalTree->GetOperation() == patrol && navalTree->GetTreeName() == "Naval Superiority Tree" &&
              navalTree->nodeCount() == 15 && navalTree->GetTrigger().Count == 100 && navalTree->ownerName() == "Military Op" &&
              !world.gameplay.GetCallCount() && world.gameplay.GetSeed() == seed,
              "registered activation passes the naval target value to its stock tree without a gameplay draw");
        game.lists.majors.clear();
        world.config.slots[1].level = oldLevel;
        controls[2].DestroyController(navalTree->GetControlId());
        controls[2].DestroyController(tree->GetControlId());
        check(!selected->IsActive(), "lost camp controller leaves an inactive operation until refresh");
        training.sea_domain_valid = false;
        check(evaluate(2)[12].IsValid(), "camp remains available on the next evaluation");
        MilitaryTest::Update(defense);
        check(!defense.GetAllOperations().size() && !MilitaryTest::Current(defense, 0) && !MilitaryTest::Current(defense, 6) &&
              tree->markedForDestroy() && navalTree->markedForDestroy(),
              "prior quota blocks immediate replacement before inactive cleanup");
        // A new turn after the operation ends uses the city's live defender
        // shortage and refreshed observations in both primary regions.
        auto& regions = map.EditRegions();
        auto* inland = regions.Add();
        auto* coast = regions.Add();
        auto* pass = regions.AddChokepoint();
        check(pass->JoinRegion(inland->GetID()) && pass->JoinRegion(coast->GetID()), "shared pass");
        inland->JoinTo(pass->GetID());
        coast->JoinTo(pass->GetID());
        map.GetRegionBuilder().owners.resize(world.map.GetPlotCount());
        map.GetRegionBuilder().owners[world.map.GetPlotIndex(home)] = inland;
        map.GetRegionBuilder().owners[world.map.GetPlotIndex(near)] = coast;
        GameCore::AI::GrandStrategicTest::Promote(strategies[2], inland->GetID());
        GameCore::AI::GrandStrategicTest::Promote(strategies[2], coast->GetID());
        const auto report = [&](int player, unsigned id, PlotCoord plot) {
            knowledge.UpdateUnit(PlayerTypes(player), GameCore::UnitTypes{0}, plot, 0,
                                 GameCore::MilitaryFormationTypes{0}, id);
        };
        report(2, 21, home);
        for (unsigned id = 22; id <= 25; ++id) report(0, id, near);
        const auto refresh = [&] {
            pollForces();
            check(defense.HasAnalyzedForces() && !ai.AreJobsRunning() && !defense.GetAllOperations().size(),
                  "force refresh waits for evaluation without starting a new operation");
        };
        city.city.population = 9;
        build.CalculateDefendersNeeded();
        defense.SetRival(PlayerTypes{-1});
        refresh();
        const auto& subjects = MilitaryTest::Defenses(defense);
        using Type = GameCore::AI::MilitaryDefense::DefenseType;
        check(subjects.size() == 2 && subjects[0].IsType(Type::CITY) && subjects[0].GetId() == city.GetID() &&
              subjects[1].IsType(Type::CHOKE) && subjects[1].GetId() == pass->GetID(),
              "city precedes one shared choke even when both regions are primary");
        check(!defense.PseudoYieldBonus(nuclear).raw && defense.GetRegionalStrengthOf(PlayerTypes{2}) == 20 && defense.GetRegionalStrengthOf(PlayerTypes{0}) == 80 &&
              !defense.NeedsMoreMilitary() && MilitaryTest::Jobs(defense).size() == 24 &&
              build.DefendersNeeded() == 1 && defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw == 128,
              "neutral margin of sixty is inclusive and the city still needs one defender");
        auto& guard = defenders.grants.units.try_emplace(21, 2, 0, 21u).first->second;
        guard.health.combat = 20;
        guard.ai_type = 3;
        guard.SetAiController(none);
        build.CalculateDefendersNeeded();
        report(0, 26, near);
        refresh();
        check(subjects.size() == 2 && subjects[0].GetId() == city.GetID() && subjects[1].GetId() == pass->GetID(),
              "repeat analysis reuses both defense rows");
        check(defense.NeedsMoreMilitary() && !build.DefendersNeeded() && guard.ai_type == 4 &&
              guard.GetBarbarianTribeIndex() == int(city.GetID()) &&
              !defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw,
              "a fifth neutral unit exceeds the margin while the new guard removes the shortage bonus");
        defense.SetRival(PlayerTypes{0});
        defense.SetRival(PlayerTypes{0});
        refresh();
        check(defense.NeedsMoreMilitary() && MilitaryTest::Jobs(defense).size() == 36 &&
              MilitaryTest::Jobs(defense)[24].GetOp() == campDef &&
              defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw == 512,
              "one rival group precedes the unopposed camp job and unthreatened combat weight caps at two");
        build.setThreatState(GameCore::AI::Control::ControlPriority{7}, true);
        auto& army = knowledge.m_playerArmies[0];
        army.IncrementTurn();
        army.IncrementTurn();
        refresh();
        check(defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw == 1024,
              "threat lifts the cap and two-turn reports still count");
        army.IncrementTurn();
        for (unsigned id = 22; id <= 24; ++id) report(0, id, near);
        city.queue.entries.push_back({{ProductionKind::unit, 0}});
        refresh();
        check(defense.GetRegionalStrengthOf(PlayerTypes{0}) == 60 && defense.GetRegionalStrengthOf(PlayerTypes{2}) == 20 &&
              !defense.NeedsMoreMilitary() && defense.PseudoYieldBonus(GameCore::PseudoYieldTypes{combat}).raw == 256,
              "expired sightings drop out and queued force meets the exact enemy margin without changing observations");
        city.queue.entries.clear();
        refresh();
        check(defense.NeedsMoreMilitary() && subjects.size() == 2 && !world.gameplay.GetCallCount() &&
              world.gameplay.GetSeed() == seed, "canceling production reopens demand without duplicating defenses or drawing");
        assault_decisions(world, relations);
        diplomatic_operations(world, contacts, *campDef);

        const auto event = [](const char* name) {
            return GameCore::AI::AiEvent{GameCore::Definitions::GetAiEventDefinitions().FindIndex(name)};
        };
        const auto captured = event("AI_EVENT_UNIT_CAPTURED");
        const auto tech = event("AI_EVENT_GAIN_TECH");
        const auto civic = event("AI_EVENT_GAIN_CIVIC");
        check(trees[2].EditTriggeredTrees().size() == 3 && trees[0].EditTriggeredTrees().size() == 3,
              "both trigger lists use event indices");
        signals.unit_event.Emit(captured, nullptr);
        signals.unit_event.Emit(GameCore::AI::AiEvent{-1}, nullptr);
        signals.unit_event.Emit(GameCore::AI::AiEvent{3}, nullptr);
        check(control.controllers.empty(), "unbound and out-of-range events allocate nothing");
        GameCore::AI::GameModifierAnalysis upgrade;
        upgrade.Technology = GameCore::TechTypes{5};
        upgrade.UnitList = {none, guard.GetID()};
        guard.SetAiGoal(home);
        signals.unit_event.Emit(tech, &upgrade);
        upgrade.UnitList.clear();
        auto* upgradeTree = trees[2].FindById(0x10000);
        check(upgradeTree && upgradeTree->temporary() && upgradeTree->GetRequestPriority() == Priority{3} &&
              upgradeTree->GetTreeName() == "Upgrade Units" && upgradeTree->nodeCount() == 5 &&
              upgradeTree->ownerName() == "AI_EVENT_GAIN_TECH" && upgradeTree->GetTrigger().UnitList.size() == 2 &&
              upgradeTree->GetTrigger().Technology == GameCore::TechTypes{5} &&
              guard.GetAiController() == upgradeTree->GetControlId() && !guard.GetAiGoal().IsValid(),
              "inherited tech trigger copies the analysis, skips stale IDs and assigns the surviving unit");
        signals.unit_event.Emit(civic, nullptr);
        auto* civicTree = trees[2].FindById(0x20001);
        check(civicTree && civicTree->ownerName() == "AI_EVENT_GAIN_CIVIC" && civicTree->GetTrigger().UnitList.empty(),
              "the civic trigger creates a separate temporary upgrade tree without a payload");

        // The XP2 indices use the mixed-case AI_EVENT_GAIN_civic. Only
        // the tech event resolves against the uppercase stock catalog.
        auto research_owner = tech_graph();
        auto& research = *research_owner;
        auto civics_owner = civic_graph();
        auto& civics = *civics_owner;
        GameCore::Player::Techs learned{&game.players[2]};
        learned.Initialize(research, game.players[2]);
        GameCore::Player::Culture adopted{civics, &game.players[2]};
        std::vector<int> acquisitions;
        auto onTech = signals.tech_added.SubscribeHandle([&](int id) { acquisitions.push_back(id); });
        auto onCivic = signals.civic_completed.SubscribeHandle([&](int id) { acquisitions.push_back(id); });
        auto onEvent = signals.unit_event.SubscribeHandle([&](GameCore::AI::AiEvent id, const auto* trigger) {
            check(!trigger, "acquisition events do not supply a modifier analysis");
            acquisitions.push_back(100 + int(id));
        });
        Research::ResearchEffects learnedEffects;
        learnedEffects.dispatch = [&](Research::ResearchStep step, int) {
            if (step == Research::ResearchStep::unit_costs) acquisitions.push_back(200);
        };
        Civics::CivicEffects adoptedEffects;
        adoptedEffects.dispatch = [&](Civics::CivicStep step, int) {
            if (step == Civics::CivicStep::unit_costs) acquisitions.push_back(300);
        };
        adopted.effects = &adoptedEffects;
        learned.SetTech(research, 1, true, learnedEffects);
        learned.SetTech(research, 1, false, learnedEffects);
        adopted.SetCivic(civics, 2, true);
        adopted.SetCivic(civics, 2, false);
        auto* gained = trees[2].FindById(0x30002);
        check(acquisitions == std::vector<int>{1, 100 + int(tech), 200, 2, 99, 300} &&
              gained && gained->GetTreeName() == "Upgrade Units" && gained->ownerName() == "AI_EVENT_GAIN_TECH" &&
              gained->GetTrigger().UnitList.empty() && control.controllers.size() == 3,
              "player completion precedes the AI event and costs, removals and unresolved civics add no tree");
        onTech.Unsubscribe();
        onCivic.Unsubscribe();
        onEvent.Unsubscribe();

        // A synthetic trigger-only agenda isolates the last call of
        // InitializeAgenda without modifying military operation definitions.
        auto& freePlayer = game.players[1];
        auto& freeEvents = freePlayer.GetSignals().unit_event;
        const int difficulty = std::exchange(freePlayer.difficulty, 0);
        freePlayer.InitializeAgenda(1);
        freeEvents.Emit(tech, nullptr);
        check(controls[1].controllers.empty(), "below-minimum agenda leaves the free city without a trigger");
        freePlayer.difficulty = difficulty;
        freePlayer.InitializeAgenda(1);
        freeEvents.Emit(tech, nullptr);
        auto* agendaTree = trees[1].FindById(0x10000);
        check(agendaTree && agendaTree->GetTreeName() == "Upgrade Units" && agendaTree->temporary(),
              "agenda resolves the matching trigger row at the player's handicap");
        trees[1].RemoveTree(agendaTree->GetTreeId());
        trees[1].DoTurnEnd(Priority{3});

        auto& barbSignals = game.players[0].GetSignals();
        barbSignals.unit_event.Emit(tech, nullptr);
        check(controls[0].controllers.empty(), "the barbarian leader does not inherit minor upgrades");
        auto& camps = targets[0].EditKnowledgeBase().m_barbarians;
        auto savedCamps = std::move(camps);
        check(!evaluate(0)[3].IsValid(), "no remembered camp available for a captured worker");
        barbSignals.unit_event.Emit(captured, nullptr);
        auto* escort = controllers[0].EditOperation(0x10000);
        check(escort && escort->IsActive() && !escort->GetTargetPoint().IsValid() && escort->forceTargetSwitch() &&
              escort->GetOpDef().OpName == "Barbarian Builder Capture", "capture starts without a valid target");
        auto* escortTree = trees[0].FindById(escort->GetTreeManagerId());
        check(escortTree && escortTree->GetTreeName() == "Escort Worker To Camp" && escortTree->nodeCount() == 9 &&
              escortTree->GetRequestPriority() == Priority{3}, "operation priority overrides the event priority");
        camps = std::move(savedCamps);
        const auto& restored = evaluate(0);
        check(restored.size() == 7 && restored[0].IsValid(), "backup job finds a camp on the next pass");
        const auto destination = restored[0].GetTarget();
        escortTree->editActionsTaken() = true;
        controls[0].DoTurnActivate(true, world.gameplay);
        check(!escortTree->actionsTaken() && !escort->forceTargetSwitch() && escort->GetTargetPoint() == destination &&
              escort->teams().at(0).m_opPositions[1] == destination, "activation resets the tree and accepts the backup");
        auto& worker = raiders.grants.units.try_emplace(22, 0, 0, 22u).first->second;
        worker.operations.location = near;
        GameCore::AI::GameModifierAnalysis capture;
        capture.UnitList = {worker.GetID(), none};
        capture.Count = 9;
        barbSignals.unit_event.Emit(captured, &capture);
        auto* secondEscort = controllers[0].EditOperation(0x20001);
        check(secondEscort && secondEscort->GetTargetPoint() == near && !secondEscort->forceTargetSwitch() &&
              secondEscort->teams().at(0).HasUnit(&worker) && worker.GetAiController() == secondEscort->GetTreeControlId() &&
              trees[0].FindById(secondEscort->GetTreeManagerId())->GetTrigger().Count == 9,
              "the first surviving target supplies its position, joins team zero and passes the analysis to its tree");
        for (auto* operation : {escort, secondEscort}) operation->Uninitialize();
        trees[0].DoTurnEnd(Priority{3});
        check(!controllers[0].GetAllOperations().size() && !world.gameplay.GetCallCount(),
              "capture cleanup retires both operations without a gameplay draw");
        relations.war_types[relations.index(1, 2)] = 0;
        city.queue.effects.districts = nullptr;
        trees[2].Uninitialize();
        signals.unit_event.Emit(tech, nullptr);
        check(trees[2].EditTriggeredTrees().empty() && control.controllers.empty(),
              "uninitialization clears event registrations and controllers");
        bt::Factory::Edit().Uninitialize();
        // The builders append rows. Remove this catalog before loading the assault nodes.
        using namespace GameCore::Definition;
        auto& repo = *rules.context.m_pkDefinitions;
        const_cast<BehaviorTreeCollection&>(repo.GetBehaviorTreeDefinitions()).clear();
        const_cast<NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions()).clear();
    }

    Test::AssaultRules rules;
    Test::BehaviorTreeGame activeGame(&ai);
    bt::Factory::Edit().Initialize();
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& raidsAI = controllers[1];
    const auto& raid = raidsAI.allowedOperations()[0];
    auto& status = world.config.slots[1].status;
    const auto previous = std::exchange(status, 3);
    check(!raidsAI.StartMilitaryOperation(raid, PlayerTypes{2}, home, middle) &&
          !raidsAI.GetAllOperations().size(), "human rejection precedes allocation");
    status = previous;
    auto* started = raidsAI.StartMilitaryOperation(raid, PlayerTypes{2}, home, middle);
    check(started && started->GetControlId() == 0x10000 && started->IsActive() &&
          started->GetEnemyPlayer() == PlayerTypes{2} && started->GetTargetPoint() == home &&
          started->rallyPoint() == middle && started->teams().size() == 1 &&
          started->teams()[0].m_teamDef == &started->GetOpDef().Teams[0] &&
          !started->MeetsMinimumRequirements(), "explicit Free Cities raid retains enemy and stock team");
    auto* tree = trees[1].FindById(started->GetTreeManagerId());
    check(tree && tree->GetOperation() == started && tree->nodeCount() == 16 && tree->temporary() &&
          tree->GetControlId() == started->GetTreeControlId() && controls[1].controllers.size() == 1 &&
          int(controls[1].controllers.at(0).run_priority) == 3 && tree->ownerName() == "Operation",
          "SQL assault tree controls the raid at definition priority");
    auto& intel = targets[1].EditKnowledgeBase();
    intel.m_playerArmies[2].m_armySize.resize(1);
    auto observe = [&](PlotCoord location) {
        intel.UpdateUnit(PlayerTypes{2}, GameCore::UnitTypes{0}, location, 0, GameCore::MilitaryFormationTypes{0}, 41);
    };
    observe(near);
    raidsAI.WarUpdateOps();
    check(started->GetTargetStrength() == 20 && MilitaryTest::Current(raidsAI, 1) == 1,
          "war refresh observes a new defender without recounting operations");
    observe(last);
    evaluate(1);
    MilitaryTest::Update(raidsAI);
    check(!started->GetTargetStrength() && MilitaryTest::Current(raidsAI, 1) == 1 &&
          raidsAI.GetAllOperations().size() == 1, "surviving raid refreshes and counts once");
    controls[1].DestroyController(tree->GetControlId());
    observe(near);
    raidsAI.WarUpdateOps();
    check(!started->GetTargetStrength() && !started->IsActive(), "war refresh skips inactive controllers");
    evaluate(1);
    MilitaryTest::Update(raidsAI);
    check(!raidsAI.GetAllOperations().size() && !MilitaryTest::Current(raidsAI, 1) &&
          tree->markedForDestroy() && !world.gameplay.GetCallCount() && world.gameplay.GetSeed() == seed,
          "regular refresh removes inactive raid and retires its tree without gameplay RNG");
    trees[1].DoTurnEnd(raid.Priority);
    free_events(world);
    for (int id : game.lists.alive) {
        if (id != 2) trees[id].Uninitialize();
        game.players[id].behavior_trees = nullptr;
        game.players[id].ai_control = nullptr;
    }
    city.queue.effects.units = nullptr;
    GameCore::Context::Globals::ms_pkParameters = priorParameters;
    for (int id : game.lists.alive) {
        game.players[id].grand_strategic_ai = nullptr;
        game.players[id].culture_ai = nullptr;
        game.players[id].roster->manager.ai_control = nullptr;
        game.players[id].external_targets = nullptr;
        world.grants.State(id).statistics = nullptr;
    }
    game.player_lifecycle.diplomacy = nullptr;
    game.visibility = nullptr;
    game.map_instance = nullptr;
}

void military_lists() {
    using GameCore::AI::Military;
    using GameCore::Context::Globals;
    using GameCore::Utilities::MakeHash;
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open military catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    // XP2 NPC lists, operation definitions and limits, with synthetic agenda overlays.
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE TypeProperties(Type, Name, Value);
        CREATE TABLE Leaders(LeaderType, Name DEFAULT 'Name', InheritFrom, OperationList,
            IsBarbarianLeader DEFAULT 0, SceneLayers DEFAULT 0, Sex DEFAULT 'Male', SameSexPercentage DEFAULT 0);
        INSERT INTO Leaders(LeaderType, InheritFrom, OperationList, IsBarbarianLeader) VALUES
            ('LEADER_BARBARIAN',NULL,'Barbarian Ops',1),
            ('LEADER_FREE_CITIES',NULL,'Free Cities Operations',0),
            ('LEADER_MINOR_CIV_DEFAULT',NULL,NULL,0),
            ('LEADER_MINOR_CIV_SCIENTIFIC','LEADER_MINOR_CIV_DEFAULT',NULL,0),
            ('LEADER_MINOR_CIV_GENEVA','LEADER_MINOR_CIV_SCIENTIFIC',NULL,0),
            ('CHILD','LEADER_FREE_CITIES',NULL,0);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        INSERT INTO LeaderTraits VALUES ('LEADER_BARBARIAN','TRAIT_LEADER_BARBARIAN'),
            ('LEADER_FREE_CITIES','TRAIT_LEADER_FREE_CITIES'), ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT'),
            ('LEADER_MINOR_CIV_SCIENTIFIC','MINOR_CIV_SCIENTIFIC_TRAIT');
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE Difficulties(DifficultyType, Name);
        INSERT INTO Difficulties VALUES ('ONE','One'), ('TWO','Two');
        CREATE TABLE AllowedMoves(AllowedMoveType, Value, IsHomeland, IsTactical);
        CREATE TABLE PseudoYields(PseudoYieldType, DefaultValue DEFAULT 0);
        INSERT INTO PseudoYields(PseudoYieldType) VALUES ('PSEUDOYIELD_UNIT_EXPLORER'),
            ('PSEUDOYIELD_UNIT_NAVAL_COMBAT'),('PSEUDOYIELD_UNIT_COMBAT'),
            ('PSEUDOYIELD_NUCLEAR_WEAPON');
        INSERT INTO PseudoYields VALUES ('PSEUDOYIELD_STANDING_ARMY_NUMBER',0.5),
            ('PSEUDOYIELD_STANDING_ARMY_VALUE',0.5),('PSEUDOYIELD_GOVERNOR',2);
        CREATE TABLE AiScoutUses(ScoutUseType);
        INSERT INTO AiScoutUses VALUES ('DEFAULT_LAND_SCOUTS');
        CREATE TABLE UnitPromotionClasses(PromotionClassType, Name);
        INSERT INTO UnitPromotionClasses VALUES ('PROMOTION_CLASS_RECON','Recon');
        CREATE TABLE AiOperationTypes(OperationType, Value);
        INSERT INTO AiOperationTypes(rowid, OperationType, Value) VALUES (3,'ATTACK_BARBARIANS',0),(9,'CITY_ASSAULT',1),
            (10,'OP_ESCORT',2),(11,'OP_SETTLE',3),(12,'OP_DEFENSE',4),(13,'OP_NUCLEAR',5),(14,'NAVAL_SUPERIORITY',6);
        CREATE TABLE AiEvents(EventType);
        INSERT INTO AiEvents VALUES ('AI_EVENT_GAIN_TECH'),('AI_EVENT_GAIN_CIVIC'),('AI_EVENT_UNIT_CAPTURED');
        CREATE TABLE TriggeredBehaviorTrees(TriggerType,TreeName,OperationName,AIEvent,Priority);
        INSERT INTO TriggeredBehaviorTrees VALUES
            ('TRIGGER_TECH_UPGRADE','Upgrade Units',NULL,'AI_EVENT_GAIN_TECH',3),
            ('TRIGGER_CIVIC_UPGRADE','Upgrade Units',NULL,'AI_EVENT_GAIN_CIVIC',3),
            ('TRIGGER_CAPTURE_BARBARIAN','Escort Worker To Camp','Barbarian Builder Capture','AI_EVENT_UNIT_CAPTURED',2);
        CREATE TABLE AiLists(ListType,LeaderType,AgendaType,System,MinDifficulty,MaxDifficulty);
        INSERT INTO AiLists VALUES
            ('TestTriggeredTrees',NULL,'TEST_TRIGGER','TriggeredTrees','TWO',NULL),
            ('BarbarianTriggeredTrees','TRAIT_LEADER_BARBARIAN',NULL,'TriggeredTrees',NULL,NULL),
            ('MinorCivTriggeredTrees','MINOR_CIV_DEFAULT_TRAIT',NULL,'TriggeredTrees',NULL,NULL),
            ('FreeCitiesOperationLimits','TRAIT_LEADER_FREE_CITIES',NULL,'AiOperationTypes',NULL,NULL),
            ('BaseOperationsLimits','MINOR_CIV_DEFAULT_TRAIT',NULL,'AiOperationTypes',NULL,NULL),
            ('MinorCivUnitBuilds','MINOR_CIV_DEFAULT_TRAIT',NULL,'UnitPromotionClasses',NULL,NULL),
            ('Change',NULL,'TEST','AiOperationTypes',NULL,NULL),
            ('War',NULL,'TEST','PerWarOperationTypes','TWO',NULL),
            ('Scouts',NULL,'TEST','AiScoutUses',NULL,NULL),
            ('Recon',NULL,'TEST','UnitPromotionClasses',NULL,NULL);
        CREATE TABLE AiFavoredItems(ListType,Item,Favored DEFAULT 1,Value,StringVal,TooltipString);
        INSERT INTO AiFavoredItems(ListType,Item,Value) VALUES
            ('TestTriggeredTrees','TRIGGER_TECH_UPGRADE',0),
            ('BarbarianTriggeredTrees','TRIGGER_CAPTURE_BARBARIAN',0),
            ('MinorCivTriggeredTrees','TRIGGER_TECH_UPGRADE',0),('MinorCivTriggeredTrees','TRIGGER_CIVIC_UPGRADE',0),
            ('FreeCitiesOperationLimits','CITY_ASSAULT',10),('BaseOperationsLimits','CITY_ASSAULT',1),
            ('BaseOperationsLimits','ATTACK_BARBARIANS',1),('BaseOperationsLimits','NAVAL_SUPERIORITY',1),
            ('BaseOperationsLimits','OP_DEFENSE',1),('BaseOperationsLimits','OP_NUCLEAR',2),
            ('BaseOperationsLimits','OP_SETTLE',1),('MinorCivUnitBuilds','PROMOTION_CLASS_RECON',-100),
            ('Change','CITY_ASSAULT',-2),('War','CITY_ASSAULT',3),('Scouts','DEFAULT_LAND_SCOUTS',25),
            ('Recon','PROMOTION_CLASS_RECON',-25);
        CREATE TABLE Agendas(AgendaType, Description, Name, OperationList);
        INSERT INTO Agendas VALUES ('AGENDA_CHANGE','Change','Change','Replace'),('AGENDA_EMPTY','Empty','Empty',NULL);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
        INSERT INTO AgendaTraits VALUES ('AGENDA_CHANGE','TEST'), ('AGENDA_EMPTY','TEST_TRIGGER');
        CREATE TABLE TargetTypes(TargetType);
        INSERT INTO TargetTypes VALUES ('TARGET_BARBARIAN_CAMP'),('TARGET_ENEMY_COMBAT_DISTRICT'),
            ('TARGET_FRIENDLY_CITY'),('TARGET_SETTLE_LOCATION'),('TARGET_NAVAL_SUPERIORITY'),('TARGET_ALLY_SUPPORT');
        CREATE TABLE AiOperationLists(ListType, BaseList);
        CREATE TABLE AllowedOperations(ListType, OperationDef, RemoveRef);
        INSERT INTO AllowedOperations VALUES
            ('Default_List','Attack Barb Camp',0),('Default_List','Barb Camp Tech Boost',0),
            ('Default_List','Attack Enemy City',0),('Default_List','Wartime Attack Enemy City',0),
            ('Default_List','Attack Walled City',0),('Default_List','Wartime Attack Walled City',0),
            ('Default_List','Civilian Builder Capture',0),('Default_List','Settle New City',0),
            ('Default_List','Nuclear Assault',0),('Default_List','Aid Ally',0),
            ('Default_List','City Defense',0),('Default_List','Naval Superiority',0),
            ('Barbarian Ops','Barbarian Builder Capture',0),
            ('Barbarian Ops','Barbarian Attack',0),('Barbarian Ops','Barbarian City Assault',0),
            ('Free Cities Operations','Free Cities Raid',0),('Replace','Free Cities Raid',1),
            ('Replace','Attack Barb Camp',0);
        CREATE TABLE AiOperationDefs(OperationName, TargetType, TargetParameter, EnemyType, BehaviorTree,
            Priority, MaxTargetDistInRegion, MaxTargetDistInArea, MaxTargetDistInWorld, MaxTargetStrength,
            MaxTargetDefense, MinOddsOfSuccess, SelfStart, MustBeAtWar, MustHaveNukes, MustHaveUnits,
            OperationType, AllowTargetUpdate, TargetLuaScript, ActiveEmergency);
        INSERT INTO AiOperationDefs VALUES
            ('Attack Barb Camp','TARGET_BARBARIAN_CAMP',0,'NONE','Simple Operation Attack',3,-1,25,0,-1,-1,
             0.5,1,0,0,-1,'ATTACK_BARBARIANS',1,NULL,NULL),
            ('Barb Camp Tech Boost','TARGET_BARBARIAN_CAMP',0,'NONE','Simple Operation Attack',3,
             -1,-1,0,-1,-1,0.0,0,0,0,-1,'ATTACK_BARBARIANS',1,NULL,NULL),
            ('Attack Enemy City','TARGET_ENEMY_COMBAT_DISTRICT',0,'WAR','Early City Assault',3,
             -1,30,0,-1,-1,0.5,1,0,0,5,'CITY_ASSAULT',1,NULL,NULL),
            ('Wartime Attack Enemy City','TARGET_ENEMY_COMBAT_DISTRICT',0,'WAR','Early City Assault',3,
             -1,45,-1,-1,-1,0.25,1,1,0,3,'CITY_ASSAULT',1,NULL,NULL),
            ('Attack Walled City','TARGET_ENEMY_COMBAT_DISTRICT',1,'WAR','Siege City Assault',3,
             -1,30,0,-1,-1,0.6,1,0,0,10,'CITY_ASSAULT',1,NULL,NULL),
            ('Wartime Attack Walled City','TARGET_ENEMY_COMBAT_DISTRICT',1,'WAR','Siege City Assault',3,
             -1,45,-1,-1,-1,0.4,1,1,0,6,'CITY_ASSAULT',1,NULL,NULL),
            ('Nuclear Assault','TARGET_ENEMY_COMBAT_DISTRICT',1,'WAR','Nuclear Assault',3,
             -1,-1,0,-1,-1,0.0,1,1,1,-1,'OP_NUCLEAR',1,NULL,NULL),
            ('Aid Ally','TARGET_ALLY_SUPPORT',0,'ALLY','Reinforce Ally',3,
             -1,45,0,-1,-1,0.0,1,0,0,-1,'CITY_ASSAULT',1,NULL,NULL),
            ('City Defense','TARGET_FRIENDLY_CITY',1,'NONE','Simple City Defense',4,
             -1,-1,0,-1,-1,0.0,0,0,0,-1,NULL,1,NULL,NULL),
            ('Civilian Builder Capture','TARGET_FRIENDLY_CITY',0,'NONE','Escort Worker To Camp',1,-1,-1,0,
             -1,-1,0,0,0,0,-1,NULL,1,NULL,NULL),
            ('Settle New City','TARGET_SETTLE_LOCATION',0,'NONE','Settle City Op',4,-1,-1,-1,
             -1,-1,0,0,0,0,-1,'OP_SETTLE',1,NULL,NULL),
            ('Naval Superiority','TARGET_NAVAL_SUPERIORITY',0,'NONE','Naval Superiority Tree',2,-1,-1,-1,
             -1,-1,0,1,0,0,-1,'NAVAL_SUPERIORITY',1,NULL,NULL),
            ('Barbarian Builder Capture','TARGET_BARBARIAN_CAMP',0,'NONE','Escort Worker To Camp',3,-1,-1,0,
             -1,-1,0,0,0,0,-1,NULL,1,NULL,NULL),
            ('Barbarian Attack','TARGET_ENEMY_COMBAT_DISTRICT',0,'NONE','Raid City',3,10,5,0,-1,-1,
             0,0,0,0,-1,NULL,0,NULL,NULL),
            ('Barbarian City Assault','TARGET_ENEMY_COMBAT_DISTRICT',0,'NONE','Barbarian City Attack',4,10,5,0,
             -1,-1,0,0,0,0,-1,NULL,0,NULL,NULL),
            ('Free Cities Raid','TARGET_ENEMY_COMBAT_DISTRICT',0,'WAR','Free Cities Assault',3,-1,-1,0,-1,-1,
             0,0,0,0,-1,'CITY_ASSAULT',1,NULL,NULL);
        CREATE TABLE AiOperationTeams(OperationName, TeamName, MinUnits, MaxUnits, InitialStrengthAdvantage,
            OngoingStrengthAdvantage, SafeRallyPoint, Condition);
        INSERT INTO AiOperationTeams VALUES ('Free Cities Raid','Free Cities Assault Force',1,-1,-40,0,0,NULL),
            ('Attack Barb Camp','Simple Early Attack Force',1,-1,0,0.5,0,NULL),
            ('Barbarian Builder Capture','Barbarian Builder Capture',1,-1,0,0.5,0,NULL),
            ('Naval Superiority','Naval Superiority Force',1,-1,0,3,0,NULL);
        CREATE TABLE OpTeamRequirements(TeamName, AiType, MinNumber, MaxNumber, MinPercentage, MaxPercentage,
            ReconsiderWhilePreparing, AiTypeDependence);
        INSERT INTO OpTeamRequirements VALUES
            ('Free Cities Assault Force','UNITAI_COMBAT',2,6,0,1,0,NULL),
            ('Barbarian Builder Capture','UNITAI_COMBAT',1,NULL,0,1,0,NULL),
            ('Barbarian Builder Capture','UNITTYPE_CIVILIAN',1,1,0,1,0,NULL),
            ('Barbarian Builder Capture','UNITTYPE_NAVAL',NULL,0,0,1,0,NULL),
            ('Naval Superiority Force','UNITTYPE_CIVILIAN_LEADER',NULL,1,0,1,0,NULL),
            ('Naval Superiority Force','UNITTYPE_MELEE',1,NULL,0,1,0,NULL),
            ('Naval Superiority Force','UNITTYPE_NAVAL',NULL,NULL,1,1,0,NULL),
            ('Naval Superiority Force','UNITTYPE_RANGED',0,NULL,0,1,0,NULL),
            ('Simple Early Attack Force','UNITAI_COMBAT',1,10,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_MELEE',1,NULL,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_RANGED',0,3,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_CIVILIAN_LEADER',NULL,1,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_CIVILIAN',NULL,0,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_NAVAL',NULL,0,0,1,0,NULL),
            ('Simple Early Attack Force','UNITTYPE_AIR',NULL,0,0,1,0,NULL);
    )", nullptr, nullptr, nullptr), "seed military catalog");

    auto* priorContext = Globals::ms_pkCurrentContext;
    Initialization::AgendaRules agenda_rules;
    auto world = std::make_unique<Test::ConstructionFixture>();
    auto fixture = std::make_unique<Test::DefinitionContext>(world->game);
    auto& context = fixture->context;
    context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    context.m_pkDefinitions->Initialize(context.GetGameplayDatabase());
    agenda_rules.agendas.resize(GameCore::Definitions::GetAgendaDefinitions().GetCount());
    world->game.agenda_rules = &agenda_rules;
    GameCore::Game::Instance active;
    active.global_ai = &fixture->global_ai;
    auto* priorGame = std::exchange(Globals::ms_pkCurrentGame, &active);
    std::array<Military, 6> controllers;
    std::array<GameCore::AI::Control::Manager, 3> controls;
    std::array<GameCore::AI::BehaviorTree::Manager, 3> trees;
    auto configure = [&](int id, unsigned level, unsigned leader, bool ever) -> GameCore::Player::Instance& {
        auto& slot = world->config.slots[id];
        slot.level = level;
        slot.leader = leader;
        auto& player = world->game.players[id];
        player.game = &world->game;
        player.id = id;
        player.ever_alive = ever;
        player.difficulty = 1;
        player.military_ai = &controllers[id];
        if (id < int(controls.size())) {
            player.ai_control = &controls[id];
            player.behavior_trees = &trees[id];
            trees[id].grants = &world->grants;
        }
        return player;
    };
    check(!controllers[0].NeedsMoreMilitary(), "unbound military has no force demand");
    auto& barb = configure(0, Initialization::barbarian, none, false);
    auto& free = configure(1, Initialization::free_cities, MakeHash("LEADER_FREE_CITIES"), true);
    auto& minor = configure(2, Religion::minor_level, MakeHash("LEADER_MINOR_CIV_GENEVA"), true);
    auto& child = configure(3, Initialization::free_cities, MakeHash("CHILD"), true);
    auto& missing = configure(4, Religion::minor_level, none, true);
    auto& inactive = configure(5, Religion::minor_level, none, false);
    barb.InitializeAiSystems();
    check(!controllers[0].boundTo(barb), "global AI must be initialized");
    fixture->global_ai.Initialize();
    for (auto* player : {&barb, &free, &minor, &child, &missing, &inactive}) player->InitializeAiSystems();

    check(inactive.GetSignals().start_new_turn.GetSubscriptionCount() == 2 &&
          inactive.GetSignals().off_turn_processing.GetSubscriptionCount() == 2 &&
          !inactive.GetSignals().turn_activate.Empty(), "turn subscriptions do not require a personality");
    const auto& raids = controllers[0].allowedOperations();
    check(raids.size() == 3 && raids[0].OpName == "Barbarian Builder Capture" && int(raids[0].Priority) == 3 &&
          raids[1].OpName == "Barbarian Attack" && int(raids[1].Priority) == 3 &&
          raids[2].OpName == "Barbarian City Assault" && int(raids[2].Priority) == 4 &&
          controllers[0].archive().GetID() == UINT32_MAX && controllers[0].archive().header.m_priority == 4,
          "barbarian personality and ordered operation priorities");
    auto& military = controllers[1];
    const auto& ops = military.allowedOperations();
    auto& limits = military.GetAllowedOperationTypes();
    check(military.archive().GetID() == 0x370001 && military.archive().header.m_priority == 4 &&
          ops.size() == 1 && ops[0].OpName == "Free Cities Raid" && ops[0].OpType == 1 &&
          ops[0].Teams.size() == 1 && int(ops[0].Priority) == 3 && limits.size() == 7 &&
          limits[0] == 0 && limits[1] == 10 && military.perWarLimits()[1] == 0, "Free Cities raid and limits");
    check(controllers[3].allowedOperations().size() == 1 &&
          controllers[3].allowedOperations()[0].OpName == "Free Cities Raid", "inherited operation list");
    check(controllers[2].allowedOperations().size() == 12 &&
          controllers[2].allowedOperations()[0].OpName == "Attack Barb Camp" &&
          controllers[2].GetAllowedOperationTypes()[1] == 1 &&
          controllers[2].GetUnitPreference(GameCore::UnitPromotionClassTypes{0}).raw == 0,
          "minor uses default list with inherited trait limits and recon suppression");
    check(controllers[4].allowedOperations().size() == 12 && controllers[4].GetAllowedOperationTypes().size() == 7 &&
          controllers[4].GetAllowedOperationTypes()[1] == 0 && controllers[4].GetScoutUses().size() == 1 &&
          controllers[4].GetUnitPreference(GameCore::UnitPromotionClassTypes{0}).raw == 0 &&
          controllers[5].allowedOperations().empty() && controllers[5].GetAllowedOperationTypes().empty(),
          "missing leader resets arrays while inactive slot skips lists");
    evaluate_operations(*world, controllers, controls, trees, fixture->global_ai);
    military.AddPlayerAgenda(GameCore::AgendaTypes{-1});
    free.InitializeAgenda(1);
    check(ops.size() == 1 && ops[0].OpName == "Free Cities Raid" && limits[1] == 10, "no operation overlay");
    check(free.AddAgenda(0, 1) && !free.AddAgenda(0, 1), "agenda insertion and duplicate rejection");
    check(ops.size() == 1 && ops[0].OpName == "Attack Barb Camp" && limits[1] == 8 &&
          military.perWarLimits()[1] == 3 && military.GetScoutUses()[0].raw == 64 &&
          military.GetUnitPreference(GameCore::UnitPromotionClassTypes{0}).raw == 192 &&
          controllers[3].GetAllowedOperationTypes()[1] == 10 && raids.size() == 3, "per-player agenda changes");
    child.difficulty = 0;
    child.InitializeAgenda(0);
    check(controllers[3].perWarLimits()[1] == 0 && controllers[3].GetAllowedOperationTypes()[1] == 8,
          "agenda handicap gate is per player and per handler");
    using GameCore::AI::MilitaryTest;
    auto& conquest = world->game.GetSignals().city_conquered;
    military.Uninitialize();
    conquest.Emit(1, &world->city);
    check(MilitaryTest::Losses(military).empty(), "detached military ignores conquest");
    check(free.GetSignals().start_new_turn.GetSubscriptionCount() == 1 &&
          free.GetSignals().off_turn_processing.GetSubscriptionCount() == 1 && free.GetSignals().turn_activate.Empty(),
          "military teardown preserves the independent player AI component");
    military.Initialize(&free);
    MilitaryTest::ClearLossDirty(military);
    conquest.Emit(2, &world->city);
    check(!military.archive().variables[8].dirty, "a foreign conquest leaves the loss history clean");
    world->processor.turn = 41;
    conquest.Emit(1, &world->city);
    conquest.Emit(1, &world->city);
    world->processor.turn = 42;
    conquest.Emit(1, &world->city);
    check(military.archive().variables[8].dirty && MilitaryTest::Losses(military) == std::vector<int>{41, 41, 42},
          "one listener records every city lost by its owner, including repeated turns");
    check(ops.size() == 1 && ops[0].OpName == "Free Cities Raid" && limits[1] == 10 &&
          military.GetScoutUses()[0].raw == 0 && world->gameplay.GetCallCount() == 0, "reset without RNG");
    controllers[5].Uninitialize();
    world->config.slots[5].level = Initialization::major;
    inactive.InitializeAiSystems();
    check(!inactive.GetSignals().start_new_turn.GetSubscriptionCount() &&
          !inactive.GetSignals().off_turn_processing.GetSubscriptionCount() &&
          inactive.GetSignals().turn_activate.Empty(), "major military orders remain external");
    fixture->global_ai.Uninitialize();
    free.InitializeAgenda(0);
    check(limits[1] == 10, "no agenda dispatch after global teardown");
    Globals::ms_pkCurrentGame = priorGame;
    Globals::ms_pkCurrentContext = priorContext;
}

void operation_definitions() {
    using namespace GameCore::AI::Operation;
    using GameCore::Utilities::MakeHash;
    sqlite3* raw = nullptr;
    check(!sqlite3_open(":memory:", &raw), "open operation catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto execute = [&](const char* sql) {
        check(!sqlite3_exec(raw, sql, nullptr, nullptr, nullptr), sql);
    };
    // Synthetic base and agenda lists exercise the XP2 joins and row order.
    execute(R"(
        CREATE TABLE TypeProperties(Type, Name, Value);
        CREATE TABLE TargetTypes(TargetType);
        INSERT INTO TargetTypes VALUES ('TARGET_BARBARIAN_CAMP'), ('TARGET_ENEMY_COMBAT_DISTRICT');
        CREATE TABLE AiOperationLists(ListType, BaseList);
        CREATE TABLE AllowedOperations(ListType, OperationDef, RemoveRef);
        CREATE TABLE AiOperationTypes(OperationType, Value);
        CREATE TABLE AiOperationDefs(OperationName, TargetType, BehaviorTree, Priority, MaxTargetDistInRegion,
            MaxTargetDistInArea, MaxTargetDistInWorld, MaxTargetStrength, MaxTargetDefense, MinOddsOfSuccess,
            SelfStart, OperationType, TargetParameter, AllowTargetUpdate, MustBeAtWar, MustHaveNukes,
            MustHaveUnits, EnemyType, TargetLuaScript, ActiveEmergency);
        CREATE TABLE AiOperationTeams(OperationName, TeamName, MinUnits, MaxUnits, InitialStrengthAdvantage,
            OngoingStrengthAdvantage, SafeRallyPoint, Condition);
        CREATE TABLE OpTeamRequirements(TeamName, AiType, MinNumber, MaxNumber, MinPercentage, MaxPercentage,
            ReconsiderWhilePreparing, AiTypeDependence);
        INSERT INTO AiOperationTypes VALUES ('ASSAULT', 7);
        INSERT INTO AiOperationDefs VALUES
            ('Barbarian Attack','TARGET_ENEMY_COMBAT_DISTRICT','Raid City',3,-1,8,11,30,40,0.35,
             1,'ASSAULT',-4,0,1,1,6,'enemy','script','emergency'),
            ('Barbarian Builder Capture','TARGET_BARBARIAN_CAMP','Escort Worker To Camp',4,-1,-1,0,0,0,0,
             0,NULL,0,1,0,0,0,NULL,NULL,NULL),
            ('Late','TARGET_LATE','Late Tree',1,0,0,0,0,0,0,0,'UNKNOWN',0,1,0,0,0,NULL,NULL,NULL);
        INSERT INTO AiOperationLists VALUES ('Barbarian Ops','Base'), ('Agenda','Remove');
        INSERT INTO AllowedOperations VALUES
            ('Base','Barbarian Builder Capture',0), ('Base','Barbarian Attack',0),
            ('Barbarian Ops','Barbarian Builder Capture',0), ('Barbarian Ops','Barbarian Builder Capture',1),
            ('Barbarian Ops','Late',0), ('Barbarian Ops','Missing',0),
            ('Remove','Barbarian Builder Capture',1), ('Agenda','Barbarian Builder Capture',1),
            ('Agenda','Late',0);
        INSERT INTO AiOperationTeams VALUES
            ('Barbarian Attack','Barbarian Raid',1,4,-1,0.625,1,'READY'),
            ('Barbarian Attack','Support',0,2,1,1,0,NULL),
            ('Barbarian Builder Capture','Escort',1,1,0,0.5,0,NULL);
        INSERT INTO OpTeamRequirements VALUES
            ('Barbarian Raid','UNITAI_COMBAT',1,NULL,0.1,1,1,'UNITTYPE_NAVAL'),
            ('Barbarian Raid','UNITTYPE_NAVAL',NULL,0,0,0.4,0,NULL),
            ('Escort','UNITTYPE_CIVILIAN',1,1,0,1,0,NULL);
    )");
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto fixture = std::make_unique<Test::DefinitionContext>();
    auto& context = fixture->context;
    context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    context.m_pkDefinitions->Initialize(context.GetGameplayDatabase());

    OperationDefList list;
    check(!Operation::InitializeDefinitionList("Empty", list) && !list.capacity(), "empty operation list");
    check(Operation::InitializeDefinitionList("Barbarian Ops", list) == 2 && list.capacity() == 6,
          "reserve all references, load base first, skip missing joins and remove first duplicate");
    const auto& raid = list[0];
    check(raid.OpName == "Barbarian Attack" && raid.NameHash == int(MakeHash("Barbarian Attack")) &&
          int(raid.TargetType) == 1 && raid.BehaviorTreeName == "Raid City" && int(raid.Priority) == 3 &&
          raid.MaxDistInRegion == -1 && raid.MaxDistInArea == 8 && raid.MaxDistInWorld == 11 &&
          raid.MaxTargetStrength == 30 && raid.MaxTargetDefense == 40 && raid.MinOddsOfSuccess == 0.35f &&
          raid.SelfStart && raid.OpType == 7 && raid.TargetParameter == -4 && !raid.UpdateTeamPoints &&
          raid.MustBeAtWar && raid.MustHaveNukes && raid.MustHaveMinUnits == 6 && raid.EnemyType == "enemy" &&
          raid.TargetLuaScript == "script" && raid.ActiveEmergency == "emergency", "all raid fields after erase");
    check(list[1].OpType == -1 && list[1].EnemyType.empty() && list[1].UpdateTeamPoints &&
          list[1].Teams.size() == 1 && list[1].Teams[0].Requirements.size() == 1 &&
          list[1].Teams[0].Requirements[0].UnitTagHash == int(MakeHash("UNITTYPE_CIVILIAN")),
          "nullable operation type and repeated team query");
    check(raid.Teams.size() == 2 && raid.Teams[1].ConditionHash == UINT32_MAX &&
          raid.Teams[1].Requirements.empty(), "empty support team");
    const auto& team = raid.Teams[0];
    check(team.MinUnits == 1 && team.MaxUnits == 4 && team.StrengthAdvantage == -1 &&
          team.OngoingStrengthAdvantage == 0.625f && team.SafeRallyPoint && team.ConditionHash == MakeHash("READY") &&
          team.Requirements.size() == 2, "team fields");
    const auto& combat = team.Requirements[0];
    const auto& naval = team.Requirements[1];
    check(combat.UnitTagHash == int(MakeHash("UNITAI_COMBAT")) && combat.UnitRequirementHash == naval.UnitTagHash &&
          combat.MinUnits == 1 && combat.MaxUnits == -1 && combat.MinPercentage == 0.1f &&
          combat.MaxPercentage == 1 && combat.ReconsiderUntilReady && naval.UnitRequirementHash == -1 &&
          naval.MinUnits == -1 && naval.MaxUnits == 0 && naval.MaxPercentage == 0.4f && !naval.ReconsiderUntilReady,
          "nullable limits, dependencies and percentages");

    OperationDef copy(raid);
    check(copy.EnemyType.empty() && copy.TargetLuaScript.empty() && copy.ActiveEmergency.empty() &&
          copy.SelfStart && copy.Teams[0].Requirements.data() != team.Requirements.data(), "XP2 copy constructor");
    OperationDef fresh("new", 42, GameCore::AI::AiTargetType{9}, "tree");
    check(fresh.OpName == "new" && fresh.NameHash == 42 && fresh.BehaviorTreeName == "tree" &&
          int(fresh.TargetType) == 9 && fresh.OpType == -1 && fresh.UpdateTeamPoints && int(fresh.Priority) == 3 &&
          fresh.Teams.empty() && !fresh.SelfStart && !fresh.MinOddsOfSuccess, "named operation defaults");

    execute("INSERT INTO TargetTypes VALUES ('TARGET_LATE'); DELETE FROM AiOperationTeams WHERE TeamName='Support';");
    check(Operation::ModifyDefinitionList("Agenda", list) == 2 && list.capacity() == 9 &&
          list[0].OpName == "Barbarian Attack" && list[0].EnemyType.empty() && list[0].Teams.size() == 1 &&
          list[1].OpName == "Late" && int(list[1].TargetType) == -1 && list[1].OpType == -1 && list[1].Teams.empty(),
          "recursive modification relocates definitions, refreshes teams and handles unindexed target");
    execute("DROP TABLE OpTeamRequirements; DELETE FROM AiOperationTeams;");
    check(Operation::ModifyDefinitionList("Empty", list) == 2 && list[0].Teams.size() == 1,
          "failed requirement query preserves teams");
    check(!Operation::InitializeDefinitionList("Empty", list) && !list.size(), "reinitialize clears definitions");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void operations() {
    Fixture f;
    auto& t = f.tribe();
    auto& m = f.m;
    t.raid_score = 3;
    t.ResetRaidScore();
    check(!t.raid_score, "reset score");
    t.raid_score = 7;
    TribeOperation op;
    op.tree = 41;
    TribeTarget target{{3,2},1,5};
    int starts = 0, reports = 0;
    m.types[0].attack_operation = 2;
    m.names[0].raid_operation = 8;
    m.start = [&](auto operation, auto location, bool request) {
        check(request && location == target.location && operation == (starts == 0 ? 8 : 2),
              "operation selection");
        ++starts;
        return &op;
    };
    m.assign = [&](auto id, auto& tribe, auto& city) {
        check(op.rally == tribe.camp && op.target == city.location && city.handicap == 5, "trigger data");
        return id;
    };
    m.operation_started = [&](bool attack, int, auto&) {
        check(!t.raid_score && attack == (reports == 1), "operation signal");
        ++reports;
    };
    check(t.StartRaidingBehaviorTree(m,target) && t.raiding_tree == 41 && op.enemy == -1 &&
          !t.StartCityAttackBehaviorTree(m,target), "mutually exclusive trees");
    t.raiding_tree = none;
    op.tree = 40;
    check(t.StartCityAttackBehaviorTree(m,target) && t.attack_tree == none &&
          op.enemy == 1 && reports == 2, "missing tree still starts operation");
    t.raided = {{1,3},{1,5}};
    t.scouted = {{1,1}};
    m.types[0].attack_boldness = 1;
    m.city = [&](TribeCity key) -> std::optional<TribeTarget> {
        if (key.id == 5) return std::nullopt;
        return target;
    };
    t.OnTurnActivate(m, f.rng);
    check(t.raided.size() == 2 && starts == 2, "attack threshold suppresses lower priority raid");
    t.boldness = 1;
    t.OnTurnActivate(m, f.rng);
    check(t.raided.size() == 1 && t.raided[0].id == 3, "missing last target discarded");
    m.start = [](auto, auto, bool) { return nullptr; };
    t.OnTurnActivate(m, f.rng);
    check(t.raided.size() == 1 && t.scouted.size() == 1, "failed operation preserves target");
}

void evaluation() {
    Fixture f;
    auto& m = f.m;
    auto index = [&](int x) { return f.map.GetPlotIndex(x,4); };
    int plot = index(6);
    m.improvement = 0;
    m.min_city = 2;
    m.min_camp = 3;
    m.extra_distance = 1;
    m.plots[plot].can_have_camp = true;
    m.plots[plot].region = 3;
    m.plots[plot].area_size = 11;
    m.plots[index(7)] = m.plots[plot];
    m.plots[0].region = 1;
    m.plots[0].area_size = 10;
    m.InitializeCampEvaluators(std::array{1,3});
    check(m.regions.size() == 1 && m.regions[0].sites.size() == 2, "region or area above ten");
    GameCore::Barbarian::CampLocationEvaluation site;
    using Evaluation = GameCore::Barbarian::CampLocationEvaluation;
    Evaluation source{{7, 4}, GameCore::FixedPoint::FromRaw(513)};
    Evaluation moved(std::move(source)), copy;
    check(moved.Location == PlotCoord{7, 4} && moved.Score.GetRaw() == 513 &&
          source.Location == moved.Location && source.Score == moved.Score, "move retains both coordinate words and Q8 bits");
    check(site < moved && !(site < site) && &(copy = moved) == &copy && copy.Location == moved.Location &&
          copy.Score == moved.Score && &(site = std::move(copy)) == &site &&
          site.Location == moved.Location && site.Score == moved.Score, "Q8 ordering and assignments");
    site = {};
    m.regions[0].Execute(m);
    const auto& sites = m.regions[0].sites;
    check(m.regions[0].complete && m.regions[0].has_location && sites[0].Location == PlotCoord{6, 4} &&
          sites[1].Location == PlotCoord{7, 4} && sites[0].Score.IsZero() && sites[1].Score.IsZero() && !f.rng.calls,
          "stable ties preserve map order without a draw");
    m.plots[plot].visible = true;
    check(!m.EvaluateCampLocation(plot,site) && site.Location == f.map.GetPlotXY(plot) && site.Score.GetRaw() == -256,
          "visibility rejection");
    m.plots[plot].visible = false;
    PlotYield::DistrictState district{0};
    f.world.plots[index(8)].district = &district;
    f.world.plots[index(8)].owner = 0;
    m.alive_majors.push_back({0,f.t1,f.c1,true,2});
    check(!m.EvaluateCampLocation(plot,site), "extra distance for human below prince");
    m.alive_majors.front().handicap = 3;
    check(m.EvaluateCampLocation(plot,site) && site.Score.GetRaw() == 512, "city distance equality allowed");
    f.world.plots[index(3)].improvement = 0;
    check(!m.EvaluateCampLocation(plot,site), "camp distance equality rejected");
    f.world.plots[index(3)].improvement = -1;
    m.previous_camps = {GameCore::Barbarian::CampLocation{}, GameCore::Barbarian::CampLocation{index(1)}, GameCore::Barbarian::CampLocation{index(2)}};
    check(m.GetPreviousCampDistanceFromPlot(plot) == 4, "nearest historic camp");
    for (int x : {0,9,10}) m.tribes.emplace_back().camp = {x,4};
    check(m.EvaluateCampLocation(plot,site) && site.Score.GetRaw() == (4+3+4+2)*256,
        "two nearest tribe slots, history and major city");
    check(m.IsCoastalPlot(plot), "small area shortcut");
    m.plots[plot].area_size = 15;
    m.plots[plot].coastal_land = true;
    int water = 0;
    f.map.IterateRing(6,4,1,[&](const GameCore::Map::IInstance::Plot* neighbor) {
        if (++water <= 4) {
            f.world.plots[neighbor->index].terrain = 1;
            m.plots[neighbor->index].lake = true;
        }
    });
    check(!m.IsCoastalPlot(plot), "lakes alone insufficient");
    for (auto& p : m.plots) p.lake = false;
    check(m.IsCoastalPlot(plot), "four passable water plots including sea");
}

void names() {
    Fixture f;
    auto& m = f.m;
    m.names = {{0},{0}};
    m.types[0].names = {0,1};
    f.tribe();
    check(m.FindTribeOfType(0,false,f.rng) == 1, "unused names first");
    m.tribes.emplace_back().name = 1;
    check(m.FindTribeOfType(0,false,f.rng) == 1, "retired names second");
    m.tribes[1].alive = true;
    check(m.FindTribeOfType(0,false,f.rng) == -1 && f.rng.calls == 2, "no double use");
    check(m.FindTribeOfType(0,true,f.rng) == 1 && f.rng.calls == 3, "active name fallback");
    m.improvement = 0;
    m.OnImprovementCreated(0,1,f.rng);
    check(m.num_camps == 0, "ignore other improvements");
    GameCore::Barbarian::ClansManager clans{};
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto context = std::make_unique<Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::BarbarianTribeCollection&>(
        GameCore::Definitions::GetBarbarianTribeDefinitions());
    rows.push_back(std::make_unique<GameCore::Definition::BarbarianTribe>());
    clans.manager = &m;
    m.clans = &clans;
    m.set_improvement = [&](int i, int type, int owner) {
        check(m.ignore_improvement && type == -1 && owner == -1, "failed name cleans up camp");
        m.OnImprovementCreated(i,0,f.rng);
        return true;
    };
    m.OnImprovementCreated(0,0,f.rng);
    check(!m.ignore_improvement && !m.num_camps && f.rng.calls == 4,
          "exhausted names skip probes, roll the empty vector and restore the guard");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
    m.clans = nullptr;
    m.OnImprovementCreated(0,0,f.rng);
    check(m.num_camps == 1 && m.total_camps_placed == 1 && m.tribes.back().index == 2 &&
          m.previous_camps == std::vector{GameCore::Barbarian::CampLocation{0}} && f.created.size() == 2, "camp creates defender and scout");
}

void camps() {
    Fixture f;
    auto& m = f.m;
    m.improvement = 0;
    m.desired_camps = 2;
    m.min_camp = 2;
    m.first_percent = 49;
    m.boldness_per_turn = 7;
    m.create_initial_units = false;
    for (int i : {0,1,2,3}) {
        m.plots[i].region = i == 0 ? 0 : 1;
        m.plots[i].area_size = 11;
        m.plots[i].can_have_camp = true;
    }
    m.InitializeCampEvaluators(std::array{0,1});
    m.CreateCamps(f.rng);
    check(!f.rng.calls && m.regions[0].complete, "first placement floors fraction");
    m.first_percent = 100;
    for (auto& p : m.plots) p.visible_to_major = true;
    m.CreateCamps(f.rng);
    check(!f.rng.calls, "all land visible to majors");
    for (auto& p : m.plots) p.visible_to_major = false;
    std::vector<int> events;
    m.tribe_created = [&](auto& t) {
        check(t.local_food > 0 && !t.boldness && f.owned.acquired[0], "tribe after tech, before tick");
        events.push_back(1);
    };
    m.alive_majors.push_back({1,f.t1,f.c1,false,3,[](PlotCoord) { return true; }});
    m.notify = [&](int owner, PlotCoord location) {
        check(owner == 1 && location == m.tribes.back().camp, "notification after placement");
        events.push_back(2);
    };
    f.knowledge.free_techs = {true};
    f.rng.Initialize(1);
    m.DoTurnActivate(4,true,f.rng);
    // 1/4 picks region 1, then 1/3 picks plot 2. Draw a name. The next
    // region's sole plot is at distance 2 and costs both draws despite rejection.
    check(m.num_camps == 1 && m.previous_camps == std::vector{GameCore::Barbarian::CampLocation{2}} &&
          m.tribes[0].boldness == 7 && events == std::vector{1,2} &&
          f.rng.calls == 5 && f.rng.seed == 4182499122u,
          "weighted region, stable site, name draw, no reroll for nearby plot, immediate activation");
    m.CreateCamps(f.rng);
    check(f.rng.calls == 5, "no eligible site remaining");
    m.plots[12].region = 2;
    m.plots[12].area_size = 11;
    m.plots[12].can_have_camp = true;
    m.InitializeCampEvaluators(std::array{2});
    m.first_percent = 0;
    m.CreateCamps(f.rng);
    check(f.rng.calls == 8 && m.num_camps == 2 && m.previous_camps.back().GetPlotIndex() == 12, "later single attempt");
    m.CreateCamps(f.rng);
    check(f.rng.calls == 8, "desired cap");
}

} // namespace

int main() try {
    component_constructors();
    component_and_state();
    placement_visitors();
    external_spawns();
    external_city_orders();
    free_signals();
    free_reset();
    tribe_reset();
    barbarian_signals();
    clan_lifetime();
    clan_signals();
    barbarian_events();
    initialization_and_transfer();
    controller_lifetime();
    control_turn();
    control();
    acquisition();
    free_units();
    repairs();
    units();
    tribe_turn();
    clan_technology();
    clans();
    operation_definitions();
    military_lists();
    operations();
    evaluation();
    names();
    camps();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}



// XP2 test 0x2833270 CampLocation::toString

// XP2 test 0x2831f50 CampLocationEvaluation::toString

// XP2 test 0x26376a0 ClansManager::InitializeLogging
// XP2 test 0x2638560 ClansManager::LogStats
// XP2 test 0x263c5c0 ClansManager::LogEvent
// XP2 test 0x263c7a0 ClansManager::toString

// XP2 test 0x2825470 Instance::toString
// XP2 test 0x2829cf0 ClanPlayerStats::toString


// XP2 test 0x294bc20 Instance::toString
