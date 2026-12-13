#include "construction_fixture.hpp"
#include "c6/world_turn.hpp"
#include "c6/culture_components.hpp"
#include "c6/emergency.hpp"
#include "c6/heroes.hpp"
#include "c6/monopolies.hpp"
#include "c6/quests.hpp"
#include "c6/random_events.hpp"
#include "c6/trade.hpp"
#include "c6/yield_monitor.hpp"
#include "c6/unit_activation.hpp"
#include "c6/weather.hpp"
#include "c6/capabilities.hpp"
#include "c6/deals.hpp"
#include "c6/elimination.hpp"
#include "c6/eras.hpp"
#include "c6/game_stream.hpp"
#include "c6/game_instance.hpp"
#include "c6/history.hpp"
#include "c6/message_stream.hpp"
#include "c6/property_stream.hpp"
#include "c6/messages.hpp"
#include "c6/player_stream.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/player_events.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
using namespace c6;
using namespace c6::initialization;
using R = GameRecord;
using S = RestoreStep;
using message_stream::Write;

void check(bool value, const char* what) {
    if (!value) throw std::runtime_error(what);
}

auto rng(const Random& r) { return std::tuple(r.seed, r.calls, r.resets, r.sync, r.locks); }

struct Fixture : test::ConstructionFixture, TurnEffects {
    using test::ConstructionFixture::world;
    messages::Manager messages;
    messages::Context queue_context{messages, processor, *this};
    messages::PauseState pause;
    deals::Context deal_context{};
    deals::Manager deals{deal_context};
    PlayerStream players{config};
    GameStream stream{game, *this, pause, deals};
    ContextStream context{stream};
    city_transfer::World transfers{cities};
    std::map<Id, city_transfer::Player> owners;
    std::map<Id, city_transfer::Roster> rosters;
    std::vector<R> records;
    std::vector<S> steps;
    std::vector<Id> order, activated;
    int paused_reports = 0, waits = 0;
    bool phase_report = false;

    Fixture() {
        game.messages = &messages;
        for (auto id : {0, 1, 4}) config.slots[id] = Slot{3, 123, 345, initialization::major};
        queue_context.broadcast = [&](std::string_view bytes) {
            queue_context.QueueMessage(processor.local_player, bytes);
        };
        stream.write_player = [&](std::ostream& out, const initialization::Player& player) {
            players.WritePrefix(out, player);
        };
        stream.read_player = [&](std::istream& in, initialization::Player& player) {
            check(players.ReadPrefix(in, player) == 47, "player prefix");
            auto& owner = owners.try_emplace(player.id, transfers, player.id).first->second;
            rosters.erase(player.id);
            rosters.try_emplace(player.id, owner);
        };
        stream.write = [&](R record, std::ostream& out) {
            records.push_back(record);
            out.put(static_cast<char>(record));
        };
        stream.read = [&](R record, std::istream& in) {
            check(in.get() == static_cast<int>(record), "wrong owner or misaligned stream");
            records.push_back(record);
            if (record == R::game_effects) check(waits > 0, "wait for jobs before effects");
        };
        stream.run = [&](S step) {
            steps.push_back(step);
            if (step == S::analysis) order.push_back(-10);
            if (step == S::rules) order.push_back(-20);
            if (step == S::global_ai) order.push_back(-30);
        };
        game.player_lifecycle.post_load = [&](PlayerPostLoad step, Id id) {
            if (step == PlayerPostLoad::targets) order.push_back(id);
        };
        stream.leader_type = [&](const initialization::Player& player) {
            order.push_back(100 + player.id);
            return 1;
        };
    }

    void Run(Step step, Id id, Id) override {
        if (step == Step::deals) deals.Initialize();
        if (step == Step::global_defeats) order.push_back(-21);
        if (step == Step::player_victory) order.push_back(10 + id);
        if (step == Step::load_gameplay_scripts) order.push_back(-50);
        if (step == Step::free_cities_player) {
            if (!rosters.contains(id)) {
                auto& owner = owners.try_emplace(id, transfers, id).first->second;
                rosters.try_emplace(id, owner);
            }
            order.push_back(200 + id);
        }
        if (step == Step::register_xp2_commands)
            messages.BindTurns(processor, *this, [&] { return pause.IsPaused(); });
    }
    void WaitForJobs() override { ++waits; }
    void ReportLastTurnPhaseType(Hash, Configuration&) override {
        order.push_back(-40);
        phase_report = true;
    }
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id id, bool) override { activated.push_back(id); }
    void DoTurn(Id) override {}
    void DoInactiveAITurn(Id) override {}
    void ReportTurn(TurnReport r) override {
        if (r.type == TurnReport::Type::paused_completion) ++paused_reports;
    }
    Id EndTurnBlockingState(Id, bool) override { return 0; }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override {}
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override {}
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}

    void start() {
        game.InitializeGame();
        for (Id id : {4, 0, 1}) {
            game.ManagerInitializePlayer(id, -1)->score = 200 + id;
            processor.players[id].simultaneous = false;
        }
        game.InitializeAliveState(4, false);
        game.InitializeLists();
        game.InitializeLocalPlayer();
        processor.Update(*this);
        processor.Update(*this);
        check(queue_context.PlayerDecisionReady(0), "source ready");
        processor.turn = 333;
        game.max_turns = 600;
        gameplay.Initialize(112233);
        gameplay.Get(19);
        gameplay.Get(20);
        gameplay.SetSynchronous(true);
        gameplay.Reseed(555);
        deals.next_id = 3321;
        activated.clear();
    }

    void complete() {
        check(!queue_context.RequestEndTurnIfReady(1) && queue_context.RequestEndTurnIfReady(0),
              "only the active player can queue an order");
        queue_context.ProcessMessages();
    }
};

struct InstanceHost : Fixture {
    GameState* state = nullptr;
    void Run(Step step, Id id, Id arg) override {
        if (step == Step::register_xp2_commands)
            messages.BindTurns(state->processor, *this, [this] { return state->pause.IsPaused(); });
        else Fixture::Run(step, id, arg);
    }
    void Attach(GameState& owned) {
        state = &owned;
        state->game.messages = &messages;
    }
};

struct Envoys final : influence::EnvoyEffects {
    Id GetSuzerain(Id) const override { return -1; }
    Id GetTokensReceived(Id, Id) const override { return 0; }
    Id GetVirtualTokensReceived(Id, Id) const override { return 0; }
    Id GetCurrentGovernment(Id) const override { return -1; }
    bool HasAnyRoute(Id, Id) const override { return false; }
    Id GetReligionInMajorityOfCities(Id) const override { return -1; }
    void ChangeTokensReceived(Id, Id, Id) override {}
    void LogTokenGiven(Id, Id, bool) override {}
};

