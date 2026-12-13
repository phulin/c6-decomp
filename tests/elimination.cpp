#include "c6/elimination.hpp"
#include "c6/stats.hpp"
#include "c6/emergency.hpp"
#include "c6/city_command_requests.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using elimination::Id;
using elimination::Hash;
using elimination::Record;
namespace init = c6::initialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter,
                 TurnEffects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    city_transfer::World transfers{cities};
    elimination::World host{transfers, *this};
    victory::VictoryManager victory{host};
    std::vector<std::string> trace;
    std::vector<Id> at_configuration;
    int completions = 0;

    explicit Fixture(bool fresh = false) {
        gameplay.Initialize(37);
        map_random.Initialize(42);

        grants.types = {{init::MakeHash("UNIT_SETTLER")}, {init::MakeHash("UNIT_WARRIOR")}};
        cities.capital_buildings = {true};
        host.defeats.push_back({init::MakeHash("DEFEAT_DEFAULT"), true, false});
        if (fresh) return;
        game.InitializePlayerManager();
        for (Id id : {2, 0, 3, 1}) {
            auto& slot = config.slots[id];
            slot.civilization = 300 + id;
            slot.level = id == 3 ? religion::minor_level : init::major;
            slot.status = id < 2 ? 3 : 1;
            slot.team = id;
            check(game.ManagerInitializePlayer(id, 0), "player setup");
        }
        host.report_alive = [&](Id id, bool alive) {
            check(game.processor.players[id].alive == alive, "life event reports current state");
            trace.push_back(alive ? "alive" : "dead");
        };
        victory.Initialize();
        trace.clear();
    }

    Record& city(Id owner, Id previous = -1) {
        auto* c = cities.Create(owner, {});
        c->identity.location = {owner + 2, 5};
        c->identity.occupied = previous != -1;
        c->identity.owner_before_occupation = previous;
        return *c;
    }

    void Run(init::Step step, Id id, Id) override {
        if (step == init::Step::alive_configuration) {
            check(config.slots[id].alive == processor.players[id].alive, "configuration order");
            at_configuration = game.lists.alive;
            trace.emplace_back("configuration");
        }
    }
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id, bool) override {}
    void DoTurn(Id) override {}
    void DoInactiveAITurn(Id) override {}
    void ReportTurn(TurnReport) override {}
    Id EndTurnBlockingState(Id, bool) override { return -1; }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id id, Hash reason) override {
        check(reason == 0xb6fa1284 && host.IsAlive(id), "completion hook for living player only");
        ++completions;
    }
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id id) override {
        check(!host.IsAlive(id) && processor.players[id].turn_complete, "defeat precedes deactivation");
        trace.emplace_back("deactivate");
    }
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override { trace.emplace_back("update"); }
};

void test_introduction() {
    Fixture f;
    auto& rules = f.host.rules;
    rules.last_read_version = 11;
    rules.InitializePostLoad();
    check(rules.last_read_version == 11 && rules.GetID() == 0xe6f44243, "rule identity and postload");
    rules.Initialize();
    check(!rules.last_read_version, "rule version reset");
    std::vector<Id> order;
    rules.report = [&](Hash type, Hash reason, Hash key, Id id) {
        check(type == 0xa4b6c9d5 && reason == 9 && key == 0xf06a2af2, "introduction report");
        order.push_back(id);
        if (id == 1) f.game.player_to_index[1] = -1;
    };
    rules.introduced = [&](init::Player& player, Hash reason) {
        check(&player == &f.game.players[0] && reason == 9, "valid instance signal");
        order.push_back(-2);
    };
    for (Id id : {-1, 0, 1, 9, -3, 80}) rules.PlayerIntroduced(f.game, id, 9);
    check(order == std::vector<Id>{0, -2, 1, 9, -3, 80},
          "skip sentinel, report before resolving the live slot and signal only valid players");
}

