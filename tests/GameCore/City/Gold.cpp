#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Gold.hpp"
#include "GovernorEffectFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/Purchase.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/Effects/Governors.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace Simulation;
using Yield = PurchaseYield;
using Kind = ProductionKind;

void Check(bool passed, const char* message) {
    if (!passed) throw std::runtime_error(message);
}

constexpr ProductionItem unit{Kind::unit, 0}, building{Kind::building, 0}, district{Kind::district, 0};
const PurchaseRequest gold_unit{GameCore::City::BuildQueueNode{unit}, Yield::gold};
const PurchaseRequest faith_unit{GameCore::City::BuildQueueNode{unit, 1}, Yield::faith};
const PurchaseRequest gold_building{GameCore::City::BuildQueueNode{building}, Yield::gold};
const PurchaseRequest faith_building{GameCore::City::BuildQueueNode{building}, Yield::faith};
const PurchaseRequest gold_district{GameCore::City::BuildQueueNode{district, 0, 8}, Yield::gold};
const PurchaseRequest faith_district{GameCore::City::BuildQueueNode{district}, Yield::faith};

struct Signals final : Simulation::Religion::FaithEffects {
    std::string events;
    bool CanTrain(std::uint32_t, int) override { throw std::logic_error("unexpected faith scan"); }
    bool CanConstruct(std::uint32_t, int) override { throw std::logic_error("unexpected faith scan"); }
    int PurchaseCost(std::uint32_t, Simulation::Religion::FaithItem, int, int) override {
        throw std::logic_error("city must compute quote");
    }
    void NotifyPurchase(int, Simulation::Religion::FaithItem, int) override { events += 'N'; }
    void Notify(int, Simulation::Religion::FaithNotice) override { events += 'n'; }
    void PurchaseSignal(int, int, int) override { events += 'P'; }
    void BalanceSignal(int, int) override { events += 'F'; }
    void Report(int, Simulation::Religion::FaithReport report) override {
        Check(report == Simulation::Religion::FaithReport::balance, "faith report type");
        events += 'f';
    }
};

struct Fixture {
    City city{4, 13};
    GameCore::City::BuildQueue queue;
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Religion owner{0};
    World::Religion world;
    Simulation::Religion::FaithCity cities[1]{{17}};
    Simulation::Religion::FaithInputs faith{.world = world, .cities = cities};
    Signals signals;
    CityPurchase p{queue, 17, treasury, owner, faith, signals};
    GameCore::Player::Resources stock{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 50}}};
    TrainingDefinition unit_defs[1]{};
    PlayerUnitProduction units;
    UnitTraining training{unit_defs, units, &city};
    GameCore::City::Buildings owned;
    BuildingWork work;
    BuildingStats stats;
    BuildingCompletion completion{owned, 3, &stats, 63};
    BuildingDefinition building_defs[2]{};
    BuildingProduction buildings{building_defs};
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, defs};
    ZoningDefinition zones[2]{};
    GameCore::Player::Districts districts{zones, {61, 50}};
    PlotYield::DistrictState state{0};
    DistrictWork campus{state, 8};
    GameCore::City::Districts zoning{districts, plots, {&campus}, 7};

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

void CheckHashPurchases() {
    Fixture f;
    GameCore::City::Instance city{{0, 17}, f.owner,
        FoundCity::CityConstruction{.production = {2, 1, 2, 0, 0}}};
    city.queue.effects.units = &f.training;
    city.queue.effects.buildings = &f.buildings;
    city.queue.effects.districts = &f.zoning;
    auto& gold = city.gold;
    const GameCore::HashID shared{0xff001122u}, missing{1u};
    const auto coins = static_cast<GameCore::YieldTypes>(Yield::gold);
    const auto faith = static_cast<GameCore::YieldTypes>(Yield::faith);
    const auto corps = static_cast<GameCore::MilitaryFormationTypes>(1);
    for (auto& row : f.building_defs) row.rules.type_hash = shared;
    f.unit_defs[0].hash = f.zones[1].hash = shared;
    gold.SetBuildingFaithPurchaseEnabled(1, true);
    gold.SetUnitFaithPurchaseEnabled(0, true);
    Check(!gold.IsBuildingFaithPurchaseEnabled(shared) && gold.IsUnitFaithPurchaseEnabled(shared) &&
          !gold.IsBuildingFaithPurchaseEnabled(missing) && !gold.IsUnitFaithPurchaseEnabled(missing) &&
          !gold.CanPlaceUnitByHash(missing) && !gold.GetPurchaseCostByHash(coins, missing, corps),
          "first matching row and exact hash lookup, even for a valid numeric index");
    gold.ChangeBuildingCostModifier(0, 20);
    Check(gold.GetPurchaseCostByHash(coins, shared, corps) == 200 && gold.CanPlaceUnitByHash(shared),
          "building wins a cross-collection collision, placement only searches units");
    f.building_defs[0].rules.type_hash = 42;
    Check(gold.IsBuildingFaithPurchaseEnabled(shared) && gold.GetPurchaseCostByHash(faith, shared, corps) == 125,
          "later building grant and discount use the matching collection index");
    f.building_defs[1].rules.type_hash = 43;
    gold.SetUnitFaithPurchaseEnabled(0, false);
    gold.SetUnitFaithPurchaseEnabled(0, false);
    gold.ChangeUnitCostModifier(0, 25);
    Check(!gold.IsUnitFaithPurchaseEnabled(shared) && gold.GetPurchaseCostByHash(faith, shared, corps) == 120,
          "negative grant count does not suppress a corps quote");
    f.unit_defs[0].hash = 44;
    gold.ChangeDistrictCostModifier(1, 25);
    Check(!gold.CanPlaceUnitByHash(shared) && gold.GetPurchaseCostByHash(coins, shared, corps) == 150,
          "district fallback uses player cost and ignores formation");
}