void world_registry() {
    namespace cc = components;
    InstanceHost f;
    cc::XP2Context parent;
    cc::XP2Game owner(parent, [](cc::Group, std::string_view) -> cc::Factory {
        return [] { return std::make_unique<cc::Component>(); };
    }, f.config, f.map_rng, f);
    auto& state = *owner.state;
    auto& game = state.game;
    auto& turns = state.processor;
    auto& world = state.world;
    f.Attach(state);
    state.BindWorldTurn(f);
    check(f.TurnEffects::world == &world && &world.gameplay == &game.gameplay, "owned world binding");
    const auto untouched = rng(game.gameplay);
    owner.RegisterComponents();
    const auto registered = owner.factories.size();
    Envoys envoys;
    trade::Manager routes{f.map};
    world::Quests records;
    quests::Manager quests{records, state.gameplay, envoys};
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras eras{game, people, f.techs, f.culture, scores};
    congress::Manager session;
    diplomacy::Manager diplomacy;
    emergency::Manager emergencies{session, diplomacy};
    identity::Context identity;
    heroes::Manager heroes{identity};
    auto bind = [&]<class Component>(const char* name, auto& manager, Hash& index, Hash& hash) {
        check(!Component::Edit(owner), "no live manager before creation");
        const auto expected = index;
        Component::RegisterComponent(owner, name,
            [&manager] { return std::make_unique<Component>(manager); });
        check(index == expected && index < registered && hash == MakeHash(name) &&
              owner.factories.at(index).name == name, "re-registration preserves the native index and hash");
    };
    check(!cc::TradeComponent::Get(owner), "trade absent before component creation");
    bind.operator()<cc::TradeComponent>("TradeManager", routes, owner.trade_index, owner.trade_hash);
    bind.operator()<cc::QuestsComponent>("GameQuests", quests, owner.quests_index, owner.quests_hash);
    bind.operator()<cc::ErasComponent>("GameEras", eras, owner.eras_index, owner.eras_hash);
    bind.operator()<cc::EmergencyComponent>("EmergencyManager", emergencies,
                                           owner.emergency_index, owner.emergency_hash);
    bind.operator()<cc::CongressComponent>("WorldCongress", session, owner.congress_index, owner.congress_hash);
    bind.operator()<cc::HeroesComponent>("HeroesManager", heroes, owner.heroes_index, owner.heroes_hash);
    using Faith = religion::GameReligionComponent;
    check(!Faith::Edit(owner), "no religion before creation");
    Faith::RegisterComponent(owner, "GameReligion", [&] { return std::make_unique<Faith>(f.religions, f.faith); });
    check(owner.religion_index == 10 && owner.religion_hash == MakeHash("GameReligion") &&
          owner.factories.size() == registered, "religion registration replaces the original factory");
    cc::GreatPeopleComponent::RegisterComponent(owner, "GreatPeople", [&] {
        return cc::GreatPeopleComponent::CreateComponent(game, people);
    });
    ResourceClimate fuel;
    climate::Manager::RegisterComponent(owner, "GameClimate", [&] {
        return climate::Manager::CreateComponent(owner, fuel);
    });
    world::RandomEvents event_state;
    std::unique_ptr<random_events::Manager> events;
    random_events::Component::RegisterComponent(owner, "RandomEvents", [&] {
        events = std::make_unique<random_events::Manager>(*climate::Manager::Edit(owner));
        return random_events::Component::CreateComponent(event_state, *events);
    });
    diplomacy::DiplomaticRelations::RegisterComponent(owner, "DiplomaticRelations",
                                                      diplomacy::DiplomaticRelations::CreateComponent);
    monopolies::Manager::RegisterComponent(owner, "GameEconomic", [&] {
        auto manager = monopolies::Manager::CreateComponent();
        manager->world = &f.builder;
        return manager;
    });

    cc::Map empty{owner};
    empty.RegisterComponent("absent", [](cc::Map&) { return std::unique_ptr<cc::Component>{}; });
    check(!empty.GetComponentCount() && !empty.EditComponentByIndex(0), "map factory is not a live slot");
    empty.CreateComponents();
    check(empty.GetComponentCount() == 1 && !empty.EditComponentByIndex(0), "null map slot retains its index");
    map_turn::FeatureManager features{f.yields};
    map_turn::RiverManager rivers{f.yields};
    owner.resolve_map = [&](std::string_view name) -> cc::MapFactory {
        if (name == "Feature") return [&](cc::Map&) { return std::make_unique<cc::FeatureComponent>(features); };
        if (name == "River") return [&](cc::Map&) { return std::make_unique<cc::RiverComponent>(rivers); };
        return [](cc::Map&) { return std::make_unique<cc::MapComponent>(); };
    };
    owner.CreateComponents();
    check(owner.map->feature_index == 1 && map_turn::FeatureManager::Get(owner) == &features &&
          map_turn::FeatureManager::Edit(owner) == &features, "XP2 feature slot follows route");
    check(owner.map->GetComponentCount() == 6 && owner.map->EditComponentByIndex(1) ==
          owner.map->entries[1].instance.get() && !owner.map->EditComponentByIndex(6) &&
          !owner.map->EditComponentByIndex(UINT32_MAX), "exact map count and unsigned bounds");
    auto* route = dynamic_cast<cc::MapComponent*>(owner.map->EditComponentByIndex(0));
    check(route && route == owner.map->entries[0].instance.get(), "base map turn receiver");
    route->DoTurn();
    check(owner.map->GetComponentCount() == 6 && rng(state.gameplay) == untouched, "inert base map turn");
    check(cc::TradeComponent::Get(owner) == &routes && cc::TradeComponent::Edit(owner) == &routes &&
          cc::QuestsComponent::Edit(owner) == &quests &&
          cc::ErasComponent::Edit(owner) == &eras && cc::EmergencyComponent::Edit(owner) == &emergencies &&
          cc::CongressComponent::Edit(owner) == &session && cc::HeroesComponent::Edit(owner) == &heroes &&
          &Faith::Edit(owner)->world == &f.faith, "component edits resolve borrowed managers");
    auto reject = [&](auto edit, Hash& index) {
        auto old = std::exchange(index, 0);
        check(!edit(owner), "unrelated component type rejected");
        index = old;
    };
    reject(cc::TradeComponent::Get, owner.trade_index);
    reject(cc::TradeComponent::Edit, owner.trade_index);
    reject(cc::QuestsComponent::Edit, owner.quests_index);
    reject(cc::ErasComponent::Edit, owner.eras_index);
    reject(cc::EmergencyComponent::Edit, owner.emergency_index);
    reject(cc::CongressComponent::Edit, owner.congress_index);
    reject(cc::HeroesComponent::Edit, owner.heroes_index);
    reject(Faith::Edit, owner.religion_index);
    check(rng(state.gameplay) == untouched, "no registration or lookup draws");

    game.map = &f.map;
    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.sync_seed = 3;
    capabilities::Manager capabilities;
    capabilities.Initialize(capabilities::Rules{{0x7237dec9u, 0x72ce2afbu}});
    game.capability_manager = &capabilities;
    people.eras = {{0, 50}};
    people.classes.resize(1);
    people.individuals = {{0, 0}, {0, 0}};
    people.start_era = 0;
    game.InitializeGameInstance();
    for (Id id : {1, 0}) game.ManagerInitializePlayer(id, -1);
    game.InitializeLocalPlayer();
    check(game.GetAliveMajors() == std::vector<Id>{1, 0}, "allocation order differs from turn order");
    eras.Reset();
    session.Initialize(&world.congress);
    world.congress.turns_between_sessions = 20;
    session.rules.baseline = 2;
    for (Id id : game.GetAliveMajors()) session.players[id].id = id;
    emergencies.signals.emplace_back(0, congress::Emergency{}, 1);
    auto& relations = *diplomacy::DiplomaticRelations::Edit(owner);
    diplomacy::PlayerDiplomacy a, b;
    a.player = 0;
    b.player = 1;
    relations.players[0] = &a;
    relations.players[1] = &b;
    relations.SetHasMet(0, 1, 1);
    relations.grievance_decay_rate = 4;
    relations.ChangeGrievanceScore(0, 1, 11, 0);
    fuel.definitions[0] = {4, 500};
    fuel.ConsumeResource(0, 0, 2, 3, true);
    auto& climate = *climate::Manager::Edit(owner);
    routes.temporary.emplace_back();
    records.current = {{2, 1, 0, 3, 4, 1, 7, -1, -1}, {3, 1, 0, 3, 5, 2, 7, -1, -1}};
    plot_yield::River river{7, {3}, {{7, 1, 2, true}}};
    rivers.rivers = {&river};
    event_state.volcanoes.normal = {{2, 6, 5, {1}, {{6, 2, 1}}}};
    event_state.configured_realism = 3;
    event_state.choices.events = {{17}};
    std::vector<std::string> log;
    features.reports.revealed_state = [](int, int) { return 2; };
    features.reports.send = [&](const map_turn::Report& report) {
        check(!report.active && climate.first_resource_turn == -1, "map expiry before climate");
        log.emplace_back(report.type == map_turn::Report::Type::eruption ? "eruption" : "flood");
    };
    rivers.reports = features.reports;
    people.report_timeline = [&] {
        check(climate.first_resource_turn == 7 && routes.temporary.empty() && f.faith.pantheon_player == -1 &&
              records.current.size() == 2 && people.turn == 8 && state.gameplay_changed,
              "map, climate and trade precede timeline and the report observes the dirty RNG");
        log.emplace_back("timeline");
    };
    eras.effects.era_changed = [&](Id, Id) {
        check(f.faith.pantheon_player == 1 && records.completed.size() == 1 && event_state.choices.events.empty() &&
              a.GetGrievancesFromPlayer(1, relations) == 7 && !emergencies.signals.empty(),
              "religion, quests, events and grievance decay precede eras and emergency");
        log.emplace_back("era");
    };
    auto& economy = *monopolies::Manager::Edit(owner);
    heroes::Manager next_heroes{identity};
    economy.capability = [&](Hash) {
        check(emergencies.signals.empty() && session.players[1].favor == 2 &&
              session.players[0].this_co2 == 2 && session.average_last_co2 == 1,
              "Congress consumes current emissions and awards favor before economy");
        log.emplace_back("economy");
        owner.live.at(owner.heroes_index).instance = std::make_unique<cc::HeroesComponent>(next_heroes);
        return false;
    };
    next_heroes.track = [&](int turn, auto players, auto) {
        check(turn == 8 && players.size() == 2 && players[0].id == 1 && players[1].id == 0,
              "hero manager receives the live major order");
        log.emplace_back("heroes");
    };
    turns.turn = 7;
    turns.new_game = false;
    turns.turn_complete = turns.advance_turn = true;
    state.gameplay_changed = false;
    const auto map_before = rng(f.map_rng);
    f.processor.players[0].valid = true;
    try {
        f.processor.BeginTurn(f);
        throw std::runtime_error("accepted another game's processor");
    } catch (const std::invalid_argument&) {}
    check(log.empty() && !state.gameplay_changed && routes.temporary.size() == 1,
          "foreign processor rejected before any world work");
    turns.BeginTurn(f);
    check(log == std::vector<std::string>{"eruption", "eruption", "flood", "timeline", "era", "economy", "heroes"} &&
          turns.turn == 8 && turns.ActivePlayer() == 0 && world.features.manager == &features &&
          events->rivers == &rivers && world.relations == &relations && world.economy == &economy &&
          world.hero_manager == &next_heroes, "ordered world activation resolves each receiver at its call site");
    check(people.GetAvailablePersonByClass(0) == 1 && state.gameplay.calls == 1 &&
          state.gameplay.seed == 0xc5531b80 && state.gameplay_changed && rng(f.map_rng) == map_before,
          "single first-turn timeline draw from the owned synchronous stream");
    check(routes.turn == 8 && routes.ever_alive == game.GetWasEverAlive() && quests.turn == 8 &&
          quests.ever_alive == game.GetWasEverAlive() && records.current.empty() &&
          records.completed.front().id == 4 && events->alive_players == game.GetAlive() &&
          events->alive_majors == game.GetAliveMajors() && climate.realism == 3 &&
          event_state.GetExpectedGameTurns() == 500 && world.congress.era == 0 &&
          session.alive_majors == game.GetAliveMajors(), "current player lists and game settings");
    const auto after = rng(state.gameplay);
    state.gameplay_changed = false;
    routes.temporary.emplace_back();
    try {
        turns.BeginTurn(f);
        throw std::runtime_error("second begin accepted");
    } catch (const std::invalid_argument&) {}
    check(routes.temporary.size() == 1 && rng(state.gameplay) == after && !state.gameplay_changed,
          "rejected duplicate leaves the world and random streams alone");
    game.InitializeAliveState(1, false);
    game.InitializeLists();
    next_heroes.track = {};
    economy.capability = {};
    event_state.choices.events = {{9}};
    weather::Manager weather{*events};
    events->weather = &weather;
    climate.weather = &weather;
    climate.map = &f.yields;
    events->definitions = {{.type = 0, .effect_operator = random_events::drought, .frequencies = {{3, 1.f}}}};
    climate.droughts.emplace_back(0, 7, 3, 9, 3, 1, std::vector<Id>{3});
    climate.InitializeLists(8);
    capabilities.Initialize(capabilities::Rules{});
    world.DoBeginTurn(9);
    check(routes.temporary.empty() && quests.turn == 9 && session.alive_majors == std::vector<Id>{0} &&
          session.players[0].favor == 2 && event_state.choices.events.size() == 1 &&
          events->alive_majors == game.GetAliveMajors() && climate.ever_alive_majors == std::vector<Id>{1, 0} &&
          rng(state.gameplay) == after && !state.gameplay_changed && rng(f.map_rng) == map_before,
          "changed roster, disabled capabilities and initialized timeline consume no RNG");
    check(climate.GetDroughtModel().HaveActiveDrought() && f.yields.climate.droughts[0]->active,
          "disabled random events defer drought expiry");
    capabilities.Initialize(capabilities::Rules{{0x72ce2afbu}});
    world.DoBeginTurn(10);
    check(!weather.HaveActiveDrought() && !climate.EditDroughtByID(0)->active &&
          !f.yields.climate.droughts[0]->active && events->features == &features,
          "world turn expires the same drought in climate, weather and plot yields");
    check(event_state.choices.GetTotalWeight() == 5000 && event_state.choices.events.size() == 2 &&
          events->history.empty() && state.gameplay_changed && state.gameplay.calls == 2 &&
          state.gameplay.seed == 0x1bc3e5b9 && rng(f.map_rng) == map_before,
          "roll 542 selects the no-event entry after the drought weight of ten");
    GameStream stream{game, f, state.pause, f.deals};
    stream.run = [](S) {};
    stream.Uninitialize();
}

