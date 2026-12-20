#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameplayNotificationFixture.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void test_allowance() {
    Identity::Context context;
    GameCore::Game::HeroesManager m{context};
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
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    City local{3, 0}, foreign{3, 0}, capital{3, 0};
    GameCore::City::CulturalIdentity a{local, 0, {2, 12}, 0}, b{foreign, 1, {43, 12}, 1},
                               c{capital, 1, {1, 12}, 1};
    GameCore::Player::CulturalIdentity owners[]{{1}, {0}};
    const GameCore::City::CulturalIdentity* cities[]{&a, &b, &c};
    Identity::Context ctx{.map=&map, .alive=owners, .cities=cities};
    GameCore::Game::HeroesManager m{ctx};
    m.enabled = true;
    m.cities = {{0, {&a}}, {1, {&b, &c}}};
    Simulation::Movement::Unit unit{};
    Combat::MeleeUnit health{};
    SkipTurn::Operations operations{};
    TurnUnit state{unit, health, operations};
    state.location = {0, 12};
    state.hero_class = 3;
    Heroes::Hero hero{&state, m};
    Heroes::Hero{nullptr, m}.DoEndTurn();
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
    health.ChangeCombatStrengthModifier(1);
    health.ChangeRangedStrengthModifier(-3);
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
struct Fixture : Test::ConstructionFixture {
    CityTransfer::World transfer{cities};
    Components::Context context;
    Components::Game parent{context, {}};
    std::unique_ptr<GameCore::Game::HeroesManager> manager = GameCore::Game::HeroesManager::CreateComponent(transfer.pressure);
    GameCore::Game::HeroesManager& m = *manager;
    PlayerEffects::Grants projects{game.players[0]}, other_projects{game.players[1]};
    GameCore::Player::Congress congress{};
    std::array<Stats::UnitDefinition, 4> definitions{};
    GameCore::Player::Stats stats{grants.State(0).treasury, congress, {}, {}, definitions};
    GameCore::Player::Stats other_stats{grants.State(1).treasury, congress, {}, {}, definitions};
    GameCore::Player::Heroes& owner = m.players.try_emplace(0, m, 0, projects, stats).first->second;
    GameCore::Player::Heroes& other_player = m.players.try_emplace(1, m, 1, other_projects, other_stats).first->second;
    GameCore::City::Instance& rival = cities.players[1].cities.try_emplace(45, WorkerCityID{1, 45},
        grants.State(1).religion).first->second;
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, 4> units{};
    UnitTraining training{units, costs, &city.city};
    CityTraining creation{grants, stats, 0, 42, city.GetLocation()};
    std::array<BuildingDefinition, 2> buildings{};
    BuildingProduction production{buildings};
    PlayerBuildingProduction replacements{};
    Relics::Rules slots{};
    Relics::Culture works{gameplay, slots};

    Fixture() {
        config.eras = {{100, 3}, {101, 0}, {102, 2}, {103, 2}};
        game.lists.majors = {1, 0};
        game.lists.minors = {2};
        for (int id : game.lists.majors) {
            game.players[id].id = id;
            config.slots[id] = {3, 1, 2, Initialization::major};
            processor.players[id].valid = true;
            game.players[id].allowed_projects.resize(5);
            game.players[id].encountered_units.resize(4);
        }
        game.players[0].city_order = {42};
        game.players[1].city_order = {45};
        projects.city = [&](Id id) -> GameCore::City::BuildQueue& { return cities.players.at(0).cities.at(id).queue; };
        other_projects.city = [&](Id id) -> GameCore::City::BuildQueue& { return cities.players.at(1).cities.at(id).queue; };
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
            m.classes[i] = {.unit=i, .project=i};
        }
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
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
        queue.projects_q8.resize(5);
        rival.queue.projects_q8.resize(5);
        cities.plots[map.GetPlotIndex(city.GetLocation())].purchased = city.key;
        gameplay.Initialize(1);
        cities.yield_rules = &yields;
        m.Initialize(&parent);
        owner.Initialize(game.players[0]);
        other_player.Initialize(game.players[1]);
    }
};

