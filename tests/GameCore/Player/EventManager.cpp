#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Initialization;
using enum ResourceOwnership;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, Combat::HealthEffects {
    GameCore::Game::Signals& signals = game.GetSignals();
    GameCore::Player::Instance& owner = game.players[0];
    GameCore::Player::Resources stock{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(2)};
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Influence influence{};
    GameCore::Player::Techs tech{techs};
    GameCore::Player::Culture civ{culture};
    PlayerUpkeep active{techs, tech, treasury, culture, civ, influence, stock};
    UnitPillage::World pillage{builder, *this};
    std::array<ZoningDefinition, 2> districts{};
    std::array<BuildingDefinition, 1> buildings{};
    std::vector<Id> agendas{};
    std::function<void()> selecting{};

    Fixture() {
        techs.definitions = {{25, 0}, {40, 1}};
        techs.eras = {{0, {0}}, {1, {1}}};
        Simulation::Test::SetResearchNodes(techs, {{0, true, 25*256}, {1, true, 40*256}});
        techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
        techs.boosts = {{0, 40}, {1, 40}};
        culture.definitions = {{20, 0}, {30, 1}};
        culture.eras = {{0, {0}}, {1, {1}}};
        Simulation::Test::SetResearchNodes(culture, {{0, true, 20*256}, {1, true, 30*256}});
        culture.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
        culture.boosts = {{0,40}, {1,40}};
        tech = GameCore::Player::Techs{techs};
        civ = GameCore::Player::Culture{culture};
        active.research_effects.player = civ.owner = 0;
        active.research_effects.game_signals = civ.game_signals = &signals;
        game.InitializePlayerManager();
        owner.upkeep = &active;
        config.eras = {{0x123400, 0}, {0x123401, 1}};
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, major};
        game.ManagerInitializePlayer(0, -1);
        owner.InitializeListeners(*this);
        game.InitializeLists();
        signals.build = &builder;
        signals.pillage = &pillage;
        signals.districts = districts;
        signals.buildings = buildings;
        builder.players[0].stock = &stock;
        builder.definitions.resize(1);
        builder.definitions[0].resources.push_back({0});
        gameplay.Initialize(1);
    }

    EventManager& events() { return *owner.EditEvents(); }
    Id amount() const { return stock.GetResourceAmount(0, Owned); }
    void SelectRandomAgendas(const RandomAgenda& row, Id player) override {
        check(player == 0 && row.tags == std::vector<Id>{4, 6} && row.visibility == 7, "agenda payload");
        if (selecting) selecting();
        agendas.push_back(row.count);
    }
    void Kill(Combat::MeleeUnit&, bool, Id) override {}
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
};

void game_access() {
    Fixture f;
    auto& game = f.game;
    const auto& read = game;
    check(&game.GetSignals() == game.signals.get() && game.IsInstanced() && !game.IsUninitializing(), "game");
    game.game_attached = false;
    game.uninitializing = true;
    game.max_turns = -4;
    check(!game.IsInstanced() && game.IsUninitializing() && read.GetMaxGameTurns() == -4, "live flags");
    check(&game.GetPlayerManager() == &game && &read.GetPlayerManager() == &game &&
          &game.EditPlayerManager() == &game, "player manager");
    check(game.EditPlayer(0) == &f.owner && game.GameGetPlayer(0) == &f.owner &&
          read.GameGetPlayer(0) == &f.owner && !game.GameGetPlayer(1), "player slots");
    f.processor.local_player = 6;
    game.local_observer = 4;
    check(game.GetLocalPlayer() == 6 && game.GetLocalObserver() == 4 &&
          game.ObserverCanSeePlayer(4) && !game.ObserverCanSeePlayer(6), "observer");
    game.local_observer = 1000;
    check(game.ObserverCanSeePlayer(6), "observer all");
    check(!game.GetNumPlayersAlive(), "alive count adds IsBarbarian");
    f.config.slots[0].level = barbarian;
    check(game.GetNumPlayersAlive() == 1, "barbarian contributes");
    check(&game.EditDynamicProperties() == &read.GetDynamicProperties(), "game properties");
    GameEffects::ModifierSystem system;
    game.game_effects = &system;
    check(read.GetGameEffects() == &system && game.GetGameEffects() == &system, "modifier state");
    check(!game.GetVictoryManager() && !read.GetVictoryManager() && !game.EditVictoryManager(), "missing victory");
    GameCore::Map::Instance map{f.map, f.world};
    game.map_instance = &map;
    check(game.GetMap() == &map && read.GetMap() == &map && game.EditMap() == &map, "map");
}

