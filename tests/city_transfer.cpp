#include "c6/city_transfer.hpp"
#include "c6/city_command_requests.hpp"
#include "c6/eras.hpp"
#include "c6/message_stream.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6;
using namespace c6::city_transfer;
namespace init = c6::initialization;
constexpr Int free_id = 5;
constexpr PlotCoord center{12, 8};
constexpr Hash first = 65536;
using Notice = std::tuple<Int, Hash, Int>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor turns;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    city_transfer::World world{cities, &ages};
    city_transfer::Player source{world, 0};
    plot_yield::Definitions defs;
    plot_yield::Rules plots{map, defs};
    std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{free_id, plots, units};
    FreeCitiesManager free{&npc};
    std::vector<Notice> notices;
    std::vector<Step> steps;
    std::vector<Hash> reports;
    std::vector<Int> updates;

    Fixture() {
        game.lists.majors = {2, 0, 1, 3};
        game.lists.alive = game.lists.ever_alive = {2, 0, 1, free_id, 3};
        game.lists.free = {free_id};
        for (Int id : game.lists.alive) {
            config.slots[id].level = id == free_id ? init::free_cities : init::major;
            turns.players[id].major = id != free_id;
            turns.players[id].alive = true;
        }
        config.slots[6].level = init::barbarian;
        cities.plots.resize(map.GetPlotCount());
        cities.center_district = 0;
        cities.capital_buildings = {false, true};
        cities.workers = [](Record& city) {
            WorkerInputs inputs{city.key};
            inputs.food_surplus_q8 = [] { return 0; };
            return inputs;
        };
        world.free_cities = &free;
        world.effects.signal = [&](Step step, Record&, Int) { steps.push_back(step); };
        world.effects.report = [&](Hash type, const Record&, Int) { reports.push_back(type); };
        world.effects.notify = [&](Int id, Hash type, const Record& city) {
            notices.emplace_back(id, type, city.key.owner);
        };
        world.effects.revealed = [](Int id, PlotCoord) { return id == 2; };
        world.effects.update_blocking = [&](Int id) { updates.push_back(id); };
        world.RefreshViews();
    }

    Record& create(Int owner = 0, PlotCoord where = center, bool capital = false) {
        found_city::Parameters params{owner, capital, capital, init::none, 8, "Harbor"};
        auto* city = cities.Create(owner, params, where, false);
        check(city != nullptr, "fixture placement");
        world.RefreshViews();
        return *city;
    }

    Record& only(Int owner) {
        auto& list = cities.players.at(owner).cities;
        check(list.size() == 1, "single city expected");
        return list.begin()->second;
    }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, religion::FaithItem, Int) override {}
    void Notify(Int, religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(religion::CityReligion&, Int, Int) override {}
    void ReportReligion(const religion::CityReligion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const religion::CityReligion&, const religion::CityReligion&, Int, bool) const override {
        return 0;
    }
};

void occupation() {
    Fixture f;
    auto& world = f.world;
    auto& first_city = f.create();
    auto& second = f.create(0, {20, 8});
    auto& third = f.create(0, {28, 8});
    first_city.city.population = 8;
    second.city.population = third.city.population = 4;
    auto& diplomacy = world.diplomacy[0];
    SetOwnerBeforeOccupation(first_city, 2);
    SetLastTransferType(first_city, cultural);
    check(GetOwnerBeforeOccupation(first_city) == 2 && GetLastTransferType(first_city) == cultural &&
          GetTurnCityFounded(first_city) == 8, "city fields");
    world.SetOccupied(first_city, true);
    world.SetOccupied(first_city, true);
    check(f.reports == std::vector<Hash>{0xde2d2813} && world.IsOccupied(first_city, false),
          "report occupation transitions once");
    world.FindandMovetoNewCapital(0);
    check(second.identity.capital && second.buildings.HasBuilding(1) && !third.identity.capital,
          "first largest eligible city receives the palace");
    f.cities.SetAsCapital(second, false);
    diplomacy.no_penalties = true;
    check(diplomacy.IsNoOccupationPenalties() && !world.IsOccupied(first_city, false) &&
          world.IsOccupied(first_city, true), "raw occupation ignores exemption");
    world.FindandMovetoNewCapital(0);
    check(first_city.identity.capital, "capital query respects exemption");
    world.CheckIfOccupyingCities(0, 2);
    check(diplomacy.IsOccupyingOriginalCity(2) && !diplomacy.IsOccupyingOriginalCity(-1) &&
          !diplomacy.IsOccupyingOriginalCity(64), "raw occupation read and range");
    diplomacy.occupying[6] = diplomacy.occupying[free_id] = true;
    for (Int other : {-1, 6, free_id}) world.CheckIfOccupyingCities(0, other);
    check(diplomacy.occupying[6] && diplomacy.occupying[free_id], "skip NPC targets");
    world.SetOccupied(first_city, false);
    world.CheckIfOccupyingCities(0, 2);
    check(!diplomacy.IsOccupyingOriginalCity(2) && f.reports.size() == 2, "clear stale cache");
}

