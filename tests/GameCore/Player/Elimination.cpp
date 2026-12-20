#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Player/SpyRecords.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Messages/CityCommand.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using Elimination::Id;
using Elimination::Hash;
namespace init = Simulation::Initialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter,
                 TurnEffects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    CityTransfer::World transfers{cities};
    Elimination::World host{transfers, *this};
    GameCore::Game::VictoryManager victory{host};
    std::vector<std::string> trace;
    std::vector<Id> at_configuration;
    int completions = 0;

    explicit Fixture(bool fresh = false) {
        gameplay.Initialize(37);
        map_random.Initialize(42);

        grants.types = {{GameCore::Utilities::MakeHash("UNIT_SETTLER")}, {GameCore::Utilities::MakeHash("UNIT_WARRIOR")}};
        cities.capital_buildings = {true};
        host.defeats.push_back({GameCore::Utilities::MakeHash("DEFEAT_DEFAULT"), true, false});
        if (fresh) return;
        game.InitializePlayerManager();
        for (Id id : {2, 0, 3, 1}) {
            auto& slot = config.slots[id];
            slot.civilization = 300 + id;
            slot.level = id == 3 ? Simulation::Religion::minor_level : init::major;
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

    GameCore::City::Instance& city(Id owner, Id previous = -1) {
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
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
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
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override { trace.emplace_back("update"); }
};

void test_warmonger_level() {
    Test::DefinitionContext host;
    auto& repo = host.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::EraCollection&>(repo->GetEraDefinitions());
    GameCore::Rules::Players::Instance rules;
    check(!rules.GetWarmongerLevel(0).base.length, "empty era list");
    for (int points : {5, 10}) {
        auto row = std::make_unique<GameCore::Definition::Era>();
        row->SetWarmongerPoints(points);
        row->m_WarmongerLevelDescription = points == 5 ? "LOW" : "HIGH";
        rows.push_back(std::move(row));
    }
    for (int points : {-1, 5, 6, 11}) {
        const auto name = rules.GetWarmongerLevel(points);
        check(std::string_view(name.base.buffer.get(), name.base.length) == (points <= 5 ? "LOW" : "HIGH"),
              "first inclusive threshold or final era");
    }
}

void test_introduction() {
    GameCore::Rules::Manager registry;
    registry.Register("PLAYERS", {});
    check(!GameCore::Rules::Players::Instance::Get(registry), "no player rules before creation");
    registry.Initialize();
    auto* installed = GameCore::Rules::Players::Instance::Get(registry);
    check(installed && installed == registry.GetRules(GameCore::Utilities::MakeHash("PLAYERS")), "live player rules");
    check(installed->IsKindOf(0) && !installed->IsFinalKindOf(0) &&
          installed->IsKindOf(0xe6f44243) && installed->IsFinalKindOf(0xe6f44243) &&
          !installed->IsKindOf(1) && !installed->IsFinalKindOf(1), "player rule type and base");
    auto witness = std::make_shared<int>(1);
    installed->report = [witness](Hash, Hash, Hash, Id) {};
    installed->Uninitialize();
    check(witness.use_count() == 1 && !GameCore::Rules::Players::Instance::Get(registry),
          "player rule release destroys its callbacks and clears the slot");
    registry.Uninitialize();
    check(registry.entries.empty(), "manager skips the released player rule");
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
    rules.introduced = [&](GameCore::Player::Instance& player, Hash reason) {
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
    f.config.EditMapConfiguration().SetSeedInput(917431);
    for (Id id : {0, 1}) {
        auto& slot = f.config.slots[id];
        slot = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, init::major, id};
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
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance*, GameCore::Unit::Instance* unit, Id) {
        if (step == FoundCity::Step::delayed_death) f.host.UnitDestroyed(*unit);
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
          f.game.lists.teams.at(GameCore::TeamTypes(0)) == GameCore::Player::List{&f.game.players[0]} &&
          f.transfers.alive.empty() && f.transfers.ever_alive.at(0) == &city.faith &&
          !p.turn_complete, "roster and historical views after death");
    f.processor.alive_order.clear();
    host.SetAlive(0, false);
    check(f.processor.alive_order == f.game.lists.alive, "unchanged state still rebuilds lists");
    auto handle = f.game.GetSignals().player_revived.SubscribeHandle([&](const auto* player) {
        check(player == &f.game.players[0] && host.IsAlive(0) && p.turn_complete &&
              f.game.GetAliveIDs() == f.processor.alive_order, "live revival after roster and processor");
        f.trace.emplace_back("player");
    });
    auto unsubscribe = host.SubscribePlayer([&](const Victory::Player& player) {
        check(&player == zero && player.alive && !p.needs_activation &&
              p.turn_complete && p.automation_processed && f.completions == 4 &&
              f.transfers.alive.at(0) == &city.faith, "revival precedes player signal");
        f.trace.emplace_back("revived");
    });
    host.SetAlive(0, true);
    host.SetAlive(0, true);
    check(f.completions == 4 && f.trace == std::vector<std::string>{
        "configuration", "dead", "configuration", "configuration", "player", "revived", "alive",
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
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance*, GameCore::Unit::Instance* u, Id) {
        if (step != FoundCity::Step::delayed_death) return;
        check(!host.IsAlive(0) && u == unit && first.identity.occupied, "delay after death");
        f.trace.emplace_back("unit");
    };
    host.city_ceded = [&](Id previous, const GameCore::City::Instance& city) {
        check(previous == 0 && !city.identity.occupied && &city == f.transfers.Find(city.key),
              "ceded dispatch follows occupancy report");
        f.trace.push_back("ceded" + std::to_string(city.key.owner));
    };
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Emergency::Manager emergencies{session, diplomacy};
    auto& emergency = emergencies.add(1, 2);
    emergency.members = {0, 2, 0};
    host.emergencies = &emergencies;
    host.captivity[2].spies = {SpyRecords::Captive(0, 1, 4, 1)};
    host.captivity[0].spies = {SpyRecords::Captive(1, 1, 6, 3)};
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
    GameCore::City::Instance stale{{0, 45}, f.grants.State(0).religion};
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
    f.cities.workers = [](GameCore::City::Instance& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    w.RefreshViews();
    w.loyalty.front().ChangeMartialLawModifier(4);
    const Id previous = w.loyalty.front().id;
    auto* city = f.cities.Create(0, {previous, false, false, CityTransfer::combat}, {14, 8}, false);
    check(city && previous != 0, "capture for liberation");
    CityTransfer::SetOwnerBeforeOccupation(*city, previous);
    w.state(*city).activation.SetJustConqueredFrom(previous);
    f.host.SetAlive(previous, false);
    bool revived = false;
    w.effects.signal = [&](CityTransfer::Step step, GameCore::City::Instance& result, Id actor) {
        if (step != CityTransfer::Step::liberated) return;
        check(actor == 0 && !f.host.IsAlive(previous) && !w.pressure.find(previous) &&
              w.pressure.player(previous).GetMartialLawModifier() == 4 && result.key.owner == previous &&
              CityTransfer::GetLiberator(result) == actor, "liberated owner exists before revival");
        f.host.OnCityLiberated(previous, actor, &result);
        revived = true;
    };
    f.processor.players[0].active = true;
    CityCommandRequests::World live{w};
    CityCommandRequests::Request request;
    check(live.handlers.MakeRequest(CityCommand::destroy, {{{CityCommandRequests::Key::directive, 0}},
          {f.grants}}, request), "liberation request");
    GameCore::Messages::CityCommand({GameCore::PlayerTypes(0), city->key.id, GameCore::Player::ComponentID::CITY}, request).Execute(live);
    const auto* capital = f.host.GetCapitalCity(previous);
    check(revived && f.host.IsAlive(previous) && capital && capital->buildings.HasBuilding(0) &&
          w.pressure.find(previous) && w.pressure.inactive.empty() &&
          w.pressure.player(previous).GetMartialLawModifier() == 4 && w.pressure.at({14, 8}) == &capital->identity,
          "liberation signal revives player before final report");
}

void test_spies() {
    Fixture f;
    auto& h = f.host;
    const PromotionUnitType types[] = {{7, 0}};
    const PromotionType promotions[] = {{7}, {7, {0}}};
    PlayerPromotions player{f.gameplay, 5, types, promotions};
    GameCore::Unit::Instance spy{1, 0, 42};
    spy.citizen_name = 6;
    spy.promotions = {1, 0};
    bool can_promote = true, notify = true;
    GameCore::Unit::Experience xp{spy, spy.health, player, can_promote, notify};
    xp.level = 4;
    xp.points = 9;
    auto& held = h.captivity[0];
    held.AddCapturedSpy(xp, f.grants);
    spy.promotions.clear();
    held.AddCapturedSpy(xp, f.grants);
    held.spies.push_back(SpyRecords::Captive(2, 9, 6, 1));
    held.spies.push_back(SpyRecords::Captive(1, 9, 8, 1));
    check(held.spies[1].m_ePromotions.empty() &&
          held.spies[1].m_ePromotion == GameCore::UnitPromotionTypes(-1), "empty capture");
    const auto* first = held.GetCapturedSpy(1, 6);
    check(first == &held.spies[0] && std::ranges::equal(first->m_ePromotions, SpyRecords::Promotions({0, 1})) &&
          first->m_eUnitTypeHash == f.grants.types[0].hash && first->m_iLevel == 4 &&
          !held.GetCapturedSpy(1, 2), "capture snapshot and first match");
    check(Elimination::OwnedBy(*first, GameCore::PlayerTypes(1)) &&
          !Elimination::OwnedBy(*first, GameCore::PlayerTypes(2)), "destruction predicate");
    const auto saved = *first;
    held.RemoveCapturedSpy(1, 6);
    check(held.spies.size() == 2 && held.spies[0].m_eOwningPlayer == GameCore::PlayerTypes(2) && held.spies[1].m_iNameIndex == 8,
          "all matching pairs removed stably");
    held.OnPlayerDestroyed(1);
    check(held.spies.size() == 1 && held.spies[0].m_eOwningPlayer == GameCore::PlayerTypes(2), "owner removal");
    f.city(1);
    auto& capital = f.city(1);
    capital.identity.capital = true;
    check(h.GetCapitalCity(1) == &capital && !h.GetCapitalCity(2), "capital lookup by flag");
    held.spies.push_back(SpyRecords::Captive(-1, 1, 2, 1));
    held.spies.push_back(saved);
    held.spies.push_back(saved);
    spy.citizen_name = -1;
    SpyUnit restored{xp};
    GameCore::Player::Espionage recipient{1};
    h.espionage[1] = &recipient;
    int returned = 0;
    recipient.init_unit = [&](Id owner, PlotCoord pos, Hash type, bool flag) -> SpyUnit* {
        check(flag && owner == 1 && pos == capital.identity.location && type == saved.m_eUnitTypeHash,
              "return at original owner's capital");
        if (++returned == 1) {
            check(held.spies.empty(), "snapshot clears before creation");
            held.spies.push_back(SpyRecords::Captive(3, 5, 6, 1));
            return nullptr;
        }
        return &restored;
    };
    h.ReturnAllCapturedSpies(0);
    check(returned == 2 && xp.points == 0 && xp.level == 4 && spy.citizen_name == 6 &&
          spy.promotions == std::set<Id>{0, 1} && held.spies.size() == 1 &&
          held.spies.front().m_eOwningPlayer == GameCore::PlayerTypes(3) && !f.gameplay.calls, "release skips missing recipients, "
          "continues on failed creation, restores level without experience");
}

void test_turn_limit() {
    Fixture f;
    auto& begin = f.game.GetSignals().player_turn_start;
    GameEffects::Requirements::GameTurnMaxReached missing(nullptr, begin);
    check(!missing.IsActive() && missing.GetInstanceId() == -1 && !missing.GetDefinition() &&
          begin.Empty(), "turn limit construction leaves begin signal unbound");
    check(missing.Test() == GameEffects::RequirementState::NotMet, "missing game interface");
    auto limit = std::make_shared<GameEffects::Requirements::GameTurnMaxReached>(&f.game, begin);
    check(limit->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>()}) &&
          limit->IsTurnLimitReached() == GameEffects::RequirementState::NeverMet, "unlimited turns");
    f.config.turn_limit = 0xdef9f0af;
    f.game.max_turns = -2;
    check(limit->Test() == GameEffects::RequirementState::NeverMet, "negative end turn");
    f.game.max_turns = 4;
    f.processor.turn = 4;
    limit->OnGameTurnIncremented();
    check(limit->GetState() == GameEffects::RequirementState::NotMet, "turn before deadline");
    f.processor.turn = 5;
    begin.Emit(3);
    check(limit->GetState() == GameEffects::RequirementState::AlwaysMet, "any player begin at deadline");
    f.processor.turn = 6;
    check(limit->Test() == GameEffects::RequirementState::AlwaysMet, "turn after deadline");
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
    h.defeats.push_back({GameCore::Utilities::MakeHash("DEFEAT_TIME"), true, true});
    h.victories.push_back({GameCore::Utilities::MakeHash("VICTORY_SCORE"), true, false});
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
    h.report = [&](Victory::Event event, Id player, Id defeat) {
        check(event == Victory::Event::PlayerDefeated && defeat == 1 && !h.IsAlive(player),
              "time defeat reaches life change before report");
        losses.push_back(player);
    };
    f.game.GetSignals().player_turn_start.Emit(2);
    check(losses.empty(), "no premature defeat");
    f.processor.turn = 10;
    f.game.GetSignals().player_turn_start.Emit(0);
    f.game.GetSignals().player_turn_start.Emit(1);
    check(losses == std::vector<Id>{2, 0, 1} && set->IsMet() && h.IsAlive(3) &&
          f.game.lists.majors.empty() && !f.gameplay.calls && !f.map_random.calls,
          "time limit removes all majors once in snapshot order and spares minor");
}

void test_diplomatic_victory() {
    Fixture f;
    auto& host = f.host;
    auto& points = host.diplomatic_points;
    auto& begin = f.game.GetSignals().player_turn_start;
    auto& manager = f.victory;
    const Requirements::Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>()};
    Id current = 1, total = 2;
    GameEffects::Requirements::TeamDiplomaticVictory invalid(f.game, -1, begin, points);
    check(!invalid.IsActive() && invalid.GetInstanceId() == -1 && !invalid.GetDefinition() &&
          begin.Empty(), "diplomatic victory starts detached");
    check(!invalid.OnInitialize(params) && invalid.Test() == GameEffects::RequirementState::NeverMet &&
          !invalid.GetProgress(current, total) && current == 1 && total == 2,
          "unresolved team rejects setup and leaves progress alone");
    GameEffects::Requirements::TeamDiplomaticVictory absent(f.game, 9, begin, points);
    check(absent.Initialize(params) && absent.Test() == GameEffects::RequirementState::NotMet &&
          !absent.GetProgress(current, total) && current == 1 && total == 2,
          "missing list does not mean permanent failure");
    f.game.EditTeamPlayers(GameCore::TeamTypes(9));
    check(absent.GetProgress(current, total) && !current && total == 20 &&
          absent.Test() == GameEffects::RequirementState::NotMet, "empty list has zero progress");

    GameCore::Congress::Manager session;
    session.alive_majors = {0, 1};
    auto& first = session.players[0];
    auto& second = session.players[1];
    second.id = 1;
    first.id = 0;
    GameCore::Player::Stats a{f.grants.State(0).treasury, first}, b{f.grants.State(1).treasury, second};
    first.statistics = &a;
    second.statistics = &b;
    CityTransfer::Player teammate0{f.transfers, 0}, teammate1{f.transfers, 1};
    CityTransfer::Roster roster0{teammate0}, roster1{teammate1};
    roster0.grants.statistics = &a;
    roster1.grants.statistics = &b;
    check(points.DiplomaticVictoryPointsRequired() == 20, "stock diplomatic threshold");
    f.config.slots[1].team = 0;
    f.game.InitializeLists();
    auto& members = f.game.EditTeamPlayers(GameCore::TeamTypes(0));
    members.insert(members.begin(), nullptr);
    members.push_back(&f.game.players[2]);
    f.processor.players[2].alive = false;
    a.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(-1));
    b.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(-257));
    points.required = -1;
    check(points.DiplomaticVictoryPointsRequired() == -1, "signed threshold read without clamping");
    points.required = 0;
    {
        GameEffects::Requirements::TeamDiplomaticVictory rule(f.game, 0, begin, points);
        check(rule.Initialize(params) && rule.GetProgress(current, total) && !current && !total &&
              rule.Test() == GameEffects::RequirementState::NotMet, "negative fractional points floor, display starts at zero");
        points.required = 20;
        a.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(11 * 256));
        b.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(20 * 256 - 1));
        check(rule.GetProgress(current, total) && current == 19 && total == 20 &&
              rule.Test() == GameEffects::RequirementState::NotMet, "living maximum, no sum or round up");
        a.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(20 * 256));
        rule.OnDiplomaticVPEarned(-1);
        rule.OnDiplomaticVPEarned(2);
        check(!rule.IsMet(), "missing and foreign earners ignored");
        rule.OnDiplomaticVPEarned(1);
        check(rule.IsMet(), "any teammate retests the whole team");
    }
    roster0.grants.statistics = nullptr;
    begin.Emit(0); // A stale listener would require the missing stats.
    bool missing_rejected = false;
    try { (void)GameEffects::Requirements::TeamDiplomaticVictory(f.game, 0, begin, points).Test(); }
    catch (const std::logic_error&) { missing_rejected = true; }
    check(missing_rejected, "living teammate without statistics cannot silently contribute zero");
    roster0.grants.statistics = &a;
    a.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(0));
    manager.Uninitialize();
    host.victories.push_back({GameCore::Utilities::MakeHash("VICTORY_DIPLOMATIC"), true, false});
    manager.Initialize();
    manager.InitializePlayer(*host.GetValidPlayer(0));
    check(manager.GetVictoryProgress(0, 0, current, total) && current == 19 && total == 20,
          "stock diplomatic set reads live player statistics");
    session.segment = World::Congress::regular;
    session.definitions = {{0, 0x81234567}};
    auto& resolution = session.resolutions.emplace_back(0);
    resolution.target->FindResolutionOptions(session);
    for (const int player : session.alive_majors) {
        check(session.SubmitResolutionVotes(player, 0, 1) &&
              session.SubmitResolutionDecisionFromUi(player, 0, Congress::TargetKind::player, 1, 1),
              "explicit votes for the same target");
    }
    session.OnPhaseEnded();
    check(b.GetDiplomaticVictoryPoints().Value().raw == 21 * 256 - 1 && b.GetDiplomaticVictoryPoints().Steps().size() == 1 &&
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

// Real player managers, stock score categories and a shared Congress record.
// The test supplies the starting roster, votes, era awards and completion requests.
struct VictoryTurns : Fixture {
    Components::Context context;
    Components::Game registry{context, {}};
    init::WorldEffects world_effects{game};
    WorldTurnManager rounds{.gameplay = gameplay, .effects = world_effects, .game = &game};
    Score::Eras scores;
    GameCore::Game::GreatPeople people;
    Eras::EraSignals era_events;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Congress::Manager session;
    struct Participant {
        CityTransfer::Player owner;
        CityTransfer::Roster roster{owner};
        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Economic{100}, {}};
        Score::Player inputs;
        GameCore::Player::Scoring score{inputs};
        GameCore::Player::Stats stats;
        PlayerUpkeep upkeep;

        Participant(VictoryTurns& f, Id id)
            : owner{f.transfers, id}, stats{roster.grants.treasury, f.session.players[id]},
              upkeep{f.techs, roster.grants.techs, roster.grants.treasury, f.culture,
                     roster.grants.culture, influence, resources} {
            inputs.id = id;
            inputs.techs = &roster.grants.techs;
            inputs.game_culture = &f.culture;
            inputs.culture = &roster.grants.culture;
            inputs.eras = &f.scores;
            auto& congress = f.session.players[id];
            congress.id = id;
            congress.statistics = &stats;
            stats.score = &inputs;
            stats.Initialize(roster.grants, false);
            upkeep.stats = &stats;
            upkeep.scoring = &score;
            upkeep.congress = &congress;
            roster.manager.upkeep = &upkeep;
            f.managers[id] = &roster.manager;
        }
    };
    std::map<Id, Participant> participants;
    std::vector<Id> starts, ends, activations;
    std::vector<std::pair<Id, Id>> winners;

    explicit VictoryTurns(Id limit) : Fixture(true) {
        game.components = &registry;
        world = &rounds;
        game.victory = &victory;
        game.InitializePlayerManager();
        for (Id id : {0, 1, 2}) {
            config.slots[id] = GameCore::Configuration::Player::Instance{3, 123, Hash(300 + id), init::major, id == 1 ? 1 : 4};
            check(game.ManagerInitializePlayer(id, 0), "turn fixture allocates humans");
            participants.try_emplace(id, *this, id);
        }
        people.eras = {{0, 0}};
        ages.Reset();
        people.current_era = 0;
        ages.SubscribeToSignals(era_events);
        ages.golden[0] = ages.dark[1] = true;
        ages.choices[2].vActiveCommemorations = {GameCore::CommemorationTypes(0)};
        config.turn_limit = 0xdef9f0af;
        game.max_turns = limit;
        host.victories = {{GameCore::Utilities::MakeHash("VICTORY_SCORE"), true, false},
                          {GameCore::Utilities::MakeHash("VICTORY_DIPLOMATIC"), true, false}};
        auto& signals = game.GetSignals();
        signals.turn_started.Subscribe([&](Hash turn) {
            check(processor.phase == -1 && processor.ActivePlayer() == -1 && rounds.timeline_initialized,
                  "start follows world upkeep before activation");
            starts.push_back(turn);
        });
        signals.turn_ended.Subscribe([&](Hash turn) {
            check(processor.phase == -1 && processor.advance_turn, "end follows phase cleanup");
            ends.push_back(turn);
        });
        signals.player_turn_start.Subscribe([&](Id player) {
            check(participants.at(player).score.cached_turn != processor.turn, "begin precedes score");
            activations.push_back(player);
        });
        signals.team_victorious.Subscribe([&](Id team, Id type) {
            check(victory.GetWinningTeam() == team && victory.GetWinningVictoryType() == type &&
                  victory.GetVictoryRequirements().empty() && !ages.golden[0] && !ages.dark[1] &&
                  ages.choices[2].vActiveCommemorations.empty(), "winner and final-era cleanup visible on the same signal");
            winners.emplace_back(team, type);
        });
        host.report = [&](Victory::Event event, Id team, Id type) {
            check(event == Victory::Event::TeamWon && winners == std::vector{std::pair{team, type}},
                  "winner signal precedes report");
        };
    }

    void register_teams() {
        victory.Initialize();
        victory.InitializeGlobalDefeats();
        for (auto id : game.GetAliveMajorIDs())
            check(victory.InitializeRosterPlayer(id), "bind player victory sets");
        check(victory.GetVictoryRequirements().size() == 4, "one set per type and distinct team");
    }

    bool progress(Id team, Id type, Id expected, Id maximum) const {
        Id current, total;
        return victory.GetVictoryProgress(team, type, current, total) && current == expected && total == maximum;
    }

    void begin_round() {
        processor.GameUpdate(*this);
        check(processor.ActivePlayer() == 0 && !processor.players[0].turn_updates, "world yields before upkeep");
    }

    void activate(Id id) {
        processor.GameUpdate(*this);
        check(processor.ActivePlayer() == id && processor.players[id].turn_updates == 1 &&
              participants.at(id).score.cached_turn == processor.turn, "sequential activation caches score");
    }

    void finish(Id id) { processor.ExecutePlayerTurnComplete(id, 0xb6fa1284, false, *this); }

    void check_rng() const {
        check(gameplay.GetSeed() == 37 && map_random.GetSeed() == 42 &&
              !gameplay.GetCallCount() && !map_random.GetCallCount(), "rounds preserve both RNG streams");
    }
};