void locks() {
    Fixture f;
    auto& game = f.game;
    std::vector<bool> events;
    auto release = game.GetSignals().state_locked.Subscribe([&](bool locked) {
        check(FoundCity::IsGameStateLocked(game) == locked, "lock visible during signal");
        events.push_back(locked);
        if (locked) check(game.IncrementGameStateLock() == 2, "nested increment");
    });
    check(!game.DecrementGameStateLock() && events.empty(), "no underflow");
    check(game.IncrementGameStateLock() == 2 && game.DecrementGameStateLock() == 1 &&
          game.DecrementGameStateLock() == 0 && events == std::vector{true, false}, "nested boundaries");
    release();
    auto relock = game.GetSignals().state_locked.Subscribe([&](bool locked) {
        if (!locked) game.IncrementGameStateLock();
    });
    check(game.IncrementGameStateLock() == 1 && game.DecrementGameStateLock() == 1, "reload after unlock");
    relock();
    game.game_state_locks = UINT32_MAX;
    check(game.IncrementGameStateLock() == 0, "counter wraps");
}

void game_signal_teardown() {
    std::vector<int> order;
    struct Listener {
        std::vector<int>& order;
        int id;
        ~Listener() { order.push_back(id); }
    };
    auto listener = [&](int id) {
        return [token = std::make_shared<Listener>(order, id)](auto...) {};
    };
    auto signals = make_signals();
    auto detach = signals->anarchy_begins.Subscribe(listener(1));
    auto map = signals->map_initialized.Subscribe(listener(2));
    // Leave the link owned by the signal without retaining a handle past its lifetime.
    check(map.clear() && signals->map_initialized.GetSubscriptionCount() == 1, "map channel retains its listener");
    signals->great_work_removed.Subscribe(listener(3));
    auto early = signals->game_started.Subscribe(listener(4));
    early();
    check(order == std::vector<int>{4}, "unbinding releases only the selected listener");
    signals.reset();
    detach();
    check(order == std::vector<int>{4, 3, 2, 1}, "game signal teardown releases channels in reverse order");
}

void lifecycle() {
    GameCore::Player::Signals local;
    check(local.civic_completed.Empty() && local.tech_added.Empty() && local.era_changed.Empty() &&
          local.unit_created.Empty() && local.district_destroyed.Empty() && local.project_advanced.Empty() &&
          !local.YieldBonus.GetSubscriptionCount() && !local.request_camp_location.GetSubscriptionCount() && local.do_turn.empty() &&
          local.changed_diplomatic_state.Empty() && local.unit_event.Empty(), "empty player channels");
    auto release = local.project_advanced.Subscribe([](Id, Hash) {});
    check(!local.project_advanced.Empty() && local.building_created_in_city.Empty() &&
          GameCore::Player::Signals{}.project_advanced.Empty(), "local signal storage is independent");
    release();
    GameCore::Game::Signals fresh;
    check(!fresh.map_initialized.GetSubscriptionCount() && fresh.game_started.Empty() && fresh.unit_created.Empty() &&
          fresh.tech_researched.Empty() && fresh.great_work_removed.Empty(), "empty game channels");
    check(fresh.anarchy_begins.Empty() && fresh.barbarian_tribe_hired.Empty() &&
          fresh.deal_item_reneged.Empty() && fresh.check_new_faith_purchases.Empty() &&
          fresh.world_congress_ready_for_stage3.Empty() && fresh.player_hit_by_random_event.Empty() &&
          fresh.open_borders_ended.Empty() && fresh.plot_acquired_from_culture_bomb.Empty() &&
          fresh.potential_trade_routes_cleared.Empty() && fresh.unit_created_in_city.Empty() &&
          fresh.governor_removed_from_city.Empty() && fresh.player_discovered_hero.Empty() &&
          fresh.resource_monopoly_lost.Empty(), "unbound XP2 channels start empty");
    std::vector<Id> phases;
    auto stop_phase = fresh.turn_phase_started.Subscribe([&](Hash phase, Hash turn) {
        phases.push_back(static_cast<Id>(phase + turn));
    });
    fresh.turn_phase_started.Emit(3, 41);
    stop_phase();
    fresh.turn_phase_started.Emit(1, 2);
    bool pending = false;
    fresh.initialize_visual_state.Subscribe([](Id, bool& value) { value = true; });
    fresh.initialize_visual_state.Emit(1, pending);
    check(phases == std::vector<Id>{44} && pending && fresh.restore_visual_state.Empty() &&
          fresh.turn_phase_ended.Empty() && fresh.player_disconnected.Empty(),
          "new channels retain payload references and independent subscriptions");
    auto remove = fresh.game_started.Subscribe([] {});
    check(!fresh.game_started.Empty() && fresh.turn_started.Empty() && make_signals()->game_started.Empty(),
          "subscriptions belong to one channel and one game");
    remove();
    Fixture f;
    auto& manager = f.events();
    check(manager.owner == &f.owner && &manager == f.owner.EditEvents(), "player owns event manager");
    {
        GameCore::Player::Instance other;
        other.player_signals = std::make_unique<GameCore::Player::Signals>();
        EventManager bound(&other);
        check(bound.owner == &other && other.player_signals->era_changed.Empty(), "constructed before subscriptions");
        bound.InitializeListeners(&f.game);
        check(!other.player_signals->era_changed.Empty(), "temporary event manager bound");
    }
    EventManager standalone;
    standalone.Initialize(&f.owner);
    standalone.Reset();
    check(standalone.owner == &f.owner, "reset preserves owner");
    std::vector<Id> order;
    f.signals.project_points = [&](GameCore::Player::Instance& p, Id project, Hash amount) {
        check(&p == &f.owner && project == 5 && amount == UINT32_MAX, "local project");
        order.push_back(1);
    };
    f.signals.person_points = [&](GameCore::Player::Instance& p, GameCore::Unit::Instance* unit, Id person, Id yield, Id cost) {
        check(&p == &f.owner && !unit && person == 7 && yield == 4 && cost == -3, "person event");
        order.push_back(2);
    };
    manager.OnProjectAdvanced(5, UINT32_MAX);
    manager.OnGreatPersonCreated(nullptr, 7, 4, -3);
    manager.InitializeListeners(&f.game);
    manager.InitializeListeners(nullptr);
    manager.Uninitialize(false);
    f.owner.player_signals->project_advanced.Emit(5, UINT32_MAX);
    f.signals.great_person_created.Emit(nullptr, 7, 4, -3);
    check(order == std::vector{1,2,1,2}, "single subscriptions survive missing game");
    manager.Uninitialize(true);
    check(f.owner.player_signals->project_advanced.Empty() && f.owner.player_signals->era_changed.Empty() &&
          f.signals.players_met.Empty() && f.signals.great_person_created.Empty(), "unsubscribed");
    f.owner.InitializeListeners(f);
    check(!f.signals.players_met.Empty(), "listener restart");
    auto stop = f.owner.player_signals->tech_added.Subscribe([](Id) {});
    f.owner.player_signals->do_turn.emplace_back([](Id) { return true; });
    {
        auto handle = f.owner.player_signals->start_new_turn.Subscribe([](auto) { return true; });
        check(f.owner.player_signals->start_new_turn.GetSubscriptionCount() == 1, "typed player subscription");
    }
    auto token = std::make_shared<int>();
    std::weak_ptr<int> old = token;
    f.owner.player_signals->tech_added.Subscribe([keep = std::move(token)](Id) {});
    f.game.UninitializePlayerInstance(0);
    check(f.signals.players_met.Empty() && !f.owner.player_signals && old.expired(),
          "player teardown releases external and player signals");
    stop();
    f.game.InitializePlayerInstance(0, -1);
    check(f.owner.player_signals && f.owner.player_signals->do_turn.empty() &&
          f.owner.player_signals->tech_added.Empty() && !f.owner.player_signals->start_new_turn.GetSubscriptionCount(),
          "new player signals retain no listeners from the previous lifetime");
}