void test_placement() {
    Fixture f;
    auto& registry = f.parent;
    GameCore::Game::Instance active;
    active.components = f.game.components = &registry;
    struct Restore {
        GameCore::Game::Instance* saved = GameCore::Context::Globals::GetGame();
        ~Restore() { GameCore::Context::Globals::ms_pkCurrentGame = saved; }
    } restore;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    registry.heroes_index = registry.GetComponentCount();
    registry.AddComponent(std::move(f.manager), "HeroesManager");
    const auto& manager = GameCore::Game::HeroesManager::Get();
    check(&manager == &f.m && !manager.IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes(0)) &&
          !manager.IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes(-1)), "registered manager and constant placement gate");
    f.m.enabled = false;
    check(!manager.IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes(1)), "placement does not depend on mode");
    f.m.enabled = true;
    f.grants.State(0).build_units = {0, 1, 2, 3};
    check(!f.queue.CanTrain(0, 0, false, false, true), "unclaimed hero hidden even in preview");
    f.m.SetHeroClaimPlayer(0, 0);
    f.city.gold.SetUnitFaithPurchaseEnabled(0, true);
    check(!f.queue.CanTrain(0, 0, false, false, true), "claim requires the matching city property");
    f.city.properties[0x64a77ab9].Set(0);
    check(f.queue.CanTrain(0, 0, false, false, true), "claimed hero shown in preview");
    f.city.gold.SetUnitFaithPurchaseEnabled(0, false);
    check(!f.queue.CanTrain(0, 0, false, false, true), "faith permission required even in preview");

    // An invalid component index makes an unintended lookup observable.
    ++registry.heroes_index;
    f.units[0].tracks_religion = true;
    check(f.city.gold.CanPlaceUnit(GameCore::UnitTypes(0)), "religious purchase bypasses hero lookup");
    f.units[0].tracks_religion = false;
    bool rejected = false;
    try { (void)f.city.gold.CanPlaceUnit(GameCore::UnitTypes(0)); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && !f.gameplay.calls, "ordinary placement resolves the active hero component without RNG");
    f.units[0].tracks_religion = true;
    f.training.city_religion = &f.city.faith;
    f.city.faith.majority = 1;
    rejected = false;
    try { (void)f.creation.CreateUnit(&f.training, nullptr, 0, f.city.GetLocation(), 0, false); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && f.grants.State(0).units.empty() && !f.gameplay.calls,
          "creation checks the hero manager even after finding a religion, before allocation");
    f.game.components = nullptr;
    registry.live.clear();
    check(!f.grants.hero_manager && f.game.GetSignals().game_started.Empty(),
          "destroying a live manager unbinds the roster and game-start listener");
}

void test_construction() {
    Fixture f;
    auto manager = GameCore::Game::HeroesManager::CreateComponent(f.transfer.pressure);
    check(manager->world == nullptr && manager->archive_id == UINT32_MAX &&
          manager->handles.empty() && manager->claimants.empty() && manager->valid.empty() &&
          manager->low_lifespan_threshold == 10 &&
          manager->goody_hut == GameCore::Utilities::MakeHash("IMPROVEMENT_GOODY_HUT"),
          "constructor precedes rule-dependent reset");
    f.m.players.erase(0);
    f.m.Uninitialize();
    auto& p = manager->players.try_emplace(0, *manager, 0, f.projects, f.stats).first->second;
    check(&f.game.players[0].GetHeroes() == &p && p.m_pkParent == &f.game.players[0] && p.discovery_project == -1 &&
          p.archive_id == UINT32_MAX && p.handles.empty() && !p.hut_chance &&
          p.discovered.empty() && p.influence_chance.empty() && p.suzerain_count.empty() &&
          p.claims.empty() && p.order.empty(), "player constructor leaves vectors empty");
    manager->classes[0].unit = 0;
    manager->enabled = true;
    manager->world = &f.transfer;
    manager->Initialize(nullptr);
    check(!manager->GetParent() && !manager->EditParent() && manager->handles.empty() &&
          !manager->CreateHero(0, 0, f.city.GetLocation(), 0) && !f.city.properties.contains(0x64a77ab9),
          "a missing game parent prevents subscriptions and claims");
    manager->Initialize(&f.parent);
    check(manager->GetParent() == &f.parent && manager->EditParent() == &f.parent,
          "game component accessors borrow the initialized parent");
    p.Initialize(f.game.players[0]);
    check(p.influence_chance.size() == 64 && p.handles.size() == 4, "player initialized separately");
    manager->players.clear();
    f.game.GetSignals().player_initialized.Emit(&f.game.players[0]);
    manager->Uninitialize();
    manager.reset();
    check(!f.grants.hero_manager && !f.gameplay.calls, "unbound before deletion");

    GameCore::Unit::Hero child;
    check(!child.GetUnit() && !child.IsHero() &&
          child.GetOriginCityID() == ComponentID{PlayerTypes(-1), UINT32_MAX, ComponentID::CITY}, "unbound unit hero");
    auto& unit = *f.grants.State(0).CreateAt(3);
    const auto& view = unit.GetHero();
    check(!view.IsHero() && view.GetUnit() == &unit, "initial roster binding");
    auto& field = unit.BindArchiveFields().variables.back();
    check(field.value == &view && !field.dirty, "reading does not edit hero");
    check(&unit.EditHero() == &view && field.dirty, "edit marks the same field");
    child.Initialize(unit);
    child.Set(2, f.m);
    child.SetOriginCityID(f.city.GetComponentID());
    const GameCore::Unit::Hero copy(child);
    GameCore::Unit::Hero assigned;
    check(&(assigned = view) == &assigned && assigned.GetUnit() == &unit, "copy assignment returns destination");
    child.Reset();
    check(assigned.IsHero() && assigned.GetOriginCityID() == f.city.GetComponentID(),
          "assignment snapshots roster fields");
    auto& dest = unit.EditHero();
    check(&(dest = std::move(assigned)) == &dest && dest.GetClass() == 2 && unit.health.hero &&
          unit.hero_origin == f.city.GetComponentID() && assigned.GetClass() == 2, "move into roster");
    dest = dest;
    check(dest.GetClass() == 2 && dest.GetUnit() == &unit, "hero self assignment");
    dest = GameCore::Unit::Hero{};
    check(!dest.GetUnit() && !dest.IsHero(), "clear parent and class by assignment");
    dest.Initialize(unit);
    const auto clone = unit;
    check(clone.GetHero().GetUnit() == &clone && &clone.GetHero() != &view, "copied slot has its own binding");
    check(copy.GetUnit() == &unit && copy.GetClass() == 2 && copy.IsHero() &&
          copy.GetOriginCityID() == f.city.GetComponentID() && !child.IsHero() &&
          !unit.health.hero && !unit.hero_origin.IsValid(), "copy retains parent and owns class and city");
}

