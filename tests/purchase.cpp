#include "c6/purchase.hpp"

#include "c6/city_commands.hpp"
#include "c6/governors.hpp"
#include "c6/plot_yield.hpp"
#include "c6/turn.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace c6;
using Yield = PurchaseYield;
using Kind = ProductionKind;

void Check(bool passed, const char* message) {
    if (!passed) throw std::runtime_error(message);
}

constexpr ProductionItem unit{Kind::unit, 0}, building{Kind::building, 0}, district{Kind::district, 0};
const PurchaseRequest gold_unit{BuildQueueNode{unit}, Yield::gold};
const PurchaseRequest faith_unit{BuildQueueNode{unit, 1}, Yield::faith};
const PurchaseRequest gold_building{BuildQueueNode{building}, Yield::gold};
const PurchaseRequest faith_building{BuildQueueNode{building}, Yield::faith};
const PurchaseRequest gold_district{BuildQueueNode{district, 0, 8}, Yield::gold};
const PurchaseRequest faith_district{BuildQueueNode{district}, Yield::faith};

struct Signals final : religion::FaithEffects {
    std::string events;
    bool CanTrain(std::uint32_t, int) override { throw std::logic_error("unexpected faith scan"); }
    bool CanConstruct(std::uint32_t, int) override { throw std::logic_error("unexpected faith scan"); }
    int PurchaseCost(std::uint32_t, religion::FaithItem, int, int) override {
        throw std::logic_error("city must compute quote");
    }
    void NotifyPurchase(int, religion::FaithItem, int) override { events += 'N'; }
    void Notify(int, religion::FaithNotice) override { events += 'n'; }
    void PurchaseSignal(int, int, int) override { events += 'P'; }
    void BalanceSignal(int, int) override { events += 'F'; }
    void Report(int, religion::FaithReport report) override {
        Check(report == religion::FaithReport::balance, "faith report type");
        events += 'f';
    }
};

