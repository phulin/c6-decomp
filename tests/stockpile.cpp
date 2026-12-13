#include "c6/stockpile.hpp"

#include "c6/found_city.hpp"
#include "c6/luxury.hpp"
#include "c6/unit_activation.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/relations.hpp"
#include "c6/upkeep.hpp"
#include "construction_fixture.hpp"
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

void ResourceOwner() {
    initialization::Player owner;
    owner.id = 5;
    plot_yield::Player viewer;
    viewer.unlocked = {true};
    ResourceDefinition definitions[]{{ResourceClass::Luxury, 1}, {ResourceClass::Luxury, 1},
                                     {ResourceClass::Bonus, 0}};
    PlayerResources account{definitions};
    account.Stock()[0].amounts[0] = 12;
    account.Initialize(owner, viewer);
    Check(&account.GetPlayer() == &owner && &account.EditPlayer() == &owner &&
          account.archive_id == 0x200005 && viewer.unlocked == std::vector<bool>(3, false) &&
          !account.Stock()[0].amounts[0], "parent, visibility and archive initialization");
    account.Stock()[0].amounts = {3, 2, 4};
    account.Stock()[1].amounts = {0, 4, 0};
    account.Stock()[2].amounts[0] = 7;
    account.ChangeReservedResourceAmount(0, 1);
    Check(account.CalculateExcessLuxuries() == 6, "extra unreserved owned and imported luxuries only");
    account.ChangeBannedResource(1, 1);
    account.ChangeNoCapResource(0, 1);
    Check(account.CalculateExcessLuxuries() == 3, "ban excludes a type, no-cap leaves excess unchanged");
    account.ChangeNoCapResource(0, -1);
    LuxuryCity city{11, 1};
    account.AllocateLuxuries({&city, 1}, Economic{100});
    auto allocation = account.GetCityResourceAllocation();
    Check(allocation.size() == 1 && allocation.front() == CityResource{11, 0}, "live city allocation");
    account.SetFullAccessOneStrategic(true);
    account.ChangePreventHarvestResource(1);
    account.ChangePowerResourceDemandPerTurn(0, 2);
    account.ChangeExportResourceExtracted(0, 4);
    account.extra_per_owned_bonus = account.extra_per_owned_luxury = 8;
    viewer.unlocked[2] = true;
    account.Reset();
    Check(!account.GetPowerResourceDemandPerTurn(0) && !account.GetResourceExportedExtracted(0) &&
          !account.IsFullAccessOneStrategic() && !account.IsPreventHarvestResource() &&
          !account.extra_per_owned_bonus && !account.extra_per_owned_luxury && !viewer.unlocked[2] &&
          !account.GetReservedResourceAmount(0) && !account.IsBannedResource(1) &&
          !account.CalculateExcessLuxuries() && account.GetCityResourceAllocation().size() == 1 &&
          account.archive_id == 0x200005, "reset clears resource rows and preserves assignments and archive");
    account.ChangeFreeResources(1, 3);
    account.Uninitialize();
    Check(account.archive_id == UINT32_MAX && account.Stock()[1].amounts[0] == 3 &&
          &account.GetPlayer() == &owner, "uninitialize only clears archive");
}

