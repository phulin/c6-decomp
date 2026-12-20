#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
namespace rel = Simulation::Religion;
namespace ru = ReligiousUnits;
namespace ops = SkipTurn;
using rel::Id;
namespace po = PlayerOperations;
using po::Operation;
using ru::Hash;
using ru::FoundingFailure;
constexpr Hash religions[]{0x1000, 0xabc12345, 0x2000};
constexpr Hash beliefs[]{0x9000, 0x99999999, 0x4000, 0x5000};
constexpr Hash classes[]{11, 12, 12, 13};
constexpr Id players[]{0, 1};
constexpr rel::Site sites[]{{true, true}};
constexpr bool unit_types[]{true, false};
constexpr PlotCoord site{2, 2};
constexpr Hash unit_id = 65536;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : init::Effects, rel::Effects, rel::FoundingEffects, Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{12, 9, true, false};
    init::Initializer setup{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    Policies::Rules policies;
    World::Religion world;
    init::StartingGrants grants{setup, techs, civics, policies, world, *this, *this};
    GameCore::Game::Religion game{map, *this};
    GameCore::City::Placement cities{grants, game};
    std::vector<GameCore::City::Religion*> all;
    std::vector<FoundingFailure> failures;
    ru::FoundingRules rules{cities, *this, unit_types};
    GameCore::Unit::Operations::FoundReligion handler{rules, &failures};
    ops::Context context{0, unit_id, 0, -1, 31, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::vector<std::pair<const GameCore::City::Religion*, Id>> reports;
    std::string trace;
    Hash operation = 0;
    Id activated = -2, added = -2;

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        config.slots[1] = GameCore::Configuration::Player::Instance{3, 2, 3, init::major};
        setup.grants = &grants;
        grants.types.resize(2);
        grants.types.front().base_moves = 4;
        auto& p = grants.State(0);
        p.units.emplace(unit_id, GameCore::Unit::Instance{0, 0, unit_id});
        p.movement.units.try_emplace(unit_id);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        moving().remaining_q8 = 256;
        unit().operations.location = site;
        grants.occupants.AddUnit({GameCore::PlayerTypes(0), unit_id, GameCore::Player::ComponentID::UNIT}, site, 0, map);
        grants.layer_zero_counts[map.GetPlotIndex(site)] = 1;
        cities.plots.resize(map.GetPlotCount());
        cities.dispatch = [this](FoundCity::Step step, auto*, auto*, Id) {
            if (step == FoundCity::Step::delayed_death) trace += "death ";
            if (step == FoundCity::Step::remove_sight) trace += "sight ";
        };
        game.ever_alive_players = players;
        game.religion_hashes = religions;
        game.beliefs = {beliefs, classes, 4};
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        context.handlers = {{15, &handler}};
        gameplay.Initialize(123);
        map_rng.Initialize(321);
    }

    GameCore::Unit::Instance& unit() { return grants.players.at(0).units.at(unit_id); }
    Simulation::Movement::Unit& moving() { return grants.players.at(0).movement.units.at(unit_id); }
    GameCore::Player::Religion& player(Id owner = 0) { return grants.State(owner).religion; }
    GameCore::Unit::Operations::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }
    GameCore::Player::Operations::Manager registry;
    po::Manager commands() {
        registry.Initialize();
        return {registry, *this, 0, true, true, true, false, po::Religion{game, world, player(), *this, 31}};
    }

    GameCore::City::Instance& city(Id owner, PlotCoord location, bool has_site = true) {
        const auto index = map.GetPlotIndex(location);
        const auto id = Hash(65536 + index);
        auto& row = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
                                                             player(owner)).first->second;
        row.view.location = location;
        row.city.population = 3;
        row.faith.Initialize(row.view);
        row.faith.entries = {{GameCore::ReligionTypes(2), 3, 300, false}};
        row.faith.majority = 2;
        auto& tile = cities.plots.at(index);
        tile.owner = owner;
        tile.purchased = row.key;
        if (has_site) {
            row.view.buildings = sites;
            row.buildings.entries.resize(1);
            row.buildings.SetBuildingLocation(0, index);
        }
        all.push_back(&row.faith);
        game.alive_cities = game.ever_alive_cities = all;
        return row;
    }

    void unchanged_rng() const {
        check(gameplay.GetSeed() == 123 && gameplay.GetCallCount() == 0 &&
              map_rng.GetSeed() == 321 && map_rng.GetCallCount() == 0, "unexpected RNG draw");
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, rel::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, rel::FaithItem, Id) override {}
    void Notify(Id, rel::FaithNotice type) override {
        if (type == rel::FaithNotice::choose_pantheon) trace += "pantheon? ";
        if (type == rel::FaithNotice::choose_religion) trace += "religion? ";
        if (type == rel::FaithNotice::choose_belief) trace += "belief? ";
    }
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override { trace += "balance "; }
    void Report(Id, rel::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion& city, Id previous, Id type) override {
        check(previous == 2 && type == 1 && city.majority == 1 &&
              game.GetReligion(1)->founder == 0, "founding record precedes city conversion");
        trace += "convert ";
    }
    void ReportReligion(const GameCore::City::Religion& city, Id type) override {
        reports.emplace_back(&city, type);
        trace += "city ";
    }
    void PlayerSignal(Id responsible, Id owner, Id type) override {
        check(responsible == -1 && owner == 0 && type == 1, "conversion signal");
        trace += "player ";
    }
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {
        throw std::runtime_error("unexpected foreign conversion");
    }
    void ReportFollowers(const GameCore::City::Religion&) override { trace += "followers "; }
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    void Send(Simulation::Movement::Event) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id owner, Hash id, ops::Event event) override {
        check(owner == 0 && id == unit_id, "actor");
        events.push_back(event);
        trace += "event ";
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override { trace += "block "; }
    void BeliefAdded(Id owner, Id type, Id belief) override {
        if (type > 0) {
            const auto* row = game.GetReligionCreatedByPlayer(owner);
            check(row && row->type == type && row->beliefs.back() == GameCore::BeliefTypes{belief}, "append before signal");
        }
        added = belief;
        trace += "added ";
    }
    void CityPantheonChanged(GameCore::City::Religion&, Id, Id) override {}
    void ReportPantheon(Id, Id) override { trace += "pantheon "; }
    void PantheonFounded(Id, Id) override { trace += "founded "; }
    void ReportHolyCity(const GameCore::City::Religion& city) override {
        check(player().Values().holy_city == city.parent->location, "holy location written before report");
        trace += "holy ";
    }
    void ReportFounding(Id, Id) override { trace += "found "; }
    void ReligionFounded(Id, Id) override { trace += "signal "; }
    void ReportBelief(Id, Id belief) override {
        check(added == belief, "belief report");
        trace += "belief ";
    }
    void FoundedReligionAIEvent(Id) override { trace += "ai "; }
    void BeliefEarned(Id) override { trace += "earned "; }
    void ReportBeliefsEarned(Id) override { trace += "count "; }
    void ReportOperation(Id, Hash hash) override { operation = hash; trace += "op "; }
    void FounderActivated(GameCore::Unit::Instance& actor, Id individual) override {
        check(!actor.operations.IsDelayedDeath(), "activation before death");
        activated = individual;
        trace += "activate ";
    }
    void FounderChosen(Id) override {
        check(unit().operations.IsDelayedDeath() && player().Values().great_person_founder == activated &&
              player().GetNumBeliefsEarned() == 0, "founder signal sequence");
        trace += "chosen ";
    }
};

