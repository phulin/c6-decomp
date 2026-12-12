#include "c6/found_city.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {

using namespace c6;
using namespace c6::found_city;
namespace init = c6::initialization;
namespace ops = c6::skip_turn;
constexpr PlotCoord center{18, 11}, second{16, 7};
constexpr Hash first = 65536, next = 131073;
constexpr Id command = 9; // Supplied registry index.
constexpr Hash ancient = 0x10000;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects,
                 movement::Reporter, ops::Effects {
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
    World w{grants, religions};
    std::map<Hash, Id> results{};
    FoundCity handler{w, &results};
    ops::Context context{0, first, 0, -1, 0, 17, 8, true, true, true, false,
                         false, true, true, 1, 1};
    ops::PathCache cache;
    std::vector<Step> steps;
    std::vector<ops::Event> events;
    std::vector<Id> annexed;
    std::map<Hash, std::vector<WorkerPlot>> plots;
    std::array<WorkerYield, 1> yields{{{0}}};
    bool chose = false;
    Id queries = 0;

    Fixture() {
        game.grants = &grants;
        config.slots[0] = init::Slot{3, 1, 2, init::major};
        config.start_era = ancient;
        config.eras = {{ancient, 0}};
        game.players[0].location = center;
        game.players[0].era = 0;
        game.lists.ever_alive = game.lists.majors = {0, 1};
        grants.eras.resize(1);
        grants.eras[0].major_units = {{0}, {21, 1, true}};
        grants.types.resize(22);
        grants.types[0].hash = 0xd0649d28;
        grants.types[0].formation_class = 1;
        grants.types[0].base_moves = 2;
        grants.types[21].hash = 0x10015;
        grants.types[21].formation_class = 2;
        grants.types[21].combat = 20;
        grants.types[21].base_moves = 2;
        grants.plot = [](const StartingUnit&, const Map::Plot&) {
            init::PlacementPlot p;
            p.revealed = true;
            return p;
        };
        grants.InitializeStartingState(0);
        context.handlers[command] = &handler;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord p) { return p == center; };
        w.plots.resize(map.GetPlotCount());
        w.founders.insert(0);
        w.starting_tiles[init::major] = 6;
        w.eras[0] = {};
        w.center_district = 0;
        w.capital_buildings = {false, true};
        tile(center).continent = 5;
        w.buyable = [&](const Record&) { ++queries; return std::vector<Id>{}; };
        w.workers = [&](Record& city) {
            auto& list = plots[city.key.id];
            list.clear();
            map.IterateNeighbors(city.identity.location.x, city.identity.location.y, 1,
                [&](const Map::Plot* p) {
                    list.push_back(WorkerPlot{p->location});
                    list.back().working_city_matches = tile(p->location).working == city.key;
                });
            WorkerInputs inputs{city.key, list, yields};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.get_yield = [](Id index, Id, Id) { return index == 3 ? 4 : 1; };
            return inputs;
        };
        w.dispatch = [&](Step step, Record* city, StartingUnit* unit, Id index) {
            steps.push_back(step);
            if (step == Step::annexed) annexed.push_back(index);
            if (step == Step::initialized) city->queue.effects.choose_production = [&] { chose = true; };
            if (step == Step::delayed_death) check(unit->operations.delayed_death, "death signal");
            if (step == Step::remove_sight) {
                check(unit->operations.location.IsValid(), "sight before invalidation");
                check(grants.occupants.GetUnits(unit->operations.location, 0).empty(),
                      "sight after removal");
            }
        };
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        gameplay.SetSynchronous(true);
    }

    Plot& tile(PlotCoord p) { return w.plots.at(map.GetPlot(p)->index); }
    init::GrantPlayer& roster() { return grants.players.at(0); }
    StartingUnit& unit() { return roster().units.at(context.unit_id); }
    ops::Manager manager() {
        return {roster().movement.units.at(context.unit_id), unit().operations, &cache, context, *this};
    }
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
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
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void test_rules() {
    Fixture f;
    auto& w = f.w;
    f.config.start_era = 7;
    check(w.GetStartingCapitalPopulation() == 1 && w.GetStartingOtherPopulation() == 1 &&
          w.GetStartingCapitalHousing() == 1 && w.GetStartingOtherHousing() == 1 &&
          !w.GetStartingCapitalAmenities() && !w.GetStartingOtherAmenities() && !w.GetNumTiles(),
          "missing era defaults");
    f.config.start_era = ancient;
    w.eras[0] = {2, 3, 4, 5, 6, 7, 8};
    check(w.GetStartingCapitalPopulation() == 2 && w.GetStartingOtherPopulation() == 3 &&
          w.GetStartingCapitalHousing() == 4 && w.GetStartingOtherHousing() == 5 &&
          w.GetStartingCapitalAmenities() == 6 && w.GetStartingOtherAmenities() == 7 &&
          w.GetNumTiles() == 8, "configured era");
    Record scratch{{0, 4}, f.roster().religion};
    f.game.SetCurrentGameTurn(14);
    w.Initialize(scratch, {});
    check(scratch.founded == 14 && !scratch.identity.location.IsValid() &&
          scratch.faith.parent == &scratch.view && scratch.city.population == 0, "initialize");
    scratch.ChangeHousingFromStartingEraModifier(7);
    scratch.ChangeHousingFromStartingEraModifier(-2);
    scratch.ChangeAmenitiesFromStartingEra(-1);
    check(scratch.growth.housing.starting_era == 5 && scratch.growth.amenities.starting_era == -1,
          "era modifiers");
    check(!w.CanSetOriginalCapital(-1) && w.CanSetOriginalCapital(0), "capital permitted");
    auto* captured = w.Create(1, {0, false, true, 13, 2});
    check(captured->key == WorkerCityID{1, first} && captured->identity.original_owner == 0 &&
          captured->founded == 2 && captured->transfer == 13, "unplaced creation");
    check(w.GetOriginalCapitalCity(0) == captured && !w.CanSetOriginalCapital(0) &&
          !w.GetOriginalCapitalCity(1), "captured original capital");
    w.players[0].modified_tiles = 3;
    check(w.GetNumStartingPlots(nullptr) == 0 && w.GetNumStartingPlots(&scratch) == 17 &&
          w.GetNumStartingPlots(captured) == 0, "starting tiles by level");
}

