#include "c6/stockpile.hpp"

#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace c6;
using Kind = ResourceOwnership;
using Int = std::int32_t;
constexpr ResourceConsumption iron{true, 0, 2, 50};

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void Mine() {
    PlayerResources player{Economic{100}, {iron}};
    const ResourcePlot mine[]{ {.visible_resource = 0, .compatible_improvement = true} };
    const ResourceCity cities[]{ {mine} };
    Check(player.GetResourceAmount(0, Kind::Owned) == 0 && player.GetResourceAccumulationPerTurn(0) == 0,
          "archived post-build starting state");
    player.DoTurnActivate(cities);
    Check(player.GetResourceAmount(0, Kind::Owned) == 2 && player.GetResourceAccumulationPerTurn(0) == 512,
          "following round Iron mine");
    player.IncrementAccumulatedResources({});
    Check(player.GetResourceAmount(0, Kind::Owned) == 2 && player.GetResourceAccumulationPerTurn(0) == 0,
          "reset counters without losing stock");
}

void Accounts() {
    PlayerResources player{Economic{100}, {iron, std::nullopt, ResourceConsumption{false, 1, 1, 4}}};
    player.ChangeReservedResourceAmount(-1, 3);
    player.ChangeAccumulatedResourcesPerTurn(-1, 2);
    player.ChangeExtraAccumulationModifier(-1, 4);
    player.ChangeResourceStockpileCapModifier(-1, 3);
    player.ChangeFreeResourcesExtracted(-1, 5);
    player.ChangeImportResourceExtracted(-1, 6);
    Check(player.GetReservedResourceAmount(-1) == 0 && player.GetResourceAccumulationPerTurn(-1) == 0 &&
          player.GetExtraAccumulationModifier(-1) == 0 && player.GetResourceStockpileCap(-1) == 0 &&
          player.GetFreeResourcesExtracted(-1) == 0 && player.GetResourceImportedExtracted(-1) == 0,
          "missing resource sentinel ignores changes");
    int changes = 0;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        ++changes;
        Check(id == 0 && kind == Kind::Owned && delta == -6, "signal carries attempted debit");
        Check(player.GetResourceAmount(id, kind, false) == 0, "signal after clamping to zero");
    };
    player.ChangeResourceAmount(-1, Kind::Owned, 1, effects);
    player.ChangeResourceAmount(3, Kind::Owned, 1, effects);
    player.ChangeResourceAmount(1, static_cast<Kind>(3), 1, effects);
    player.ChangeResourceAmount(0, Kind::Imported, 1, effects);
    player.ChangeResourceAmount(0, Kind::Exported, 1, effects);
    Check(!changes && !player.HasResource(-1, Kind::Owned) && !player.HasResource(0, Kind::Imported),
          "invalid ownership and direct strategic imports rejected");
    player.ChangeResourceAmount(0, Kind::Owned, 5);
    player.ChangeReservedResourceAmount(0, 6);
    Check(player.GetAvailableResourceAmount(0, false) == 5 && player.GetAvailableResourceAmount(0) == -1 &&
          !player.HasResource(0, Kind::Owned), "reservations can exceed holdings");
    player.ChangeResourceAmount(0, Kind::Owned, -6, effects);
    Check(changes == 1 && player.GetReservedResourceAmount(0) == 6, "debit leaves reservation intact");
    player.ChangeReservedResourceAmount(0, -8);
    Check(player.GetReservedResourceAmount(0) == 0, "reservation floor");
    player.ChangeResourceAmount(1, Kind::Owned, -3);
    player.ChangeResourceAmount(1, Kind::Imported, 7);
    player.ChangeResourceAmount(1, Kind::Exported, 12);
    player.ChangeReservedResourceAmount(1, 2);
    player.ChangeResourceStockpileCapModifier(1, 10);
    Check(player.GetResourceStockpileCap(1) == 0 && player.GetAvailableResourceAmount(1) == 2 &&
          player.GetResourceAmount(1, Kind::Exported) == 12, "missing consumption row and signed ownership");
    player.ChangeResourceAmount(2, Kind::Owned, 6);
    player.DoTurnDeactivate();
    Check(player.GetAvailableResourceAmounts() == std::vector<Int>{0, 2, 4} &&
          player.GetResourceAmount(2, Kind::Owned) == 6, "vector cap and nonaccumulating deactivation");
    player.ChangeResourceAmount(0, Kind::Owned, std::numeric_limits<Int>::max());
    player.ChangeResourceAmount(0, Kind::Owned, 1);
    Check(!player.HasResource(0, Kind::Owned), "signed wrap before clamp");
    player.ChangeAccumulatedResourcesPerTurn(0, 8388607);
    player.ChangeAccumulatedResourcesPerTurn(0, 1);
    Check(player.GetResourceAccumulationPerTurn(0) == std::numeric_limits<Int>::min(), "Q8 wrap");
}