void founding() {
    Fixture f;
    auto& p = f.player();
    auto& first = f.city(0, site);
    auto& second = f.city(0, {4, 4});
    auto& no_site = f.city(0, {6, 4}, false);
    auto& foreign = f.city(1, {8, 4});
    auto& game = f.game;
    check(!p.GetHolyCity(game), "initial holy city");
    p.SetHolyCity(&second.faith, f);
    p.SetHolyCity(nullptr, f);
    check(p.GetHolyCity(game) == &second.faith && f.trace == "holy ", "location lookup");
    f.trace.clear();
    game.FoundReligion(GameCore::Player::Religion{-1}, 1, nullptr, 4, f);
    game.FoundReligion(p, 333, nullptr, 4, f);
    check(game.GetReligions().empty() && f.trace.empty(), "invalid founding");
    game.FoundReligion(p, religions[1], "Named", 5, f);
    const auto* row = game.GetReligion(1);
    check(row && row->founder == 0 && row->custom_name == "Named" && row->founded_turn == 5 &&
          row->holy_city == second.view.location && row->beliefs.empty(), "founding row");
    check(f.trace == "convert city player followers convert city player followers found signal ai " &&
          f.reports[0].first == &first.faith && f.reports[1].first == &second.faith,
          "only owned holy sites, then reports");
    check(first.faith.GetNumFollowers(1) == 3 && first.faith.entries[0].m_xPressure.raw == 600 * 256 &&
          second.faith.majority == 1 && no_site.faith.majority == 2 && foreign.faith.majority == 2,
          "live pressure and followers");
    check(p.GetReligionTypeCreated(game) == 1 && second.faith.GetPressureFromCity(game) >
          first.faith.GetPressureFromCity(game), "holy city spread uses the new record");
    f.trace.clear();
    game.FoundReligion(p, 2, "Duplicate", 6, f);
    check(f.trace.empty() && game.GetReligions().size() == 1, "founder cannot repeat");
    f.unchanged_rng();

    Fixture absent;
    auto& other = absent.player();
    other.Values().holy_city = site;
    absent.game.FoundReligion(other, 2, nullptr, 0, absent);
    absent.game.FoundReligion(absent.player(1), 2, nullptr, 1, absent);
    check(absent.game.GetReligions().size() == 2 &&
          absent.game.GetReligion(2)->holy_city == PlotCoord{-9999, -9999} &&
          absent.game.GetReligion(2)->custom_name.IsEmpty(), "unresolved holy city and repeated type");
}