void loyalty() {
    Fixture f;
    auto& w = f.world;
    auto& city = f.create();
    auto& s = w.state(city);
    for (Int id : {-1, 0, free_id}) s.BeginMartialLaw(f.game, id);
    check(!s.IsMartialLaw(), "no martial law against self or non-major");
    s.BeginMartialLaw(f.game, 1);
    check(s.GetMartialLawTarget() == 1 && s.IsMartialLaw(), "martial law target");
    s.EndMartialLaw();
    check(s.GetMartialLawTarget() == -1, "martial law reset");
    w.rules = {82, 83, 84, 41, 42, 43};
    const std::vector<identity::Presence> old{{1, 1234, true}, {2, 42, false}};
    auto& local = city.identity;
    local.transfer_player = s.activation.transfer_player = 3;
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 42 * 256 && s.IsMartialLaw(), "original owner combat");
    local.original_owner = 1;
    SetOwnerBeforeOccupation(city, 0);
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 43 * 256, "pre-occupation owner combat");
    SetOwnerBeforeOccupation(city, 2);
    f.turns.players[1].alive = false;
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 41 * 256 && !s.IsMartialLaw(), "defeated previous owner");
    w.DoCityTransferred(city, old, 1, rejected, 799);
    check(local.loyalty_q8 == 799 && local.accumulated.empty(), "preserve fractional loyalty");
    w.DoCityTransferred(city, old, 1, liberation, 799);
    check(local.loyalty_q8 == 84 * 256, "liberation");
    w.DoCityTransferred(city, old, 1, init::none, 799);
    check(local.loyalty_q8 == 82 * 256, "other transfers use starting loyalty");
    std::vector<Int> expelled;
    w.effects.signal = [&](Step step, Record&, Int other) {
        if (step == Step::expel) expelled.push_back(other);
    };
    w.effects.placement = [&](WorkerCityID key, Int reason) {
        check(key == city.key && reason == 6 && expelled.empty(), "placement before expulsion");
    };
    w.DoCityTransferred(city, old, 1, cultural, 799);
    check(local.loyalty_q8 == 83 * 256 && local.accumulated[0].rejected &&
          local.accumulated[1].amount_q8 == 42 && local.transfer_player == -1 &&
          s.activation.transfer_player == -1 && expelled == std::vector<Int>{2, 1, 3},
          "cultural history, target clearing and major order");
    auto& free = f.create(free_id, {22, 12});
    w.DoCityTransferred(free, old, 0, rejected, 799);
    check(free.identity.loyalty_q8 == 82 * 256 && free.identity.HasBeenRejectedByPlayer(1),
          "rejecting to free cities restores accumulated influence");
}

void transfer() {
    Fixture f;
    auto& w = f.world;
    auto& old = f.create(0, center, true);
    auto& next = f.create(0, {21, 8});
    f.create(1, {31, 11}, true);
    const WorkerCityID key = old.key;
    old.city.population = 5;
    old.city.growth.food_q8 = 321;
    old.buildings.entries[0] = {static_cast<std::int16_t>(f.map.GetPlotIndex(center)), 3, true};
    old.identity.accumulated = {{1, 111, true}};
    old.identity.transfer_player = 1;
    w.state(old).garrison_damage = 23;
    w.state(old).outer_damage = 55;
    std::vector<Int> purchased{9999};
    check(w.GetPurchasedPlots(key, purchased) == 8 &&
          std::ranges::is_sorted(purchased, std::greater<>{}), "reverse plot order appends");
    const std::array<Int, 5> extra{-1, 59, 60, 59, 9999};
    w.SetPurchasedPlots({0, 42}, extra);
    check(f.steps.empty(), "missing city ignored");
    w.SetPurchasedPlots(key, extra);
    check(f.steps == std::vector{Step::plot_yields, Step::valid_domains,
                                 Step::plot_yields, Step::valid_domains}, "only changed valid plots");
    auto& a = f.cities.plots[59];
    auto& b = f.cities.plots[60];
    check(a.yield_effect && a.valid_domains && b.yield_effect && b.valid_domains &&
          f.cities.yield_effects.size() == 23, "live purchased plot effects and domain masks");
    a.improvement = 7;
    b.improvement = 8;
    a.improvement_owner = b.improvement_owner = 0;
    w.effects.can_build = [](Int type, Int owner) { return type == 7 && owner == 1; };
    w.diplomacy[0].occupying[1] = true;
    auto* created = w.Transfer(old, 1, cultural);
    check(created && created->key.owner == 1 && created->key.id == 131073 &&
          !w.FindCity(0, key.id) && !w.diplomacy[0].occupying[1], "remove before creating fresh ID");
    check(next.identity.capital && !created->identity.capital && created->original_capital &&
          created->identity.original_owner == 0 && GetOwnerBeforeOccupation(*created) == 1 &&
          created->name == "Harbor" && created->founded == 8, "city provenance and capital replacement");
    check(created->city.population == 5 && created->city.growth.food_q8 == 0 &&
          created->buildings.IsPillaged(0) && !created->buildings.HasBuilding(1) &&
          created->buildings.GetEraCreated(0) == 3 && w.state(*created).garrison_damage == 23 &&
          w.state(*created).outer_damage == 55, "restore selected center and building state");
    check(created->faith.parent == &created->view && created->view.owner.id == 1 &&
          created->faith.GetNumFollowers(-1) == 5, "religion rebound to recipient");
    check(a.working == created->key && a.purchased == created->key && a.owner == 1 &&
          a.improvement_owner == 1 && a.improvement == 7 && b.improvement == -1,
          "restore distant purchases and only permitted improvements");
    check(f.reports == std::vector<Hash>{0xcf61eb26, 0xe05ec908} && f.gameplay.calls == 0,
          "cultural report order and RNG");
    check(f.game.players[0].city_order == std::vector<Int>{131073} &&
          f.game.players[1].city_order == std::vector<Int>{65536, 131073} &&
          w.pressure.at(center) == &created->identity && f.religions.alive_cities.size() == 3 &&
          w.pressure.player(0).capital == &next.identity, "live manager views");
    bool refused = false;
    try { w.Transfer(*created, 0, init::none); }
    catch (const std::invalid_argument&) { refused = true; }
    check(refused && w.Find(created->key) == created, "unsupported path fails before removal");
    w.Destroy(nullptr);
    w.Destroy(created);
    check(!w.Find({1, 131073}) && !w.pressure.at(center) && !a.purchased &&
          f.religions.ever_alive_cities.size() == 2, "transfer teardown");
}