void test_activation_signals() {
    VictoryTurns f{10};
    f.register_teams();
    f.begin_round();
    auto& p = f.processor;
    auto& owner = f.participants.at(0);
    p.DoTurnActivate(0, f);
    owner.stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(20 * 256));
    p.players[0].needs_activation_event = true;
    p.DoTurnActivate(0, f);
    check(f.activations == std::vector<Id>{0} && f.winners.empty() &&
          f.progress(4, 1, 20, 20), "reactivation skips first-activation checks");
    // An externally supplied activation still has the game's signal origin.
    f.managers[2] = nullptr;
    p.DoTurnActivate(2, f);
    check(f.activations == std::vector<Id>{0, 2} && f.winners == std::vector{std::pair{4, 1}},
          "a teammate with external upkeep triggers one first-activation signal");
    f.check_rng();
}

void test_score_turns() {
    VictoryTurns f{2};
    f.scores.ChangeEraScore(0, 4, 1);
    f.scores.ChangeEraScore(1, 7, 1);
    f.scores.ChangeEraScore(2, 4, 1);
    f.register_teams();
    check(f.progress(4, 0, 100, 100) && f.progress(1, 0, 0, 100) &&
          !f.victory.GetVictoryRequirements(0, 4)->IsMet(), "deadline has zero weight and still gates a win");
    f.begin_round();
    f.activate(0);
    bool rejected = false;
    try { f.processor.ExecutePlayerTurnComplete(0, 0xb6fa1284, true, f); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && f.processor.ActivePlayer() == 0 && f.activations.size() == 1 && f.winners.empty(),
          "paused completion cannot fire a second begin");
    f.finish(0);
    rejected = false;
    try { f.finish(0); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && f.processor.ActivePlayer() == 1 && f.activations.size() == 1,
          "duplicate request cannot advance the new owner");
    f.activate(1);
    f.scores.ChangeEraScore(1, 2, 1);
    f.finish(1);
    f.activate(2);
    check(f.progress(4, 0, 100, 100) && f.participants.at(1).score.cached_score == 7,
          "same-turn activation sees cached rival score");
    check(f.participants.at(1).score.CalculateScore(1, true) == 9 && f.progress(1, 0, 0, 100),
          "score write alone does not invalidate the ranking");
    f.finish(2);
    check(f.progress(1, 0, 100, 100) && f.ends == std::vector<Id>{1}, "end refreshes ranking");

    f.begin_round();
    for (Id id : {0, 1, 2}) {
        f.activate(id);
        f.finish(id);
    }
    check(f.winners.empty() && f.ages.golden[0] && f.ages.dark[1], "second round still below deadline");
    f.scores.ChangeEraScore(2, 2, 1);
    f.begin_round();
    check(f.progress(4, 0, 100, 100) && f.progress(1, 0, 0, 100) && f.winners.empty(),
          "new turn reads teammates' live scores before the player deadline");
    f.activate(0);
    check(f.starts == std::vector<Id>{1, 2, 3} && f.ends == std::vector<Id>{1, 2} &&
          f.activations == std::vector<Id>{0, 1, 2, 0, 1, 2, 0} &&
          f.winners == std::vector{std::pair{4, 0}} && f.progress(4, 0, 1, 1) &&
          f.progress(1, 0, 0, 100), "first activation freezes the winning team and pending rival progress");
    f.scores.ChangeEraScore(1, 100, 1);
    f.finish(0);
    f.activate(1);
    check(f.winners.size() == 1 && f.progress(1, 0, 0, 100) && !f.victory.SetWinningTeam(1, 0),
          "subsequent activations and direct requests cannot replace a winner");
    f.check_rng();
}