void beliefs_and_counts() {
    Fixture f;
    auto& game = f.game;
    auto& p = f.player();
    auto& own = f.city(0, site);
    auto& other = f.city(1, {3, 4});
    f.city(1, {4, 4});
    game.alive_cities = game.ever_alive_cities.first(2);
    game.AddBelief(0, 1, f);
    check(f.trace.empty(), "no founded religion");
    GameCore::Game::ReligionData initial[]{{1, 0, site}, {2, 1, {3, 4}}};
    initial[0].SetCustomName("Changed");
    check(initial[0].custom_name == "Changed", "custom name");
    game.religions = initial;
    check(game.GetReligions().data() == initial && !game.EditReligionCreatedByPlayer(7),
          "borrowed scenario and failed lookup");
    auto* row = game.EditReligionCreatedByPlayer(0);
    check(row && row != initial && row->type == 1, "editable copy");
    game.AddBelief(0, 999, f);
    check(f.trace.empty(), "invalid belief");
    game.AddBelief(0, beliefs[1], f);
    check(row->GetNumBeliefs() == 1 && row->HasBelief(1, game.beliefs) &&
          row->HasBelief(beliefs[1], game.beliefs) && !row->HasBelief(2, game.beliefs) &&
          initial[0].beliefs.empty(), "belief normalization and ownership");
    check(f.trace == "added belief city city ai " && f.reports.size() == 2 &&
          f.reports[0].first == &own.faith && f.reports[1].first == &other.faith &&
          f.reports[1].second == 1, "updates every living city, including foreign minorities");
    f.trace.clear();
    game.AddBelief(0, 1, f);
    check(f.trace.empty() && row->GetNumBeliefs() == 1, "duplicate rejection");
    game.UpdateCitiesInReligion(9);
    check(f.trace == "city city " && f.reports.back().second == 9, "unfiltered reports");
    check(game.IsInSomeReligion(1) && !game.IsInSomeReligion(2) &&
          !game.IsInSomeReligion(Id(beliefs[1])) && game.HasBeliefOfClass(12, 1) &&
          !game.HasBeliefOfClass(12, 2) && !game.IsNewTypeForReligion(2, 1) &&
          game.IsNewTypeForReligion(3, 1) && !game.IsNewTypeForReligion(-1, 1), "class queries");
    game.AddBelief(0, 2, f);
    game.AddBelief(1, 1, f);
    check(row->beliefs == GameCore::Game::BeliefList{GameCore::BeliefTypes{1}, GameCore::BeliefTypes{2}} && game.HasBeliefOfClass(12, 2),
          "addition does not check class, earned count or other religions");
    f.trace.clear();
    p.ChangeNumBeliefsEarned(1, game, f);
    check(p.GetNumBeliefsEarned() == 2 && f.trace == "count pantheon? religion? belief? " &&
          !game.HasBeliefEachType(1, p), "clamp to spent count skips positive signals");
    f.trace.clear();
    p.ChangeNumBeliefsEarned(2, game, f);
    check(p.GetNumBeliefsEarned() == 4 && game.HasBeliefEachType(9, p) &&
          f.trace == "earned earned count pantheon? religion? belief? ", "earned count and signals");
    p.ChangeNumBeliefsEarned(-1, game, f);
    check(game.HasBeliefEachType(2, p), "earned plus one equality");
    p.Values().beliefs_earned = std::numeric_limits<Id>::max();
    check(!game.HasBeliefEachType(2, p), "signed wrap");
    p.ChangeNumBeliefsEarned(1, game, f);
    check(p.GetNumBeliefsEarned() == 2, "wrapped count clamped");
    p.SetGreatPersonFounder(57);
    check(p.Values().great_person_founder == 57, "individual assignment");
    f.unchanged_rng();
}