void player_reset() {
    Fixture f;
    GameCore::Trade::Manager routes(f.map);
    f.active.trade.emplace(routes, 0);
    auto& trader = routes.players[0];
    trader.capacity = 4;
    trader.definitions = {3, 7, 5};
    f.stock.ChangeResourceAmount(0, Owned, 7);
    f.treasury.SetGoldBalance(900);
    f.tech.queue = {1};
    f.civ.queue = {0};
    Policies::PlayerPolicies policies(f.policies);
    Policies::Context context{f.policies, f.culture, f.civ, f.techs, f.tech};
    f.active.culture_turn.policies = &policies;
    f.active.culture_turn.context = &context;
    GameCore::Game::DiplomaticRelations relations{2};
    DismissalCommands::Player levy;
    Influence::EnvoyOrders orders{relations};
    auto& envoys = orders.players.emplace(0, Influence::EnvoyPlayer{
        f.influence, levy, Influence::Kind::major}).first->second;
    envoys.Initialize(0, 2);
    f.signals.envoys = &orders;
    envoys.received[1] = f.influence.tokens_to_give = envoys.yield_per_given_token[1] = 3;
    GameCore::Game::GreatPeople people;
    people.classes.resize(2);
    GreatPeople::Player owner{.id = 0};
    GameCore::Player::GreatPeoplePoints points{people, &owner};
    f.active.great_people.emplace(points, f.defs.types);
    points.ChangeFreeGreatPersonPoints(4);
    GameCore::Player::CulturalIdentity player;
    Identity::Context world;
    Governors::Rules rules;
    GameCore::Player::Governors governors{player, world, rules};
    governors.considered = true;
    f.active.governors = &governors;
    GameCore::Player::Congress voter;
    GameCore::Player::Stats stats{f.treasury, voter};
    stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>(2));
    f.active.stats = &stats;
    Influence::Player participant{0};
    GameCore::Player::Quests quests;
    quests.Initialize(participant, true);
    f.active.quests = &quests;
    const auto* events = f.owner.EditEvents();
    check(f.owner.Reset() && !f.amount() && !f.treasury.GetGoldBalance() &&
          f.tech.queue.empty() && f.civ.queue.empty() && !trader.capacity && trader.definitions.terrains == 5 &&
          f.owner.EditEvents() == events && !f.signals.players_met.Empty() &&
          !f.gameplay.calls && f.gameplay.seed == 1 && !f.map_rng.calls,
          "reset uses live upkeep and retains event listeners");
    check(!envoys.received[1] && !f.influence.tokens_to_give && f.influence.initialized &&
          envoys.yield_per_given_token == std::vector<Id>(2) && !stats.GetDiplomaticVictoryPoints().Value().raw &&
          !points.GetFreeGreatPersonPoints() && !governors.considered && quests.m_syncArchive.GetID() == 0x1e0000,
          "envoys, stats, points and governors reset with quest archive retained");
    f.game.grants = &f.grants;
    f.game.UninitializePlayerInstance(0);
    check(!f.influence.initialized && quests.m_syncArchive.GetID() == UINT32_MAX, "detached influence and quests");
    envoys.received[1] = 9;
    stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(9));
    check(f.game.InitializePlayerInstance(0, 3) && f.influence.initialized && !envoys.received[1] &&
          !stats.GetDiplomaticVictoryPoints().Value().raw && stats.GetPlayer() == &f.grants.State(0) &&
          quests.m_syncArchive.GetID() == 0x1e0000 && !f.gameplay.calls && !f.map_rng.calls,
          "rebinding the same upkeep after a previous game");
}