void Lifecycle() {
    constexpr ResourceDefinition definitions[]{{}, {.present = false}};
    PlayerResources player{Economic{100}, {iron, std::nullopt}, definitions};
    std::string trace;
    ResourceEffects effects{};
    effects.allocate_luxuries = [&] {
        Check(player.GetResourceAmount(0, Kind::Owned) == 3, "credit visible before allocation");
        trace += "allocate ";
    };
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        Check(id == 0 && kind == Kind::Owned, "owner signal");
        trace += "signal" + std::to_string(delta) + " ";
    };
    effects.report_change = [&](Int id) {
        Check(id == 0, "report resource");
        trace += "report ";
    };
    player.ChangeResourceAmount(1, Kind::Owned, 2, effects);
    player.ChangeResourceAmount(0, static_cast<Kind>(-1), 2, effects);
    Check(trace.empty() && !player.HasResource(1, Kind::Owned), "reject missing definition and bad channel");

    player.ChangeFreeResources(0, 3, effects);
    player.ChangeResourceAmount(0, Kind::Owned, 0, effects);
    Check(trace == "allocate signal3 report allocate signal0 report " &&
          player.GetFreeResourcesExtracted(0) == 0, "immediate free stock and zero delta both notify");
    trace.clear();
    effects.uninitializing = true;
    player.ChangeResourceAmount(0, Kind::Owned, -5, effects);
    Check(trace == "signal-5 report " && !player.HasResource(0, Kind::Owned),
          "teardown skips allocation, signals requested debit");
    trace.clear();
    effects.game_present = false;
    effects.uninitializing = false;
    player.ChangeResourceAmount(0, Kind::Owned, 4, effects);
    Check(trace == "report " && player.GetAvailableResourceAmount(0) == 4,
          "no game still stores and reports change");
}

void SparseAmounts() {
    constexpr ResourceDefinition definitions[]{{}, {.present = false}, {}, {}};
    PlayerResources player{Economic{100}, {iron, iron, std::nullopt, iron}, definitions};
    auto stock = player.Stock();
    stock[0] = {{52, 1}, 2};
    stock[1] = {{12, 1}};
    stock[2] = {{120, 1}};
    stock[3] = {{1, 2}, 5};
    Check(player.GetAvailableResourceAmounts() == std::vector<Int>{50, 0, 121, -2},
          "zero null slots, preserve definition indices and apply only positive caps");
    Check(player.GetAvailableResourceAmount(1) == 13 && player.GetAvailableResourceAmount(0) == 51,
          "vector query leaves scalar stock untouched");
    Check(PlayerResources{Economic{100}, {}}.GetAvailableResourceAmounts().empty(), "empty collection");
}

void Caps() {
    PlayerResources player{Economic{67}, {iron, ResourceConsumption{true, 0, 0, 0}}};
    Check(player.GetResourceStockpileCap(0) == 33, "scaled cap");
    player.ChangeResourceStockpileCapModifier(0, 5);
    player.ChangeResourceStockpileCapModifier(0, -5);
    Check(player.GetResourceStockpileCap(0) == 32, "each cap adjustment rounds down independently");
    player.ChangeResourceAmount(0, Kind::Owned, 40);
    player.ChangeReservedResourceAmount(0, 5);
    player.ChangeResourceAmount(1, Kind::Owned, 10);
    Check(player.GetAvailableResourceAmount(0) == 35 && player.GetAvailableResourceAmounts() == std::vector<Int>{32,10},
          "scalar uncapped, vector uses positive caps only");
    player.DoTurnDeactivate();
    Check(player.GetResourceAmount(0, Kind::Owned, false) == 37 && player.GetResourceAmount(1, Kind::Owned) == 0,
          "deactivation protects reservations and enforces zero cap");
}