void player_requests() {
    Fixture f;
    auto commands = f.commands();
    GameCore::Player::Operations::Request request;
    po::Parameters params;
    check(Hash(request.type) == 0xffffffff && request.mode == 2 && request.parameters == params,
          "request default");
    request.mode = 1;
    check(commands.GetInsertMode(params, request) && request.mode == 1, "absent mode preserves");
    params[po::Key::insert_mode] = 0x97fea5c6;
    check(commands.GetInsertMode(params, request) && request.mode == 0, "mode zero");
    params[po::Key::insert_mode] = 0x39d9fbb1u;
    check(commands.GetInsertMode(params, request) && request.mode == 1, "mode one");
    params[po::Key::insert_mode] = 0x1609071au;
    check(commands.GetInsertMode(params, request) && request.mode == 2, "mode two");
    params[po::Key::insert_mode] = 21u;
    check(!commands.GetInsertMode(params, request) && request.mode == 2, "invalid mode");
    params[po::Key::belief] = 1u;
    check(!commands.MakeRequest(Operation::add_belief, params, request) &&
          request.type == Operation::add_belief && !request.parameters.contains(po::Key::belief), "type before validation");
    params.erase(po::Key::insert_mode);
    check(!commands.CanStart(Operation::found_religion, params, true) &&
          !commands.CanStart(Operation::add_belief, {}, true), "preview needs valid keys");
    params[po::Key::religion] = 0xa000u;
    params[po::Key::belief] = 0xc000u;
    check(!commands.MakeRequest(Operation::found_religion, params, request) &&
          !commands.MakeRequest(Operation::found_pantheon, params, request), "invalid type hashes");

    f.world.players[0].faith_q8 = 25 * 256;
    params[po::Key::belief] = beliefs[0];
    check(commands.MakeRequest(Operation::found_pantheon, params, request), "pantheon request");
    commands.Process(request);
    check(f.world.players[0].pantheon == 0 && !f.world.players[0].faith_q8 &&
          f.trace == "added balance pantheon founded op block " && f.operation == 0x9671c7d1,
          "pantheon branch");
    f.trace.clear();
    params[po::Key::religion] = religions[1];
    params[po::Key::religion_name] = "Test";
    check(commands.MakeRequest(Operation::found_religion, params, request) &&
          request.parameters == params, "store raw parameters");
    params[po::Key::religion_name] = "Edited";
    commands.turn_active = false;
    check(commands.CanStart(request, true) && !commands.CanStart(request, false) &&
          commands.CanStart(Operation::found_religion, params, true), "turn gate");
    commands.Process(request);
    commands.turn_active = true;
    commands.strategic_commands = false;
    for (auto op : {Operation::found_religion, Operation::add_belief, Operation::found_pantheon}) {
        check(!commands.CanStart(op, params, false), "strategic restriction");
    }
    commands.strategic_commands = true;
    commands.paused = true;
    commands.Process(request);
    check(f.trace.empty() && !f.game.GetReligion(1), "inactive and paused human rejected");
    commands.human = false;
    commands.Process(request);
    check(f.game.GetReligion(1) && f.game.GetReligion(1)->custom_name == "Test" &&
          f.game.GetReligion(1)->founded_turn == 31 && f.operation == 0xa4daffb5 &&
          f.trace == "found signal ai op block ", "paused AI, no holy city required");
    f.trace.clear();
    commands.Process(request);
    check(f.trace == "op block ", "operation succeeds even on duplicate founding");
    params[po::Key::belief] = beliefs[1];
    check(commands.MakeRequest(Operation::add_belief, params, request), "add belief request");
    f.trace.clear();
    commands.Process(request);
    check(f.trace == "added belief ai op block " && f.operation == 0xf8828e24 &&
          f.game.IsInSomeReligion(1), "belief command");
    f.trace.clear();
    commands.player = 64;
    commands.Process(request);
    commands.player = -1;
    commands.Process(request);
    check(f.trace.empty(), "player bounds");
    f.unchanged_rng();
}