void CheckCatalogPurchases() {
    using namespace GameCore::Definitions;
    struct Restore {
        GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
        ~Restore() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto catalog = std::make_unique<Test::DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows,
                              std::unique_ptr<T> row) {
        row->SetCollectionIndex(rows.GetCount());
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
    };
    const GameCore::HashID shrine{0xfefefefeu}, scout{0x44443333u}, campus{0x11112222u};
    for (int cost : {70, 140}) {
        auto row = std::make_unique<GameCore::Definition::Building>();
        row->m_BuildingTypeHash = shrine;
        row->SetCost(cost);
        append(GetBuildingDefinitions(), std::move(row));
    }
    auto troop = std::make_unique<GameCore::Definition::Unit>();
    troop->m_UnitTypeHash = scout;
    troop->SetIsStackable(true);
    append(GetUnitDefinitions(), std::move(troop));
    auto zone = std::make_unique<GameCore::Definition::District>();
    zone->m_DistrictTypeHash = campus;
    append(GetDistrictDefinitions(), std::move(zone));

    Fixture f;
    GameCore::City::Instance city{{0, 17}, f.owner,
        FoundCity::CityConstruction{.production = {2, 1, 2, 0, 0}}};
    city.queue.effects.units = &f.training;
    city.queue.effects.districts = &f.zoning;
    auto& gold = city.gold;
    gold.SetBuildingFaithPurchaseEnabled(0, true);
    gold.SetUnitFaithPurchaseEnabled(0, true);
    const auto faith = static_cast<GameCore::YieldTypes>(Yield::faith);
    const auto single = static_cast<GameCore::MilitaryFormationTypes>(0);
    Check(gold.IsBuildingFaithPurchaseEnabled(shrine) && !gold.IsBuildingFaithPurchaseEnabled(GameCore::HashID{0}) &&
          gold.IsUnitFaithPurchaseEnabled(scout) && gold.CanPlaceUnitByHash(scout),
          "native repository uses exact type hashes and the first duplicate in collection order");
    Check(gold.GetPurchaseCostByHash(faith, shrine, single) == 140 &&
          gold.GetPurchaseCostByHash(faith, scout, single) == 80 &&
          gold.GetPurchaseCostByHash(faith, campus, single) == 120,
          "native building cost and player unit and district costs use the resolved collection indices");
    auto duplicate = std::make_unique<GameCore::Definition::Unit>();
    duplicate->m_UnitTypeHash = scout;
    append(GetUnitDefinitions(), std::move(duplicate));
    Check(gold.IsUnitFaithPurchaseEnabled(scout) && gold.CanPlaceUnitByHash(scout) &&
          gold.GetPurchaseCostByHash(faith, scout, single) == 80, "unit lookup stops at the first duplicate");
    auto collision = std::make_unique<GameCore::Definition::District>();
    collision->m_DistrictTypeHash = scout;
    append(GetDistrictDefinitions(), std::move(collision));
    Check(gold.GetPurchaseCostByHash(faith, scout, single) == 80, "unit quote precedes a matching district");
    auto building = std::make_unique<GameCore::Definition::Building>();
    building->m_BuildingTypeHash = scout;
    building->SetCost(30);
    append(GetBuildingDefinitions(), std::move(building));
    gold.building_discount.resize(3);
    Check(gold.GetPurchaseCostByHash(faith, scout, single) == 60 && gold.CanPlaceUnitByHash(scout),
          "building quote wins across tables while placement checks units only");
    const GameCore::HashID missing{1u};
    Check(!gold.IsUnitFaithPurchaseEnabled(missing) && !gold.CanPlaceUnitByHash(missing) &&
          !gold.GetPurchaseCostByHash(faith, missing, single), "numeric indices never match a missing hash");
}