void project_points() {
    Fixture f;
    using GreatPeople::CityView;
    GameCore::Game::GreatPeople game;
    game.classes.resize(2);
    ProjectDefinition projects[2]{};
    projects[0].prerequisite_district = 1;
    projects[1].present = false;
    game.projects = projects;
    game.project_rules = {{1, 0, 90}, {0, -1, 90}, {0, 0, 7, 1, 200}, {0, 1, 4}, {0, 0, -3, 4, 100}};
    CityView view{.record = &f.city};
    GreatPeople::Player owner{.id = 0, .alive = true, .can_earn_great_people = true, .cities = {&view, 1}};
    GameCore::Player::GreatPeoplePoints points{game, &owner};
    f.active.great_people.emplace(points, f.defs.types);
    points.SetGreatPersonClassNoPoints(1, true);
    f.tech.SetTech(f.techs, 1, true);
    f.owner.EditDynamicProperties()[0x27be6039].Set(20);
    auto& city = f.city;
    city.districts.world = &f.cities;
    PlotYield::DistrictState state{1, true};
    DistrictWork district{state, f.p->index};
    GameCore::Player::Districts player{f.districts, {}};
    GameCore::City::Districts districts{player, f.yields, {&district}};
    f.queue.effects.districts = &districts;
    const auto plot = static_cast<std::int16_t>(f.p->index);
    city.buildings.entries = {{plot}, {plot, 0, true}, {0}};
    std::vector<Id> deltas;
    game.points_changed = [&](Id player, Id type, Id total, Id delta) {
        check(!player && !type && total == points.GetPointsEarnedThisTurn(0), "earnings precede totals");
        deltas.push_back(delta / 256);
    };
    points.OnProjectAdvanced(-1, 42, f.owner);
    points.OnProjectAdvanced(1, 42, f.owner);
    check(deltas.empty(), "invalid definitions");
    points.OnProjectAdvanced(0, 42, f.owner);
    check(deltas == std::vector{13, -4} && points.GetPointsTotal(0) == 9 * 256 &&
          !points.GetPointsEarnedThisTurn(1), "two buildings including pillaged, then 50 percent tech progress");

    f.civ.SetCivic(f.culture, 0, true);
    f.civ.SetCivic(f.culture, 1, true);
    ProjectStats stats{{0, 0}};
    ProjectProduction work{projects, stats};
    f.queue.effects.projects = &work;
    BuildingProduction buildings{.definitions = {}, .city = &city};
    f.queue.effects.buildings = &buildings;
    work.game_signal = [&](Id) { check(points.GetPointsTotal(0) == 23 * 256, "player signal precedes game"); };
    check(f.queue.PostCreateProject(0) && deltas == std::vector{13, -4, 18, -4} &&
          stats.GetNumProjectsAdvanced(0) == 1, "project completion uses leading civic progress");
    state.pillaged = true;
    f.owner.player_signals->project_advanced.Emit(0, 42);
    state.pillaged = false;
    state.complete = false;
    points.OnProjectAdvanced(0, 42, f.owner);
    state.complete = true;
    points.OnProjectAdvanced(0, 43, f.owner);
    check(deltas == std::vector{13, -4, 18, -4, 14, -3, 14, -3, 14, -3},
          "pillaged, incomplete and missing city use the base percentage");
    game.points_changed = {};
    owner.alive = false;
    points.OnProjectAdvanced(0, 42, f.owner);
    check(points.GetPointsEarnedThisTurn(0) == 70 * 256 && points.GetPointsTotal(0) == 52 * 256 &&
          !f.gameplay.calls, "ineligible credit recorded in earnings, debit still applied");
    f.game.UninitializePlayerInstance(0);
    check(points.archive_id == UINT32_MAX, "bound component teardown");
    f.game.InitializePlayerInstance(0, -1);
    check(points.archive_id == 0x1c0000 && !points.GetPointsEarnedThisTurn(0) &&
          !points.IsGreatPersonClassNoPoints(1), "initialization resets exclusions and earnings");
}