void pressure_and_failure() {
    Fixture f;
    auto& old = f.create();
    auto& recipient = f.create(1, {25, 10});
    recipient.faith.majority = 2;
    const auto adjacent = f.map.GetAdjacentPlotLocation(center, 1);
    f.grants.occupants.AddUnit({0, 77}, adjacent, 3, f.map);
    f.grants.occupants.AddUnit({2, 78}, adjacent, 4, f.map);
    f.grants.occupants.AddUnit({1, 79}, adjacent, 4, f.map);
    std::vector<Hash> visited;
    f.world.effects.dominant = [&](init::Occupant unit) {
        visited.push_back(unit.id);
        return unit.id == 78;
    };
    const Int expected = 2 * old.faith.PressureNeededForMajority(2);
    auto* next = f.world.Transfer(old, 1, cultural);
    const auto& rows = next->faith.entries;
    check(visited == std::vector<Hash>{77, 78} && rows.back().type == 2 &&
          rows.back().pressure == expected, "first adjacent dominant unit doubles required pressure");
    f.cities.plots.at(f.map.GetPlotIndex(center)).impassable = true;
    f.world.effects.dominant = {};
    const auto key = next->key;
    check(!f.world.Transfer(*next, 0, cultural) && !f.world.Find(key) &&
          !f.world.pressure.at(center) && f.game.players[0].city_order.empty(),
          "failed creation leaves old city destroyed");
}

void commands() {
    Fixture f;
    auto& city = f.create();
    Destroy handler{f.world};
    Destroy::Request request;
    auto& activation = f.world.state(city).activation;
    handler.handler.reset();
    check(!handler.MakeRequest(4, request) && !request.directive, "missing command");
    handler.handler = 7;
    check(handler.MakeRequest(4, request) && request.type == 7 && request.directive == 4,
          "decode destroy request");
    check(handler.CanStart(nullptr, request) && !handler.CanStart(&activation, request),
          "reject requires rebellion");
    auto& dip = f.world.diplomacy[0];
    diplomacy::PlayerDiplomacy relations;
    dip.relations = &relations;
    check(dip.DisposeOfRebelledCity(activation) == 0, "no previous player");
    activation.SetJustRebelledFrom(1);
    activation.SetJustConqueredFrom(3);
    check(dip.DisposeOfRebelledCity(activation) == 0, "not allied");
    relations.allied[1] = true;
    check(dip.DisposeOfRebelledCity(activation) == 4, "ordinary alliance");
    dip.permanent[1] = true;
    check(dip.DisposeOfRebelledCity(activation) == 0, "permanent alliance");
    f.game.lists.free = {-1, free_id};
    check(!handler.CanStart(&activation, request), "only first free ID considered");
    f.game.lists.free.clear();
    check(!handler.CanStart(&activation, request), "no free ID");
    f.game.lists.free = {free_id};
    check(handler.CanStart(&activation, request) && Destroy::UpdatesEndTurnBlockingState(),
          "rejection eligible and updates blockers");
    handler.MakeRequest(2, request);
    city.identity.accumulated = {{1, 2, true}};
    SetLastTransferType(city, cultural);
    handler.Start(city, {});
    check(activation.GetJustRebelledFrom() == 1, "missing parameters");
    handler.Start(city, request);
    check(activation.GetJustRebelledFrom() == -1 && activation.GetJustConqueredFrom() == -1 &&
          city.identity.accumulated.empty() && f.steps.back() == Step::kept, "keep decision");
    handler.MakeRequest(4, request);
    activation.SetJustRebelledFrom(1);
    handler.Start(city, request);
    auto& result = f.only(free_id);
    check(GetLastTransferType(result) == rejected && result.identity.HasBeenRejectedByPlayer(0),
          "second transfer marks rejecting player");
}