void test_location() {
    Fixture f;
    auto& w = f.w;
    f.game.map = nullptr;
    check(!w.IsValidFoundLocation(0, center), "missing map");
    f.game.map = &f.map;
    check(!w.IsValidFoundLocation(0, 4, -1) && w.IsValidFoundLocation(-1, center), "bounds");
    auto& tile = f.tile(center);
    tile.owner = 0;
    check(!w.IsValidFoundLocation(-1, center) && !w.IsValidFoundLocation(1, center) &&
          w.IsValidFoundLocation(0, center), "owner");
    tile.district = 0;
    check(!w.IsValidFoundLocation(0, center), "district");
    tile.district = -1;
    tile.impassable = true;
    check(!w.IsValidFoundLocation(0, center), "impassable");
    tile.impassable = false;
    tile.water = true;
    check(!w.IsValidFoundLocation(0, center), "water");
    tile.water = false;
    tile.feature = 1;
    w.features[1] = {false, true};
    check(!w.IsValidFoundLocation(0, center), "feature");
    w.features[1].settlement = true;
    auto& other = f.tile({15, 11});
    other.city = true;
    const auto& p = *f.map.GetPlot(center);
    check(!w.FindCityWithinMinimumDistanceToCity(p) && !w.IsValidFoundLocation(0, center),
          "second scan catches missing ID");
    other.purchased = WorkerCityID{1, next};
    check(w.FindCityWithinMinimumDistanceToCity(p) == other.purchased, "first nearby ID");
    other.landmass = 8;
    check(w.IsValidFoundLocation(0, center), "distinct landmass outer ring");
    f.tile({16, 11}) = other;
    check(!w.IsValidFoundLocation(0, center), "distinct landmass inner ring");
    auto* city = w.Create(0, {});
    check(!w.IsValidLocation(*city, 18, 11) && w.IsValidLocation(*city, 0, 11), "new placement");
    f.tile({42, 11}).city = true;
    check(!w.IsValidFoundLocation(0, 0, 11), "wrapped adjacency");
    city->identity.location = center;
    check(!w.IsValidLocation(*city, 30, 11), "already placed");
    std::vector<PlotCoord> visited;
    w.EnumerateCityMinimumDistancePlots(city, [&](auto* q) { visited.push_back(q->location); });
    check(visited.size() == 36 && visited.front() == PlotCoord{16, 12} &&
          std::ranges::find(visited, PlotCoord{16, 11}) != visited.end(), "minimum range order");
}