void research_and_era() {
    Fixture f;
    f.config.slots[1] = GameCore::Configuration::Player::Instance{3, 3, 4, free_cities};
    auto& minor = *f.game.ManagerInitializePlayer(1, -1);
    GameCore::Player::Techs tech{f.techs};
    GameCore::Player::Culture culture{f.culture};
    PlayerUpkeep other{f.techs, tech, f.treasury, f.culture, culture, f.influence, f.stock};
    minor.upkeep = &other;
    minor.InitializeListeners(f);
    f.game.InitializeLists();
    f.tech.SetTech(f.techs, 0, true, f.active.research_effects);
    check(tech.progress_q8[0] == 24*256, "technology catch-up on live acquisition");
    tech.progress_q8[0] = 0;
    minor.EditEvents()->OnPlayerTechResearched(0, 0);
    check(tech.progress_q8[0] == 24*256, "technology direct");
    f.signals.agendas = {{0,2,{4,6},7}, {1,5,{7},9}, {0,3,{4,6},7}};
    f.civ.SetCivic(f.culture, 0, true);
    check(culture.progress_q8[0] == 19*256 && f.agendas == std::vector{2,3}, "acquisition and agendas");
    f.events().OnPlayerCivicCulturevated(1, 0);
    f.events().OnPlayerCivicCulturevated(0, 0);
    check(f.agendas == std::vector{2,3,2,3} && !f.gameplay.calls, "matching civic rows for owner only");

    GameCore::Trade::Manager trade{f.map};
    trade.players[0].owner = 0;
    trade.route_prereq_eras = {1};
    f.signals.trade = &trade;
    int upgrades = 0;
    trade.effects.upgrade_routes = [&](Id owner) {
        check(owner == 0 && f.tech.boost_triggered[1] && f.civ.boost_triggered[1], "trade after boosts");
        ++upgrades;
    };
    f.tech.free_boosts_on_new_era = f.civ.free_boosts_on_new_era = 1;
    TechEraChanged(f.active, 0, 1, 1, f.gameplay);
    CivicEraChanged(f.active, 0, 1, 1, f.gameplay);
    check(!f.gameplay.calls, "foreign era ignored");
    f.events().OnPlayerEraChanged(0, 1);
    check(upgrades == 1 && f.gameplay.calls == 2 && f.gameplay.seed == 2524885223u, "ordered era draws");
    f.game.SetEra(0, 1);
    f.game.SetEra(0, 1);
    check(upgrades == 2 && f.gameplay.calls == 2, "local era event only on changed era");
}

void government_and_city() {
    Fixture f;
    const GameCore::Definition::Government governments[]{{2, 40, 1}};
    auto& context = f.active.influence_context;
    context.owner.id = 0;
    context.governments = governments;
    f.events().OnGovernmentEnacted(0, 0);
    check(f.influence.base_points_per_turn_q8 == 512 && f.influence.points_threshold == 40, "enact");
    f.events().OnGovernmentRetracted(1, 0);
    check(f.influence.tokens_per_threshold == 1, "foreign government");
    f.events().OnGovernmentRetracted(0, 0);
    check(!f.influence.tokens_per_threshold && !f.influence.points_threshold, "retract");
    f.policies.governments = {{{}, -1, 0, 0}};
    Policies::PlayerPolicies policies{f.policies};
    Policies::Context government{f.policies, f.culture, f.civ, f.techs, f.tech};
    check(policies.SetCurrentGovernment(government, 0) && policies.SetCurrentGovernment(government, 0) &&
          f.influence.points_threshold == 40, "government signals retract before reenactment");
    GameCore::Player::CulturalIdentity player;
    Identity::Context world;
    Governors::Rules rules;
    GameCore::Player::Governors governors{player, world, rules};
    governors.considered = true;
    f.active.governors = &governors;
    f.city.key.owner = 1;
    f.events().OnCityBuilt(&f.city, true);
    check(governors.considered, "foreign city");
    f.city.key.owner = 0;
    f.events().OnCityBuilt(&f.city, false);
    check(!governors.considered, "title messaging ignores flag");
}

void acquisitions() {
    Fixture f;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    GameCore::Map::Resource::Builder reveal{f.game, sight, f.yields};
    ResourceReveal::Resources resources{reveal, f.builder, 0, f.viewer};
    f.defs.resources[0].tech = 0;
    f.defs.resources[1].civic = 1;
    f.civ.resources = f.active.research_effects.resources = &resources;
    std::vector<Id> order;
    resources.unlocked = [&](Id, Id resource) { order.push_back(resource); };
    f.signals.agendas = {{1,1,{4,6},7}};
    f.selecting = [&] { order.push_back(2); };
    f.tech.SetTech(f.techs, 0, true, f.active.research_effects);
    f.civ.SetCivic(f.culture, 1, true);
    check(order == std::vector{0,1,2}, "one reveal per acquisition, civic reveal before agenda");
}