void live_operations() {
    Fixture f;
    auto commands = f.commands();
    auto& state = f.grants.State(0);
    commands.culture.emplace(f.civics, state.culture);
    po::Unlock unlock{4, true, nullptr, [&](Id player) {
        check(!player && state.culture.completed_this_turn, "faith unlock");
        f.trace += "unlock ";
    }};
    commands.unlock = &unlock;
    f.world.players[0].faith_q8 = 10 * 256;
    GameCore::Player::Operations::Request q;
    check(commands.MakeRequest(Operation::unlock_policies, {}, q), "unlock request");
    commands.Process(q);
    check(f.world.players[0].faith_q8 == 6 * 256 && f.trace == "balance unlock op block ",
          "faith debit then grant");
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{f.setup, people, f.techs, f.civics, scores};
    eras.choices.resize(1);
    eras.choices[0].iNumAllowedCommemorations = 1;
    eras.choices[0].vComplimentOptions = {4};
    eras.commemorations.resize(1);
    commands.eras = &eras;
    check(commands.MakeRequest(Operation::commemorate, {{po::Key::commemoration, 0u}}, q), "commemorate");
    commands.Process(q);
    check(commands.MakeRequest(Operation::compliment_pride_moment, {{po::Key::moment, 4u}}, q), "compliment");
    commands.Process(q);
    check(eras.HasActiveCommemoration(0, 0) && eras.choices[0].vActiveCommemorations.size() == 1 &&
          eras.choices[0].vComplimentOptions.empty(), "era choices");

    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GreatPeople::GreatGrants grants{f.grants, eras, defs};
    people.grants = &grants;
    GreatPeople::Player owner{.id = 0, .alive = true, .can_earn_great_people = true};
    GameCore::Player::GreatPeoplePoints points(people, &owner);
    commands.people = &people;
    commands.points = &points;
    f.trace.clear();
    check(commands.MakeRequest(Operation::patronize_great_person,
                               {{po::Key::individual, 7u}, {po::Key::yield, 2u}}, q), "patronage");
    commands.Process(q);
    check(f.trace == "op block " && state.treasury.GetGoldBalance() == 0, "unavailable patronage");

    f.setup.allocation = {0};
    f.setup.lists.ever_alive = {0};
    GameCore::Map::Player::Visibility::Manager sight(f.setup);
    sight.Initialize(12, 9, true, false);
    f.trace.clear();
    Id changes = 0;
    auto observer = [&](Id player) {
        ++changes;
        for (Hash plot = 0; plot < f.map.GetPlotCount(); ++plot)
            check(sight.GetVisibility(player).GetVisibilityCount(plot) == changes * 2,
                  "all sight increments precede observer change");
        f.trace += "observer ";
    };
    GameCore::Player::Operations::StartObserverMode handler(f.map, sight, observer);
    po::Parameters input{{po::Key::insert_mode, 42u}};
    check(handler.type == Operation::start_observer_mode && handler.CanStart(false, nullptr) &&
          !handler.MakeRequest(0, input, nullptr) && handler.MakeRequest(0, input, &q) &&
          q.type == handler.type && q.parameters == input && q.mode == 2, "observer request");
    handler.Initialize(0, q);
    handler.Start();
    f.registry.Initialize({.observer = [&] {
        using GameCore::Player::Operations::StartObserverMode;
        po::Handler owner(StartObserverMode::Create());
        auto& operation = dynamic_cast<StartObserverMode&>(*owner);
        operation.map = &f.map;
        operation.sight = &sight;
        operation.set_observer = observer;
        return owner;
    }});
    commands.turn_active = false;
    check(commands.CanStart(handler.type, input, false), "registered observer check");
    commands.Process(q);
    check(f.trace == "observer observer op block ", "observer start and blocking order");
    f.unchanged_rng();
}

