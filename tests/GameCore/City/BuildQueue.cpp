#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "PlotRows.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Utilities/Estimates.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Utilities.hpp"
#include "CostGroupFixture.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueueType.hpp"
#include <memory>
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/City/Transfer.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using Simulation::ProductionItem;
using Simulation::ProductionKind;
using Simulation::ProductionOwnerTurn;
using Simulation::ProductionRules;

constexpr ProductionItem unit{ProductionKind::unit, 0};
constexpr ProductionItem building{ProductionKind::building, 0};
constexpr ProductionItem district{ProductionKind::district, 0};
constexpr ProductionItem project{ProductionKind::project, 0};

void Check(bool result, const char* message) {
    if (!result) {
        throw std::runtime_error(message);
    }
}

template <typename Error, typename Action>
void CheckThrows(Action action, const char* message) {
    try {
        action();
    } catch (const Error&) {
        return;
    }
    throw std::runtime_error(message);
}

GameCore::City::BuildQueue Queue() {
    GameCore::City::BuildQueue queue;
    queue.units_q8.resize(22);
    queue.buildings_q8.resize(1);
    queue.districts_q8.resize(3);
    queue.projects_q8.resize(1);
    return queue;
}

void CheckQueueLifetime() {
    using GameCore::City::BuildQueueType;
    using GameCore::City::BuildQueueNode;
    BuildQueueType source, target;
    target.PushBack(BuildQueueNode{unit});
    for (int i = 0; i < 10; ++i) source.PushBack(BuildQueueNode{building, 0, i});
    auto* node = new BuildQueueNode(*source.Front());
    node->Destruct();
    Check(&(target = std::move(source)) == &target && target.GetSize() == 10 &&
          target.Front()->GetLocation() == 0 && target.GetAt(9)->GetLocation() == 9,
          "queue move replaces previous orders and preserves node order");
    source.Clear();
    source.PushBack(BuildQueueNode{project});
    Check(source.Front()->item == project && target.Front()->item == building,
          "moved queue can be reused independently");

    Simulation::ProgressUpdateParameters update;
    update.type.assign(128, 'x');
    update.Destruct();
    std::construct_at(&update);
    Check(update.type.empty() && update.multiplier_q8 == 256, "reuse storage after releasing progress string");
}

void CheckTurns() {
    using GameCore::Utilities::ComputeTurnsLeft;
    Check(ComputeTurnsLeft(5, 1280, 0) == -1, "no rate takes priority over completion");
    Check(ComputeTurnsLeft(5, 0, -1) == -1, "negative rate");
    Check(ComputeTurnsLeft(5, 1280, 1) == 1, "exact completion");
    Check(ComputeTurnsLeft(5, 1281, 1) == 1, "over completion");
    Check(ComputeTurnsLeft(5, 128, 384) == 3, "three exact turns");
    Check(ComputeTurnsLeft(5, 127, 384) == 4, "one raw unit beyond an exact turn");
    Check(ComputeTurnsLeft(5, 1279, 384) == 1, "tiny positive remainder");
    Check(ComputeTurnsLeft(65537, 255, 256) == 65536, "binary32 rounds away a raw unit");
    Check(ComputeTurnsLeft(32768, 0, 1) == -8388607, "Q8 quotient wraps before AsInt");
    Check(ComputeTurnsLeft(8388608, 0, 256) == 1, "cost conversion wraps before comparison");
}

void CheckPercent() {
    using GameCore::Utilities::ComputePercentComplete;
    Check(ComputePercentComplete(0, 0) == -1, "zero cost");
    Check(ComputePercentComplete(-1, 100) == -1, "negative cost");
    Check(ComputePercentComplete(3, 256) == 33, "integer percentage");
    Check(ComputePercentComplete(80, 20479) == 99, "fractional completion");
    Check(ComputePercentComplete(80, 30720) == 100, "percentage cap");
    Check(ComputePercentComplete(100, -1) == -1, "no lower clamp");
    Check(ComputePercentComplete(200, -1) == 0, "signed division precedes shift");
    Check(ComputePercentComplete(100, 1 << 30) == 0, "multiply by one hundred wraps");
    CheckThrows<std::domain_error>([] { (void)ComputePercentComplete(1 << 24, 1); },
        "reject wrapped zero denominator");
}

void CheckQueries() {
    auto queue = Queue();
    Check(queue.GetCurrentBuildProgress() == 0 && queue.GetPreviousProductionTypeHash() == 0,
        "empty queue has no progress or history");
    Check(queue.GetCurrentProductionKind() == 0xffffffffu && queue.GetCurrentProductionTypeModifier() == -1,
        "empty queue kind and formation");
    Check(queue.GetTurnsLeft({10}, 256) == -1, "empty queue turns");
    queue.entries = {{unit, 2}, {building}, {unit, 0}, {project}, {district}};
    Check(queue.NumEntries(unit) == 2 && queue.NumEntries(building) == 1
            && queue.NumEntries(project) == 1 && queue.NumEntries(district) == 1,
        "entry count includes all formations and distinguishes equal indices");
    Check(queue.IsBuildingQueued(0) && !queue.IsBuildingQueued(1), "queued building search");
    Check(queue.GetCurrentProductionTypeModifier() == 2, "front formation");
    queue.units_q8[0] = 127;
    queue.buildings_q8[0] = 511;
    queue.districts_q8[0] = -1;
    queue.projects_q8[0] = 0;
    queue.overflow_q8 = 1025;
    queue.salvage_q8 = 10000;
    struct Expected {
        ProductionItem item;
        std::uint32_t kind_hash;
        std::int32_t stored;
        std::int32_t percent;
    };
    for (const auto& [item, hash, raw, percent] : std::array{
        Expected{unit, 0x15d11e18u, 127, 45},
        Expected{building, 0xd8a30267u, 511, 60},
        Expected{district, 0x080d3734u, -1, 40},
        Expected{project, 0xffffffffu, 0, 40},
    }) {
        queue.entries = {{item}};
        Check(queue.GetCurrentProductionKind() == hash, "production yield kind");
        Check(queue.GetCurrentProduction(item.kind) == 0, "front index");
        Check(queue.GetCurrentProduction(item == unit ? building.kind : unit.kind) == -1,
            "mismatched kind");
        Check(queue.GetCurrentProductionTypeModifier() == (item == unit ? 0 : -1),
            "formation applies only to units");
        Check(queue.GetCurrentBuildProgress() == raw, "current progress preserves fractions");
        Check(queue.GetProgress(item) == (raw >> 8), "whole progress excludes overflow");
        Check(queue.HasProductionProgress(item) == (raw > 0), "strict raw progress test");
        Check(queue.GetPercentComplete(item, 10) == percent, "percent includes only current overflow");
        Check(queue.GetTurnsLeft({10}, 10 * 256 - raw - 1025) == 1, "turns include overflow");
        Check(queue.GetTurnsLeft({10}, 10 * 256 - raw - 1026) == 2, "turns exclude salvage");
        Check(!queue.HasProductionProgress({item.kind, -1})
            && !queue.HasProductionProgress({item.kind, 22}), "out of range progress probe");
        Check(queue.GetTurnsLeft({item.kind, -1}, {10}, 256) == 0, "negative type index");
    }
    Check(queue.overflow_q8 == 1025 && queue.salvage_q8 == 10000, "queries preserve carried production");
}

void CheckRequiredProgress();

void CheckPercentSetters() {
    auto queue = Queue();
    queue.overflow_q8 = 17;
    queue.SetBuildingPercentComplete(0, 63, 50);
    queue.SetDistrictPercentComplete(2, 63, 120);
    Check(queue.buildings_q8[0] == 31 * 256, "building truncates before Q8 conversion");
    Check(queue.districts_q8[2] == 75 * 256, "district accepts percentages above 100");
    queue.SetBuildingPercentComplete(0, 63, -50);
    queue.SetDistrictPercentComplete(2, 1 << 30, 4);
    Check(queue.buildings_q8[0] == -31 * 256, "negative product truncates toward zero");
    Check(queue.districts_q8[2] == 0, "integer multiply wraps before divide");
    queue.SetBuildingPercentComplete(-1, 100, 100);
    queue.SetDistrictPercentComplete(3, 100, 100);
    Check(queue.buildings_q8.size() == 1 && queue.districts_q8.size() == 3 && queue.overflow_q8 == 17,
        "unknown types and percent changes preserve unrelated state");
}

void CheckDistrictModifiers() {
    auto queue = Queue();
    Check(queue.GetTotalDistrictBuildingModifier(2) == 256, "identity modifier");
    queue.AddDistrictBuildingModifier(GameCore::DistrictTypes(2), 10);
    queue.AddDistrictBuildingModifier(GameCore::DistrictTypes(1), 50);
    queue.AddDistrictBuildingModifier(GameCore::DistrictTypes(2), -10);
    queue.AddDistrictBuildingModifier(GameCore::DistrictTypes(2), 10);
    Check(queue.GetTotalDistrictBuildingModifier(2) == 280, "convert each signed percent separately");
    queue.RemoveDistrictBuildingModifier(GameCore::DistrictTypes(2), 50);
    Check(queue.district_building_modifiers.size() == 4, "removal matches both fields");
    queue.RemoveDistrictBuildingModifier(GameCore::DistrictTypes(2), 10);
    Check(queue.district_building_modifiers.size() == 3
            && queue.district_building_modifiers[0].district == 1
            && queue.district_building_modifiers[2].percent == 10,
        "remove first duplicate and retain order");
    Check(queue.GetTotalDistrictBuildingModifier(2) == 255, "opposite bonuses round down separately");
}

void CheckModifierOrder() {
    auto queue = Queue();
    queue.AddDistrictBuildingModifier(GameCore::DistrictTypes(2), 9);
    ProductionRules rules{.cost = 10, .multiplier_q8 = 301, .government_percent = 10,
        .unit_percent = 11, .district_percent = 11, .wonder_percent = 10,
        .prerequisite_district = 2, .wonder_q8 = 299, .non_wonder_q8 = 281,
        .river_q8 = 281, .natural_wonder_q8 = 311, .adjacent_city_river_q8 = 305};
    auto check = [&](ProductionItem item, int rate, int multiplier, int adjustment = 0) {
        auto copy = queue;
        copy.entries = {{item}};
        copy.overflow_q8 = 2560 - rate;
        Check(copy.GetTurnsLeft(item, rules, 543, adjustment) == 1, "exact estimated yield");
        --copy.overflow_q8;
        Check(copy.GetTurnsLeft(item, rules, 543, adjustment) == 2, "one raw unit below estimate");
        copy.ClearOverflow();
        Check(!copy.AddProgress(rules, 256), "one production below cost");
        Check(copy.GetCurrentBuildProgress() == multiplier, "combined update multiplier");
    };
    check(unit, 774, 363, 64);
    check(project, 797, 330, 64);
    check(building, 908, 468);
    rules.wonder = true;
    check(building, 1081, 608);
    rules.wonder = false;
    rules.multiplier_q8 = 299;
    rules.natural_wonder_q8 = 301;
    rules.adjacent_city_river_q8 = 278;
    check(district, 1077, 503, 311);
    rules = {.cost = 10, .natural_wonder_q8 = 128, .adjacent_city_river_q8 = 128};
    check(district, 543, 256);
    check(building, 543, 256);
    check(building, 678, 256, 64);
}

void CheckOverflow() {
    auto queue = Queue();
    queue.overflow_q8 = 10;
    Check(!queue.AddProgress({}, 500, 251, true) && queue.overflow_q8 == 261,
        "empty queue saves generic amount");
    Check(!queue.AddProgress({}, 500, 251, false) && queue.overflow_q8 == 261,
        "empty queue preserves overflow when disabled");
    Check(!queue.FinishProgress({}) && queue.overflow_q8 == 261, "empty finish is inert");
    queue.entries = {{unit}, {unit}, {project}};
    const ProductionRules doubled{.cost = 5, .type_hash = 123, .multiplier_q8 = 512};
    Check(!queue.AddProgress(doubled, 100), "partial progress");
    Check(queue.units_q8[0] == 722 && queue.overflow_q8 == 0, "old overflow scaled with new production");
    Check(queue.AddProgress(doubled, 300), "bonus reaches cost");
    Check(queue.entries.size() == 2 && queue.units_q8[0] == 0 && queue.overflow_q8 == 0,
        "bonus alone yields no overflow or second completion");
    Check(queue.GetPreviousProductionTypeHash() == 123, "completion records type hash");
    queue.overflow_q8 = 400;
    Check(queue.AddProgress(doubled, 1500, 1800, true) && queue.overflow_q8 == 220,
        "overflow excludes prior carry and uses lesser incoming amount");
    Check(queue.AddProgress({1, 456}, 512, 512, false), "overflow disabled on completed project");
    Check(queue.entries.empty() && queue.overflow_q8 == 0 && queue.projects_q8[0] == 0
        && queue.GetPreviousProductionTypeHash() == 456, "project completion");
    queue.entries = {{unit}};
    queue.units_q8[0] = 300;
    Check(queue.AddProgress({1}, 40, 35, true) && queue.overflow_q8 == 35,
        "already complete clamps remaining cost to zero");
}

void CheckQueueFront() {
    auto q = Queue();
    std::vector<ProductionItem> releases;
    std::vector<Simulation::QueueChange> reports;
    q.effects.release_reservation = [&](const auto& node) {
        Check(&node == q.Front(), "release must precede removal");
        releases.push_back(node.item);
    };
    q.effects.report = [&](auto change) { reports.push_back(change); };
    Check(!q.GetSize() && !q.GetAt(0) && !q.OnNewFrontEntry(), "empty queue");
    q.OnRemoveFrontEntry();
    q.Clear();
    q.entries = {{unit}, {building}, {district}, {project}};
    Check(q.GetSize() == 4 && q.GetAt(3)->item == project && !q.GetAt(4) && !q.GetAt(UINT32_MAX),
          "indexed order and unsigned bounds");
    q.JustPopFront();
    Check(q.pending_front && q.Front()->item == building && releases == std::vector{unit},
          "defer next order");
    q.OnRemoveFrontEntry();
    q.effects.uninitializing = true;
    Check(!q.DoNewFrontCheck() && q.pending_front && releases.size() == 1,
          "unstarted order never released and shutdown preserves pending flag");
    q.effects.uninitializing = false;
    std::vector<int> calls;
    q.effects.new_front[1] = [&] {
        Check(!q.pending_front, "new order is active inside callback");
        calls.push_back(1);
        q.JustPopFront();
        return false;
    };
    q.effects.new_front[2] = [&] { calls.push_back(2); return true; };
    Check(q.DoNewFrontCheck() && !q.pending_front && calls == std::vector{1, 2} &&
          releases == std::vector{unit, building} && reports == std::vector(2, Simulation::QueueChange::new_front),
          "rejected building starts district and reports at both levels");
    q.effects.new_front[3] = [&] { calls.push_back(3); return false; };
    q.PopFront();
    Check(calls.back() == 3 && reports.size() == 2 && !q.pending_front && releases.size() == 2,
          "district has no reservation and unchanged project has no report");
    q.projects_q8[0] = 1;
    q.OnRemoveFrontEntry();
    Check(releases.size() == 2, "fractional progress protects reservation");
    q.projects_q8[0] = 0;
    q.Clear();
    Check(!q.Front() && releases.back() == project && reports.back() == Simulation::QueueChange::cleared,
          "clear releases untouched project");
    q.Clear();
    Check(reports.size() == 3, "empty clear has no report");
    q.entries = {{unit}};
    q.effects.new_front[0] = [&] { calls.push_back(0); return true; };
    Check(q.OnNewFrontEntry() && calls.back() == 0 && !q.DoNewFrontCheck(), "unit dispatch");
    q.entries.clear();
    q.pending_front = true;
    Check(!q.DoNewFrontCheck() && !q.pending_front, "consume stale check even on empty queue");
}

void CheckProductionDecision() {
    auto q = Queue();
    Simulation::CityDecision city{9, false, true};
    Simulation::PlayerDecisions player{.player = 0, .human = true, .cities = {&city, 1}};
    GameCore::Reporting::Notification::Instance decision;
    int count = 0;
    q.effects.choose_production = [&] {
        ++count;
        decision.target.SetID(city.id);
        decision.InitializeDecision(Simulation::DecisionType::ChooseCityProduction, player);
    };
    q.effects.delayed_death = true;
    q.CheckProduction();
    q.effects.delayed_death = false;
    q.entries = {{unit}, {building}};
    q.CheckProduction();
    q.effects.new_front[1] = [&] {
        Check(!q.units_q8[0] && q.overflow_q8 == 20, "new front sees completed progress and carry");
        return true;
    };
    Check(q.AddProgress({1}, 276) && !count && !q.pending_front, "next order suppresses prompt");
    Check(q.AddProgress({1}, 256) && count == 1 && !decision.IsExpired(player),
          "last order prompts a production choice");
    q.entries = {{unit}};
    city.queue_empty = false;
    Check(decision.IsExpired(player), "new order expires production choice");
}

void CheckBuilds() {
    auto queue = Queue();
    queue.entries = {{building}};
    queue.buildings_q8[0] = 128;
    std::vector<std::uint32_t> kinds;
    int clears = 0;
    Simulation::BuildYields yields{[&](std::uint32_t kind) {
        Check(clears == 0 && queue.buildings_q8[0] == 128, "both queries precede reset");
        kinds.push_back(kind);
        return kind ? Simulation::GameAttribute{{512}, {50 * 256}}
                    : Simulation::GameAttribute{{256}, {100 * 256}};
    }, [&] {
        Check(kinds == std::vector<std::uint32_t>{0xd8a30267u, 0} &&
              queue.buildings_q8[0] == 128, "reset order");
        ++clears;
    }};
    Check(queue.DoBuilds({2}, yields) && clears == 1 && queue.overflow_q8 == 128,
          "generic modified yield caps overflow");
    queue.salvage_q8 = 4;
    kinds.clear();
    yields.calculate = [&](std::uint32_t kind) {
        Check(queue.salvage_q8 == 0 && queue.overflow_q8 == 132, "salvage precedes calculation");
        kinds.push_back(kind);
        return Simulation::GameAttribute{{kind ? 111 : 222}};
    };
    yields.clear_project = [&] { ++clears; };
    Check(!queue.DoTurnActivate({}, yields) && clears == 2 && queue.overflow_q8 == 354 &&
          kinds == std::vector<std::uint32_t>{0xffffffffu, 0}, "idle reset and generic yield");
    queue.salvage_q8 = 99;
    yields.clear_project = {};
    CheckThrows<std::invalid_argument>([&] { queue.DoTurnActivate({}, yields); }, "unbound reset");
    Check(queue.salvage_q8 == 99 && queue.overflow_q8 == 354, "rejected activation changed state");
}

void CheckSalvageAndFinish() {
    auto queue = Queue();
    queue.entries = {{unit}};
    const ProductionRules rules{.cost = 5, .multiplier_q8 = 128};
    Check(!queue.AddSalvageProgress(rules, 100, ProductionOwnerTurn::invalid)
        && queue.salvage_q8 == 0 && queue.units_q8[0] == 0, "missing owner");
    queue.AddSalvageProgress(rules, 300, ProductionOwnerTurn::inactive);
    queue.AddSalvageProgress(rules, 100, ProductionOwnerTurn::inactive);
    queue.AddSalvageProgress(rules, 200, ProductionOwnerTurn::active);
    Check(queue.salvage_q8 == 400 && queue.units_q8[0] == 100,
        "only active salvage updates production immediately");
    queue.overflow_q8 = 100;
    Check(!queue.DoTurnActivate(rules, 200, 10) && queue.units_q8[0] == 450
            && queue.overflow_q8 == 0 && queue.salvage_q8 == 0,
        "activation moves salvage into overflow before scaling");
    Check(!queue.FinishProgress(rules) && queue.units_q8[0] == 865,
        "finish submits remaining production through normal multipliers");
    Check(queue.FinishProgress({5}) && queue.entries.empty(), "finish with identity multiplier");
    queue.salvage_q8 = 257;
    queue.ClearOverflow();
    Check(queue.salvage_q8 == 257, "clearing overflow retains deferred salvage");
    queue.DoTurnActivate({}, 500, 200);
    Check(queue.salvage_q8 == 0 && queue.overflow_q8 == 457, "idle activation saves both sources");
    queue.overflow_q8 = std::numeric_limits<std::int32_t>::max();
    queue.AddProgress({}, 1);
    Check(queue.overflow_q8 == std::numeric_limits<std::int32_t>::min(), "Q8 addition wraps");
}

void CheckBuildingRecords() {
    auto queue = Queue();
    queue.construction_plots.resize(2, -1);
    queue.SetConstructionPlot(0, 65538);
    queue.SetConstructionPlot(1, 32768);
    queue.SetConstructionPlot(2, 12);
    Check(queue.GetConstructionPlot(0) == 2 && queue.GetConstructionPlot(1) == -32768
        && queue.GetConstructionPlot(-1) == -1 && queue.GetConstructionPlot(2) == -1,
        "construction plot bounds and signed storage");
    GameCore::City::Buildings buildings;
    buildings.entries.resize(3);
    buildings.SetBuildingLocation(0, 65538);
    buildings.SetBuildingLocation(1, 2);
    buildings.SetBuildingLocation(2, 32768);
    buildings.SetBuildingLocation(-1, 0);
    buildings.entries[1].pillaged = true;
    Check(buildings.HasBuilding(0) && buildings.HasBuilding(1) && !buildings.HasBuilding(2)
        && !buildings.HasBuilding(-1) && buildings.GetBuildingLocation(3) == -1
        && buildings.GetBuildingLocation(2) == -32768, "presence uses signed plot index");
    Check(buildings.IsPillaged(1) && !buildings.IsPillaged(-1) && !buildings.IsPillaged(3)
        && buildings.GetNumBuildingsAtLocation(2) == 2 && buildings.GetNumBuildingsAtLocation(-32768) == 0,
        "location count includes pillaged buildings and excludes absent ones");
    std::vector<Simulation::BuildingDefinition> catalog(3);
    catalog[0].rules.wonder = true;
    Check(buildings.GetNumBuildings({}) == 0 && buildings.GetNumBuildings(catalog) == 1 &&
          buildings.GetNumWonders(catalog) == 1, "ordinary count includes pillaged buildings but excludes wonders");
    catalog[0].rules.wonder = false;
    Check(buildings.GetNumBuildings(catalog) == 2, "two buildings can share a plot");
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    buildings.SetBuildingLocation(0, {-10000, 1}, map);
    buildings.SetBuildingLocation(0, {9, 26}, map);
    Check(buildings.GetBuildingLocation(0) == 2, "invalid and off-map coordinates preserve prior placement");
    buildings.SetBuildingLocation(0, {-1, 1}, map);
    Check(buildings.GetBuildingLocation(0) == 87, "coordinate placement wraps through the bound map");
    buildings.SetBuildingLocation(0, {2, 0}, map);
    buildings.SetEraCreatedToGameEra(1, 65534);
    Check(buildings.GetEraCreated(1) == -2, "signed era storage");

    Simulation::BuildingStats stats{{std::numeric_limits<std::int32_t>::max()}};
    stats.OnBuildingConstructed(-1, 3, true);
    stats.OnBuildingConstructed(0, -2, true);
    stats.OnBuildingConstructed(0, 0, false);
    Check(stats.GetNumBuildingsBuilt(0) == std::numeric_limits<std::int32_t>::max(),
        "construction signal guards");
    stats.OnBuildingConstructed(0, 0, true);
    Check(stats.GetNumBuildingsBuilt(0) == std::numeric_limits<std::int32_t>::min(),
        "plot zero accepted and count wraps");
    stats.OnBuildingConstructed(-2, 1, true);
    stats.OnBuildingConstructed(1, 1, true);
    Check(stats.GetNumBuildingsBuilt(-1) == 2 && stats.GetNumBuildingsBuilt(20) == 2,
        "out of range indices share a fallback count");
}

void CheckBuildingProgress() {
    using enum Simulation::BuildingEvent;
    using enum Simulation::ResourceOwnership;
    auto q = Queue();
    q.construction_plots = {-1};
    GameCore::City::Buildings buildings;
    buildings.entries.resize(1);
    Simulation::BuildingWork work;
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 2, .work = &work};
    Simulation::ProgressUpdateParameters update;
    Check(update.type.empty() && !update.amount_q8 && !update.progress_q8 && update.multiplier_q8 == 256,
          "initial progress parameters");
    const ProductionRules rules{.cost = 8, .multiplier_q8 = 128};
    Check(!q.CanIgnoreStrategicResourceRequirements() && q.GetCurrentProductionBuilding() == -1,
          "empty order and default requirements");
    q.entries = {{unit}, {{ProductionKind::building, -1}}, {building}};
    q.UpdateBuildingProgress(*q.Front(), rules, update, &completion);
    Check(q.GetSize() == 3 && q.GetCurrentProductionBuilding() == -1, "ignore non-building node");
    q.PopFront();
    q.UpdateBuildingProgress(*q.Front(), rules, update, &completion);
    Check(q.GetSize() == 1 && q.Front()->GetBuildingType() == 0 && q.GetCurrentProductionBuilding() == 0,
          "missing building type removes front");
    GameCore::Player::Resources stock{Simulation::Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 1, 50}}};
    stock.ChangeResourceAmount(0, Owned, 10);
    stock.ChangeReservedResourceAmount(0, 5);
    Simulation::BuildingStartCost costs[]{{1, 0, 5}, {0, -1, 7}, {0, 0, 2}, {0, 0, 3}};
    work.costs = costs;
    q.salvage_q8 = 32;
    CheckThrows<std::invalid_argument>([&] { q.DoTurnActivate(rules, 1, 1, &completion); },
                                       "missing building resource manager");
    Check(q.salvage_q8 == 32 && !q.buildings_q8[0], "invalid binding consumed salvage");
    q.salvage_q8 = 0;
    work.resources = &stock;
    work.center = 502;
    work.type = "fixture";
    std::vector<int> trace;
    work.resource_effects.amount_changed = [&](int resource, auto kind, int delta) {
        Check(!q.buildings_q8[0] && resource == 0 && kind == Owned &&
              stock.GetResourceAmount(0, Owned) == 5, "release reservation before charge and production");
        trace.push_back(delta);
    };
    work.resource_effects.consume_for_building = [&](int, int amount) { trace.push_back(amount); };
    work.place = [&](int i, int plot, bool is_new) {
        Check(q.GetConstructionPlot(i) == plot && plot == 502 && is_new && q.buildings_q8[0] == 256,
              "place after progress");
        trace.push_back(4);
    };
    work.update = [&](int, int plot, int percent) {
        Check(plot == 502 && percent == 25, "includes old overflow when reporting percent");
        trace.push_back(6);
    };
    work.report = [&](auto event, int index, int, int) {
        Check(!index, "building event index");
        trace.push_back(event == started ? 5 : event == progress ? 8 : 7);
    };
    q.overflow_q8 = 256;
    update.amount_q8 = 512;
    q.UpdateBuildingProgress(*q.Front(), rules, update, &completion);
    Check(trace == std::vector<int>{-2, 2, -3, 3, 4, 5, 8, 6, 7} && update.amount_q8 == 256 &&
          update.progress_q8 == 256 && update.type == "fixture" && update.multiplier_q8 == 128 &&
          stock.GetReservedResourceAmount(0) == 0 && stock.GetResourceAmount(0, Owned, false) == 5,
          "order of start costs, creation, rules and reporting");
    trace.clear();
    work.update = {};
    Check(q.AddProgress(rules, 3328, &completion) && trace == std::vector<int>{8, 7, 7} &&
          buildings.HasBuilding(0), "completion skips repeat costs and reports 100 percent then finished");
    q.entries = {{building}};
    q.SetIgnoreStrategicResourceRequirements(true);
    work.place = {};
    Check(q.CanIgnoreStrategicResourceRequirements() && !q.AddProgress(rules, 512, &completion) &&
          stock.GetResourceAmount(0, Owned, false) == 5, "ignore resource costs");
}