void district_resources() {
    Fixture f;
    f.tile.resource_count = 3;
    f.plot.resource = 0;
    PlotYield::DistrictState state{1, true};
    DistrictWork district{state, f.p->index};
    ResourceEvents resources{f.signals, 0};
    check(resources.GetResourceExtractableAt(nullptr, 1) == -1 &&
          resources.GetResourceExtractableAt(f.p, 1) == 0, "district extraction");
    f.plot.improvement = 0;
    check(resources.GetResourceExtractableAt(f.p, -1) == -1, "healthy improvement excluded by overload");
    f.plot.pillaged = true;
    check(resources.GetResourceExtractableAt(f.p, -1) == 0, "pillaged improvement retained by overload");
    f.plot.pillaged = false;
    f.plot.improvement = -1;
    resources.OnDistrictConstructed(nullptr);
    f.districts[1].internal = true;
    resources.OnDistrictConstructed(&district);
    f.districts[1].internal = false;
    ResourceEvents{f.signals, 1}.OnDistrictConstructed(&district);
    check(!f.amount(), "null, internal and foreign district");
    resources.OnDistrictConstructed(&district);
    check(f.amount() == 3, "district grants");
    resources.OnDistrictPillaged(&district);
    check(!f.amount(), "district pillage");
    resources.OnDistrictRepaired(&district);
    state.pillaged = true;
    resources.OnDistrictDestroyed(&district);
    state.pillaged = state.complete = false;
    resources.OnDistrictDestroyed(&district);
    check(f.amount() == 3, "destroy requires complete and intact");
    state.complete = true;
    resources.OnDistrictDestroyed(&district);
    check(!f.amount(), "destroy removes extraction");
    int grants = 0;
    f.signals.district_grants = [&](GameCore::Player::Instance& p, DistrictWork* site, bool fresh) {
        check(&p == &f.owner && &district == site && !fresh && f.amount() == 3, "resources before districts");
        ++grants;
    };
    auto& e = f.events();
    e.OnDistrictConstructed(&district, false);
    e.OnDistrictPillaged(&district);
    check(!f.amount() && grants == 1, "district forwarded");
    e.OnDistrictRepaired(&district);
    check(f.amount() == 3, "repair forwarded");
    e.OnDistrictDestroyed(&district);
    check(!f.amount(), "destruction forwarded");
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    f.game.local_observer = 0;
    Harvest::World harvest{f.builder, sight};
    harvest.resource_count = harvest.land_resource_count = {1,0};
    f.signals.harvest = &harvest;
    f.defs.resources[0].class_hash = PlotYield::artifact_class;
    resources.OnDistrictConstructed(&district);
    check(!f.amount() && f.plot.resource == -1 && !f.tile.resource_count && !harvest.resource_count[0],
          "artifacts cleared instead of stockpiled");
}

void buildings() {
    Fixture f;
    auto& row = f.buildings[0];
    row.requires_placement = row.rules.wonder = true;
    row.tech_era = 0;
    row.civic_era = 1;
    check(f.signals.GetEraOfPrereqs(0, f.config) == 1 && f.signals.GetEraOfPrereqs(-1, f.config) == -1,
          "later prerequisite chronology");
    f.config.eras[1].chronology = 0;
    check(f.signals.GetEraOfPrereqs(0, f.config) == 0, "technology wins tie");
    f.config.eras[1].chronology = 1;
    f.plot.resource = 0;
    f.tile.resource_count = 2;
    ResourceEvents resources{f.signals, 0};
    resources.OnBuildingConstructed(&f.city, 0, f.p->index, false);
    check(f.amount() == 2, "placed building extracts even on transfer");
    resources.OnBuildingDestroyed(&f.city, 0, f.p->index, true);
    resources.OnBuildingConstructed(nullptr, 0, f.p->index, true);
    resources.OnBuildingConstructed(&f.city, -1, f.p->index, true);
    check(!f.amount(), "placed building removal and missing definitions");
    f.policies.governments = {{{}, -1, 0, 0}};
    f.policies.policies.resize(1);
    f.policies.buildings = {{true,0}};
    Policies::PlayerPolicies policies{f.policies};
    policies.current = 0;
    policies.policy_change_turn = 2;
    Policies::Context context{f.policies, f.culture, f.civ, f.techs, f.tech};
    f.active.culture_turn.policies = &policies;
    f.active.culture_turn.context = &context;
    f.tech.free_boost_wonder_era = f.civ.free_civic_boost_wonder_era = 1;
    UnlockBuildingPolicy(f.active, 1, 0);
    TechBuildingConstructed(f.active, f.game, 0, 1, 0, true);
    CivicBuildingConstructed(f.active, f.game, 0, 0, 0, false);
    check(!f.gameplay.calls && !policies.HasPolicy(0), "foreign building and transfer guards");
    std::vector<Id> order;
    f.active.culture_turn.report = [&](Simulation::Civics::Report report, Id) {
        if (report == Simulation::Civics::Report::policy_unlocked) {
            check(f.amount() == 2 && !policies.HasPolicy(0), "report before unlock");
            order.push_back(1);
        } else if (report == Simulation::Civics::Report::policy_locked) {
            check(!f.amount() && policies.HasPolicy(0), "resource before policy removal");
            order.push_back(3);
        }
    };
    f.signals.building_grants = [&](GameCore::Player::Instance&, GameCore::City::Instance*, Id, Id, bool constructed) {
        check(constructed && policies.HasPolicy(0) && f.civ.completed_this_turn &&
              policies.policy_change_turn == -1 && !f.gameplay.calls, "districts before wonder boosts");
        order.push_back(2);
    };
    f.events().OnBuildingConstructed(&f.city, 0, f.p->index, true);
    check(f.gameplay.calls == 2 && f.tech.boost_triggered[1] && f.civ.boost_triggered[1], "wonder grants");
    f.events().OnBuildingDestroyed(&f.city, 0, f.p->index, false);
    check(order == std::vector{1,2,3} && !policies.HasPolicy(0), "revoke policy");
}