void captured_rules() {
    Fixture f;
    auto& w = f.world;
    auto& c = f.create();
    c.identity.original_owner = 1;
    SetOwnerBeforeOccupation(c, 2);
    SetLiberator(c, 3);
    check(GetOriginalOwner(c) == 1 && GetLiberator(c) == 3 && !IsOriginalCapital(c),
          "liberator independent of owner, former owner and founder");
    auto& d = w.diplomacy[0];
    d.SetOccupyingOriginalCity(-1, true);
    d.SetOccupyingOriginalCity(64, true);
    d.SetOccupyingOriginalCity(1, true);
    d.ChangeNumCitiesLiberated(1, INT32_MAX);
    d.ChangeNumCitiesLiberated(1, 1);
    d.ChangeNumCitiesRazed(2, -1);
    check(d.IsOccupyingOriginalCity(1) && d.GetNumCitiesLiberated(1) == INT32_MIN &&
          d.GetNumCitiesRazed(2) == -1 && !d.GetNumCitiesRazed(1), "independent signed counters");
    diplomacy::PlayerDiplomacy p;
    d.relations = &p;
    check(w.CanRaze(c) && !w.CanRaze(c, 1) && !w.CanRaze(c, 2), "original and previous cannot raze");
    p.allied[1] = true;
    check(!w.CanRaze(c, 3), "alliance checks the current owner even for a supplied player");
    p.allied[1] = false;
    p.allied[2] = true;
    check(!w.CanRaze(c), "allied with previous");
    p.allied[2] = false;
    c.original_capital = true;
    check(IsOriginalCapital(c) && !w.CanRaze(c), "major original capital protected");
    f.turns.players[1].major = false;
    check(w.CanRaze(c), "minor original capital");
    f.config.slots[1].level = religion::minor_level;
    f.turns.players[1].valid = true;
    check(!w.CanLiberateCityTo(0, 0, false) && !w.CanLiberateCityTo(0, free_id, false) &&
          w.CanLiberateCityTo(0, 1, false), "liberation requires another major or minor");
    p.at_war[1] = true;
    check(!w.CanLiberateCityTo(0, 1, false), "cannot liberate to an enemy");
    f.turns.players[1].alive = false;
    f.turns.players[1].human = true;
    check(w.CanLiberateCityTo(0, 1, false) && !w.CanLiberateCityTo(0, 1, true),
          "eliminated human excluded in play by cloud");
    f.turns.players[1].alive = true;
    w.rules.raze_any_city = true;
    check(w.CanRaze(c, 1), "unrestricted razing bypasses all other rules");
    auto& rules = w.city_rules[1];
    check(rules.CityPopulationAfterConquest(1, w.rules) == 1 &&
          rules.CityPopulationAfterConquest(7, w.rules) == 5, "float retention and minimum");
    rules.SetPopulationAfterConquest(40);
    rules.SetPopulationAfterConquest(0);
    check(rules.CityPopulationAfterConquest(3, w.rules) == 1 &&
          rules.CityPopulationAfterConquest(7, w.rules) == 2, "zero leaves override unchanged");
    c.city.population = 7;
    w.state(c).outer_damage = 32;
    w.state(c).garrison_damage = 190;
    w.rules.center_hit_points = 201;
    PlayerBuildingProduction buildings;
    buildings.urban_defenses = 50;
    rules.buildings = &buildings;
    auto* result = w.Transfer(c, 1, city_transfer::combat);
    check(result && w.state(*result).garrison_damage == 100 && w.state(*result).outer_damage == 32 &&
          result->city.population == 2 && w.state(*result).GetMartialLawTarget() == 0,
          "combat transfer applies damage and population rules before disposition");
}

void keep_branches() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& d = w.diplomacy[0];
    auto& activation = w.state(c).activation;
    Destroy h{w};
    Destroy::Request request{4};
    Destroy::SetParameters(2, request);
    check(request.type == 4 && request.directive == 2 && w.GetAliveFreeCityIDs().front() == free_id,
          "directive setter and free city roster");
    check(!d.CanEnforceBorders() && !w.ExpelForeignUnitsFromTerritory(0, 5), "unrestricted borders");
    d.enforce_borders = true;
    diplomacy::PlayerDiplomacy p, visitor;
    d.relations = &p;
    w.diplomacy[1].relations = &visitor;
    visitor.open_borders_from[0] = -1;
    w.diplomacy[free_id].permanent[0] = true;
    std::vector<Int> expelled;
    w.effects.expel_territory = [&](Int player, Int territory, Int reason, std::optional<PlotCoord> location) {
        check(territory == 0 && reason == 5 && location == init::invalid, "expulsion details");
        expelled.push_back(player);
        return player == 2;
    };
    check(d.CanEnforceBorders() && !w.ExpelForeignUnitsFromTerritory(0, 5) &&
          expelled == std::vector<Int>{2, 3}, "alive iteration order and last result");
    f.turns.players[3].alive = false;
    check(w.ExpelForeignUnitsFromTerritory(0, 5) && expelled.back() == 2, "skip no longer living players");
    SetOwnerBeforeOccupation(c, 1);
    SetLastTransferType(c, city_transfer::combat);
    f.turns.players[1].valid = true;
    h.Start(c, request);
    check(!w.IsOccupied(c, true) && d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::occupied,
          "peace clears occupation but sets diplomacy cache");
    w.SetOccupied(c, true);
    f.turns.players[1].alive = false;
    d.SetOccupyingOriginalCity(1, false);
    p.at_war[1] = true;
    h.Start(c, request);
    check(w.IsOccupied(c, true) && !d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::last_occupied,
          "defeated owner leaves occupation untouched");
    w.rules.occupied_forever = true;
    h.Start(c, request);
    check(!w.IsOccupied(c, true) && d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::occupied,
          "defeated player is no longer a valid war target");
    w.rules.occupied_forever = false;
    SetOwnerBeforeOccupation(c, free_id);
    h.Start(c, request);
    check(f.steps.back() == Step::last_occupied, "Free Cities owner");
    const auto size = expelled.size();
    c.identity.accumulated = {{1, 2, false}};
    SetLastTransferType(c, rejected);
    h.Start(c, request);
    check(expelled.size() == size && c.identity.accumulated.size() == 1, "rejection keep skips occupation");
    activation.SetJustConqueredFrom(1);
    activation.SetJustRebelledFrom(2);
    h.Start(c, {4, -7});
    check(f.steps.back() == Step::command && activation.GetJustConqueredFrom() == -1 &&
          activation.GetJustRebelledFrom() == -1, "unknown directive still runs prefix");
    f.game.lists.free.clear();
    request.directive = Int(0xaac25ec0u);
    check(h.CanStart(&activation, request) && !h.CanStart(&activation, {4, 4}),
          "hash Reject bypasses numeric-only guard");
    activation.SetJustRebelledFrom(2);
    h.Start(c, request);
    check(activation.GetJustRebelledFrom() == -1 && w.Find(c.key) == &c, "no living free city");
    f.game.lists.free = {free_id};
    h.Start(c, request);
    check(f.only(free_id).identity.HasBeenRejectedByPlayer(0), "hash Reject transfer");
}