void CheckBuildingPlacement() {
    using enum Simulation::BuildingEvent;
    auto q = Queue();
    q.buildings_q8 = {0, 22, 33};
    q.construction_plots = {-1, 10, 10};
    q.entries = {{building}, {{ProductionKind::building, 2}}, {{ProductionKind::building, 2}}};
    GameCore::City::Buildings buildings;
    buildings.entries.resize(3);
    Simulation::BuildingWork work;
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 0, .work = &work};
    ProductionRules rules{.prerequisite_district = 4};
    Check(!q.PreCreateBuilding(0, -1, rules, completion), "missing prerequisite");
    const int districts[]{10, 11}, conflicts[]{1}, religious[]{0, 2};
    work.district_plots = districts;
    work.exclusive = conflicts;
    work.religious_buildings = religious;
    work.religious = true;
    Check(!q.PreCreateBuilding(0, 12, rules, completion) && !q.HasBuildingBeenPlaced(0) &&
          !q.HasBuildingBeenPlaced(-1) && !q.HasBuildingBeenPlaced(3), "wrong district plot");
    std::vector<Simulation::BuildingEvent> events;
    std::vector<int> removed_indices;
    q.effects.report_removed = [&](int i) { removed_indices.push_back(i); };
    work.report = [&](auto event, int, int, int) { events.push_back(event); };
    work.revealed = [](int plot) { return plot == 10; };
    work.wonder = [](int) { return 2; };
    int cleared = -1;
    work.clear_wonder = [&](int plot) { cleared = plot; };
    Check(q.PreCreateBuilding(0, -1, rules, completion) && q.HasBuildingBeenPlaced(0) &&
          q.GetConstructionPlot(0) == 10 && q.HasBuildingBeenPlaced(1) && !q.HasBuildingBeenPlaced(2) &&
          cleared == 10 && q.GetSize() == 1 && !q.buildings_q8[2] &&
          events == std::vector{removed, order_removed, order_removed, started, revealed} &&
          removed_indices == std::vector{1, 1}, "religious conflict overrides exclusion, rescan queue");
    work.shutting_down = true;
    events.clear();
    Check(!q.JustRemoveBuilding(1, work) && !q.HasBuildingBeenPlaced(1) && !q.buildings_q8[1] &&
          events.empty(), "unplaced queue order absent, suppress shutdown report");
    Check(q.JustRemoveBuilding(0, work) && q.GetSize() == 0, "remove the active building order");
    work.visibility_disabled = true;
    buildings.SetBuildingLocation(0, 10);
    events.clear();
    Check(q.PreCreateBuilding(0, 11, rules, completion) && q.GetConstructionPlot(0) == 11 &&
          events == std::vector{plot_progress}, "existing building emits zero progress");
    Simulation::BuildingWork prior{.religious = true};
    Simulation::BuildingCompletion previous{.buildings = buildings, .game_era = 0, .work = &prior};
    std::array<Simulation::BuildingDefinition, 3> rows{};
    rows[0].completion = &completion;
    rows[2].completion = &previous;
    Simulation::BuildingProduction catalog{rows};
    q.effects.buildings = &catalog;
    q.SetConstructionPlot(2, 10);
    work.religious_buildings = {};
    int cancelled = 0;
    prior.remove = [&](int index, int plot) {
        Check(index == 2 && plot == 10, "cancel incumbent at the requested site");
        ++cancelled;
    };
    Check(q.PreCreateBuilding(0, 10, rules, completion) && cancelled == 1 && q.GetConstructionPlot(2) == -1 &&
          q.GetConstructionPlot(0) == 10, "religious conflict and removal use the definition catalog");
}

void CheckBuildingCompletion() {
    auto queue = Queue();
    queue.construction_plots.resize(1, -1);
    GameCore::City::Buildings buildings;
    buildings.entries.resize(1);
    Simulation::BuildingStats stats{{0}};
    const ProductionRules rules{.cost = 5, .type_hash = 123};
    const std::array percents{0, 7, -4, 100};
    std::vector<std::pair<int, int>> grants;
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 3, .stats = &stats,
        .definition_cost = 65, .economic = Simulation::Economic{67}, .yield_percent = percents,
        .grant_yield = [&](int yield, int amount) {
            Check(!buildings.HasBuilding(0) && stats.GetNumBuildingsBuilt(0) == 0
                && queue.GetConstructionPlot(0) == 9, "grant precedes location, era and statistics");
            grants.emplace_back(yield, amount);
        }};
    completion.yield_fallback = -20;
    Check(completion.GetYieldPerBuildingComplete(1) == 7 && completion.GetYieldPerBuildingComplete(2) == -4 &&
          completion.GetYieldPerBuildingComplete(-1) == -20 && completion.GetYieldPerBuildingComplete(4) == -20,
          "building completion reads the signed city percentage or the shared fallback");
    Simulation::BuildProgressStatus status;
    Check(!status.cost && !status.progress_q8 && !status.finished, "initial progress status");
    status.cost = 11;
    status.progress_q8 = 23;
    status.finished = true;
    queue.entries = {{unit}};
    Check(!queue.CheckIfBuildingFinished(rules, status, &completion) && !status.finished
        && status.cost == 11 && status.progress_q8 == 23, "wrong kind resets only finished");
    queue.entries = {{{ProductionKind::building, 1}}};
    Check(!queue.CheckIfBuildingFinished(rules, status, &completion) && status.cost == 5
        && status.progress_q8 == 23, "missing definition stops before progress read");
    queue.entries = {{building}, {unit}};
    queue.buildings_q8[0] = 1279;
    Check(!queue.CheckIfBuildingFinished(rules, status, &completion) && status.progress_q8 == 1279
        && queue.entries.size() == 2 && queue.previous_type_hash == 0, "below threshold is inert");
    queue.buildings_q8[0] = 1281;
    Check(queue.CheckIfBuildingFinished(rules, status, &completion) && status.finished
        && status.progress_q8 == 1281 && queue.buildings_q8[0] == 0 && queue.previous_type_hash == 123
        && queue.entries.size() == 1 && queue.entries.front().item == unit && !buildings.HasBuilding(0)
        && grants.empty(), "absent plot completes order without creating a building");

    Check(!queue.PostCreateBuilding(0, -1, completion), "no plot to fall back to");
    queue.SetConstructionPlot(0, 9);
    Check(queue.PostCreateBuilding(0, -1, completion) && buildings.GetBuildingLocation(0) == 9
        && buildings.GetEraCreated(0) == 3 && queue.GetConstructionPlot(0) == -1
        && stats.GetNumBuildingsBuilt(0) == 1, "fallback plot and creation effects");
    Check(grants == std::vector<std::pair<int, int>>{{1, 770}, {3, 11008}},
        "positive percentages in definition order use whole 43 after speed adjustment");

    buildings.entries[0].pillaged = true;
    queue.entries = {{building}};
    queue.SetConstructionPlot(0, 10);
    completion.game_era = 4;
    Check(queue.FinishProgress(rules, &completion) && !buildings.IsPillaged(0)
        && buildings.GetBuildingLocation(0) == 9 && buildings.GetEraCreated(0) == 4
        && queue.GetConstructionPlot(0) == -1 && queue.buildings_q8[0] == 0
        && stats.GetNumBuildingsBuilt(0) == 1 && grants.size() == 2, "repair preserves location and count");

    queue.entries = {{building}};
    queue.salvage_q8 = 8;
    completion.grant_yield = {};
    CheckThrows<std::invalid_argument>([&] { queue.DoTurnActivate(rules, 1280, 1280, &completion); },
        "a positive bonus requires a yield sink");
    Check(queue.salvage_q8 == 8 && queue.overflow_q8 == 0 && queue.buildings_q8[0] == 0
        && queue.entries.size() == 1, "failed validation precedes salvage transfer");
}

struct TrainingFixture {
    GameCore::City::BuildQueue queue = Queue();
    std::array<Simulation::TrainingDefinition, 4> definitions{};
    Simulation::PlayerUnitProduction player;
    Simulation::City city{3, 17};
    GameCore::Player::Resources resources{Simulation::Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 50}}};
    Simulation::UnitTraining training{definitions, player, &city};

    TrainingFixture() {
        player.entries.resize(definitions.size());
        queue.unit_modifiers.resize(definitions.size());
        queue.effects.units = &training;
        training.resources = &resources;
    }
};

void CheckUnitModifiers() {
    TrainingFixture fixture;
    auto& [queue, definitions, player, city, resources, training] = fixture;
    auto& row = player.entries[0];
    row.extra_copies = 2;
    row.multiplier_q8 = 266;
    queue.ChangeExtraUnitCopy(0, -1);
    queue.ChangeExtraUnitCopy(-1, 5);
    queue.ChangeExtraUnitCopy(4, 2);
    Check(player.GetExtraUnitCopy(0) == 2 && queue.GetExtraUnitCopy(0) == 1 &&
          !queue.GetExtraUnitCopy(4) && !queue.GetExtraUnitCopy(-1), "bounded extra copies");
    queue.ChangeProductionModifier(GameCore::UnitTypes(0), 10);
    queue.ChangeProductionModifier(GameCore::UnitTypes(0), 10);
    Check(player.GetUnitProductionMultiplier(0) == 266 && queue.GetUnitProductionMultiplier(0) == 316,
          "city modifiers truncate separately before adding player multiplier");
    Check(queue.GetTurnsLeft(unit, {6}, 256) == 5, "unit estimate uses city and owner modifiers");
    const Simulation::Economic speed{50};
    auto& def = definitions[0];
    def.resource_cost = 1;
    Check(!player.RecomputeResourceCost(0, def, speed) && !queue.GetUnitResourceCost(0, 1) &&
          !queue.GetUnitResourceCost(-1, 0), "no strategic requirement or definition");
    def.strategic_resource = 0;
    Check(player.RecomputeResourceCost(0, def, speed) == 1, "positive base cost floors at one");
    def.resource_cost.reset();
    Check(!player.RecomputeResourceCost(0, def, speed) && queue.GetUnitResourceCost(0, 0) == 1,
          "missing expansion row clears player cost but city still charges one");
    def.resource_cost = 15;
    Check(player.RecomputeResourceCost(0, def, speed) == 7 && player.GetResourceCost(0, 1) == 14 &&
          player.GetResourceCost(0, 2) == 21 && player.GetResourceCost(0, 2, false) == 7 &&
          player.GetResourceCost(0, -1) == 7, "whole speed adjustment then formation");
    queue.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), 25);
    queue.ChangeStrategicResourceRequirementModifier(50);
    Check(queue.GetUnitResourceCost(0, 0) == 3 && queue.GetUnitResourceCost(0, 1) == 5 &&
          queue.GetUnitResourceCost(0, 2) == 8, "formation truncation then rounded city reduction");
    queue.ChangeStrategicResourceRequirementModifier(100);
    Check(queue.GetUnitResourceCost(0, 1) == 1, "minimum strategic cost");
}

void CheckTrainableUnits() {
    TrainingFixture f;
    auto& [queue, defs, player, city, resources, training] = f;
    const int bases[]{-1, 0, 2};
    defs[0].found_city = true;
    defs[1].trait = 12;
    defs[1].replaces = bases;
    defs[1].properties[0x029fc499] = false;
    defs[2].can_train = false;
    defs[3].properties[0x029fc499] = false;
    Simulation::TrainingTraits traits{Simulation::Initialization::major, false};
    training.SetCanEverTrain(traits);
    Check(player.build_units == std::vector<int>({-1, -1, -1, -1}) &&
          !training.CanEverTrain(-1) && !training.CanEverTrain(1), "founding, trait, can-train and level");
    traits.leaders = {{10}, {12}};
    training.SetCanEverTrain(traits);
    Check(player.build_units == std::vector<int>({1, 1, 1, -1}) && training.CanEverTrain(1) &&
          !training.CanEverTrain(0) && !training.CanEverTrain(2), "inherited trait and replacement order");
    player.free_passes = {2, 3};
    Check(player.FindFreePass(3) && !player.FindFreePass(1), "free pass lookup");
    training.SetCanEverTrain(traits);
    Check(player.build_units == std::vector<int>({1, 1, 2, 3}), "free pass supersedes earlier replacement");
    traits.leaders.clear();
    traits.level = Simulation::Initialization::barbarian;
    defs[1].allow_barbarians = true;
    training.SetCanEverTrain(traits);
    Check(training.CanEverTrain(1), "barbarian trait exception");
    traits.level = Simulation::Initialization::major;
    const int civilization[]{12};
    traits.civilization = civilization;
    player.free_passes = {1};
    training.SetCanEverTrain(traits);
    Check(player.build_units == std::vector<int>({-1, 1, -1, -1}), "free pass skips replacement writes");
    player.free_passes.clear();
    training.SetCanEverTrain(traits);
    Check(!player.IsBuildDisabled(-1) && !player.IsBuildDisabled(1) && queue.CanTrain(1, 0, false),
          "civilization trait unlocks the replacement");
    player.build_disabled = std::vector<bool>(defs.size());
    player.SetBuildDisabled(1, true);
    Check(player.IsBuildDisabled(1) && !queue.CanTrain(1, 0, false) && !queue.CanTrain(0, 0, false),
          "disabled and replaced types fail admission");
}

void CheckObsoleteUnits() {
    TrainingFixture f;
    auto& [queue, defs, player, city, resources, training] = f;
    auto& def = defs[0];
    def.mandatory_obsolete_tech = 1;
    def.mandatory_obsolete_civic = 2;
    def.obsolete_tech = 3;
    def.obsolete_civic = 4;
    std::vector<int> calls;
    int acquired = 0;
    training.has_tech = [&](int i) { calls.push_back(i); return acquired == i; };
    training.has_civic = [&](int i) { calls.push_back(-i); return acquired == i; };
    Check(!training.IsUnitObsolete(0) && calls == std::vector<int>({1, -2, 3, -4}), "obsolete reference order");
    for (acquired = 1; acquired <= 4; ++acquired) {
        calls.clear();
        Check(training.IsUnitObsolete(0) && static_cast<int>(calls.size()) == acquired &&
              !queue.CanTrain(0, 0, true), "each obsolete reference rejects and short circuits");
    }
    def = {};
    const int replacements[]{-1, 2, 3};
    defs[1].replaced_by = replacements;
    defs[2].technology = 6;
    defs[2].civic = 7;
    calls.clear();
    Check(training.HasAvailableReplacementForUnit(1) == -1 && calls == std::vector{6},
          "first trainable replacement ends search before later eligible row");
    acquired = 6;
    Check(training.HasAvailableReplacementForUnit(1) == -1 && calls.back() == -7, "replacement civic");
    player.build_units = {0, 1, -1, 3};
    Check(training.HasAvailableReplacementForUnit(1) == 3 &&
          training.HasAvailableReplacementForUnit(0) == -1, "skip untrainable and missing rows");
    const int upgrades[]{-1, 1, 3};
    def.upgrades = upgrades;
    defs[1].replaced_by = {};
    defs[1].technology = 8;
    defs[1].civic = 9;
    calls.clear();
    Check(!queue.CanTrain(0, 0, false) && calls == std::vector<int>({8, -9}),
          "query both prerequisites on first upgrade and reject for second upgrade");
    training.major = false;
    Check(queue.CanTrain(0, 0, false), "upgrade rule only suppresses major training");
}

void CheckFormationRules() {
    TrainingFixture f;
    auto& [q, defs, p, city, resources, training] = f;
    for (int i = 0; i < 4; ++i) {
        p.SetCorpsArmyUnlockCivic(i < 2, !(i & 1), 10 + i);
        p.SetCorpsArmyUnlockTech(i < 2, !(i & 1), 20 + i);
    }
    for (int i = 0; i < 4; ++i) {
        Check(p.GetCorpsArmyUnlockCivic(i < 2, !(i & 1)) == 10 + i &&
              p.GetCorpsArmyUnlockTech(i < 2, !(i & 1)) == 20 + i, "independent formation unlocks");
    }
    int civic = 10, tech = 20;
    std::vector<int> calls;
    training.has_civic = [&](int i) { calls.push_back(i); return i == civic; };
    training.has_tech = [&](int i) { calls.push_back(i); return i == tech; };
    Check(!training.CanFormMilitaryFormation(1, 1) && !training.CanFormMilitaryFormation(-1, 0) &&
          training.CanFormMilitaryFormation(0, 0) && calls.empty(), "domains and unranked queries");
    Check(training.CanFormMilitaryFormation(2, 1) && !training.CanFormMilitaryFormation(0, 1) &&
          calls == std::vector<int>({10, 20, 12}), "land corps and naval civic short circuit");
    civic = 13;
    Check(!training.CanFormMilitaryFormation(0, 2), "armada also needs technology");
    tech = 23;
    Check(training.CanFormMilitaryFormation(0, 2), "armada tech and civic");
    p.unlock_civics.fill(-1);
    p.unlock_techs.fill(-1);
    Simulation::FormationUnit unit{0, 2, 1, true, 0, true, false};
    const auto eligible = [&](int formation = 2) { return training.CanFormMilitaryFormation(2, formation, &unit); };
    Check(!eligible(1) && eligible(), "corps can join an army");
    unit.formation = 2;
    Check(!eligible(1) && !eligible() && eligible(0), "army cannot join another formation");
    unit.formation = -1;
    unit.combat = false;
    Check(!eligible(), "noncombat instance");
    unit.combat = true;
    unit.air_slots = 1;
    Check(!eligible(), "carrier");
    unit.air_slots = 0;
    unit.domain = 1;
    Check(!eligible(), "air unit");
    unit.domain = 2;
    defs[0].can_form_military_formation = false;
    Check(!eligible(), "expansion flag");
    defs[0].can_form_military_formation = true;
    defs[0].use_max_melee_trained_strength = true;
    Check(!eligible(), "maximum trained strength exception");
    defs[0].use_max_melee_trained_strength = false;
    unit.can_move = false;
    Check(!eligible(), "immobile unit");
    unit.can_move = true;
    unit.levied = true;
    Check(!eligible(), "levied unit");
    unit.levied = false;
    Check(eligible(1), "ordinary combat unit");
    defs[0].domain = 2;
    Check(q.CanTrain(0, -1, false) && !q.CanTrain(0, 1, false), "noncombat orders permit -1 and zero only");
    defs[0].combat = 1;
    Check(!q.CanTrain(0, 1, false), "forming in city requires positive discount");
    q.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), 1);
    Check(q.GetCorpsArmiesProductionDiscount(0) == 2 && q.CanTrain(0, 2, true), "positive Q8 unlock");
    training.army_command = false;
    Check(q.CanTrain(0, 1, false) && !q.CanTrain(0, 2, false), "independent command availability");
    defs[0].can_form_military_formation = false;
    Check(!q.CanTrain(0, 1, false) && q.CanTrain(0, 0, false), "formation flag leaves single units available");
}

void CheckTrainingEligibility() {
    TrainingFixture fixture;
    auto& [queue, definitions, player, city, resources, training] = fixture;
    const std::array first{-1, 1, 3};
    const std::array next{2};
    const std::array back{0};
    definitions[0].upgrades = first;
    definitions[1].upgrades = next;
    definitions[2].technology = 7;
    definitions[2].civic = 8;
    Check(training.GetNextUpgrade(definitions[0]) == 1 && training.GetNextUpgrade(1) == 2 &&
          training.GetNextUpgrade(-1) == -1 && training.GetNextUpgrade(2) == -1,
          "first valid upgrade reference and chain terminator");
    Check(!training.CheckForUnitUpgradeCycle(definitions[0]) &&
          training.GetAvailableUpgrade(definitions[0]) == 1 &&
          training.GetAvailableUpgrade(definitions[1]) == -1, "unmet requirements stop recursion");
    training.has_civic = [](int) -> bool { throw std::runtime_error("civic queried before tech"); };
    Check(!training.HasPrerequisites(definitions[2]), "technology short circuit");
    training.has_tech = [](int index) { return index == 7; };
    training.has_civic = [](int index) { return index == 8; };
    Check(training.HasPrerequisites(definitions[2]) && training.GetAvailableUpgrade(definitions[0]) == 2,
          "furthest reachable upgrade");
    definitions[2].upgrades = back;
    Check(training.CheckForUnitUpgradeCycle(definitions[0]) && training.GetAvailableUpgrade(definitions[0]) == 1,
          "cycle stops at immediate eligible target");
    training.build_unit = [](int index) { return index == 1 ? 3 : -1; };
    Check(training.GetNextUpgrade(0) == 3 && training.GetAvailableUpgrade(definitions[0]) == 3,
          "owner-specific replacement");
    auto& def = definitions[0];
    def.upgrades = {};
    def.domain = 2;
    def.combat = 1;
    queue.unit_modifiers[0].formation_discount_q8 = 1;
    def.major_only = true;
    training.major = false;
    Check(!queue.CanTrain(0, 0, true), "major-only unit");
    training.major = true;
    queue.effects.delayed_death = true;
    Check(!queue.CanTrain(0, 0, true), "dying city");
    queue.effects.delayed_death = false;
    def.prerequisite_population = 4;
    Check(!queue.CanTrain(0, 0, true), "minimum population");
    def.prerequisite_population = 2;
    def.population_cost = 3;
    training.settler_consume_pop = false;
    Check(!queue.CanTrain(0, 0, true), "population cost still constrains training");
    def.population_cost = 2;
    def.strategic_resource = 0;
    player.entries[0].resource_cost = 3;
    resources.Stock()[0].amounts = {8, 10, 0};
    resources.Stock()[0].reserved = 3;
    Check(queue.CanTrain(0, 1, true) && !queue.CanTrain(0, 1, false) && queue.CanTrain(0, 0, false),
          "queued check bypasses available owned stock and new order checks formation");
    queue.units_q8[0] = 1;
    Check(queue.CanTrain(0, 1, false), "fractional progress bypasses stock test");
}

void CheckUnitProgress() {
    using Event = Simulation::UnitProductionEvent;
    TrainingFixture fixture;
    auto& [q, definitions, player, city, resources, training] = fixture;
    definitions[0] = {.type = "A", .strategic_resource = 0, .domain = 2, .combat = 1};
    q.unit_modifiers[0].formation_discount_q8 = 1;
    player.entries[0].resource_cost = 3;
    auto& stock = resources.Stock()[0];
    stock.amounts[0] = 8;
    stock.reserved = 3;
    std::vector<Event> events;
    training.report = [&](Event event, int index, int formation) {
        Check(index == 0 && formation == 1, "unit report keeps formation");
        events.push_back(event);
    };
    q.entries = {{unit, 1}, {building}};
    training.resources = nullptr;
    q.salvage_q8 = 8;
    CheckThrows<std::invalid_argument>([&] { q.DoTurnActivate({2}, 256, 256); },
          "missing resources reject before activation");
    Check(q.salvage_q8 == 8 && !q.overflow_q8 && !q.units_q8[0] && events.empty(),
          "no salvage or progress changes on validation failure");
    training.resources = &resources;
    q.salvage_q8 = 0;
    Check(!q.OnNewFrontUnit() && q.pending_front && q.Front()->item == building &&
          stock.reserved == 3 && events == std::vector{Event::front},
          "insufficient stock rejects without releasing another reservation");
    q.PopFront();
    stock.amounts[0] = 9;
    q.previous_type_hash = 17;
    Check(q.AddFrontOrder({unit, 1}) && stock.reserved == 9 && !q.previous_type_hash,
          "reserve when inserting into empty queue");
    q.units_q8[0] = 1;
    q.RemoveReservedResources(q.Front());
    Check(stock.reserved == 9, "started order has no release");
    q.units_q8[0] = 0;
    q.Clear();
    Check(stock.reserved == 3, "active unit removal releases its reservation");
    q.entries = {{unit, 1}};
    Check(q.OnNewFrontUnit() && stock.reserved == 9, "exact available owned resources");
    stock.amounts[0] = 4;
    std::vector<int> order;
    training.resource_effects.amount_changed = [&](int id, auto ownership, int delta) {
        Check(id == 0 && ownership == Simulation::ResourceOwnership::Owned && delta == -6 &&
              stock.reserved == 3 && stock.amounts[0] == 0, "reservation then actual clamped charge");
        order.push_back(1);
    };
    training.consume_for_unit = [&](int id, int amount) {
        Check(id == 0 && amount == 6 && q.units_q8[0] == 0, "climate uses full cost before progress");
        order.push_back(2);
    };
    Simulation::ProgressUpdateParameters update;
    update.amount_q8 = 257;
    update.multiplier_q8 = 128;
    q.ChangeProductionModifier(GameCore::UnitTypes(0), 25);
    q.UpdateUnitProgress({building}, {}, update);
    Check(update.amount_q8 == 257 && order.empty(), "wrong kind leaves update intact");
    q.UpdateUnitProgress(*q.Front(), {.government_percent = 30, .unit_percent = 20}, update);
    Check(update.multiplier_q8 == 240 && update.amount_q8 == 240 && update.type == "A" &&
          update.progress_q8 == 240 && q.units_q8[0] == 240 && events.back() == Event::progress &&
          order == std::vector{1, 2}, "combine multipliers then scale");
    Check(!q.AddProgress({10}, 256) && q.units_q8[0] == 560 && order.size() == 2,
          "positive saved progress avoids recharge");
    q.units_q8[0] = 0;
    q.SetIgnoreStrategicResourceRequirements(true);
    q.AddProgress({10}, 256);
    q.units_q8[0] = 0;
    q.SetIgnoreStrategicResourceRequirements(false);
    training.major = false;
    q.AddProgress({10}, 256);
    Check(order.size() == 2 && stock.reserved == 3, "waiver and nonmajor skip charging");
    q.entries = {{{ProductionKind::unit, -1}}};
    q.UpdateUnitProgress(*q.Front(), {}, update);
    Check(!q.Front(), "invalid unit pops the order");
}