void CheckLivePrices() {
    Fixture f;
    Test::CityProductionFixture live;
    auto& city = live.city;
    auto& gold = city.gold;
    gold.Initialize(city, {1, 2, 2, 3});
    auto& p = f.p;
    p.gold = &gold;
    gold.ChangeUnitCostModifier(0, 25);
    gold.ChangeBuildingCostModifier(0, -10);
    gold.ChangeDistrictCostModifier(0, 10);
    Check(p.GetUnitPurchaseCost(Yield::gold, 0, 0) == 120 && p.GetBuildingCostModifier(0) == -10 &&
          p.GetDistrictCostModifier(0) == 10, "purchase quotes read the bound city gold component");
    p.SetCanPurchaseDistricts(true);
    Check(gold.purchase_districts && p.CanPurchaseDistricts(), "live purchase permission");
    auto plot = Test::CreateAmount<GameEffects::Effects::AdjustPlotPurchaseCost>(live, "-1.00390625");
    auto& terrains = const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions());
    auto snow = std::make_unique<GameCore::Definition::Terrain>();
    snow->SetTerrainType("TERRAIN_SNOW");
    snow->collection_index = 1;
    terrains.push_back(std::move(snow));
    auto terrain = Test::CreateAmount<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>(live, "-50");
    live.definition->arguments.push_back({"TerrainType", "TERRAIN_SNOW"});
    Check(Test::ApplyAmount(live, plot, "m_kGold") && p.GetPlotCostModifier() == -2 &&
          terrain->Initialize(live.params) && Test::ApplyAmount(live, terrain, "m_kGold") &&
          p.GetPlotCostTerrainModifier(1) == -50 && gold.terrain_modifiers[0] == 0, "plot cost adjustments");
    Check(Test::RemoveAmount(live, plot, "m_kGold") && !gold.plot_cost_modifier &&
          Test::RemoveAmount(live, terrain, "m_kGold") && !gold.terrain_modifiers[1], "remove plot adjustments");
}

void CheckUnitPrices() {
    Fixture f;
    auto& p = f.p;
    auto& q = f.queue;
    auto& u = f.units;
    Check(p.CalculatePurchaseCostFromProductionCost(17, Yield::gold) == 68 &&
          p.CalculatePurchaseCostFromProductionCost(17, Yield::faith) == 34 &&
          p.CalculatePurchaseCostFromProductionCost(1 << 30, Yield::gold) == 0, "stock multipliers wrap");
    q.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), 25);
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
    f.training.sea_domain_valid = true;
    Check(!p.CanPlaceAtLocation(0, 7) && calls == 2, "first blocking resident stops scan");
    f.state.complete = true;
    def.combat = 15;
    f.campus.military_domain = 0;
    f.training.sea_domain_valid = false;
    calls = 0;
    Check(!p.CanPlaceAtLocation(0, 7) && calls == 2, "completed harbor enables the center resident check");
    visits.clear();
    Check(p.CanPlaceUnit(0) && visits == std::vector<int>{8}, "combat district before center");
    f.state.pillaged = true;
    visits.clear();
    Check(!p.CanPlaceUnit(0) && visits == std::vector<int>{7}, "pillaged site excluded");
    f.state.pillaged = false;
    def.tracks_religion = true;
    f.zones[0].allows_holy_city = true;
    PlotYield::DistrictState second{0, true};
    DistrictWork other{second, 9};
    f.zoning.districts.push_back(&other);
    visits.clear();
    Check(p.CanPlaceUnit(0) && visits == std::vector<int>{9}, "last eligible holy district");
    f.zoning.occupied_by_enemy = [](int plot, bool major_only) { return major_only && plot == 8; };
    visits.clear();
    Check(!p.CanPlaceUnit(0) && visits == std::vector<int>{7},
          "both holy sites use the first district of their type for occupation");
    f.zoning.occupied_by_enemy = {};
    f.zoning.district_occupied = [](int) { return true; };
    Check(!p.CanPlaceUnit(0), "occupied holy districts force center fallback");
    f.zoning.district_occupied = {};
    def.tracks_religion = false;
    visits.clear();
    Check(p.CanPlaceUnit(0) && visits == std::vector<int>{8}, "ordinary combat tries the first military site");
}