void test_preview() {
    Fixture f;
    auto manager = f.manager();
    auto& p = f.w.players[0];
    auto& h = f.handler;
    check(h.hash == 0x5733ac6c && FoundCity::GetOperationHash() == h.hash, "handler");
    p.settling_disabled = true;
    check(p.IsSettlingDisabled() && !h.CanStart(manager, {}, center, true), "disabled");
    p.settling_disabled = false;
    f.unit().type = -1;
    check(!h.CanStart(manager, {}, center, false), "missing type");
    f.unit().type = 21;
    check(!h.CanStart(manager, {}, center, true), "warrior");
    f.unit().type = 0;
    manager.unit.remaining_q8 = 0;
    check(!h.CanStart(manager, {}, center, true), "out of moves");
    manager.unit.remaining_q8 = 1;
    check(!h.CanStart(manager, {}, {}, false), "missing plot");
    f.tile(center).feature = 3;
    f.w.features[3] = {false, true};
    check(!h.CanStart(manager, {}, center, false) && f.results.empty(), "rejected feature");
    check(h.CanStart(manager, {}, center, true) && f.results.at(0x947248c1) == 3, "preview");
    f.results.clear();
    f.w.features[3] = {true, false};
    check(h.CanStart(manager, {}, center, false) && f.results.empty(), "retained feature");
    f.tile(center).water = true;
    manager.unit.remaining_q8 = 512;
    check(manager.Execute(ops::Request{{command}}) == ops::Result::rejected_removed &&
          !manager.operations.delayed_death && manager.operations.location == center &&
          f.tile(center).feature == 3 && f.steps.empty() && p.cities.empty() &&
          f.gameplay.calls == 601, "rejected command leaves game intact");
}

void test_opening() {
    Fixture f;
    auto manager = f.manager();
    check(manager.operations.location == center && manager.unit.remaining_q8 == 512 &&
          f.roster().units.at(next).operations.location == PlotCoord{17, 11}, "opening roster");
    check(manager.Execute(ops::Request{{command}}) == ops::Result::started, "start operation");
    // Archived Linux small Found City, phases 1 and 4.
    check(manager.operations.IsDelayedDeath() && manager.operations.location == init::invalid &&
          manager.operations.timer == 1 && manager.unit.activity == ops::operation &&
          manager.unit.remaining_q8 == 512 && manager.unit.formation == first &&
          f.roster().formation_locations.at(first) == center && f.roster().units.size() == 2,
          "delayed death retains formation, moves and roster");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && f.gameplay.resets == 0 &&
          !f.gameplay.locks && f.gameplay.sync == 1, "archived gameplay RNG");
    auto& player = f.w.players.at(0);
    auto& c = player.cities.at(first);
    check(c.key == WorkerCityID{0, first} && c.identity.location == center &&
          c.city.population == 1 && c.original_capital && c.identity.capital &&
          c.transfer == 0x61723064, "capital record");
    check(std::ranges::find(f.events, ops::Event{ops::EventType::started, 0x5733ac6c, 0}) !=
          f.events.end(), "started event");
    check(f.game.players[0].capital == center && f.game.players[0].city_order == std::vector<Id>{first}
          && player.home_continent == 5 && player.continents == std::vector<Id>{5}, "player state");
    check(f.tile(center).purchased == c.key && f.tile(center).working == c.key &&
          f.tile(center).district == 0 && c.center_complete && c.turn.culture.plots_acquired == 6 &&
          !f.queries && f.annexed.size() == 6, "first ring");
    check(c.citizens.assigned == 1 && !c.citizens.unassigned &&
          c.citizens.GetPlotIndexWorkers(0) == 1 && c.citizens.GetPlotIndexWorkers(3) == 1 &&
          c.buildings.GetBuildingLocation(1) == 502 && c.buildings.GetEraCreated(1) == 0 &&
          !c.queue.Front() && f.chose, "workers and palace");
    check(c.faith.entries.size() == 1 && c.faith.entries[0].pressure == 50 * 256 &&
          c.faith.entries[0].followers == 1, "population pressure");
    check(f.grants.occupants.GetUnits(center, 0).empty() && !f.grants.layer_zero_counts.at(502),
          "surface count");
    using enum Step;
    std::vector<Step> expected{initialized, appeal, district_complete, valid_domains, population};
    for (Id i : f.annexed) {
        if (i == 501) expected.push_back(expel); // Warrior.
        expected.insert(expected.end(), {activate_improvement, annexed});
    }
    expected.insert(expected.end(), {activate_improvement, district_costs, starting_buildings,
        expel, created, new_continent, capital_changed, identity_created, delayed_death, remove_sight});
    check(f.steps == expected, "founding order");

    // Continue on the same record with synthetic yields.
    BuildingCompletion completion{c.buildings, 0};
    BorderExpansion border{f.map, f.gameplay};
    CityTurnInputs inputs{completion, border, [] {}, [] {}};
    std::array<GrowthBuilding, 2> buildings{};
    buildings[1].entertainment = 1;
    std::array<Id, 7> food{2, 0, 0, 2};
    inputs.growth = c.growth;
    inputs.growth.buildings = buildings;
    inputs.growth.food.plot_food = food;
    inputs.growth.housing.fresh_water = true;
    CityTurnManager{&c.turn}.DoTurnActivate(inputs);
    check(c.city.growth.food_q8 == 512, "turn activation uses the founded city");
}