void Extraction() {
    PlayerResources player{Economic{100}, {iron, ResourceConsumption{true, 1, 2, 50}, std::nullopt}};
    player.ChangeImportResourceExtracted(0, 3);
    player.ChangeFreeResourcesExtracted(0, 5);
    player.ChangeFreeResourcesExtracted(1, -5);
    player.ChangeImportResourceExtracted(2, 8);
    player.ChangeExtraAccumulationModifier(0, 1);
    player.ChangeExtraAccumulationModifier(1, -1);
    Check(player.GetResourceImportedExtracted(0) == 3 && player.GetFreeResourcesExtracted(0) == 5 &&
          player.GetExtraAccumulationModifier(1) == -1, "persistent extraction inputs");

    const Int counts[]{4, 1, 9};
    const ResourcePlot first[]{
        {},
        {.visible_resource = 2, .district = true},
        {.visible_resource = 0, .compatible_improvement = true, .improvement_pillaged = true},
        {.visible_resource = 0, .compatible_improvement = true, .district = true,
         .specific_bonus = 3, .terrain_percent = 25},
        {.visible_resource = 0, .district = true, .district_pillaged = true},
    };
    const ResourcePlot second[]{
        {.visible_resource = 1, .terrain_percent = 1},
        {.visible_resource = 1, .compatible_improvement = true, .improvement_pillaged = true,
         .district = true, .specific_bonus = -1, .terrain_percent = -50},
    };
    const ResourceCity cities[]{ {first, 2, 1, counts}, {second, -2, -1} };
    std::string order;
    ResourceEffects effects{};
    effects.begin_change_block = [&] { order += '['; };
    effects.end_change_block = [&] { order += ']'; };
    effects.allocate_luxuries = [&] { order += 'L'; };
    effects.compute_park_amenities = [&] { order += 'P'; };
    effects.report_change = [&](Int id) { order += std::to_string(id); };
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        Check(kind == Kind::Owned, "owned credits only");
        order += std::to_string(delta) + "/";
        Check(player.GetResourceAccumulationPerTurn(id) == (delta == 3 && id == 1 ? 512 : 0),
              "signal before updating per-turn rate");
    };
    player.DoTurnActivate(cities, effects);
    Check(order == "[L3/0L5/0L13/0L2/1L3/1]1LP", "per-source effects and final report");
    Check(player.GetResourceAmount(0, Kind::Owned) == 21 && player.GetResourceAccumulationPerTurn(0) == 13 * 256,
          "diversity per type, terrain ceiling and separate import credits");
    Check(player.GetResourceAmount(1, Kind::Owned) == 5 && player.GetResourceAccumulationPerTurn(1) == 5 * 256 &&
          !player.HasResource(2, Kind::Owned), "base extraction, district fallback and negative modifiers");
    order.clear();
    player.IncrementAccumulatedResources({}, effects);
    Check(order == "[L3/0L5/0]" && player.GetResourceAccumulationPerTurn(0) == 0,
          "persistent import and free rates without final plot report");
}

void Obsolescence() {
    constexpr ResourceConsumption strategic{true, 0, 2, 50, 4};
    constexpr ResourceConsumption ordinary{false, 9, 0, 0, 6};
    constexpr ResourceDefinition definitions[]{{}, {}, {}, {}, {.present = false}};
    PlayerResources player{Economic{100}, {strategic, ordinary, iron, std::nullopt, strategic}, definitions};
    Check(strategic.GetTechnologyReference() == 4 && !iron.GetTechnologyReference(), "optional ObsoleteTech");
    std::string trace;
    ResourceEffects effects{};
    effects.has_tech = [&](Int tech) {
        trace += std::to_string(tech);
        return tech == 4;
    };
    for (int id : {-1, 0, 1, 2, 3, 4, 5})
        Check(!player.IsObsolete(id, effects), "XP2 discards the player's acquisition result");
    Check(trace == "46", "only resolved technology references call HasTech");

    trace.clear();
    effects.begin_change_block = [&] { trace += '['; };
    effects.end_change_block = [&] { trace += ']'; };
    effects.amount_changed = [&](Int, Kind, Int) { trace += '+'; };
    effects.report_change = [&](Int) { trace += 'R'; };
    player.ChangeFreeResourcesExtracted(0, 1);
    player.ChangeFreeResourcesExtracted(4, 2);
    const ResourcePlot purchased[]{{.visible_resource = 1}, {.visible_resource = 0},
        {.visible_resource = 0, .district = true}, {.visible_resource = 3}, {.visible_resource = 4}};
    const ResourceCity cities[]{{purchased}};
    player.IncrementAccumulatedResources(cities, effects);
    Check(trace == "[4+R644+R]R", "definition check follows accumulate, plot check precedes it");
    Check(player.GetAvailableResourceAmount(0) == 3 && player.GetResourceAccumulationPerTurn(0) == 512 &&
          player.GetAvailableResourceAmount(1) == 0, "known ObsoleteTech does not suppress extraction");
}