void CheckUnitUpgrade() {
    using Event = Simulation::UnitProductionEvent;
    TrainingFixture fixture;
    auto& [q, definitions, player, city, resources, training] = fixture;
    const std::array upgrades{1};
    definitions[0].upgrades = upgrades;
    definitions[1] = {.type = "B", .strategic_resource = 0, .domain = 2, .combat = 1};
    q.unit_modifiers[1].formation_discount_q8 = 1;
    player.entries[1] = {.multiplier_q8 = 384, .resource_cost = 2};
    auto& stock = resources.Stock()[0];
    stock.amounts[0] = 10;
    q.entries = {{unit, 2}};
    q.units_q8[0] = 500;
    q.units_q8[1] = 812;
    std::vector<std::array<int, 3>> checks;
    bool eligible = false;
    training.requirements = [&](int index, int formation, bool queued) {
        checks.push_back({index, formation, queued});
        return index == 1 && eligible;
    };
    Simulation::ProgressUpdateParameters update;
    update.amount_q8 = 8;
    q.UpdateUnitProgress(*q.Front(), {}, update);
    Check(update.amount_q8 == 12 && update.multiplier_q8 == 384 && !update.progress_q8 &&
          q.Front()->item == unit && q.units_q8[0] == 500 && q.units_q8[1] == 812,
          "rejected upgrade scales parameters but saves no progress");
    eligible = true;
    checks.clear();
    std::vector<Event> events;
    training.report = [&](Event event, int index, int formation) {
        Check(index == 1 && formation == 2, "replacement event");
        if (event == Event::front) {
            Check(q.units_q8[1] == (events.empty() ? 812 : 0), "front precedes transfer");
        }
        events.push_back(event);
    };
    training.rules_for = [](const auto& node) {
        Check(node.item.index == 1 && node.formation == 2, "completion re-reads front");
        return ProductionRules{2, 0x44};
    };
    q.overflow_q8 = 4;
    Check(q.AddProgress({2, 0x22}, 24) && q.units_q8[0] == -42 && q.units_q8[1] == 0 &&
          !q.Front() && q.previous_type_hash == 0x44 && q.overflow_q8 == 12 &&
          !stock.reserved && stock.amounts[0] == 4, "upgrade completes at new cost with old remainder");
    Check(checks == std::vector<std::array<int, 3>>{{1, 0, 0}, {1, 2, 1}} &&
          events == std::vector{Event::front, Event::progress, Event::finished}, "training and event order");
    q.entries = {{unit, 2}};
    q.units_q8[0] = 20;
    update = {};
    update.amount_q8 = 10;
    q.UpdateUnitProgress(*q.Front(), {}, update);
    Check(!q.Front() && q.units_q8[1] == 35 && q.units_q8[0] == -15 && stock.amounts[0] == 0 &&
          update.type == "B" && update.progress_q8 == 35,
          "failed formation reservation does not undo transfer or prevent charging");
    q.entries = {{unit}};
    definitions[0].upgrades = {};
    q.overflow_q8 = 2;
    Check(!q.AddProgress({1}, 9) && !q.Front() && q.units_q8[0] == -15 && !q.overflow_q8,
          "no candidate pops obsolete order without saving incoming production");
}

void CheckUnitCompletion() {
    using Event = Simulation::UnitProductionEvent;
    TrainingFixture fixture;
    auto& [q, definitions, player, city, resources, training] = fixture;
    Simulation::BuildProgressStatus status;
    status.cost = 13;
    status.progress_q8 = 29;
    status.finished = true;
    Check(!q.CheckIfBuildFinished({2}, status) && status.finished, "empty dispatch preserves status");
    q.entries = {{building}};
    Check(!q.CheckIfUnitFinished({2}, status) && !status.finished && status.cost == 13 &&
          status.progress_q8 == 29, "wrong kind clears only finished");
    for (const auto item : {building, district, project}) {
        q.entries = {{item}};
        Check(!q.CheckIfBuildFinished({1}, status) && !status.finished && status.cost == 1 &&
              status.progress_q8 == 0, "dispatch checks current non-unit front");
    }
    status.progress_q8 = 29;
    q.entries = {{{ProductionKind::unit, 4}}};
    Check(!q.CheckIfUnitFinished({2}, status) && status.cost == 2 && status.progress_q8 == 29,
          "absent definition preserves old progress");
    q.entries = {{unit, -1}, {building}};
    q.units_q8[0] = 511;
    Check(!q.CheckIfUnitFinished({2}, status) && status.progress_q8 == 511, "fraction below cost");
    definitions[0] = {.cost = 65, .formation_class = 1, .population_cost = 5};
    player.entries[0].extra_copies = 2;
    const std::array yields{3, 0, -2};
    const std::array population{1};
    training.economic = Simulation::Economic{67};
    training.yield_percent = yields;
    training.population_unit_created = population;
    std::vector<int> order;
    training.grant_yield = [&](int yield, int amount) {
        Check(yield == 0 && amount == 330, "whole speed-adjusted cost then percentage");
        order.push_back(1);
    };
    int attempts = 0;
    training.create_unit = [&](int index, int formation) -> std::optional<std::uint32_t> {
        Check(index == 0 && formation == 0 && q.Front()->item == unit && city.population == 3,
              "creation normalizes formation before population or removal");
        order.push_back(2);
        if (++attempts == 1) return std::nullopt;
        return 19;
    };
    training.game_signal = [&](auto id) {
        Check(id == 19, "game signal uses created unit");
        order.push_back(3);
        q.ChangeExtraUnitCopy(0, -1);
    };
    training.player_signal = [&](auto id) {
        Check(id == 19, "player signal uses created unit");
        order.push_back(4);
    };
    GameCore::City::Citizens citizens{.unassigned = 3};
    Simulation::PopulationEffects effects{.citizens = citizens};
    effects.workers.food_surplus_q8 = [] { return 0; };
    effects.signal = [&](const auto&, int delta) {
        Check(q.Front()->item == unit, "population change precedes removal");
        order.push_back(delta);
    };
    training.population_effects = &effects;
    training.report = [&](Event event, int index, int formation) {
        Check(event == Event::finished && index == 0 && formation == 0 && !status.finished &&
              q.pending_front && q.Front()->item == building && !q.units_q8[0] &&
              q.previous_type_hash == 123, "completion report sees new queue before finished flag");
        order.push_back(5);
    };
    q.units_q8[0] = 518;
    Check(q.CheckIfUnitFinished({2, 123}, status) && status.finished && status.progress_q8 == 518 &&
          city.population == 2 && order == std::vector{1, 2, 1, 2, 3, 4, -2, 1, 5},
          "per-copy yields, failed creation, dynamic copies and independent population changes");
    training.report = {};
    training.create_unit = {};
    training.settler_consume_pop = false;
    const std::array penalty{-1};
    training.population_unit_created = penalty;
    definitions[0].formation_class = 2;
    q.entries = {{unit}};
    q.units_q8[0] = 512;
    order.clear();
    Check(q.CheckIfBuildFinished({2}, status) && city.population == 2 && order.empty(),
          "excluded class, waived cost and population penalty below two");
    q.ChangeExtraUnitCopy(0, -2);
    definitions[0].formation_class = 0;
    q.entries = {{unit}};
    q.units_q8[0] = 512;
    Check(q.CheckIfBuildFinished({2}, status) && order.empty(), "negative extra count skips creation");
}

void CheckRecordedGranary() {
    GameCore::Player::Religion religion{0};
    GameCore::City::Instance city{{0, 65536}, religion};
    auto& queue = city.turn.queue;
    auto& buildings = city.buildings;
    queue.buildings_q8.resize(4);
    queue.construction_plots.resize(4, -1);
    buildings.entries.resize(4);
    buildings.SetBuildingLocation(1, 502);  // Palace
    Simulation::BuildingStats stats{{0, 1, 0, 0}};
    const int centers[]{502};
    Simulation::BuildingWork work{.center = 502, .district_plots = centers};
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 0, .stats = &stats, .work = &work};
    completion.definition_cost = 65;
    const ProductionRules granary{.type_hash = 0xd26a83b4u, .prerequisite_district = 0};
    std::array<Simulation::BuildingDefinition, 4> definitions{};
    definitions[3] = {.rules = granary, .completion = &completion, .technology = 0};
    Simulation::BuildingProduction production{definitions};
    GameCore::Configuration::Game::Instance config;
    config.eras = {{0x1234, 0}};
    config.start_eras = {{0x1234, -4000}};
    config.start_era = 0x1234;
    const int rates[]{0};
    const Simulation::BuildingCosts costs{config, rates};
    production.costs = &costs;
    bool pottery = false;
    production.has_tech = [&](int id) { return id == 0 && pottery; };
    queue.effects.buildings = &production;
    Simulation::ConstructionResults result;
    Check(!queue.CanConstruct(3, result) && result.technology == 0 && queue.CanConstruct(3, 502) &&
          !queue.CanConstruct(3, 502, true), "Granary wrapper passes before Pottery despite inner failure");
    Simulation::CityBuildOperation build;
    Simulation::BuildRequest request;
    build.MakeBuilding(3, request);
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, city.key.owner};
    Check(queue.CanProduce(manager, granary.type_hash, false, 502) &&
          !queue.CanProduce(manager, request, true), "Granary public admission through the operation manager");
    Check(build.CanStart(queue, request) && !build.Start(queue, request) && !queue.Front() &&
          queue.GetConstructionPlot(3) == -1, "synthetic pre-Pottery front rejection");
    pottery = true;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    Simulation::CityOperations::Cache cache{manager, map, queue};
    cache.player.SetTurnActive(true);
    cache.find = [&](auto id) { return id == city.key.id ? &queue : nullptr; };
    int updates = 0;
    cache.update_blocking = [&](int owner) { Check(owner == 0, "Granary owner"); ++updates; };
    cache.broadcast = [&](const auto& message) { message.Execute(cache); };
    Simulation::CityOperations::RequestCityOperation(cache, city.key.owner, city.key.id,
        Simulation::CityBuildOperation::hash, {{0xb5361112, {3, granary.type_hash}}});
    Check(queue.CanConstruct(3, result) && result.technology == -1 && queue.CanConstruct(3, 502) &&
          updates == 1 && city.queue.GetSize() == 1 && !queue.GetCurrentBuildProgress() &&
          queue.GetConstructionPlot(3) == 502, "Granary selection after Pottery");
    Check(queue.GetBuildingProductionCost(3) == 65 && queue.GetCurrentBuildProgressRequired() == 65 &&
          queue.NumEntries(granary.type_hash) == 1, "Granary derives its cost from the definition");
    Check(!queue.AddProgress(granary, 16639, &completion) && !buildings.HasBuilding(3)
        && queue.GetConstructionPlot(3) == 502, "Granary before activation");
    Check(queue.GetProgress(granary.type_hash) == 64 && queue.GetPercentComplete(granary.type_hash) == 99,
          "Granary remaining fraction before activation");
    Check(queue.DoTurnActivate(granary, 1024, 1024, &completion) && queue.entries.empty()
        && queue.GetConstructionPlot(3) == -1 && queue.previous_type_hash == granary.type_hash
        && queue.buildings_q8[3] == 0 && queue.overflow_q8 == 1023, "Granary queue after activation");
    Check(buildings.GetBuildingLocation(3) == 502 && buildings.GetEraCreated(3) == 0
        && !buildings.IsPillaged(3) && buildings.GetNumBuildingsAtLocation(502) == 2
        && stats.GetNumBuildingsBuilt(3) == 1, "Granary building and global count");
}

namespace py = Simulation::PlotYield;

struct DistrictFixture {
    GameCore::City::BuildQueue q = Queue();
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields world{map, defs};
    std::array<Simulation::ZoningDefinition, 3> types{};
    GameCore::Player::Districts player{types, {10, 12, 63}};
    py::DistrictState state{0};
    Simulation::DistrictWork instance{state, 503};
    GameCore::City::Districts work{player, world, {&instance}, 502, 25};

    DistrictFixture() {
        types[0] = {.type = "fixture", .hash = 123, .cost = 10};
        q.effects.districts = &work;
        q.entries = {{district, 0, 503}};
        q.district_multipliers_q8.assign(3, 256);
        q.zoning_plots.assign(3, -1);
    }
};

void CheckComponentConstruction() {
    DistrictFixture city;
    py::DistrictState second{0}, other{1};
    Simulation::DistrictWork harbor{second, 504}, different{other, 505};
    city.work.districts = {nullptr, &different, &city.instance, nullptr, &harbor};
    Check(city.work.GetNext(0, 0) == &city.instance && city.work.GetNext(0, 1) == &harbor &&
          !city.work.GetNext(0, 2) && !city.work.GetNext(1, UINT32_MAX),
          "exact district type and zero-based ordinal in resolved city order");

    const auto buildings = GameCore::City::Buildings::Construct();
    Check(!buildings.parent && buildings.entries.empty() && buildings.names.empty(),
          "empty buildings before definition initialization");
    GameCore::Player::Instance owner{};
    auto roster = GameCore::Player::Districts::Construct(&owner);
    Check(&roster.EditPlayer() == &owner && !roster.GetCount() && !roster.slot_capacity &&
          roster.free_slots.empty() && !roster.free_buildings && !roster.non_specialty_envoys &&
          roster.costs.empty() && roster.CreationUnits().empty() && roster.CreationYields().empty() &&
          roster.AbilityGrants().empty() && roster.UnlockTechs().empty() && roster.UnlockCivics().empty(),
          "district owner and empty modifier lists");
    Simulation::ProjectDefinition rows[2]{};
    rows[0].present = false;
    const Simulation::ProjectDefinitions projects(rows), empty({});
    Check(projects.GetCount() == 2 && projects.size() == 2 && !empty.GetCount() && !empty.size(),
          "project counts include missing rows");
}

void CheckDistrictIteration() {
    DistrictFixture f;
    py::DistrictState other{1}, last{0}, skipped{0};
    Simulation::DistrictWork a{other, 504}, b{last, 505}, c{skipped, 506};
    f.work.districts = {nullptr, &a, &c, &f.instance, &b};
    std::vector<const Simulation::DistrictWork*> seen;
    const auto accept = [&](const Simulation::DistrictWork* d) {
        seen.push_back(d);
        return d != &c;
    };
    Check(f.work.EditNext(accept, 1) == &f.instance && seen == decltype(seen){&a, &c, &f.instance},
          "untyped iteration skips holes and rejected entries and stops on the requested match");
    seen.clear();
    Check(f.work.EditNext(0, accept, 1) == &b && seen == decltype(seen){&c, &f.instance, &b},
          "type filter precedes predicate and ordinal");
    Check(!f.work.EditNext(accept, UINT32_MAX) && !f.work.EditNext(1, accept, 1),
          "exhausted editable district searches");
    seen.clear();
    Check(f.work.size() == 5 && f.work.GetNext(accept, 1) == &f.instance &&
          seen == decltype(seen){&a, &c, &f.instance} && !f.work.GetNext(accept, UINT32_MAX),
          "read-only search counts accepted districts and never passes null to the predicate");
    Check(f.work.EditNext(0, 0) == &c && f.work.EditNext(0, 2) == &b &&
          !f.work.EditNext(0, 3) && !f.work.EditNext(123, 0), "editable lookup uses exact type, not hash");
    const auto contaminated = f.work.GetMatchContaminated();
    const auto occupied = f.work.GetMatchOccupiedByEnemy();
    f.work.fallout_turns = [](int plot) { return plot == 505 ? 1 : 0; };
    f.work.occupied_by_enemy = [](int plot, bool military) { return military && plot == 506; };
    Check(!contaminated(nullptr) && !occupied(nullptr) && f.work.GetNext(contaminated, 0) == &b &&
          f.work.GetNext(occupied, 0) == &c && !f.work.GetNext(occupied, 1),
          "predicates read current plot hazards even for repeated district types");

    auto& owner = f.player;
    const auto& view = owner;
    Check(owner.Begin() == owner.End() && view.begin() == view.end() &&
          owner.FindCityConstructing(0) == UINT32_MAX, "empty district roster");
    c.SetCityID(0x80000001);
    b.SetCityID(77);
    f.state.complete = true;
    Check(owner.AddAt(0x10009, b) && owner.AddAt(0x70003, c) && owner.AddAt(1, a) &&
          owner.AddAt(2, f.instance), "populate noncontiguous player slots");
    Check(owner.Begin()->second == &a && std::prev(owner.End())->second == &b &&
          view.begin()->second == &a && std::prev(view.end())->second == &b &&
          owner.FindCityConstructing(0) == 0x80000001 && owner.FindCityConstructing(123) == UINT32_MAX,
          "first incomplete exact type in slot order preserves unsigned city ID");
    skipped.complete = true;
    Check(owner.FindCityConstructing(0) == 77 && owner.Remove(b.id) &&
          owner.FindCityConstructing(0) == UINT32_MAX, "completion and removal update construction search");
}

void CheckTagConstruction() {
    using Tags = GameCore::Tag::Repository;
    const Tags::TypeRow types[]{{"A", 100, "X"}, {"B", 2, "Y"}, {"C", 100, "Z"}};
    const std::string vocabularies[]{"ONE", "TWO"};
    const Tags::TagRow tags[]{{nullptr, "ONE"}, {"ALPHA", "TWO"}, {"BAD", "NONE"},
                              {"BETA", "ONE"}, {"Z", nullptr}};
    const Tags::Link links[]{{"C", "ALPHA"}, {"B", "BAD"}, {nullptr, "BETA"}, {"A", "BETA"},
                             {"D", "ALPHA"}, {"A", nullptr}, {"A", "ALPHA"}, {"A", "BETA"}};
    const auto repo = Tags::Construct(types, vocabularies, tags, links);
    using Pairs = std::vector<Tags::Pair>;
    Check(repo.type_names == std::vector<std::string>{"A", "B", "C"} && repo.type_details[2].kind == "Z" &&
          repo.hash_types == Pairs{{2, 1}, {100, 0}, {100, 2}} && repo.vocabularies[1] == "TWO" &&
          repo.tag_names == std::vector<std::string>{"ALPHA", "BETA"} &&
          repo.tag_vocabularies == std::vector<Tags::Id>{1, 0}, "type hashes and resolved vocabularies");
    Check(repo.type_tags == Pairs{{0, 0}, {0, 1}, {0, 1}, {2, 0}} &&
          repo.tag_types == Pairs{{0, 0}, {0, 2}, {1, 0}, {1, 0}} && repo.HasTag("A", "BETA") &&
          !repo.HasTag("B", "BAD"), "sorted forward and reverse links retain duplicates and skip misses");
    Check(Tags::Construct({}, {}, {}, {}).type_tags.empty(), "empty query results");
}

void CheckTagQueries() {
    using Tags = GameCore::Tag::Repository;
    using Ids = std::vector<Tags::Id>;
    const Tags::TypeRow types[]{{"A", UINT32_MAX, "UNIT"}, {"B", 7, "UNIT_AIR"},
                                {"C", 3, "UNIT"}, {"D", 7, "OTHER"}};
    const std::string vocabularies[]{"EMPTY", "FIRST", "SECOND"};
    const Tags::TagRow tags[]{{"ALPHA", "SECOND"}, {"BETA", "FIRST"}, {"GAMMA", "SECOND"}};
    const Tags::Link links[]{{"C", "ALPHA"}, {"B", "GAMMA"}, {"B", "ALPHA"},
                             {"A", "ALPHA"}, {"B", "ALPHA"}};
    auto repo = Tags::Construct(types, vocabularies, tags, links);
    {
        auto copy = repo;
        Tags::Id index = 42;
        Check(copy.GetTypeIndex("B", index) && index == 1 &&
              !copy.GetTypeIndex("BB", index) && index == 1 &&
              copy.GetTypeIndex(7u, index) && index == 1 &&
              !copy.GetTypeIndex(8u, index) && index == 1, "first match and interior misses");
        const auto forward = copy.GetTypeTagRange(index);
        Check(forward.size() == 3 && forward.data() == copy.type_tags.data() + 1 &&
              copy.GetTypeTagRange(3).empty(), "forward bounds include duplicate links");
    }
    // Dropping a populated copy leaves both indexes of the original alive.
    const auto range = repo.GetTagTypeRange(0);
    const auto gap = repo.GetTagTypeRange(1);
    Check(range.data() == repo.tag_types.data() && range.size() == 4 &&
          gap.empty() && gap.data() == range.data() + 4 && repo.GetTagTypeRange(UINT32_MAX).empty(),
          "reverse ranges retain the insertion position for a tag without links");
    Check(repo.GetTaggedTypes(0u) == Ids{UINT32_MAX, 7, 7, 3} &&
          repo.GetTaggedTypes("GAMMA") == Ids{7} && repo.GetTaggedTypes("BETA").empty() &&
          repo.GetTaggedTypes("alpha").empty(), "type hashes follow link order including duplicates");
    Check(repo.GetTaggedTypesByKind(0u, "UNIT") == Ids{UINT32_MAX, 3} &&
          repo.GetTaggedTypesByKind("ALPHA", "UNIT_AIR") == Ids{7, 7} &&
          repo.GetTaggedTypesByKind("ALPHA", "unit").empty() &&
          repo.GetTaggedTypesByKind("UNKNOWN", "UNIT").empty(), "kind must match exactly");
    Check(repo.GetTypeTags(7u) == Ids{0, 0, 2} && repo.GetTypeTags("B") == Ids{0, 0, 2} &&
          repo.GetTypeTags("D").empty() && repo.GetTypeTags("UNKNOWN").empty() &&
          repo.GetTypeTags(8u).empty(), "hash collisions select the first type and retain repeated tags");
    Check(repo.GetTagName(1) == repo.tag_names[1].c_str() && !repo.GetTagName(3) &&
          repo.GetTagVocabulary("ALPHA") == repo.vocabularies[2].c_str() &&
          repo.GetTagVocabulary(1u) == repo.vocabularies[1].c_str() &&
          !repo.GetTagVocabulary(UINT32_MAX) && !repo.GetTagVocabulary("UNKNOWN"),
          "tag and vocabulary pointers refer to repository strings");
    Check(repo.GetVocabularyTags("SECOND") == Ids{0, 2} && repo.GetVocabularyTags("FIRST") == Ids{1} &&
          repo.GetVocabularyTags("EMPTY").empty() && repo.GetVocabularyTags("second").empty(),
          "vocabulary scans include tags without linked types");
    repo.tag_vocabularies[1] = UINT32_MAX;
    Check(!repo.GetTagVocabulary("BETA"), "vocabulary sentinel produces a null pointer");
}

void CheckQueueText() {
    Simulation::BuildParameters parameters;
    parameters.item = {ProductionKind::district, 2};
    parameters.other_types = {-1, 3, 9, 4};
    parameters.flags = -8;
    parameters.modifiers = UINT32_MAX;
    std::vector<ProductionKind> calls;
    const auto name = [&](ProductionKind kind, int id) {
        calls.push_back(kind);
        return "T" + std::to_string(id);
    };
    const std::string details = "unit type: -1 (T-1), district type: 2 (T2), building type: 3 (T3), "
                                "project type: 4 (T4), mil-formation type: -1, uiModifiers: 4294967295";
    Check(parameters.toString(name) == details && calls == std::vector<ProductionKind>{
              ProductionKind::unit, ProductionKind::district, ProductionKind::building, ProductionKind::project},
          "build parameter names in native order");
    const GameCore::City::BuildQueueNode& node = parameters;
    Check(node.toString(name) == "production type: 2, flags: -8" + details,
          "queue prefix is adjacent to the parameter text");
}

void CheckBuildingDefense() {
    using enum Simulation::BuildingEvent;
    DistrictFixture f;
    auto& q = f.q;
    GameCore::City::Buildings buildings{{{}, {}}};
    Simulation::BuildingStats stats{{0, 0}};
    Simulation::BuildingWork work{.center = 503};
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 2, .stats = &stats, .work = &work};
    std::array<Simulation::BuildingDefinition, 2> rows{};
    for (auto& row : rows) {
        row.rules = {5, 57};
        row.completion = &completion;
        row.outer_defense_strength = 2;
        row.outer_defense_hp = 100;
    }
    Simulation::BuildingProduction catalog{rows};
    q.effects.buildings = &catalog;
    q.buildings_q8 = {1281, 0};
    q.construction_plots = {503, -1};
    q.entries = {{building}};
    GameCore::District::Combat attacks{100};
    Simulation::TurnDistrict live{42, attacks.damage, attacks.outer_damage};
    f.instance.combat = &live;
    const std::optional<int> hp[]{100, 100};
    GameCore::City::Combat combat;
    combat.attacks_per_turn = 2;
    Simulation::CityDefenses defense{.max_ranged_strength_trained = 15, .building_hit_points = hp};
    defense.find_district = [&](std::uint32_t id) { return id == 42 ? &attacks : nullptr; };
    catalog.defenses = &defense;
    catalog.combat = &combat;
    catalog.city_id = 101;
    std::vector<int> log;
    catalog.culture_bomb_trigger = [](int) { return std::optional{false}; };
    catalog.culture_bomb = [&](int plot, bool flag) {
        Check(!flag && plot == 503 && !q.Front() && q.previous_type_hash == 57 &&
              buildings.GetEraCreated(0) == 2 && q.GetConstructionPlot(0) == -1, "post-placement city rules");
        log.push_back(1);
    };
    work.report = [&](auto event, int index, int plot, int value) {
        Check(!index && q.buildings_q8[0] == 1281 && !stats.GetNumBuildings(0), "signal before progress reset");
        if (event == plot_progress && plot == 503 && value == 100) log.push_back(2);
        else if (event == revealed && plot == 503 && value == 3) log.push_back(5);
        else if (event == finished && plot == -1 && value == 1) log.push_back(6);
        else throw std::runtime_error("unexpected wall event");
    };
    f.work.update_appeal = [&](int plot) {
        Check(plot == 503 && !attacks.attacks_remaining, "appeal before restoration");
        log.push_back(3);
    };
    work.revealed = [&](int) {
        Check(attacks.attacks_remaining == 2, "restored attacks before visibility");
        log.push_back(4);
        return 3;
    };
    work.game_constructed = [&](int, int plot, bool constructed) {
        Check(constructed && plot == 503 && stats.GetNumBuildings(0) == 1, "game signal on stored location");
        log.push_back(7);
    };
    work.player_constructed = [&](int index, unsigned city) {
        Check(!index && city == 101, "player signal includes city");
        log.push_back(8);
    };
    Simulation::BuildProgressStatus status;
    Check(q.CheckIfBuildingFinished(q.Front(), rows[0].rules, status) && status.finished &&
          status.progress_q8 == 1281 && !q.buildings_q8[0] && log == std::vector{1,2,3,4,5,6,7,8},
          "wall completion order and bound catalog lookup");
    work = {.center = 503};
    catalog.culture_bomb_trigger = {};
    f.work.update_appeal = {};
    attacks.attacks_remaining = 0;
    Check(q.CreateBuilding(1, -1, 100, false, false) && !attacks.attacks_remaining,
          "upgrading an attack-capable district does not restore spent attacks");
    buildings.SetBuildingLocation(1, -1);
    attacks.outer_damage = 100;
    rows[1].outer_defense_strength = 0;
    Check(q.PostCreateBuilding(1, 503, completion) && !attacks.attacks_remaining,
          "zero defense strength skips the newly enabled attack");
    buildings.SetBuildingLocation(1, -1);
    rows[1].outer_defense_strength = 1;
    Check(q.PostCreateBuilding(1, 503, completion) && attacks.attacks_remaining == 2,
          "upgrade restores attacks when old outer defense was exhausted");
    // The node supplies the type and progress index. The front supplies the cost and is popped.
    q.entries = {{building}, {{ProductionKind::building, 1}}};
    q.buildings_q8[1] = 1279;
    rows[1].rules = {99, 67};
    Check(!q.CheckIfBuildingFinished(&q.entries.back(), rows[0].rules, status) &&
          status.progress_q8 == 1279 && status.cost == 5, "distinct node and front");
    q.buildings_q8[1] = 1280;
    buildings.entries[1].pillaged = true;
    const int yields[]{25};
    completion.yield_percent = yields;
    completion.game_era = 4;
    q.SetConstructionPlot(1, 502);
    Simulation::PillageEffects damage{f.map};
    q.effects.pillage = &damage;
    int repaired = 0;
    damage.building_changed = [&](int index, bool value) {
        Check(index == 1 && !value && q.GetConstructionPlot(1) == 502 && q.previous_type_hash == 67 &&
              buildings.GetEraCreated(1) == 2 && q.buildings_q8[1] == 99 * 256, "repair cost precedes era write");
        ++repaired;
    };
    Check(q.CheckIfBuildingFinished(&q.entries.back(), rows[0].rules, status) &&
          q.Front()->GetBuildingType() == 1 && !q.buildings_q8[1] && repaired == 1 &&
          buildings.GetEraCreated(1) == 4 && buildings.GetBuildingLocation(1) == 503 &&
          !buildings.IsPillaged(1) && q.GetConstructionPlot(1) == -1 && stats.GetNumBuildings(1) == 3,
          "repair without a creation yield sink preserves location and statistics");
    q.buildings_q8.resize(3);
    GameCore::City::BuildQueueNode unknown{{ProductionKind::building, 2}};
    status.progress_q8 = 72;
    Check(!q.CheckIfBuildingFinished(&unknown, rows[1].rules, status) && status.progress_q8 == 72 &&
          status.cost == 99 && !status.finished, "catalog bounds checked before progress vector");
}