void liberation_commands() {
    for (Hash directive : {0u, 0x648b5609u, 1u, 0x33ada40cu}) {
        Fixture f;
        auto& w = f.world;
        auto& c = f.create();
        c.identity.original_owner = 1;
        SetOwnerBeforeOccupation(c, 2);
        SetLastTransferType(c, city_transfer::combat);
        c.city.population = 7;
        w.state(c).activation.SetJustConqueredFrom(2);
        w.state(c).outer_damage = 55;
        const Int target = directive == 0 || directive == 0x648b5609 ? 1 : 2;
        f.turns.players[2].major = false;
        std::string order;
        w.effects.expel_territory = [&](Int player, Int territory, Int reason, std::optional<PlotCoord> where) {
            check(player == 0 && territory == 1 && reason == 2 && !where, "liberation territory expulsion");
            order += 'T';
            return true;
        };
        w.effects.expel_tile = [&](Int player, Int reason, PlotCoord where, bool flag) {
            check(player == 0 && reason == 2 && where == center && !flag, "return tile expulsion");
            order += 'P';
        };
        w.effects.signal = [&](Step step, Record& city, Int value) {
            if (step == Step::transferring) {
                check(value == target && w.state(city).activation.GetJustConqueredFrom() == -1,
                      "decision marker cleared before transfer");
                order += 'X';
            }
            if (step == Step::liberated) {
                check(value == 0 && GetLiberator(city) == 0 && !w.IsOccupied(city, true) &&
                      GetOwnerBeforeOccupation(city) == target && w.diplomacy[0].GetNumCitiesLiberated(target) == 1,
                      "liberation observer sees completed changes");
                order += 'L';
            }
        };
        w.effects.report = [&](Hash event, const Record&, Int) {
            if (event == 0x29115d4a) order += 'R';
        };
        Destroy{w}.Start(c, {4, Int(directive)});
        auto& result = f.only(target);
        check(order == (target == 1 ? "XTLR" : "XPLR") && GetOriginalOwner(result) == 1 &&
              result.city.population == 7 && !w.state(result).outer_damage &&
              GetLastTransferType(result) == liberation && result.identity.loyalty_q8 == 25600 &&
              !w.Find({0, first}), "numeric and hash liberation paths");
    }
}

void removal() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
    const auto key = c.key;
    check(tile.yield_effect && w.RemovePlotYields(tile) && !tile.yield_effect && !w.RemovePlotYields(tile),
          "yield effect removed once");
    f.cities.SetPurchasedByCity(center, 0, first);
    std::vector<Int> removed;
    f.cities.yield_destroyed = [&](const found_city::PlotYieldEffect& effect) { removed.push_back(effect.plot); };
    w.Clear({0, 66});
    check(removed.empty(), "clearing a different city has no effect");
    w.Clear(key);
    check(removed.size() == 7 && std::ranges::is_sorted(removed, std::greater<>{}) &&
          f.cities.yield_effects.empty() && !tile.purchased, "clear effects and owners in reverse plot order");
    f.cities.SetPurchasedByCity(center, 0, first);
    tile.improvement = 5;
    tile.improvement_owner = 1;
    std::vector<Hash> events;
    w.effects.removed = [&](Hash hash, WorkerCityID id, PlotCoord location) {
        check(id == key && location == center && !c.identity.location.IsValid() &&
              tile.purchased == key && tile.improvement == -1, "reports before territory release");
        events.push_back(hash);
    };
    w.Remove(c);
    check(events == std::vector<Hash>{0x1d355e83, 0x53f22816} && !tile.purchased && !tile.working &&
          !tile.city && !c.center_complete, "placement removal");
    w.DestroyCity(nullptr, false);
    w.DestroyCity(&c, true);
    check(!w.Find(key), "null-safe manager destruction");
}