void CheckDispatch() {
    Fixture f;
    GameCore::Phase::Processor turns;
    turns.phase = 0;
    turns.phases[0].segment->strategic = true;
    auto& player = turns.players[0];
    player.human = true;
    CityCommandManager manager{turns, nullptr};
    PurchaseRequest stale;
    stale.SetUnit(8, 2, 3, Yield::faith);
    Check(stale.parameters == GameCore::City::BuildQueueNode{{Kind::unit, 8}, 2, 3} && stale.yield == Yield::faith,
          "unit parameter fields");
    stale.SetBuilding(4, 5, Yield::gold);
    Check(stale.parameters == GameCore::City::BuildQueueNode{{Kind::building, 4}, 2, 5} && stale.yield == Yield::gold,
          "building setter preserves unused formation");
    Check(!manager.MakeBuilding(1, 1, Yield::faith, stale) && !manager.MakeUnit(1, 1, 1, Yield::gold, stale) &&
          stale.parameters->item.index == 4, "failed handler lookup preserves request");
    Check(!manager.CanStart(gold_unit, true) && !manager.Start(gold_unit), "unregistered purchase");
    Check(!manager.MakePlot({1, 2}, stale) && stale.parameters->item.index == 4, "failed plot lookup");
    stale.SetPlot({1, 2});
    Check(stale.plot == PlotCoord{1, 2} && !stale.parameters && stale.yield == Yield::gold,
          "plot setter changes kind and location without changing currency");
    GameCore::City::Commands::Manager empty;
    CityCommandManager missing{turns, &f.p, false, nullptr, empty};
    Check(!missing.MakeUnit(1, 1, 1, Yield::gold, stale) && !missing.MakeBuilding(1, 1, Yield::faith, stale) &&
        !missing.MakePlot({3, 4}, stale) && !missing.CanStart(gold_unit, true) && !missing.Start(gold_unit) &&
        stale.plot == PlotCoord{1, 2}, "missing registration skips purchase and preserves parameters");
    manager.purchase = &f.p;
    Check(manager.MakePlot({3, 4}, stale) && stale.plot == PlotCoord{3, 4} &&
          stale.yield == Yield::none && !manager.CanStart(stale, true), "fresh plot request, no territory");
    stale.SetBuilding(1, 2, Yield::gold);
    Check(!stale.plot && stale.parameters->item.index == 1, "building replaces plot request");
    stale.SetPlot({1, 2});
    stale.SetUnit(2, 1, 0, Yield::faith);
    Check(!stale.plot && stale.parameters->item.index == 2, "unit replaces plot request");
    f.units.build_disabled = {true};
    Check(!manager.CanStart(faith_unit, true), "purchase preview checks player training restrictions");
    f.units.SetBuildDisabled(0, false);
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
          !f.p.CanStart({GameCore::City::BuildQueueNode{{Kind::project, 0}}, Yield::gold}) &&
          !f.p.CanStart({GameCore::City::BuildQueueNode{district}, Yield::production}), "missing or unsupported parameters");
    f.treasury.SetGoldBalance(160 * 256 - 1);
    Check(!manager.Execute(gold_unit) && f.signals.events.empty(), "fraction short, no change");
    f.treasury.ChangeGoldBalance(1);
    Check(manager.CanStart(gold_unit), "exact price");
    f.units.entries[0].cost = 42;
    Check(manager.Start(gold_unit) && f.treasury.GetGoldBalance() == -5 * 256 &&
          f.signals.events == "CMUE", "Start re-quotes and never revalidates");
}

void CheckTreasuryLookups() {
    Fixture f;
    auto& gold = f.treasury;
    GameCore::Player::Treasury foreign{1};
    foreign.SetGoldBalance(1000 * 256);
    Check(!foreign.CanAffordUnit(17, 0, 0, f.p) && !foreign.CanAffordBuilding(17, 0, f.p) &&
          !foreign.CanAffordDistrict(17, 0, f.p), "owner must match the treasury");
    Check(!gold.CanAffordUnit(18, 0, 0, f.p) && !gold.CanAffordBuilding(18, 0, f.p) &&
          !gold.CanAffordDistrict(18, 0, f.p), "missing city rejects all three items");
    gold.SetGoldBalance(325 * 256 - 1);
    Check(gold.CanAffordUnit(17, 0, 0, f.p) && !gold.CanAffordUnit(17, 0, 1, f.p),
          "formation-specific quote, one Q8 short");
    gold.ChangeGoldBalance(1);
    Check(gold.CanAffordUnit(17, 0, 1, f.p), "exact corps price");
    gold.SetGoldBalance(250 * 256 - 1);
    Check(!gold.CanAffordBuilding(17, 0, f.p) && gold.CanAffordDistrict(17, 0, f.p),
          "building higher than district");
    f.p.building_discount = {10};
    Check(gold.CanAffordBuilding(17, 0, f.p), "building quote sees live discount");
    gold.SetGoldBalance(240 * 256 - 1);
    Check(!gold.CanAffordDistrict(17, 0, f.p), "district one Q8 short");
    gold.ChangeGoldBalance(1);
    Check(gold.CanAffordDistrict(17, 0, f.p), "exact district quote");
}