struct QueryFixture : DistrictFixture {
    Simulation::BuildingDefinition building_row;
    Simulation::BuildingProduction buildings{{&building_row, 1}};
    Simulation::TrainingDefinition unit_row;
    Simulation::PlayerUnitProduction owner;
    Simulation::UnitTraining units{{&unit_row, 1}, owner, nullptr};
    Simulation::ProjectDefinition project_row;
    Simulation::ProjectStats stats{{0}};
    Simulation::ProjectProduction projects{{&project_row, 1}, stats};

    QueryFixture() {
        building_row.rules = {.cost = 20, .type_hash = 0x800};
        unit_row.hash = 0x801;
        owner.entries = {{.cost = 12}};
        types[0].hash = 0x802;
        project_row.hash = 0x803;
        project_row.cost = 18;
        q.effects.buildings = &buildings;
        q.effects.units = &units;
        q.effects.projects = &projects;
        q.unit_modifiers.resize(1);
        q.project_multipliers_q8 = {256};
        q.entries = {{building}, {unit, 1}, {unit, 2}, {district}, {project}};
        q.buildings_q8[0] = 3 * 256;
        q.units_q8[0] = 1;
        q.districts_q8[0] = -1;
        q.projects_q8[0] = 2 * 256;
        q.overflow_q8 = 256;
    }
};

void CheckProductionLists() {
    QueryFixture f;
    auto& q = f.q;
    q.units_q8 = {INT32_MIN, INT32_MAX};
    q.buildings_q8 = {511, -257, 256};
    q.projects_q8 = {-255, 0, 255, 512};
    q.construction_plots = {-1, INT16_MAX, INT16_MIN, 503};
    q.overflow_q8 = INT32_MAX;
    q.salvage_q8 = 256;
    const auto orders = q.entries;
    q.RestoreVisibility();
    Check(q.entries == orders && q.GetUnitListSize() == 2 && q.GetBuildingListSize() == 3 &&
          q.GetDistrictListSize() == 3 && q.GetProjectListSize() == 4 &&
          q.GetConstructionLocationListSize() == 4, "catalog lengths are independent of active orders");
    std::array<short, 5> locations{9, 9, 9, 9, 9};
    Check(q.GetConstructionLocationList(nullptr, 1) == 4 &&
          q.GetConstructionLocationList(locations.data(), 0) == 0 && locations.front() == 9 &&
          q.GetConstructionLocationList(locations.data(), 2) == 2 &&
          locations == std::array<short, 5>{-1, INT16_MAX, 9, 9, 9} &&
          q.GetConstructionLocationList(locations.data(), UINT32_MAX) == 4 &&
          locations == std::array<short, 5>{-1, INT16_MAX, INT16_MIN, 503, 9},
          "construction locations preserve signed bits, copied counts and unused tail");

    const auto check = [&](auto query, std::array<int, 5> expected, unsigned capacity = UINT32_MAX) {
        std::array<int, 5> result{99, 99, 99, 99, 99};
        (q.*query)(result.data(), capacity);
        Check(result == expected, "bounded production list values and untouched tail");
    };
    check(&GameCore::City::BuildQueue::GetUnitsProgress, {-8388608, 8388607, 99, 99, 99});
    check(&GameCore::City::BuildQueue::GetBuildingsProgress, {1, -2, 99, 99, 99}, 2);
    check(&GameCore::City::BuildQueue::GetDistrictsProgress, {-1, 0, 0, 99, 99});
    check(&GameCore::City::BuildQueue::GetProjectsProgress, {-1, 0, 0, 2, 99});
    f.owner.SetFavoredProductionYield(Simulation::PurchaseYield::production);
    f.owner.ChangeFavoredProductionYieldModifier(50);
    q.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), 25);
    check(&GameCore::City::BuildQueue::GetUnitsCost, {6, 0, 99, 99, 99});
    check(&GameCore::City::BuildQueue::GetUnitsCorpsCost, {18, -1, 99, 99, 99});
    check(&GameCore::City::BuildQueue::GetUnitsArmyCost, {27, -1, 99, 99, 99});
    q.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(0), -25);
    f.owner.entries[0].cost = INT32_MAX;
    check(&GameCore::City::BuildQueue::GetUnitsCorpsCost, {-2, -1, 99, 99, 99});
    check(&GameCore::City::BuildQueue::GetUnitsArmyCost, {INT32_MAX - 2, -1, 99, 99, 99});
    f.instance.SetCost(37);
    check(&GameCore::City::BuildQueue::GetDistrictsCost, {37, 12, 63, 99, 99});
    check(&GameCore::City::BuildQueue::GetProjectsCost, {18, -1, -1, -1, 99});
    Check(q.overflow_q8 == INT32_MAX && q.salvage_q8 == 256 && q.entries == orders,
          "list queries leave progress carry and orders intact");

    GameCore::City::BuildQueue detached;
    detached.Reset({1, 1, 1, 1, 0});
    for (auto query : {&GameCore::City::BuildQueue::GetUnitsProgress, &GameCore::City::BuildQueue::GetUnitsCost,
            &GameCore::City::BuildQueue::GetUnitsCorpsCost, &GameCore::City::BuildQueue::GetUnitsArmyCost,
            &GameCore::City::BuildQueue::GetBuildingsProgress, &GameCore::City::BuildQueue::GetBuildingsCost,
            &GameCore::City::BuildQueue::GetDistrictsProgress, &GameCore::City::BuildQueue::GetDistrictsCost,
            &GameCore::City::BuildQueue::GetProjectsProgress, &GameCore::City::BuildQueue::GetProjectsCost}) {
        int untouched = 17;
        (detached.*query)(nullptr, 1);
        (detached.*query)(&untouched, 0);
        detached.Reset({});
        (detached.*query)(&untouched, 1);
        Check(untouched == 17, "null, zero capacity and empty lists skip per-index queries");
        detached.Reset({1, 1, 1, 1, 0});
    }
}