void instance_lifetime() {
    InstanceHost f;
    components::XP2Context parent;
    f.map_rng.Initialize(193);
    f.map_rng.Get(7);
    const auto map_state = rng(f.map_rng);
    f.config.sync_seed = 813;
    auto factory = [](components::Group, std::string_view) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    };
    {
        components::Game owner(parent, factory, f.config, f.map_rng, f);
        auto& state = *owner.state;
        auto& game = state.game;
        check(components::Game::IsInstanced(game) && &components::Game::Get(game) == &owner &&
              &components::Game::Edit(game) == &owner, "context accesses its live game");
        game.components = nullptr;
        check(!components::Game::IsInstanced(game), "detached game context");
        game.components = &owner;
        check(game.components == &owner && &owner.GetParent() == &parent &&
              &game.processor == &state.processor && &game.gameplay == &state.gameplay &&
              &game.map_random == &f.map_rng && !owner.map && !owner.ActiveManager() &&
              !owner.GetComponentCount() && owner.factories.empty(), "base game binds fresh storage");
        check(state.archive_id == 0x4ffff && game.GetCurrentGameTurn() == 1 && !game.GetMaxGameTurns() &&
              game.GetDynamicProperties().empty() && !state.pause.IsPaused() && !game.IsInitialized() &&
              !game.initializing && !game.IsUninitializing() && !game.game_state_locks &&
              game.processor.auto_player_game && !game.signals && !game.GetGameEffects() &&
              !state.map_initialized.signal, "game archive fields and lifetime flags");
        check(state.gameplay_changed && rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u} &&
              rng(f.map_rng) == map_state, "constructor marks synchronous RNG without a draw");
        auto registry = owner.CreateMap();
        c6::Map grid(4, 3, true, false);
        check(!registry->Geometry().GetPlotCount(), "map interface before binding");
        game.map = &grid;
        check(&registry->Geometry() == &grid && registry->Geometry().GetPlotCount() == 12,
              "map interface shares the live grid");
        game.map = nullptr;
        check(!registry->Geometry().GetPlotCount(), "map interface after grid release");
        const auto untouched = rng(state.gameplay);
        state.OnMapInitialized(nullptr);
        check(owner.RegisterComponent(nullptr, {}) == -1 && !game.initialized &&
              !game.signals && rng(state.gameplay) == untouched, "map callback and rejected registration");
    }

    components::XP2Game owner(parent, factory, f.config, f.map_rng, f);
    auto& state = *owner.state;
    auto& game = state.game;
    check(&owner.GetParent() == &parent && game.components == &owner && state.archive_id == 0x4ffff &&
          !game.signals && state.gameplay_changed && rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u},
          "XP2 delegates to the base constructor");
    f.Attach(state);
    GameStream stream{game, f, state.pause, f.deals};
    stream.run = [&](S step) { f.steps.push_back(step); };
    stream.Uninitialize();
    check(f.steps.empty() && !game.signals && !state.map_initialized.signal, "no shutdown before startup");
    owner.RegisterComponents();
    owner.CreateComponents();
    check(&owner.EditAnalysisManager() == owner.analysis.get(), "owned analysis service");
    state.gameplay_changed = false;
    game.map = &f.map;
    f.config.EditMapConfiguration().SetSeedInput(517);
    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.slots[4].status = 2;
    f.config.slots[0].position = {3, 0};
    f.config.slots[1].position = {7, 0};
    check(game.InitializeNewGame() && game.GetAlive() == std::vector<Id>{0, 1} && game.GetLocalPlayer() == 0 &&
          owner.ActiveManager()->allocated == 2 && state.processor.players[1].alive &&
          rng(f.map_rng) == std::tuple{517u, 1u, 1u, 0u, 0u},
          "owned new game allocates human slots and resets only the supplied map stream");
    const auto generated = rng(f.map_rng);
    check(owner.GetComponentCount() == 34 && owner.players.HasInstance() && game.IsInitialized() &&
          game.manager_initialized && state.effects && game.GetGameEffects() == state.effects.get() &&
          game.GetSignals().map_initialized.count == 1 && state.map_initialized.id &&
          state.gameplay_changed && rng(game.gameplay) == std::tuple{813u, 0u, 2u, 1u, 0u},
          "registered game starts with the owned RNG, signal and modifier system");
    auto previous = game.signals;
    state.gameplay_changed = false;
    check(game.InitializeGame() && game.signals == previous && previous->map_initialized.count == 1 &&
          !state.gameplay_changed, "repeat initialization neither subscribes nor edits RNG");
    check(game.GetRandomSeed() == 813 && !state.gameplay_changed, "const seed query leaves archive clean");
    game.InitializeGameInstance();
    check(state.gameplay_changed && rng(game.gameplay) == std::tuple{813u, 0u, 2u, 1u, 0u},
          "new-game seed check uses the mutable getter even when already seeded");
    state.gameplay_changed = false;
    game.SetRandomSeed(23);
    check(state.gameplay_changed && game.gameplay.seed == 23, "seed writes use the tracked stream");
    state.gameplay_changed = false;
    game.GetRandNum(7);
    check(state.gameplay_changed && game.gameplay.calls == 1, "draw through the owned game");
    const auto before = rng(game.gameplay);
    game.processor.auto_player_game = false;
    state.pause.paused = true;
    game.properties[7].Set(22);
    state.keyed_parameters.scalars[77].Set(-9);
    game.SetCurrentGameTurn(85);
    stream.Uninitialize();
    check(!game.signals && !previous->map_initialized.count && !state.map_initialized.signal &&
          !game.GetGameEffects() && !state.effects && !game.IsInitialized() && !game.manager_initialized &&
          game.GetCurrentGameTurn() == 1 && game.processor.auto_player_game && stream.pause.IsPaused() &&
          game.properties.at(7).AsInt() == 22 && rng(game.gameplay) == before &&
          owner.GetComponentCount() == 34 && owner.rules->entries.empty() && !owner.ActiveManager()->allocated &&
          !game.GetPlayer(0), "shutdown releases players and retains archive and components");
    check(std::ranges::find(f.steps, S::unsubscribe_map) == f.steps.end() &&
          std::ranges::find(f.steps, S::destroy_effects) == f.steps.end() &&
          std::ranges::find(f.steps, S::clear_keyed_parameters) == f.steps.end() &&
          state.keyed_parameters.empty(), "bound lifecycle clears the owned ordinary map");
    const auto steps = f.steps;
    stream.Uninitialize();
    check(f.steps == steps && rng(state.gameplay) == before && rng(f.map_rng) == generated,
          "repeat shutdown does nothing");
    stream.Reset();
    check(game.signals != previous && game.GetSignals().map_initialized.count == 1 &&
          state.effects && rng(game.gameplay) == before, "restart installs fresh service objects");
    stream.Uninitialize();
}