void test_event_listeners() {
    Fixture f;
    auto& m = f.m;
    auto& signals = f.game.GetSignals();
    auto& unit = *f.grants.State(1).CreateAt(2);
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Game::Archaeology archaeology{harvest, f.works, 7};
    m.archaeology = &archaeology;
    Archaeology::GreatWorks works;
    archaeology.work_definitions = &works;
    f.works.objects.emplace().hero = 9;
    GameCore::Definition::GreatWorkObjectType object;
    auto work = std::make_unique<GameCore::Definition::GreatWork>();
    work->m_GreatWorkTypeHash = 0xdeadbeef;
    work->m_GreatWorkObjectReference = &object;
    works.m_Definitions.push_back(std::move(work));
    std::vector<int> logged;
    m.artifact_log = [&](int hero, int owner, int index) {
        check(owner == 1 && index == 0, "artifact log uses extracting player and work");
        logged.push_back(hero);
    };
    object.m_CollectionIndex = 7;
    m.OnArtifactExtracted(&unit, f.p, 0);
    object.m_CollectionIndex = 9;
    m.OnArtifactExtracted(&unit, nullptr, -1);
    signals.artifact_extracted.Emit(&unit, nullptr, 0);
    m.classes[1].artifact_hash = m.classes[3].artifact_hash = 0xdeadbeef;
    signals.artifact_extracted.Emit(&unit, f.p, 0);
    check(logged == std::vector<int>{-1, 1}, "unknown hero logs sentinel, first match wins");

    auto& owner = f.grants.State(0);
    Simulation::Religion::FaithInputs inputs{f.faith};
    CityPurchase purchase{f.queue, 42, owner.treasury, owner.religion, inputs, f};
    m.purchases[{0,42}] = &purchase;
    f.costs.entries[0].cost = 100;
    f.units[0].formation_class = 2;
    owner.build_units = {0, 1, 2, 3};
    int notices = 0;
    m.faith_notice = [&](const auto& city, int hero) {
        check(&city == &f.city && hero == 0, "faith notice identifies city and hero");
        ++notices;
    };
    const auto price = purchase.GetUnitPurchaseCost(PurchaseYield::faith, 0, 0) * 256;
    check(price > 0, "positive live quote");
    auto crossing = [&] { signals.check_new_faith_purchases.Emit(0, price, price - 1); };
    crossing();
    f.city.properties[0x64a77ab9].Set(0);
    m.SetHeroClaimPlayer(0, 0);
    f.city.gold.SetUnitFaithPurchaseEnabled(0, true);
    crossing();
    ProductionDiagnostics reasons;
    check(f.queue.CanTrain(0, 0, false, false, true, false, &reasons) && reasons.values.empty() &&
          !f.queue.CanTrain(0, 0, false, false, false, false, &reasons) &&
          std::get<ProductionDiagnostics::Messages>(reasons.values.at(ProductionDiagnostics::failure)).front().key ==
              "LOC_CAN_TRAIN_FAILURE_SAME_ERA", "queue passes preview and rejection diagnostics to the claimant");
    f.cities.game_era = 2;
    check(f.queue.CanTrain(0, 0, false), "later era enables recall at queue");
    m.OnCheckNewFaithPurchases(-1, price, 0);
    m.OnCheckNewFaithPurchases(0, price - 1, 0);
    m.OnCheckNewFaithPurchases(0, price + 1, price);
    m.enabled = false;
    crossing();
    m.enabled = true;
    check(!notices, "missing property, same era, player and price gates");
    crossing();
    f.costs.entries[0].cost = 200;
    crossing();
    check(notices == 1 && !f.gameplay.calls && f.city.gold.IsUnitFaithPurchaseEnabled(0),
          "exact crossing observes changing price without purchase or RNG");
    m.Uninitialize();
    f.costs.entries[0].cost = 100;
    crossing();
    signals.artifact_extracted.Emit(&unit, f.p, 0);
    check(notices == 1 && logged.size() == 2, "both subscriptions removed");
}