void CheckCacheQueue() {
    using namespace GameCore;
    using CacheQueue = Cache::City::BuildQueue;
    using Formation = MilitaryFormationTypes;
    auto* previous = Context::Globals::ms_pkCurrentContext;
    auto context = std::make_unique<Simulation::Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto add = []<class T>(const Definition::DefinitionCollectionWithTypeIndex<T>& rows,
                           std::uint32_t T::*field, unsigned hash) {
        auto row = std::make_unique<T>();
        row.get()->*field = hash;
        const_cast<Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
    };
    add(Definitions::GetBuildingDefinitions(), &Definition::Building::m_BuildingTypeHash, 0x800);
    add(Definitions::GetUnitDefinitions(), &Definition::Unit::m_UnitTypeHash, 0x801);
    add(Definitions::GetDistrictDefinitions(), &Definition::District::m_DistrictTypeHash, 0x802);
    add(Definitions::GetProjectDefinitions(), &Definition::Project::hash, 0x803);
    QueryFixture rules;
    Simulation::Test::ConstructionFixture live;
    Simulation::CityTransfer::World transfers{live.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    live.city.districts.world = &live.cities;
    live.processor.players[0].valid = true;
    auto& queue = live.queue;
    queue.Initialize(live.city, Simulation::PurchaseYield::production, {1, 1, 3, 1, 0});
    auto& yields = live.city.yields.emplace(live.city.city, live.city.GetCitizens(), queue, live.yields,
                                           live.city.plot_state);
    yields.effects[1].change = 2;
    queue.effects = rules.q.effects;
    queue.entries = rules.q.entries;
    queue.previous_type_hash = 0xabc;
    queue.units_q8 = {257};
    queue.buildings_q8 = {511};
    queue.districts_q8 = {-1, 129, 0};
    queue.projects_q8 = {512};
    queue.construction_plots = {9, -1, 9, INT16_MIN};
    rules.unit_row.strategic_resource = 0;
    rules.unit_row.resource_cost = 6;
    rules.owner.RecomputeResourceCost(0, rules.unit_row, Simulation::Economic{100});
    rules.instance.SetCost(37);
    CacheQueue snapshot(nullptr);
    snapshot.Initialize(&queue, true);
    const UnitTypes u{0};
    const BuildingTypes b{0};
    const DistrictTypes d{0};
    const ProjectTypes p{0};
    Check(!snapshot.GetCity() && snapshot.GetProductionYield() == 2 &&
          snapshot.GetPreviousProductionTypeHash() == 0xabc && snapshot.GetSize() == 5 &&
          !snapshot.GetAt(5) && !snapshot.GetAt(UINT32_MAX) && *snapshot.GetAt(1) == queue.entries[1] &&
          snapshot.GetAt(1) != &queue.entries[1], "cache borrows city identity and owns its orders");
    Check(snapshot.NumEntries(u) == 2 && snapshot.NumEntries(b) == 1 && snapshot.NumEntries(d) == 1 &&
          snapshot.NumEntries(p) == 1 && snapshot.NumEntries(UnitTypes(0x801)) == 2 &&
          snapshot.NumEntries(HashID(0)) == 0 && snapshot.NumEntries(HashID(0x800)) == 1 &&
          snapshot.NumEntries(HashID(0x801)) == 2 && snapshot.NumEntries(HashID(0x802)) == 1 &&
          snapshot.NumEntries(HashID(0x803)) == 1 && !snapshot.NumEntries(HashID(0x804)),
          "cached entry counts use type lookup and reject raw indices on the hash overload");
    Check(snapshot.GetUnitProgress(u) == 1 && snapshot.GetBuildingProgress(b) == 1 &&
          snapshot.GetDistrictProgress(d) == -1 && snapshot.GetProjectProgress(p) == 2 &&
          snapshot.HasProductionProgress(u) && snapshot.HasProductionProgress(b) &&
          !snapshot.HasProductionProgress(d) && !snapshot.HasProductionProgress(DistrictTypes(1)) &&
          snapshot.HasProductionProgress(p), "cache tests positive whole production only");
    Check(snapshot.GetBuildingCost(b) == 20 && snapshot.GetDistrictCost(d) == 37 &&
          snapshot.GetProjectCost(p) == 18 && snapshot.GetUnitCost(u) == 12 &&
          snapshot.GetUnitCorpsCost(u) == 24 && snapshot.GetUnitArmyCost(u) == 36 &&
          snapshot.GetUnitResourceCost(u, Formation(-1)) == 6 &&
          snapshot.GetUnitResourceCost(u, Formation(1)) == snapshot.GetUnitCorpsResourceCost(u) &&
          snapshot.GetUnitResourceCost(u, Formation(2)) == snapshot.GetUnitArmyResourceCost(u),
          "cached costs use the owner's formation and district rules");
    Check(snapshot.GetUnitListSize() == 1 && snapshot.GetBuildingListSize() == 1 &&
          snapshot.GetDistrictListSize() == 3 && snapshot.GetProjectListSize() == 1,
          "cache lengths follow independent owner lists");
    auto list = [&](auto query, int first) {
        int values[]{77, 88};
        (snapshot.*query)(nullptr, UINT32_MAX);
        (snapshot.*query)(values, 0);
        Check(values[0] == 77, "zero-sized cache query");
        (snapshot.*query)(values, 1);
        Check(values[0] == first && values[1] == 88, "bounded cache copy");
    };
    list(&CacheQueue::GetUnitsProgress, 1);
    list(&CacheQueue::GetUnitsCost, 12);
    list(&CacheQueue::GetUnitsCorpsCost, 24);
    list(&CacheQueue::GetUnitsArmyCost, 36);
    list(&CacheQueue::GetUnitsResourceCost, 6);
    list(&CacheQueue::GetUnitsCorpsResourceCost, 12);
    list(&CacheQueue::GetUnitsArmyResourceCost, 18);
    list(&CacheQueue::GetBuildingsProgress, 1);
    list(&CacheQueue::GetBuildingsCost, 20);
    list(&CacheQueue::GetDistrictsProgress, -1);
    list(&CacheQueue::GetDistrictsCost, 37);
    list(&CacheQueue::GetProjectsProgress, 2);
    list(&CacheQueue::GetProjectsCost, 18);
    CacheQueue::BuildingTypeArray matches;
    snapshot.GetConstructionsAtLocation(-1, matches);
    snapshot.GetConstructionsAtLocation(9, matches);
    short plots[]{2, 2, 2};
    Check(snapshot.GetConstructionLocationListSize() == 4 &&
          snapshot.GetConstructionLocationList(nullptr, 0) == 4 &&
          snapshot.GetConstructionLocationList(plots, 2) == 2 && plots[0] == 9 && plots[1] == -1 && plots[2] == 2 &&
          snapshot.GetConstructionPlot(b) == 9 && snapshot.HasBeenPlaced(BuildingTypes(0x800)) &&
          !snapshot.HasBeenPlaced(BuildingTypes(-1)) && snapshot.GetConstructionPlot(BuildingTypes(-1)) == -1 &&
          snapshot.GetNumConstructionsAtLocation(9) == 2 && snapshot.GetNumConstructionsAtLocation(INT16_MIN) == 1 &&
          matches.size() == 3 && matches[0] == BuildingTypes(1) && matches[1] == b && matches[2] == BuildingTypes(2),
          "location scans sign extend, preserve duplicates and append in catalog order");

    struct Access : CacheQueue { using CacheQueue::Fill; using CacheQueue::Check; };
    Cache::CityBuildQueue::EventStream::Entry event;
    Access::Fill(&queue, event.m_kValues);
    auto& values = event.m_kValues;
    Check(values.m_uiCurrentProductionTypeHash == 0x800 && values.m_eCurrentProductionBuilding == b &&
          values.m_iCurrentProductionTurnsLeft == 10 &&
          values.m_iCurrentProductionPercentComplete == queue.GetPercentComplete(0x800),
          "building front projects turns and percent from live yields and rules");
    queue.entries.erase(queue.entries.begin());
    queue.units_q8[0] = 3 * 256;
    Access::Check(&queue, values);
    Check(values.m_aiUnitProgress[0] == 1 && snapshot.GetUnitProgress(u) == 1, "sync pass leaves both snapshots alone");
    Access::Fill(&queue, values);
    Check(values.m_uiCurrentProductionTypeHash == 0x801 && values.m_eCurrentProductionUnit == u &&
          values.m_iCurrentProductionTurnsLeft == 5, "corps front estimates with ordinary unit cost");
    snapshot.Update(event, true);
    queue.entries.clear();
    queue.construction_plots.clear();
    Access::Fill(&queue, values);
    Check(values.m_iCurrentProductionTurnsLeft == -1 && values.m_iCurrentProductionPercentComplete == 100 &&
          !values.m_uiCurrentProductionTypeHash && snapshot.GetSize() == 4 &&
          snapshot.GetUnitProgress(u) == 3 && snapshot.GetCurrentProductionTypeModifier() == 1 &&
          snapshot.GetConstructionLocationListSize() == 4, "event assignment deep copies nodes and vectors");
    snapshot.Update(&queue, true, true);
    Check(!snapshot.GetSize() && !snapshot.GetAt(0) && !snapshot.GetConstructionLocationListSize() &&
          !live.gameplay.calls && !live.map_rng.calls, "sync refresh clears stale orders without RNG");
    Context::Globals::ms_pkCurrentContext = previous;
}

void CheckResourceLists() {
    Simulation::Test::ConstructionFixture live;
    Simulation::CityTransfer::World transfers{live.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    live.city.districts.world = &live.cities;
    auto& queue = live.queue;
    queue.Initialize(live.city, Simulation::PurchaseYield::production, {0, 2, 0, 0, 0});
    std::array<Simulation::TrainingDefinition, 2> definitions{};
    definitions[1].strategic_resource = 0;
    definitions[1].resource_cost = 15;
    Simulation::PlayerUnitProduction player;
    player.entries.resize(2);
    Simulation::UnitTraining training{definitions, player, &live.city.city};
    queue.effects.units = &training;
    player.RecomputeResourceCost(1, definitions[1], Simulation::Economic{50});
    queue.ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes(1), 25);
    queue.ChangeStrategicResourceRequirementModifier(50);

    std::array<int, 3> costs{7, 7, 7};
    live.processor.players[0].valid = false;
    for (auto query : {&GameCore::City::BuildQueue::GetUnitsResourceCost, &GameCore::City::BuildQueue::GetUnitsCorpsResourceCost,
                       &GameCore::City::BuildQueue::GetUnitsArmyResourceCost}) {
        (queue.*query)(nullptr, 2);
        CheckThrows<std::logic_error>([&] { (queue.*query)(costs.data(), 0); },
            "non-null resource queries resolve owner before testing capacity");
    }
    live.processor.players[0].valid = true;
    Check(live.game.GameGetPlayer(queue.GetCity().GetOwner())->GetUnits() == &roster.grants,
          "resource lists use the city owner's live roster");
    queue.GetUnitsResourceCost(costs.data(), 1);
    Check(costs == std::array{0, 7, 7}, "missing strategic requirement and limited capacity");
    queue.GetUnitsResourceCost(costs.data(), UINT32_MAX);
    Check(costs == std::array{0, 3, 7}, "single unit rounded strategic cost");
    queue.GetUnitsCorpsResourceCost(costs.data(), 3);
    Check(costs == std::array{0, 5, 7}, "corps discount before city reduction");
    queue.GetUnitsArmyResourceCost(costs.data(), 3);
    Check(costs == std::array{0, 8, 7}, "army discount before city reduction");
    definitions[1].resource_cost = 1;
    player.RecomputeResourceCost(1, definitions[1], Simulation::Economic{50});
    queue.GetUnitsArmyResourceCost(costs.data(), 3);
    Check(costs == std::array{0, 1, 7} && !live.gameplay.calls && !live.map_rng.calls,
          "changed owner resource cost, minimum charge and no RNG");
}

void CheckRequiredProgress() {
    QueryFixture f;
    auto& queue = f.q;
    f.owner.entries[0].cost = 30;
    f.project_row.cost = -7;
    queue.buildings_q8[0] = 1281;
    queue.overflow_q8 = 1024;
    queue.salvage_q8 = 256;
    queue.entries.clear();
    Check(queue.GetCurrentBuildProgressRequired() == 0, "idle cost");
    for (int kind : {-1, 4}) {
        queue.entries = {{{static_cast<ProductionKind>(kind), 0}}, {building}};
        Check(queue.GetCurrentBuildProgressRequired() == 0,
            "unknown front has zero cost even with a valid second order");
    }
    queue.entries = {{{ProductionKind::unit, 0}, 2}, {{ProductionKind::unit, 0}, 0}};
    Check(queue.GetCurrentBuildProgressRequired() == 90, "unit cost uses the front formation");
    queue.entries.front() = {building, 2};
    Check(queue.GetCurrentBuildProgressRequired() == 20,
        "whole Monument cost ignores progress and carry");
    queue.entries.front() = {{ProductionKind::district, 2}, 1};
    Check(queue.GetCurrentBuildProgressRequired() == 63, "whole Campus cost");
    queue.entries.front() = {project};
    Check(queue.GetCurrentBuildProgressRequired() == -7, "project cost passes through unchanged");
    Check(queue.entries.size() == 2 && queue.buildings_q8[0] == 1281
            && queue.overflow_q8 == 1024 && queue.salvage_q8 == 256,
        "required progress preserves orders, progress and carry");
}

void CheckProductionLookup() {
    QueryFixture f;
    auto& q = f.q;
    ProductionItem result{ProductionKind::unit, 9};
    Check(!q.ProductionHashToOrderType(0x804, &result.kind, &result.index) &&
          result == ProductionItem{ProductionKind::unit, 9}, "missing key leaves both outputs untouched");
    Check(q.ProductionHashToOrderType(0x800, nullptr, nullptr) &&
          q.ProductionHashToOrderType(1, nullptr, &result.index) && result.index == 1 &&
          q.ProductionHashToOrderType(0x803, &result.kind, nullptr) && result.kind == project.kind,
          "nullable outputs and a direct district index");
    Check(q.ProductionHashToOrderType(0x801, &result.kind, &result.index) && result == unit &&
          q.ProductionHashToOrderType(0x802, &result.kind, &result.index) && result == district &&
          q.ProductionHashToOrderType(0, &result.kind, &result.index) && result == building,
          "collection order resolves overlapping indices");
    Check(q.NumEntries(0x800) == 1 && q.NumEntries(0x801) == 2 && q.NumEntries(0x802) == 1 &&
          q.NumEntries(0x803) == 1 && !q.NumEntries(0) && !q.NumEntries(0x804),
          "hash-only counts include every unit formation");
    Check(q.GetProgress(0) == 3 && q.GetProgress(0x800) == 3 && q.GetProgress(0x801) == 0 &&
          q.GetProgress(0x802) == -1 && q.GetProgress(0x803) == 2 && !q.GetProgress(0x804),
          "whole progress accepts direct indices, rounds down and excludes overflow");
    Check(q.HasProductionProgress(0) && q.HasProductionProgress(0x800) && q.HasProductionProgress(0x801) &&
          !q.HasProductionProgress(0x802) && q.HasProductionProgress(0x803) && !q.HasProductionProgress(0x804),
          "raw positivity includes a single fractional unit");
    f.building_row.rules.type_hash = 0x801;
    q.buildings_q8[0] = 0;
    Check(q.NumEntries(0x801) == 1 && !q.HasProductionProgress(0x801),
          "first matching catalog wins even with no progress");
    f.unit_row.hash = 0x7ff;
    Check(!q.NumEntries(0x7ff) && q.HasProductionProgress(0x7ff),
          "only entry count checks the hash threshold before lookup");
}

void CheckProductionEstimates() {
    QueryFixture f;
    auto& q = f.q;
    Check(q.GetPercentComplete(0x800) == 20 && q.GetPercentComplete(0x801) == 8 &&
          q.GetPercentComplete(0x802) == 9 && q.GetPercentComplete(0x803) == 16,
          "percent includes carry for each type and uses default unit formation");
    Check(q.GetPercentComplete(0) == 0 && q.GetPercentComplete(0x804) == 0,
          "percent rejects direct index and unknown hash");
    Simulation::City city{1, 0};
    GameCore::City::Citizens citizens;
    py::CityState state{{0, 7}, 502};
    Simulation::CityYields yields{city, citizens, q, f.world, state};
    yields.effects[1].change = 1;
    city.m_iProductionBuildingChanges = 1;
    city.m_iProductionUnitChanges = 2;
    city.m_iProductionDistrictChanges = 3;
    Check(q.GetTurnsLeft(0x800, 2, yields) == 8 && q.GetTurnsLeft(0, 2, yields) == 8 &&
          q.GetTurnsLeft(0x802, 2, yields) == 3 && q.GetTurnsLeft(0x804, 0, yields) == -1,
          "query type picks production yield and ignores irrelevant formation");
    Check(q.GetTurnsLeft(0x801, 0, yields) == 4 && q.GetTurnsLeft(0x801, 1, yields) == 8 &&
          q.GetTurnsLeft(0x801, 2, yields) == 12 && q.GetTurnsLeft(0x801, UINT32_MAX, yields) == 4,
          "turns forward the full unit formation argument");
    Check(q.GetTurnsLeft(0x803, 0, yields) == 8, "project uses ordinary production with current building front");
    q.entries.clear();
    Check(q.GetTurnsLeft(0x803, 0, yields) == 15, "project projection follows a change in current production");
    f.building_row.rules.type_hash = 0x801;
    f.building_row.rules.cost = 0;
    Check(q.GetPercentComplete(0x801) == -1 && q.GetTurnsLeft(0x801, 1, yields) == 1,
          "matching building takes precedence over unit even with zero cost");
    Check(q.overflow_q8 == 256 && q.units_q8[0] == 1 && q.buildings_q8[0] == 768,
          "hash estimates leave carry and progress intact");
}

void CheckBuildingCosts() {
    QueryFixture f;
    auto& q = f.q;
    GameCore::Configuration::Game::Instance config;
    config.eras = {{0x900, 0}, {0x901, 1}, {0x902, 2}};
    config.start_eras = {{0x901, -4000}, {0x900, 100}};
    int rates[]{0, 33};
    const unsigned removal[]{1, 0};
    Simulation::BuildingCosts costs{config, rates, removal};
    Check(costs.EraIndex(1) == 1 && costs.EraIndex(0x901) == 1 &&
          costs.EraIndex(3) == -1 && costs.EraIndex(0x903) == -1, "era hash and direct index lookup");
    config.start_era = 0x902;
    Check(costs.GetProductionRate() == 1, "missing start era returns one");
    config.start_era = 0x901;
    Check(costs.GetProductionRate() == 33, "start era lookup uses the era index before hash");
    GameCore::City::Buildings owned;
    Simulation::BuildingCompletion completion{owned, 0, nullptr, 65, Simulation::Economic{67}};
    f.building_row.completion = &completion;
    f.buildings.costs = &costs;
    Check(q.GetBuildingProductionCost(-1) == -1 && q.GetBuildingProductionCost(1) == -1 &&
          q.GetBuildingProductionCost(0) == 28 && q.GetBuildingProductionCost(0, 1) == 28,
          "whole speed adjustment precedes Q8 rate and missing Builder adds nothing");
    q.buildings_q8.resize(2);
    std::array<int, 3> values{0, 0, 17};
    q.GetBuildingsCost(values.data(), values.size());
    Check(values == std::array{28, -1, 17}, "building list uses era and speed with no feature");
    f.unit_row.hash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
    f.owner.entries[0].cost = 51;
    Check(q.GetBuildingProductionCost(0, 0, 3) == 28 && q.GetBuildingProductionCost(0, 1, 3) == 53 &&
          q.GetBuildingProductionCost(0, 1, -1) == 53, "half Builder added after scaling only without removal rows");
    Check(q.GetTurnsLeft(building, f.building_row.rules, 5 * 256) == 5 &&
          q.GetTurnsLeft(building, f.building_row.rules, 5 * 256, 0, 1) == 10,
          "building turns use the feature surcharge and include progress and overflow");
    f.owner.entries[0].cost = -3;
    Check(q.GetBuildingProductionCost(0, 1) == 27, "half Builder truncates toward zero");
    rates[1] = 100;
    Check(q.GetBuildingProductionCost(0) == 0, "building cost has no minimum");
    rates[1] = 101;
    Check(q.GetBuildingProductionCost(0) == -1, "negative fixed-point factor shifts down");
    rates[1] = 1;
    completion.economic = Simulation::Economic{100};
    completion.definition_cost = 100;
    Check(q.GetBuildingProductionCost(0) == 98, "Q8 division rounds before multiplication");
    GameCore::Definition::Building_XP2 xp2;
    xp2.blocks_coastal_flooding = xp2.nuclear_reactor = true;
    xp2.cost_per_tile = 1;
    f.building_row.BindXP2(xp2);
    Check(f.building_row.blocks_coastal_flooding && f.building_row.nuclear_reactor &&
          f.building_row.cost_per_tile == 1, "bind expansion building columns");
    Check(q.GetBuildingProductionCost(0) == 98, "both climate multipliers must be positive");
    xp2.cost_per_sea_level = 1;
    f.building_row.BindXP2(xp2);
    CheckThrows<std::invalid_argument>([&] { (void)q.GetBuildingProductionCost(0); },
          "bound barrier cost requires a city and climate");
}

void CheckProductionCosts() {
    Simulation::ProductionCosts costs{.tech_percent = 50, .civic_percent = 25,
                              .game_escalation = 200, .era_chronology = 3};
    Check(costs.ComputeCostEscalation(-1, 5, 7, 3) == 5 &&
          costs.ComputeCostEscalation(0, 5, 7, 3) == 26 &&
          costs.ComputeCostEscalation(6, 5, 7, 3) == 26 &&
          costs.ComputeCostEscalation(7, 5, 7, 3) == 19 &&
          costs.ComputeCostEscalation(8, 5, 7, 3) == 26, "linear and era costs");
    Check(costs.ComputeCostEscalation(1, 19, 150, 53) == 23 &&
          costs.ComputeCostEscalation(1, 1 << 30, 4, 100) == (1 << 30), "32-bit percent interpolation");
    Check(costs.ComputeCostEscalation(2, 10, 100, 0) == 10 &&
          costs.ComputeCostEscalation(2, 10, 100, 1) == 40 &&
          costs.ComputeCostEscalation(3, 10, 100, 0) == 15 &&
          costs.ComputeCostEscalation(4, 10, 100, 100) == 40 &&
          costs.ComputeCostEscalation(5, 10, 30, 1) == 10, "staged exponential and discount escalation");

    DistrictFixture f;
    auto& player = f.player;
    auto& def = f.types[0];
    player.scaling = costs;
    player.district_count = [](int) { return 1; };
    player.average_constructable_q8 = [] { return 384; };
    def.model = 5;
    def.parameter = 30;
    Check(player.RecomputeCost(0) == 10 && player.GetCost(0) == 10, "district below average");
    player.average_constructable_q8 = [] { return 256; };
    Check(player.RecomputeCost(0) == 15, "equal average gets no discount");
    def.model = 4;
    def.parameter = 100;
    player.district_count = [](int) { return 2; };
    Check(player.RecomputeCost(0) == 40, "above-average exponential model");
    def.model = 1;
    def.parameter = 200;
    player.scaling.economic = Simulation::Economic{150};
    player.era_rate = 10;
    Check(player.RecomputeCost(0) == 19, "whole speed adjustment before Q8 era rate");
    player.era_rate = 120;
    Check(player.RecomputeCost(0) == 1, "district cost lower bound");

    auto& q = f.q;
    f.work.builder_cost = [] { return 51; };
    f.work.has_feature_removal = [](int feature) { return feature == 2; };
    Check(f.work.GetDistrict(0) == &f.instance && !f.work.GetDistrict(1) &&
          q.GetDistrictProductionCost(0, 1) == 26 && q.GetDistrictProductionCost(0, 2) == 1 &&
          q.GetDistrictProductionCost(1) == 12 && q.GetDistrictProductionCost(4) == -1,
          "nonpositive instance cost falls back to player and optional half builder");
    q.SetDistrictPercentComplete(0, 100);
    q.SetDistrictPercentComplete(1, 50);
    Check(!q.districts_q8[0] && q.districts_q8[1] == 1536, "percent setter accepts a zero instance cost");
    f.instance.SetCost(31);
    q.SetDistrictPercentComplete(0, 50);
    Check(f.instance.GetCost() == 31 && q.GetDistrictProductionCost(0, 1) == 31 &&
          q.districts_q8[0] == 15 * 256, "positive locked district cost overrides feature surcharge");
    for (auto [district, unit] : {std::pair{1, 2u}, std::pair{0, 5u}, std::pair{0, 6u}}) {
        auto& row = player.StreamValue(player.m_aCreationUnits).emplace_back();
        row.m_eDistrict = GameCore::DistrictTypes{district};
        row.m_eUnitTypeHash = unit;
    }
    Check(player.GetDistrictCreationUnit(GameCore::DistrictTypes(0)) == GameCore::UnitTypes(5) &&
          player.GetDistrictCreationUnit(GameCore::DistrictTypes(2)) == GameCore::UnitTypes(-1),
          "first matching creation unit");
}

void CheckDistrictProgress() {
    Simulation::Test::ConstructionFixture live;
    GameCore::Map::Instance map{live.map, live.world};
    live.game.map_instance = &map;
    live.city.districts.world = &live.cities;
    auto& terrain = map.GetTerrainBuilder();
    const auto* center = live.city.GetPlot(live.map);
    auto& q = live.queue;
    q.parent = &live.city;
    const auto site = live.p->index;
    std::array<Simulation::ZoningDefinition, 3> types{};
    types[0] = {.type = "fixture", .hash = 123, .cost = 10};
    GameCore::Player::Districts player{types, {10, 12, 63}};
    py::DistrictState state{0};
    Simulation::DistrictWork instance{state, site};
    GameCore::City::Districts work{player, live.yields, {&instance}, center->index};
    q.effects.districts = &work;
    q.entries = {{district, 0, site}};
    q.districts_q8.resize(3);
    q.district_multipliers_q8.assign(3, 256);
    q.zoning_plots.assign(3, -1);
    Check(q.Front()->GetDistrictType() == 0 && q.Front()->GetProjectType() == -1 &&
          !q.HasDistrictBeenPlaced(-1), "district node and invalid zoning");
    q.SetZoningPlot(0, 65536 + site);
    q.SetZoningPlot(4, 24);
    Check(q.GetZoningPlot(0) == site && q.GetZoningPlot(4) == -1 && q.HasDistrictBeenPlaced(0) &&
          q.GetDistrictConstructionPlot(0) == site && q.GetDistrictConstructionPlot(-1) == -1,
          "signed short zoning location");
    q.ChangeRiverDistrictProductionModifier(50);
    q.ChangeAdjacentCityRiverDistrictProductionModifier(25);
    terrain.SetWOfRiver(*center, true, 0);
    q.district_feature_multipliers_q8 = {384, 128};
    live.yields.plots[center->index].feature = live.yields.plots[site + 1].feature = 0;
    live.yields.plots[site].feature = 1;
    q.district_multipliers_q8[0] = 320;
    Check(q.IsZoningPlotRiver(0) && !q.IsZoningPlotRiver(-1) &&
          q.GetDistrictProductionMultiplier(0) == 320 &&
          q.IsZoningPlotValidAdjacentNaturalWonder(0) == 576 &&
          q.IsZoningPlotValidAdjacentNaturalWonder(1) == 256 &&
          q.IsZoningPlotValidAdjacentNaturalWonder(4) == 0, "feature multipliers stack above one");
    q.district_feature_multipliers_q8[0] = 320;
    Check(q.IsZoningPlotValidAdjacentNaturalWonder(0) == 400, "next zoning visit copies updated factors");
    q.district_feature_multipliers_q8[0] = 384;
    Check(q.GetAdjacentCityRiverDistrictProductionMultiplier() == 320 &&
          q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(1, site) == 320 &&
          q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(1, site + 1) == 256,
          "city crossing uses fallback only for missing zoned plot");
    q.SetZoningPlot(1, site + 1);
    Check(q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(1, site) == 256,
          "nonadjacent zoning still supersedes the proposed site");
    q.SetZoningPlot(1, 999);
    Check(q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(1, site) == 320 &&
          q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(1) == 256,
          "unresolved zoning uses a valid proposal only");
    terrain.SetWOfRiver(*center, false, -1);
    Check(q.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(0) == 256 && !live.gameplay.calls,
          "district crossing removed without RNG");
    terrain.SetWOfRiver(*center, true, 0);
    Check(q.GetTurnsLeft({}, 256) == 2, "bound estimate uses cost, plot and district multiplier");
    Simulation::ProgressUpdateParameters update;
    update.amount_q8 = 256;
    update.multiplier_q8 = 128;
    std::vector<int> log;
    work.occupied_by_enemy = [site](int plot, bool check) { return plot == site && check; };
    work.report = [&](Simulation::DistrictEvent event, int index, int plot, int percent) {
        Check(!q.Front() && index == 0, "occupied order popped before credit");
        if (event == Simulation::DistrictEvent::plot_progress) Check(plot == site, "original location retained");
        log.push_back(percent);
    };
    q.overflow_q8 = 256;
    q.UpdateDistrictProgress(*q.Front(), {.district_percent = 20}, update);
    Check(update.type == "fixture" && update.amount_q8 == 803 && update.multiplier_q8 == 803 &&
          update.progress_q8 == 803 && q.districts_q8[0] == 803 && log == std::vector<int>{0, 41},
          "incoming multiplier rounds before government, progress report includes old carry");
    q.entries = {{{ProductionKind::district, -1}}};
    q.UpdateDistrictProgress(*q.Front(), {}, update);
    Check(!q.Front() && q.districts_q8[0] == 803, "missing district pops without credit");
}

void CheckDistrictPlacement() {
    DistrictFixture f;
    auto& q = f.q;
    auto& work = f.work;
    auto& tile = f.world.plots[503];
    q.entries[0].plot = -1;
    q.SetZoningPlot(0, 503);
    work.can_zone = [](int, int plot) { return plot != 503; };
    Check(!q.OnNewFrontDistrict() && !q.Front(), "restore plot before front legality");
    work.can_zone = {};
    work.set_district_type = [](int, int) { return false; };
    Check(!q.PreCreateDistrict(0, 503) && q.GetZoningPlot(0) == -1, "placement failure clears zoning");
    work.set_district_type = {};
    work.placement = [](int, int) { return Simulation::DistrictPlacement{true, false, false, false}; };
    work.has_feature_removal = [](int) { return false; };
    work.builder_cost = [] { return 11; };
    tile.feature = 1;
    tile.resource = 2;
    tile.improvement = 3;
    std::vector<int> log;
    work.started = [&](int) { log.push_back(1); };
    work.reallocate_citizens = [&] { log.push_back(2); };
    Check(q.PreCreateDistrict(0, 503) && tile.feature == -1 && tile.resource == -1 &&
          tile.improvement == -1 && tile.district == &f.state && f.instance.cost == 15 &&
          f.player.GetCost(0) == 10 && log == std::vector<int>{1, 2}, "lock cost, then recalculate");
    q.entries = {{district}};
    q.Front()->raw_location = Simulation::PlotCoord::Default();
    Check(q.OnNewFrontDistrict() && q.Front()->plot == 503 &&
          q.Front()->raw_location == f.world.map.GetPlotXY(503), "front restores zoning and saved coordinates");
    Check(!q.PostCreateDistrict(0, -1, true) && !f.state.complete, "absent plot stops creation");
    work.set_district_type = [](int, int) { return false; };
    Check(q.PostCreateDistrict(0, 503, true) && !f.state.complete, "valid plot but unsuccessful assignment");
    work.set_district_type = {};
    f.types[0].canal = true;
    f.types[0].one_per_river = true;
    work.move_capital_district = 0;
    log.clear();
    work.completed = [&](auto&) {
        Check(f.state.complete && q.Front() && q.districts_q8[0] > 0, "completion precedes reset");
        log.push_back(1);
    };
    work.enable_canal = [&](int) { log.push_back(2); };
    work.culture_bomb = [&](int, int) { log.push_back(3); };
    work.move_capital = [&] { log.push_back(4); };
    work.update_appeal = [&](int) { log.push_back(5); };
    work.starting_buildings = [&](int, int) { log.push_back(6); };
    work.report = [&](Simulation::DistrictEvent event, int, int, int) {
        if (event == Simulation::DistrictEvent::finished) log.push_back(q.Front() ? 7 : 8);
    };
    auto& grant = f.player.StreamValue(f.player.m_aCreationUnits).emplace_back();
    grant.m_eDistrict = GameCore::DistrictTypes{0};
    grant.m_eUnitTypeHash = 3;
    work.religious_strength = [](int) { return 1; };
    work.create_unit = [&](int index) { log.push_back(index + 6); };
    work.remove_one_per_river = [&](int, int plot) {
        Check(plot == 503 && q.previous_type_hash == 123, "river check keeps original plot");
        log.push_back(10);
    };
    Simulation::BuildProgressStatus status;
    Check(!q.CheckIfDistrictFinished({}, status) && status.cost == 15, "unfinished district");
    q.districts_q8[0] = 3841;
    Check(q.CheckIfDistrictFinished({}, status) && status.progress_q8 == 3841 && !q.Front() &&
          q.GetZoningPlot(0) == -1 && !q.districts_q8[0] &&
          log == std::vector<int>{1, 2, 3, 4, 5, 7, 6, 8, 10}, "two finish reports and religious unit gate");
    q.entries = {{district}};
    q.SetZoningPlot(0, 503);
    work.majority_religion = 1;
    log.clear();
    Check(q.FinishProgress({}) && log == std::vector<int>{1, 2, 3, 4, 5, 7, 6, 8, 9, 10},
          "majority permits a religious creation unit before river cleanup");
}

void CheckDistrictRepair() {
    DistrictFixture f;
    auto& q = f.q;
    f.instance.cost = 11;
    f.state = {0, true, true};
    py::DistrictState state{0, true, true};
    Simulation::DistrictWork other{state, 504, 30};
    f.work.districts = {&f.instance, &other};
    Check(q.OnDistrictPillagedStateChanged(nullptr) == 0 &&
          q.OnDistrictPillagedStateChanged(&f.instance) == 75 &&
          q.OnDistrictPillagedStateChanged(&other) == 75 && q.GetZoningPlot(0) == 503 &&
          q.districts_q8[0] == 8 * 256, "only first pillage seeds progress");
    q.RemoveDistrictProgress(&other);
    Check(q.GetZoningPlot(0) == 503, "nonmatching plot leaves progress");
    std::vector<int> log;
    f.work.remove_fallout = [&](int plot) { log.push_back(plot); };
    f.work.repaired = [&](auto& district) { Check(!district.state.pillaged, "repair before signal"); };
    q.districts_q8[0] = 11 * 256;
    Simulation::BuildProgressStatus status;
    Check(q.CheckIfDistrictFinished({}, status) && !f.state.pillaged && state.pillaged &&
          q.GetZoningPlot(0) == 504 && q.districts_q8[0] == 2048 && log == std::vector<int>{503},
          "first pillaged district repaired, next inherits percentage using first instance cost");
    q.RepairDistrict(other);
    Check(!state.pillaged && q.GetZoningPlot(0) == -1 && !q.districts_q8[0] &&
          log == std::vector<int>{503, 504}, "last repair clears zoning and progress");
    q.SetZoningPlot(0, 503);
    q.RemoveDistrictProgress(&f.instance);
    Check(q.GetZoningPlot(0) == -1, "matching plot without another target");
}

void CheckRecordedCampus() {
    DistrictFixture f;
    f.types[2] = {.type = "campus", .hash = 0x71d9cd60, .cost = 63};
    f.state.type = 2;
    f.work.districts.clear();
    f.work.set_district_type = [&](int index, int plot) {
        Check(index == 2 && plot == 503, "Campus placement request");
        f.work.districts.push_back(&f.instance);
        return true;
    };
    auto& q = f.q;
    q.entries.clear();
    const auto plot = f.map.GetPlotIndex(19, 11);
    Simulation::BuildRequest request;
    Simulation::CityBuildOperation build;
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    Check(q.CanProduce(manager, f.types[2].hash, false, plot) &&
          manager.MakeRequest(build.hash, q, f.map, {{0x5fae19ef, {3, f.types[2].hash}}, {0x53777b05, {3, 19}},
              {0x4a6c4a44, {3, 11}}}, request) && q.CanProduce(manager, request, false),
          "Campus hash and typed operation both reach the placement check");
    Check(q.CanZone(2, plot) && build.MakeDistrict(2, plot, request) && q.AddOrder(request) &&
          q.GetZoningPlot(2) == 503 && !f.state.complete &&
          q.GetCurrentBuildProgressRequired() == 63 && f.instance.cost == 63, "selected Campus fields");
    Check(q.AddProgress({}, 16641, 16385, true) && f.world.plots[503].IsDistrictComplete() &&
          f.instance.cost == 63 && q.GetZoningPlot(2) == -1 && !q.Front() && !q.districts_q8[2] &&
          q.previous_type_hash == 0x71d9cd60 && q.overflow_q8 == 257, "completed Campus fields");
}

struct ProjectFixture {
    GameCore::City::BuildQueue q = Queue();
    std::array<Simulation::ProjectDefinition, 2> types{};
    Simulation::ProjectStats stats{{0, 0}};
    Simulation::ProjectProduction work{types, stats};
    GameCore::City::Buildings buildings;
    Simulation::BuildingWork building_work;
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 2, .work = &building_work};
    GameCore::Player::Resources resources{Simulation::Economic{100}, {std::nullopt, std::nullopt}};
    ProjectFixture() {
        buildings.entries.resize(3);
        building_work.center = 502;
        work.buildings = &completion;
        work.resources = &resources;
        types[0].type = "fixture";
        types[0].hash = 125;
        types[0].cost = 10;
        q.effects.projects = &work;
        q.entries = {{project}};
        q.project_multipliers_q8 = {256, 256};
        q.projects_q8.resize(2);
        q.construction_plots.assign(3, -1);
    }
};

void CheckProjectCosts() {
    ProjectFixture f;
    auto& q = f.q;
    auto& def = f.types[0];
    auto& stats = f.stats;
    stats.ProjectAdvanced(0);
    stats.IncrementNumProjectsAdvanced(0);
    stats.ProjectAdvanced(3);
    Check(stats.GetNumProjectsAdvanced(0) == 2 && !stats.GetNumProjectsAdvanced(3) &&
          !stats.GetNumProjectsAdvanced(-1), "project advancement checks bounds");
    def.SetCostProgressionModel("COST_PROGRESSION_GAME_PROGRESS");
    def.parameter = 176;
    f.work.scaling.civic_percent = 50;
    f.work.scaling.tech_percent = 25;
    f.work.scaling.economic = Simulation::Economic{150};
    Check(q.GetProjectProductionCost(-1) == -1 && q.GetCurrentBuildProgressRequired() == 19,
          "project cost uses higher progress and discards fractions before speed adjustment");
    def.SetCostProgressionModel("COST_PROGRESSION_PREVIOUS_GROUP_COPIES");
    def.parameter = 7;
    Check(!f.work.GetProjectCostGroup(0), "missing project property");
    auto& hero = f.types[1];
    hero.SetProjectType("PROJECT_CREATE_HERO_ANANSI");
    hero.SetCost(20);
    hero.SetCostProgressionParam1(120);
    hero.SetCostProgressionModel("COST_PROGRESSION_PREVIOUS_GROUP_COPIES");
    Simulation::Test::ResolveCostGroup(hero, "COST_GROUP_HERO_CLAIM_PROJECTS");
    Check(f.work.GetProjectCostGroup(1) == 0xe044c835 && q.GetProjectProductionCost(1) == 30,
          "stock hero claim group and base price at 150 percent speed");
    stats.groups[0xe044c835] = 2;
    Check(q.GetProjectProductionCost(1) == 390 && q.GetProjectProductionCost(0) == 15,
          "stock hero price increases before speed adjustment and leaves ungrouped projects alone");
    stats.groups.clear();
    Simulation::Test::ResolveCostGroup(def, "Alpha");
    auto& group_property = const_cast<Data::TypedVariant&>(def.GetProperty(0x49a686f6));
    group_property.SetValue(1, 1, std::string(1, '\0'), 0);
    Check(f.work.GetProjectCostGroup(0) == UINT32_MAX, "present empty group is hashed");
    group_property.SetValue(1, 11, std::string("Alpha\0Beta", 11), 0);
    const auto group = GameCore::Utilities::MakeHash("Alpha");
    Check(f.work.GetProjectCostGroup(0) == group, "project group uses NUL-terminated text");
    Check(q.GetProjectProductionCost(0) == 15 && stats.groups.empty(), "absent group preserves base cost");
    stats.groups[group] = 2;
    Check(q.GetProjectProductionCost(0) == 36 && q.GetProjectProductionMultiplier(0) == 256,
          "cost group increment and base multiplier");
    q.project_multipliers_q8[0] = 301;
    def.create_building = 2;
    q.building_multipliers_q8 = {256, 256, 307};
    Check(q.GetProjectProductionMultiplier(0) == 360 && q.GetTurnsLeft({}, 256) == 26,
          "created building bonus scales project estimate");
}

void CheckProjectGrants() {
    ProjectFixture f;
    auto& row = f.types[0];
    GameCore::Player::Instance player;
    player.allowed_projects = {1, 0};
    Simulation::PlayerEffects::Grants grants{player};
    grants.Bind(f.work);
    int lookups = 0, deny = 0;
    grants.project_index = [&](int index) {
        Check(index == 0, "all row permissions use the base project type");
        return ++lookups == deny ? 1 : 0;
    };
    row.unlocks_from_effect = row.xp1_unlocks_from_effect = row.xp2_unlocks_from_effect = true;
    f.work.banned = [](auto) { return true; };
    Check(!f.q.CanAdvance(0) && !lookups, "production ban precedes all grant lookups");
    f.work.banned = {};
    for (deny = 1; deny <= 3; ++deny) {
        lookups = 0;
        Check(!f.q.CanAdvance(0, false, true) && lookups == deny, "each denied row ends project preview");
    }
    lookups = 0;
    Check(f.q.CanAdvance(0) && lookups == 3, "queued project repeats all three grant lookups");
    row.unlocks_from_effect = row.xp1_unlocks_from_effect = false;
    deny = lookups = 0;
    Check(f.q.CanAdvance(0, false) && lookups == 1, "XP2 alone can require a grant");
    player.allowed_projects[0] = 0;
    Check(!f.q.CanAdvance(0), "grant binding reads current player counts");
    row.xp2_unlocks_from_effect = false;
    row.hero = true;
    Check(!f.q.CanAdvance(0), "hero project needs a manager");
    row.hero = false;
    f.work.hero_requirements = [](int, bool, auto*) { return false; };
    DistrictFixture district;
    f.q.effects.districts = &district.work;
    district.state.complete = true;
    const int replacements[]{1, 0};
    row.prerequisite_district = 2;
    row.replacements = replacements;
    Check(!f.q.CanAdvance(0), "first eligible district replacement is binding");
    const int table[]{0, -1, 2};
    district.player.build_districts = table;
    Check(f.q.CanAdvance(0), "ordinary project uses live district table and skips the hero manager");
    Simulation::PlayerBuildingProduction buildings;
    Simulation::BuildingProduction catalog{{}};
    catalog.player = &buildings;
    f.q.effects.buildings = &catalog;
    row.create_building = 1;
    buildings.SetCityProductionBanned(1, true);
    Check(!f.q.CanAdvance(0), "live player ban on the created building blocks the project");
}

void CheckProjectReferences() {
    ProjectFixture f;
    auto& def = f.types[0];
    GameCore::Definition::ProjectPrereq prior{};
    prior.m_PrereqProjectReference = &f.types[1];
    prior.m_MinimumPlayerInstances = 1;
    f.types[1].collection_index = 1;
    def.prereq_projects.m_Items = {nullptr, &prior};
    Check(!f.q.CanAdvance(0), "referenced project has no completions");
    f.stats.ProjectAdvanced(1);
    Check(f.q.CanAdvance(0), "referenced project completed");
    GameCore::Definition::Technology tech{20};
    GameCore::Definition::Civic civic{30};
    tech.collection_index = 3;
    civic.collection_index = 4;
    def.prereq_tech = &tech;
    def.prereq_civic = &civic;
    f.work.has_tech = [](int type) { return type == 3; };
    Check(!f.q.CanAdvance(0), "referenced civic unavailable");
    f.work.has_civic = [](int type) { return type == 4; };
    Check(f.q.CanAdvance(0), "referenced technology and civic available");
    GameCore::Definition::District district{};
    district.m_CollectionIndex = 2;
    def.prereq_district = &district;
    Check(!f.q.CanAdvance(0), "referenced district unavailable");
    def.prereq_district = nullptr;
    auto resource = PlotRows::resource({13, 12, "bonus"});
    resource.collection_index = 5;
    def.prereq_resource = &resource;
    Check(!f.q.CanAdvance(0, false) && f.q.CanAdvance(0), "resource is required when starting a project");
    f.work.can_access_resource = [](int type) { return type == 5; };
    GameCore::Definition::Building required{};
    required.m_CollectionIndex = 2;
    def.required_building_reference = &required;
    Check(!f.q.CanAdvance(0, false) && f.q.CanAdvance(0), "base building reference only checked on admission");
    f.buildings.SetBuildingLocation(2, 503);
    Check(f.q.CanAdvance(0, false), "base building present");
    def.required_building = 1;
    Check(!f.q.CanAdvance(0), "expansion building requirement still checked while queued");
}