void improvements_and_history() {
    Fixture f;
    f.plot.resource = 0;
    f.tile.resource_count = 2;
    auto& e = f.events();
    e.OnImprovementConstructed(f.p, {0, 0, -1, false});
    check(f.amount() == 2, "construct improvement");
    e.OnImprovementPillaged(f.p, 0);
    e.OnImprovementDestroyed(f.p, 0, 0, true);
    check(!f.amount(), "destroy pillaged improvement");
    e.OnImprovementRepaired(f.p, 0);
    check(f.amount() == 2, "repair improvement");
    e.OnImprovementDestroyed(f.p, 0, 0, false);
    check(!f.amount(), "remove improvement");
    f.builder.SetImprovementType(f.p, 0, 0, -1, false);
    check(f.amount() == 2, "builder single delivery");
    f.builder.SetImprovementPillaged(f.p->location.x, f.p->location.y, true, GameCore::PlayerTypes(-1));
    check(!f.amount(), "pillage single delivery");
    f.builder.SetImprovementPillaged(f.p->location.x, f.p->location.y, false, GameCore::PlayerTypes(-1));
    check(f.amount() == 2, "repair single delivery");
    f.builder.SetImprovementType(f.p, -1, 0, -1, false);
    check(!f.amount(), "builder removal delivery");
    GameCore::Player::Congress observer;
    observer.id = 0;
    observer.met.insert(1);
    GameCore::Player::Stats stats{f.treasury, observer};
    f.active.stats = &stats;
    f.plot.owner = 1;
    e.OnFeatureRemoved(f.p, 4);
    e.OnFeaturePlaced(f.p, 2);
    check(!stats.history.observations.forests[1], "nonforest");
    e.OnFeaturePlaced(f.p, 0x0a220944);
    e.OnNationalParkConstructed(1, {2,2});
    GameCore::Unit::Instance unit{1, 4, 12};
    f.signals.camp = 2;
    e.OnImprovementDestroyedByUnit(2, &unit);
    const auto& seen = stats.history.observations;
    check(seen.camps[1] == 1 && seen.removed[1] == 1 && seen.forests[1] == 1 && seen.parks[1] == 1,
          "reported history for known player");
    check(!f.gameplay.calls, "no random draws for terrain callbacks");
}

void archived_order() {
    // linux-international-trade/inputs-1/turn-trade-callbacks.json
    // resource_started lists these owners in order. Probe adjacent pairs
    // with synthetic transfers in reverse order to distinguish the two.
    Fixture f;
    constexpr std::array<Id, 4> owners{0, 1, 62, 63};
    std::array<std::optional<GameCore::Player::Resources>, 4> stocks;
    std::array<std::optional<PlayerUpkeep>, 4> players;
    std::vector<Id> called;
    for (std::size_t i = 0; i < owners.size(); ++i) {
        const auto id = owners[i];
        auto& stock = stocks[i].emplace(Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(2));
        auto& player = players[i].emplace(f.techs, f.tech, f.treasury, f.culture, f.civ, f.influence, stock);
        player.resource_effects.amount_changed = [&, id](Id, ResourceOwnership, Id) { called.push_back(id); };
        if (id) {
            f.config.slots[id] = GameCore::Configuration::Player::Instance{1, 1, 2, id == 1 ? major : id == 62 ? free_cities : barbarian};
            f.game.ManagerInitializePlayer(id, -1)->InitializeListeners(f);
        }
        f.game.players[id].upkeep = &player;
    }
    for (std::size_t i = 1; i < owners.size(); ++i)
        f.signals.resource_traded.Emit(0, {owners[i], 42}, {owners[i-1], 1});
    check(called == std::vector{0,1,1,62,62,63} && !f.gameplay.calls, "archived resource subscriber order");
}