void test_lifecycle() {
    Fixture f;
    auto& m = f.m;
    auto& p = f.owner;
    auto& player = f.game.players[0];
    auto& s = f.game.GetSignals();
    player.ever_alive = true;
    std::array<ProjectDefinition, 5> projects{};
    projects[4].type = "PROJECT_DISCOVER_NEXT_HERO";
    projects[4].required_building = 1;
    m.projects = projects;
    f.other_player.Uninitialize();
    p.Initialize(player);
    check(&player.GetHeroes() == &p && &player.EditHeroes() == &p,
          "player reads and writes the same hero component");
    p.SubscribeToSignals();
    m.SubscribeToSignals();
    check(m.archive_id == ComponentID{PlayerTypes(-1), 0, ComponentID::GAME_HEROESMANAGER}.GetBits() &&
          p.archive_id == ComponentID{PlayerTypes(0), 0, ComponentID::PLAYER_HEROES}.GetBits() && p.discovery_project == 4,
          "component archive ownership and project resolution");
    s.player_initialized.Emit(&f.game.players[1]);
    check(p.order.empty(), "foreign initialization");
    s.player_initialized.Emit(&player);
    s.player_initialized.Emit(&player);
    check(p.order.size() == 4 && f.gameplay.calls == 4, "one initialization rebuild");
    s.building_constructed.Emit(&f.city, 0, 0, true);
    s.building_constructed.Emit(&f.rival, 1, 0, true);
    check(!f.projects.GetSpecialAllowedProject(4), "foreign or unrelated building");
    s.building_constructed.Emit(&f.city, 1, 0, false);
    check(f.projects.GetSpecialAllowedProject(4), "discovery project refreshed");
    m.SetHeroClaimPlayer(0, 0);
    f.city.properties[0x64a77ab9].Set(0);
    auto& unit = *f.grants.State(0).CreateAt(2);
    unit.type = unit.hero_class = 0;
    unit.properties[0xb16c65f9].Set(10);
    int expirations = 0;
    s.hero_expired.Subscribe([&](auto* u, int hero) {
        check(u == &unit && hero == 0 && u->lifespan == 0, "expiration after lifespan write");
        ++expirations;
    });
    s.player_property_changed.Emit(&player, 0x625f6199, 15);
    s.city_property_changed.Emit(&f.rival, 0xabe36d13, 90);
    check(unit.lifespan == 11, "truncated base lifespan and foreign city rejection");
    s.city_property_changed.Emit(&f.city, 0xabe36d13, -15);
    check(unit.lifespan == 9, "negative fixed point floor");
    s.player_property_changed.Emit(&player, 0x625f6199, -90);
    s.player_property_changed.Emit(&player, 0x625f6199, 10);
    check(expirations == 1 && unit.lifespan == 0, "already expired unit skipped");
    p.hut_chance = 9;
    p.Uninitialize();
    m.Uninitialize();
    check(&player.GetHeroes() == &p && p.hut_chance == 9 && p.claims.empty() && p.order.empty() && p.discovered.empty() &&
          p.influence_chance.empty() && p.suzerain_count.empty() && m.valid.empty() && m.claimants.empty() &&
          s.player_property_changed.Empty() && s.city_property_changed.Empty() && s.building_constructed.Empty() &&
          s.unit_property_changed.Empty() && s.gave_influence_token.Empty() && s.combat_occurred.Empty(),
          "teardown clears arrays and releases subscriptions");
    m.enabled = false;
    m.Initialize(&f.parent);
    p.Initialize(player);
    check(!p.hut_chance && p.discovered.size() == 4 && s.player_initialized.Empty() &&
          s.find_wonder.Empty(), "disabled initialization still resets");
    m.enabled = true;
    m.Initialize(&f.parent);
    p.Initialize(player);
    check(!s.player_initialized.Empty() && !s.find_wonder.Empty(), "reconnect");
    m.players.erase(0);
    check(!player.m_pkHeroes, "player destruction clears the borrowed component");
    check(s.player_initialized.Empty(), "player destruction releases listeners");
}