void test_second() {
    Fixture f;
    auto& w = f.w;
    check(f.manager().Execute(ops::Request{{command}}) == ops::Result::started, "first city");
    auto* capital = &w.players.at(0).cities.at(first);
    religion::ReligionData religion{2, 0, center};
    f.religions.religions = {&religion, 1};
    capital->faith.SetMajorityReligion(2);
    std::array cities{&capital->faith};
    f.religions.ever_alive_cities = cities;
    w.auto_spread.insert(2);
    f.context.unit_id = f.grants.InitUnit(0, 0, second)->id;
    check(f.context.unit_id == 196610, "second settler");
    f.tile(second).feature = 4;
    f.tile(second).continent = 8;
    w.features[4] = {true, true};
    f.steps.clear();
    ops::StartData data;
    {
        auto manager = f.manager();
        f.handler.Start(manager, {}, data);
    }
    auto& player = w.players.at(0);
    auto& city = player.cities.at(next);
    // Second-city capture supplies the two locations and the first city's existence.
    check(city.key == WorkerCityID{0, next} && city.identity.location == second &&
          city.city.population == 1 && !city.identity.capital && !city.original_capital &&
          city.transfer == 0x61723064, "second city record");
    check(data.action && !data.remove && f.steps.front() == Step::feature_removed &&
          f.tile(second).feature == -1 && !city.buildings.HasBuilding(1) &&
          player.home_continent == 5 && player.continents == std::vector<Id>{5, 8},
          "second city start and continent");
    check(city.faith.entries.size() == 2 && city.faith.entries[1].pressure == 202 * 256 &&
          city.faith.majority == 2, "pre-creation majority spreads double pressure");
    // The second fixture stops after roster cleanup. Timing is supplied here.
    const auto before = f.gameplay;
    unit_lifetime::Manager lifetime{w};
    check(lifetime.DoDelayedDeath(f.roster().units.at(first)) &&
          !lifetime.DoDelayedDeath(f.roster().units.at(next)) &&
          lifetime.DoDelayedDeath(f.unit()), "only the two consumed Settlers are disposed");
    check(f.gameplay.seed == before.seed && f.gameplay.calls == before.calls &&
          f.gameplay.resets == before.resets && f.gameplay.locks == before.locks &&
          f.gameplay.sync == before.sync, "no gameplay draws in the supplied cleanup boundary");
    check(f.roster().units.size() == 1 && f.roster().units.contains(next) &&
          f.roster().movement.units.size() == 1 && f.roster().movement.formations.size() == 1 &&
          f.roster().formation_locations.size() == 1 &&
          f.roster().movement.units.at(next).formation == next, "post-cleanup warrior roster");
}

void test_placement() {
    Fixture f;
    auto& w = f.w;
    w.eras[0] = {2, 3, 4, 5, 6, 7, 0};
    auto* c = w.Create(0, {});
    f.tile(center).feature = 9;
    w.features[9] = {true, true};
    check(w.Set(*c, 18, 11, false) && !w.Set(*c, center, false) &&
          f.tile(center).feature == -1 && c->city.population == 2 &&
          c->growth.housing.starting_era == 4 && c->growth.amenities.starting_era == 6,
          "first-city modifiers by count");
    w.SetAsCapital(*c, true);
    w.SetAsCapital(*c, true);
    w.SetAsCapital(*c, false);
    check(std::ranges::count(f.steps, Step::capital_changed) == 2 && !f.game.players[0].capital,
          "capital edge trigger");
    w.capital_buildings = {true, true};
    w.AddPalace(*c);
    check(c->buildings.GetNumBuildingsAtLocation(502) == 2, "all capital buildings");
    auto& player = w.players.at(0);
    player.home_continent = 4;
    player.extra_off_continent = 2;
    f.tile(second).continent = 3;
    auto* other = w.Create(0, {});
    f.steps.clear();
    check(w.Set(*other, second, true) && other->city.population == 5 &&
          other->growth.housing.starting_era == 5 && other->growth.amenities.starting_era == 7 &&
          !std::ranges::count(f.steps, Step::starting_buildings), "off-continent transfer");
    w.unserializing = true;
    auto* loaded = w.Create(0, {}, {34, 20}, false);
    check(loaded && !loaded->turn.culture.plots_acquired &&
          !std::ranges::count(f.steps, Step::starting_buildings), "load skips founding hooks");
    const auto size = player.cities.size();
    check(!w.Create(0, {}, center, false) && player.cities.size() == size &&
          player.peak == size + 1 && f.tile(center).purchased == c->key, "failed placement");

    Fixture failure;
    failure.w.center_district = -1;
    auto manager = failure.manager();
    ops::StartData data;
    failure.handler.Start(manager, {}, data);
    check(data.action && manager.operations.delayed_death && failure.w.players.at(0).cities.empty()
          && failure.game.players[0].city_order.empty() && !failure.tile(center).purchased,
          "failed creation still consumes actor");
}