void CheckProjectEligibility() {
    ProjectFixture f;
    auto& q = f.q;
    auto& def = f.types[0];
    auto& work = f.work;
    Check(q.Front()->GetProjectType() == 0 && q.Front()->GetDistrictType() == -1 &&
          !q.CanAdvance(2) && q.CanAdvance(0), "project definition and node");
    q.effects.delayed_death = true;
    Check(!q.CanAdvance(0), "dying city");
    q.effects.delayed_death = false;
    def.unlocks_from_effect = true;
    Check(!q.CanAdvance(0), "effect required");
    work.allowed = [](int) { return true; };
    auto other = Queue();
    other.entries = {{project}, {project}};
    GameCore::City::BuildQueue* cities[]{&q, &other};
    work.cities = cities;
    def.simultaneous_limit = 1;
    Check(!q.CanAdvance(0), "other city already advancing");
    def.simultaneous_limit = 2;
    def.player_limit = 2;
    Check(q.CanAdvance(0), "own front and waiting orders excluded");
    f.stats.ProjectAdvanced(0);
    Check(!q.CanAdvance(0), "completed plus other active reach player limit");
    def.player_limit = 3;
    const Simulation::ProjectRequirement prerequisites[]{{-1, 3}, {1, 1}};
    def.prerequisites = prerequisites;
    Check(!q.CanAdvance(0), "missing prior project");
    f.stats.ProjectAdvanced(1);
    def.technology = 7;
    def.civic = 3;
    work.has_tech = [](int tech) { return tech == 7; };
    Check(!q.CanAdvance(0), "civic required");
    work.has_civic = [](int civic) { return civic == 3; };
    const int consumed[]{1, 2};
    def.consumed_buildings = consumed;
    Check(!q.CanAdvance(0), "no consumed building");
    f.buildings.SetBuildingLocation(2, 503);
    def.required_building = 1;
    Check(!q.CanAdvance(0), "separate required building");
    def.required_building = 2;
    def.create_building = 0;
    work.banned = [](auto item) { return item == building; };
    Check(!q.CanAdvance(0), "created building banned");
    work.banned = {};
    work.move_capital_project = 0;
    work.owns_original_capital = false;
    Check(!q.CanAdvance(0), "lost original capital");
    work.owns_original_capital = true;
    Check(q.CanAdvance(0), "one consumed building suffices");
    DistrictFixture district;
    q.effects.districts = &district.work;
    const int replacements[]{-1, 0};
    def.prerequisite_district = 2;
    def.replacements = replacements;
    work.can_ever_zone = [](int type) { return type == 0; };
    Check(!q.CanAdvance(0), "incomplete replacement cannot supply a prerequisite");
    district.state.complete = true;
    Check(q.CanAdvance(0), "complete replacement supplies a prerequisite");
    district.state.pillaged = true;
    Check(district.work.AreAllPillaged(0) && !district.work.AreAllPillaged(1) &&
          !q.CanAdvance(0), "pillaged district blocks project");
    district.state.pillaged = false;
    district.work.fallout_turns = [](int plot) { return plot == 503 ? 1 : 0; };
    Check(district.work.IsContaminated(&district.instance) && !district.work.IsContaminated(nullptr) &&
          district.work.IsContaminated(0) && !district.work.IsContaminated(-1) && !q.CanAdvance(0),
          "fallout blocks project");
    district.work.fallout_turns = {};
    Check(q.CanAdvance(0), "replacement usable again");
    work.requirements = [](int) { return false; };
    q.entries.push_back({unit});
    q.effects.rules_for = [](const auto&) { return ProductionRules{1, 42}; };
    q.units_q8[0] = 256;
    q.projects_q8[0] = 4;
    Check(q.AddProgress({}, 500) && !q.Front() && q.previous_type_hash == 42 &&
          q.projects_q8[0] == 4 && !q.overflow_q8, "rejected update checks newly exposed front");
}

void CheckProjectProgress() {
    ProjectFixture f;
    auto& q = f.q;
    auto& work = f.work;
    auto& stock = f.resources.Stock()[0];
    stock.amounts[0] = 12;
    work.scaling.economic = Simulation::Economic{150};
    const Simulation::ProjectStartCost costs[]{{1, 0, 100}, {0, -1, 300}, {0, 0, 3}};
    work.costs = costs;
    f.types[0].visual_building = 1;
    std::vector<int> log;
    work.report = [&](auto event, int, int) {
        if (event == Simulation::ProjectEvent::front) log.push_back(1);
        if (event == Simulation::ProjectEvent::progress) log.push_back(5);
    };
    Check(q.OnNewFrontProject() && stock.reserved == 4 && q.GetConstructionPlot(1) == 502,
          "front reserves speed-adjusted amount and places project visual building");
    q.RemoveReservedResources(q.Front());
    Check(stock.reserved == 0, "unstarted project releases reservation");
    stock.reserved = 4;
    work.resource_effects.amount_changed = [&](int, auto, int) {
        Check(!stock.reserved, "release precedes charge");
        log.push_back(2);
    };
    work.consume = [&](int resource, int amount) {
        Check(resource == 0 && amount == 4 && stock.amounts[0] == 8, "climate charge follows stockpile");
        log.push_back(3);
    };
    work.started = [&](int) { Check(!q.projects_q8[0], "start before progress"); log.push_back(4); };
    f.building_work.update = [&](int index, int plot, int percent) {
        Check(index == 1 && plot == 502 && percent == 18, "visual percentage includes old overflow");
        log.push_back(6);
    };
    q.overflow_q8 = 256;
    q.project_multipliers_q8[0] = 301;
    Simulation::ProgressUpdateParameters update;
    update.amount_q8 = 512;
    update.multiplier_q8 = 180;
    q.UpdateProjectProgress(*q.Front(), {.government_percent = 10}, update);
    Check(update.type == "fixture" && update.multiplier_q8 == 232 && update.progress_q8 == 464 &&
          update.amount_q8 == 464 && log == std::vector<int>{1, 2, 3, 4, 5, 6},
          "project start ordering and grouped multiplier");
    f.building_work.update = {};
    log.clear();
    Check(!q.AddProgress({}, 50) && log == std::vector<int>{5}, "no repeat charge or start signal");
    q.projects_q8[0] = 0;
    q.SetIgnoreStrategicResourceRequirements(true);
    Check(!q.AddProgress({}, 1) && stock.amounts[0] == 8, "waived project start costs");
    stock.amounts[0] = 0;
    Check(!q.OnNewFrontProject() && !q.Front(), "front reservation still checks stock on waiver and progress");
    q.entries = {{{ProductionKind::project, -1}}};
    q.UpdateProjectProgress(*q.Front(), {}, update);
    Check(!q.Front() && update.progress_q8 == 464, "missing project leaves parameters unchanged");
}

void CheckProjectYields() {
    ProjectFixture f;
    auto& q = f.q;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::CityState state{{0, 9}, 502, &f.buildings};
    Simulation::City city{3, 0};
    GameCore::City::Citizens citizens;
    Simulation::CityYields yields{city, citizens, q, rules, state};
    f.work.yields = &yields;
    f.work.conversion_bonus_percent = 10;
    const Simulation::ProjectConversion conversions[]{{1, 100}, {-1, 1}, {2, 33}, {2, 50}, {3, -20}};
    f.types[0].conversions = conversions;
    q.project_multipliers_q8[0] = 512;
    q.projects_q8[0] = 2559;
    yields.effects[2].project_q8 = 5;
    Check(q.AddProgress({}, 4000) && yields.project == 125 && !yields.effects[1].project_q8 &&
          yields.effects[2].project_q8 == 2332 && !yields.effects[3].project_q8,
          "conversions use full unmodified cost cap, additive Q8 bonus and nonnegative clamp");
    q.entries = {{project}};
    q.ClearOverflow();
    f.types[0].conversions = std::span{conversions}.first(2);
    Simulation::BuildYields query{[](auto) { return Simulation::GameAttribute{10}; }, [&] { yields.ClearProjectYields(); }};
    Check(!q.DoBuilds({}, query) && yields.project == 0xffffffffu && !yields.effects[2].project_q8,
          "production and unresolved references do not set a new project hash");
    GameCore::Definition::Yield yield{};
    yield.m_CollectionIndex = 3;
    GameCore::Definition::Project_YieldConversion conversion{};
    conversion.m_YieldReference = &yield;
    conversion.m_PercentOfProductionRate = -20;
    f.types[0].yield_conversions.m_Items = {nullptr, &conversion};
    Check(!q.DoBuilds({}, query) && yields.project == 125 && !yields.effects[3].project_q8,
          "clamped zero conversion still supplies project identity");
}

void CheckProjectCompletion() {
    ProjectFixture f;
    auto& q = f.q;
    auto& work = f.work;
    auto& def = f.types[0];
    const int consumed[]{1, 2};
    def.consumed_buildings = consumed;
    def.visual_building = 0;
    def.create_building = 2;
    Simulation::Test::ResolveCostGroup(def, "shared");
    work.move_capital_project = 0;
    q.SetConstructionPlot(0, 502);
    f.buildings.entries[1] = {503, 2, true};
    std::vector<int> log;
    work.move_capital = [&] {
        Check(q.projects_q8[0] == 2561 && q.Front(), "capital move before clearing");
        log.push_back(1);
    };
    work.remove_building = [&](int index) {
        Check(f.buildings.HasBuilding(0) && !q.Front() && q.previous_type_hash == 125,
              "visual present during removal callbacks");
        log.push_back(index == 1 ? 2 : 7);
    };
    work.create_building = [&](int index) {
        Check(!f.buildings.HasBuilding(1) && !f.buildings.IsPillaged(1) &&
              f.buildings.GetEraCreated(1) == -1 && index == 2, "consume before granting");
        f.buildings.SetBuildingLocation(index, 504);
        log.push_back(3);
    };
    work.player_signal = [&](int) { log.push_back(4); };
    work.game_signal = [&](int) { log.push_back(5); };
    work.report = [&](auto event, int, int visual) {
        Check(event == Simulation::ProjectEvent::finished && visual == 0 && f.buildings.HasBuilding(0),
              "report before visual removal");
        log.push_back(6);
    };
    Simulation::BuildProgressStatus status;
    Check(!q.CheckIfProjectFinished({}, status) && status.cost == 10, "unfinished project");
    q.projects_q8[0] = 2561;
    Check(q.CheckIfProjectFinished({}, status) && status.progress_q8 == 2561 && !q.projects_q8[0] &&
          f.stats.groups.at(GameCore::Utilities::MakeHash("shared")) == 1 && f.stats.GetNumProjectsAdvanced(0) == 1 &&
          !f.buildings.HasBuilding(0) && f.buildings.HasBuilding(2) &&
          log == std::vector<int>{1, 2, 3, 4, 5, 6, 7}, "project completion order");
    work.report = {};
    Check(q.PostCreateProject(1) && f.stats.GetNumProjectsAdvanced(1) == 1 &&
          f.stats.groups.size() == 1, "ungrouped project only updates statistics");
    f.buildings.RemoveBuilding(2);
    Check(f.buildings.GetBuildingLocation(2) == -1, "remove ordinary building locally");
}

struct RepairEffects final : Simulation::CityEndEffects {
    std::vector<Id> changed;
    void StartDestroy(Id, int) override {}
    std::span<const Id> DistrictOrder(Id) const override { return {}; }
    Simulation::TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
    void SignalBesieged(Id) override {}
    void NotifyBesieged(int, Id, Id) override {}
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int) const override { return true; }
    bool CanRaze(Id, int) const override { return true; }
    void ReportDamage(Id id, Id defense, int, int) override {
        Check(defense == Simulation::TurnDistrict::outer, "only outer damage changed");
        changed.push_back(id);
    }
};

void CheckProjectRepair() {
    ProjectFixture f;
    auto& q = f.q;
    RepairEffects effects;
    int garrison = 2, a = 9, b = 4, c = 18;
    Simulation::TurnDistrict first{1, garrison, a}, second{2, garrison, b}, incomplete{3, garrison, c};
    first.outer_max = second.outer_max = incomplete.outer_max = 20;
    py::DistrictState complete{0, true}, partial{1};
    Simulation::DistrictWork d1{complete, 1, 0, &first}, d2{complete, 2, 0, &second}, d3{partial, 3, 0, &incomplete};
    Simulation::DistrictWork* districts[]{&d1, nullptr, &d2, &d3};
    Simulation::OuterDefenseRepair repair{districts, effects, 2, 20, 10, 3};
    first.SetLastTurnDamaged(7);
    second.SetLastTurnDamaged(8);
    incomplete.SetLastTurnDamaged(12);
    Check(d1.GetLastTurnDamaged() == 7 && repair.GetLastTurnAnyDistrictDamaged() == 8,
          "latest damage ignores missing and incomplete districts");
    f.types[0].outer_repair = true;
    f.work.repair = &repair;
    Check(repair.GetHighestOuterDefenseDamage() == 9 && q.GetProjectProductionCost(0) == 4 &&
          !q.CanAdvance(0), "highest complete district damage and cooldown");
    repair.turn = 11;
    Check(q.CanAdvance(0) && !repair.ApplyOuterDefenseHealing(511) && a == 8 && b == 3 &&
          effects.changed == std::vector<unsigned>{1, 2}, "all complete districts receive whole healing");
    Simulation::BuildProgressStatus status;
    q.projects_q8[0] = 3 * 256 + 128;
    Check(!q.CheckIfProjectFinished({}, status) && status.progress_q8 == 896 && q.Front() &&
          !q.projects_q8[0] && a == 1 && b == 0 && c == 18 && garrison == 2,
          "partial repair multiplies before dropping fractions and clears progress");
    Check(q.GetProjectProductionCost(0) == 0 && !q.AddProgress({}, 1) && q.Front(),
          "zero estimated cost does not force completion");
    Check(q.AddProgress({}, 128) && !q.Front() && !a && !q.CanAdvance(0) &&
          f.stats.GetNumProjectsAdvanced(0) == 1, "final repair ends project");
}

void CheckMalformedState() {
    auto queue = Queue();
    queue.entries = {{{ProductionKind::building, 1}}};
    queue.overflow_q8 = 100;
    queue.salvage_q8 = 50;
    CheckThrows<std::out_of_range>([&] { queue.DoTurnActivate({1}, 50, 60); }, "bad queue index");
    Check(queue.overflow_q8 == 100 && queue.salvage_q8 == 50 && queue.entries.size() == 1,
        "rejected activation preserves queue");
    queue.entries.front().item = {static_cast<ProductionKind>(4), 0};
    Check(queue.GetCurrentBuildProgress() == 0 && queue.GetTurnsLeft({1}, 50) == -1,
        "unknown front query sentinels");
    CheckThrows<std::invalid_argument>([&] { queue.AddProgress({1}, 50); }, "unsupported order");
    CheckThrows<std::invalid_argument>([&] { queue.DoTurnActivate({1}, 50, 50); },
        "unsupported activation");
    Check(queue.overflow_q8 == 100 && queue.salvage_q8 == 50 && queue.entries.size() == 1,
        "rejected order preserves queue");
}

// Selected observations from original XP2 owner-zero captures, detailed in docs/production.md.
void CheckRecordedProduction() {
    struct Order {
        ProductionItem item;
        std::uint32_t hash;
        int cost;
        int selected;
        int generic;
    };
    for (const auto& [item, hash, cost, selected, generic] : std::array{
        Order{{ProductionKind::unit, 1}, 0x11d57532u, 50, 13313, 13057},  // Builder
        Order{{ProductionKind::unit, 20}, 0x6f961899u, 30, 8193, 7937},  // Scout
        Order{{ProductionKind::unit, 21}, 0xe9b57b30u, 40, 10753, 10497},  // Warrior
        Order{{ProductionKind::district, 2}, 0x71d9cd60u, 63, 16641, 16385},  // Campus
        Order{building, 0x874bf3a0u, 60, 14592, 14336},  // Monument
    }) {
        auto queue = Queue();
        const ProductionRules rules{cost, hash};
        std::array<Simulation::TrainingDefinition, 22> catalog{};
        Simulation::PlayerUnitProduction costs;
        Simulation::City starting_city{1, 0};
        Simulation::UnitTraining units{catalog, costs, &starting_city};
        if (item.kind == ProductionKind::unit) {
            queue.effects.units = &units;
            queue.unit_modifiers.resize(catalog.size());
            costs.entries.resize(catalog.size());
            catalog[item.index].cost = cost;
            catalog[item.index].domain = 2;
            catalog[item.index].combat = item.index == 1 ? 0 : item.index == 20 ? 10 : 20;
            Check(queue.CanTrain(item.index, 0, false), "archived builder-legality at population one");
        }
        if (item == building) {
            queue.DoTurnActivate({}, 1024, 1024);
            Check(queue.overflow_q8 == 1024, "empty city production");
        }
        queue.entries = {{item}};
        if (item == building) {
            queue.AddProgress(rules, 257, 129, true);
            Check(queue.GetCurrentBuildProgress() == 1281 && queue.overflow_q8 == 0,
                "Monument progress uses prior overflow");
        }
        Check(queue.AddProgress(rules, selected, generic, true), "recorded threshold");
        Check(queue.entries.empty() && !queue.HasProductionProgress(item)
            && queue.GetProgress(item) == 0 && queue.overflow_q8 == 257
            && queue.salvage_q8 == 0 && queue.previous_type_hash == hash,
            "recorded completion fields");
    }
    TrainingFixture fixture;
    auto& [queue, definitions, player, city, resources, training] = fixture;
    city.population = 2;
    definitions[0].population_cost = 1;
    Check(queue.CanTrain(0, 0, false), "archived Settler admission after population increase");
    int attempts = 0;
    training.create_unit = [&](int index, int formation) {
        Check(!index && !formation && city.population == 2, "Settler request before population cost");
        ++attempts;
        return std::nullopt; // No world factory in this test.
    };
    queue.entries = {{unit}};
    Check(!queue.AddProgress({80, 0xd0649d28u}, 20479) && queue.units_q8[0] == 20479,
        "Settler seeded one raw unit below completion");
    Check(queue.DoTurnActivate({80, 0xd0649d28u}, 1280, 1280), "Settler turn activation");
    Check(queue.entries.empty() && queue.units_q8[0] == 0 && queue.overflow_q8 == 1279
        && queue.previous_type_hash == 0xd0649d28u && city.GetPopulation() == 1 && attempts == 1,
          "Settler completion fields and population");
}

void CheckOperationRegistry() {
    using Manager = GameCore::City::Operations::Manager;
    using Base = GameCore::City::Operations::Build;
    using Expansion = GameCore::City::Operations::XP2::Build;
    auto base = Base::Create();
    auto expansion = Expansion::Create();
    GameCore::Unit::Commands::NameUnit::ClassParameters shared;
    Check(base->GetHash() == Simulation::CityBuildOperation::hash && expansion->GetHash() == base->GetHash() &&
          base->EditParameters(&shared) == &shared && base->GetParameters(&shared) == &shared &&
          !expansion->GetParameters(nullptr) && !expansion->EditParameters(nullptr), "Build factory and parameter views");
    Simulation::BuildParameters original;
    original.item = {Simulation::ProductionKind::unit, 22};
    original.SetBuildingType(4);
    original.SetDistrictType(5);
    original.SetProjectType(6);
    original.SetMilitaryFormationType(2);
    original.SetModifiers(0x80000005);
    original.raw_location = Simulation::PlotCoord{8, 9};
    Simulation::BuildParameters copied(original), moved(std::move(copied)), assigned, moved_again;
    assigned = original;
    moved_again = std::move(assigned);
    Check(original == moved && original == moved_again && copied == original && assigned == original,
          "Build copies all slots, coordinates and modifiers, including on move");
    std::weak_ptr<Simulation::BuildParameters> observer;
    {
        Simulation::BuildRequest request;
        request.parameters = Simulation::CityBuildOperation::MakeParameters();
        observer = request.parameters;
        Simulation::BuildRequest copy = request;
        request.parameters.reset();
        Check(observer.use_count() == 1, "request copy retains operation parameters");
    }
    Check(observer.expired(), "last request destroys operation parameters");
    Simulation::Components::Context parent;
    Simulation::Components::Game game(parent, {});
    Check(!Manager::Get(game) && !Manager::Edit(game), "operation registry initially absent");
    Manager::RegisterComponent(game, "CityOperations", [] { return Manager::CreateComponent().release(); });
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "CityOperations");
    auto* service = Manager::Edit(game);
    Check(service && Manager::Get(game) == service && game.city_operations_index == 0 &&
          game.city_operations_hash == GameCore::Utilities::MakeHash("CityOperations"), "operation component identity");
    Check(!service->GetHandler(0), "operation component constructed empty");
    service->Initialize(&game);
    Check(!service->parent, "operation initialization ignores its parent argument");
    service->RegisterOperations();
    Check(!service->GetHandler(0), "base registration empty");
    Simulation::CityBuildOperation::RegisterXP2(*service);
    service->Reset();
    service->UnregisterOperations();
    Check(dynamic_cast<Expansion*>(service->GetHandler(0)), "no-op hooks retain registry");
    service->Uninitialize();
    Check(!service->GetHandler(0), "component uninitialize clears registrations");

    constexpr auto hash = Simulation::CityBuildOperation::hash;
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    const auto& view = manager;
    Check(manager.build.GetOperationType() == 0 && dynamic_cast<Expansion*>(manager.GetHandler(0)) &&
          !manager.GetHandler(1), "stock registration replaces base at zero");
    manager.Uninitialize();
    Check(!manager.GetHandlerFromHash(hash) && !view.GetHandlerFromHash(hash) &&
          view.GetHandlerIDFromHash(hash) == -1 && manager.build.GetOperationType() == -1 &&
          view.GetHash(0) == UINT32_MAX, "uninitialization clears vector and hash map");
    auto other = Expansion::Create();
    other->hash = 0x90000000;
    other->Register(55);
    Check(other->GetHash() == 0x90000000 && other->GetType() == 55, "handler type stored separately from hash");
    manager.Register(std::move(other));
    Simulation::CityBuildOperation::RegisterBase(manager);
    Check(manager.GetHandler(0)->GetType() == 0 && manager.GetHandlerFromHash(hash) == view.GetHandler(1) &&
          !dynamic_cast<const Expansion*>(view.GetHandler(1)) && !view.GetHandler(-1) && view.GetHandlerIDFromHash(hash) == 1 &&
          view.GetHash(1) == hash && view.GetHash(hash) == hash &&
          view.GetHash(static_cast<int>(0x90000000)) == 0x90000000 && view.GetHash(12) == UINT32_MAX,
          "index lookup precedes fallback to registered hash");
    TrainingFixture f;
    f.definitions[0].domain = 2;
    f.player.banned = Simulation::PurchaseYield::production;
    Simulation::BuildRequest request;
    Check(manager.build.MakeUnit(0, 2, request) && request.operation == 1 &&
          manager.build.CanStartBase(f.queue, request) && manager.CanStart(f.queue, request) &&
          !manager.build.CanStart(f.queue, request), "base check ignores formation and production ban");
    manager.build.MakeUnit(0, request);
    Check(manager.build.StartBase(f.queue, request) && f.queue.GetSize() == 1 &&
          manager.Add(f.queue, request, request.mode) && f.queue.GetSize() == 2, "base insertion dispatch");
    Simulation::CityBuildOperation::RegisterXP2(manager);
    Check(dynamic_cast<const Expansion*>(view.GetHandlerFromHash(hash)) && manager.build.GetOperationType() == 1 &&
          !manager.GetHandler(2) && !manager.Add(f.queue, request, request.mode) && f.queue.GetSize() == 2,
          "old request resolves through replacement");
    request.operation = 0;
    Check(!manager.CanStart(f.queue, request), "alternate XP2 registration checks the production ban");
    f.player.banned = Simulation::PurchaseYield::none;
    Check(manager.CanStart(f.queue, request), "alternate XP2 registration accepts production after the ban");
    request.operation = 17;
    Check(!manager.CanStart(f.queue, request) && !manager.MakeParameters(request), "absent runtime handler");
    manager.Initialize(nullptr);
    Check(!manager.GetHandler(0) && !manager.GetHandlerFromHash(hash), "component initialization precedes registration");
    Simulation::CityBuildOperation::RegisterXP2(manager);
    manager.build.MakeUnit(0, request);
    f.training.requirements = [&](int, int, bool) { manager.Uninitialize(); return true; };
    Check(!manager.Add(f.queue, request, request.mode) && f.queue.GetSize() == 2,
          "handler lookup repeated after validation");
}