void test_influence() {
    Fixture f;
    auto& p = f.owner;
    const GameCore::Player::HeroDiscoverySourceData source;
    check(int(source.eSource) == 0 && source.iSourceID == -1, "default discovery source");
    auto& s = f.game.GetSignals();
    GameCore::Game::DiplomaticRelations diplomacy{3};
    Influence::EnvoyOrders orders{diplomacy};
    GameCore::Player::Influence influence;
    DismissalCommands::Player levy;
    orders.players.emplace(2, Influence::EnvoyPlayer{influence, levy, Influence::Kind::minor});
    s.envoys = &orders;
    f.game.players[2].id = 2;
    f.processor.players[2].valid = true;
    f.config.slots[0].SetAsHuman();
    p.order = {{1,0}, {2,0}, {3,0}, {0,0}};
    std::vector<Heroes::Source> sources;
    f.m.discovered_report = [&](int, int, auto source) { sources.push_back(source); };
    s.gave_influence_token.Emit(0, 2, 0, -1, false);
    check(!f.gameplay.calls && p.InfluenceCityStateAttemptDiscoverHero(nullptr, true) == -1,
          "reject absent target or no tokens");
    s.gave_influence_token.Emit(0, 2, 3, 1, true);
    check(f.gameplay.calls == 1 && p.influence_chance[2] == 10 && sources.empty(),
          "one failed roll per grant, independent of count");
    levy.suzerain = 0;
    s.gave_influence_token.Emit(0, 2, 1, -1, false);
    check(p.suzerain_count[2] == 1 && p.influence_chance[2] == 10 && p.IsHeroDiscovered(1) &&
          sources == std::vector<Heroes::Source>{{4,2}} && f.gameplay.calls == 1,
          "first suzerain uses separate chance");
    check(p.InfluenceCityStateAttemptDiscoverHero(&f.game.players[2], true) == 2 &&
          p.influence_chance[2] == 10 && p.suzerain_count[2] == 2 && f.gameplay.calls == 1,
          "forced success preserves accumulation");
    f.m.influence_percent = 48;
    s.gave_influence_token.Emit(0, 2, 1, -1, false);
    check(p.suzerain_count[2] == 3 && p.influence_chance[2] == 0 && p.IsHeroDiscovered(3) &&
          sources.back() == Heroes::Source{3,2} && f.gameplay.calls == 2,
          "equal roll succeeds and clears accumulated ordinary progress");
    f.config.slots[0].SetAsAI();
    s.gave_influence_token.Emit(0, 2, 1, -1, false);
    check(f.gameplay.calls == 2 && p.suzerain_count[2] == 3, "AI choice remains external");
}