void holy_site() {
    Fixture f;
    auto& handler = f.handler;
    auto& city = f.city(0, {3, 2}, false);
    const auto* plot = f.map.GetPlot(site);
    auto& tile = f.cities.plots.at(plot->index);
    tile.owner = 0;
    check(!handler.GetEligibleHolyCity(0, nullptr) && !handler.GetEligibleHolyCity(nullptr, plot) &&
          !handler.GetEligibleHolyCity(0, plot), "null actor, plot or owning city");
    tile.purchased = city.key;
    check(!handler.GetEligibleHolyCity(0, plot), "no holy site");
    city.view.districts = sites;
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields yields{f.map, defs};
    GameCore::Player::Districts player{};
    PlotYield::DistrictState state{0, false, false};
    DistrictWork district{state, plot->index};
    GameCore::City::Districts districts{player, yields, {&district}};
    city.queue.effects.districts = &districts;
    check(!handler.GetEligibleHolyCity(0, plot), "incomplete district");
    state.complete = true;
    check(handler.GetEligibleHolyCity(&f.unit(), plot) == &city &&
          !handler.GetEligibleHolyCity(1, plot), "district tile rather than center");
    state.pillaged = true;
    check(!handler.GetEligibleHolyCity(0, plot), "pillaged district");
    city.view.buildings = sites;
    city.buildings.entries.resize(1);
    city.buildings.SetBuildingLocation(0, plot->index);
    check(handler.GetEligibleHolyCity(0, plot) == &city, "independent building fallback");
    city.buildings.entries[0].pillaged = true;
    check(!handler.GetEligibleHolyCity(0, plot), "pillaged building");
    city.buildings.entries[0].pillaged = false;
    city.buildings.SetBuildingLocation(0, plot->index + 1);
    check(!handler.GetEligibleHolyCity(0, plot), "building must occupy tile");
}

void registration() {
    Fixture f;
    const auto handler = GameCore::Unit::Operations::FoundReligion::Create(f.rules);
    const UnitOperations::Definitions rows({{0x12345}, {handler->GetHash()}});
    UnitOperations::Registry registry(rows);
    registry.Initialize();
    check(handler->GetType() == -1 && GameCore::Unit::Operations::FoundReligion::Register(registry, f.rules) &&
          dynamic_cast<GameCore::Unit::Operations::FoundReligion*>(registry.GetHandler(1)), "founder factory and registration");
    registry.Uninitialize();
    registry.Initialize();
    registry.RegisterAvailable({.founding = &f.rules});
    registry.Bind(f.context);
    check(GameCore::Unit::Operations::FoundReligion::GetOperationType(f.context) == 1, "founder installed by game registration");
}