void owned_parameters() {
    InstanceHost f;
    components::Context parent;
    auto factory = [](components::Group, std::string_view) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    };
    components::Game owner(parent, factory, f.config, f.map_rng, f);
    owner.CreateComponents();
    auto& state = *owner.state;
    f.Attach(state);
    GameStream stream{state.game, f, state.pause, f.deals};
    stream.run = [](S) {};
    state.game.InitializeGame();
    state.keyed_parameters.scalars[42].Set(-7);
    state.keyed_parameters.arrays[81].Set("saved");
    struct EndPrefix {};
    stream.write = [](R record, std::ostream&) {
        check(record == R::map, "live parameters precede first delegated map record");
        throw EndPrefix{};
    };
    stream.read = [](R record, std::istream&) {
        check(record == R::map, "live parameters consumed before the map");
        throw EndPrefix{};
    };
    std::stringstream bytes;
    try {
        bytes << stream;
        throw std::runtime_error("expected to stop before writing the map");
    } catch (EndPrefix) {}
    state.keyed_parameters.clear();
    try {
        bytes >> stream;
        throw std::runtime_error("expected to stop before reading the map");
    } catch (EndPrefix) {}
    check(bytes.peek() == EOF && state.keyed_parameters.scalars.at(42).AsInt() == -7 &&
          state.keyed_parameters.arrays.at(81).bytes == std::string("saved\0", 6),
          "owned ordinary scalar and array values round trip");
    stream.Uninitialize();
}

void instance_destruction() {
    InstanceHost f;
    components::Context parent;
    using Log = std::vector<std::string>;
    Log log;
    struct Release final : components::Component {
        Log& log;
        std::string name;
        Release(Log& trace, std::string name) : log(trace), name(std::move(name)) {}
        ~Release() override { log.push_back(name); }
        void Uninitialize() override { log.push_back("shutdown"); }
    };
    auto resolve = [&](components::Group, std::string_view name) -> components::Factory {
        return [&, text = std::string(name)] { return std::make_unique<Release>(log, text); };
    };
    const auto before = rng(f.map_rng);
    std::shared_ptr<GameSignals> signals;
    {
        components::Game owner(parent, resolve, f.config, f.map_rng, f);
        for (const auto* name : {"one", "two"}) {
            auto held = std::make_shared<Release>(log, std::string("factory ") + name);
            owner.RegisterComponent(name, [&, name, held] { return std::make_unique<Release>(log, name); });
        }
        owner.CreateComponents();
        auto& game = owner.state->game;
        f.Attach(*owner.state);
        game.InitializeGame();
        owner.ActiveManager()->roster[0].AddComponent(std::make_unique<Release>(log, "player"));
        signals = game.signals;
        game.properties[1].entries = std::shared_ptr<plot_yield::PropertyMap>(
            new plot_yield::PropertyMap, [&](auto* values) { delete values; log.push_back("properties"); });
        check(signals->map_initialized.count == 1 && log.empty() &&
              rng(game.gameplay) == std::tuple{0u, 0u, 1u, 1u, 0u}, "direct destruction with services live");
    }
    check(!signals->map_initialized.count && rng(f.map_rng) == before &&
          log == Log{"Analysis", "player", "Route", "GlobalAi", "VictoryManager", "GlobalParameters",
                     "GameSummary", "factory two", "factory one", "properties", "two", "one"},
          "manager order, unsubscribe, reversed factories, archive and reversed live components");
    log.clear();
    struct Rejected {};
    try {
        components::Game owner(parent, resolve, f.config, f.map_rng, f);
        owner.RegisterComponent("first", resolve(components::Group::game, "first"));
        owner.RegisterComponent("reject", []() -> std::unique_ptr<components::Component> { throw Rejected{}; });
        owner.CreateComponents();
        throw std::runtime_error("component factory failure ignored");
    } catch (Rejected) {}
    check(log == Log{"GlobalParameters", "first"} && rng(f.map_rng) == before,
          "interrupted creation releases only completed objects");
}