void test_new_game_defeat() {
    Fixture f{true};
    auto& g = f.game;
    g.grants = &f.grants;
    g.victory = &f.victory;
    const auto& read_game = g;
    check(g.GetVictoryManager() == &f.victory && read_game.GetVictoryManager() == &f.victory &&
          g.EditVictoryManager() == &f.victory, "bound victory manager");
    f.config.start_era = 0x10000;
    f.config.eras = {{0x10000, 0}};
    f.config.start_eras = {{0x10000, -4000}};
    f.config.map_seed = 917431;
    for (Id id : {0, 1}) {
        auto& slot = f.config.slots[id];
        slot = init::Slot{3, 0x1234, 0xabcd, init::major, id};
        slot.position = {18 + 7 * id, 11};
    }
    f.grants.eras.resize(1);
    f.grants.eras[0].major_units = {{0}};
    f.grants.types[0].base_moves = 2;
    f.grants.types[0].formation_class = 1;
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed=true}; };
    check(g.InitializeNewGame() && f.victory.IsInitialized() &&
          f.victory.GetDefeatRequirements(0, 0) && f.victory.GetDefeatRequirements(0, 1) &&
          f.grants.State(0).units.size() == 1 && f.grants.State(1).units.size() == 1,
          "new game installs defeat rules after starting grants");
    g.PostInitialize(false);
    auto& processor = f.processor;
    processor.GameUpdate(f);
    processor.GameUpdate(f);
    auto& settler = f.grants.State(0).units.begin()->second;
    check(processor.ActivePlayer() == 0 && processor.players[0].turn_updates == 1 &&
          settler.operations.location == PlotCoord{18, 11}, "new game to human activation");
    f.cities.dispatch = [&](found_city::Step step, Record*, init::StartingUnit* unit, Id) {
        if (step == found_city::Step::delayed_death) f.host.UnitDestroyed(*unit);
    };
    f.cities.DelayedDestroy(&settler);
    check(!f.host.IsAlive(0) && f.host.IsAlive(1) && processor.ActivePlayer() == 1 &&
          !f.victory.GetDefeatRequirements(0, 0) && f.victory.GetDefeatRequirements(0, 1) &&
          !f.gameplay.calls && !f.map_random.calls, "last settler loss advances the live roster");
}

void test_alive() {
    Fixture f;
    auto& host = f.host;
    auto& p = f.processor.players[0];
    p.needs_activation = true;
    auto& city = f.city(0);
    check(!host.IsAlive(-1) && !host.IsAlive(64) && !host.IsAlive(5) && host.IsAlive(0) &&
          !host.WasEverAlive(65) && !host.WasEverAlive(-1) && !host.WasEverAlive(5) &&
          host.WasEverAlive(0), "manager checks allocation and range");
    auto* scratch = f.game.GetScratchPlayer(false);
    check(scratch && !host.IsAlive(64) && !host.WasEverAlive(64), "allocated scratch starts inactive");
    f.game.scratch_turn.alive = scratch->ever_alive = true;
    check(host.IsAlive(64) && host.WasEverAlive(64), "manager life queries accept the extra ID");
    f.game.ReleaseScratchPlayer();
    check(!host.IsAlive(64) && !host.WasEverAlive(64), "scratch life discarded on release");
    const auto* zero = host.GetValidPlayer(0);
    host.SetAlive(0, false);
    check(!zero->alive && zero->ever_alive && !host.IsAlive(0) && host.WasEverAlive(0) &&
          f.at_configuration == std::vector<Id>{2, 0, 3, 1} &&
          f.game.lists.majors == std::vector<Id>{2, 1} &&
          f.processor.alive_order == std::vector<Id>{2, 3, 1} &&
          f.game.lists.teams.at(0) == std::vector<Id>{0} &&
          f.transfers.alive.empty() && f.transfers.ever_alive.at(0) == &city.faith &&
          !p.turn_complete, "roster and historical views after death");
    f.processor.alive_order.clear();
    host.SetAlive(0, false);
    check(f.processor.alive_order == f.game.lists.alive, "unchanged state still rebuilds lists");
    auto unsubscribe = host.SubscribePlayer([&](const victory::Player& player) {
        check(&player == zero && player.alive && !p.needs_activation &&
              p.turn_complete && p.automation_processed && f.completions == 4 &&
              f.transfers.alive.at(0) == &city.faith, "revival precedes player signal");
        f.trace.emplace_back("revived");
    });
    host.SetAlive(0, true);
    host.SetAlive(0, true);
    check(f.completions == 4 && f.trace == std::vector<std::string>{
        "configuration", "dead", "configuration", "configuration", "revived", "alive",
        "configuration"}, "life transition reports only changes");
    unsubscribe();
    check(f.victory.GetDefeatRequirements(0, 0) != nullptr, "revival registers stock defeat");
}