void RateQueries() {
    using Values = std::vector<Int>;
    ResourceDefinition defs[4]{};
    defs[1].present = false;
    PlayerResources account{Economic{150}, {iron, iron, std::nullopt, iron}, defs};
    account.ChangeExportResourceExtracted(-1, 40);
    account.ChangeExportResourceExtracted(3, INT32_MAX);
    account.ChangeExportResourceExtracted(3, 1);
    Check(account.GetResourceExportedExtracted(3) == INT32_MIN && !account.GetResourceExportedExtracted(-1),
          "signed export counter and sentinel");
    account.ChangeImportResourceExtracted(3, 3);
    account.ChangeFreeResourcesExtracted(3, -4);
    account.ChangeAccumulatedResourcesPerTurn(0, -5);
    account.ChangeReservedResourceAmount(2, 2);
    account.Stock()[2].amounts[2] = 6;
    account.Stock()[1].amounts[2] = 7;
    account.ChangeImportResourceExtracted(1, 4);
    account.ChangeAccumulatedResourcesPerTurn(1, 9);
    account.ChangeReservedResourceAmount(1, 1);
    account.ChangeResourceStockpileCapModifier(0, 2);
    Check(account.GetExportedResourceAmounts() == Values{0, 0, 6, 0} &&
          account.GetReservedResourceAmounts() == Values{0, 0, 2, 0} &&
          account.GetAccumulatedResourcesPerTurn() == Values{-5, 0, 0, 0} &&
          account.GetImportedResourcesPerTurn() == Values{0, 0, 0, 3} &&
          account.GetBonusResourcesPerTurn() == Values{0, 0, 0, -1} &&
          account.GetResourceStockpileCaps() == Values{78, 0, 0, 75}, "collection indices and sparse slots");
    ResourceClimate climate;
    UnitActivation units{4, climate};
    units.demand = {4, 0, 0, -2};
    account.ChangePowerResourceDemandPerTurn(3, 2);
    Check(account.GetPowerResourceDemandsPerTurn() == Values{0, 0, 0, 2} &&
          account.GetUnitResourceDemandsPerTurn(units) == units.demand &&
          account.GetUnitResourceDemandPerTurn(3, units) == -512 &&
          !account.GetUnitResourceDemandPerTurn(-1, units) && !account.GetUnitResourceDemandPerTurn(4, units),
          "vector demand returns whole values, scalar demand returns Q8");
}

void Advisor() {
    ResourceConsumption first{true, 0, 0, 20, 7};
    PlayerResources stock{Economic{100}, {first, std::nullopt, iron, iron, iron}};
    ResourceClimate climate;
    UnitActivation units{4, climate};
    units.demand = {2, 15, 3, 0, 0x7fffff};
    stock.ChangePowerResourceDemandPerTurn(0, 1);
    stock.ChangePowerResourceDemandPerTurn(4, 1);
    stock.ChangeAccumulatedResourcesPerTurn(0, 2);
    stock.ChangeAccumulatedResourcesPerTurn(2, 3);
    stock.ChangeAccumulatedResourcesPerTurn(3, -1);
    stock.ChangeFreeResources(0, 100);
    std::vector<Int> events;
    ResourceEffects signals{};
    signals.has_tech = [&](Int type) { events.push_back(type); return true; };
    signals.advisor_negative_rate = [&](Int owner, Int type) {
        Check(owner == 4, "negative-rate owner");
        events.push_back(type);
    };
    stock.CheckNotifications(units, signals);
    Check(events == std::vector<Int>{7, 0, 3}, "obsolete probe, strict shortfall, negative rate and Q8 overflow");
    units.demand[0] = 1;
    events.clear();
    stock.CheckNotifications(units, signals);
    Check(events == std::vector<Int>{7, 3}, "reread live unit demand");
}

void ResourceSources() {
    test::ConstructionFixture f;
    auto& owner = f.game.players[0];
    owner.id = 0;
    PlayerResources stock{Economic{100}, {std::nullopt, ResourceConsumption{true, 1, 3, 50}}};
    stock.Initialize(owner, f.viewer);
    f.viewer.unlocked = {true, true};
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{1}};
    const auto a = f.p->index, b = f.neighbor(0)->index, c = f.neighbor(1)->index, d = f.neighbor(2)->index;
    plot_yield::DistrictState district{0, true};
    for (auto index : {a, b, c, d}) {
        auto& tile = f.yields.plots.at(index);
        tile.owner = 0;
        tile.resource = index == d ? 0 : 1;
        tile.district = index == a ? nullptr : &district;
        tile.improvement = index == a || index == c ? 0 : -1;
        tile.pillaged = index == c;
        f.builder.tiles.at(index).resource_count = 2;
    }
    Int purchased[]{-1, a, d, b, c};
    std::vector<ResourceSource> sources{{9, 9, 9, false}};
    stock.GetResourcesExtractedByCity(f.builder, purchased, sources);
    Check(sources == std::vector<ResourceSource>{{9, 9, 9, false}, {1, 4, a, false}, {0, 2, d, false},
          {1, 1, b, false}, {1, 1, c, true}}, "append individual sources in purchased order");
    std::vector<ResourceSourceSummary> summaries{{0, 5, false}};
    stock.GetResourcesExtractedByCity(f.builder, purchased, summaries);
    Check(summaries == std::vector<ResourceSourceSummary>{{0, 7, false}, {1, 9, true}},
          "merge first match, count complete district without improvement, combine pillage flags");
    district.pillaged = true;
    summaries.clear();
    stock.GetResourcesExtractedByCity(f.builder, purchased, summaries);
    Check(summaries == std::vector<ResourceSourceSummary>{{1, 4, false}}, "live extractability changes");
}