const ProductionDiagnostics::Messages& Failures(const ProductionDiagnostics& diagnostics) {
    return std::get<ProductionDiagnostics::Messages>(diagnostics.values.at(ProductionDiagnostics::failure));
}

void CheckResourceAccess() {
    Fixture f;
    auto& p = f.p;
    auto& stock = f.stock.Stock()[0];
    auto& catalog = f.districts;
    f.zones[0].military_domain = f.zones[1].military_domain = "DOMAIN_LAND";
    Check(catalog.GetMilitaryDomainDistrict(2) == 0 && catalog.GetMilitaryDomainDistrict(1) == -1,
          "first available military district in definition order");
    const int replacements[]{1, 1};
    catalog.build_districts = replacements;
    Check(catalog.GetMilitaryDomainDistrict(2) == 1, "unavailable district skipped");
    ProductionDiagnostics why;
    Check(!p.CanAccessResourceForUnitPurchase(2, 0, &why) &&
          Failures(why) == ProductionDiagnostics::Messages{
              {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS", {0, 2, 1, 1}}},
          "resource access thresholds and owner district in diagnostic");
    why = {};
    Check(!p.CanAccessResourceForUnitPurchase(1, 0, &why) &&
          !p.CanAccessResourceForUnitPurchase(2, -1, &why) && why.values.empty(),
          "missing district or resource definition has no message");
    stock.amounts = {2, 0, 0};
    stock.reserved = 1;
    Check(!p.CanAccessResourceForUnitPurchase(2, 0), "reserved stock and incomplete district");
    stock.amounts[1] = 1;
    Check(p.CanAccessResourceForUnitPurchase(2, 0), "imports count in the base rules");
    stock.amounts[1] = 0;
    f.state.complete = f.state.pillaged = true;
    Check(p.CanAccessResourceForUnitPurchase(2, 0) && !p.CanAccessResourceForUnitPurchase(0, 0),
          "completed military domain only, even pillaged");
    Check(!f.stock.IsFullAccessOneStrategic(), "full access initially off");
    f.stock.SetFullAccessOneStrategic(true);
    Check(f.stock.IsFullAccessOneStrategic() && p.CanAccessResourceForUnitPurchase(0, 0),
          "one resource access independent of domain");
    stock.reserved = 2;
    Check(!p.CanAccessResourceForUnitPurchase(2, 0), "full access still needs positive stock");
    f.stock.SetFullAccessOneStrategic(false);
    p.level_ignores_strategic = true;
    f.training.resources = nullptr;
    Check(p.CanAccessResourceForUnitPurchase(2, 0), "level exemption precedes resource lookup");
}

void CheckBaseAdmission() {
    Fixture f;
    auto& p = f.p;
    ProductionDiagnostics why;
    Check(!p.CanStartBase({}) && !p.CanStartXP1({}) && !p.CanStartBase(gold_district, true) &&
          !p.CanStartXP1(gold_district, true), "base kinds and XP1 permission");
    auto& def = f.unit_defs[0];
    def.domain = 2;
    def.stackable = false;
    def.strategic_resource = 0;
    f.zones[0].military_domain = "DOMAIN_LAND";
    Check(p.CanStartBase(gold_unit, true, nullptr, &why) && p.CanStartXP1(gold_unit, true) &&
          why.values.empty(), "preview skips placement, resource and price");
    Check(!p.CanStartBase(gold_unit, false, nullptr, &why) &&
          Failures(why) == ProductionDiagnostics::Messages{
              {"LOC_CITY_UNIT_STACK_ILLEGAL"}, {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS", {0, 2, 1, 0}}},
          "access checked after failed placement");
    def.stackable = true;
    f.units.banned = Yield::gold;
    f.stock.Stock()[0].amounts[1] = 2;
    Check(p.CanStartBase(gold_unit) && p.CanStartXP1(gold_unit) && !p.CanStart(gold_unit),
          "base and XP1 ignore XP2 yield ban");
    f.treasury.SetGoldBalance(0);
    Check(!p.CanStartBase(gold_unit) && !p.CanStartXP1(gold_unit) &&
          !p.CanStartXP1(gold_building) && p.CanStartBase(gold_building, true),
          "XP1 delegates base affordability and preview");
    p.SetCanPurchaseDistricts(true);
    f.queue.SetZoningPlot(0, 8);
    Check(p.CanStartXP1(faith_district, true) && !p.CanStartXP1(faith_district),
          "XP1 checks treasury even for faith district parameters");
    f.treasury.SetGoldBalance(240 * 256);
    Check(p.CanStartXP1(faith_district) && p.CanStartXP1(gold_district) && !p.CanStart(faith_district),
          "XP1 district charged as gold, XP2 requires a governor");
    f.state.complete = f.state.pillaged = true;
    Check(!p.CanStartXP1(gold_district, true), "XP1 rejects pillaged district in preview");
    f.owned.entries[0] = {7, 1, true};
    Check(!p.CanStartBase(faith_building, true), "base rejects pillaged buildings");
}

void CheckDiagnostics() {
    Fixture f;
    auto& def = f.unit_defs[0];
    def.domain = 2;
    def.strategic_resource = 0;
    def.resource_cost = 3;
    f.units.entries[0].resource_cost = 3;
    f.units.banned = Yield::gold;
    def.stackable = false;
    GameCore::Phase::Processor turns;
    turns.players[0].active = true;
    CityCommandManager manager{turns, &f.p};
    const CityCommand request{manager.handlers.GetHandlerIDFromHash(CityCommand::purchase), gold_unit};
    CityCommandResults result;
    auto& diagnostics = result.production;
    Check(!manager.CanStart(request, false, &result) &&
          Failures(diagnostics) == ProductionDiagnostics::Messages{
              {"LOC_CITY_UNIT_STACK_ILLEGAL"}, {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT", {3, 0}}},
          "full shortage stops before currency ban");
    f.stock.Stock()[0].amounts[0] = 2;
    diagnostics = {};
    Check(!f.p.CanStart(gold_unit, false, nullptr, &diagnostics) &&
          Failures(diagnostics).back() == ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL", {1, 0}},
          "positive stock reports shortfall");
    f.stock.Stock()[0].reserved = INT32_MAX;
    f.stock.Stock()[0].amounts[0] = 0;
    diagnostics = {};
    Check(!f.p.CanStart(gold_unit, false, nullptr, &diagnostics) &&
          Failures(diagnostics).back() == ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT", {3, 0}},
          "signed comparison survives overflow of required minus available");
    f.stock.Stock()[0].reserved = 0;
    f.stock.Stock()[0].amounts[0] = 3;
    diagnostics = {};
    Check(!f.p.CanStart(gold_unit, false, nullptr, &diagnostics) &&
          Failures(diagnostics) == ProductionDiagnostics::Messages{
              {"LOC_CITY_UNIT_STACK_ILLEGAL"}, {"LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_GOLD"}},
          "ban and stacking both reported");
    def.stackable = true;
    f.units.banned = Yield::faith;
    diagnostics = {};
    Check(!f.p.CanStart({GameCore::City::BuildQueueNode{unit}, Yield::faith}, false, nullptr, &diagnostics) &&
          Failures(diagnostics).front().key == "LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_FAITH", "faith ban");
    def.prerequisite_population = 6;
    diagnostics = {};
    Check(!f.p.CanStartBase(gold_unit, false, nullptr, &diagnostics) &&
          Failures(diagnostics).front() == ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_POPULATION", {6}},
          "production failure passes through");
}

void CheckBaseExecution() {
    Fixture f;
    Check(!f.p.StartBase({}) && !f.p.StartBase(gold_district) && f.signals.events.empty(),
          "unrecognized base purchase skips command completion");
    f.training.settler_consume_pop = false;
    f.unit_defs[0].population_cost = 6;
    f.unit_defs[0].strategic_resource = 0;
    f.stock.Stock()[0].amounts[0] = 5;
    Check(f.p.StartBase(gold_unit) && f.city.population == 1 && f.signals.events == "CMUE" &&
          f.stock.Stock()[0].amounts[0] == 5 && f.treasury.GetGoldBalance() == 340 * 256 + 7,
          "base ignores settler waiver, caps population debit, no XP2 stock debit");
    Fixture xp1;
    xp1.training.settler_consume_pop = false;
    xp1.unit_defs[0].population_cost = 6;
    Check(xp1.p.StartXP1(gold_unit) && xp1.city.population == 4, "XP1 honors settler waiver");
    for (const bool base : {false, true}) {
        Fixture b;
        b.work.center = -1;
        b.owned.entries[1] = {7, 0, false};
        b.queue.entries = {{{Kind::building, 1}}};
        b.queue.effects.choose_production = [&] { b.signals.events += 'Q'; };
        const bool created = base ? b.p.StartBase(faith_building) : b.p.StartXP1(faith_building);
        Check(!created && b.world.players[0].faith_q8 == 375 * 256 + 3 &&
              b.queue.GetSize() == (base ? 0u : 1u) && b.signals.events == (base ? "FfQBE" : "FfBE"),
              "base alone rechecks the queued front even on failure before reporting");
    }
    Fixture failed;
    failed.training.create_unit = [](int, int) { return std::optional<std::uint32_t>{}; };
    Check(!failed.p.StartBase(gold_unit) && failed.signals.events == "E" &&
          failed.treasury.GetGoldBalance() == 340 * 256 + 7, "base failed creation keeps payment");
}

void CheckOtherYields() {
    Fixture f;
    const PurchaseRequest other{GameCore::City::BuildQueueNode{unit}, Yield::production};
    f.units.banned = Yield::production;
    f.treasury.SetGoldBalance(0);
    f.world.players[0].faith_q8 = 0;
    Check(f.p.CanStartBase(other) && f.p.CanStartXP1(other) && f.p.CanStart(other),
          "units skip affordability for yields other than gold and faith");
    const PurchaseRequest unspecified{GameCore::City::BuildQueueNode{building}, Yield::none};
    Check(!f.p.CanStartBase(unspecified) && !f.p.CanStart(unspecified) && f.p.CanStart(unspecified, true),
          "non-gold building checks faith");
    f.world.players[0].faith_q8 = 205 * 256;
    Check(f.p.Start(other) && f.world.players[0].faith_q8 == 125 * 256 && f.p.CanStart(unspecified) &&
          f.p.StartBase(unspecified) && !f.world.players[0].faith_q8 && f.treasury.GetGoldBalance() == 0,
          "both non-gold debits go to faith");
    Fixture d;
    const PurchaseRequest unknown{GameCore::City::BuildQueueNode{district, 0, 8}, Yield::none};
    Check(!d.p.CanStart(unknown, true) && d.p.Start(unknown) &&
          d.treasury.GetGoldBalance() == 260 * 256 + 7, "unchecked non-faith district delegates to XP1 gold");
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

void CheckPrerequisitePlots() {
    Fixture f;
    auto& d = f.zoning;
    auto& rules = f.building_defs[0].rules;
    rules.prerequisite_district = 0;
    f.zones[0].hash = 0x71727374;
    f.defs.districts.resize(2);
    f.defs.districts[0].replaced_by = {1};
    PlotYield::DistrictState replacement{1, true, true};
    DistrictWork special{replacement, 9};
    d.districts = {nullptr, &f.campus, &special};
    Check(d.GetPrereqDistrictPlotID(0) == 9 && d.GetPrereqDistrictPlotID(0x71727374) == 9 &&
          d.HasPrereqDistrict(0) && !d.HasPrereqDistrict(-1) && !d.HasPrereqDistrict(42),
          "first complete district includes pillaged replacements, skips missing and unfinished districts");
    Check(d.HasPrereqDistrictAt(0, 8) && d.HasPrereqDistrictAt(0, f.map.GetPlotXY(9)) &&
          !d.HasPrereqDistrictAt(0, 10) && !d.HasPrereqDistrictAt(-1, 8),
          "specific plot tests type and location only");
    replacement.complete = false;
    Check(!d.HasPrereqDistrict(0) && !f.queue.PreCreateBuilding(0, 8, rules, f.completion),
          "precreation needs a completed district somewhere");
    replacement.complete = true;
    Check(!f.queue.PreCreateBuilding(0, 7, rules, f.completion) &&
          f.queue.PreCreateBuilding(0, 8, rules, f.completion) && f.queue.GetConstructionPlot(0) == 8,
          "an explicit matching plot can be unfinished when another is complete");
    f.queue.SetConstructionPlot(0, -1);
    Check(f.queue.PreCreateBuilding(0, -1, rules, f.completion) && f.queue.GetConstructionPlot(0) == 9,
          "implicit placement uses the first complete match");
    f.queue.SetConstructionPlot(0, -1);
    Check(f.p.StartBase(gold_building) && f.owned.GetBuildingLocation(0) == 9 &&
          f.signals.events == "BE", "live base purchase uses replacement plot before payment");
}

void CheckGovernorPermissions() {
    using namespace Governors;
    Fixture f;
    GameCore::Player::CulturalIdentity player{0};
    Identity::Context context{};
    GameCore::City::CulturalIdentity identity{f.city, 0, {7, 0}};
    Test::CityProductionFixture live;
    f.p.gold = &live.city.gold;
    Site site{.id = 17, .identity = identity, .city = &live.city};
    Governors::Rules rules;
    GameCore::Player::Governors managers{player, context, rules, std::span{&site, 1}};
    f.p.governors = &managers;
    auto& g = managers.instances[0];
    g.owner = 0;
    g.assigned = site.key();
    g.type = 0;
    g.promotions = {1};
    using PurchaseEffect = GameEffects::Effects::AdjustCityCanPurchaseDistricts;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustCityCanPurchaseDistricts>(
        live, live.subject, "CanPurchase", false, [&] { return f.p.CanPurchaseDistricts(); }, &Simulation::Test::ComponentDirty(live, "m_kGold"));
    auto gold = Test::CreateAmount<PurchaseEffect>(live, "true", "CanPurchase");
    Test::GovernorEffectFixture products(managers, g);
    auto faith = products.CreateWith<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>({});
    Check(faith->Apply(products.subject, 0) && g.faith_purchase_districts == -1 &&
          !g.GetCanFaithPurchaseDistricts() && faith->Remove(products.subject, 0) && g.faith_purchase_districts == 0,
          "missing CanPurchase defaults false and applies negative count");
    g.ChangeFaithPurchaseDistricts(1);
    Check(g.GetCanFaithPurchaseDistricts() && !f.p.CanStart(faith_district, true),
          "positive count before establishment");
    g.ChangeFaithPurchaseDistricts(-1);
    faith = products.CreateWith<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>({{"CanPurchase", "true"}});
    f.p.SetCanPurchaseDistricts(false);
    rules.governors.resize(1);
    rules.modifiers = {{0, std::static_pointer_cast<PurchaseEffect>(gold)}, {0, faith}, {0, faith}};
    f.queue.SetZoningPlot(0, 8);
    g.SetEstablished(managers, true);
    Check(f.p.CanStart(gold_district) && f.p.CanStart(faith_district) && g.faith_purchase_districts == 2,
          "establishment applies city permission and stacks governor grants");
    managers.OnGovernorRemovedFromCity(g, site);
    Check(!f.p.CanStart(gold_district, true) && !f.p.CanStart(faith_district, true) &&
          !g.GetCanFaithPurchaseDistricts() && !g.faith_purchase_districts, "removal reverses each grant");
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
    GameCore::Player::CulturalIdentity player{0};
    Identity::Context context{};
    Governors::Rules rules;
    GameCore::Player::Governors managers{player, context, rules};
    g.p.governors = &managers;
    auto& governor = managers.instances[0];
    int grants = 1;
    g.p.faith_district_grants = [&](const GameCore::Governor::Instance& assigned) {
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
    Check(!rejected.p.StartXP1({GameCore::City::BuildQueueNode{{Kind::district, 99}, 0, 8}, Yield::gold}) &&
          !rejected.p.Start({GameCore::City::BuildQueueNode{district, 0, 99999}, Yield::faith}) &&
          rejected.treasury.GetGoldBalance() == 500 * 256 + 7 &&
          rejected.world.players[0].faith_q8 == 500 * 256 + 3 && rejected.signals.events.empty(),
          "unresolved definition or plot exits before payment and completion");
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
        GameCore::Phase::Processor turns;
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
                  request.parameters == GameCore::City::BuildQueueNode{{Kind::unit, 20}, 0, 502} &&
                  p.GetUnitPurchaseCost(request.yield, 20, 0) == 120, "50818 Scout request and quote");
        } else {
            f.completion.definition_cost = 60;
            Check(manager.MakeBuilding(0, 502, Yield::gold, request) &&
                  request.parameters == GameCore::City::BuildQueueNode{building, 0, 502} &&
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
        CheckHashPurchases();
        CheckCatalogPurchases();
        CheckLivePrices();
        CheckUnitPrices();
        CheckCityPrices();
        CheckPlacement();
        CheckDispatch();
        CheckRecordedPurchases();
        CheckTreasuryLookups();
        CheckResourceAccess();
        CheckBaseAdmission();
        CheckBaseExecution();
        CheckDiagnostics();
        CheckOtherYields();
        CheckUnits();
        CheckBuildingCreation();
        CheckBuildings();
        CheckDistrictCreation();
        CheckPrerequisitePlots();
        CheckGovernorPermissions();
        CheckDistricts();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
