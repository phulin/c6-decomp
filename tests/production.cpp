#include "c6/production.hpp"
#include "c6/blocking.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using c6::CityBuildQueue;
using c6::ProductionItem;
using c6::ProductionKind;
using c6::ProductionOwnerTurn;
using c6::ProductionRules;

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

CityBuildQueue Queue() {
    CityBuildQueue queue;
    queue.units_q8.resize(22);
    queue.buildings_q8.resize(1);
    queue.districts_q8.resize(3);
    queue.projects_q8.resize(1);
    return queue;
}

void CheckTurns() {
    using c6::Utilities::ComputeTurnsLeft;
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
    using c6::Utilities::ComputePercentComplete;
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

void CheckRequiredProgress() {
    auto queue = Queue();
    int calls = 0;
    const c6::ProductionCostQueries costs{
        .unit = [&](int index, int formation) {
            ++calls;
            Check(index == 20 && formation == 2, "unit cost uses the front formation");
            return 90;
        },
        .building = [&](int index, int feature) {
            ++calls;
            Check(index == 0 && feature == -1, "building cost excludes feature removal");
            return 60;
        },
        .district = [&](int index, int feature) {
            ++calls;
            Check(index == 2 && feature == -1, "district cost excludes feature removal");
            return 63;
        },
        .project = [&](int index) {
            ++calls;
            Check(index == -1, "the project cost query handles its own invalid index");
            return -7;
        },
    };
    queue.buildings_q8[0] = 1281;
    queue.overflow_q8 = 1024;
    queue.salvage_q8 = 256;
    Check(queue.GetCurrentBuildProgressRequired(costs) == 0 && calls == 0, "idle cost");
    for (int kind : {-1, 4}) {
        queue.entries = {{{static_cast<ProductionKind>(kind), 0}}, {building}};
        Check(queue.GetCurrentBuildProgressRequired(costs) == 0 && calls == 0,
            "unknown front has zero cost even with a valid second order");
    }
    queue.entries = {{{ProductionKind::unit, 20}, 2}, {{ProductionKind::unit, 20}, 0}};
    Check(queue.GetCurrentBuildProgressRequired(costs) == 90 && calls == 1, "front unit cost");
    queue.entries.front() = {building, 2};
    Check(queue.GetCurrentBuildProgressRequired(costs) == 60 && calls == 2,
        "whole Monument cost ignores progress and carry");
    queue.entries.front() = {{ProductionKind::district, 2}, 1};
    Check(queue.GetCurrentBuildProgressRequired(costs) == 63 && calls == 3, "whole Campus cost");
    queue.entries.front() = {{ProductionKind::project, -1}};
    Check(queue.GetCurrentBuildProgressRequired(costs) == -7 && calls == 4,
        "project cost passes through unchanged");
    Check(queue.entries.size() == 2 && queue.buildings_q8[0] == 1281
            && queue.overflow_q8 == 1024 && queue.salvage_q8 == 256,
        "required progress preserves orders, progress and carry");
}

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
    queue.AddDistrictBuildingModifier(2, 10);
    queue.AddDistrictBuildingModifier(1, 50);
    queue.AddDistrictBuildingModifier(2, -10);
    queue.AddDistrictBuildingModifier(2, 10);
    Check(queue.GetTotalDistrictBuildingModifier(2) == 280, "convert each signed percent separately");
    queue.RemoveDistrictBuildingModifier(2, 50);
    Check(queue.district_building_modifiers.size() == 4, "removal matches both fields");
    queue.RemoveDistrictBuildingModifier(2, 10);
    Check(queue.district_building_modifiers.size() == 3
            && queue.district_building_modifiers[0].district == 1
            && queue.district_building_modifiers[2].percent == 10,
        "remove first duplicate and retain order");
    Check(queue.GetTotalDistrictBuildingModifier(2) == 255, "opposite bonuses round down separately");
}