void naval_displacement() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& grants = f.grants;
    auto& owner = grants.State(0);
    grants.types.resize(2);
    grants.types[0].domain = 0;
    auto add = [&](Hash id, Int type) -> init::StartingUnit& {
        auto& unit = owner.units.try_emplace(id, init::StartingUnit{0, type, id}).first->second;
        unit.operations.location = center;
        unit.layer = 0;
        owner.movement.units[id].domain = grants.types[type].domain;
        grants.occupants.AddUnit({0, id}, center, 0, f.map);
        ++grants.layer_zero_counts[f.map.GetPlotIndex(center)];
        return unit;
    };
    auto& first_ship = add(1, 0);
    auto& second_ship = add(2, 0);
    auto& land = add(3, 1);
    auto& dying = add(4, 0);
    dying.operations.delayed_death = true;
    const auto* sea = f.map.GetAdjacentPlot(center, 3);
    f.cities.plots.at(sea->index).water = true;
    grants.plot = [&](const auto&, const Map::Plot& p) {
        init::PlacementPlot plot;
        plot.water = sea == &p;
        return plot;
    };
    w.effects.friendly_count = [](const auto&, std::span<const init::Occupant> occupants) {
        return Hash(occupants.size());
    };
    auto location = init::invalid;
    w.CheckSeaDestination(first_ship, *f.map.GetPlot(center), location);
    check(!location.IsValid(), "land skipped");
    w.CheckSeaDestination(first_ship, *sea, location);
    check(location == sea->location, "empty water");
    SetOwnerBeforeOccupation(c, 1);
    Destroy{w}.Start(c, {4, 3});
    check(first_ship.operations.location == sea->location && second_ship.operations.IsDelayedDeath() &&
          land.operations.location == center && !land.operations.IsDelayedDeath() &&
          dying.operations.location == center && !w.Find({0, first}), "naval displacement after raze");
}

struct Blockers : NotificationEffects {
    std::vector<std::pair<Int, Int>> changes;
    void Added(Int, const Notification&) override {}
    void Activated(Int, const Notification&, bool) override {}
    void Dismissed(Int, const Notification&) override {}
    void LocalBlockingChanged(Int before, Int after) override { changes.emplace_back(before, after); }
};