void test_diplomatic_turns() {
    VictoryTurns f{100};
    auto& member = f.participants.at(2).stats;
    member.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(20 * 256 - 1));
    f.register_teams();
    f.begin_round();
    for (Id id : {0, 1, 2}) {
        f.activate(id);
        f.finish(id);
    }
    check(f.winners.empty() && f.progress(4, 1, 19, 20), "fractional points stay below threshold");
    auto& session = f.session;
    session.alive_majors = f.game.GetAliveMajorIDs();
    session.segment = World::Congress::regular;
    session.definitions = {{0, 0x81234567}};
    session.resolutions.emplace_back(0).target->FindResolutionOptions(session);
    for (auto id : session.alive_majors)
        check(session.SubmitResolutionVotes(id, 0, 1) &&
              session.SubmitResolutionDecisionFromUi(id, 0, Congress::TargetKind::player, 1, 1),
              "explicit votes for a shared target");
    session.OnPhaseEnded();
    f.begin_round();
    check(f.progress(4, 1, 20, 20) && f.winners.empty(), "Congress updates progress before activation");
    f.activate(0);
    check(f.winners == std::vector{std::pair{4, 1}} && f.progress(4, 1, 1, 1) &&
          f.activations == std::vector<Id>{0, 1, 2, 0}, "teammate activation resolves diplomatic win");
    f.check_rng();
}