void unit_operation() {
    Fixture f;
    auto& h = f.handler;
    auto manager = f.manager();
    auto request = h.MakeRequest(f.context);
    check(h.hash == 0xc72fe8fb && h.GetOperationHash() == h.hash &&
          h.GetOperationType(f.context) == 15 && request.runtime_id == 15 && !request.parameters,
          "registration and parameterless request");
    auto missing = f.context;
    missing.handlers.clear();
    check(h.GetOperationType(missing) == -1, "unregistered handler");
    check(h.CanStart(manager, request, {}, true) && !h.CanStart(manager, request, site, false) &&
          f.failures == std::vector{FoundingFailure::no_pantheon, FoundingFailure::no_holy_city},
          "preview skips player and city tests, execution collects both failures");
    auto& actor = f.unit();
    auto& moving = f.moving();
    actor.operations.delayed_death = true;
    check(!h.CanStart(manager, request, site, true), "delayed death");
    actor.operations.delayed_death = false;
    auto formation = moving.formation;
    moving.formation.reset();
    check(!h.CanStart(manager, request, site, true), "missing formation");
    moving.formation = formation;
    moving.remaining_q8 = 0;
    check(!h.CanStart(manager, request, site, true), "no moves");
    moving.remaining_q8 = 256;
    actor.type = 1;
    check(!h.CanStart(manager, request, site, true), "wrong definition");
    actor.type = -1;
    check(!h.CanStart(manager, request, site, true), "missing definition");
    actor.type = 0;
    f.context.friendly_count = 2;
    check(!h.CanStart(manager, request, site, true), "overstacked");
    f.context.friendly_count = 1;
    auto& city = f.city(0, site);
    f.world.players[0].pantheon = 0;
    GameCore::Game::ReligionData previous[]{{2, 0, site}};
    f.game.religions = previous;
    check(!h.CanStart(manager, request, site, false) &&
          f.failures.back() == FoundingFailure::already_founded, "existing religion");
    f.game.religions = {};
    check(manager.CanStart(request), "operation manager eligibility");
    actor.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(41), GameCore::GreatPersonClassTypes(6), 0);
    f.rules.observer_can_see_player = f.rules.visible_to_local_player = true;
    ops::StartData data;
    h.Start(manager, GameCore::Unit::Operations::Node{request}, data);
    check(data.action && !data.remove && actor.operations.IsDelayedDeath() &&
          !actor.operations.location.IsValid() && f.grants.occupants.GetUnits(site).empty(),
          "delayed destruction and removal");
    check(f.trace == "event event event holy event event activate death sight event chosen "
                     "earned earned count pantheon? religion? belief? ", "founder event order");
    check(f.events == std::vector<ops::Event>{
        {ops::EventType(0xb6b48d9c), 0, 2, 2}, {ops::EventType::started, h.hash, 0},
        {ops::EventType(0x0379681d), 0, 6, 41}, {ops::EventType(0x981a9186), 0xa4daffb5},
        {ops::EventType(0xc1300ee7), 0, 0}, {ops::EventType(0x45b4e4f8), 0, 0}}, "unit reports");
    auto& player = f.player();
    check(player.GetNumBeliefsEarned() == 2 && player.GetHolyCity(f.game) == &city.faith &&
          player.Values().great_person_founder == 41 && !player.HasCreatedReligion(f.game), "pending choice");
    auto commands = f.commands();
    GameCore::Player::Operations::Request choose;
    check(commands.MakeRequest(Operation::found_religion, {{po::Key::religion, 1u}}, choose), "choice");
    commands.Process(choose);
    check(player.HasCreatedReligion(f.game) && f.game.GetReligion(1)->holy_city == site &&
          city.faith.majority == 1, "unit then player command");
    f.unchanged_rng();

    Fixture other;
    auto second = other.manager();
    other.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(41),
                                       GameCore::GreatPersonClassTypes(-1), 0); // Missing class keeps this an ordinary unit.
    other.rules.initial_beliefs = 1;
    other.handler.Start(second, GameCore::Unit::Operations::Node{request}, data);
    check(other.events.size() == 3 && other.activated == -1 && other.player().Values().great_person_founder == -1 &&
          other.player().GetNumBeliefsEarned() == 1 && !other.player().GetHolyCity(other.game),
          "start does not rerun eligibility and permits a non-Great Person");
    other.unchanged_rng();

    Fixture queued;
    auto dispatcher = queued.manager();
    check(dispatcher.Execute(request) == ops::Result::rejected_retained &&
          dispatcher.operations.queue.size() == 1 && !dispatcher.operations.IsDelayedDeath(),
          "queue retains a rejected order after movement");
    queued.moving().remaining_q8 = 4 * 256;
    check(dispatcher.Execute(request) == ops::Result::rejected_removed &&
          dispatcher.operations.queue.empty() && !dispatcher.operations.IsDelayedDeath() &&
          queued.player().GetNumBeliefsEarned() == 0, "queue removes rejected founder");
    queued.world.players[0].pantheon = 0;
    queued.city(0, site);
    check(dispatcher.Execute(request) == ops::Result::started && dispatcher.operations.queue.size() == 1 &&
          dispatcher.operations.IsDelayedDeath() && queued.player().GetNumBeliefsEarned() == 2,
          "delayed death exits before popping the founder order");
    queued.unchanged_rng();
}
} // namespace

int main() {
    try {
        founding();
        beliefs_and_counts();
        player_requests();
        live_operations();
        holy_site();
        registration();
        unit_operation();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