void CheckModifierOrder() {
    auto queue = Queue();
    queue.AddDistrictBuildingModifier(2, 9);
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
    std::vector<c6::QueueChange> reports;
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
          releases == std::vector{unit, building} && reports == std::vector(2, c6::QueueChange::new_front),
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
    Check(!q.Front() && releases.back() == project && reports.back() == c6::QueueChange::cleared,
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
    c6::CityDecision city{9, false, true};
    c6::PlayerDecisions player{.player = 0, .human = true, .cities = {&city, 1}};
    c6::Notification decision;
    int count = 0;
    q.effects.choose_production = [&] {
        ++count;
        decision.target.id = city.id;
        decision.InitializeDecision(c6::DecisionType::ChooseCityProduction, player);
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
    c6::BuildYields yields{[&](std::uint32_t kind) {
        Check(clears == 0 && queue.buildings_q8[0] == 128, "both queries precede reset");
        kinds.push_back(kind);
        return kind ? c6::GameAttribute{{512}, {50 * 256}}
                    : c6::GameAttribute{{256}, {100 * 256}};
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
        return c6::GameAttribute{{kind ? 111 : 222}};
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
    c6::CityBuildings buildings;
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
    buildings.SetEraCreatedToGameEra(1, 65534);
    Check(buildings.GetEraCreated(1) == -2, "signed era storage");

    c6::BuildingStats stats{{std::numeric_limits<std::int32_t>::max()}};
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
    using enum c6::BuildingEvent;
    using enum c6::ResourceOwnership;
    auto q = Queue();
    q.construction_plots = {-1};
    c6::CityBuildings buildings;
    buildings.entries.resize(1);
    c6::BuildingWork work;
    c6::BuildingCompletion completion{.buildings = buildings, .game_era = 2, .work = &work};
    c6::ProgressUpdateParameters update;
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
    c6::PlayerResources stock{c6::Economic{100}, {c6::ResourceConsumption{true, 0, 1, 50}}};
    stock.ChangeResourceAmount(0, Owned, 10);
    stock.ChangeReservedResourceAmount(0, 5);
    c6::BuildingStartCost costs[]{{1, 0, 5}, {0, -1, 7}, {0, 0, 2}, {0, 0, 3}};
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
    Check(q.AddProgress(rules, 3328, &completion) && trace == std::vector<int>{8} &&
          buildings.HasBuilding(0), "completion skips repeat costs and incomplete plot report");
    q.entries = {{building}};
    q.SetIgnoreStrategicResourceRequirements(true);
    work.place = {};
    Check(q.CanIgnoreStrategicResourceRequirements() && !q.AddProgress(rules, 512, &completion) &&
          stock.GetResourceAmount(0, Owned, false) == 5, "ignore resource costs");
}

void CheckBuildingPlacement() {
    using enum c6::BuildingEvent;
    auto q = Queue();
    q.buildings_q8 = {0, 22, 33};
    q.construction_plots = {-1, 10, 10};
    q.entries = {{building}, {{ProductionKind::building, 2}}, {{ProductionKind::building, 2}}};
    c6::CityBuildings buildings;
    buildings.entries.resize(3);
    c6::BuildingWork work;
    c6::BuildingCompletion completion{.buildings = buildings, .game_era = 0, .work = &work};
    ProductionRules rules{.prerequisite_district = 4};
    Check(!q.PreCreateBuilding(0, -1, rules, completion), "missing prerequisite");
    const int districts[]{10, 11}, conflicts[]{1}, religious[]{0, 2};
    work.district_plots = districts;
    work.exclusive = conflicts;
    work.religious_buildings = religious;
    work.religious = true;
    Check(!q.PreCreateBuilding(0, 12, rules, completion) && !q.HasBuildingBeenPlaced(0) &&
          !q.HasBuildingBeenPlaced(-1) && !q.HasBuildingBeenPlaced(3), "wrong district plot");
    std::vector<c6::BuildingEvent> events;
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
}

void CheckBuildingCompletion() {
    auto queue = Queue();
    queue.construction_plots.resize(1, -1);
    c6::CityBuildings buildings;
    buildings.entries.resize(1);
    c6::BuildingStats stats{{0}};
    const ProductionRules rules{.cost = 5, .type_hash = 123};
    const std::array percents{0, 7, -4, 100};
    std::vector<std::pair<int, int>> grants;
    c6::BuildingCompletion completion{.buildings = buildings, .game_era = 3, .stats = &stats,
        .definition_cost = 65, .economic = c6::Economic{67}, .yield_percent = percents,
        .grant_yield = [&](int yield, int amount) {
            Check(!buildings.HasBuilding(0) && stats.GetNumBuildingsBuilt(0) == 0
                && queue.GetConstructionPlot(0) == 9, "grant precedes location, era and statistics");
            grants.emplace_back(yield, amount);
        }};
    c6::BuildProgressStatus status;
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

void CheckRecordedGranary() {
    CityBuildQueue queue;
    queue.buildings_q8.resize(4);
    queue.construction_plots.resize(4, -1);
    queue.SetConstructionPlot(3, 502);
    queue.entries = {{{ProductionKind::building, 3}}};
    c6::CityBuildings buildings;
    buildings.entries.resize(4);
    buildings.SetBuildingLocation(1, 502);  // Palace
    c6::BuildingStats stats{{0, 1, 0, 0}};
    c6::BuildingCompletion completion{.buildings = buildings, .game_era = 0, .stats = &stats};
    const ProductionRules granary{.cost = 65, .type_hash = 0xd26a83b4u};
    Check(!queue.AddProgress(granary, 16639, &completion) && !buildings.HasBuilding(3)
        && queue.GetConstructionPlot(3) == 502, "Granary before activation");
    Check(queue.DoTurnActivate(granary, 1024, 1024, &completion) && queue.entries.empty()
        && queue.GetConstructionPlot(3) == -1 && queue.previous_type_hash == granary.type_hash
        && queue.buildings_q8[3] == 0 && queue.overflow_q8 == 1023, "Granary queue after activation");
    Check(buildings.GetBuildingLocation(3) == 502 && buildings.GetEraCreated(3) == 0
        && !buildings.IsPillaged(3) && buildings.GetNumBuildingsAtLocation(502) == 2
        && stats.GetNumBuildingsBuilt(3) == 1, "Granary building and global count");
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
    auto queue = Queue();
    queue.entries = {{unit}};
    Check(!queue.AddProgress({80, 0xd0649d28u}, 20479) && queue.units_q8[0] == 20479,
        "Settler seeded one raw unit below completion");
    Check(queue.DoTurnActivate({80, 0xd0649d28u}, 1280, 1280), "Settler turn activation");
    Check(queue.entries.empty() && queue.units_q8[0] == 0 && queue.overflow_q8 == 1279
        && queue.previous_type_hash == 0xd0649d28u, "Settler completion fields");
}

}  // namespace

int main() {
    try {
        CheckTurns();
        CheckPercent();
        CheckQueries();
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
        CheckRecordedGranary();
        CheckMalformedState();
        CheckRecordedProduction();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