void lifecycle() {
    Fixture f;
    auto& game = f.game;
    auto& processor = f.processor;
    processor.autoplay.turns = 9;
    const auto state = processor;
    UninitializeAutoplay(processor.autoplay);
    check(processor == state, "empty autoplay cleanup");
    UninitializeProcessor(processor);
    check(processor == state, "processor cleanup only delegates");
    f.stream.Uninitialize();
    check(f.steps.empty(), "no shutdown before initialization");
    f.stream.Reset();
    check(processor.auto_player_game, "game creation starts with inactive processing suppressed");
    auto previous = game.signals;
    auto* owner = game.ManagerInitializePlayer(0, -1);
    owner->InitializeListeners(f);
    owner->score = 237;
    owner->additional_pillage.push_back({1, 2, 3, 4});
    std::weak_ptr<initialization::EventManager> events = owner->events;
    check(!previous->players_met.Empty(), "previous game listeners active");
    game.game_state_locks = 7;
    f.processor.turn = 18;
    f.gameplay.Initialize(8);
    const auto before = rng(f.gameplay);
    f.stream.Reset();
    check(f.steps == std::vector<S>{S::uninitialize_components, S::unsubscribe_lua,
              S::unsubscribe_map, S::uninitialize_victory, S::uninitialize_analysis,
              S::destroy_effects, S::uninitialize_summary, S::uninitialize_diplomacy,
              S::uninitialize_operations, S::uninitialize_combat, S::uninitialize_trade_movement,
              S::uninitialize_formation_movement, S::uninitialize_map, S::uninitialize_rules,
              S::clear_keyed_parameters}, "ordered teardown with bound messages and deals");
    check(game.signals && game.signals != previous && game.manager_initialized && game.initialized &&
          !game.GetPlayer(0) && !game.game_state_locks && !game.uninitializing &&
          processor.turn == 1 && rng(f.gameplay) == before, "reset uses base initialization, no reseed");
    check(events.expired() && previous->players_met.Empty() && game.ManagerInitializePlayer(0, 3) == owner &&
          owner->EditEvents()->owner == owner && owner->additional_pillage.empty() && !owner->score &&
          game.GetSignals().players_met.Empty() && rng(f.gameplay) == before,
          "game restart releases old player listeners and creates fresh state on demand");
    processor.auto_player_game = false;
    f.stream.Uninitialize();
    check(processor.auto_player_game && !game.initialized && !game.manager_initialized && !game.uninitializing && !game.signals &&
          !f.deal_context.registered, "release game-owned state");
}

void handoff() {
    Fixture source, loaded;
    source.start();
    source.pause.paused = true;
    std::stringstream bytes;
    auto snapshot = rng(source.gameplay);
    check(&(bytes << source.stream) == &bytes && rng(source.gameplay) == snapshot,
          "save preserves gameplay random");
    const std::vector<R> expected{R::keyed_parameters, R::map, R::religion, R::global_ai,
        R::barbarians, R::free_cities, R::trade, R::great_people, R::quests, R::emergencies,
        R::climate, R::random_events, R::national_parks, R::stats, R::history, R::eras,
        R::archaeology, R::pairings, R::relations, R::gossip, R::names, R::congress, R::fallout,
        R::societies, R::heroes, R::economy, R::culture, R::techs, R::properties,
        R::game_effects, R::notifications, R::summary, R::victory};
    check(source.records == expected && bytes.str().substr(0, 4) == std::string("\26\0\0\0", 4),
          "game v22 writer order");
    bytes.put('!');
    loaded.gameplay.Initialize(999);
    loaded.map_rng.Initialize(64);
    auto map_state = rng(loaded.map_rng);
    int pause_reports = 0;
    loaded.pause.changed = [&](Hash, bool) { ++pause_reports; };
    check(&(bytes >> loaded.stream) == &bytes && bytes.get() == '!' && loaded.records == expected,
          "save/load stream alignment");
    check(loaded.steps == std::vector<S>{S::outgoing_visibility, S::plot_yields, S::valid_domains,
          S::district_domains, S::yield_monitor, S::techs, S::culture, S::heroes, S::analysis,
          S::rules, S::barbarians, S::global_ai} && loaded.waits == 1 &&
          loaded.order == std::vector<Id>{-10, 4, 0, 1, -20, -21, 10, 11, 100, 101, -30, -40},
          "post-load includes eliminated players, victory and leader checks only for living players");
    check(loaded.processor == source.processor && loaded.activated.empty() && loaded.phase_report &&
          loaded.game.GetMaxGameTurns() == 600 && loaded.game.players[4].score == 204 &&
          loaded.deals.next_id == 3321 && rng(loaded.gameplay) == snapshot &&
          rng(loaded.map_rng) == map_state && !pause_reports && loaded.pause.paused,
          "continue at same decision without reports, allocation drift or draws");
    loaded.complete();
    check(loaded.paused_reports == 1 && loaded.processor == source.processor &&
          rng(loaded.gameplay) == snapshot, "paused rejection leaves the live decision intact");
    for (auto* fixture : {&source, &loaded}) {
        fixture->pause.paused = false;
        fixture->complete();
        check(fixture->processor.ActivePlayer() == 1 && !fixture->queue_context.PlayerDecisionReady(1),
              "end turn hands off before activation");
        fixture->processor.Update(*fixture);
        check(fixture->queue_context.PlayerDecisionReady(1) && fixture->activated == std::vector<Id>{1},
              "next activation exactly once");
    }
    check(loaded.processor == source.processor && rng(loaded.gameplay) == snapshot &&
          rng(loaded.map_rng) == map_state, "restored schedule agrees with uninterrupted schedule");
    check(loaded.game.GetRandNum(201) == source.game.GetRandNum(201) &&
          rng(loaded.gameplay) == rng(source.gameplay) && loaded.gameplay.calls == 3,
          "first subsequent gameplay draw");
}

void rules() {
    RuleStream rules;
    check(rules.PlacementID() == 0xf3e6941e, "placement hash");
    std::stringstream data;
    rules.WritePlacement(data);
    check(data.str() == std::string("\x1e\x94\xe6\xf3\1\0\0\0", 8), "placement hash and version");
    data.ignore(4);
    Hash field = 45;
    rules.ReadPlacement(data, field);
    check(field == 1, "reader enters after ID");
    std::stringstream current;
    rules.Write(current);
    check(current.str() == std::string("\1\0\0\0\1\0\0\0", 8) + data.str(), "exact rules v1");
    rules.Read(current, nullptr);
    check(rules.placement_version == 1, "read placement");
    std::stringstream wrong;
    for (auto v : {1u, 17u, 55u, 23u}) Write(wrong, v);
    rules.Read(wrong, nullptr);
    check(wrong.tellg() == 12 && rules.placement_version == 1, "unknown v1 ID has no skipped payload");
    std::stringstream legacy;
    for (auto v : {2u, 15u, 93u, rules.PlacementID(), 29u, 0u}) Write(legacy, v);
    std::vector<Hash> looked_up;
    rules.read_legacy_rule = [&](Hash key, std::istream& in) {
        looked_up.push_back(key);
        if (key == 15) in.ignore(4);
    };
    rules.Read(legacy, nullptr);
    check(looked_up == std::vector<Hash>{15, 0} && rules.placement_version == 29 &&
          legacy.tellg() == 24, "legacy sentinel comes after lookup");
}

void index_initialization() {
    Fixture f;
    auto& indices = f.context.indices;
    indices.SetNoVersion();
    auto& defs = f.defs;
    defs.yields = {{plot_yield::gold}, {42}, {plot_yield::food}, {plot_yield::culture},
                   {plot_yield::faith}, {plot_yield::science}, {plot_yield::production}};
    indices.Initialize(defs);
    const auto& types = defs.types;
    check(indices.GetVersion() == 1 && indices.yield_count == 7 && types.faith == 4 &&
          types.culture == 3 && types.food == 2 && types.gold == 0 && types.production == 6 &&
          types.science == 5, "yield indices follow the live definition collection");
    defs.yields.clear();
    indices.Initialize(defs);
    check(indices.yield_count == 0 && types.faith == -1 && types.culture == -1 && types.food == -1 &&
          types.gold == -1 && types.production == -1 && types.science == -1, "missing yield rows");
}