// Project the two action/city-*.jsonl before rows and selected setup fields,
// then exercise the actual message delivery and notification paths.
void archived_dispositions() {
    namespace req = city_command_requests;
    constexpr Hash keep = 0x029a5a40, raze = 0x880500fc;
    constexpr Int consider = Int(0xf510ddc3u), research = Int(0xeef11bf9u);
    constexpr NotificationTarget target{0, 2, 131073};
    for (Hash choice : {keep, raze}) {
        Fixture f;
        f.create(0, {12, 8}, true);
        f.create(1, {28, 16}, true);
        auto& c = f.create(0, {29, 0});
        auto& w = f.world;
        c.identity.original_owner = 1;
        SetOwnerBeforeOccupation(c, 1);
        SetLastTransferType(c, city_transfer::combat);
        w.state(c).activation.SetJustConqueredFrom(1);
        f.turns.players[0].active = f.turns.players[0].human = f.turns.players[1].valid = true;
        f.turns.local_player = 0;
        diplomacy::PlayerDiplomacy relations;
        relations.at_war[1] = true;
        w.diplomacy[0].relations = &relations;
        f.gameplay.seed = 3853515706u;
        f.gameplay.calls = 609;
        f.gameplay.sync = 1;
        f.gameplay.resets = 0;
        check(c.key == WorkerCityID{target.owner, target.id} && target.GetBits() == 0x0002000100020000 &&
              !w.IsOccupied(c, true) && w.CanRaze(c), "archived noncapital target");

        NotificationManager notifications;
        Blockers effects;
        PlayerDecisions decisions{0, 0, true, true, true};
        decisions.more_to_research = true;
        std::vector<CityDecision> states;
        const auto refresh = [&] {
            states.clear();
            for (Int id : f.game.players[0].city_order) {
                auto* city = w.FindCity(0, Hash(id));
                states.push_back({Hash(id), false, false, city->GetJustConqueredFrom()});
            }
            decisions.cities = states;
        };
        refresh();
        Notification raze_notice, tech;
        raze_notice.InitializeDecision(DecisionType::ConsiderRazeCity, decisions);
        tech.InitializeDecision(DecisionType::ChooseTech, decisions);
        raze_notice.severity = 2;
        tech.severity = 1;
        check(raze_notice.type == 0xdac0133b && !raze_notice.can_user_dismiss &&
              raze_notice.check_expiry_on_add && raze_notice.blocking == consider &&
              !raze_notice.IsExpired(decisions) && raze_notice.IsValidForPhase(decisions),
              "consider raze depends on any newly conquered city");
        decisions.tactical_commands = false;
        check(!raze_notice.IsValidForPhase(decisions), "tactical phase for the blocker");
        decisions.tactical_commands = true;
        notifications.players[0].records = {tech, raze_notice};
        auto& blocker = f.turns.players[0].blocking_state;
        blocker = notifications.GetEndTurnBlocking(decisions);
        check(blocker == consider, "pending capture precedes research");
        std::string order;
        w.effects.update_blocking = [&](Int owner) {
            check(owner == 0, "retained blocker owner");
            refresh();
            notifications.UpdateEndTurnBlockingState(blocker, false, decisions, {.local_player = 0}, effects);
            order += 'B';
        };
        req::World live{w};
        live.context = [&](Record& actor) {
            CityCommandContext context{w, actor};
            context.report_command = [&](WorkerCityID city, WorkerCityID, Hash command, Int value) {
                const auto& activation = *w.FindCity(0, target.id);
                check(city.id == target.id && command == CityCommand::destroy && !value &&
                      activation.GetJustConqueredFrom() == -1 && activation.GetJustRebelledFrom() == -1,
                      "both markers cleared before BaseHandler");
                order += 'C';
            };
            return context;
        };
        w.effects.signal = [&](Step step, Record& city, Int value) {
            if (step == Step::occupied || step == Step::razed) {
                check(value == 1 && w.Find(city.key) == &city &&
                      (step == Step::occupied ? w.IsOccupied(city, true) :
                         w.diplomacy[0].GetNumCitiesRazed(value) == 1), "signal observes live city and writes");
                order += step == Step::occupied ? 'K' : 'R';
            }
            if (step == Step::destroying) order += 'D';
            if (step == Step::displace_spies) order += 'S';
            if (step == Step::remove_parks) order += 'P';
        };
        req::Message message;
        req::Cache cache{live, {f.grants}, [](Int id) { return id == 0; },
            [&](const req::Message& broadcast) { message = broadcast; }};
        req::Arguments arguments{{req::key::directive, choice}};
        check(cache.CanStartCommand(target, CityCommand::destroy, arguments), "native CanStart true");
        cache.RequestCommand(target, CityCommand::destroy, arguments);
        std::stringstream wire;
        message_stream::Write(wire, req::Message::type);
        message.PutInBufferBody(wire);
        Hash digest = 2166136261u;
        for (unsigned char byte : wire.str()) digest = (digest ^ byte) * 16777619u;
        check(wire.str().size() == 32 && digest == (choice == keep ? 0xb53dff51 : 0x16e7568a),
              "archived disposition command fingerprint");
        Hash type;
        message_stream::Read(wire, type);
        req::Message received;
        received.SetFromBufferBody(wire, live.handlers);
        w.paused = true;
        received.Execute(live);
        check(order.empty() && w.state(c).activation.GetJustConqueredFrom() == 1 && blocker == consider,
              "paused delivery leaves the choice pending");
        w.paused = false;
        received.Execute(live);
        auto* after = w.Find({0, target.id});
        if (choice == keep) {
            check(order == "CKBB" && after == &c && w.IsOccupied(*after, true) &&
                  w.state(*after).activation.GetJustConqueredFrom() == -1 &&
                  w.state(*after).activation.GetJustRebelledFrom() == -1, "archived Keep after row");
        } else {
            check(order == "CRDSPBB" && !after && !w.pressure.at({29, 0}), "archived Raze absence");
            received.Execute(live);
            check(order == "CRDSPBB", "stale message has no effects");
        }
        check(raze_notice.IsExpired(decisions) && blocker == research &&
              effects.changes == std::vector<std::pair<Int, Int>>{{consider, research}},
              "one Consider Raze to Research transition during two updates");
        check(f.gameplay.seed == 3853515706u && f.gameplay.calls == 609 && !f.gameplay.resets &&
              f.gameplay.sync == 1 && !f.gameplay.locks, "recorded gameplay RNG endpoints");
    }
}

void rebellion() {
    Fixture f;
    auto& city = f.create();
    f.source.TransferCityByCulturalIdentity(42, 1);
    f.source.TransferCityByCulturalIdentity(first, -1);
    city.identity.owner = -1;
    f.source.TransferCityByCulturalIdentity(first, 1);
    check(f.steps.empty() && f.notices.empty(), "absent city, target and owner");
    city.identity.owner = 0;
    city.identity.transfer_player = free_id;
    city.identity.accumulated = {{1, 129, false}};
    city.identity.occupied = true;
    SetOwnerBeforeOccupation(city, 3);
    f.world.diplomacy[0].occupying[3] = true;
    f.world.effects.free_city = [&](const Record& old) {
        check(&old == &city && f.game.players[0].city_order.size() == 1, "pre-transfer NPC snapshot");
        return FreeCityTransfer{old.key.owner, old.identity.location, 11};
    };
    f.source.TransferCityByCulturalIdentity(first, free_id);
    auto& free = f.only(free_id);
    check(f.steps.front() == Step::losing && f.steps[1] == Step::transferring &&
          f.steps.back() == Step::rebelled && !f.world.diplomacy[0].occupying[3],
          "signals and former occupation recheck");
    check(f.free.cities.size() == 1 && f.free.cities[0].alive &&
          f.free.cities[0].urban_defenses == 11 && !free.identity.capital &&
          free.identity.accumulated[0].amount_q8 == 129, "NPC creation and pending influence");
    check(f.world.FindCity(free_id, first)->GetJustRebelledFrom() == 0 && f.updates.empty(),
          "inactive AI cannot resolve decision");
    check(f.notices == std::vector<Notice>{{0, 0xf44f1408, 0}, {2, 0x01084acd, free_id}},
          "loss and revealed third party notices");
    f.turns.players[1].human = true;
    f.notices.clear();
    city_transfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
    check(!f.free.cities[0].alive && f.world.FindCity(1, first)->GetJustRebelledFrom() == free_id &&
          f.notices == std::vector<Notice>{{free_id, 0xf44f1408, free_id},
              {1, 0x291bf084, 1}, {2, 0x01084acd, 1}}, "human choice and free city retirement");
    check(f.gameplay.calls == 0 && f.map_random.calls == 0, "no implicit RNG");
}