void test_time_defeat_turns() {
    VictoryTurns f{1};
    f.host.victories.front().configured = false;
    f.host.defeats.push_back({GameCore::Utilities::MakeHash("DEFEAT_TIME"), true, true});
    std::vector<Id> defeated;
    f.host.report = [&](Victory::Event event, Id player, Id defeat) {
        check(event == Victory::Event::PlayerDefeated && defeat == 1 && !f.host.IsAlive(player),
              "deadline signals a loss after roster removal");
        defeated.push_back(player);
    };
    f.victory.Initialize();
    f.victory.InitializeGlobalDefeats();
    for (auto id : f.game.GetAliveMajorIDs()) f.victory.InitializeRosterPlayer(id);
    check(f.victory.GetVictoryRequirements().size() == 2 && f.victory.GetDefeatRequirements(1, -1),
          "disabled score leaves diplomatic sets and enables the time defeat");
    f.begin_round();
    for (Id id : {0, 1, 2}) {
        f.activate(id);
        f.finish(id);
    }
    f.begin_round();
    check(defeated.empty(), "no defeat on the world signal alone");
    f.processor.GameUpdate(f);
    check(defeated == std::vector<Id>{0, 1, 2} && f.game.GetAliveMajorIDs().empty() &&
          f.processor.ActivePlayer() == -1 && !f.processor.active_count && f.winners.empty() &&
          f.victory.GetVictoryRequirements().empty() && f.ends == std::vector<Id>{1},
          "active time defeat removes all majors without another end-turn signal");
    f.check_rng();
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
    GameCore::Player::Diplomacy observer;
    observer.met[0] = observer.at_war[0] = true;
    f.transfers.diplomacy[1].relations = &observer;
    settler->operations.location = {4, 7};
    h.notify_defeat = [&](const Victory::DefeatNotice& notice) {
        check(h.IsAlive(0) && f.victory.GetDefeatRequirements(0, 0) &&
              notice == Victory::DefeatNotice{1, Victory::DefeatNotice::Kind::Known,
                                              {4, 7}, 0, true, false},
              "delayed settler location reaches observer before elimination");
        f.trace.emplace_back("notice");
    };
    h.report = [&](Victory::Event e, Id owner, Id type) {
        check(e == Victory::Event::PlayerDefeated && owner == 0 && !type &&
              !f.victory.GetDefeatRequirements(0, owner), "victory requirements released");
        f.trace.emplace_back("defeat");
    };
    h.request_session = [&](Id from, Id to, Hash statement) {
        check(!from && to == 1 && statement == 0x07ad627c, "local war session");
        f.trace.emplace_back("session");
    };
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance*, GameCore::Unit::Instance* unit, Id) {
        if (step == FoundCity::Step::delayed_death) h.UnitDestroyed(*unit);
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
    f.transfers.effects.signal = [&](CityTransfer::Step step, GameCore::City::Instance& victim, Id) {
        if (step == CityTransfer::Step::destroying) h.CityDestroyed(victim);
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
        test_warmonger_level();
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
        test_activation_signals();
        test_score_turns();
        test_diplomatic_turns();
        test_time_defeat_turns();
        test_victory();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