void metadata() {
    Fixture f;
    auto& context = f.context;
    context.SetLoadingState(true);
    check(context.IsLoading(), "loading setter");
    context.SetLoadingState(false);
    check(!context.IsLoading(), "clear loading");
    auto& index = context.indices;
    index.SetNoVersion();
    check(index.GetVersion() == -1, "no index version before v4");
    std::stringstream versions;
    index.SaveVersion(versions);
    Write(versions, 9);
    check(versions.str() == std::string("\1\0\0\0\11\0\0\0", 8), "writer always saves current version");
    index.LoadVersion(versions);
    check(index.GetVersion() == 1, "read index");
    index.LoadVersion(versions);
    check(index.GetVersion() == 9, "index read has no version gate");
    index.InitializePostLoad();
    check(index.GetVersion() == 1, "post-load resets the version");
    const auto meta = context.MakeMetaData();
    check(meta.major == 1 && meta.minor == 0 && meta.guid == "347AB2C4-678F-4AE1-BCC5-211FB7A53AB2",
          "XP2 identity");
    check(context.ReadMetaData({1, UINT32_MAX, "347ab2c4-678f-4ae1-bcc5-211fb7a53ab2"}) == 0 &&
          context.ReadMetaData({0, 0, "00000000-0000-0000-0000-000000000000"}) == 0 &&
          context.ReadMetaData({2, 0, {}}) == 2 &&
          context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB3"}) == 2,
          "unsigned major and nonempty GUID are enforced, minor ignored");
    check(!context.ReadMetaData({1, 0, " {347ab2c4678F4ae1-Bc-c5-211Fb7A53AB2}suffix"}) &&
          !context.ReadMetaData({1, 0, "malformed"}) &&
          !context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53A"}) &&
          context.ReadMetaData({1, 0, "347AB2C4-678F-4AE1-BCC5-211FB7A53AB"}) == 2,
          "host GUID field separators, ignored suffix, cleared failure and short last byte");
    context.InitializeExistingGame();
    check(f.steps == std::vector<S>{S::startup_scripts, S::startup_achievements, S::startup_summary} &&
          f.order == std::vector<Id>{-50}, "script load and startup hooks");
    f.steps.clear();
    context.scripting = context.achievements = f.game.game_attached = false;
    context.InitializeExistingGame();
    check(f.steps.empty() && f.order.size() == 1, "absent context services");
}

void context() {
    Fixture source, target;
    source.start();
    std::stringstream data;
    const auto state = rng(source.gameplay);
    auto& tail = source.context.trailers;
    tail.tutorial = tail.newton = tail.comet_strike = true;
    tail.civic_boosts = {1, 2};
    tail.dido_continents = {UINT32_MAX, 7};
    tail.pillaged_districts = {{{5, 4, 7}, 3}, {{2, 4, 1}, 4}};
    tail.cities_lost_in_dark_age = -2;
    tail.tech_boosts_past_era = 12;
    check(source.context.Write(data) == 0 && data.str().ends_with("CONTEXT_ACHIEVEMENTS") &&
          rng(source.gameplay) == state, "context write");
    const auto raw = data.str();
    target.start();
    const auto prior = target.game.signals;
    for (int offset : {0, 44, 97}) {
        auto broken = raw;
        broken.at(offset) = offset == 0 ? 6 : offset == 44 ? '5' : 2;
        std::istringstream in(broken);
        check(target.context.Read(in) == 2 && !target.context.IsLoading() && target.steps.empty() &&
              target.game.signals == prior && rng(target.gameplay) == state &&
              target.queue_context.PlayerDecisionReady(0) && in.tellg() == (offset ? 101 : 4),
              "reject context before index, reset, players or RNG");
    }
    plot_yield::PropertyMap fields;
    fields[0xf4e540d8].Set("bad-guid");
    fields[0x12345678].Set("unknown property");
    auto metadata_input = [&] {
        std::stringstream bytes;
        Write(bytes, 5);
        message_stream::WriteProperties(bytes, fields, message_stream::PropertyKeys::hashes);
        bytes << raw.substr(101);
        return bytes;
    };
    Fixture alternate;
    auto extra = metadata_input();
    check(!alternate.context.Read(extra) && extra.peek() == EOF,
          "missing major defaults to zero and unrelated metadata is consumed");
    fields[0xfd1bbf76].Set(-1);
    auto newer = metadata_input();
    check(alternate.context.Read(newer) == 2 && !alternate.context.IsLoading(),
          "signed property converts to unsigned major version");
    const auto read = target.stream.read;
    target.stream.read = [&](R record, std::istream& in) {
        check(target.context.IsLoading(), "loading spans all game and trailer records");
        read(record, in);
    };
    check(target.context.Read(data) == 0 && !target.context.IsLoading() &&
          target.game.signals != prior && target.records == source.records && data.peek() == EOF &&
          target.processor == source.processor && rng(target.gameplay) == state &&
          target.order.end()[-2] == -40 && target.order.back() == -50,
          "context resumes after final processor callback");
    const auto& restored = target.context.trailers;
    check(restored.tutorial && restored.newton && restored.comet_strike && !restored.darwin &&
          restored.civic_boosts == tail.civic_boosts && restored.dido_continents == tail.dido_continents &&
          restored.pillaged_districts == tail.pillaged_districts &&
          restored.cities_lost_in_dark_age == -2 && restored.tech_boosts_past_era == 12,
          "tutorial and achievement records populate live context");
    Fixture interrupted;
    std::istringstream truncated(raw.substr(0, raw.size() - 1));
    try {
        interrupted.context.Read(truncated);
        throw std::logic_error("accepted truncated trailer");
    } catch (const std::runtime_error&) {
        check(interrupted.context.IsLoading() && interrupted.context.trailers.tech_boosts_past_era == 12 &&
              interrupted.order.back() != -50, "failed trailer preserves applied fields and skips startup");
    }
    for (Id version : {1, 2, 3, 4}) {
        Fixture old;
        std::stringstream bytes;
        Write(bytes, version);
        if (version >= 4) Write(bytes, 7);
        if (version <= 1) bytes.put(static_cast<char>(R::legacy_configuration));
        bytes << source.stream;
        tail.WriteTutorial(bytes);
        if (version >= 3) tail.WriteAchievements(bytes);
        auto load = old.stream.read;
        old.stream.read = [&](R record, std::istream& in) {
            check(old.context.indices.GetVersion() == (version < 4 ? -1 : 7), "historical index");
            load(record, in);
        };
        check(old.context.Read(bytes) == 0 && bytes.peek() == EOF && old.context.indices.GetVersion() == 1 &&
              rng(old.gameplay) == state && old.context.trailers.tutorial &&
              old.context.trailers.newton == (version >= 3),
              "historical context alignment");
    }

    // Truncation is a local scalar-stream exception. The game reader resets
    // before the first word and does not roll back already performed work.
    std::istringstream short_input;
    try {
        short_input >> target.stream;
        throw std::logic_error("truncated game accepted");
    } catch (const std::runtime_error&) {
        check(target.game.initialized && target.game.GetAlive().empty() && target.processor.turn == 1 &&
              rng(target.gameplay) == state, "reset precedes failed version read");
    }
}