void CheckOperationFields() {
    using Mode = Simulation::BuildInsertMode;
    constexpr auto hash = Simulation::CityBuildOperation::hash;
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    TrainingFixture units;
    ProjectFixture projects;
    DistrictFixture districts;
    auto& q = units.queue;
    q.effects.districts = &districts.work;
    q.effects.projects = &projects.work;
    units.definitions[1].hash = 0x90012345;
    Simulation::BuildingDefinition def{.rules = {5, 120}};
    Simulation::BuildingProduction buildings{{&def, 1}};
    q.effects.buildings = &buildings;
    const auto& map = districts.map;
    Simulation::BuildRequest request;
    Check(request.operation == -1 && !request.flags && !manager.MakeParameters(request) &&
          !manager.MakeParameters(0, nullptr), "empty operation");
    Simulation::BuildParameters empty;
    Check(empty.item.index == -1 && empty.GetMilitaryFormationType() == -1 && !empty.modifiers &&
          empty.GetLocation() == -1, "fresh shared parameter values");
    Check(!manager.build.GetParameters(request) && !manager.build.EditParameters(request) &&
          manager.build.MakeParameters()->GetMilitaryFormationType() == -1, "no parameters until created");
    Check(manager.MakeParameters(0, &request) && request.operation == 0 &&
          request.parameters->item.index == -1 && static_cast<int>(request.parameters->item.kind) == -1,
          "type overload creates default parameters");
    manager.build.MakeBuilding(0, 503, request);
    auto copy = request;
    manager.build.EditParameters(copy)->modifiers = 8;
    Check(manager.build.GetParameters(request)->modifiers == 8 &&
          request.parameters->GetUnitType() == -1 && request.parameters->GetLocation() == 503,
          "request copies share the parameter block");
    Check(manager.MakeParameters(request) && copy.parameters->GetLocation() == 503 &&
          copy.parameters->modifiers == 8 && request.parameters->item.kind == ProductionKind::building &&
          request.parameters->plot == -1 && !request.parameters->modifiers, "reset parameters preserves subtype");
    manager.RegisterParameters();
    const Data::TypedVariantMap coords{{0x7323e97c, {3, 10}}, {0xea9d0af0, {3, 19}}, {0x3f4af922, {3, 11}}};
    const Data::TypedVariantMap direct{{0x53777b05, {2, 0}}, {0xea9d0af0, {3, 5}}};
    using GameCore::Utilities::FindVariant;
    Check(FindVariant(coords, 0x53777b05) == coords.FindVariant(0xea9d0af0) &&
          !FindVariant(coords, 0x8ec26d13) && FindVariant(direct, 0x53777b05) == direct.FindVariant(0x53777b05),
          "direct field wins even when zero, then aliases in registration order");
    Check(manager.GetHandler(0)->MakeRequest({{0x353b9141, {3, 0x80000000}}}, request) &&
          request.flags == 0x80000000, "base request flag bits");
    auto fields = coords;
    fields.SetVariant(0x7293d51a, 0x90012345);
    fields.SetVariant(0x7ec3eadf, 2);
    fields.SetVariant(0x97b20a17, 12);
    GameCore::City::BuildQueueNode expected{{ProductionKind::unit, 1}, 2, 503};
    expected.raw_location = Simulation::PlotCoord{19, 11};
    expected.modifiers = 12;
    Check(manager.build.MakeRequest(q, map, fields, request) &&
          *request.parameters == expected &&
          request.parameters->GetMilitaryFormationType() == 2 && request.parameters->GetUnitType() == 1 &&
          request.flags == 0x80000000 && request.parameters->modifiers == 12, "unit by hash with formation and coordinates");
    fields.SetVariant(0xb5361112, 120);
    expected.item = building;
    expected.formation = 0;
    Check(manager.MakeRequest(hash, q, map, fields, request) &&
          *request.parameters == expected, "building key wins over unit");
    const auto before = request.parameters;
    Check(!manager.MakeRequest(42, q, map, {}, request) && request.operation == -1 &&
          request.parameters == before, "unknown operation only overwrites type");
    const auto make = [&](Data::TypedVariantMap values) { return manager.MakeRequest(hash, q, map, values, request); };
    Check(make({{0x5fae19ef, {3, 123}}, {0x53777b05, {3, 4}}}) && *request.parameters == GameCore::City::BuildQueueNode{district} &&
          !request.parameters->modifiers, "district by hash, missing y leaves location unset");
    Check(make({{0xa803a54b, {3, 125}}}) && *request.parameters == GameCore::City::BuildQueueNode{project} &&
          make({{0xf89ea4e0, {3, 120}}}) && request.parameters->item == building &&
          make({{0x053af4ae, {3, 0x90012345}}}) && request.parameters->item.index == 1 &&
          !request.parameters->formation && !make({{0x053af4ae, {3, 123}}}) && !make({{0x053af4ae, {3, 125}}}),
          "generic parameter tries only building then unit");
    Check(!make({{0xb5361112, {3, 123}}, {0x8ec26d13, {3, 1}}}) && request.parameters->item.index == -1 &&
          !make({}) && !make({{0xac2fdc09, {3, 7}}, {0xa803a54b, {3, 0}}}), "bad explicit key, absent target, bad mode");
    const std::uint32_t mode_hashes[]{0, 0x97fea5c6, 0x39d9fbb1, 0x1609071a, 0xd3a03c77, 0xa7792282,
        0x53d9d24d, 0x2b00ae42, 0x6f471c0c, 0xb9dd137c, 0xf65158f0, 0xad93938e};
    for (int mode = 1; mode <= 11; ++mode) {
        request = {};
        Check(make({{0x4d2ec9a8, {3, mode_hashes[mode]}}, {0x2ebeeed3, {3, UINT32_MAX - 1}}, {0xa03d9c9a, {3, 4}},
                    {0xd6587e0d, {3, 3}}, {0xa803a54b, {3, 125}}}) && static_cast<int>(request.mode) == mode &&
              static_cast<int>(request.parameters->item.kind) ==
                  (mode >= 5 && mode <= 7 ? 7 : mode == 9 || mode == 10 ? mode - 1 : 3) &&
              request.index == (mode == 4 || mode == 7 ? -2 : mode >= 9 ? 4 : -1) &&
              request.source == (mode == 9 || mode == 10 ? 3 : -1), "insert hashes and signed indices");
    }
    request = {};
    Check(!make({{0xac2fdc09, {3, 0xd3a03c77}}}) && request.mode == Mode::insert_at &&
          !make({{0xac2fdc09, {3, 0xf65158f0}}, {0xa03d9c9a, {3, 3}}}) && request.mode == Mode::move &&
          request.index == 3 && request.source == -1, "failed edits retain earlier writes");
    Check(make({{0xac2fdc09, {3, 0xa7792282}}}) && manager.CanStart(q, request) &&
          !q.CanProduce(manager, request, false), "CanProduce excludes executable queue edits");
}