struct Fixture {
    City city{4, 13};
    CityBuildQueue queue;
    Treasury treasury{0};
    religion::PlayerReligion owner{0};
    world::Religion world;
    religion::FaithCity cities[1]{{17}};
    religion::FaithInputs faith{.world = world, .cities = cities};
    Signals signals;
    CityPurchase p{queue, 17, treasury, owner, faith, signals};
    PlayerResources stock{Economic{100}, {ResourceConsumption{true, 0, 0, 50}}};
    TrainingDefinition unit_defs[1]{};
    PlayerUnitProduction units;
    UnitTraining training{unit_defs, units, &city};
    CityBuildings owned;
    BuildingWork work;
    BuildingStats stats;
    BuildingCompletion completion{owned, 3, &stats, 63};
    BuildingDefinition building_defs[2]{};
    BuildingProduction buildings{building_defs};
    Map map{44, 26, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules plots{map, defs};
    ZoningDefinition zones[2]{};
    PlayerDistrictProduction districts{zones, {61, 50}};
    plot_yield::DistrictState state{0};
    DistrictWork campus{state, 8};
    DistrictProduction zoning{districts, plots, {&campus}, 7};

    Fixture() {
        treasury.SetGoldBalance(500 * 256 + 7);
        world.players[0].faith_q8 = 500 * 256 + 3;
        p.center = 7;
        p.report = [&](ProductionItem item) {
            signals.events += item == unit ? 'U' : item == building ? 'B' : 'D';
        };
        p.base_start = [&] { signals.events += 'E'; };
        p.finish_moves = [&](auto id) {
            Check(id == 42, "finish purchased unit");
            signals.events += 'M';
        };
        queue.units_q8.resize(1);
        queue.unit_modifiers.resize(1);
        units.entries.resize(1);
        units.entries[0].cost = 41;
        unit_defs[0].stackable = true;
        training.resources = &stock;
        training.create_unit = [&](int, int) { signals.events += 'C'; return 42u; };
        queue.effects.units = &training;
        owned.entries.resize(2);
        stats.counts.resize(2);
        work.center = 7;
        work.resources = &stock;
        completion.work = &work;
        for (auto& row : building_defs) {
            row.completion = &completion;
            row.rules.cost = 47;
        }
        queue.buildings_q8.resize(2);
        queue.construction_plots.assign(2, -1);
        queue.effects.buildings = &buildings;
        zones[0].cost = 61;
        zones[1].cost = 50;
        queue.effects.districts = &zoning;
        queue.districts_q8.resize(2);
        queue.zoning_plots.assign(2, -1);
    }
};

void CheckUnitPrices() {
    Fixture f;
    auto& p = f.p;
    auto& q = f.queue;
    auto& u = f.units;
    Check(p.CalculatePurchaseCostFromProductionCost(17, Yield::gold) == 68 &&
          p.CalculatePurchaseCostFromProductionCost(17, Yield::faith) == 34 &&
          p.CalculatePurchaseCostFromProductionCost(1 << 30, Yield::gold) == 0, "stock multipliers wrap");
    q.ChangeCorpsArmiesProductionDiscount(0, 25);
    Check(u.GetCost(0) == 41 && q.GetUnitCorpsProductionCost(0) == 62 &&
          q.GetUnitArmyProductionCost(0) == 93 && q.GetUnitArmyProductionCost(-1) == -1 &&
          q.GetUnitCorpsProductionCost(-1) == -1, "formation discount on scaled cost");
    Check(q.GetUnitProductionCost(0, -1) == 41 && q.GetUnitProductionCost(0, 2) == 93 &&
          q.GetUnitProductionCost(0, 3) == 0 && q.GetUnitProductionCost(1, 0) == 0, "formation dispatch");
    Check(p.GetUnitPurchaseCost(Yield::gold, 0, 1) == 245 &&
          p.GetUnitPurchaseCost(Yield::faith, 0, 2) == 185 &&
          p.GetUnitPurchaseCost(Yield::gold, 1, 0) == 0, "formation quotes round down");
    p.unit_discount = {-15};
    p.gold_bonus = 5;
    Check(p.GetUnitCostModifier(0) == -15 && p.GetUnitPurchaseCost(Yield::gold, 0, 1) == 270,
          "negative combined unit discount raises cost");
    p.unit_discount = {5};
    u.favored = Yield::production;
    u.favored_modifier_q8 = 64;
    Check(u.GetFavoredProductionYield() == Yield::production && u.GetFavoredProductionYieldModifier() == 64 &&
          q.GetUnitProductionCost(0, 0) == 31 && p.GetUnitPurchaseCost(Yield::gold, 0, 0) == 145,
          "favored production adjusts after integer truncation");
    u.favored_modifier_q8 = 256;
    Check(p.GetUnitPurchaseCost(Yield::gold, 0, 2) == 160, "full production discount uses player single cost");
    u.favored = Yield::gold;
    u.favored_modifier_q8 = 64;
    Check(p.GetUnitPurchaseCost(Yield::gold, 0, 0) == 110, "favored gold follows percent discount");
    f.unit_defs[0].formation_class = 2;
    Check(p.GetUnitPurchaseCost(Yield::gold, 0, 0) == 145, "class 2 ignores favored gold");
    u.favored = Yield::production;
    Check(q.GetUnitProductionCost(0, 0) == 41, "class 2 ignores favored production");
}

void CheckCityPrices() {
    Fixture f;
    auto& p = f.p;
    f.completion.economic = Economic{67};
    Check(AdjustWholeForGameSpeed(f.completion.economic, 252) == 168 &&
          AdjustWholeForGameSpeed(Economic{150}, 3) == 4, "speed adjustment truncates fractional whole costs");
    p.building_discount = {-10};
    p.district_discount = {-10};
    Check(p.GetBuildingCostModifier(0) == -10 && p.GetDistrictCostModifier(0) == -10 &&
          p.GetBuildingPurchaseCost(Yield::gold, 0) == 165 && p.GetDistrictPurchaseCost(Yield::gold, 0) == 240,
          "building conversion precedes speed, both ignore negative discounts");
    p.gold_bonus = 20;
    p.faith_bonus = 25;
    p.majority_religion = 2;
    p.enabled_by_religion = [](int r, int b) { return r == 2 && b == 0; };
    p.founder_discount = [](int) { return 15; };
    Check(p.GetBuildingPurchaseCost(Yield::gold, 0) == 125 && p.GetBuildingPurchaseCost(Yield::faith, 0) == 55 &&
          p.GetBuildingPurchaseCost(Yield::faith, -1) == 0, "majority founder discount");
    p.majority_religion = 0;
    Check(p.GetBuildingPurchaseCost(Yield::gold, 0) == 150, "pantheon excluded from discount");
    f.campus.SetCost(1000);
    Check(p.GetDistrictPurchaseCost(Yield::faith, 0) == 100 && p.GetDistrictPurchaseCost(Yield::gold, -1) == 0,
          "district quotes use current player cost");
    p.gold_bonus = 150;
    Check(p.GetDistrictPurchaseCost(Yield::gold, 0) == 0 && p.GetBuildingPurchaseCost(Yield::gold, 0) == 0,
          "minimum of one applies before divisor rounding");
}

void CheckPlacement() {
    Fixture f;
    auto& p = f.p;
    auto& def = f.unit_defs[0];
    Check(p.CanPlaceUnit(0) && !p.CanPlaceUnit(-1), "stackable shortcut");
    def.stackable = false;
    def.domain = 0;
    std::vector<int> visits;
    const int residents[] = {4, 5, 6};
    p.units_at = [&](int plot, int unit_type) {
        Check(unit_type == 0, "requested unit layer");
        visits.push_back(plot);
        return plot == 7 ? std::span<const int>{residents} : std::span<const int>{};
    };
    int calls = 0;
    p.blocks_placement = [&](int unit_type, int other) {
        ++calls;
        return unit_type == 0 && other == 5;
    };
    Check(!p.CanPlaceAtLocation(0, 7) && calls == 0, "domain zero center restriction");
    p.center_allows_domain_zero = true;
    Check(!p.CanPlaceAtLocation(0, 7) && calls == 2, "first blocking resident stops scan");
    f.state.complete = true;
    def.combat = 15;
    f.campus.military_domain = 0;
    visits.clear();
    Check(p.CanPlaceUnit(0) && visits == std::vector<int>{8}, "combat district before center");
    f.state.pillaged = true;
    visits.clear();
    Check(!p.CanPlaceUnit(0) && visits == std::vector<int>{7}, "pillaged site excluded");
    f.state.pillaged = false;
    def.tracks_religion = true;
    f.zones[0].allows_holy_city = true;
    plot_yield::DistrictState second{0, true};
    DistrictWork other{second, 9};
    f.zoning.districts.push_back(&other);
    visits.clear();
    Check(p.CanPlaceUnit(0) && visits == std::vector<int>{9}, "last eligible holy district");
    def.tracks_religion = false;
    p.hero_at_holy_site = [](int) { return true; };
    f.zoning.district_occupied = [](int) { return true; };
    Check(!p.CanPlaceUnit(0), "occupied holy districts force center fallback");
}

void CheckDispatch() {
    Fixture f;
    Processor turns;
    turns.phase = 0;
    turns.phases[0].segment->strategic = true;
    auto& player = turns.players[0];
    player.human = true;
    int calls = 0;
    const auto eligible = [&] { ++calls; return true; };
    Check(!CheckCityCommand(turns, 0, false, false, eligible) && calls == 0 &&
          CheckCityCommand(turns, 0, true, true, eligible) && calls == 1, "manager gates validation");
    std::string order;
    StartCityCommand([&] { order += 's'; }, [&] { order += 'q'; return true; }, [&] { order += 'u'; });
    StartCityCommand([&] { order += 's'; }, [&] { order += 'q'; return false; }, [&] { order += 'u'; });
    Check(order == "squsq", "manager checks blocking after execution");
    CityCommandManager manager{turns, nullptr};
    PurchaseRequest stale;
    stale.SetUnit(8, 2, 3, Yield::faith);
    Check(stale.parameters == BuildQueueNode{{Kind::unit, 8}, 2, 3} && stale.yield == Yield::faith,
          "unit parameter fields");
    stale.SetBuilding(4, 5, Yield::gold);
    Check(stale.parameters == BuildQueueNode{{Kind::building, 4}, 2, 5} && stale.yield == Yield::gold,
          "building setter preserves unused formation");
    Check(!manager.MakeBuilding(1, 1, Yield::faith, stale) && !manager.MakeUnit(1, 1, 1, Yield::gold, stale) &&
          stale.parameters->item.index == 4, "failed handler lookup preserves request");
    Check(!manager.CanStart(gold_unit, true) && !manager.Start(gold_unit), "unregistered purchase");
    Check(!manager.MakePlot({1, 2}, stale) && stale.parameters->item.index == 4, "failed plot lookup");
    stale.SetPlot({1, 2});
    Check(stale.plot == PlotCoord{1, 2} && !stale.parameters && stale.yield == Yield::gold,
          "plot setter changes kind and location without changing currency");
    manager.purchase = &f.p;
    Check(manager.MakePlot({3, 4}, stale) && stale.plot == PlotCoord{3, 4} &&
          stale.yield == Yield::none && !manager.CanStart(stale, true), "fresh plot request, no territory");
    stale.SetBuilding(1, 2, Yield::gold);
    Check(!stale.plot && stale.parameters->item.index == 1, "building replaces plot request");
    stale.SetPlot({1, 2});
    stale.SetUnit(2, 1, 0, Yield::faith);
    Check(!stale.plot && stale.parameters->item.index == 2, "unit replaces plot request");
    f.units.entries[0].build_disabled = true;
    Check(!manager.CanStart(faith_unit, true), "purchase preview checks player training restrictions");
    f.units.entries[0].build_disabled = false;
    Check(!manager.CanStart(gold_unit) && manager.CanStart(faith_unit, true), "inactive only previews");
    player.active = true;
    turns.phases[0].segment->strategic = false;
    Check(!manager.CanStart(gold_unit) && manager.CanStart(gold_building, true), "phase gate");
    turns.phases[0].segment->strategic = true;
    manager.paused = true;
    Check(!manager.Execute(gold_unit) && f.signals.events.empty(), "paused human cannot execute");
    player.human = false;
    Check(manager.CanStart(gold_unit) && !f.p.UpdatesEndTurnBlockingState(), "AI and blocker policy");
    Check(!f.p.CanStart({}) && !f.p.Start({}) && !f.p.StartXP1({}) &&
          !f.p.CanStart({BuildQueueNode{{Kind::project, 0}}, Yield::gold}) &&
          !f.p.CanStart({BuildQueueNode{unit}, Yield::production}), "missing or unsupported parameters");
    f.treasury.SetGoldBalance(160 * 256 - 1);
    Check(!manager.Execute(gold_unit) && f.signals.events.empty(), "fraction short, no change");
    f.treasury.ChangeGoldBalance(1);
    Check(manager.CanStart(gold_unit), "exact price");
    f.units.entries[0].cost = 42;
    Check(manager.Start(gold_unit) && f.treasury.GetGoldBalance() == -5 * 256 &&
          f.signals.events == "CMUE", "Start re-quotes and never revalidates");
}

void CheckUnits() {
    Fixture f;
    auto& p = f.p;
    auto& def = f.unit_defs[0];
    def.strategic_resource = 0;
    def.resource_cost = 3;
    def.combat = 1;
    def.domain = 2;
    f.queue.unit_modifiers[0].formation_discount_q8 = 1;
    f.units.entries[0].resource_cost = 3;
    f.stock.Stock()[0].amounts[0] = 7;
    f.stock.Stock()[0].reserved = 2;
    Check(!f.queue.CanTrain(0, 1, false) && f.queue.CanTrain(0, 1, false, true),
          "purchase defers stock validation to command");
    f.queue.units_q8[0] = 1;
    def.obsolete_tech = 2;
    f.training.has_tech = [](int id) { return id == 2; };
    Check(!p.CanStart(faith_unit, true) && !p.CanStart(gold_unit) && f.signals.events.empty(),
          "obsolete unit rejected even in purchase preview");
    def.obsolete_tech = -1;
    Check(!p.CanStart(faith_unit) && p.CanStart(faith_unit, true), "saved progress still needs unreserved stock");
    f.stock.Stock()[0].amounts[0] = 8;
    f.units.banned = Yield::production;
    BuildRequest build;
    CityBuildOperation operation;
    Check(operation.MakeUnit(0, 0, build) && !operation.CanStart(f.queue, build) && p.CanStart(faith_unit),
          "production ban affects Build only");
    f.units.banned = Yield::faith;
    Check(f.units.GetBannedProductionYield() == Yield::faith && !p.CanStart(faith_unit) && p.CanStart(gold_unit),
          "unit yield ban");
    def.formation_class = 2;
    Check(p.CanStart(faith_unit), "class 2 bypasses ban");
    f.world.players[0].faith_q8 = 160 * 256 - 1;
    Check(!p.CanStart(faith_unit), "faith shortage");
    f.world.players[0].faith_q8 = 160 * 256 + 3;
    const int adjustment[]{-2};
    f.training.population_unit_created = adjustment;
    Check(f.training.GetPopulationUnitCreated(0) == -2 && f.training.GetPopulationUnitCreated(-1) == 0,
          "population modifier lookup");
    def.population_cost = 2;
    f.training.resource_effects.amount_changed = [&](int r, ResourceOwnership kind, int amount) {
        Check(r == 0 && kind == ResourceOwnership::Owned && amount == -6, "formation stock debit");
        f.signals.events += 'R';
    };
    f.training.consume_for_unit = [&](int resource, int amount) {
        Check(resource == 0 && amount == 6 && f.city.population == 4, "climate before population");
        f.signals.events += 'K';
    };
    f.training.create_unit = [&](int index, int formation) {
        Check(!index && formation == 1 && f.city.population == 1 && f.world.players[0].faith_q8 == 3,
              "modifier before capped settler cost, then creation");
        f.signals.events += 'C';
        return 42u;
    };
    Check(p.CanStart(faith_unit) && p.Start(faith_unit) && f.signals.events == "RKFfCMUE" &&
          f.stock.Stock()[0].amounts[0] == 2 && f.stock.GetReservedResourceAmount(0) == 2 &&
          f.queue.units_q8[0] == 1 && f.treasury.GetGoldBalance() == 500 * 256 + 7,
          "faith unit order, no reservation or progress release");

    Fixture failed;
    failed.training.create_unit = [](int, int) { return std::optional<std::uint32_t>{}; };
    failed.unit_defs[0].population_cost = 1;
    Check(!failed.p.StartXP1(gold_unit) && failed.city.population == 3 &&
          failed.treasury.GetGoldBalance() == 340 * 256 + 7 && failed.signals.events == "E",
          "failed creation keeps payment, skips unit report, reaches base handler");
    Fixture waived;
    waived.unit_defs[0].strategic_resource = 0;
    waived.unit_defs[0].resource_cost = 3;
    waived.unit_defs[0].move_after_purchase = true;
    waived.units.entries[0].resource_cost = 3;
    waived.stock.Stock()[0].amounts[0] = 2;
    waived.queue.SetIgnoreStrategicResourceRequirements(true);
    Check(waived.p.CanStart(gold_unit) && waived.p.Start(gold_unit) &&
          waived.stock.Stock()[0].amounts[0] == 0 && waived.signals.events == "CUE",
          "waiver affects admission only, move-after-purchase skips FinishMoves");
}

void CheckBuildingCreation() {
    Fixture f;
    auto& q = f.queue;
    int updates = 0;
    f.work.update = [&](int index, int plot, int percent) {
        Check(index == 1 && plot == 7 && percent == 25, "partial building placement callback");
        ++updates;
    };
    f.buildings.build_building = [](int) { return 1; };
    Check(!q.CreateBuilding(0, -1, 25, true, false) && updates == 1 &&
          q.GetConstructionPlot(1) == 7 && q.buildings_q8[1] == 11 * 256 && !f.owned.HasBuilding(1),
          "partial building progress floors before Q8, returns incomplete");
    q.entries = {{{Kind::building, 1}}, {{Kind::building, 1}}, {unit}};
    q.overflow_q8 = 15;
    Check(q.CreateBuilding(0, -1, 100, true, true) && q.overflow_q8 == 11 * 256 + 15 &&
          q.buildings_q8[1] == 0 && q.GetSize() == 1 && q.Front()->item == unit &&
          !q.pending_front && f.owned.GetBuildingLocation(1) == 7, "queued replacement salvages once");
    int decisions = 0;
    q.effects.choose_production = [&] { ++decisions; };
    q.entries.clear();
    q.pending_front = true;
    q.effects.delayed_death = true;
    q.CheckActiveProduction();
    Check(decisions == 0 && q.pending_front, "delayed death skips front and decision");
    q.effects.delayed_death = false;
    q.CheckActiveProduction();
    Check(decisions == 1 && !q.pending_front, "front checked before empty production decision");
    q.entries = {{{Kind::building, 1}}};
    Check(q.CreateBuilding(0, 7, 100, false, false) && !q.Front() && decisions == 2,
          "direct creation revalidates a different building front");
}

void CheckBuildings() {
    Fixture f;
    auto& p = f.p;
    auto& q = f.queue;
    PlayerBuildingProduction player;
    player.build_buildings = {0, 1};
    f.buildings.player = &player;
    player.SetCityProductionBanned(0, true);
    Check(!p.CanStart(gold_building) && !p.CanStart(faith_building, true) &&
          f.treasury.GetGoldBalance() == 500 * 256 + 7 && f.signals.events.empty(),
          "player building ban shared by purchase and production");
    player.SetCityProductionBanned(0, false);
    f.completion.economic = Economic{150};
    f.stock.Stock()[0].amounts[0] = 12;
    const BuildingStartCost costs[] = {{1, 0, 5}, {0, -1, 7}, {0, 0, 3}, {0, 0, 2}};
    f.work.costs = costs;
    f.work.resource_effects.amount_changed = [&](int resource, ResourceOwnership kind, int amount) {
        Check(resource == 0 && kind == ResourceOwnership::Owned && amount < 0 &&
              f.world.players[0].faith_q8 == 500 * 256 + 3, "stock debited before faith");
        f.signals.events += 'R';
    };
    f.work.resource_effects.consume_for_building = [&](int resource, int amount) {
        Check(resource == 0, "building resource type");
        f.signals.events += char('0' + amount);
    };
    f.work.place = [&](int index, int plot, bool is_new) {
        Check(is_new && index == 0 && plot == 7 && f.world.players[0].faith_q8 == 315 * 256 + 3,
              "faith debit before placement");
        f.signals.events += 'L';
    };
    q.entries = {{building}};
    q.buildings_q8[0] = 384;
    q.overflow_q8 = 19;
    f.owned.entries[0] = {7, 1, true};
    Check(!p.CanStart(faith_building, true) && !p.CanStart(gold_building), "pillaged building never buyable");
    f.owned.entries[0] = {};
    f.faith.cities = {};
    Check(!p.CanStart(faith_building) && p.CanStart(faith_building, true), "faith lookup requires owned city");
    f.faith.cities = f.cities;
    Check(p.CanStart(faith_building) && p.Start(faith_building) && f.signals.events == "R4R3FfLBE",
          "matching start costs in catalog order, speed-adjusted individually");
    Check(f.stock.Stock()[0].amounts[0] == 5 && f.owned.GetBuildingLocation(0) == 7 &&
          f.owned.GetEraCreated(0) == 3 && f.stats.counts[0] == 1 && !q.Front() &&
          q.overflow_q8 == 19 && q.buildings_q8[0] == 0 && !p.CanStart(faith_building),
          "purchased building updates ownership and removes queued work without salvage");

    Fixture gold;
    const int plots[] = {8};
    gold.work.district_plots = plots;
    gold.state.complete = true;
    gold.building_defs[0].rules.prerequisite_district = 0;
    gold.treasury.SetGoldBalance(250 * 256 - 1);
    Check(!gold.p.CanStart(gold_building) && gold.p.CanStart(gold_building, true), "building gold shortage");
    gold.treasury.ChangeGoldBalance(1);
    Check(gold.p.CanStart(gold_building) && gold.p.StartXP1(gold_building) &&
          gold.owned.GetBuildingLocation(0) == 8 && gold.treasury.GetGoldBalance() == 0,
          "XP1 uses prerequisite district location");
    Fixture failed;
    failed.work.center = -1;
    Check(!failed.p.Start(gold_building) && failed.treasury.GetGoldBalance() == 250 * 256 + 7 &&
          failed.signals.events == "BE", "building report and payment survive placement failure");
}

void CheckDistrictCreation() {
    Fixture f;
    auto& q = f.queue;
    Check(!q.CreateDistrict(0, -1, 100) && !q.CreateDistrict(-1, 8, 100), "invalid district placement");
    Check(!q.CreateDistrict(0, 8, 25) && q.districts_q8[0] == 244 * 256 &&
          q.GetZoningPlot(0) == 8 && !f.state.complete, "partial district divides by percent");
    Check(!q.CreateDistrict(0, 8, 0) && q.districts_q8[0] == 0, "zero percent district");
    q.entries = {{district, 0, 8}};
    int decisions = 0;
    q.effects.choose_production = [&] { ++decisions; };
    Check(q.CreateDistrict(0, 8, 100) && f.state.complete && !q.Front() && decisions == 1 &&
          q.GetZoningPlot(0) == -1 && !q.districts_q8[0], "completed district invalidates queued front");
}

void CheckDistricts() {
    Fixture f;
    auto& p = f.p;
    Check(!p.CanPurchaseDistricts() && !p.CanStart(gold_district, true), "gold district permission");
    p.SetCanPurchaseDistricts(true);
    Check(p.CanPurchaseDistricts(), "city gold flag");
    Check(!f.zoning.IsPillaged(nullptr) && !f.zoning.IsPillaged(&f.campus), "district pillage lookup");
    f.state.pillaged = f.state.complete = true;
    Check(f.zoning.IsPillaged(&f.campus), "district pillage flag");
    Check(!p.CanStart(gold_district) && !p.CanStart(gold_district, true), "gold rejects pillaged district");
    f.state.pillaged = f.state.complete = false;
    f.treasury.SetGoldBalance(240 * 256 - 1);
    Check(!p.CanStart(gold_district) && p.CanStart(gold_district, true), "preview skips affordability");
    f.treasury.ChangeGoldBalance(1);
    f.zoning.started = [&](int) {
        Check(f.treasury.GetGoldBalance() == 0, "district paid before start");
        f.signals.events += 'S';
    };
    Check(p.CanStart(gold_district) && p.Start(gold_district) && f.state.complete &&
          f.signals.events == "SDE", "gold district delegates to XP1");
    Fixture g;
    identity::Player player{.id = 0};
    identity::Context context{};
    governors::Rules rules;
    governors::Governors managers{player, context, rules};
    g.p.governors = &managers;
    auto& governor = managers.instances[0];
    int grants = 1;
    g.p.faith_district_grants = [&](const governors::Instance& assigned) {
        Check(&assigned == &governor, "governor grant query");
        return grants;
    };
    Check(!g.p.CanStart(faith_district, true), "faith district requires assigned governor");
    governor.assigned = {0, 17};
    Check(!g.p.CanStart(faith_district, true), "faith district requires establishment");
    governor.established = true;
    grants = -1;
    Check(!g.p.GetCanFaithPurchaseDistricts(governor) && !g.p.CanStart(faith_district, true),
          "negative grant count");
    grants = 1;
    Check(g.p.GetCanFaithPurchaseDistricts(governor) && !g.p.Start(faith_district) &&
          g.world.players[0].faith_q8 == 500 * 256 + 3 && g.signals.events.empty(),
          "invalid location without saved zoning skips base handler and payment");
    g.queue.SetZoningPlot(0, 8);
    g.state.complete = g.state.pillaged = true;
    Check(g.p.CanStart(faith_district), "faith branch has no separate pillage gate");
    g.state.complete = g.state.pillaged = false;
    g.world.players[0].faith_q8 = 120 * 256 - 1;
    Check(!g.p.CanStart(faith_district) && g.p.CanStart(faith_district, true), "district faith shortage");
    g.world.players[0].faith_q8 += 2;
    Check(g.p.CanStart(faith_district) && g.p.Start(faith_district) && g.state.complete &&
          g.world.players[0].faith_q8 == 1 && g.treasury.GetGoldBalance() == 500 * 256 + 7 &&
          g.signals.events == "FfDE", "faith uses zoned plot and bypasses XP1 gold path");
    Fixture rejected;
    rejected.zoning.set_district_type = [](int, int) { return false; };
    Check(!rejected.p.StartXP1(gold_district) && rejected.signals.events == "DE" &&
          rejected.treasury.GetGoldBalance() == 260 * 256 + 7, "failed creation preserves payment and report");
}

// Linux cases 50818 and 14259. The host supplies placement and Scout
// creation. Only request fields, quotes, acceptance and balances are compared.
void CheckRecordedPurchases() {
    for (const bool scout : {true, false}) {
        Fixture f;
        auto& p = f.p;
        p.city = 65536;
        p.center = f.work.center = f.map.GetPlot(PlotCoord{18, 11})->index;
        Processor turns;
        turns.players[0].active = true;
        CityCommandManager manager{turns, &p};
        PurchaseRequest request;
        std::array<TrainingDefinition, 21> catalog{};
        std::vector<int> occupants;
        if (scout) {
            catalog[20].domain = 2;
            catalog[20].combat = 10;
            f.training.definitions = catalog;
            f.units.entries.resize(catalog.size());
            f.units.entries[20].cost = 30;
            f.queue.units_q8.resize(catalog.size());
            f.queue.unit_modifiers.resize(catalog.size());
            p.units_at = [&](int plot, int type) {
                Check(plot == 502 && type == 20, "Scout layer at founding site");
                return std::span<const int>{occupants};
            };
            p.blocks_placement = [](int type, int resident) { return type == resident; };
            f.training.create_unit = [&](int type, int formation) {
                Check(type == 20 && formation == 0, "single Scout created");
                occupants.push_back(type);
                return 196610u;
            };
            p.finish_moves = [](auto id) { Check(id == 196610, "bound Scout ID"); };
            Check(manager.MakeUnit(20, 0, 502, Yield::gold, request) &&
                  request.parameters == BuildQueueNode{{Kind::unit, 20}, 0, 502} &&
                  p.GetUnitPurchaseCost(request.yield, 20, 0) == 120, "50818 Scout request and quote");
        } else {
            f.completion.definition_cost = 60;
            Check(manager.MakeBuilding(0, 502, Yield::gold, request) &&
                  request.parameters == BuildQueueNode{building, 0, 502} &&
                  p.GetBuildingPurchaseCost(request.yield, 0) == 240, "14259 Monument request and quote");
        }
        Check(static_cast<int>(request.yield) == 2, "recorded yield");
        f.treasury.SetGoldBalance(2560);
        f.treasury.SetGoldBalance(0);
        Check(!manager.CanStart(request) && f.treasury.GetGoldBalance() == 0 && f.signals.events.empty(),
              "zero-gold legality probe without Start");
        f.treasury.SetGoldBalance(256000);
        Check(manager.CanStart(request) && manager.CanStart(request) && manager.Start(request),
              "funded and selected, Start once");
        Check(!manager.CanStart(request) && f.treasury.GetGoldBalance() == (scout ? 225280 : 194560),
              "post-purchase admission and Q8 balance");
    }
}

} // namespace

int main() {
    try {
        CheckUnitPrices();
        CheckCityPrices();
        CheckPlacement();
        CheckDispatch();
        CheckRecordedPurchases();
        CheckUnits();
        CheckBuildingCreation();
        CheckBuildings();
        CheckDistrictCreation();
        CheckDistricts();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