void trade_and_diplomacy() {
    Fixture f;
    auto& e = f.events();
    constexpr WorkerCityID from{0,42}, to{1,8};
    ResourceEvents resources{f.signals, 0};
    std::vector<Id> deltas;
    f.active.resource_effects.amount_changed = [&](Id, ResourceOwnership kind, Id delta) {
        check(kind == Owned, "traded ownership");
        deltas.push_back(delta);
    };
    resources.OnResourceTraded(f.stock, f.active.resource_effects, -1, to, from);
    resources.OnResourceTraded(f.stock, f.active.resource_effects, 0, from, from);
    e.OnResourceTraded(0, to, from);
    check(f.amount() == 1 && deltas == std::vector{-1,1,1}, "same-owner debit before credit");

    GameCore::Trade::Manager trade{f.map};
    trade.players[0].owner = 0;
    trade.players[1].owner = 1;
    f.active.trade.emplace(TradeUpkeep{trade, 0});
    trade.players[0].meeting_capacity = 2;
    e.OnPlayersMet(0, 1);
    check(trade.players[0].capacity == 2, "meeting trade capacity");
    GameCore::City::Trade target{to};
    Research::BoostWorld boosts{f.techs, f.culture};
    boosts.player = [&](Id) { return Research::BoostPlayer{f.tech, f.civ, f.active.research_effects}; };
    trade.boosts = &boosts;
    trade.gameplay = &f.gameplay;
    trade.players[0].free_tech = 1;
    e.OnTradePostToBeCreated(&target, 0);
    e.OnTradePostToBeCreated(&target, 0);
    check(trade.players[0].granted_tech[1] && f.gameplay.calls == 1, "first post only");

    GameCore::Game::DiplomaticRelations relations{3};
    std::array<GameCore::Player::Diplomacy,3> diplomacy{};
    std::array<DismissalCommands::Player,3> levy{};
    std::array<GameCore::Player::Influence,3> accounts{};
    Influence::EnvoyOrders orders{relations};
    for (Id i = 0; i < 3; ++i) {
        diplomacy[i].player = i;
        relations.players[i] = &diplomacy[i];
        levy[i].level = Influence::CivilizationLevel{i != 1, i == 1};
        orders.players.emplace(i, Influence::EnvoyPlayer{i ? accounts[i] : f.influence, levy[i],
                               i == 1 ? Influence::Kind::minor : Influence::Kind::major});
    }
    orders.ever_alive = orders.alive = {0,1,2};
    f.signals.envoys = &orders;
    relations.SetHasMet(0, 1, 1);
    f.influence.tokens_on_trade_route_started = 1;
    e.OnTradeRouteStarted(from, to);
    check(orders.players.at(1).received[0] == 1, "route grants envoy");
    auto& listener = orders.players.at(0);
    listener.received[1] = 2;
    e.OnPlayerDestroyed(1);
    check(!listener.received[1], "destroyed player loses envoys");
    f.city.original_capital = true;
    f.city.identity.original_owner = 0;
    listener.received[2] = 2;
    e.OnCityLiberated(1, &f.city);
    check(!listener.received[2], "liberation resets original capital");
    levy[0].suzerain = 1;
    std::vector<Id> order;
    f.signals.diplomacy_war = [&](GameCore::Player::Instance& owner, Id a, Id b, Hash kind, bool joint) {
        check(&owner == &f.owner && a == 1 && b == 2 && kind == 17 && joint, "diplomacy arguments");
        order.push_back(1);
    };
    orders.declare_war = [&](Id, Id b, Hash, bool, bool, bool) { order.push_back(b); };
    orders.make_peace = [&](Id, Id b, bool) { order.push_back(-b); };
    e.OnWarDeclared(1,2,17,true);
    e.OnPeaceDeclared(1,2);
    check(order == std::vector{1,2,-2}, "diplomacy precedes influence");
    Deals::Context deals;
    f.defs.resources[0].class_name = "RESOURCECLASS_LUXURY";
    GameCore::Player::Resources other{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(2)};
    std::array<std::optional<GameCore::Definition::Resource_Consumption>, 2> rows{};
    deals.consumption = rows;
    deals.definitions = &f.defs;
    deals.players.emplace(0, Deals::Player{f.treasury, f.active.gold, f.stock});
    deals.players.emplace(1, Deals::Player{f.treasury, f.active.gold, other});
    orders.deals = &deals;
    e.OnPlayerResourcesChanged(0,0,Owned,3);
    check(other.GetResourceAmount(0, Imported) == 3, "suzerain import");
    f.active.resource_effects.amount_changed = [&](Id type, ResourceOwnership kind, Id delta) {
        f.signals.resources_changed.Emit(0, type, kind, delta);
    };
    f.signals.resource_traded.Emit(0, from, to);
    check(!f.amount() && other.GetResourceAmount(0, Imported) == 2, "trade debit updates suzerain");
}
} // namespace

int main() {
    try {
        game_access();
        locks();
        game_signal_teardown();
        lifecycle();
        player_reset();
        project_points();
        research_and_era();
        government_and_city();
        acquisitions();
        district_resources();
        buildings();
        improvements_and_history();
        archived_order();
        trade_and_diplomacy();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