void MinorRates() {
    test::ConstructionFixture f;
    f.game.players[0].id = 0;
    PlayerResources stock{Economic{100}, {iron, std::nullopt}};
    stock.Initialize(f.game.players[0], f.viewer);
    f.game.lists.minors = {1, 2};
    diplomacy::DiplomaticRelations relations{3};
    influence::EnvoyOrders envoys{relations};
    std::array<influence::PlayerInfluence, 3> influence;
    std::array<dismissal_commands::Player, 3> levies;
    for (Int i : {1, 2}) envoys.players.emplace(i, influence::EnvoyPlayer{influence[i], levies[i],
                                                                       influence::Kind::minor});
    levies[1].suzerain = 0;
    PlayerResources minor{Economic{100}, {iron, std::nullopt}};
    auto& state = f.grants.State(1);
    PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence[1], minor};
    f.game.players[1].upkeep = &upkeep;
    minor.ChangeAccumulatedResourcesPerTurn(0, 3);
    minor.ChangeAccumulatedResourcesPerTurn(1, 7);
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{3, 0},
          "only strategic rates from a tributary");
    envoys.players.at(1).copy_strategics[0] = 8;
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{6, 0},
          "any positive copy count doubles once");
    levies[1].suzerain = 2;
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{0, 0},
          "suzerain change observed");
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
        ResourceOwner();
        RateQueries();
        Advisor();
        ResourceSources();
        MinorRates();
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

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Consumption
// XP2 test 0x226c610
void test_0x226c610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c610";
}
// XP2 test 0x227fdd0
void test_0x227fdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227fdd0";
}
// XP2 test 0x227fe00
void test_0x227fe00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227fe00";
}
// XP2 test 0x23204c0
void test_0x23204c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23204c0";
}
// XP2 test 0x226c670
void test_0x226c670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c670";
}
// XP2 test 0x22fdcf0
void test_0x22fdcf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fdcf0";
}
// XP2 test 0x20e34b0
void test_0x20e34b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e34b0";
}
// XP2 test 0x231de60
void test_0x231de60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231de60";
}
// XP2 test 0x20e0290
void test_0x20e0290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e0290";
}
// XP2 test 0x226c680
void test_0x226c680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c680";
}
// XP2 test 0x2b74a60
void test_0x2b74a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b74a60";
}
// XP2 test 0x226c690
void test_0x226c690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c690";
}
// XP2 test 0x2973ef0
void test_0x2973ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2973ef0";
}
// XP2 test 0x226c6a0
void test_0x226c6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c6a0";
}
// XP2 test 0x21d5f90
void test_0x21d5f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5f90";
}
// XP2 test 0x226c6b0
void test_0x226c6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c6b0";
}
// XP2 test 0x2215a80
void test_0x2215a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2215a80";
}
// XP2 test 0x20ded40
void test_0x20ded40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20ded40";
}
// XP2 test 0x226c6c0
void test_0x226c6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c6c0";
}
// XP2 test 0x20ded50
void test_0x20ded50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20ded50";
}
// XP2 test 0x2215ae0
void test_0x2215ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2215ae0";
}
// XP2 test 0x242c6d0
void test_0x242c6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242c6d0";
}
// XP2 test 0x226c6d0
void test_0x226c6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226c6d0";
}
// XP2 test 0x21d6900
void test_0x21d6900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6900";
}
// XP2 test 0x23204e0
void test_0x23204e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23204e0";
}
// XP2 test 0x2320510
void test_0x2320510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320510";
}
// XP2 test 0x231de30
void test_0x231de30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231de30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Resources
// XP2 test 0x2b6bd70
void test_0x2b6bd70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b6bd70";
}
// XP2 test 0x2b6c440
void test_0x2b6c440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b6c440";
}
#endif // XP2 scaffold
