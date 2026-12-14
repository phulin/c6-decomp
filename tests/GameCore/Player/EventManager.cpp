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
using namespace c6;
using namespace c6::initialization;
using enum ResourceOwnership;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture, combat::HealthEffects {
    GameSignals& signals = game.GetSignals();
    Player& owner = game.players[0];
    PlayerResources stock{Economic{100}, std::vector<std::optional<ResourceConsumption>>(2)};
    Treasury treasury{0};
    influence::PlayerInfluence influence{};
    research::PlayerTechs tech{techs};
    civics::PlayerCulture civ{culture};
    PlayerUpkeep active{techs, tech, treasury, culture, civ, influence, stock};
    unit_pillage::World pillage{builder, *this};
    std::array<ZoningDefinition, 2> districts{};
    std::array<BuildingDefinition, 1> buildings{};
    std::vector<Id> agendas{};
    std::function<void()> selecting{};

    Fixture() {
        techs.definitions = {{25, 0}, {40, 1}};
        techs.eras = {{0, {0}}, {1, {1}}};
        techs.nodes = {{0, true, 25*256}, {1, true, 40*256}};
        techs.iteration = {0,1};
        techs.boosts = {{0, 40}, {1, 40}};
        culture.definitions = {{20, 0}, {30, 1}};
        culture.eras = {{0, {0}}, {1, {1}}};
        culture.nodes = {{0, true, 20*256}, {1, true, 30*256}};
        culture.iteration = {0,1};
        culture.boosts = {{0,40}, {1,40}};
        tech = research::PlayerTechs{techs};
        civ = civics::PlayerCulture{culture};
        active.research_effects.player = civ.owner = 0;
        active.research_effects.game_signals = civ.game_signals = &signals;
        game.InitializePlayerManager();
        owner.upkeep = &active;
        config.eras = {{0x123400, 0}, {0x123401, 1}};
        config.slots[0] = Slot{3, 1, 2, major};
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
    void Kill(combat::MeleeUnit&, bool, Id) override {}
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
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
    modifiers::ModifierSystem system;
    game.game_effects = &system;
    check(read.GetGameEffects() == &system && game.GetGameEffects() == &system, "modifier state");
    check(!game.GetVictoryManager() && !read.GetVictoryManager() && !game.EditVictoryManager(), "missing victory");
    visibility::Manager sight{game};
    harvest::World land{f.builder, sight};
    terrain::Builder terrain{land, f.world};
    map::Instance map{f.map, terrain};
    game.map_instance = &map;
    check(game.GetMap() == &map && read.GetMap() == &map && game.EditMap() == &map, "map");
}

void locks() {
    Fixture f;
    auto& game = f.game;
    std::vector<bool> events;
    auto release = game.GetSignals().state_locked.Subscribe([&](bool locked) {
        check(found_city::IsGameStateLocked(game) == locked, "lock visible during signal");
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

void lifecycle() {
    PlayerSignals local;
    check(local.civic_completed.Empty() && local.tech_added.Empty() && local.era_changed.Empty() &&
          local.unit_created.Empty() && local.district_destroyed.Empty() && local.project_advanced.Empty() &&
          local.yield_bonus_q8.empty() && !local.request_camp_location.GetSubscriptionCount() && local.do_turn.empty() &&
          local.changed_diplomatic_state.Empty() && local.unit_event.Empty(), "empty player channels");
    auto release = local.project_advanced.Subscribe([](Id, Hash) {});
    check(!local.project_advanced.Empty() && local.building_created_in_city.Empty() &&
          PlayerSignals{}.project_advanced.Empty(), "local signal storage is independent");
    release();
    GameSignals fresh;
    check(!fresh.map_initialized.count && fresh.game_started.Empty() && fresh.unit_created.Empty() &&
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
        Player other;
        other.player_signals = std::make_unique<PlayerSignals>();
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
    f.signals.project_points = [&](Player& p, Id project, Hash amount) {
        check(&p == &f.owner && project == 5 && amount == UINT32_MAX, "local project");
        order.push_back(1);
    };
    f.signals.person_points = [&](Player& p, StartingUnit* unit, Id person, Id yield, Id cost) {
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
    trade::Manager routes(f.map);
    f.active.trade.emplace(routes, 0);
    auto& trader = routes.players[0];
    trader.capacity = 4;
    trader.definitions = {3, 7, 5};
    f.stock.ChangeResourceAmount(0, Owned, 7);
    f.treasury.SetGoldBalance(900);
    f.tech.queue = {1};
    f.civ.queue = {0};
    policies::PlayerPolicies policies(f.policies);
    policies::Context context{f.policies, f.culture, f.civ, f.techs, f.tech};
    f.active.culture_turn.policies = &policies;
    f.active.culture_turn.context = &context;
    diplomacy::DiplomaticRelations relations{2};
    dismissal_commands::Player levy;
    influence::EnvoyOrders orders{relations};
    auto& envoys = orders.players.emplace(0, influence::EnvoyPlayer{
        f.influence, levy, influence::Kind::major}).first->second;
    envoys.Initialize(0, 2);
    f.signals.envoys = &orders;
    envoys.received[1] = f.influence.tokens_to_give = envoys.yield_per_given_token[1] = 3;
    great_people::GreatPeople people;
    people.classes.resize(2);
    great_people::Player owner{.id = 0};
    great_people::GreatPeoplePoints points{people, &owner};
    f.active.great_people.emplace(points, f.defs.types);
    points.ChangeFreeGreatPersonPoints(4);
    identity::Player player;
    identity::Context world;
    governors::Rules rules;
    governors::Governors governors{player, world, rules};
    governors.considered = true;
    f.active.governors = &governors;
    congress::Player voter;
    stats::Stats stats{f.treasury, voter};
    voter.victory_points_q8 = 512;
    f.active.stats = &stats;
    influence::Player participant{0};
    quests::PlayerQuests quests;
    quests.Initialize(participant, true);
    f.active.quests = &quests;
    const auto* events = f.owner.EditEvents();
    check(f.owner.Reset() && !f.amount() && !f.treasury.GetGoldBalance() &&
          f.tech.queue.empty() && f.civ.queue.empty() && !trader.capacity && trader.definitions.terrains == 5 &&
          f.owner.EditEvents() == events && !f.signals.players_met.Empty() &&
          !f.gameplay.calls && f.gameplay.seed == 1 && !f.map_rng.calls,
          "reset uses live upkeep and retains event listeners");
    check(!envoys.received[1] && !f.influence.tokens_to_give && f.influence.initialized &&
          envoys.yield_per_given_token == std::vector<Id>(2) && !voter.victory_points_q8 &&
          !points.GetFreeGreatPersonPoints() && !governors.considered && quests.archive_id == 0x1e0000,
          "envoys, stats, points and governors reset with quest archive retained");
    f.game.grants = &f.grants;
    f.game.UninitializePlayerInstance(0);
    check(!f.influence.initialized && quests.archive_id == UINT32_MAX, "detached influence and quests");
    envoys.received[1] = voter.victory_points_q8 = 9;
    check(f.game.InitializePlayerInstance(0, 3) && f.influence.initialized && !envoys.received[1] &&
          !voter.victory_points_q8 && stats.GetPlayer() == &f.grants.State(0) &&
          quests.archive_id == 0x1e0000 && !f.gameplay.calls && !f.map_rng.calls,
          "rebinding the same upkeep after a previous game");
}

void project_points() {
    Fixture f;
    using great_people::CityView;
    great_people::GreatPeople game;
    game.classes.resize(2);
    ProjectDefinition projects[2]{};
    projects[0].prerequisite_district = 1;
    projects[1].present = false;
    game.projects = projects;
    game.project_rules = {{1, 0, 90}, {0, -1, 90}, {0, 0, 7, 1, 200}, {0, 1, 4}, {0, 0, -3, 4, 100}};
    CityView view{.record = &f.city};
    great_people::Player owner{.id = 0, .alive = true, .can_earn_great_people = true, .cities = {&view, 1}};
    great_people::GreatPeoplePoints points{game, &owner};
    f.active.great_people.emplace(points, f.defs.types);
    points.SetGreatPersonClassNoPoints(1, true);
    f.tech.SetTech(f.techs, 1, true);
    f.owner.EditDynamicProperties()[0x27be6039].Set(20);
    auto& city = f.city;
    city.districts.world = &f.cities;
    plot_yield::DistrictState state{1, true};
    DistrictWork district{state, f.p->index};
    PlayerDistrictProduction player{f.districts, {}};
    DistrictProduction districts{player, f.yields, {&district}};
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
    f.config.slots[1] = Slot{3, 3, 4, free_cities};
    auto& minor = *f.game.ManagerInitializePlayer(1, -1);
    research::PlayerTechs tech{f.techs};
    civics::PlayerCulture culture{f.culture};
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

    trade::Manager trade{f.map};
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
    const influence::Government governments[]{{2, 40, 1}};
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
    policies::PlayerPolicies policies{f.policies};
    policies::Context government{f.policies, f.culture, f.civ, f.techs, f.tech};
    check(policies.SetCurrentGovernment(government, 0) && policies.SetCurrentGovernment(government, 0) &&
          f.influence.points_threshold == 40, "government signals retract before reenactment");
    identity::Player player;
    identity::Context world;
    governors::Rules rules;
    governors::Governors governors{player, world, rules};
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
    visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    resource_reveal::Builder reveal{f.game, sight, f.yields};
    resource_reveal::Resources resources{reveal, f.builder, 0, f.viewer};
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
    plot_yield::DistrictState state{1, true};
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
    f.signals.district_grants = [&](Player& p, DistrictWork* site, bool fresh) {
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
    visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    f.game.local_observer = 0;
    harvest::World harvest{f.builder, sight};
    harvest.resource_count = harvest.land_resource_count = {1,0};
    f.signals.harvest = &harvest;
    f.defs.resources[0].class_hash = plot_yield::artifact_class;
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
    policies::PlayerPolicies policies{f.policies};
    policies.current = 0;
    policies.policy_change_turn = 2;
    policies::Context context{f.policies, f.culture, f.civ, f.techs, f.tech};
    f.active.culture_turn.policies = &policies;
    f.active.culture_turn.context = &context;
    f.tech.free_boost_wonder_era = f.civ.free_civic_boost_wonder_era = 1;
    UnlockBuildingPolicy(f.active, 1, 0);
    TechBuildingConstructed(f.active, f.game, 0, 1, 0, true);
    CivicBuildingConstructed(f.active, f.game, 0, 0, 0, false);
    check(!f.gameplay.calls && !policies.HasPolicy(0), "foreign building and transfer guards");
    std::vector<Id> order;
    f.active.culture_turn.report = [&](civics::Report report, Id) {
        if (report == civics::Report::policy_unlocked) {
            check(f.amount() == 2 && !policies.HasPolicy(0), "report before unlock");
            order.push_back(1);
        } else if (report == civics::Report::policy_locked) {
            check(!f.amount() && policies.HasPolicy(0), "resource before policy removal");
            order.push_back(3);
        }
    };
    f.signals.building_grants = [&](Player&, found_city::Record*, Id, Id, bool constructed) {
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
    congress::Player observer;
    observer.id = 0;
    observer.met.insert(1);
    stats::Stats stats{f.treasury, observer};
    f.active.stats = &stats;
    f.plot.owner = 1;
    e.OnFeatureRemoved(f.p, 4);
    e.OnFeaturePlaced(f.p, 2);
    check(!stats.history.observations.forests[1], "nonforest");
    e.OnFeaturePlaced(f.p, 0x0a220944);
    e.OnNationalParkConstructed(1, {2,2});
    StartingUnit unit{1, 4, 12};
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
    std::array<std::optional<PlayerResources>, 4> stocks;
    std::array<std::optional<PlayerUpkeep>, 4> players;
    std::vector<Id> called;
    for (std::size_t i = 0; i < owners.size(); ++i) {
        const auto id = owners[i];
        auto& stock = stocks[i].emplace(Economic{100}, std::vector<std::optional<ResourceConsumption>>(2));
        auto& player = players[i].emplace(f.techs, f.tech, f.treasury, f.culture, f.civ, f.influence, stock);
        player.resource_effects.amount_changed = [&, id](Id, ResourceOwnership, Id) { called.push_back(id); };
        if (id) {
            f.config.slots[id] = Slot{1, 1, 2, id == 1 ? major : id == 62 ? free_cities : barbarian};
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

    trade::Manager trade{f.map};
    trade.players[0].owner = 0;
    trade.players[1].owner = 1;
    f.active.trade.emplace(TradeUpkeep{trade, 0});
    trade.players[0].meeting_capacity = 2;
    e.OnPlayersMet(0, 1);
    check(trade.players[0].capacity == 2, "meeting trade capacity");
    trade::CityTrade target{to};
    research::BoostWorld boosts{f.techs, f.culture};
    boosts.player = [&](Id) { return research::BoostPlayer{f.tech, f.civ, f.active.research_effects}; };
    trade.boosts = &boosts;
    trade.gameplay = &f.gameplay;
    trade.players[0].free_tech = 1;
    e.OnTradePostToBeCreated(&target, 0);
    e.OnTradePostToBeCreated(&target, 0);
    check(trade.players[0].granted_tech[1] && f.gameplay.calls == 1, "first post only");

    diplomacy::DiplomaticRelations relations{3};
    std::array<diplomacy::PlayerDiplomacy,3> diplomacy{};
    std::array<dismissal_commands::Player,3> levy{};
    std::array<influence::PlayerInfluence,3> accounts{};
    influence::EnvoyOrders orders{relations};
    for (Id i = 0; i < 3; ++i) {
        diplomacy[i].player = i;
        relations.players[i] = &diplomacy[i];
        levy[i].level = influence::CivilizationLevel{i != 1, i == 1};
        orders.players.emplace(i, influence::EnvoyPlayer{i ? accounts[i] : f.influence, levy[i],
                               i == 1 ? influence::Kind::minor : influence::Kind::major});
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
    f.signals.diplomacy_war = [&](Player& owner, Id a, Id b, Hash kind, bool joint) {
        check(&owner == &f.owner && a == 1 && b == 2 && kind == 17 && joint, "diplomacy arguments");
        order.push_back(1);
    };
    orders.declare_war = [&](Id, Id b, Hash, bool, bool, bool) { order.push_back(b); };
    orders.make_peace = [&](Id, Id b, bool) { order.push_back(-b); };
    e.OnWarDeclared(1,2,17,true);
    e.OnPeaceDeclared(1,2);
    check(order == std::vector{1,2,-2}, "diplomacy precedes influence");
    deals::Context deals;
    f.defs.resources[0].class_name = "RESOURCECLASS_LUXURY";
    PlayerResources other{Economic{100}, std::vector<std::optional<ResourceConsumption>>(2)};
    std::array<std::optional<ResourceConsumption>, 2> rows{};
    deals.consumption = rows;
    deals.definitions = &f.defs;
    deals.players.emplace(0, deals::Player{f.treasury, f.active.gold, f.stock});
    deals.players.emplace(1, deals::Player{f.treasury, f.active.gold, other});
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

// XP2 test 0x2695140 Signals::~Signals