void CheckCanProduce() {
    using D = Simulation::ProductionDiagnostics;
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    TrainingFixture units;
    DistrictFixture districts;
    ProjectFixture projects;
    auto& q = units.queue;
    q.effects.projects = &projects.work;
    q.effects.districts = &districts.work;
    q.construction_plots = {-1};
    units.definitions[0].hash = 121;
    units.definitions[0].domain = 2;
    Simulation::BuildingDefinition def{.rules = {5, 120}, .completion = &projects.completion};
    Simulation::BuildingProduction buildings{{&def, 1}};
    q.effects.buildings = &buildings;
    Simulation::BuildRequest request;
    D out;
    out.AddString(13, {"prior", {1}});
    Check(!q.CanProduce(manager, request, false, &out) && !q.CanProduce(manager, 111, false, 503, &out) &&
          out.values.size() == 1 && std::get<D::Messages>(out.values.at(13)).front().arguments[0] == 1, "unknown definition is silent");
    for (auto item : {building, unit, district, project}) {
        if (item == building) manager.build.MakeBuilding(0, 503, request);
        if (item == unit) manager.build.MakeUnit(0, request);
        if (item == district) manager.build.MakeDistrict(0, 503, request);
        if (item == project) manager.build.MakeProject(0, request);
        Check(q.CanProduce(manager, request, true), "request overload validates its own category");
        request.parameters->item.index = -1;
        Check(!q.CanProduce(manager, request, true), "bad definition in request");
    }
    for (auto hash : {120u, 121u, 123u, 125u}) Check(q.CanProduce(manager, hash, true, 503), "hash lookup");
    def.rules.type_hash = 121;
    def.capital = true;
    Check(!q.CanProduce(manager, 121, true, 503) && !q.CanProduce(manager, 0, true, 503),
          "first matching category owns the result for hashes and indices");
    def.rules.type_hash = 120;
    units.definitions[0].prerequisite_population = 8;
    auto& messages = std::get<D::Messages>(out.values[D::failure]);
    manager.build.MakeUnit(0, request);
    Check(q.CanProduce(manager, 121, true, -1, &out) && !q.CanProduce(manager, request, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_POPULATION", {8}},
          "population only blocks execution");
    q.effects.delayed_death = true;
    Check(!q.CanProduce(manager, 121, true, -1, &out) && !q.CanProduce(manager, request, true, &out) &&
          messages.size() == 1, "dying city early rejection");
    q.effects.delayed_death = false;
    def.capital = false;
    def.rules.prerequisite_district = 2;
    Check(!q.CanProduce(manager, 120, false, -1, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_BUILDING_CONSTRUCT_REQUIRES_DISTRICT", {2}},
          "building admission receives the map");
    GameCore::Player::Instance district_owner{};
    districts.player.owner = &district_owner;
    districts.types[0].technology = 4;
    districts.types[0].civic = 7;
    Check(!q.CanProduce(manager, 123, true, 503, &out) && messages.size() == 4 &&
          messages[2] == Simulation::ProductionDiagnostic{"LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH", {4}} &&
          messages[3] == Simulation::ProductionDiagnostic{"LOC_DISTRICT_REPAIR_MISSING_PREREQ_CIVIC", {7}},
          "both zoning prerequisite failures append in order");
    projects.types[0].technology = 3;
    Check(!q.CanProduce(manager, 125, true, -1, &out) && messages.size() == 4, "project preview enforces technology");
    projects.types[0].technology = -1;
    projects.types[0].prerequisite_resource = 7;
    Check(q.CanProduce(manager, 125, true, -1, &out) && !q.CanProduce(manager, 125, false, -1, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT", {7}},
          "project preview skips late resource access");
    Check(q.entries.empty() && !q.overflow_q8, "eligibility probes do not enqueue");
}

void CheckTrainingSiteDiagnostics() {
    using D = Simulation::ProductionDiagnostics;
    TrainingFixture units;
    DistrictFixture districts;
    auto& def = units.definitions[0];
    auto& work = districts.work;
    units.queue.effects.districts = &work;
    def.domain = 2;
    D out;
    auto& messages = std::get<D::Messages>(out.values[D::failure]);
    const auto train = [&](bool preview = false) {
        messages.clear();
        return units.queue.CanTrain(0, 0, false, false, preview, false, &out);
    };
    def.trader = true;
    units.player.free_cities = true;
    Check(!train() && messages.empty(), "free cities reject traders silently");
    units.player.free_cities = false;
    Check(!train() && messages.front().key == "LOC_UNIT_TRAIN_FULL_TRADE_ROUTE_CAPACITY", "capacity failure");
    def.trader = false;
    districts.instance.plot = work.center;
    districts.state.complete = districts.state.pillaged = true;
    work.fallout_turns = [](int) { return 1; };
    work.district_occupied = [](int) { return true; };
    Check(!train() && messages == D::Messages{{"LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED"},
          {"LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED"}}, "center fallback ignores occupation");
    def.build_charges = 1;
    Check(train() && messages.empty(), "charges suppress center fallback messages");
    work.fallout_turns = {};
    Check(!train() && messages.empty(), "charges suppress even a blocking center damage message");
    work.fallout_turns = [](int) { return 1; };
    def.prerequisite_district = 0;
    Check(!train() && messages == D::Messages{{"LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED"},
          {"LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED"}, {"LOC_UNIT_TRAIN_REQUIRED_DISTRICT_OCCUPIED_BY_ENEMY"}},
          "required district emits each failure even with charges");
    def.prerequisite_district = -1;
    def.combat = 5;
    py::DistrictState state{1};
    state.complete = state.pillaged = true;
    Simulation::DistrictWork site{state, 503};
    site.military_domain = 2;
    work.districts.push_back(&site);
    Check(!train() && messages == D::Messages{{"LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_DESTROYED"},
          {"LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_CONTAMINATED"}, {"LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_OCCUPIED_BY_ENEMY"}},
          "combined site failures retain damage, fallout and occupation order");
    def.domain = site.military_domain = 0;
    districts.state.pillaged = false;
    Check(!train() && messages.size() == 3 && messages.front().key == "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED",
          "inland sea unit damage uses singular district message");
}

void CheckDiagnosticStrings() {
    using D = Simulation::ProductionDiagnostics;
    D out;
    int conversions = 0;
    out.to_utf8 = [&](const Simulation::ProductionDiagnostic& value) {
        Check(std::get<D::Messages>(out.values.at(D::warning)).size() == std::size_t(conversions),
              "lookup and vector creation precede UTF-8 conversion");
        ++conversions;
        return value.key + " " + std::to_string(value.arguments.at(0));
    };
    Simulation::ProductionDiagnostic message{"é", {3}};
    out.AddString(D::warning, message);
    message.arguments[0] = 4;
    out.AddString(D::warning, message);
    out.values[D::army] = false;
    out.AddString(D::army, message);
    const auto& messages = std::get<D::Messages>(out.values.at(D::warning));
    Check(!message.utf8 && conversions == 2 && messages.size() == 2 && messages[0].utf8 == "é 3" &&
          messages[1].utf8 == "é 4" && !std::get<bool>(out.values.at(D::army)),
          "append copied messages in order and skip conversion for a scalar field");
}

void CheckProductionDiagnostics() {
    GameCore::Requirements::Results r;
    Check(!r.meets_requirements && !r.blocked && !r.resumed &&
          r.prerequisites == std::array<std::int32_t, 3>{-1, -1, -1} &&
          r.missing_building_type == -1 && r.civic == -1 && r.district == -1 &&
          r.adjacent_district == -1 && r.population == 0 && r.technology == -1 &&
          !r.already_built && !r.occupied && !r.pillaged && !r.contaminated &&
          !r.district_occupied && !r.needs_great_work_building && !r.needs_relic_slot &&
          !r.needs_pantheon && r.gold_q8 == 0, "building, district and currency defaults");
    Check(!r.needs_own_tile && !r.needs_different_owner_tile && !r.needs_unowned_tile &&
          !r.needs_adjacent_owned_tile && !r.needs_visible_luxury && !r.needs_no_military_unit &&
          !r.needs_military_unit && r.domain == -1 && !r.needs_adjacent_barbarian &&
          r.formation == -1 && !r.needs_incomplete_space_project && !r.needs_adjacent_mountain &&
          !r.needs_on_or_adjacent_natural_wonder && r.on_or_adjacent_feature == -1 &&
          r.city_great_work_object == -1 && !r.needs_incomplete_wonder && !r.shortage &&
          !r.needs_location && !r.needs_not_played && !r.needs_unit_name &&
          r.military_unit_range == -1 && !r.needs_nearby_valid_unit && !r.needs_enemy_territory &&
          !r.needs_city_state_territory && !r.needs_non_hostile_territory &&
          !r.needs_suzerain_territory && !r.needs_experience_eligible_unit, "placement and unit defaults");
    using D = Simulation::ProductionDiagnostics;
    D out;
    out.values[D::corps] = true;
    out.AddString(D::corps, {"ignored"});
    Check(std::get<bool>(out.values.at(D::corps)), "string append leaves a nonvector value alone");
    auto& messages = std::get<D::Messages>(out.values[D::failure]);
    TrainingFixture unit;
    unit.definitions[0].domain = 2;
    unit.definitions[0].strategic_resource = 0;
    unit.player.entries[0].resource_cost = 4;
    auto& stock = unit.resources.Stock()[0];
    stock.amounts[0] = 3;
    stock.reserved = 1;
    Check(!unit.queue.CanTrain(0, 0, false, false, false, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL", {2, 0}},
          "unreserved unit stock supplies the shortage");
    DistrictFixture district;
    unit.queue.effects.districts = &district.work;
    unit.definitions[0].prerequisite_district = 0;
    Check(!unit.queue.CanTrain(0, 0, false, false, false, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_UNIT_TRAIN_REQUIRES_DISTRICT", {0}},
          "training rejects incomplete district before checking resources");
    district.state.complete = true;
    district.state.pillaged = true;
    district.work.fallout_turns = [](int) { return 7; };
    Check(!district.q.CanZone(0, 503, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED", {7}},
          "repair diagnostics read remaining fallout turns");
    district.work.flooded = [](int) { return true; };
    Check(!district.q.CanZone(0, 503, false, &out) &&
          messages.back().key == "LOC_DISTRICT_REPAIR_LOCATION_FLOODED", "flooding precedes fallout");
    ProjectFixture projects;
    auto& q = projects.q;
    auto& work = projects.work;
    auto& def = projects.types[0];
    q.effects.districts = &district.work;
    def.prerequisite_district = 0;
    Check(q.CanAdvance(0, false, true, &out) && !q.CanAdvance(0, false, false, &out) &&
          messages.back().key == "LOC_PROJECT_ADVANCE_LOCATION_PILLAGED", "preview skips project district damage");
    district.state.pillaged = false;
    Check(!q.CanAdvance(0, false, false, &out) && messages.back().key == "LOC_PROJECT_ADVANCE_LOCATION_CONTAMINATED",
          "project fallout check follows damage");
    district.work.fallout_turns = {};
    Simulation::ProjectStartCost costs[]{{0, 0, 4}, {0, 1, 8}};
    work.costs = costs;
    messages.clear();
    Check(!q.CanAdvance(0, false, false, &out) && messages.size() == 1 &&
          messages.front() == Simulation::ProductionDiagnostic{"LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT", {4, 0}},
          "project stops at first shortage");
    work.costs = {};
    def.required_building = 0;
    def.prerequisite_building = 0;
    Simulation::BuildingProduction catalog{{}};
    q.effects.buildings = &catalog;
    catalog.build_building = [](int) { return -1; };
    Check(q.CanAdvance(0, false), "missing replacement skips both project building references");
    catalog.build_building = [](int) { return 1; };
    projects.buildings.SetBuildingLocation(1, 502);
    projects.buildings.entries[1].pillaged = true;
    Check(q.CanAdvance(0, false, true) && !q.CanAdvance(0, false, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_PROJECT_FAILED_PREREQ_PILLAGED", {1}},
          "base project building repair check uses replacement");
    projects.buildings.entries[1].pillaged = false;
    def.hero = true;
    def.product_resource = 3;
    std::vector<int> calls;
    work.hero_requirements = [&](int index, bool preview, D* target) {
        Check(target == &out && index == 0, "hero check receives diagnostics");
        calls.push_back(preview ? -1 : 1);
        return true;
    };
    work.products_allowed = [&] { calls.push_back(2); return true; };
    work.corporation = [&](int resource, bool final, D* target) {
        Check(resource == 3 && target == (final ? &out : nullptr), "only final corporation check receives map");
        calls.push_back(final ? 6 : 3);
        return true;
    };
    work.can_create_product = [&](int) { calls.push_back(4); return true; };
    work.product_slot = [&] { calls.push_back(5); return true; };
    Check(q.CanAdvance(0, false, true, &out) && calls == std::vector{-1, 2, 3}, "preview checks local corporation");
    calls.clear();
    Check(q.CanAdvance(0, true, false, &out) && calls == std::vector{1, 2, 3, 2, 4, 5, 6},
          "queued project still checks product limits");
    work.can_create_product = [](int) { return false; };
    Check(!q.CanAdvance(0, false, false, &out) && messages.back().key == "LOC_PROJECT_FAILURE_MAX_PRODUCTS_REACHED",
          "product limit preempts building slots");
    work.can_create_product = [](int) { return true; };
    work.product_slot = [] { return false; };
    Check(!q.CanAdvance(0, false, false, &out) && messages.back().key == "LOC_PROJECT_FAILURE_NO_BUILDING_FOR_PRODUCT",
          "missing product slot");
}

void CheckBuildRequests() {
    Simulation::CityBuildOperation build;
    Simulation::BuildRequest request;
    Check(!request.parameters && request.mode == Simulation::BuildInsertMode::back &&
          request.index == -1 && request.source == -1, "fresh request appends");
    request.index = 2;
    request.source = 5;
    request.mode = Simulation::BuildInsertMode::replace_at;
    Check(build.MakeUnit(4, 2, request) && *request.parameters == GameCore::City::BuildQueueNode{{ProductionKind::unit, 4}, 2},
          "unit request with army");
    Check(build.MakeUnit(0, request) && *request.parameters == GameCore::City::BuildQueueNode{unit}, "default formation");
    Check(build.MakeBuilding(0, 521, request) && *request.parameters == GameCore::City::BuildQueueNode{building, 0, 521},
          "building location");
    Check(build.MakeBuilding(0, request) && *request.parameters == GameCore::City::BuildQueueNode{building},
          "unplaced building resets old plot");
    Check(build.MakeDistrict(0, 503, request) && *request.parameters == GameCore::City::BuildQueueNode{district, 0, 503},
          "district retains location");
    Check(build.MakeProject(0, request) && *request.parameters == GameCore::City::BuildQueueNode{project} &&
          request.index == 2 && request.source == 5 && request.mode == Simulation::BuildInsertMode::replace_at,
          "new parameters leave insert fields alone");
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    manager.Uninitialize();
    build = manager.build;
    Check(!build.MakeUnit(1, request) && !build.MakeUnit(1, 2, request) &&
          !build.MakeBuilding(0, request) && !build.MakeBuilding(0, 502, request) &&
          !build.MakeProject(1, request) && !build.MakeDistrict(1, 501, request) &&
          *request.parameters == GameCore::City::BuildQueueNode{project}, "missing handler leaves request intact");
}

void CheckBuildDispatch() {
    using Mode = Simulation::BuildInsertMode;
    TrainingFixture f;
    auto& queue = f.queue;
    GameCore::Phase::Processor turns;
    turns.phase = 0;
    auto& player = turns.players[0];
    player.active = player.human = true;
    GameCore::City::Operations::Manager manager{turns, 0};
    Simulation::BuildRequest request;
    auto& build = manager.build;
    Check(!build.CanStart(queue, request) && !build.Start(queue, request), "null build parameters");
    build.MakeUnit(0, 2, request);
    f.definitions[0].combat = 1;
    f.definitions[0].domain = 2;
    queue.unit_modifiers[0].formation_discount_q8 = 1;
    std::vector<int> checks;
    f.training.requirements = [&](int index, int formation, bool queued) {
        Check(index == 0, "training receives requested type");
        checks.push_back(formation + 10 * queued);
        return true;
    };
    turns.phases[0].segment->strategic = false;
    Check(!manager.CanStart(queue, request) && !manager.Add(queue, request, Mode::back) && checks.empty(),
          "active owner needs strategic commands");
    player.active = false;
    manager.paused = true;
    Check(!manager.CanStart(queue, request) && checks.empty(), "pause blocks human even when inactive");
    f.definitions[0].technology = 0;
    Check(!manager.CanStart(queue, request, true), "preview still needs technology");
    f.definitions[0].technology = -1;
    Check(manager.CanStart(queue, request, true) && checks.empty(), "preview bypasses phase and pause");
    player.human = false;
    f.player.banned = Simulation::PurchaseYield::production;
    Simulation::ProductionDiagnostics out;
    Check(!build.CanStart(queue, request, false, &out) && checks == std::vector{2} &&
          std::get<Simulation::ProductionDiagnostics::Messages>(out.values.at(0x87150719)).front().key ==
              "LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_PRODUCTION" &&
          std::get<bool>(out.values.at(0x3652555a)) && std::get<bool>(out.values.at(0x5b6ee26b)),
          "production ban follows training");
    f.definitions[0].formation_class = 2;
    checks.clear();
    Check(manager.CanStart(queue, request) && checks == std::vector{2}, "class 2 exemption, inactive AI");
    queue.entries = {{building}};
    request.mode = Mode::replace_all;
    checks.clear();
    Check(manager.Add(queue, request, Mode::back) && checks == std::vector{2, 0, 12} &&
          queue.GetSize() == 1 && queue.Front()->formation == 2, "manager uses request mode and three formations");
    f.training.requirements = [](int, int formation, bool) { return formation != 0; };
    const auto before = queue.entries;
    Check(build.CanStart(queue, request) && !build.Start(queue, request) &&
          !manager.Add(queue, request, Mode::back) && queue.entries == before,
          "Start failure in formation zero preserves previous order");
    for (int type : {-1, 4, 5, 6, 7, 8, 9, 10}) {
        request.parameters->item = {static_cast<ProductionKind>(type), -1};
        request.mode = Mode::remove_front;
        const bool edit = type >= 7 && type <= 9;
        Check(build.CanStart(queue, request) == edit && build.Start(queue, request) == edit,
              "matching subtype switches");
    }
    Check(queue.entries.empty(), "edit subtype removes front");
}

void CheckBuildEdits() {
    using Mode = Simulation::BuildInsertMode;
    auto q = Queue();
    std::vector<int> log;
    for (auto& front : q.effects.new_front) front = [&] { log.push_back(10); return true; };
    q.effects.report_inserted = [&](int index) { log.push_back(index); };
    q.effects.report_removed = [&](int index) { log.push_back(index + 20); };
    q.effects.release_reservation = [&](const auto&) { log.push_back(30); };
    q.effects.choose_production = [&] { log.push_back(40); };
    q.effects.report = [&](auto change) { log.push_back(change == Simulation::QueueChange::cleared ? 50 : 60); };
    q.previous_type_hash = 55;
    Check(!q.AddOrder({unit}, Mode::swap, 0, 0) && !q.previous_type_hash, "empty edit clears previous hash");
    Check(q.AddOrder({unit}, Mode::back) && log == std::vector{10, 60}, "first append runs front");
    log.clear();
    q.previous_type_hash = 77;
    Check(q.AddOrder({project}, Mode::insert_at, 8) && q.AddOrder({district}, Mode::insert_at, 1) &&
          q.AddOrder({building}, Mode::replace_at, 3) && q.previous_type_hash == 77 &&
          log == std::vector{1, 1, 3}, "clamp large indices, append at end and report actual slot");
    const auto before = q.entries;
    Check(!q.AddOrder({unit}, Mode::move, -1, 0) && !q.AddOrder({unit}, Mode::swap, 0, 4) &&
          !q.AddOrder({unit}, Mode::move, 1, 1) && q.entries == before, "bad queue edits");
    log.clear();
    Check(q.AddOrder({unit}, Mode::move, 3, 1) && q.entries[3].item == district &&
          q.entries[1].item == project && log == std::vector{3}, "move forward, preserve intervening order");
    log.clear();
    Check(q.AddOrder({unit}, Mode::move, 0, 2) && q.Front()->item == building &&
          q.entries[1].item == unit && log == std::vector{30, 10, 60}, "move backward releases old front");
    log.clear();
    Check(q.AddOrder({unit}, Mode::swap, 1, 0) && q.Front()->item == unit &&
          q.entries[1].item == building && log == std::vector{30, 10, 60}, "swap front");
    log.clear();
    Check(q.AddOrder({project}, Mode::replace_at, -3) && q.GetSize() == 4 &&
          log == std::vector{30, 10, 60}, "negative replace targets first slot");
    log.clear();
    Check(q.AddOrder({unit}, Mode::insert_at, -1) && q.GetSize() == 5 &&
          log == std::vector{10, 60}, "front insertion skips old reservation release");
    log.clear();
    q.Remove(Mode::remove_at, -1);
    q.Remove(Mode::remove_at, 99);
    q.Remove(Mode::remove_back);
    Check(q.GetSize() == 3 && log == std::vector{19, 24, 24}, "negative no-op, capped last and old size");
    log.clear();
    Check(q.AddOrder({unit}, Mode::remove_at, 0) && q.Front()->item == project &&
          log == std::vector{30, 20, 10, 60}, "remove before checking next");
    log.clear();
    Check(q.AddOrder({unit}, Mode::replace_all) && !q.previous_type_hash &&
          log == std::vector{30, 50, 10, 60}, "clear before replacing with one order");
    log.clear();
    q.Remove(Mode::remove_at, -1);
    Check(!q.Front() && log == std::vector{30, 50, 40}, "singleton clears and requests decision");
    log.clear();
    q.RemoveAll();
    Check(q.AddOrder({unit}, Mode::remove_back) && log.empty(), "empty removal succeeds silently");
    q.entries = {{project}, {unit}};
    q.RemoveAll();
    Check(!q.Front() && log == std::vector{30, 50}, "RemoveAll omits decision");
}

void CheckConstruction() {
    using Mode = Simulation::BuildInsertMode;
    auto q = Queue();
    q.construction_plots = {-1};
    GameCore::City::Buildings buildings;
    buildings.entries.resize(3);
    GameCore::Player::Resources resources{Simulation::Economic{100}, {std::nullopt}};
    auto& stock = resources.Stock()[0];
    const Simulation::BuildingStartCost costs[]{{1, 0, 22}, {0, -1, 10}, {0, 0, 3}};
    Simulation::BuildingWork work{.costs = costs, .resources = &resources, .center = 502};
    Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 1, .work = &work};
    Simulation::BuildingDefinition definition{.rules = {5, 123}, .completion = &completion};
    Simulation::BuildingProduction production{{&definition, 1}};
    q.effects.buildings = &production;
    Simulation::ConstructionResults result;
    stock.amounts[0] = 4;
    stock.reserved = 2;
    Check(!q.CanConstruct(0, result) && result.shortage && !q.CanConstruct(0, -1) &&
          q.CanConstruct(0, result, true) && q.CanConstruct(0, -1, false, {}, true),
          "queued eligibility bypasses unreserved stock");
    Simulation::ProductionDiagnostics out;
    auto& messages = std::get<Simulation::ProductionDiagnostics::Messages>(out.values[Simulation::ProductionDiagnostics::failure]);
    Check(!q.CanConstruct(0, -1, false, {}, false, &out) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT_PARTIAL", {1, 0}},
          "building diagnostics use unscaled unreserved stock");
    stock.reserved = 0;
    definition.capital = true;
    Check(!q.CanConstruct(0, -1), "capital blocked");
    definition.capital = false;
    const int prerequisites[]{1, 2};
    definition.prerequisites = prerequisites;
    Check(!q.CanConstruct(0, -1, false, {}, false, &out) && q.CanConstruct(0, -1, true) &&
          messages.back() == Simulation::ProductionDiagnostic{"LOC_BUILDING_CONSTRUCT_REQUIRES_TWO_BUILDINGS", {1, 2}},
          "preview bypasses missing buildings");
    buildings.SetBuildingLocation(2, 502);
    Check(q.CanConstruct(0, -1), "one intact prerequisite suffices");
    buildings.entries[2].pillaged = true;
    Check(!q.CanConstruct(0, result) && result.missing_building, "pillaged prerequisite");
    buildings.entries[2].pillaged = false;
    auto other = Queue();
    GameCore::City::BuildQueue* cities[]{&q, &other};
    production.cities = cities;
    other.construction_plots = {503};
    definition.max_world = 1;
    Check(!q.CanConstruct(0, -1), "other city has world instance under construction");
    definition.max_world = -1;
    definition.max_player = 1;
    Check(q.CanConstruct(0, -1), "player limit counts active fronts only");
    other.entries = {{building}};
    Check(!q.CanConstruct(0, -1), "player limit reached");
    other.entries.clear();
    q.entries = {{building}};
    Check(q.OnNewFrontBuilding() && stock.reserved == 3 && q.GetConstructionPlot(0) == 502,
          "building reserves unscaled start cost before placement");
    q.RemoveReservedResources(q.Front());
    Check(!stock.reserved, "direct release");
    q.Clear();
    Simulation::CityBuildOperation build;
    Simulation::BuildRequest request;
    build.MakeBuilding(0, request);
    Check(build.CanStart(q, request) && build.Start(q, request) && stock.reserved == 3,
          "building dispatch reserves");
    Check(!q.AddProgress(definition.rules, 256) && q.buildings_q8[0] == 256 &&
          stock.amounts[0] == 1 && !stock.reserved, "first progress releases and charges");
    definition.technology = 4;
    Check(q.CanConstruct(0, result) && result.resumed && result.technology == 4 &&
          !q.CanConstruct(0, 502), "saved construction can progress despite missing tech but cannot be selected");
    definition.civic = 6;
    Check(!q.CanConstruct(0, 502, true, {.ignore_tech = true}) &&
          !q.CanConstruct(0, 502, true, {.ignore_civic = true}) &&
          q.CanConstruct(0, 502, true, {.ignore_tech = true, .ignore_civic = true}) &&
          q.CanConstruct(0, 502, false, {.ignore_tech = true, .ignore_civic = true}),
          "research bypass flags apply independently on preview and resume");
    definition.technology = definition.civic = -1;
    Check(q.CanConstruct(0, -1), "saved site bypasses new-order stock check");
    production.enemy_present = [](int plot) { return plot == 502; };
    Check(!q.CanConstruct(0, result, true), "hostile occupancy blocks saved site");
    production.enemy_present = {};
    q.AddOrder({unit}, Mode::back);
    q.effects.new_front[0] = [] { return true; };
    q.effects.rules_for = [](const auto&) { return ProductionRules{8, 5}; };
    production.banned = [](int) { return true; };
    Check(!q.AddProgress(definition.rules, 300) && q.Front()->item == unit && q.units_q8[0] == 300 &&
          q.buildings_q8[0] == 256, "invalidated building gives current production to next front");
    q.entries = {{building}};
    int decisions = 0;
    q.effects.choose_production = [&] { ++decisions; };
    Check(!q.AddProgress(definition.rules, 100, 77, true) && !q.GetSize() && q.overflow_q8 == 77 && decisions == 2,
          "invalidated final order checks decision twice and banks generic yield");
}

void CheckPlayerBuildings() {
    std::array<Simulation::BuildingDefinition, 8> defs{};
    const int civilization[]{10}, leader[]{11}, bases[]{1, 3, -1}, later[]{6};
    const std::pair<int, int> overrides[]{{1, 5}};
    defs[0].trait = 10;
    defs[0].replaces = bases;
    defs[2].trait = 11;
    defs[2].replaces = later;
    defs[3].unlocks_from_effect = true;
    defs[4].obsolete_chronology = 2;
    defs[5].trait = 12;
    defs[7].obsolete_chronology = 3;
    Simulation::BuildingTraits traits{civilization, leader, 2};
    Simulation::PlayerBuildingProduction player;
    player.SetCanEverConstruct(defs, {});
    Check(player.build_buildings == std::vector<int>(defs.size(), -1) &&
          !player.CanEverConstruct(-1) && player.GetBuildBuilding(-2) == -1, "missing player definitions");
    Check(player.ObsoleteWonders(traits, &defs[4]) && !player.ObsoleteWonders(traits, &defs[7]) &&
          !player.ObsoleteWonders({}, &defs[4]) && !player.ObsoleteWonders(traits, nullptr),
          "obsolete at starting chronology, not before");
    player.SetCanEverConstruct(defs, traits);
    Check(player.build_buildings == std::vector{0, 0, 2, -1, -1, -1, 2, 7} &&
          player.CanEverConstruct(0) && !player.CanEverConstruct(1) && player.GetBuildBuilding(6) == 2,
          "traits replace later rows except effect-only buildings");
    traits.overrides = overrides;
    player.SetCanEverConstruct(defs, traits);
    Check(player.GetBuildBuilding(1) == 5 && player.GetBuildBuilding(0) == 5 && player.CanEverConstruct(5),
          "explicit replacement overrides unique building and enables destination");

    auto q = Queue(), other = Queue();
    GameCore::City::Buildings own, theirs;
    own.entries.resize(defs.size());
    theirs.entries.resize(defs.size());
    Simulation::BuildingWork work{.center = 502};
    Simulation::BuildingStats stats{{0}};
    Simulation::BuildingCompletion completion{.buildings = own, .game_era = 1, .stats = &stats, .work = &work};
    for (auto& def : defs) def.completion = &completion;
    Simulation::BuildingProduction catalog{defs};
    catalog.player = &player;
    q.effects.buildings = &catalog;
    q.buildings_q8.resize(defs.size());
    q.construction_plots.assign(defs.size(), -1);
    Simulation::BuildingCompletion second{.buildings = theirs, .game_era = 1, .stats = &stats, .work = &work};
    auto other_defs = defs;
    for (auto& def : other_defs) def.completion = &second;
    Simulation::BuildingProduction other_catalog{other_defs};
    other_catalog.player = &player;
    other.effects.buildings = &other_catalog;
    GameCore::City::BuildQueue* cities[]{&q, &other};
    player.cities = cities;
    Simulation::ConstructionResults result;
    Check(!q.CanConstruct(1, result) && result.blocked && q.CanConstruct(1, result, false, {.use_replacement = true}) &&
          q.CanConstruct(1, -1, false, {.use_replacement = true}), "replacement opt-in in both overloads");
    Check(q.CreateBuilding(1, 502, 100, true, false) && own.HasBuilding(5) && !own.HasBuilding(1),
          "creation shares player table");
    const int required[]{1, 4};
    defs[7].prerequisites = required;
    Check(q.CanConstruct(7, result), "replacement supplies base prerequisite");
    work.exclusive = required;
    Check(!q.CanConstruct(7, result) && result.blocked, "replacement excludes other building");
    work.exclusive = {};
    defs[7].max_player = 1;
    theirs.entries[7] = {503, 1, true};
    Check(player.GetNumBuildings(7) == 1 && player.GetNumBuildings(1) == 0 &&
          !q.CanConstruct(7, -1), "pillaged building counts toward player limit");
    theirs.entries[7] = {};
    defs[7].max_world = 1;
    stats.counts.resize(defs.size());
    stats.counts[7] = 1;
    Check(stats.GetNumBuildings(7) == 1 && !q.CanConstruct(7, -1), "global count comes from live stats");
    stats.counts[7] = 0;
    Check(q.CanConstruct(7, -1), "global count released");

    const ProductionItem item{ProductionKind::building, 7};
    q.entries = {{item}, {item}};
    q.SetConstructionPlot(7, 502);
    q.buildings_q8[7] = 55;
    other.entries = {{unit}, {item}};
    int requests = 0;
    q.effects.choose_production = [&] { ++requests; };
    player.SetCityProductionBanned(-1, true);
    player.SetCityProductionBanned(7, true);
    Check(q.entries.empty() && !q.HasBuildingBeenPlaced(7) && !q.buildings_q8[7] && requests == 2 &&
          other.GetSize() == 2 && !q.CanConstruct(7, -1) && !player.IsCityProductionBanned(-1),
          "ban cancels all matching orders only in cities producing that building");
    player.SetCityProductionBanned(7, true);
    player.SetCityProductionBanned(7, false);
    Check(player.IsCityProductionBanned(7), "one ban remains");
    player.SetCityProductionBanned(7, false);
    Check(q.CanConstruct(7, -1) && other.RemoveBuilding(7) && !other.RemoveBuilding(7) &&
          other.GetSize() == 1 && other.Front()->item == unit, "direct removal preserves unrelated front");
    defs[7].rules.prerequisite_district = 2;
    player.SetDistrictBuildingBanned(-1, true);
    player.SetDistrictBuildingBanned(2, true);
    player.SetDistrictBuildingBanned(2, true);
    player.SetDistrictBuildingBanned(2, false);
    Check(player.IsDistrictBuildingBanned(2) && !player.IsDistrictBuildingBanned(-1) &&
          !q.CanConstruct(7, result) && result.blocked, "district ban precedes prerequisite");
    player.SetDistrictBuildingBanned(2, false);
    Check(!q.CanConstruct(7, result) && !result.blocked && result.district == 2, "last district ban removed");
}

void CheckBuildingDistricts() {
    DistrictFixture f;
    auto& q = f.q;
    q.entries.clear();
    q.construction_plots = {-1};
    GameCore::City::Buildings owned;
    owned.entries.resize(5);
    Simulation::BuildingWork work{.center = 502};
    Simulation::BuildingCompletion completion{.buildings = owned, .game_era = 1, .work = &work};
    std::array<Simulation::BuildingDefinition, 5> defs{};
    for (auto& def : defs) def.completion = &completion;
    Simulation::BuildingProduction catalog{defs};
    Simulation::PlayerBuildingProduction player;
    player.build_buildings = {0, 1, 2, 3, 4};
    catalog.player = &player;
    q.effects.buildings = &catalog;
    auto& def = defs[0];
    Simulation::ConstructionResults result;
    const int needed[]{1, 2, 3, 4};
    def.prerequisites = needed;
    Check(!q.CanConstruct(0, result) && result.prerequisites == std::array{1, 2, 3} &&
          q.CanConstruct(0, -1, false, {.ignore_buildings = true}), "three reported alternatives");
    owned.SetBuildingLocation(4, 502);
    Check(q.CanConstruct(0, result) && result.prerequisites == std::array{-1, -1, -1},
          "fourth alternative still sufficient");
    defs[1].outer_defense_hp = 100;
    Check(!q.CanConstruct(0, result) && result.blocked && !q.CanConstruct(0, -1, true),
          "wall prerequisite is mandatory even for preview");
    owned.SetBuildingLocation(1, 502);
    RepairEffects effects;
    int garrison = 0, damage = 3;
    Simulation::TurnDistrict combat{3, garrison, damage};
    f.instance.combat = &combat;
    f.state.complete = true;
    Simulation::OuterDefenseRepair defense{f.work.districts, effects, 2, 100, 20, 3};
    catalog.defense = &defense;
    Check(!q.CanConstruct(0, result) && result.prerequisites[0] == 1 && !result.blocked &&
          !q.CanConstruct(0, -1) && q.CanConstruct(0, -1, true) &&
          q.CanConstruct(0, result, false, {.ignore_buildings = true}), "damaged wall blocks upgrade");
    using D = Simulation::ProductionDiagnostics;
    D out;
    auto& messages = std::get<D::Messages>(out.values[D::failure]);
    combat.SetLastTurnDamaged(19);
    Check(!q.CanConstruct(0, -1, false, {}, false, &out) &&
          messages == D::Messages{{"LOC_BUILDING_CONSTRUCT_REQUIRE_WALL_REPAIR", {1}},
                                  {"LOC_BUILDING_CONSTRUCT_TURNS_UNTIL_CAN_BE_REPAIRED", {1, 2}}},
          "wall upgrade reports repair and remaining cooldown in order");
    messages.clear();
    defense.turn = 22;
    Check(!q.CanConstruct(0, -1, false, {}, false, &out) &&
          messages == D::Messages{{"LOC_BUILDING_CONSTRUCT_REQUIRE_WALL_REPAIR", {1}}},
          "cooldown equality suppresses countdown but cannot repair the wall");
    messages.clear();
    damage = 0;
    def.outer_defense_strength = 1;
    player.urban_defenses = 2;
    Check(player.GetCityUrbanDefenses() == 2 && !q.CanConstruct(0, -1), "urban defenses block wall");
    player.urban_defenses = 0;
    const int districts[]{0, 0, -1};
    f.player.build_districts = districts;
    Check(f.player.GetBuildDistrict(1) == 0 && f.player.GetBuildDistrict(-1) == -1 &&
          f.player.GetBuildDistrict(2) == -1, "resolved district table");
    def.adjacent_district = 1;
    def.rules.prerequisite_district = 1;
    Check(q.CanConstruct(0, result) && result.adjacent_district == -1 && result.district == -1,
          "both districts resolve through alternative");
    f.state.complete = false;
    Check(!q.CanConstruct(0, result) && result.adjacent_district == 0 && result.district == 0 &&
          !q.CanConstruct(0, -1, true), "incomplete district blocks preview");
    def.rules.prerequisite_district = -1;
    Check(q.CanConstruct(0, result) && result.adjacent_district == 0 && q.CanConstruct(0, -1),
          "missing adjacent district only sets diagnostic");
    f.state.complete = true;
    f.state.pillaged = true;
    combat.contaminated = true;
    f.work.occupied_by_enemy = [](int plot, bool flag) { return flag && plot == 503; };
    Check(!q.CanConstruct(0, result) && result.pillaged && result.contaminated && result.occupied &&
          !q.CanConstruct(0, -1) && q.CanConstruct(0, -1, true), "adjacent conditions accumulate");
    f.state.pillaged = combat.contaminated = false;
    def.prerequisites = std::span{needed}.subspan(1);
    owned.entries[4] = {};
    Check(!q.CanConstruct(0, -1, false, {}, false, &out) &&
          messages == D::Messages{{"LOC_BUILDING_CONSTRUCT_REQUIRES_THREE_BUILDINGS", {2, 3, 4}}},
          "missing prerequisites take precedence over enemy occupation");
    messages.clear();
    Check(!q.CanConstruct(0, -1, false, {.ignore_buildings = true}, false, &out) &&
          messages == D::Messages{{"LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY"}},
          "bypassing prerequisites exposes the occupation failure");
    def.prerequisites = needed;
    f.state.pillaged = combat.contaminated = true;
    def.adjacent_district = -1;
    def.rules.prerequisite_district = 2;
    Check(!q.CanConstruct(0, result) && result.blocked, "no buildable district");
    def.rules.prerequisite_district = 1;
    owned.entries[0] = {503, 1, true};
    def.blocks_coastal_flooding = true;
    Check(!q.CanConstruct(0, result) && result.pillaged && result.contaminated && result.occupied,
          "repair checks specific building location");
    f.state.pillaged = combat.contaminated = false;
    f.work.occupied_by_enemy = {};
    Check(q.CanConstruct(0, result) && q.CanConstruct(0, -1), "repair bypasses new building restrictions");
    f.state.complete = false;
    Check(q.CanConstruct(0, result) && result.district == 0 && !q.CanConstruct(0, -1),
          "repair returns before final district test");
    catalog.flooded = [](int plot) { return plot == 503; };
    Check(!q.CanConstruct(0, result) && result.already_built && result.blocked,
          "flooded building cannot be repaired");
    owned.entries[0] = {};
    def.blocks_coastal_flooding = false;
    def.rules.prerequisite_district = -1;
    q.SetConstructionPlot(0, 503);
    q.buildings_q8[0] = 1;
    Check(!q.CanConstruct(0, result) && result.pillaged && !result.blocked && !result.resumed &&
          q.CanConstruct(0, -1, true), "flooded saved site proceeds to ordinary checks");
    catalog.flooded = {};
    f.work.fallout_turns = [](int) { return 1; };
    Check(!q.CanConstruct(0, result) && result.contaminated, "fallout at saved site");
    f.work.fallout_turns = {};
    owned.entries[1].pillaged = true;
    Check(!q.CanConstruct(0, result) && result.prerequisites[0] == 1 && !result.blocked,
          "saved site rejects a pillaged prerequisite despite intact alternatives");
}

void CheckZoningAdmission() {
    DistrictFixture f;
    Simulation::Test::ConstructionFixture live;
    auto& player = f.player;
    auto& q = f.q;
    auto& def = f.types[0];
    auto& owner = live.game.players[0];
    live.game.grants = &live.grants;
    owner.game = &live.game;
    owner.id = 0;
    owner.districts = &player;
    player.owner = &owner;
    Simulation::Test::SetResearchNodes(live.techs, {{4}, {6}});
    Simulation::Test::SetResearchNodes(live.culture, {{8}});
    auto& grants = live.grants.State(0);
    grants.techs.acquired.resize(7);
    grants.culture.acquired.resize(9);
    def.technology = 4;
    def.civic = 8;
    int missing = -1;
    Check(!player.HaveTechToZone(0, &missing) && missing == 4 &&
          !player.HaveCivicToZone(0, &missing) && missing == 8 &&
          player.HaveTechToZone(-1) && player.HaveCivicToZone(-1), "missing references");
    Simulation::ProductionDiagnostics diagnostics;
    Check(!player.HaveTechAndCivicToZone(0, &diagnostics) &&
          std::get<Simulation::ProductionDiagnostics::Messages>(diagnostics.values.at(Simulation::ProductionDiagnostics::failure)) ==
              Simulation::ProductionDiagnostics::Messages{{"LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH", {4}},
                  {"LOC_DISTRICT_REPAIR_MISSING_PREREQ_CIVIC", {8}}},
          "check both missing prerequisites");
    grants.culture.acquired[8] = true;
    diagnostics = {};
    Check(!player.HaveTechAndCivicToZone(0, &diagnostics) &&
          std::get<Simulation::ProductionDiagnostics::Messages>(diagnostics.values.at(Simulation::ProductionDiagnostics::failure)) ==
              Simulation::ProductionDiagnostics::Messages{{"LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH", {4}}},
          "owned civic still leaves missing technology");
    Check(player.FindDistrictUnlockModifiedTech(GameCore::DistrictTypes(0)) == GameCore::TechTypes(-1) &&
          player.FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes(0)) == GameCore::CivicTypes(-1),
          "no district overrides");
    player.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(6));
    player.SetDistrictUnlockTech(GameCore::DistrictTypes(0), GameCore::TechTypes(4));
    player.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(4));
    player.SetDistrictUnlockCivic(GameCore::DistrictTypes(0), GameCore::CivicTypes(8));
    player.SetDistrictUnlockCivic(GameCore::DistrictTypes(0), GameCore::CivicTypes(5));
    player.SetDistrictUnlockTech(GameCore::DistrictTypes(0), GameCore::TechTypes(6));
    Check(player.FindDistrictUnlockModifiedTech(GameCore::DistrictTypes(0)) == GameCore::TechTypes(4) &&
          player.FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes(0)) == GameCore::CivicTypes(8) &&
          player.FindDistrictUnlockModifiedTech(GameCore::DistrictTypes(2)) == GameCore::TechTypes(-1) &&
          player.FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes(2)) == GameCore::CivicTypes(-1),
          "lookup returns the first matching row even if a later technology will unlock zoning");
    grants.techs.acquired[6] = true;
    Check(player.HaveTechAndCivicToZone(0) && player.CanEverZone(0) && !player.CanEverZone(-1), "unlock override");
    const int replacements[]{1, 1, 2};
    player.build_districts = replacements;
    Check(!player.CanEverZone(0) && !q.CanZone(0, 503), "replaced district");
    player.build_districts = {};
    q.SetZoningPlot(0, 503);
    Check(q.CanZoneFront(0, 503) && !q.CanZoneFront(0, 504), "incomplete district requires zoned plot");
    q.SetZoningPlot(0, -1);
    f.state.complete = true;
    Check(!q.CanZone(0, 503) && !q.CanZoneFront(0, 503), "finished one-per-city district");
    f.state.pillaged = true;
    f.work.placement = [](int, int) { return Simulation::DistrictPlacement{false}; };
    Check(q.CanZone(0, 503) && !q.CanZone(0, 504), "same-plot repair skips placement");
    f.work.fallout_turns = [](int) { return 1; };
    Check(!q.CanZone(0, 503) && q.CanZoneFront(0, 503), "repair front marks fallout but still accepts");
    f.work.fallout_turns = {};
    f.work.flooded = [](int) { return true; };
    Check(!q.CanZone(0, 503) && q.CanZone(0, 503, true), "flooding is not a preview gate");
    f.work.districts.clear();
    f.work.placement = {};
    def.max_per_player = 0;
    Check(!q.CanZone(0, 503), "zero is an active district limit");
    def.max_per_player = -1;
    def.requires_population = true;
    f.work.population_allows_district = [] { return false; };
    Check(!q.CanZone(0, 503) && !q.CanZoneFront(0, 503), "district cap");
    f.work.meets_population_threshold = [] { return true; };
    Check(q.CanZoneFront(0, 503), "queued population threshold exception");
    f.work.population_allows_district = [] { return true; };
    q.entries.clear();
    Simulation::BuildRequest request;
    Simulation::CityBuildOperation build;
    build.MakeDistrict(0, 503, request);
    f.work.set_district_type = [&](int, int) {
        f.state = {0};
        f.work.districts.push_back(&f.instance);
        return true;
    };
    Check(build.CanStart(q, request) && build.Start(q, request) && q.GetZoningPlot(0) == 503,
          "manager-independent district dispatch reaches map builder");
}

void CheckProjectAdmission() {
    ProjectFixture f;
    f.q.entries.clear();
    Simulation::BuildRequest request;
    Simulation::CityBuildOperation build;
    build.MakeProject(0, request);
    const Simulation::ProjectStartCost costs[]{{0, 0, 3}};
    f.work.scaling.economic = Simulation::Economic{150};
    f.work.costs = costs;
    auto& stock = f.resources.Stock()[0];
    stock.amounts[0] = 5;
    stock.reserved = 2;
    Check(!f.q.CanAdvance(0, false) && f.q.CanAdvance(0) && !build.CanStart(f.q, request) &&
          !build.Start(f.q, request) && !f.q.Front() && stock.reserved == 2, "shortage before project insertion");
    stock.reserved = 1;
    f.types[0].prerequisite_resource = 7;
    Check(!build.CanStart(f.q, request), "project resource access");
    f.work.can_access_resource = [](int id) { return id == 7; };
    f.types[0].prerequisite_building = 1;
    f.buildings.SetBuildingLocation(1, 502);
    f.buildings.entries[1].pillaged = true;
    Check(!f.q.CanAdvance(0, false) && f.q.CanAdvance(0), "base project building checked on admission");
    f.buildings.entries[1].pillaged = false;
    Check(build.CanStart(f.q, request) && build.Start(f.q, request) && stock.reserved == 5,
          "project reserves exact remaining adjusted amount");
}

}  // namespace

int main() {
    try {
        CheckComponentConstruction();
        CheckDistrictIteration();
        CheckTagConstruction();
        CheckTagQueries();
        CheckQueueText();
        CheckBuildRequests();
        CheckBuildDispatch();
        CheckOperationRegistry();
        CheckOperationFields();
        CheckCanProduce();
        CheckTrainingSiteDiagnostics();
        CheckDiagnosticStrings();
        CheckProductionDiagnostics();
        CheckBuildEdits();
        CheckConstruction();
        CheckPlayerBuildings();
        CheckBuildingDistricts();
        CheckZoningAdmission();
        CheckProjectAdmission();
        CheckQueueLifetime();
        CheckTurns();
        CheckPercent();
        CheckQueries();
        CheckProductionLists();
        CheckResourceLists();
        CheckCacheQueue();
        CheckRequiredProgress();
        CheckPercentSetters();
        CheckDistrictModifiers();
        CheckModifierOrder();
        CheckOverflow();
        CheckQueueFront();
        CheckProductionDecision();
        CheckBuilds();
        CheckSalvageAndFinish();
        CheckBuildingRecords();
        CheckBuildingProgress();
        CheckBuildingPlacement();
        CheckBuildingCompletion();
        CheckBuildingDefense();
        CheckUnitModifiers();
        CheckTrainableUnits();
        CheckObsoleteUnits();
        CheckFormationRules();
        CheckTrainingEligibility();
        CheckUnitProgress();
        CheckUnitUpgrade();
        CheckUnitCompletion();
        CheckRecordedGranary();
        CheckProductionLookup();
        CheckProductionEstimates();
        CheckBuildingCosts();
        CheckProductionCosts();
        CheckDistrictProgress();
        CheckDistrictPlacement();
        CheckDistrictRepair();
        CheckRecordedCampus();
        CheckProjectCosts();
        CheckProjectGrants();
        CheckProjectReferences();
        CheckProjectEligibility();
        CheckProjectProgress();
        CheckProjectYields();
        CheckProjectCompletion();
        CheckProjectRepair();
        CheckMalformedState();
        CheckRecordedProduction();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

// XP2 test 0x285ce10 BuildQueue::RestoreVisualState
// XP2 test 0x285ce30 BuildQueue::toString