void test_territory() {
    Fixture f;
    auto& w = f.w;
    auto* c = w.Create(0, {});
    c->identity.location = center;
    c->citizens.plots.resize(7);
    auto& player = w.players.at(0);
    player.modified_tiles = -10;
    auto& tile = f.tile({17, 11});
    tile.owner = 1;
    Id remaining = 0;
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(!remaining && !tile.purchased, "foreign tile skipped");
    tile.owner = 0;
    tile.district = 2;
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(!remaining, "friendly district skipped");
    w.DoFoundCity(*c);
    check(c->turn.culture.plots_acquired == 5 && !f.queries, "full ring at zero budget");
    tile.district = -1;
    tile.improvement = 9;
    tile.improvement_owner = 1;
    w.capturable_improvements.insert(9);
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(remaining == -1 && tile.improvement == 9 && tile.improvement_owner == 0, "captured");
    auto* other = w.Create(0, {});
    other->identity.location = second;
    tile.improvement_owner = 1;
    tile.improvement = 8;
    w.AnnexPlot(*other, {17, 11});
    check(tile.purchased == other->key && tile.working == other->key && tile.improvement == -1 &&
          c->turn.culture.plots_acquired == 5 && other->turn.culture.plots_acquired == 1,
          "city reassignment");
    w.AcquirePlots(*c, 2, false);
    check(f.queries == 2 && f.gameplay.calls == 601, "missing candidates retry without RNG");
    player.modified_tiles = 0;
    player.most_tokens = 1;
    player.annex_with_tokens = true;
    w.buyable = [&](const Record&) { return std::vector<Id>{500 + (++f.queries) * 10}; };
    w.OnPlayerGaveInfluenceToken(c, 1, 0);
    check(f.gameplay.calls == 601, "nonpositive token count");
    w.OnPlayerGaveInfluenceToken(c, 1, 3);
    check(f.gameplay.calls == 603 && c->turn.culture.plots_acquired == 7,
          "most tokens less acquired surplus, singleton draws");
}

void test_removal() {
    Fixture f;
    auto& w = f.w;
    auto& u = f.unit();
    w.Remove(u);
    w.Remove(u);
    check(!u.operations.delayed_death && !u.operations.location.IsValid() &&
          f.steps == std::vector<Step>{Step::remove_sight}, "direct removal once");
    w.DelayedDestroy(nullptr);
    w.DelayedDestroy(&u);
    w.DelayedDestroy(&u);
    check(u.operations.delayed_death && f.steps.size() == 2, "delayed destroy once");
    w.Destroy(nullptr);
    w.RemoveUnit(0, first, next);
    check(f.roster().movement.units.at(first).formation == first, "missing member");
    w.RemoveUnit(0, first, first);
    check(!f.roster().movement.units.at(first).formation, "detach");
    w.DestroyFormation(0, {});
    w.DestroyFormation(0, first);
    check(!f.roster().formation_locations.contains(first) &&
          !f.roster().movement.formations.contains(first), "erase empty formation");
    Fixture group;
    auto& movement = group.roster().movement;
    movement.formations.at(first).members.push_back(next);
    movement.units.at(next).formation = first;
    group.w.DestroyFormation(0, next);
    constexpr Hash split = 0x30001;
    group.w.DelayedDestroy(&group.unit());
    check(movement.formations.at(first).members == std::vector<Hash>{next} &&
          movement.formations.at(split).members == std::vector<Hash>{first} &&
          movement.units.at(first).formation == split, "group split reuses the freed slot");
}

} // namespace

int main() {
    try {
        test_rules();
        test_location();
        test_preview();
        test_opening();
        test_second();
        test_placement();
        test_territory();
        test_removal();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