void manager_history() {
    Fixture f;
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{f.game, people, f.techs, f.culture, scores};
    TrainingDistricts districts{f.map, {}};
    teleport_operations::World lookup{f.world, districts};
    diplomacy::DiplomaticRelations relations{5};
    requirements::RelationQueries queries{relations, f.processor.turn, {}, {}};
    capabilities::Manager caps;
    caps.Initialize(capabilities::Rules{{history::capability}});
    f.game.capability_manager = &caps;
    VariantKeys keys;
    components::Context context;
    components::Game registry{context, {}};
    history::Manager::RegisterComponent(registry, "HistoryManager", [&] {
        return history::Manager::CreateComponent(ages, lookup, queries, keys);
    });
    auto& entry = registry.factories.front();
    registry.live.push_back({entry.hash, entry.name, {}, entry.create()});
    f.game.components = &registry;
    f.config.eras = {{111, 1}, {222, 2}};
    f.start();
    ages.Reset();
    people.current_era = 1;
    auto& manager = *history::Manager::Edit(registry);
    manager.definitions[55].era_score = 3;
    history::Moment m(55, 0, PlotCoord::Default());
    manager.HandleMoment(m);
    check(m.id == 0 && m.turn == 333 && m.era == 1, "recorded before saving");
    std::stringstream bytes;
    const auto gameplay = rng(f.gameplay);
    bytes << f.stream;
    check(std::ranges::find(f.records, R::history) == f.records.end(), "history written internally");
    manager.Reset();
    f.records.clear();
    bytes.put('!');
    bytes >> f.stream;
    const auto* loaded = manager.GetMomentByID(0);
    check(bytes.get() == '!' && std::ranges::find(f.records, R::history) == f.records.end() &&
          ages.live_history == &manager && loaded && loaded->type == 55 && loaded->era == 1 &&
          loaded->turn == 333 && loaded->era_score == 3 && scores.GetPlayerCurrentScore(0) == 3 &&
          rng(f.gameplay) == gameplay, "history restored once inside game with no score replay");
    manager.HandleMoment(m);
    check(m.id == 1 && scores.GetPlayerCurrentScore(0) == 6 && rng(f.gameplay) == gameplay,
          "live history resumes at restored counter");
}

void version_history() {
    for (Id version = 1; version <= 23; ++version) {
        Fixture f;
        f.game.InitializeGame();
        f.gameplay.Initialize(933);
        f.gameplay.Get(4);
        f.pause.paused = false;
        std::stringstream in;
        auto record = [&](R r) { in.put(static_cast<char>(r)); };
        Write(in, version);
        if (version >= 14) f.stream.rules.Write(in);
        f.processor.Write(in);
        Write(in, 5);
        Write(in, 899);
        WritePlayerID(in, 17);
        record(R::keyed_parameters);
        record(R::map);
        if (version >= 9) record(R::religion);
        if (version == 14) {
            f.config.slots[3] = Slot{1, 10, 20, initialization::free_cities};
            f.game.ManagerInitializePlayer(3, -1);
        }
        f.game.WritePlayerManager(in, f.stream.write_player);
        record(R::global_ai);
        record(R::barbarians);
        if (version >= 15) record(R::free_cities);
        const auto saved = rng(f.gameplay);
        in << f.gameplay;
        record(R::trade);
        record(R::great_people);
        record(R::quests);
        if (version >= 13) record(R::emergencies);
        if (version <= 8) record(R::religion);
        if (version >= 18) {
            record(R::climate);
            record(R::random_events);
        }
        if (version >= 8) record(R::national_parks);
        if (version >= 3) {
            record(R::stats);
            record(R::history);
        }
        if (version >= 12) record(R::eras);
        if (version >= 4) record(R::archaeology);
        record(R::pairings);
        record(R::relations);
        record(R::gossip);
        if (version >= 6) record(R::names);
        if (version >= 19) record(R::congress);
        if (version >= 7) record(R::fallout);
        if (version >= 20) record(R::societies);
        if (version >= 21) record(R::heroes);
        if (version >= 22) record(R::economy);
        if (version >= 2) record(R::culture);
        if (version >= 19) record(R::techs);
        record(R::properties);
        if (version <= 16) Write(in, -35);
        if (version >= 16) Write(in, true);
        record(R::game_effects);
        if (version >= 5) f.deals.Write(in);
        record(R::notifications);
        if (version >= 10) record(R::summary);
        if (version >= 11) record(R::victory);

        if (version == 13) {
            const auto run = f.stream.run;
            f.stream.run = [&, run](S step) {
                run(step);
                if (step == S::resolve_free_cities)
                    f.config.slots[3] = Slot{1, 10, 20, initialization::free_cities};
            };
        }
        f.gameplay.Initialize(100);
        const auto load = f.stream.read;
        f.stream.read = [&](R r, std::istream& in) {
            if (r == R::keyed_parameters) check(f.game.GetLocalPlayer() == 17 && f.game.GetLocalObserver() == 17,
                                        "saved local ID precedes map and allocated roster");
            if (r == R::barbarians) check(f.gameplay.seed == 100, "RNG not restored too early");
            if (r == R::trade) check(rng(f.gameplay) == saved, "RNG restored before trade");
            load(r, in);
        };
        in >> f.stream;
        check(in.peek() == EOF && f.game.GetCurrentGameTurn() == 5 && f.game.max_turns == 899 &&
              f.game.GetLocalPlayer() == 1000 && f.pause.paused == (version >= 16) &&
              f.stream.rules.placement_version == Hash(version >= 14) && rng(f.gameplay) == saved,
              "historical game alignment, local player reevaluation and pause gate");
        check(std::ranges::count(f.steps, S::resolve_free_cities) == (version < 14) &&
              std::ranges::count(f.order, 203) == (version == 13 || version == 14), "pre-v15 Free Cities fallback");
        if (version == 13)
            check(f.config.slots[3].alive && f.game.GetAliveFreeCities() == std::vector<Id>{3},
                  "legacy configuration resolves the missing Free Cities player");
    }
}

void post_load() {
    Fixture source, f;
    source.start();
    std::stringstream in;
    in << source.stream;
    f.stream.plots = &f.world;
    trade::Manager routes{f.map};
    yield_monitor::Context observer{{f.yields, routes, f.processor}};
    f.stream.monitor = &observer;
    f.defs.yields = {{plot_yield::food}, {plot_yield::production}, {plot_yield::gold},
                     {plot_yield::science}, {plot_yield::culture}, {plot_yield::faith}};
    f.cities.BindPlotYields(f.yields);
    f.defs.districts[2].internal_only = true;
    const ZoningDefinition zone{.hash = 301, .canal = true};
    f.stream.districts = {&zone, 1};
    f.world.definitions[0].bridge = true;
    f.world.definitions[1].canal = true;
    f.city.buildings.entries[0].location = 60;
    const plot_yield::DistrictState canal{1, true}, work{1, false}, internal{2, true}, center{0, true};
    auto place = [&](Id i, const plot_yield::DistrictState& district, Id wonder = -1) {
        auto& tile = f.cities.EditCityAttributes(*f.map.GetPlot(i));
        tile.owner = 0;
        tile.valid_domains = 0;
        auto& view = f.yields.plots.at(i);
        view.district = &district;
        view.wonder = wonder;
        view.owner = 0;
        view.city_id = 42;
    };
    place(20, canal);
    place(21, center);
    place(25, work);
    place(30, internal, 1);
    place(60, internal, 0);
    f.cities.plots[60].water = true;
    f.cities.plots[20].working = f.city.key;
    auto& owner = f.cities.players[1];
    for (Hash id : {3, 2}) owner.cities.try_emplace(id, WorkerCityID{1, id}, f.grants.State(1).religion);
    std::vector<Hash> removed;
    f.transfers.effects.signal = [&](city_transfer::Step step, found_city::Record& city, Id) {
        if (step == city_transfer::Step::destroying) {
            check(f.processor.players[1].alive && f.transfers.state(city).IsTransferring(),
                  "destroy cities while their owner is alive");
            removed.push_back(city.key.id);
        }
    };
    elimination::World deaths{f.transfers, f};
    f.stream.elimination = &deaths;
    f.stream.leader_type = [](const initialization::Player& player) { return player.id == 1 ? -1 : 4; };
    in >> f.stream;
    auto valid = [&](Id i, Id mask) { return f.cities.plots[i].AreAllDomainsValid(mask); };
    check(valid(20, 1) && valid(21, 1) && !valid(25, 1) && valid(30, 1) && valid(60, 4) &&
          f.yields.plots[20].effects && f.cities.yield_effects.size() == 1,
          "working plot effect, canals, adjacent city, incomplete district and completed bridge");
    check(observer.monitor.plot_yields.size() == f.map.GetPlotCount() &&
          observer.monitor.plot_yields[21][0] == f.defs.city_food && observer.monitor.bindings.size() == 4 &&
          std::ranges::find(f.steps, S::yield_monitor) == f.steps.end(), "monitor sees restored city center");
    check(removed == std::vector<Hash>{2, 3} && owner.cities.empty(), "destroy in recycled city order");
    check(f.game.GetAlive() == std::vector<Id>{0} && !f.processor.players[1].alive &&
          f.game.GetWasEverAlive() == std::vector<Id>{4, 0, 1} && rng(f.gameplay) == rng(source.gameplay),
          "missing leader defeated before processor post-load");
}
void graph_rng() {
    Fixture source, target;
    source.start();
    source.gameplay.Initialize(2);
    relics::Rules rules;
    relics::Culture works{target.gameplay, rules};
    target.culture.works = &works;
    target.techs.Initialize(&target.gameplay);
    target.techs.definitions = {{12}};
    target.culture.definitions = {{12}};
    target.techs.definitions[0].random_costs = {25, 35};
    target.culture.definitions[0].random_costs = {25, 35};
    ResearchComponents graphs{target.culture, target.techs, 0, 1};
    target.game.graphs = &graphs;

    std::stringstream bytes;
    bytes << source.stream;
    target.gameplay.Initialize(8);
    target.gameplay.Lock();
    bytes >> target.stream;
    check(target.techs.GetTechCost(0) == 35 && target.culture.GetCivicCost(0) == 25 &&
          target.gameplay.seed == 1495354192u && target.gameplay.calls == 2 &&
          !target.gameplay.resets && target.gameplay.locks == 1 && !target.map_rng.calls,
          "missing graphs draw from restored RNG, tech before culture, retaining runtime lock");
    bytes.seekg(0);
    bytes >> target.stream;
    check(target.gameplay.seed == 2 && !target.gameplay.calls && !target.gameplay.resets &&
          target.gameplay.locks == 1 && !target.map_rng.calls, "populated graphs have no draw");
}