void test_defeat() {
    Fixture f;
    auto& host = f.host;
    auto& home = f.city(0, 0);
    auto& second = f.city(1, 0);
    auto& first = f.city(2, 0);
    auto& foreign = f.city(2, 3);
    auto& minor = f.city(3, 0);
    f.transfers.diplomacy[2].no_penalties = true;
    auto* unit = f.grants.Create(0, 1);
    auto* pending = f.grants.Create(0, 0);
    f.cities.DelayedDestroy(pending);
    f.cities.dispatch = [&](found_city::Step step, Record*, init::StartingUnit* u, Id) {
        if (step != found_city::Step::delayed_death) return;
        check(!host.IsAlive(0) && u == unit && first.identity.occupied, "delay after death");
        f.trace.emplace_back("unit");
    };
    host.city_ceded = [&](Id previous, const Record& city) {
        check(previous == 0 && !city.identity.occupied && &city == f.transfers.Find(city.key),
              "ceded dispatch follows occupancy report");
        f.trace.push_back("ceded" + std::to_string(city.key.owner));
    };
    congress::Manager session;
    diplomacy::Manager diplomacy;
    emergency::Manager emergencies{session, diplomacy};
    auto& emergency = emergencies.add(1, 2);
    emergency.members = {0, 2, 0};
    host.emergencies = &emergencies;
    host.captivity[2].spies = {{0, 1, 4, 1}};
    host.captivity[0].spies = {{1, 1, 6, 3}};
    host.destroyed = [&](Id id) {
        check(id == 0 && !f.processor.players[0].turn_complete && host.captivity[0].spies.empty() &&
              host.captivity[2].spies.empty() && emergency.members == std::vector<Id>{2},
              "spy release and emergency subscribers before turn completion");
        f.trace.emplace_back("destroyed");
    };

    host.PlayerDefeated(1, 0, 0);
    host.OnPlayerDefeated(2, 0, 0);
    check(f.trace.empty() && host.IsAlive(0), "nonmatching listeners do nothing");
    host.OnPlayerDefeated(0, 0, -1);
    check(f.trace == std::vector<std::string>{"configuration", "dead", "unit", "ceded2",
              "ceded1", "destroyed"} && unit->health.delayed_death && pending->health.delayed_death &&
          f.grants.State(0).units.size() == 2 && f.processor.players[0].turn_complete &&
          f.completions == 0 && !second.identity.occupied && !first.identity.occupied &&
          foreign.identity.occupied && minor.identity.occupied && home.identity.occupied,
          "inactive defeat preserves delayed units and unrelated occupations");
    host.occupied_forever = true;
    host.destroyed = {};
    host.PlayerDefeated(3, 3, 2);
    check(foreign.identity.occupied && f.processor.players[3].turn_complete,
          "permanent occupation suppresses cession only");
    check(!f.gameplay.calls && !f.map_random.calls, "no elimination draws");
}

void test_liberation() {
    Fixture f;
    auto& h = f.host;
    auto& city = f.city(0);
    city.queue.effects.choose_production = [&] {
        check(city.buildings.HasBuilding(0) && h.IsAlive(0), "palace before production");
        f.trace.emplace_back("production");
    };
    h.report_revived = [&](Id player, Hash reason) {
        check(player == 0 && reason == 0xd2022433, "liberation report subtype");
        f.trace.emplace_back("report");
    };
    h.CityLiberated(0, &city, 5);
    h.SetAlive(0, false);
    f.trace.clear();
    h.CityLiberated(-1, &city, 5);
    h.CityLiberated(0, nullptr, 5);
    h.CityLiberated(1, &city, 5);
    f.game.players[0].ever_alive = false;
    h.CityLiberated(0, &city, 5);
    check(!h.IsAlive(0) && f.trace.empty(), "wrong owner, null and never-alive exclusions");
    f.game.players[0].ever_alive = true;
    h.OnCityLiberated(0, 1, &city);
    h.OnCityLiberated(0, 2, &city);
    check(f.trace == std::vector<std::string>{"configuration", "alive", "production", "report"},
          "only first liberation revives");
    h.SetAlive(0, false);
    Record stale{{0, 45}, f.grants.State(0).religion};
    h.report_revived = [&](Id owner, Hash type) {
        check(owner == 0 && type == 9, "forward supplied subtype");
        f.trace.emplace_back("missing");
    };
    h.CityLiberated(0, &stale, 9);
    check(f.trace.back() == "missing" && h.IsAlive(0), "missing city still reports");
}