void TerrainAndDiversity() {
    const Map map{10, 8, true, false};
    plot_yield::Definitions defs{};
    defs.resources = {{101, 1, "iron"}, {102, 1, "other"}};
    plot_yield::Rules rules{map, defs};
    plot_yield::Player owner;
    owner.unlocked = {true, true};
    rules.players.slots[0] = {0, &owner};
    const religion::PlayerReligion faith{0};
    found_city::Record record{{0, 65536}, faith};
    record.identity.location = {3, 4};
    rules.cities = {{record.key}};
    std::vector<found_city::Plot> plots(map.GetPlotCount());
    const GrowthPlots area{record, rules, plots};
    const auto index = found_city::CityHexspace::GetPlotFromCityIndex(map, record, 0)->index;
    auto& tile = rules.plots.at(index);
    tile.resource = 1;
    tile.improvement = 2;
    plots[index].owner = 0;
    plots[index].SetWorkingCity(0, record.key.id);

    constexpr Int terrain[]{-20, 50};
    const ResourceCity owner_city{.purchased_plots = {}, .terrain_modifiers = terrain};
    const ResourcePlot purchased[]{
        {.visible_resource = 0, .terrain = ResourceTerrain{-1}},
        {.visible_resource = 0, .terrain = ResourceTerrain{0}},
        {.visible_resource = 0, .terrain = ResourceTerrain{0, &owner_city}},
        {.visible_resource = 0, .district = true, .specific_bonus = 100, .terrain = ResourceTerrain{1, &owner_city}},
    };
    constexpr Int specific[]{3, -1};
    constexpr Int stale[]{1, 1};
    const ResourceCity city{purchased, 1, 2, stale, &area, specific};
    Check(city.GetExtraAccumulationModifier() == 1 && city.GetExtraAccumulationForStrategicDiversityModifier() == 2 &&
          city.GetExtraAccumulationSpecificResourceModifier(0) == 3 &&
          city.GetExtraAccumulationSpecificResourceModifier(1) == -1 &&
          owner_city.GetExtraAccumulationTerrainModifier(0) == -20 &&
          owner_city.GetExtraAccumulationTerrainModifier(1) == 50, "city and owning-city modifier indices");
    PlayerResources player{Economic{100}, {ResourceConsumption{true, 1, 2, 50}, iron}};
    std::vector<Int> rates;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int, Kind, Int delta) { rates.push_back(delta); };
    player.IncrementAccumulatedResources({&city, 1}, effects);
    Check(rates == std::vector<Int>{1, 2, 1, 14}, "no terrain, missing owner, negative and positive modifiers");
    tile.pillaged = true;
    rates.clear();
    player.IncrementAccumulatedResources({&city, 1}, effects);
    Check(rates == std::vector<Int>{1, 2, 1, 11}, "diversity follows live improved plots each turn");
}

void Maintenance() {
    PlayerResources player{Economic{100}, {iron}};
    player.ChangeResourceAmount(0, Kind::Owned, 8);
    player.ChangeReservedResourceAmount(0, 3);
    const BuildingResourceCost costs[]{
        {0, 5, false}, {0, 5, true, true}, {0, 0, true}, {-1, 1, true},
        {0, 3, true}, {0, 4, true}, {0, 1, true},
    };
    std::vector<Int> events;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int, Kind, Int delta) { events.push_back(delta); };
    effects.consume_for_building = [&](Int id, Int paid) {
        events.push_back(paid);
        Check(player.GetResourceAccumulationPerTurn(id) == (paid == 3 ? -768 : -1280),
              "climate consumption after counter debit");
    };
    player.PayResourceMaintenanceCosts(costs, effects);
    Check(events == std::vector<Int>{-3, 3, -2, 2} && player.GetResourceAmount(0, Kind::Owned, false) == 3,
          "ordered partial payments stop at reservations");
}

}  // namespace

int main() {
    try {
        Mine();
        Accounts();
        Lifecycle();
        SparseAmounts();
        Caps();
        Extraction();
        Obsolescence();
        TerrainAndDiversity();
        Maintenance();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