// Check the prefix and the current capture's final records independently.
void archive_trailers(std::istream& in) {
    in.seekg(80653730);
    const std::string raw{std::istreambuf_iterator<char>(in), {}};
    ContextTrailers tail;
    std::istringstream input(raw);
    tail.ReadTutorial(input);
    tail.ReadAchievements(input);
    check(input.peek() == EOF && tail.last_civic_boost.size() == 64 &&
          tail.last_civic_boost.front() == 499, "captured achievement rows");
    std::ostringstream out;
    tail.WriteTutorial(out);
    tail.WriteAchievements(out);
    check(out.str() == raw, "captured context trailers");
    std::cout << "Matched " << raw.size() << " tutorial and achievement bytes.\n";
}


void archive(const char* path, bool current) {
    std::ifstream in(path, std::ios::binary);
    check(bool(in), "missing archive");
    Fixture f;
    auto& segments = f.processor.segments;
    for (Hash hash : {0x4c376b13u, 0x7bcc921du, 0x8ac162adu, 0xb52a667bu, 0x2c2337c1u, 0xd74f83e5u})
        segments.indices.emplace(hash, segments.indices.size());
    segments.disabled.resize(segments.indices.size());
    struct EndPrefix {};
    f.stream.read = [&](R r, std::istream&) {
        check(r == R::keyed_parameters, "unexpected prefix reader");
        throw EndPrefix{};
    };
    f.stream.write = [&](R r, std::ostream&) {
        check(r == R::keyed_parameters, "unexpected prefix writer");
        throw EndPrefix{};
    };
    try {
        f.context.Read(in);
        throw std::runtime_error("archive stopped before keyed_parameters");
    } catch (EndPrefix) {}
    const auto size = current ? 1876 : 1779;
    check(in.tellg() == size && f.stream.rules.placement_version == 1 &&
          f.context.indices.GetVersion() == 1 && f.processor.turn == 592 && !f.game.max_turns &&
          f.processor.phase == 0 && f.processor.phase_time_limit == 345 && !f.game.GetLocalPlayer() &&
          !f.gameplay.calls && !f.map_rng.calls, "archive prefix fields and alignment");
    std::ostringstream out;
    try {
        f.context.Write(out);
    } catch (EndPrefix) {}
    in.seekg(0);
    std::string prefix(size, 0);
    in.read(prefix.data(), size);
    if (current) {
        check(out.str() == prefix, "current context and game prefix round trip");
        archive_trailers(in);
    }
    else check(out.str().substr(109) == prefix.substr(12), "legacy rules through local player");
    std::cout << "Read " << size << " archive bytes and matched " << (current ? size : size - 12)
              << " re-encoded bytes.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 3) {
        archive(argv[1], true);
        archive(argv[2], false);
        return 0;
    }
    world_registry();
    instance_lifetime();
    owned_parameters();
    instance_destruction();
    lifecycle();
    rules();
    handoff();
    index_initialization();
    metadata();
    context();
    version_history();
    manager_history();
    post_load();
    graph_rng();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameCore::Context::Instance
// XP2 test 0x290c000
void test_0x290c000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c000";
}
// XP2 test 0x290c200
void test_0x290c200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c200";
}
// XP2 test 0x290c310
void test_0x290c310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c310";
}
// XP2 test 0x290c320
void test_0x290c320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c320";
}
// XP2 test 0x290c460
void test_0x290c460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c460";
}
// XP2 test 0x290c910
void test_0x290c910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c910";
}
// XP2 test 0x290c930
void test_0x290c930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c930";
}
// XP2 test 0x290c920
void test_0x290c920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c920";
}
// XP2 test 0x290c940
void test_0x290c940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c940";
}
// XP2 test 0x290c980
void test_0x290c980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c980";
}
// XP2 test 0x290c9b0
void test_0x290c9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c9b0";
}
// XP2 test 0x290c9c0
void test_0x290c9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c9c0";
}
// XP2 test 0x290c9d0
void test_0x290c9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c9d0";
}
// XP2 test 0x290c9e0
void test_0x290c9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c9e0";
}
// XP2 test 0x290c9f0
void test_0x290c9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c9f0";
}
// XP2 test 0x263d890
void test_0x263d890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x263d890";
}
// XP2 test 0x24264d0
void test_0x24264d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24264d0";
}
// XP2 test 0x290ca30
void test_0x290ca30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290ca30";
}
// XP2 test 0x290cd40
void test_0x290cd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290cd40";
}
// XP2 test 0x290cd60
void test_0x290cd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290cd60";
}
// XP2 test 0x290cda0
void test_0x290cda0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290cda0";
}
// XP2 test 0x290d380
void test_0x290d380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d380";
}
// XP2 test 0x2cb5190
void test_0x2cb5190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cb5190";
}
// XP2 test 0x2906890
void test_0x2906890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2906890";
}
// XP2 test 0x27226b0
void test_0x27226b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27226b0";
}
// XP2 test 0x2da4dd0
void test_0x2da4dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da4dd0";
}
// XP2 test 0x290d880
void test_0x290d880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d880";
}
// XP2 test 0x2d4d8b0
void test_0x2d4d8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d4d8b0";
}
// XP2 test 0x290cd10
void test_0x290cd10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290cd10";
}
// XP2 test 0x290d510
void test_0x290d510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d510";
}
// XP2 test 0x290d590
void test_0x290d590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d590";
}
// XP2 test 0x290d610
void test_0x290d610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d610";
}
// XP2 test 0x290d680
void test_0x290d680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d680";
}
// XP2 test 0x290d6f0
void test_0x290d6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d6f0";
}
// XP2 test 0x290cfc0
void test_0x290cfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290cfc0";
}
// XP2 test 0x290c5d0
void test_0x290c5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290c5d0";
}
#endif // XP2 scaffold