void ai_decisions() {
    for (bool allied : {false, true}) {
        Fixture f;
        auto& city = f.create(free_id);
        city.identity.accumulated = {{1, 418, false}};
        diplomacy::PlayerDiplomacy relations;
        relations.allied[free_id] = allied;
        f.world.diplomacy[1].relations = &relations;
        f.turns.players[1].active = true;
        city_transfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
        const Int owner = allied ? free_id : 1;
        auto& result = f.only(owner);
        check(f.updates == std::vector<Int>{1} && f.world.state(result).activation.just_rebelled_from == -1,
              "active AI resolves decision and updates blocker");
        check(allied ? result.identity.HasBeenRejectedByPlayer(1) : result.identity.accumulated.empty(),
              "AI command dispatch");
        check(f.notices.back() == Notice{2, 0x01084acd, owner}, "re-fetch by location after command");
    }
}

void activation() {
    Fixture f;
    const auto first_id = f.create().key.id;
    const auto second_id = f.create(0, {21,7}).key.id;
    f.turns.players[1].human = true;
    Roster roster{f.source};
    auto& manager = roster.manager;
    auto& owner = roster.grants;
    auto standalone = PlayerTurnManager::Initialize(owner.movement, roster);
    standalone.Reset();
    standalone.Uninitialize();
    check(&standalone.player == &owner.movement && &standalone.effects == &roster &&
          &manager.Gameplay() == &f.gameplay, "turn manager retains initialization bindings");
    std::array<GrowthBuilding,2> defs{};
    BorderExpansion border{f.map,f.gameplay};
    std::map<Hash, BuildingCompletion> completions;
    for (auto key : roster.CityOrder()) {
        auto* city = f.world.Find({0,key});
        completions.try_emplace(key, city->buildings, 0);
        city->turn.SetProjectProduction(true);
    }
    std::vector<Hash> visits;
    roster.city_inputs = [&](Record& city, ActivationCity&) {
        CityTurnInputs inputs{completions.at(city.key.id), border, {}, [] {}};
        inputs.growth.buildings = defs;
        inputs.activate_identity = [&, key=city.key.id] {
            auto* previous = roster.FindCity(first_id);
            check(previous && f.steps.empty(), "all city activations precede transfer");
            if (key == first_id) previous->transfer_player = free_id;
            else {
                check(previous->transfer_player == free_id, "first city's pending target");
                previous->transfer_player = 1;
            }
            visits.push_back(key);
        };
        return inputs;
    };
    bool maintained = false;
    roster.run = [&](ActivationStep step) {
        if (step == ActivationStep::resource_maintenance) {
            check(visits == std::vector{first_id,second_id} && !roster.FindCity(first_id) &&
                  roster.FindCity(second_id) && f.only(1).identity.owner == 1,
                  "deferred transfer before maintenance");
            maintained = true;
        }
    };
    auto& unit = owner.units.emplace(first, init::StartingUnit{0, 0, first}).first->second;
    unit.processed_turn = true;
    auto& movement = owner.movement.units[first];
    movement.base_moves = 2;
    movement.attacks_remaining = 0;
    movement.formation = first;
    auto& group = owner.movement.formations[first];
    group.members = {first};
    group.has_moved = true;
    manager.DoTurnActivate(true);
    check(maintained && f.free.cities.empty() && f.only(0).key.id == second_id &&
          !f.only(0).turn.GetProjectProduction() && f.world.FindCity(1,first)->GetJustRebelledFrom() == 0 &&
          roster.CityOrder().size() == 1 && f.ages.players[1].cities.size() == 1,
          "new recipient, roster and age views after the later city changes the target");
    check(!unit.processed_turn && movement.attacks_remaining == 1 && movement.remaining_q8 == 512 &&
          !group.has_moved && group.remaining_q8 == 512, "same activation restores the founding roster");
}

void dark_age() {
    Fixture f;
    f.create(0, center, true);
    f.create(0, {21, 7});
    f.create(0, {32, 10});
    f.game.players[0].difficulty = 0;
    f.ages.difficulties = {{0, 100}};
    f.ages.players[0].city_transfers = &f.source;
    f.ages.HandleDarkAgeCityLoss(0);
    check(f.only(0).identity.capital && f.ages.players[0].cities.size() == 1 &&
          f.ages.players[free_id].cities.size() == 2 && f.free.cities.size() == 2 &&
          f.world.pressure.cities.size() == 3 && f.gameplay.calls == 0, "era-driven transfers");
}

} // namespace

int main() {
    try {
        occupation();
        loyalty();
        transfer();
        pressure_and_failure();
        commands();
        captured_rules();
        keep_branches();
        liberation_commands();
        removal();
        naval_displacement();
        archived_dispositions();
        rebellion();
        ai_decisions();
        activation();
        dark_age();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