void test_resurrection() {
    Fixture f;
    auto& m = f.m;
    auto& roster = f.grants.State(0);
    auto& other = f.grants.State(1);
    auto& hero = *roster.CreateAt(2);
    auto& victim = *other.CreateAt(3);
    hero.type = hero.hero_class = 0;
    victim.type = 1;
    m.classes[1].unit = -1;
    check(!m.CanResurrectKill(nullptr, &victim) && m.CanResurrectKill(&hero, &victim), "ordinary victim");
    victim.hero_class = 2;
    check(!m.CanResurrectKill(&hero, &victim), "hero victim excluded");
    victim.hero_class = -1;
    other.movement.units.at(victim.id).domain = 1;
    roster.movement.units.at(hero.id).domain = 2;
    check(!m.CanResurrectKill(&hero, &victim), "domain mismatch");
    other.movement.units.at(victim.id).domain = 2;
    m.ResurrectKill(&hero, &victim, f.p->location, 83);
    check(roster.units.size() == 1, "ability required");
    hero.properties[0xf989c41b].Set(1);
    m.ResurrectKill(&hero, &victim, f.p->location, 83);
    check(roster.units.size() == 2 && f.stats.GetNumUnitsConstructed(1) == 1, "new unit and construction stat");
    for (auto&& [id, unit] : roster.units) if (&unit != &hero)
        check(unit.type == 1 && unit.owner == 0 && unit.GetLocation() == f.p->location &&
              !unit.health.damage && roster.movement.units.at(id).remaining_q8 == 512,
              "ordinary victim starts undamaged with restored movement");
}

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
    check(p.order == std::vector<Heroes::Weight>{{1,101},{0,95},{2,0},{3,0}} &&
          f.gameplay.calls == 2 && f.gameplay.seed == 2524885223u, "weights and ordered zero tail");
    m.ValidatePlayerHeroDiscoveryOrders(false);
    auto snapshot = p.GetDiscoveryOrder();
    check(snapshot.size() == 4 && int(snapshot[0].m_eHeroClass) == 1 && snapshot[0].m_iWeight == 101 &&
          int(snapshot[2].m_eHeroClass) == 2 && int(snapshot[3].m_eHeroClass) == 3, "ordered discovery snapshot");
    snapshot[0].m_iWeight = -10;
    check(p.GetDiscoveryOrder()[0].m_iWeight == 101, "independent weight storage");
    check(f.gameplay.calls == 3 && f.other_player.order.front() == Heroes::Weight{1,93},
          "only missing order rebuilt");
    m.valid[2] = true;
    m.InitializePostLoad();
    check(!m.valid[2] && f.gameplay.calls == 3, "post-load refresh preserves populated orders");
    m.ValidatePlayerHeroDiscoveryOrders(true);
    check(f.gameplay.calls == 6 && p.order.front() == Heroes::Weight{0,109}, "forced in roster order");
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
    check(p.GetDiscoveryOrder().empty() && f.gameplay.calls == 18, "disabled rebuild clears before return");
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
    m.discovered_report = [&](int, int, Heroes::Source s) {
        check(s == Heroes::Source{7, -1}, "encounter source");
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
    check(p.order == std::vector<Heroes::Weight>{{1,2}} && !p.IsHeroDiscovered(2),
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
    std::vector<Heroes::Source> events;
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
    check(events == std::vector<Heroes::Source>{{2,-1},{2,-1},{5,7},{6,5}} &&
          f.gameplay.calls == 3 && f.gameplay.seed == 662824084 && p.order.empty(),
          "continent inclusive draw, certain wonder skips draw");
    p.order = {{1,0}};
    f.gameplay.Initialize(0);
    m.wonder_percent = -9;
    check(p.NaturalWonderAttemptDiscoverHero(0, false) == 1 && f.gameplay.calls == 1,
          "zero chance still succeeds on zero draw");
}

void test_hero_notices() {
    Fixture f;
    Test::GameplayNotifications notices(f.game, {0x7ac5d0d8, 0x8f25ce4d, 0xccbd79ee, 0xd705417a});
    auto& repository = notices.live.context.m_pkDefinitions;
    repository = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::HeroClass>();
    row->SetCollectionIndex(0);
    row->SetHeroClassType("HERO_TEST");
    row->SetName("LOC_TEST_HERO");
    const auto& hero = *row;
    const_cast<GameCore::Definition::HeroClassCollection&>(repository->GetHeroClassDefinitions()).push_back(std::move(row));
    f.game.lists.alive = f.game.lists.ever_alive = f.game.allocation = {0, 1};
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(16, 12, true, false);
    const auto location = f.p->location;
    const auto& observer = notices.manager.players[1].records;
    const auto& claimant = notices.manager.players[0].records;
    f.owner.discovered = {true};
    f.other_player.discovered = {false};
    f.m.SendHeroClaimedByPlayerNotifications(owner, hero, location);
    check(observer.empty() && claimant.empty(), "exclude owner and undiscovered hero");
    f.other_player.discovered[0] = true;
    f.config.slots[1].status = 2;
    f.m.SendHeroClaimedByPlayerNotifications(owner, hero, location);
    check(observer.empty(), "AI excluded before manager submission");
    f.config.slots[1].status = 3;
    f.m.SendHeroClaimedByPlayerNotifications(owner, hero, location);
    f.m.SendHeroClaimedByPlayerNotifications(owner, hero, location);
    check(observer.size() == 1 && observer.front().type == 0x7ac5d0d8 &&
          observer.front().location == PlotCoord::Default() &&
          observer.front().summary == "LOC_NOTIFICATION_HERO_CLAIMED_OTHER_UNMET_SUMMARY" &&
          observer.front().summary_arguments.size() == 1, "hidden duplicate omits player and plot");
    sight.EditVisibility(1).SetGroupVisibilityCount(Visibility::combined, f.p->index, 1);
    auto& unit = *f.grants.State(0).CreateAt(2);
    unit.hero_class = 0;
    unit.operations.location = location;
    f.m.SendHeroExpiredNotifications(unit, location, true);
    f.m.SendHeroExpiredNotifications(unit, location, false);
    check(observer.size() == 3 && std::next(observer.begin())->type == 0xccbd79ee &&
          observer.back().type == 0x8f25ce4d && observer.back().location == location && claimant.empty(),
          "death and expiration reach another player with current visibility");
    f.m.SendCanFaithPurchaseHeroNotification(f.city, hero);
    check(claimant.size() == 1 && claimant.front().type == 0xd705417a &&
          claimant.front().location == f.city.GetLocation() && claimant.front().summary_arguments.size() == 2 &&
          !notices.blocks && !notices.activations, "faith notice reaches city owner without blocking");
}

void test_discovery_signals() {
    Fixture f;
    auto& m = f.m;
    f.owner.order = {{0, 0}, {1, 0}, {2, 0}, {3, 0}};
    m.continent_percent = m.wonder_percent = m.hut_percent = 100;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Visibility::Discovery rules{f.grants, f.yields, 2};
    sight.discovery = &rules;
    f.game.allocation = {0};
    sight.Initialize(16, 12, true, false);
    auto& player = f.game.players[0];
    player.found_continents.resize(2);
    player.revealed_features.resize(3);
    player.circumnavigated = true;
    f.plot.feature = f.plot.continent = 1;
    std::vector<int> events;
    m.discovered_report = [&](int, int, auto source) { events.push_back(int(source.eSource)); };
    sight.ViewPlotContents(0, f.p->index, -1, true, Visibility::State::visible, Visibility::no_source);
    auto& unit = *f.grants.State(0).CreateAt(2);
    unit.type = 3;
    unit.operations.location = f.p->location;
    TurnUnit view{f.grants.State(0).movement.units.at(unit.id), unit.health, unit.operations};
    view.type = unit.type;
    rules.ViewUnit(0, view);
    rules.ViewUnit(0, view);
    unit.hero_class = 3;
    unit.properties[0x78610348].Set(13);
    unit.properties[0x3f3a5b90].Set(9);
    auto& signals = f.game.GetSignals();
    signals.unit_find_new_continent.Emit(&unit, 1);
    signals.unit_find_wonder.Emit(&unit, 1, f.p->location);
    unit.hero_class = -1;
    signals.unit_find_wonder.Emit(&unit, 1, f.p->location);
    check(f.grants.State(0).treasury.GetGoldBalance() == 22*256, "only a hero receives exploration gold");
    GameCore::Player::Goody_Hut hut{f.grants};
    hut.plots = &f.yields;
    hut.types = {{1, -1, {{1, 1}}}};
    hut.EditPlayerGoodies().resize(1);
    f.defs.improvements = {{1}, {GameCore::Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")}};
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
    check(p.claims == std::vector<GameCore::Player::HeroClaimData>{{2,1,17,3},{2,1,17,1}} &&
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
        check(turn == 17 && totals[0].ePlayer == PlayerTypes(1) && totals[0].iNumDiscovered == 1 &&
              !totals[0].iNumClaimed && !totals[0].iNumRecalled && totals[1].ePlayer == PlayerTypes(0) &&
              totals[1].iNumDiscovered == 1 && totals[1].iNumClaimed == 1 && totals[1].iNumRecalled == 2 &&
              heroes[0].eClass == GameCore::HeroClassTypes(0) && heroes[0].iNumDiscoveries == 2 &&
              heroes[0].iNumAppearances == 3 && heroes[0].eClaimPlayer == PlayerTypes(0) &&
              heroes[1].eClass == GameCore::HeroClassTypes(1) && !heroes[1].iNumDiscoveries &&
              !heroes[1].iNumAppearances && heroes[1].eClaimPlayer == PlayerTypes(-1), "tracking aggregates");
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
          unit.health.GetCombat() == 20 && unit.health.ranged_modifier == 5 &&
          unit.properties.at(0xb16c65f9).AsInt() == 13, "live trained unit");
    m.ApplyHeroClassProgression(nullptr, {});
    m.ApplyHeroClassProgression(&unit, {0,1,22,14,0});
    check(unit.health.GetCombat() == 22 && unit.health.ranged_modifier == 6 &&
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
    GameCore::Unit::Hero hero{&unit};
    f.grants.types[0].action_charges = 3;
    check(m.GetHeroClassBaseCharges(0) == 3 && !m.GetHeroClassBaseCharges(-1), "base charges");
    hero.Set(0, m);
    check(hero.IsHero() && unit.GetActionCharges() == 3, "hero grants positive charges");
    hero.Set(-1, m);
    check(!hero.IsHero() && unit.GetActionCharges() == 3, "clearing class preserves charges");
    hero.Set(0, m);
    hero.SetOriginCityID({PlayerTypes(0), 99, ComponentID::CITY});
    hero.SetOriginCityID({});
    check(hero.GetOriginCityID() == ComponentID{PlayerTypes(0), 99, ComponentID::CITY}, "invalid origin ignored");
    unit.operations.location = f.city.GetLocation();
    check(!m.TryPlaceHeroEpic({}, 0), "missing parent");
    m.classes[0].epic = 0;
    m.CreateHeroEpicGreatWork(hero);
    check(f.works.works.at(0).player == 0 && !m.TryPlaceHeroEpic(hero, 0),
          "unplaced epic retained");
    auto& slots = f.transfer.GreatWorks(f.city);
    slots.ChangeExtraGreatWorkSlots(1,8,2,f.slots);
    check(m.TryPlaceHeroEpic(hero, 0) && slots.GetGreatWorkInSlot(1,0) == 0, "fallback city");
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    GameCore::Game::Archaeology archaeology{harvest, f.works, 7};
    m.archaeology = &archaeology;
    unit.archaeology.SetGreatWorkIndex(0);
    CityTraining::SetHomeCityID(unit, 42);
    int reports = 0;
    f.works.report = [&](Relics::Report r) {
        check(r.unit == unit.id && r.work == 0 && slots.GetGreatWorkInSlot(1,1) == 0, "artifact actor after slot");
        ++reports;
    };
    archaeology.AddArtifactToBuilding(unit);
    check(reports == 1 && !m.TryAddHeroArtifactToBuilding(&unit), "hero artifact before ordinary museum");
    m.classes[0].artifact_hash = 0xdeadbeef;
    f.game.local_observer = 0;
    f.game.allocation = {0};
    f.game.lists.alive = {0};
    sight.Initialize(16, 12, true, false);
    f.defs.resources = PlotRows::resources({{GameCore::Utilities::MakeHash("RESOURCE_ANTIQUITY_SITE"), PlotYield::artifact_class, "artifact"}});
    harvest.resource_count = harvest.land_resource_count = {0};
    for (auto& tile : f.yields.plots) tile.impassable = true;
    World::EventChoices choices;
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
        test_construction();
        test_placement();
        test_event_listeners();
        test_lifecycle();
        test_influence();
        test_resurrection();
        test_order();
        test_discovery();
        test_rolls();
        test_discovery_signals();
        test_hero_notices();
        test_claims();
        test_creation();
        test_rewards();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2655c50 HeroesManager::InitializeLogging
// XP2 test 0x2657a00 HeroesManager::LogEvent
// XP2 test 0x2658530 HeroesManager::OnMetPlayer
// XP2 test 0x2658930 HeroesManager::SendHeroRecalledByPlayerNotifications

// XP2 test 0x269df60 HeroClaimData::toString

// XP2 test 0x269c3c0 Heroes::DiscoveryOrderToString
// XP2 test 0x269cad0 Heroes::AIAttemptDiscoverHero
// XP2 test 0x269d7f0 Heroes::CanAIClaimHeroNow

// XP2 test 0x2c1bd40 Hero::toString