void test_liberation_command() {
    Fixture f;
    auto& w = f.transfers;
    f.cities.plots.resize(f.map.GetPlotCount());
    f.cities.center_district = 0;
    f.cities.workers = [](Record& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    w.RefreshViews();
    w.loyalty.front().martial_law_modifier = 4;
    const Id previous = w.loyalty.front().id;
    auto* city = f.cities.Create(0, {previous, false, false, city_transfer::combat}, {14, 8}, false);
    check(city && previous != 0, "capture for liberation");
    city_transfer::SetOwnerBeforeOccupation(*city, previous);
    w.state(*city).activation.SetJustConqueredFrom(previous);
    f.host.SetAlive(previous, false);
    bool revived = false;
    w.effects.signal = [&](city_transfer::Step step, Record& result, Id actor) {
        if (step != city_transfer::Step::liberated) return;
        check(actor == 0 && !f.host.IsAlive(previous) && !w.pressure.find(previous) &&
              w.pressure.player(previous).martial_law_modifier == 4 && result.key.owner == previous &&
              city_transfer::GetLiberator(result) == actor, "liberated owner exists before revival");
        f.host.OnCityLiberated(previous, actor, &result);
        revived = true;
    };
    f.processor.players[0].active = true;
    city_command_requests::World live{w};
    city_command_requests::Request request;
    check(live.handlers.MakeRequest(CityCommand::destroy, {{{city_command_requests::key::directive, 0}},
          {f.grants}}, request), "liberation request");
    city_command_requests::Message({0, 2, city->key.id}, request).Execute(live);
    const auto* capital = f.host.GetCapitalCity(previous);
    check(revived && f.host.IsAlive(previous) && capital && capital->buildings.HasBuilding(0) &&
          w.pressure.find(previous) && w.pressure.inactive.empty() &&
          w.pressure.player(previous).martial_law_modifier == 4 && w.pressure.at({14, 8}) == &capital->identity,
          "liberation signal revives player before final report");
}

void test_spies() {
    Fixture f;
    auto& h = f.host;
    const PromotionUnitType types[] = {{7, 0}};
    const PromotionType promotions[] = {{7}, {7, {0}}};
    PlayerPromotions player{f.gameplay, 5, types, promotions};
    init::StartingUnit spy{1, 0, 42};
    spy.citizen_name = 6;
    spy.promotions = {1, 0};
    bool can_promote = true, notify = true;
    UnitExperience xp{spy, spy.health, player, can_promote, notify};
    xp.level = 4;
    xp.points = 9;
    auto& held = h.captivity[0];
    held.AddCapturedSpy(xp, f.grants);
    spy.promotions.clear();
    held.AddCapturedSpy(xp, f.grants);
    held.spies.push_back({2, 9, 6, 1});
    held.spies.push_back({1, 9, 8, 1});
    const auto* first = held.GetCapturedSpy(1, 6);
    check(first == &held.spies[0] && first->promotions == std::vector<Id>{0, 1} &&
          first->type == f.grants.types[0].hash && first->level == 4 &&
          !held.GetCapturedSpy(1, 2), "capture snapshot and first match");
    check(first->OwnedBy(1) && !first->OwnedBy(2), "destruction predicate");
    const auto saved = *first;
    held.RemoveCapturedSpy(1, 6);
    check(held.spies.size() == 2 && held.spies[0].owner == 2 && held.spies[1].name == 8,
          "all matching pairs removed stably");
    held.OnPlayerDestroyed(1);
    check(held.spies.size() == 1 && held.spies[0].owner == 2, "owner removal");
    f.city(1);
    auto& capital = f.city(1);
    capital.identity.capital = true;
    check(h.GetCapitalCity(1) == &capital && !h.GetCapitalCity(2), "capital lookup by flag");
    held.spies.push_back({-1, 1, 2, 1});
    held.spies.push_back(saved);
    held.spies.push_back(saved);
    spy.citizen_name = -1;
    SpyUnit restored{xp};
    PlayerEspionage recipient{1};
    h.espionage[1] = &recipient;
    int returned = 0;
    recipient.init_unit = [&](Id owner, PlotCoord pos, Hash type, bool flag) -> SpyUnit* {
        check(flag && owner == 1 && pos == capital.identity.location && type == saved.type,
              "return at original owner's capital");
        if (++returned == 1) {
            check(held.spies.empty(), "snapshot clears before creation");
            held.spies.push_back({3, 5, 6, 1});
            return nullptr;
        }
        return &restored;
    };
    h.ReturnAllCapturedSpies(0);
    check(returned == 2 && xp.points == 0 && xp.level == 4 && spy.citizen_name == 6 &&
          spy.promotions == std::set<Id>{0, 1} && held.spies.size() == 1 &&
          held.spies.front().owner == 3 && !f.gameplay.calls, "release skips missing recipients, "
          "continues on failed creation, restores level without experience");
}

void test_turn_limit() {
    Fixture f;
    auto& begin = f.host.player_begin;
    victory::GameTurnMaxReached missing(nullptr, begin);
    check(missing.Test() == requirements::NotMet, "missing game interface");
    auto limit = std::make_shared<victory::GameTurnMaxReached>(&f.game, begin);
    check(limit->Initialize({std::make_shared<requirements::Definition>()}) &&
          limit->IsTurnLimitReached() == requirements::NeverMet, "unlimited turns");
    f.config.turn_limit = 0xdef9f0af;
    f.game.max_turns = -2;
    check(limit->Test() == requirements::NeverMet, "negative end turn");
    f.game.max_turns = 4;
    f.processor.turn = 4;
    limit->OnGameTurnIncremented();
    check(limit->GetState() == requirements::NotMet, "turn before deadline");
    f.processor.turn = 5;
    begin.Emit(3);
    check(limit->GetState() == requirements::AlwaysMet, "any player begin at deadline");
    f.processor.turn = 6;
    check(limit->Test() == requirements::AlwaysMet, "turn after deadline");
    limit.reset();
    int queries = 0;
    f.config.turn_from_date = [&](auto...) { ++queries; return 0; };
    begin.Emit(1);
    check(!queries, "released turn condition no longer receives events");
}

void test_time_defeat() {
    Fixture f;
    auto& h = f.host;
    auto& manager = f.victory;
    manager.Uninitialize();
    h.defeats.push_back({init::MakeHash("DEFEAT_TIME"), true, true});
    h.victories.push_back({init::MakeHash("VICTORY_SCORE"), true, false});
    f.game.victory = &manager;
    f.config.turn_limit = 0xdef9f0af;
    f.game.max_turns = 9;
    f.processor.turn = 9;
    manager.Initialize();
    manager.InitializeGlobalDefeats();
    check(!manager.GetDefeatRequirements(1, -1), "score enabled culls global time defeat");
    manager.Uninitialize();
    h.victories[0].configured = false;
    manager.Initialize();
    manager.InitializeGlobalDefeats();
    const auto set = manager.GetDefeatRequirements(1, -1);
    check(set && !set->IsMet(), "score disabled allows time defeat");
    std::vector<Id> losses;
    h.report = [&](victory::Event event, Id player, Id defeat) {
        check(event == victory::Event::PlayerDefeated && defeat == 1 && !h.IsAlive(player),
              "time defeat reaches life change before report");
        losses.push_back(player);
    };
    h.player_begin.Emit(2);
    check(losses.empty(), "no premature defeat");
    f.processor.turn = 10;
    h.player_begin.Emit(0);
    h.player_begin.Emit(1);
    check(losses == std::vector<Id>{2, 0, 1} && set->IsMet() && h.IsAlive(3) &&
          f.game.lists.majors.empty() && !f.gameplay.calls && !f.map_random.calls,
          "time limit removes all majors once in snapshot order and spares minor");
}

void test_diplomatic_victory() {
    Fixture f;
    auto& host = f.host;
    auto& points = host.diplomatic_points;
    auto& begin = host.player_begin;
    auto& manager = f.victory;
    const requirements::Parameters params{std::make_shared<requirements::Definition>()};
    using victory::TeamDiplomaticVictory;
    Id current = 1, total = 2;
    TeamDiplomaticVictory invalid(f.game, -1, begin, points);
    check(!invalid.OnInitialize(params) && invalid.Test() == requirements::NeverMet &&
          !invalid.GetProgress(current, total) && current == 1 && total == 2,
          "unresolved team rejects setup and leaves progress alone");
    TeamDiplomaticVictory absent(f.game, 9, begin, points);
    check(absent.Initialize(params) && absent.Test() == requirements::NotMet &&
          !absent.GetProgress(current, total) && current == 1 && total == 2,
          "missing list does not mean permanent failure");
    f.game.EditTeamPlayers(9);
    check(absent.GetProgress(current, total) && !current && total == 20 &&
          absent.Test() == requirements::NotMet, "empty list has zero progress");

    congress::Manager session;
    session.alive_majors = {0, 1};
    auto& first = session.players[0];
    auto& second = session.players[1];
    second.id = 1;
    first.id = 0;
    stats::Stats a{f.grants.State(0).treasury, first}, b{f.grants.State(1).treasury, second};
    first.statistics = &a;
    second.statistics = &b;
    points.stats[0] = &a;
    points.stats[1] = &b;
    f.config.slots[1].team = 0;
    f.game.InitializeLists();
    auto& members = f.game.EditTeamPlayers(0);
    members.insert(members.begin(), -1);
    members.push_back(2);
    f.processor.players[2].alive = false;
    a.ChangeDiplomaticVictoryPoints() = -1;
    b.ChangeDiplomaticVictoryPoints() = -257;
    points.required = 0;
    {
        TeamDiplomaticVictory rule(f.game, 0, begin, points);
        check(rule.Initialize(params) && rule.GetProgress(current, total) && !current && !total &&
              rule.Test() == requirements::NotMet, "negative fractional points floor, display starts at zero");
        points.required = 20;
        a.ChangeDiplomaticVictoryPoints() = 11 * 256;
        b.ChangeDiplomaticVictoryPoints() = 20 * 256 - 1;
        check(rule.GetProgress(current, total) && current == 19 && total == 20 &&
              rule.Test() == requirements::NotMet, "living maximum, no sum or round up");
        a.ChangeDiplomaticVictoryPoints() = 20 * 256;
        rule.OnDiplomaticVPEarned(-1);
        rule.OnDiplomaticVPEarned(2);
        check(!rule.IsMet(), "missing and foreign earners ignored");
        rule.OnDiplomaticVPEarned(1);
        check(rule.IsMet(), "any teammate retests the whole team");
    }
    points.stats[0] = nullptr;
    begin.Emit(0); // A stale listener would require the missing stats.
    points.stats[0] = &a;
    a.ChangeDiplomaticVictoryPoints() = 0;
    manager.Uninitialize();
    host.victories.push_back({init::MakeHash("VICTORY_DIPLOMATIC"), true, false});
    manager.Initialize();
    manager.InitializePlayer(*host.GetValidPlayer(0));
    check(manager.GetVictoryProgress(0, 0, current, total) && current == 19 && total == 20,
          "stock diplomatic set reads live Congress points");
    session.segment = world::Congress::regular;
    session.definitions = {{0, 0x81234567}};
    auto& resolution = session.resolutions.emplace_back(0);
    resolution.target->FindResolutionOptions(session);
    for (const int player : session.alive_majors) {
        check(session.SubmitResolutionVotes(player, 0, 1) &&
              session.SubmitResolutionDecisionFromUi(player, 0, congress::TargetKind::player, 1, 1),
              "explicit votes for the same target");
    }
    session.OnPhaseEnded();
    check(b.GetDiplomaticVictoryPoints() == 21 * 256 - 1 && b.history.diplomatic_steps.size() == 1 &&
          manager.GetVictoryProgress(0, 0, current, total) && current == 20 && total == 20 &&
          manager.GetWinningTeam() == -1 && manager.GetVictoryRequirements().size() == 1,
          "winning ballot updates live progress before the next player begin");
    begin.Emit(3);
    check(manager.GetWinningTeam() == -1, "unrelated activation ignored");
    begin.Emit(0);
    check(manager.GetWinningTeam() == 0 && manager.GetWinningVictoryType() == 0 &&
          manager.GetVictoryRequirements().empty() &&
          manager.GetVictoryProgress(0, 0, current, total) && current == 1 && total == 1 &&
          !f.gameplay.calls && !f.map_random.calls, "meeting threshold freezes met set progress");
}

void test_victory() {
    Fixture f;
    auto& h = f.host;
    auto* settler = f.grants.Create(0, 0);
    auto* other = f.grants.Create(0, 1);
    f.victory.InitializePlayer(*h.GetValidPlayer(0));
    h.UnitDestroyed(*other);
    h.UnitDestroyed(*settler);
    check(h.IsAlive(0), "live settler blocks defeat");
    auto& p = f.processor;
    p.GameUpdate(f);
    p.GameUpdate(f);
    check(p.ActivePlayer() == 0 && p.players[0].turn_updates == 1, "initial activation");
    f.trace.clear();
    p.local_player = 1;
    check(h.GetLocalPlayer() == 1, "player manager reads the live scheduler local player");
    diplomacy::PlayerDiplomacy observer;
    observer.met[0] = observer.at_war[0] = true;
    f.transfers.diplomacy[1].relations = &observer;
    settler->operations.location = {4, 7};
    h.notify_defeat = [&](const victory::DefeatNotice& notice) {
        check(h.IsAlive(0) && f.victory.GetDefeatRequirements(0, 0) &&
              notice == victory::DefeatNotice{1, victory::DefeatNotice::Kind::Known,
                                              {4, 7}, 0, true, false},
              "delayed settler location reaches observer before elimination");
        f.trace.emplace_back("notice");
    };
    h.report = [&](victory::Event e, Id owner, Id type) {
        check(e == victory::Event::PlayerDefeated && owner == 0 && !type &&
              !f.victory.GetDefeatRequirements(0, owner), "victory requirements released");
        f.trace.emplace_back("defeat");
    };
    h.request_session = [&](Id from, Id to, Hash statement) {
        check(!from && to == 1 && statement == 0x07ad627c, "local war session");
        f.trace.emplace_back("session");
    };
    f.cities.dispatch = [&](found_city::Step step, Record*, init::StartingUnit* unit, Id) {
        if (step == found_city::Step::delayed_death) h.UnitDestroyed(*unit);
    };
    f.cities.DelayedDestroy(settler);
    h.UnitDestroyed(*settler);
    check(!h.IsAlive(0) && p.ActivePlayer() == 1 && p.active_count == 1 &&
          p.players[0].turn_updates == 1 && other->operations.IsDelayedDeath() &&
          f.trace == std::vector<std::string>{"notice", "configuration", "dead", "deactivate",
              "update", "defeat", "session"}, "stock defeat hands off before victory report");

    h.report = {};
    h.notify_defeat = {};
    auto& city = f.city(0);
    h.OnCityLiberated(0, 1, &city);
    auto& extra = f.city(0);
    f.transfers.effects.signal = [&](city_transfer::Step step, Record& victim, Id) {
        if (step == city_transfer::Step::destroying) h.CityDestroyed(victim);
    };
    f.transfers.Destroy(&extra);
    check(h.IsAlive(0), "remaining city blocks defeat");
    f.transfers.Destroy(&city);
    check(!h.IsAlive(0) && !f.gameplay.calls && !f.map_random.calls,
          "new registration sees loss of last city");
}

} // namespace

int main() {
    try {
        test_introduction();
        test_new_game_defeat();
        test_alive();
        test_defeat();
        test_liberation();
        test_liberation_command();
        test_spies();
        test_turn_limit();
        test_time_defeat();
        test_diplomatic_victory();
        test_victory();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
