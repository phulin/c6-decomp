#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "Fixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Manager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats.hpp"

#include <EASTL/vector.h>
#include <cstddef>
#include <type_traits>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
void check(bool passed, const char* message) {
    if (!passed) throw std::runtime_error(message);
}

void map_children() {
    namespace Cache = GameCore::Cache::Map;
    Fixture f;
    f.game.allocation = f.game.lists.ever_alive = {7, 2};
    f.world.Initialize();
    f.yields.unowned_appeal = [](const GameCore::Map::IInstance::Plot& p) { return p.index - 10; };
    auto& tile = f.yields.plots[9];
    tile.terrain = 0;
    tile.feature = 1;
    tile.resource = 1;
    f.defs.terrains[0].movement_cost = 2;
    f.defs.features[1].movement_change = 1;
    f.defs.features[1].defense_modifier = -12;
    f.build.tiles[9].resource_count = 5;
    f.harvest.resource_count = {0, 5};
    f.harvest.land_resource_count = {0, 5};
    auto& a = f.cities.EditCityAttributes(*f.map.GetPlot(9));
    a.SetPlayer(7);
    a.SetOwningCity(42);
    a.SetWorkingCity(43);
    a.SetDistrict(44);
    a.valid_domains = 3;
    auto& units = f.world.EditUnits();
    units.AddUnit({PlayerTypes(7), 11, ComponentID::UNIT}, 4, 1, 0, f.map);
    units.AddUnit({PlayerTypes(2), 12, ComponentID::UNIT}, 4, 1, 8, f.map);
    auto& sight = f.sight.EditVisibility(7);
    sight.SetGroupRevealed(Visibility::combined, 9, true);
    sight.SetGroupVisibilityCount(Visibility::combined, 9, 3);
    f.sight.SetRevealedResourceType(7, 9, 1);
    Cache::Instance cache(nullptr);
    cache.Initialize(&f.world, true);
    auto* p = cache.EditPlot(9);
    check(p->plot.index == 9 && p->plot.location == PlotCoord{4, 1} &&
          p->terrain == 0 && p->resource == 1 && p->resource_count == 5 &&
          p->GetMovementCost() == 3 && p->GetDefenseModifier() == -12 &&
          p->GetAppeal() == -1 && !p->IsChokepoint() && !p->IsForcedWorkedState() &&
          p->GetWorkerCount() == 0 && cache.GetPlot(0)->IsValidFoundLocation(), "populated plot snapshot");
    check(p->GetCityAttributes().GetPlayer() == 7 && p->GetCityAttributes().working->id == 43 &&
          p->GetCityAttributes().district_id == 44 && p->GetCityAttributes().valid_domains == 3,
          "live sparse city attributes");
    check(cache.GetUnits().GetLayerCount() == 2 && cache.GetUnits().IsUnitAt({PlayerTypes(2), 12, ComponentID::UNIT}, 4, 1, 8) &&
          cache.GetUnits().IsUnitAt({PlayerTypes(7), 11, ComponentID::UNIT}, 4, 1, 0), "layered unit snapshot");
    const auto player = GameCore::PlayerTypes(7);
    auto& manager = cache.EditPlayerVisibility();
    auto& view = cache.EditPlayerVisibility(player);
    check(manager.IsValid(player) && !manager.IsValid(GameCore::PlayerTypes(64)) &&
          &view == &cache.GetPlayerVisibility(player) && view.IsVisible(9u) && view.IsRevealed(9u) &&
          view.GetVisibilityCount(9) == 3 && view.GetVisibilityCount(9, 0xd180288f) == 1 &&
          !view.GetLayerEntry(9, 99) && *view.GetLayerEntry(9, 0xd180288f) == 1 &&
          manager.GetLayerCount() == f.sight.GetLayerCount() && manager.GetLayerIndexID(0) == Visibility::sight &&
          view.GetLayerIndexID(99) == UINT32_MAX, "visibility layers and own fallback");
    check(!manager.GetVisibility(GameCore::PlayerTypes(3)).IsVisible(9u) &&
          manager.GetVisibility(GameCore::PlayerTypes(1000)).IsVisible(9u), "visibility sentinels");
    p->cached_properties = std::make_unique<py::PropertyMap>();
    (*p->cached_properties)[1].Set(9);
    units.RemoveUnit({PlayerTypes(7), 11, ComponentID::UNIT}, 4, 1, 0);
    units.AddUnit({PlayerTypes(2), 19, ComponentID::UNIT}, 4, 1, 0, f.map);
    units.RemoveUnit({PlayerTypes(2), 12, ComponentID::UNIT}, 4, 1, 8);
    units.AddUnit({PlayerTypes(7), 32, ComponentID::UNIT}, 1, 2, 3, f.map);
    sight.SetGroupVisibilityCount(Visibility::combined, 9, 0);
    a.SetPlayer(-1);
    tile.feature = -1;
    cache.Update(&f.world, false, true);
    check(p->feature == 1 && view.IsVisible(9u) && cache.GetUnits().IsUnitAt({PlayerTypes(7), 11, ComponentID::UNIT}, 4, 1, 0),
          "child updates disabled");
    cache.Update(&f.world, true, true);
    check(cache.GetPlot(9) == p && p->feature == -1 && !view.IsVisible(9u) && view.IsRevealed(9u) &&
          !p->GetCityAttributes().IsValid() && p->GetCachedProperties().GetSize() == 1 &&
          cache.GetUnits().IsUnitAt({PlayerTypes(2), 19, ComponentID::UNIT}, 4, 1, 0) && !cache.GetUnits().GetUnitCount(4, 1, 8) &&
          cache.GetUnits().IsUnitAt({PlayerTypes(7), 32, ComponentID::UNIT}, 1, 2, 3), "child refresh, sparse clear and sync overwrite");

    Cache::EventStream::PlotEntry event{};
    const auto live = f.world.View(9);
    GameCore::Cache::Map::Plot::Instance::Fill(&live, &event.m_kConstants);
    GameCore::Cache::Map::Plot::Instance::Fill(&live, &event.m_kVariants, false);
    event.m_kCityAttributes.player = 2;
    event.m_kCityAttributes.owning = 37;
    event.m_kCacheVariants.m_cWorkerCount = 4;
    event.m_kVariants.m_iResourceNum = 7;
    const auto ore = GameCore::ResourceTypes(1), food = GameCore::ResourceTypes(0);
    p->Update(event, false);
    check(cache.GetResourceCount(ore) == 7 && cache.GetLandResourceCount(ore) == 7 &&
          p->GetCityAttributes().purchased->id == 37 && p->GetWorkerCount() == 4, "same type delta");
    event.m_kVariants.m_eResourceType = 0;
    event.m_kVariants.m_iResourceNum = 65535;
    event.m_kConstants.m_eTerrainType = 3;
    event.m_kCityAttributes.player = -1;
    p->Update(event, true);
    check(!cache.GetResourceCount(ore) && !cache.GetLandResourceCount(ore) &&
          cache.GetResourceCount(food) == 65535 && cache.GetLandResourceCount(food) == 65535 &&
          !p->GetCityAttributes().IsValid(), "replacement uses pre-event land and unsigned count");
    event.m_kVariants.m_eResourceType = -1;
    p->Update(event, true);
    p->Update(event, true);
    check(!cache.GetResourceCount(food) && cache.GetLandResourceCount(food) == 65535,
          "water removal and repeated absent resource");
    manager.UninitializePlayer(player);
    check(view.GetLayerCount() == 0, "player layer teardown");
    manager.InitializePlayer(player, false);
    check(cache.GetPlayerVisibility(player).IsRevealed(9u), "player slot replacement");
    cache.Initialize(&f.world, true);
    check(p == cache.GetPlot(9) && !p->cached_properties && p->resource_count == 5, "same-size reinitialization");
    Cache::Player::Visibility::Instance layers;
    layers.Initialize(3u, 1u);
    layers.AddLayer(Visibility::sight).SetCount(2, 9);
    for (unsigned id = 1; id < 12; ++id) layers.AddLayer(id).SetCount(1, -int(id));
    check(layers.GetVisibilityCount(2) == 9 && layers.GetVisibilityCount(1, 11) == -11,
          "visibility storage growth preserves primary and signed layers");
    layers.Initialize(3u, 3u);
    check(layers.GetLayerCount() == 1 && !layers.IsRevealed(2) && !layers.IsVisible(2u),
          "same-size layer reset");
    layers.Initialize(2u, 1u);
    check(!layers.GetVisibilityCount(1), "resized layer reset");
    cache.Uninitialize();
    check(!manager.GetLayerCount() && !cache.GetPlot(9), "populated child release");
}

void map_cache() {
    namespace Cache = GameCore::Cache::Map;
    namespace Reflection = GameCore::Map::Reflection;
    Fixture f(5, 4, true);
    f.world.RestoreMapSize(33);
    f.world.owned_plots = 4;
    f.terrain.land_plots = 17;
    f.harvest.natural_wonders = 3;
    f.harvest.resource_count = {6, 8};
    f.harvest.land_resource_count = {3, 7};
    auto owned = std::make_unique<Cache::Instance>(nullptr);
    auto& cache = *owned;
    cache.InitPlots();
    check(cache.IsKindOf(0x49ec56a8) && cache.IsFinalKindOf(0x49ec56a8) &&
          !cache.IsKindOf(0) && !cache.IsFinalKindOf(0) && !cache.GetPlotByIndex(0) &&
          !cache.EditPlotUnchecked(0) && !cache.GetPlotUnchecked(0), "unallocated map cache");
    GameCore::Map::IInstance& live = f.world;
    GameCore::Map::IInstance& snapshot = cache;
    live = Simulation::Map::LiveCityMap(5, 4, true, false);
    f.world.RestoreMapSize(33);
    check(live.GetPlot(9) == f.map.GetPlot(9) && &live.GetCities() == &f.world.EditCities(),
          "assignment keeps the live geometry binding and city dispatch");
    f.map.RegisterComponent("grid", {});
    snapshot.RegisterComponent("cache", {});
    cache.Initialize(&f.world, false);
    check(snapshot.GetPlot(9) && snapshot.GetPlot(9) != live.GetPlot(9) &&
          snapshot.m_kComponentRegistry.size() == 1 && snapshot.m_kComponentRegistry.front().name == "cache" &&
          &snapshot.GetCities() == &cache.EditCities(), "cache copies geometry only and dispatches its own cities");
    Reflection::Constants1 constants;
    Reflection::Counts1 counts;
    Reflection::Resources1 resources;
    cache.Get(&constants);
    cache.Get(&counts, true);
    cache.Get(&resources, true);
    check(constants.m_iGridSize == 20 && constants.m_iGridWidth == 5 && constants.m_iGridHeight == 4 &&
          constants.m_bWrapX && !constants.m_bWrapY && int(constants.m_eMapSizeType) == 33 &&
          constants.m_iTopLatitude == f.map.GetTopLatitude() && constants.m_iBottomLatitude == f.map.GetBottomLatitude() &&
          counts.m_iLandPlots == 17 && counts.m_iOwnedPlots == 4 && counts.m_iNaturalWonderCount == 3 &&
          resources.m_aiResourceCount.size() == 2 && resources.m_aiLandResourceCount[1] == 7,
          "live constants, counts and independent resource vectors");
    const auto ore = GameCore::ResourceTypes(1);
    f.harvest.resource_count[1] = 20;
    f.harvest.land_resource_count[1] = 18;
    f.world.owned_plots = 7;
    f.world.RestoreMapSize(34);
    check(cache.GetResourceCount(ore) == 8 && cache.GetLandResourceCount(ore) == 7 &&
          cache.GetOwnedPlotCount() == 4, "cache isolated from live edits");
    cache.Update(&f.world, false, true);
    check(cache.GetResourceCount(ore) == 20 && cache.GetLandResourceCount(ore) == 18 &&
          cache.GetOwnedPlotCount() == 7 && cache.GetMapSize() == 33 && resources.m_aiResourceCount[1] == 8,
          "update refreshes counts and resources only");
    check(&cache.GetRegions() == &f.world.EditRegions() && &cache.EditRegions() == &f.world.GetRegions() &&
          &cache.GetAreas() == &f.world.EditAreas() && &cache.EditAreas() == &f.world.GetAreas() &&
          &cache.GetContinents() == &f.world.EditContinents() && &cache.EditContinents() == &f.world.GetContinents() &&
          &cache.GetLandmasses() == &f.world.EditLandmasses() && &cache.EditLandmasses() == &f.world.GetLandmasses() &&
          cache.GetFeatureCount(GameCore::FeatureTypes(1)) == f.world.GetFeatureCount(1), "live map collections");

    const PlotCoord p{4, 1};
    auto* plot = cache.EditPlot(9);
    cache.Initialize(&f.world, false);
    cache.InitPlots();
    check(plot && plot == cache.GetPlot(9) && plot == cache.GetPlotByIndex(9) &&
          plot == cache.GetPlot(p) && plot == cache.EditPlot(p) &&
          plot == cache.GetPlot(-1, 1) && plot == cache.EditPlot(9, 1) &&
          plot == cache.GetPlotCheckInvalid(p) && plot == cache.EditPlotCheckInvalid(p) &&
          plot == cache.GetPlotCheckInvalid(4, 1) && plot == cache.EditPlotCheckInvalid(4, 1) &&
          plot == cache.GetPlotUnchecked(p) && plot == cache.EditPlotUnchecked(p) &&
          plot == cache.GetPlotUnchecked(4, 1) && plot == cache.EditPlotUnchecked(4, 1) &&
          plot == cache.GetPlotUnchecked(9) && plot == cache.EditPlotUnchecked(9), "all cache views share the slot");
    check(!cache.GetPlotByIndex(-1) && !cache.GetPlot(20) && !cache.EditPlot(-1) &&
          !cache.GetPlot(-5, 1) && !cache.EditPlot(0, -1) && !cache.GetPlot(-9999, 0) &&
          !cache.GetPlotCheckInvalid({0, -9999}) && !cache.EditPlotCheckInvalid(-9999, 1),
          "negative exact wrap multiple, sentinel and bounds");
    for (int d = 0; d < 6; ++d) {
        const auto* other = f.map.GetAdjacentPlot(p, d);
        check(cache.GetAdjacentPlot(p, GameCore::DirectionTypes(d)) == cache.GetPlot(other->index) &&
              cache.GetAdjacentPlot(p.x, p.y, GameCore::DirectionTypes(d)) == cache.GetPlot(other->index),
              "cache neighbor across seam");
    }
    check(cache.GetPlotFromDelta(p, 1, 0) == cache.GetPlot(0, 1) &&
          cache.GetPlotFromDeltaWithRangeCheck(p, 1, 0, 1) == cache.GetPlot(0, 1) &&
          !cache.GetPlotFromDeltaWithRangeCheck(p, 1, 0, 0), "range rejection");
    check(plot->IsKindOf(0x49ec56a8) && plot->IsKindOf(0) && !plot->IsKindOf(1) &&
          !plot->GetCachedProperties().GetSize(), "cached plot kinds and empty properties");
    plot->cached_properties = std::make_unique<py::PropertyMap>();
    auto& nested = (*plot->cached_properties)[3];
    nested.type = 10;
    nested.entries = std::make_shared<py::PropertyMap>();
    (*nested.entries)[1].Set(12);
    check(plot->GetCachedProperties(3).GetSize() == 1 && !plot->GetCachedProperties(4).GetSize(),
          "nested cached plot property");
    plot->ClearCachedProperties(3);
    check(!plot->GetCachedProperties().GetSize(), "clear nested property");

    auto& cities = cache.EditCityPlots();
    check(cities.Initialize() && !plot->GetCityAttributes().IsValid(), "empty city attributes");
    auto& a = plot->EditCityAttributes();
    namespace City = GameCore::Cache::City::EventStream;
    City::Entry city;
    auto& common = city.m_kCommon;
    common.m_kValues.m_kConstants.m_id = 47;
    common.m_kValues.m_kConstants.m_kLocation = p;
    common.m_kValues.m_kVariants.m_eOwner = GameCore::PlayerTypes(2);
    common.m_eCommand = City::Command::UPDATE;
    cache.Update(city);
    check(!a.IsValid(), "city update does not claim plot");
    common.m_eCommand = City::Command::CREATE;
    cache.Update(city);
    check(a.GetPlayer() == 2 && a.purchased->id == 47, "city creation claims plot");
    common.m_kValues.m_kConstants.m_kLocation = {1, -1};
    cache.Update(city);
    a.SetWorkingCity(23);
    a.city = true;
    const GameCore::Player::CityID key(GameCore::PlayerTypes(2), 47);
    check(cities.Initialize() && cities.GetPurchasedByCityID(p) == key &&
          cities.GetWorkingCityID(p).GetID() == 23 && !cities.GetWorkingCityID({0, -1}).IsValid() &&
          cache.GetCities().GetCity(p) == key && cache.GetCities().GetCity(9u) == key &&
          !cache.GetCities().GetCity(UINT32_MAX).IsValid(), "city attribute lifetime and map parent");
    auto& b = cache.EditPlot(2)->EditCityAttributes();
    b.SetPlayer(2);
    b.SetOwningCity(47);
    Cache::CityPlotArray purchased{11};
    check(cities.GetPurchasedPlots(key, purchased) == 3 && purchased[1] == 9 && purchased[2] == 2,
          "append purchased indices in descending order");
    namespace District = GameCore::Cache::District::EventStream;
    District::Entry district;
    district.m_kConstants.m_id = 17;
    district.m_kConstants.m_kLocation = p;
    district.m_kVariants.m_eOwner = GameCore::PlayerTypes(5);
    district.m_eCommand = District::Command::DESTROY;
    cache.Update(district);
    check(a.GetPlayer() == 2, "district destruction ignored");
    district.m_eCommand = District::Command::CREATE;
    cache.Update(district);
    check(a.GetPlayer() == 5 && a.district_id == 17 && a.purchased->owner == 5, "district create");
    district.m_eCommand = District::Command::UPDATE;
    district.m_kConstants.m_id = 21;
    cache.Update(district);
    check(a.district_id == 21, "district update");
    plot->ClearCityAttributes();
    plot->ClearCityAttributes();
    check(!plot->GetCityAttributes().IsValid() && !plot->EditCityAttributes().IsValid(), "clean recycled slot");

    namespace Visibility = GameCore::Cache::Map::Player::Visibility;
    auto& manager = cache.EditPlayerVisibility();
    manager.Initialize(13, 4);
    check(&manager == &Visibility::Manager::GetInstance() && manager.IsValid({3, 2}) &&
          !manager.IsValid(-1, 0) && manager.IsValid(11u) && !manager.IsValid(12u), "visibility grid truncation");
    manager.Initialize(13, 0);
    check(!manager.IsValid(0u), "zero grid width");
    Visibility::Instance visibility;
    visibility.Destroy();
    check(!visibility.GetLayerCount(), "empty player layers");
    Visibility::Instance::Layer layer(9);
    layer.Initialize(20, 5);
    layer.SetCount(19, -128);
    check(layer.GetIndex() == UINT32_MAX && layer.GetCount(19) == -128, "visibility layer signed count");
    layer.Initialize(20, 4);
    check(!layer.GetCount(19), "same-size visibility reset");
    layer.Initialize(3, 1);
    check(!layer.GetCount(2), "reallocated visibility reset");
    layer.Initialize(0, 0);
    cache.Uninitialize();
    check(!cache.GetPlot(9) && cache.GetPlotCount() == 20, "plot release preserves dimensions");
    cache.InitPlots();
    check(cache.GetPlot(19) && !cache.GetPlot(20), "rebuild cached slots");
    std::unique_ptr<GameCore::Map::IInstance> base = std::move(owned);
    base.reset();
    check(live.GetPlot(9) == f.map.GetPlot(9), "cache deletion preserves the live grid");
}

void restore_yields() {
    Fixture f;
    check(&f.world.GetAreas().parent == &f.world && &f.world.GetLandmasses().parent == &f.world &&
          &f.world.GetLandmassBuilder().parent == &f.world && &f.world.GetAreaBuilder().parent == &f.world &&
          &f.world.GetCityPlots().world == &f.cities && f.world.GetFeaturePlots().m_pkParent == &f.world &&
          &f.world.GetResourceBuilder().sight == &f.sight && f.world.GetLandmasses().slots.entries.empty() &&
          f.world.GetLandmasses().slots.entries.capacity() >= 16, "map value bindings and initial slots");
    f.world.Initialize();
    auto& plots = f.world.GetCityPlots();
    auto& world = f.cities;
    GameCore::Player::Religion religion{2};
    const WorkerCityID key{2, 0x10009};
    world.players[2].cities.try_emplace(key.id, key, religion);
    for (Id i : {2, 3, 4, 5, 6}) {
        auto& tile = world.EditCityAttributes(*f.map.GetPlot(i));
        tile.SetPlotYieldEffect(88);
        tile.owner = 2;
        tile.working = key;
    }
    world.plots[2].working->id = 0x20009; // Same recycled slot.
    world.plots[3].working->id = 10;
    world.plots[4].owner = -1;
    world.plots[5].working->id = UINT32_MAX;
    std::vector<Id> order;
    world.yield_added = [&](const FoundCity::PlotYieldEffect& effect) {
        check(effect.city == key && effect.improvement == -1 &&
              world.plots.at(effect.plot).GetPlotYieldEffect() == 88, "publish before rebinding");
        order.push_back(effect.plot);
    };
    plots.RestorePlotYieldData();
    check(order == std::vector<Id>{2, 6} && world.plots[2].yield_effect == 1 &&
          world.plots[6].yield_effect == 2 && world.plots[3].yield_effect == 88 &&
          plots.GetPlotYieldData(6) == f.yields.plots[6].effects && plots.GetPlotYieldData(6) &&
          !f.gameplay.calls && !f.map_rng.calls, "rebind only working plots with a live city in map order");
}

void value_lifetime() {
    Simulation::Test::ConstructionFixture f;
    const auto* first = f.map.GetPlot(0);
    f.cities.EditCityAttributes(*first).SetPlayer(0);
    f.cities.EditCityAttributes(*first).SetDistrict(17);
    const auto* original = f.yields.visibility;
    Simulation::Map::LiveCityMap other(3, 2, false, false);
    try {
        GameCore::Map::Instance rejected(other, f.world);
        check(false, "mismatched geometry accepted");
    } catch (const std::invalid_argument&) {}
    check(f.yields.visibility == original, "rejection preserves the previous visibility binding");
    std::weak_ptr<int> regionLifetime, terrainLifetime;
    {
        GameCore::Map::Instance map(f.map, f.world);
        f.game.map_instance = &map;
        f.game.visibility = &map.EditPlayerVisibility();
        f.cities.terrain_builder = &map.GetTerrainBuilder();
        check(f.yields.visibility == f.game.visibility && &map.GetResourceBuilder().sight == f.game.visibility &&
              &map.GetRegionBuilder().container == &map.EditRegions(), "one owner per map service");
        auto region = std::make_shared<int>(1), terrain = std::make_shared<int>(2);
        regionLifetime = region;
        terrainLifetime = terrain;
        map.GetRegionBuilder().analyze_whole_map = [region](auto&) {};
        map.GetTerrainBuilder().recalculate_regions = [terrain] {};
        map.GetAreaBuilder().Initialize();
        map.EditAreas().Add();
        map.EditLandmasses().Add();
        map.EditRegions().Add()->JoinTo(3);
        map.EditRegions().AddChokepoint()->JoinRegion(1);
        map.AddContinentInUse(GameCore::ContinentTypes{4});
    }
    check(regionLifetime.expired() && terrainLifetime.expired() && !f.game.map_instance &&
          !f.game.visibility && !f.cities.terrain_builder && f.yields.visibility == original &&
          f.map.GetPlot(0) == first && f.cities.GetCityAttributes(*first).GetDistrict().GetID() == 17,
          "partial map destruction preserves supplied geometry and live city attributes");
    auto replaced = std::make_unique<GameCore::Map::Instance>(f.map, f.world);
    GameCore::Map::Instance next(f.map, f.world);
    f.game.map_instance = &next;
    f.game.visibility = &next.EditPlayerVisibility();
    f.cities.terrain_builder = &next.GetTerrainBuilder();
    replaced.reset();
    check(f.game.map_instance == &next && f.game.visibility == &next.GetPlayerVisibility() &&
          f.cities.terrain_builder == &next.GetTerrainBuilder(), "releasing an old map preserves newer bindings");
    check(next.GetContinents().empty() && !next.GetRegions().GetCount() &&
          !next.GetAreas().GetCount() && !next.GetPlayerVisibility().GetPlayerCount() &&
          f.yields.visibility == &next.GetPlayerVisibility(), "new map starts with independent values");
}

void teardown() {
    Fixture f;
    auto& map = f.world;
    map.Initialize();
    check(map.GetCityPlots().initialized && map.EditFeaturePlots().m_bInitialized && map.GetRegionBuilder().initialized, "setup");
    map.Uninitialize();
    check(!map.GetCityPlots().initialized && !map.EditFeaturePlots().m_bInitialized && !map.GetRegionBuilder().initialized &&
          !map.GetRegionBuilder().finder && !f.sight.GetPlayerCount(), "release map managers");
    map.Uninitialize();
    map.Initialize();
    check(map.GetCityPlots().initialized && map.EditFeaturePlots().m_bInitialized && map.GetRegionBuilder().initialized &&
          f.map.GetPlot(19)->index == 19 && !f.gameplay.calls && !f.map_rng.calls,
          "reallocate plot storage from preserved dimensions");
}

void city_manager() {
    using Core = GameCore::City::CManager::Core;
    Fixture game(5, 4, true), snapshot;
    GameCore::City::CManager cities{game.world, &snapshot.world};
    const ComponentID stale{PlayerTypes(64), 0xfa000009, ComponentID::DISTRICT};
    py::Player mapped;
    GameCore::Player::Religion religion{64};
    py::DistrictState center{0};
    auto place = [&](Fixture& f, Hash id, Id index) -> GameCore::City::Instance& {
        f.defs.districts = {{py::city_center}};
        f.yields.players.slots[64] = {5, &mapped};
        auto& plot = f.yields.plots[index];
        plot.district = &center;
        plot.owner = 64;
        plot.city_id = stale.GetID();
        return f.cities.players[64].cities.try_emplace(id, WorkerCityID{64, id}, religion).first->second;
    };
    auto& live = place(game, 0x10009, 9);
    auto& cached = place(snapshot, 0x20009, 7);
    struct Restore {
        GameCore::Context::Instance* prior = GameCore::Context::Globals::ms_pkCurrentContext;
        ~Restore() { GameCore::Context::Globals::ms_pkCurrentContext = prior; }
    } restore;
    Test::DefinitionContext context(game.game);
    check(cities.GetCityAt(game.world, 9u) == &live && cities.GetCityAt(game.world, {-1, 1}) == &live &&
          !cities.GetCityAt(game.world, UINT32_MAX), "core selection resolves city identity on the live map");
    game.world.cache = std::make_unique<GameCore::Cache::Map::Instance>(nullptr);
    auto& reflected = *game.world.cache;
    reflected.Initialize(&snapshot.world, false);
    reflected.EditCityPlots().Initialize();
    auto& centerAttributes = reflected.EditPlot(7)->EditCityAttributes();
    centerAttributes.SetPlayer(64);
    centerAttributes.SetOwningCity(9);
    centerAttributes.city = true;
    check(cities.GetCityAt(reflected, 7u) == &cached && cities.GetCityAt(reflected, {2, 1}) == &cached &&
          !cities.GetCityAt(reflected, 9u), "cached identity selects the supplied reflected player roster");
    check(cities.GetCityAt(9) == &live && !cities.GetCityAt(7) && !cities.GetCityAt(UINT32_MAX) &&
          cities.GetCity(Core::live, stale) == &live && cities.GetCity(Core::cached, stale) == &cached,
          "live and cached player 64 have independent slot generations");
    check(cities.GetCityAt(Core::live, 9) == &live && cities.GetCityAt(Core::live, {-1, 1}) == &live &&
          !cities.GetCityAt(Core::cached, {-1, 1}) && cities.GetCityAt(Core::cached, {2, 1}) == &cached &&
          cities.GetCityAt(Core::cached, 7) == &cached && !cities.GetCityAt(Core::cached, 9),
          "select the appropriate map before resolving city identity");
    check(!cities.GetCity(Core::live, {}) && !cities.GetCity(Core::live, {PlayerTypes(65), 9, ComponentID::CITY}) &&
          !cities.GetCity(Core::live, {PlayerTypes(64), UINT32_MAX, ComponentID::CITY}) && !cities.GetCity(Core::cached, {PlayerTypes(64), 10, ComponentID::CITY}) &&
          !cities.EditCityAt(PlotCoord::Default()) && !cities.EditCityAt(7) && !cities.EditCityAt(UINT32_MAX),
          "missing city, player and plot");
    auto* city = cities.EditCityAt({-1, 1});
    check(city == &live && cities.EditCityAt(9) == city, "wrapped coordinate and index edit the live city");
    city->city.population = 6;
    check(cities.GetCityAt(9)->city.population == 6 && cached.city.population == 0,
          "edits leave the supplied cache unchanged");
    game.yields.players.slots[64].mapping = -1;
    check(!cities.GetCityAt(9) && !cities.EditCityAt(9) && !cities.GetCity(Core::live, stale) &&
          cities.GetCity(Core::cached, stale) == &cached, "player mapping checked in the chosen view");
    cities.cache = nullptr;
    check(!cities.GetCity(Core::cached, stale) && !cities.GetCityAt(Core::cached, 7) &&
          !cities.GetCityAt(Core::cached, {2, 1}), "missing cache yields no city");
}

void improvement_properties() {
    using namespace GameCore::Map::Improvement;
    using GameCore::DirectionTypes;
    Fixture f;
    f.game.visibility = nullptr;
    py::Player player;
    f.yields.players.slots[1] = {1, &player};
    auto view = f.world.View(6);
    auto instance = view.EditImprovement();
    const auto read = view.GetImprovement();
    auto& tile = f.yields.plots[6];
    tile.owner = 0;
    instance.SetDirection(DirectionTypes{-1}, false);
    check(!GameCore::Map::Improvement::Instance(nullptr).IsValid() && read.IsValid() &&
          int(read.GetType()) == -1 && int(read.GetOwner()) == -1 && read.GetProperties().GetSize() == 0 &&
          !tile.properties, "empty improvement reads and nonexclusive sentinel do not allocate");
    instance.SetDirection(DirectionTypes{0}, true);
    instance.SetDirection(DirectionTypes{34}, false);
    instance.SetDirection(DirectionTypes{31}, false);
    check(read.GetDirections() == 0x80000005u && read.HasDirection(DirectionTypes{-1}) &&
          read.HasDirection(DirectionTypes{2}) && !read.HasDirection(DirectionTypes{3}),
          "masked direction union on borrowed plot");
    auto& properties = instance.EditProperties();
    properties.SetVariant(0xd4c291d2, 3);
    view.EditRoute().EditProperties().SetVariant(py::directions, 5u);
    auto set = [&](int type, int owner, int direction) {
        f.build.SetImprovementType(&view.plot, type, owner, direction, false);
    };
    set(0, 1, 3);
    const auto id = read.GetID();
    check(&read.GetProperties() == &properties && int(read.GetOwner()) == 1 && tile.GetOwner() == 0 &&
          int(id.GetOwner()) == 1 && id.GetType() == 0x46 && id.GetID() == 6 && read.GetDirections() == 8 &&
          properties.FindVariant(py::directions)->type == 3 && tile.IsForcedWorkedState(),
          "construction uses improvement owner, unsigned directions and existing properties");
    Simulation::Movement::Relations relations{2, {0, 0}};
    ImprovementEntry::Rules rules{f.build, relations, f};
    rules.HandleImprovementVisUpdates(&view.plot, -3);
    check(tile.IsForcedWorkedState(), "tracking is gated by the live improvement definition");
    f.build.definitions[0].track_visibility = 1;
    rules.HandleImprovementVisUpdates(&view.plot, -3);
    check(!tile.IsForcedWorkedState() && read.GetProperties().FindVariant(0xd4c291d2)->AsInt() == 0,
          "visibility writes immediately affect forced work");
    rules.HandleImprovementVisUpdates(&view.plot, 3);
    const auto copy = view;
    tile.pillaged = true;
    auto count = [&](int player) {
        return f.build.GetNumImprovements(GameCore::ImprovementTypes{0}, GameCore::PlayerTypes{player},
                                          GameCore::ResourceTypes{-1});
    };
    check(count(0) == 1 && count(1) == 0, "live count uses political owner even for pillaged improvements");
    set(0, -1, 4);
    check(read.IsPillaged() && int(read.GetOwner()) == 1 && read.GetDirections() == 8,
          "same type skips owner and direction edits");
    int destroyed = 0;
    f.build.destroyed = [&](const auto&, int owner, int type, bool pillaged) {
        check(int(read.GetOwner()) == -1 && int(read.GetType()) == -1 && !read.IsPillaged() &&
              read.GetDirections() == (type == 0 ? 8u : 2u) && owner == (type == 0 ? 1 : -1) &&
              pillaged == (type == 0), "destruction precedes new direction and owner");
        ++destroyed;
    };
    set(1, -1, 1);
    check(read.GetDirections() == 2 && int(read.GetType()) == 1 && int(read.GetOwner()) == -1 &&
          int(copy.GetImprovement().GetOwner()) == 1 && int(copy.GetImprovement().GetType()) == 0,
          "replacement follows live plot and copied owner stays independent");
    set(-1, -1, -1);
    check(destroyed == 2 && count(-1) == 0 && read.GetID().GetOwner() == GameCore::PlayerTypes(-1) && read.GetID().GetID() == 6 &&
          read.GetDirections() == 2 && !tile.IsForcedWorkedState() &&
          properties.FindVariant(0xd4c291d2)->AsInt() == 3, "removal retains plot properties");
    set(2, -1, -1);
    check(!properties.FindVariant(py::directions) && tile.IsForcedWorkedState() &&
          view.GetRoute().GetProperties().FindVariant(py::directions)->AsUnsigned() == 5 &&
          !f.gameplay.calls && !f.map_rng.calls, "exclusive sentinel clears just improvement directions");
}

void map_queries() {
    Fixture f(5, 4, true);
    auto& w = f.world;
    w.Initialize();
    const auto* center = f.map.GetPlot(10);
    auto& plots = f.yields.plots;
    for (auto& p : plots) {
        p.terrain = 0;
        p.continent = 7;
    }
    plots[14].terrain = 3;
    plots[14].continent = 2;
    check(!w.FindWater(center, -1, false) && !w.FindWater(center, 0, false) &&
          w.FindWater(center, 1, false) && w.FindWater(f.map.GetPlot(14), 0, false),
          "water search wraps and includes center");
    w.View(10).ChangeRiverCrossingCount(1);
    check(w.FindWater(center, 0, true), "fresh water includes river on land");
    plots[10].feature = 0;
    check(!w.FindWater(center, 0, true), "fresh natural wonder excluded");
    check(w.IsNearContinent(center, 7, 0) && !w.IsNearContinent(center, 2, 0) &&
          w.IsNearContinent(center, 2, 1) && !w.IsNearContinent(center, 7, -1),
          "nearby continent includes water");
    check(!w.FindSecondContinent(center, 1) && !w.FindSecondContinent(f.map.GetPlot(14), 1),
          "water excluded at either end");
    plots[14].terrain = 0;
    plots[14].continent = -1;
    check(!w.FindSecondContinent(f.map.GetPlot(14), 1) && w.FindSecondContinent(center, 1) &&
          !w.FindSecondContinent(center, -1), "unassigned target differs, unassigned origin fails");
    plots[14].continent = 2;
    check(w.FindSecondContinent(center, 1) && !w.FindSecondContinent(center, 0), "land boundary");
    f.build.areas[3] = {};
    f.build.areas[4] = {};
    f.build.tiles[10].area = f.build.tiles[14].area = 3;
    check(w.AreSameArea({0, 2}, {-1, 2}), "same live area over seam");
    f.build.tiles[14].area = 4;
    check(!w.AreSameArea({0, 2}, {-1, 2}), "area change visible");
    auto* manager = f.map.GetPropertyValueManager();
    const auto feature = GameCore::Utilities::MakeHash("Feature");
    check(manager == Data::TypedVariantManager::GetDefault() && manager->names.at(feature) == "Feature",
          "map initialization registers Feature in the shared typed manager");
    const auto size = manager->names.size();
    w.Initialize();
    check(f.map.GetPropertyValueManager() == manager && manager->names.size() == size,
          "repeated map registration reuses the key");

    f.map_rng.Initialize(5);
    f.gameplay.Initialize(99);
    GameCore::Fractal::Instance sample;
    Simulation::Fractal::InitializeMap(sample, w.GetTerrainBuilder(), 2, 0, nullptr, 2, 2);
    check(sample.flags == Simulation::Fractal::wrap_x && sample.width == 5 && sample.height == 4 &&
          sample.GetHeight(0, 0) == 72 && f.map_rng.calls == 20 && f.map_rng.seed == 1600283377 &&
          !f.gameplay.calls && f.gameplay.seed == 99, "fractal uses live geometry and map stream");
}

void feature_layouts() {
    using GameCore::Map::FeaturePlots;
    using GameCore::Map::FeaturePlotArray;
    Fixture f(5, 4, true);
    auto& features = f.world.EditFeaturePlots();
    auto& layouts = f.harvest.layouts;
    check(!features.m_bInitialized && features.m_pkParent == &f.world &&
          layouts.Capacity() == 16 && layouts.empty(), "construction reserves two free blocks");
    f.world.Initialize();
    check(FeaturePlots::GetLayout(layouts, 0) && !features.GetLayoutIndex(0) &&
          !FeaturePlots::GetLayout(layouts, UINT32_MAX), "raw slot zero differs from plot lookup");
    f.terrain.features.resize(2);
    f.terrain.features[0].tiles = 2;
    for (int i : {6, 7, 11, 12}) f.terrain.ApplyTerrainType(f.map.GetPlot(i), 0);
    check(f.terrain.SetMultiTiledFeatureType(std::vector<Id>{7, 6}, {0, 4}) &&
          f.terrain.SetMultiTiledFeatureType(std::vector<Id>{12, 11}, {0, 3}),
          "place two independent layouts");
    auto* first = FeaturePlots::EditLayout(layouts, 1);
    check(first && features.GetLayout(6, 1) == first && f.world.View(7).GetFeatureLayout() == first &&
          !FeaturePlots::GetLayout(layouts, 65537) && first->GetPlots() == FeaturePlotArray{7, 6} &&
          first->GetLowestPlotIndex() == 6 && f.world.GetFeatureCount(71) == 2,
          "wrapped coordinates resolve the same layout and count its lowest plot");
    first->Add(65535);
    first->Add(7);
    features.Clear(1, -1);
    features.Clear(0, 0);
    check(layouts.size() == 3 && features.GetLayoutIndex(1) == first, "invalid and unlinked origins");
    {
        Fixture other;
        other.world.Initialize();
        auto& independent = other.harvest.layouts;
        check(FeaturePlots::AllocateLayout(independent) == 1, "second map starts at one");
        independent.at(1).Add(9);
        other.harvest.feature_plots[9].layout = 1;
        features.Clear(6, 1);
        check(!features.GetLayoutIndex(1) && !f.harvest.feature_plots.at(7).layout &&
              !f.harvest.feature_plots.at(6).layout && !f.harvest.feature_plots.contains(65535) &&
              f.harvest.feature_plots.at(7).direction == 4 && f.yields.plots[6].feature == 0 &&
              f.cities.plots[7].feature == 0 && f.world.GetNaturalWonderCount() == 2 &&
              f.world.View(11).GetFeatureLayout() == features.GetLayoutIndex(2) &&
              other.world.View(9).GetFeatureLayout() == &independent.at(1),
              "clear only links in this layout, skipping absent members and retaining feature state");
        features.Clear(1, 1);
        other.world.Uninitialize();
    }
    check(layouts.FirstFree() == 1 && features.GetLayoutIndex(2), "nested map teardown is independent");
    std::vector<Id> removed;
    f.harvest.update_appeal = [&](const auto& plot) {
        check(features.GetLayoutIndex(2) && !f.harvest.feature_plots.at(plot.index).layout,
              "member detached before appeal and before layout release");
        removed.push_back(plot.index);
    };
    check(f.harvest.ClearFeature(*f.map.GetPlot(11)) && removed == std::vector<Id>{12, 11} &&
          !features.GetLayoutIndex(2) && f.world.GetNaturalWonderCount() == 1 &&
          layouts.FirstFree() == 2, "terrain removal follows member order before recycling");
    f.harvest.update_appeal = {};
    check(f.terrain.SetMultiTiledFeatureType(std::vector<Id>{11, 12}, {0, 2}) &&
          f.world.View(11).GetFeatureLayout() == features.GetLayoutIndex(2) &&
          features.GetLayoutIndex(2)->GetPlots() == FeaturePlotArray{11, 12} &&
          FeaturePlots::AllocateLayout(layouts) == 1, "placement reuses the most recently removed slot");
    const auto* stable = features.GetLayoutIndex(2);
    for (unsigned i = 3; i <= 16; ++i)
        check(FeaturePlots::AllocateLayout(layouts) == i, "fresh slots follow ascending order");
    check(layouts.Capacity() == 24 && features.GetLayoutIndex(2) == stable &&
          !FeaturePlots::GetLayout(layouts, 17) && !FeaturePlots::GetLayout(layouts, 24),
          "block growth preserves object addresses and rejects vacant and out-of-bounds indices");
    features.Uninitialize();
    check(layouts.empty() && layouts.Capacity() == 24 && !FeaturePlots::GetLayout(layouts, 0) &&
          features.Initialize() && layouts.size() == 1 && layouts.FirstFree() == 1,
          "teardown releases all layouts and restart reserves only zero");
    GameCore::Map::FeatureLayout* entry = nullptr;
    const auto id = layouts.Add(&entry);
    check(id == 0x10001 && entry == layouts.GetAtIndex(1) && !layouts.GetAtIndex(id) &&
          layouts.Remove(id) && !layouts.Remove(id) && layouts.FirstFree() == 1,
          "generated IDs work for removal while raw layout lookup takes only indices");
    features.Uninitialize();
    layouts.Destroy();
    check(!layouts.Capacity() && !layouts.Generation() && layouts.FirstFree() == UINT32_MAX,
          "explicit block release returns to empty state");
}

void storage() {
    Fixture f;
    auto& w = f.world;
    w.Initialize();
    auto& territories = w.EditTerritories();
    check(&territories.GetParent() == &f.map && territories.by_plot == std::vector<Id>(20, -1),
          "map component binds a dense territory index");
    auto add = [&] {
        auto& entry = territories.entries[4];
        entry.id = 0x10004;
        territories.SetAtPlot(7, entry);
    };
    add();
    territories.Initialize();
    check(territories.entries.size() == 1 && !territories.EditAtPlot(7),
          "initialize drops plot links only");
    add();
    territories.Reset();
    check(territories.entries.empty() && territories.by_plot == std::vector<Id>(20, -1),
          "reset clears records and invalidates links");
    add();
    territories.Uninitialize();
    check(territories.entries.empty() && territories.by_plot.empty(), "territory release");

    const auto& p = *f.map.GetPlot(7);
    auto& grid = w.EditUnits();
    const ComponentID occupant{PlayerTypes(4), 0x20001, ComponentID::UNIT};
    grid.Initialize(f.map.GetGridWidth(), f.map.GetGridHeight());
    auto& layer = *grid.AddLayer(0x80000001u);
    grid.AddUnit(occupant, p.location, 0x80000001u);
    const GameCore::LayeredPlotCoord location{p.location, 0x80000001u};
    check(grid.GetLayers()[grid.GetLayerIDIndex(0x80000001u)].GetGrid() == &layer && grid.GetUnits(location).size() == 1 &&
          grid.GetUnits(location).front() == occupant &&
          grid.GetUnits(GameCore::LayeredPlotCoord{p.location, 0}).empty(), "layer id lookup");
    layer.Destroy();
    layer.Destroy();
    check(!layer.GetAllocationCount() && grid.GetUnits(location).empty(), "idempotent grid release");

    using GameCore::Map::FeaturePlots;
    auto& features = w.EditFeaturePlots();
    auto& layouts = f.harvest.layouts;
    const auto slot = FeaturePlots::AllocateLayout(layouts);
    const auto second = FeaturePlots::AllocateLayout(layouts);
    check(slot == 1 && second == 2 && layouts.Generation() == 0x20000 &&
          FeaturePlots::EditLayout(layouts, 0) && !FeaturePlots::EditLayout(layouts, 65537),
          "reserved feature slot, generation and raw index range");
    auto& layout = *FeaturePlots::EditLayout(layouts, slot);
    layout.Add(0x10007);
    layout.Add(4);
    layout.Add(4);
    f.harvest.feature_plots[7].layout = slot;
    check(layout.GetPlots() == GameCore::Map::FeaturePlotArray{7, 4, 4} &&
          w.View(7).GetFeatureLayout() == &layout && layout.GetLowestPlotIndex() == 4,
          "live layout, narrowing and duplicates");
    layout.Clear();
    check(layout.GetPlots().empty() && layout.GetLowestPlotIndex() == 4,
          "clear leaves the prior minimum");
    layout.Add(8);
    check(layout.GetLowestPlotIndex() == 8, "first add recomputes the cleared minimum");
    FeaturePlots::DeallocateLayout(layouts, 0);
    FeaturePlots::DeallocateLayout(layouts, slot);
    FeaturePlots::DeallocateLayout(layouts, slot);
    FeaturePlots::DeallocateLayout(layouts, second);
    check(FeaturePlots::EditLayout(layouts, 0) && !w.View(7).GetFeatureLayout() &&
          FeaturePlots::AllocateLayout(layouts) == second && FeaturePlots::AllocateLayout(layouts) == slot &&
          FeaturePlots::AllocateLayout(layouts) == 3 && features.GetLayoutIndex(slot)->GetPlots().empty(),
          "recycle once, newest first");

    auto& cities = w.GetCityPlots();
    auto& tile = f.cities.plots[7];
    const auto& view = w;
    auto& yields = w.GetImprovementYields();
    const auto observer = yields.local_observer;
    yields.local_observer = 7;
    check(&yields == &f.yields && view.GetImprovementYields().local_observer == 7,
          "mutable and const map views refer to the builder's yield rules");
    yields.local_observer = observer;
    check(!w.GetCity(7).IsValid() &&
          !w.GetCity(UINT32_MAX).IsValid() && !w.GetCityAttributes({-1, -1}).IsValid() &&
          !cities.GetPlotYieldData(-1) && !cities.GetPlotYieldData(7) &&
          cities.GetPurchasedByCityID({-1, -1}) == WorkerCityID{-1, UINT32_MAX}, "empty city views");
    tile.attributes = 15;
    check(&cities.EditAttributes(tile) == &tile && tile.attributes == 1 &&
          cities.EditAttributes(tile).attributes == 1 && f.cities.next_attribute == 2,
          "replace invalid attribute handle and reuse valid one");
    GameCore::Player::Religion religion{0};
    const WorkerCityID key{0, 0x10002};
    auto& city = f.cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    tile.SetOwningCity(key);
    auto& live = f.yields.plots[7];
    live.owner = 0;
    live.city_id = key.id;
    check(!w.GetCity(7).IsValid() && &w.GetCityAttributes(p.location) == &tile &&
          cities.GetPurchasedByCityID(p.location) == key, "purchased plot outside city center");
    f.defs.districts = {{py::city_center}};
    const py::DistrictState center{0};
    live.district = &center;
    const ComponentID identity{PlayerTypes(0), key.id, ComponentID::CITY};
    Simulation::Map::LiveCityMap parent(f.yields);
    struct Cities : GameCore::Map::CityContainer {
        using CityContainer::CityContainer;
        using CityContainer::m_uiWidth;
        using CityContainer::m_uiHeight;
        using CityContainer::m_pkParent;
    };
    static_assert(sizeof(GameCore::Map::CityContainer) == 16);
    static_assert(sizeof(GameCore::Cache::Map::CityContainer) == 16);
    static_assert(std::is_same_v<decltype(Cities::m_pkParent), GameCore::Map::IInstance*>);
    static_assert(offsetof(Cities, m_uiWidth) == 0 && offsetof(Cities, m_uiHeight) == 4 &&
                  offsetof(Cities, m_pkParent) == 8);
    Cities container(&parent);
    check(container.m_pkParent == &parent && !container.m_uiWidth && !container.m_uiHeight,
          "city container borrows its parent and starts with zero dimensions");
    container.Initialize(f.map.GetGridWidth(), f.map.GetGridHeight());
    check(w.GetCity(7) == identity && w.GetCities().GetCity(p.location) == identity && container.GetCity(p.location.x, p.location.y) == identity &&
          !container.GetCity(-1, -1).IsValid(), "city center identity");
    container.RemoveCity(identity, p.location);
    container.Clear();
    container.Uninitialize();
    check(container.GetCity(p.location) == identity, "return-only mutations leave the district authoritative");
    live.district = nullptr;
    container.AddCity(identity, p.location);
    check(!container.GetCity(p.location).IsValid(), "addition cannot manufacture a city center");
    live.district = &center;
    const auto id = f.cities.AddPlotYields(p, city, -1);
    tile.SetPlotYieldEffect(id);
    check(cities.GetPlotYieldData(7) && cities.GetPlotYieldData(7) == f.cities.GetPlotYields(id),
          "live effect lookup");
    const auto* data = cities.GetPlotYieldData(7);
    check(data->GetCity() == &city && data->GetPlot() == w.BorrowPlot(7) &&
          data->GetPlotIndex() == 7 && data->GetPlotLocation() == p.location,
          "yield data borrows the original city and stable map plot");
    auto geometry = p;
    geometry.index = 999;
    const GameCore::Map::Plot::Instance plot_view{f.terrain, geometry};
    const GameEffects::PlotYieldData borrowed{&plot_view, &city, GameCore::ImprovementTypes(-1)};
    check(borrowed.GetPlotIndex() == 7, "lookup uses coordinates in the plot's map");
    geometry.location = f.map.GetPlot(8)->location;
    check(borrowed.GetPlotIndex() == 8 && borrowed.GetPlotLocation() == geometry.location,
          "borrowed location changes remain visible");
    f.cities.yield_rules = nullptr;
    check(!cities.GetPlotYieldData(7), "unbound effects");
    f.cities.yield_rules = &f.yields;
    f.cities.RemovePlotYields(id);
    check(!cities.GetPlotYieldData(7), "removed effect");

    GameCore::Player::Resources stock{Economic{100}, {std::nullopt, std::nullopt}};
    f.build.players[0].stock = &stock;
    ProjectDefinition projects[1]{};
    projects[0].prerequisite_resource = 0;
    ProjectStats stats;
    ProjectProduction work{projects, stats};
    work.can_access_resource = [&](Id resource) {
        return w.CanAccessResourceForProjectProduction(city, resource);
    };
    city.queue.effects.projects = &work;
    stock.ChangeResourceAmount(0, ResourceOwnership::Exported, 3);
    check(!w.CanAccessResourceForProjectProduction(city, 0) && !city.queue.CanAdvance(0, false),
          "exports excluded on project admission");
    stock.ChangeResourceAmount(0, ResourceOwnership::Imported, 1);
    stock.ChangeResourceAmount(1, ResourceOwnership::Owned, 1);
    check(w.CanAccessResourceForProjectProduction(city, 0) &&
          w.CanAccessResourceForProjectProduction(city, 1) && city.queue.CanAdvance(0, false),
          "either stock category suffices on project admission");

    std::vector<Id> amounts{1, 2, 3};
    w.EditAreas().Add()->ResetPlayerYields(amounts);
    check(amounts == std::vector<Id>{0, 0}, "clear in yield definition order");
}

void observer() {
    using Visibility::State;
    Fixture f;
    auto& w = f.world;
    auto& reveal = f.harvest.reveal;
    auto& sight = f.sight;
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    f.game.allocation = f.game.lists.ever_alive = {0, 1};
    f.game.local_observer = 1;
    w.Initialize();

    using Log = std::vector<std::tuple<Hash, Id, Id>>;
    Log log;
    constexpr Hash add = 0x195088c7, remove = 0x265857f7, resource = 0x9aea8529,
                   route = 0x33d8725a, improvement = 0xf391d7b3;
    reveal.report = [&](Hash event, PlotCoord p, std::optional<Id> value) {
        log.emplace_back(event, f.map.GetPlotIndex(p), value.value_or(-9));
    };
    f.build.plot_report = [&](Hash event, PlotCoord p, Id state) {
        log.emplace_back(event, f.map.GetPlotIndex(p), state);
    };
    sight.effects.propagate = [&](Id player, Id plot, State state, Hash mask, bool first,
                                  Id origin, Id range, GameCore::Player::ComponentID source) {
        check(player == 1 && !first && origin == -1 && range == 1 && source == Visibility::no_source,
              "refresh visibility defaults");
        log.emplace_back(mask, plot, Id(state));
    };
    sight.SetGroupRevealed(Visibility::combined, 1, 2, true);
    sight.SetGroupRevealed(Visibility::combined, 0, 2, true);
    sight.EditVisibility(1).SetGroupVisibilityCount(Visibility::combined, 3, 1);
    sight.SetGroupRevealed(Visibility::combined, 0, 4, true);
    f.yields.plots[2].resource = f.yields.plots[3].resource = 1;
    sight.SetRevealedResourceType(1, 2, 0);
    sight.SetRevealedResourceType(0, 2, 1);
    sight.SetRevealedResourceType(0, 4, 1);
    pillage.routes[2].type = pillage.routes[3].type = pillage.routes[5].type = 1;
    sight.SetRevealedRouteType(1, 2, 1);
    sight.SetRevealedRouteType(0, 2, 0);
    sight.SetRevealedRouteType(0, 4, 1);
    sight.SetRevealedRouteType(1, 5, 2);
    f.yields.plots[3].improvement = 1;
    sight.SetRevealedImprovementType(1, 3, 1);

    const Log resources{{add, 2, -9}, {resource, 2, 1}, {remove, 3, -9}};
    check(reveal.RestoreVisibility(*f.map.GetPlot(2)) && reveal.RestoreVisibility(*f.map.GetPlot(3)) &&
          log == resources, "resource restore checks any remembered type");
    log.clear();
    check(reveal.RestoreVisibility() && log == resources, "skip empty resource plots");
    log.clear();
    check(reveal.SwapVisibility(-1) && log == resources, "missing old observer restores resources");
    log.clear();
    check(routes.RestoreVisibility(*f.map.GetPlot(3)) && log.empty() &&
          routes.RestoreVisibility(*f.map.GetPlot(2)) && log == Log{{route, 2, 1}},
          "route restore requires the exact remembered type");
    log.clear();
    check(routes.RestoreVisibility() && log == Log{{route, 2, 1}}, "only matching routes");
    log.clear();
    check(routes.SwapVisibility(-1) && log == Log{{route, 2, 1}}, "missing observer restores routes");
    log.clear();
    check(reveal.SwapVisibility(1) && routes.SwapVisibility(1) && w.SwapVisibility(1) && log.empty(),
          "same observer");
    f.game.visibility_disabled = true;
    check(w.RestoreVisibility(0xff) && log.empty(), "disabled restore");
    const Log changes{{resource, 2, 1}, {resource, 4, 0}, {improvement, 3, 2},
                      {route, 2, 1}, {route, 3, 2}};
    check(w.SwapVisibility(0) && log == changes,
          "swap still compares memory and live route matches when updates are disabled");
    log.clear();
    f.game.visibility_disabled = false;
    check(w.RestoreVisibility(0x105) && log == Log{{0x101, 2, 1}, {0x101, 3, 2}, {add, 2, -9},
          {resource, 2, 1}, {remove, 3, -9}, {improvement, 3, 2}, {route, 2, 1}},
          "restore skips unknown, clears only resource bit, then runs all builders");
    log.clear();
    const Log restore{{0xfb, 2, 1}, {0xfb, 3, 2}, {add, 2, -9}, {resource, 2, 1},
                      {remove, 3, -9}, {improvement, 3, 2}, {route, 2, 1}};
    check(w.GameRestoreVisibility() && log == restore, "game restores full mask");
    log.clear();
    check(w.SwapVisibility(-1) && log == restore, "map swap with no old observer");
    log.clear();
    check(w.GameSwapVisibility(-1) && log == restore, "game swap with no old observer");
    log.clear();
    Log swap{{0xff, 3, 2}, {0xff, 4, 0}};
    swap.insert(swap.end(), changes.begin(), changes.end());
    check(w.GameSwapVisibility(0) && log == swap, "including the transition back to unknown");
    log.clear();
    AutoplayEffects hooks;
    w.BindVisibility(hooks);
    f.game.local_observer = 0;
    f.processor.SetLocalObserverTo(1, hooks);
    check(log == swap && !f.gameplay.calls && !f.map_rng.calls &&
          sight.GetRevealedRouteType(1, 5) == 2 && sight.GetRevealedResourceType(0, 4) == 1,
          "processor updates the live observer before swap without changing memory");
    log.clear();
    f.processor.SetLocalPlayerAndObserver(1, 0, false, hooks);
    check(log == restore, "switching local player restores through the same observer");
    log.clear();
    sight.effects.propagate = {};
    sight.effects.report = [&](const Visibility::Report& row) {
        log.emplace_back(row.event, f.map.GetPlotIndex(row.location), Id(row.state));
    };
    w.RestoreVisibility(0xff);
    check(log == Log{{0x827289e6, 2, 1}, {route, 2, 1}, {0x827289e6, 3, 2},
          {improvement, 3, 2}, {route, 3, 2}, {add, 2, -9}, {resource, 2, 1}, {remove, 3, -9},
          {improvement, 3, 2}, {route, 2, 1}}, "live resource mask and repeated builder reports");
}

void propagation() {
    using Visibility::State;
    Fixture f;
    auto& w = f.world;
    auto& sight = f.sight;
    f.grants.types = {{.hash = 0x3000}, {.hash = 0x4000, .team_visibility = true}};
    f.game.grants = &f.grants;
    f.game.InitializePlayerManager();
    for (Id id : {0, 1}) {
        f.config.slots[id] = GameCore::Configuration::Player::Instance{1, 2, 3, init::major};
        f.game.ManagerInitializePlayer(id, 0);
        f.grants.State(id);
    }
    f.game.local_observer = 0;
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    w.Initialize();
    GameCore::Game::Fallout::Manager fallout{f.map};
    fallout.OnMapInitialized();
    w.fallout = &fallout;
    GameCore::Game::NationalParks parks{f.build};
    w.parks = &parks;
    constexpr Id plot = 6;
    const auto loc = f.map.GetPlotXY(plot);
    fallout.SetFalloutTurnsRemaining(plot, 2);
    parks.parks.emplace_back();
    parks.parks.front().founder = GameCore::PlayerTypes{1};
    parks.parks.front().plots = {plot, 7, 11, 12};
    auto& tile = f.yields.plots[plot];
    tile.owner = 0;
    tile.city_id = 0x10001;
    tile.feature = 0;
    tile.improvement = 1;
    pillage.routes[plot].type = 1;
    f.defs.districts = {{py::city_center}};
    const py::DistrictState center{0};
    tile.district = &center;
    auto& attributes = f.cities.EditCityAttributes(*f.map.GetPlot(plot));
    attributes.SetOwningCity({0, tile.city_id});
    attributes.SetDistrict(42);
    GameCore::Player::Religion religion{0};
    auto& city = f.cities.players[0].cities.try_emplace(tile.city_id, WorkerCityID{0, tile.city_id},
                                                      religion).first->second;
    city.buildings.entries = {{plot}, {-1}, {plot}};
    city.queue.construction_plots = {-1, plot};
    auto& units = w.EditUnits();
    auto add = [&](Id owner, Hash type, Id layer) {
        auto* unit = f.grants.Create(owner, type);
        unit->operations.location = loc;
        units.AddUnit({PlayerTypes(owner), unit->id, ComponentID::UNIT}, loc, layer, f.map);
        return ComponentID{PlayerTypes(owner), unit->id, ComponentID::UNIT};
    };
    const auto source = add(0, 0x3000, 0);
    const auto other = add(1, 0x4000, 0);
    const auto last = add(1, 0x3000, 9);
    units.AddUnit({PlayerTypes(0), 7, ComponentID::UNIT}, loc, 9, f.map);
    f.game.players[0].revealed_features.resize(2);
    sight.SetGroupRevealed(Visibility::combined, 0, plot, true);
    sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, plot, 1);
    sight.SetRevealedResourceType(0, plot, 1);
    std::vector<Hash> order;
    std::vector<Visibility::Report> reports;
    sight.effects.report_block = [&](Hash event, bool begin) {
        check(event == 0x827289e6, "plot event block");
        order.push_back(begin ? 1 : 2);
    };
    sight.effects.report = [&](const Visibility::Report& r) {
        order.push_back(r.event);
        reports.push_back(r);
        if (r.target == source) units.RemoveUnit({PlayerTypes(1), other.GetID(), ComponentID::UNIT}, loc, 0);
    };
    sight.effects.complete_movement = [&](GameCore::Player::ComponentID id) {
        check(id == source && !f.game.players[0].GetRevealedFeature(0), "completion before discovery");
        order.push_back(3);
    };
    sight.PropagateVisibilityChanges(0, plot, State::revealed, 0xff, true, 4, 2, source);
    check(order == std::vector<Hash>{1, 0x827289e6, 0x8cbda9f3, 0x878cd252, 3, 0x36c9b2b4,
          0x9aea8529, 0xf391d7b3, 0x33d8725a, 0xd5243371, 0x28d6ebbe, 0x037a1bee, 0x037a1bee,
          0x037a1bee, 0x1d355e83, 0xc1300ee7, 0xc1300ee7, 0xc1300ee7, 2},
          "masked propagation order including snapshot units and queued buildings");
    check(reports[0].origin == 4 && reports[0].range == 2 && reports[0].source == source &&
          reports[0].location == loc && reports[1].state == State::unknown && reports[3].type == 0 &&
          reports[7].target == parks.parks.front().GetID() && reports[8].target == attributes.GetDistrict() &&
          reports[9].type == 0 && reports[10].type == 2 && reports[11].type == 1 &&
          reports[12].target == w.GetCity(plot), "component targets and payloads");
    check(reports[13].target == source && reports[13].state == State::visible &&
          reports[14].target == other && reports[14].state == State::revealed &&
          reports[15].target == last && reports[15].state == State::visible,
          "the unit's own visibility includes foreign team restrictions");
    order.clear();
    sight.SetRevealedResourceType(0, plot, -1);
    sight.PropagateVisibilityChanges(0, plot, State::unknown, 6, true, -1, 1, source);
    check(order == std::vector<Hash>{1, 0x878cd252, 2}, "unknown wonder and hidden resource");
    order.clear();
    f.game.players[0].SetRevealedFeature(0, true);
    sight.PropagateVisibilityChanges(0, plot, State::visible, 3, true, -1, 1, source);
    check(order == std::vector<Hash>{1, 0x827289e6, 0x8cbda9f3, 0x878cd252, 2} &&
          reports[reports.size() - 2].state == State::visible, "known wonder and visible fallout");
    order.clear();
    sight.RefreshVisibility(0, plot, State::visible, 0x80);
    check(order == std::vector<Hash>{1, 0xc1300ee7, 0xc1300ee7, 2}, "subsequent live unit list");
    order.clear();
    sight.PropagateVisibilityChanges(0, plot, State::visible, 0, false, -1, 1, source);
    check(order == std::vector<Hash>{1, 2}, "zero mask still brackets reports");
    order.clear();
    f.game.players[0].SetRevealedFeature(0, false);
    f.game.players[0].encountered_units.resize(2);
    Visibility::Discovery discovery{f.grants, f.yields, 0};
    sight.discovery = &discovery;
    f.yields.plots[8].feature = 0;
    discovery.found_wonder = [&](Id, Id, PlotCoord) { order.push_back(4); };
    sight.ChangeVisibilityCount(0, 8, 1, -1, false, false, plot, 1, source);
    check(order == std::vector<Hash>{1, 0x827289e6, 0x878cd252, 3, 0x36c9b2b4, 2, 4} &&
          f.game.players[0].GetRevealedFeature(0), "ordinary gain completes movement before discovery");
}

void access() {
    Fixture f;
    auto& w = f.world;
    const auto& r = w;
    check(&Map::Get(f.game) == &r && &Map::Edit(f.game) == &w &&
          &Map::EditInstance(f.game) == &w && !r.GetGame(), "standalone map without a game registry");
    try {
        (void)w.GetParent();
        check(false, "unbound map parent accepted");
    } catch (const std::logic_error&) {}
    Components::Context parent;
    Components::Game game(parent, {});
    f.game.components = &game;
    check(r.GetGame() == &game && &w.GetParent() == &game && &w.EditParent() == &game,
          "one current game parent for all three accessors");
    f.game.components = nullptr;
    check(!w.GetOwnedPlotCount() && !w.GetNaturalWonderCount() &&
          !w.GetLandPlotCount() && !w.GetAreas().GetCount() && f.terrain.recalculate_regions &&
          f.terrain.build_continents && f.harvest.resource_count.empty() &&
          f.harvest.land_resource_count.empty(), "fresh map counters, containers and callbacks");
    check(!w.EditPlot(-1) && !w.EditPlot(20) && w.EditPlot(19) == f.map.GetPlot(19) &&
          w.EditPlotUnchecked(19) == w.EditPlot(19), "checked and unchecked plot access");
    check(!w.EditPlot(-1, 1) && !w.EditPlot(0, 4) && w.EditPlot(4, 3) == w.EditPlot(19),
          "rectangular map limits");
    Fixture wrapped(5, 4, true);
    check(wrapped.world.EditPlot(-1, 2) == wrapped.map.GetPlot(14) &&
          !wrapped.world.EditPlot(-9999, 1) && !wrapped.world.EditPlot(2, -9999),
          "wrap after rejecting invalid coordinates");
    auto& seam = wrapped.world;
    check(!seam.EditPlotCheckInvalid(-9999, 2) && !seam.EditPlotCheckInvalid(1, -9999) &&
          !seam.EditPlotCheckInvalid({-9999, 2}) && !seam.EditPlotCheckInvalid({1, -9999}),
          "both sentinel axes reject before indexing");
    check(seam.EditPlotCheckInvalid(-1, 2) == wrapped.map.GetPlot(9) &&
          seam.EditPlotCheckInvalid({5, 1}) == wrapped.map.GetPlot(10) &&
          seam.EditPlotUnchecked(-1, 2) == wrapped.map.GetPlot(9) &&
          seam.EditPlotUnchecked({5, 1}) == wrapped.map.GetPlot(10),
          "raw indices cross a row without wrapping");
    check(&w.GetAreaBuilder() == &r.GetAreaBuilder() && &w.GetAreaBuilder().parent == &w &&
          &w.GetLandmassBuilder() == &r.GetLandmassBuilder() && &w.GetLandmassBuilder().parent == &w &&
          &w.GetRegionBuilder() == &r.GetRegionBuilder() && &r.GetRegionBuilder().map == &f.map &&
          &w.GetStartPositioner() == &r.GetStartPositioner() && &r.GetStartPositioner().game == &f.game,
          "builders belong to the same instance");
    check(&w.GetResourceBuilder() == &f.harvest.reveal && &r.GetResourceBuilder() == &f.harvest.reveal &&
          &w.GetTerrainBuilder() == &f.terrain && &r.GetTerrainBuilder() == &f.terrain &&
          &w.GetImprovementBuilder() == &f.build && &r.GetImprovementBuilder() == &f.build &&
          !w.GetRouteBuilder() && !r.GetRouteBuilder(), "live builders");
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    check(w.GetRouteBuilder() == &routes && r.GetRouteBuilder() == &routes, "live route builder");
    check(&w.GetCityPlots() == &r.GetCityPlots() && &r.GetCityPlots().world == &f.cities &&
          &w.EditFeaturePlots() == &r.GetFeaturePlots() && r.GetFeaturePlots().m_pkParent == &w &&
          &w.EditCities() == &r.GetCities() &&
          &w.EditUnits() == &r.GetUnits() && &w.EditUnits() == &f.grants.occupants,
          "shared plots, cities and units");
    check(&w.EditPlayerVisibility() == &f.sight && &w.GetPlayerVisibility() == &f.sight &&
          &r.GetPlayerVisibility() == &f.sight && &r.GetPlayerVisibility(-1) == &f.sight.GetVisibility(-1),
          "shared sight views");
    check(&w.EditAreas() == &r.GetAreas() && &w.EditAreas().parent == &w &&
          &w.EditRegions() == &r.GetRegions() && &w.EditRegions() == &w.GetRegionBuilder().container &&
          &w.EditLandmasses() == &r.GetLandmasses() && &w.EditLandmasses().parent == &w &&
          &w.EditContinents() == &r.GetContinents(),
          "mutable and read-only containers");
}

struct Listener : GameCore::Map::Component::IInstance {
    Id id;
    std::vector<Id>& log;
    Listener(GameCore::Map::IInstance* parent, Id i, std::vector<Id>& out) : IInstance(parent), id(i), log(out) {}
    void Initialize() override { log.push_back(id); }
    void Uninitialize() override { log.push_back(-id); }
};

void native_lifetime() {
    namespace Native = GameCore::Map;
    Simulation::Test::ConstructionFixture f;
    Components::Context parent;
    Components::Game game(parent, {});
    game.map = std::make_unique<Components::Map>(game);
    f.game.components = &game;
    std::vector<Id> order;
    for (int i : {1, 2})
        game.map->AddComponent(std::make_unique<Listener>(game.map.get(), i, order), "Listener");
    struct Sync : Simulation::ArchiveSync {
        std::vector<std::string_view> released;
        bool detached = false;
        std::weak_ptr<int> values;
        bool valuesReleasedFirst = true;
        void Release(FAutoArchive&, const FAutoArchive::Variable& v) noexcept override {
            valuesReleasedFirst &= values.expired();
            released.push_back(v.name);
        }
        void Detach(FAutoArchive&) noexcept override { detached = true; }
    } sync;
    sync.released.reserve(7);
    std::unique_ptr<Native::IInstance> owner = std::make_unique<Native::Instance>(f.map, f.world, &sync);
    auto& map = static_cast<Native::Instance&>(*owner);
    f.game.map_instance = &map;
    f.game.visibility = &map.EditPlayerVisibility();
    map.Initialize();
    auto witness = std::make_shared<int>(1);
    sync.values = witness;
    map.GetTerrainBuilder().recalculate_regions = [held = std::move(witness)] {};
    map.ChangeLandPlotCount(2);
    map.ChangeOwnedPlots(1);
    map.ChangeNaturalWonderCount(3);
    const auto& fields = map.m_syncArchive.variables;
    check(map.m_syncArchive.GetID() == ComponentID{PlayerTypes(-1), 0, ComponentID::MAP_INSTANCE}.GetBits() &&
          fields.size() == 7 && fields[0].value == &map.GetTerrainBuilder().land_plots &&
          fields[1].value == &map.owned_plots &&
          fields[2].value == &map.GetTerrainBuilder().world.natural_wonders &&
          fields[3].value == &map.GetTerrainBuilder().world.resource_count &&
          fields[4].value == &map.GetTerrainBuilder().world.land_resource_count &&
          fields[6].value == &map.GetUnits() && map.GetLandPlotCount() == 2 &&
          map.GetOwnedPlotCount() == 1 && map.GetNaturalWonderCount() == 3, "live archive bindings");
    check(owner->GetPlot(3) == f.map.GetPlot(3) && map.EditPlot(3) == owner->GetPlot(3) &&
          &owner->GetCities() == &map.GetCities(), "interface shares storage and city container");
    f.cities.EditCityAttributes(*owner->GetPlot(3)).SetPlayer(1);
    owner.reset();
    check(order == std::vector<Id>{1, 2, -2, -1} && !f.game.map_instance && !f.game.visibility &&
          !f.yields.visibility && !f.map.GetPlot(3) && !f.cities.plots.at(3).HasCityAttributes(),
          "virtual deletion uninitializes components and plot state");
    check(sync.detached && sync.valuesReleasedFirst && sync.released == std::vector<std::string_view>{"m_kUnits", "m_aPlots",
          "m_aiLandResourceCount", "m_aiResourceCount", "m_iNaturalWonderCount",
          "m_iOwnedPlots", "m_iLandPlots"}, "reverse archive release before detach");
    order.clear();
    {
        auto old = std::make_unique<Native::Instance>(f.map, f.world);
        f.game.map_instance = old.get();
        old->Initialize();
        Native::Instance restored(f.map, f.world);
        f.game.map_instance = &restored;
        restored.Initialize();
        f.cities.EditCityAttributes(*restored.GetPlot(3)).SetPlayer(1);
        old.reset();
        check(f.game.map_instance == &restored && f.cities.plots.at(3).HasCityAttributes() &&
              order == std::vector<Id>{1, 2, 1, 2}, "old map leaves replacement plot and component bindings live");
        check(restored.GetPlot(3) == f.map.GetPlot(3) && restored.GetPlot(3)->index == 3 &&
              !restored.GetLandPlotCount() && !restored.GetOwnedPlotCount(), "same grid reused");
        restored.Uninitialize();
    }
    check(order == std::vector<Id>{1, 2, 1, 2, -2, -1} && !f.gameplay.calls && !f.map_rng.calls,
          "explicit shutdown followed by destruction does not repeat component hooks");
    f.game.components = nullptr;
}

void core_access() {
    namespace Native = GameCore::Map;
    using GameCore::Context::Globals;
    Fixture f;
    struct Restore {
        GameCore::Context::Instance* prior = Globals::ms_pkCurrentContext;
        ~Restore() { Globals::ms_pkCurrentContext = prior; }
    } restore;
    Test::DefinitionContext context(f.game);
    Components::Context parent;
    Components::Game game(parent, {});
    f.game.components = &game;
    auto& map = f.world;
    map.Initialize();
    const GameCore::Interfaces::ICore& core = map.GetParent();
    check(core.IsKindOf(0) && !core.IsKindOf(1) && core.IsFinalKindOf(0) && !core.IsFinalKindOf(1) &&
          map.IsKindOf(0) && !map.IsKindOf(1) && map.IsFinalKindOf(0) && !map.IsFinalKindOf(1),
          "game and map live core type");
    check(&Native::Get() == &map && &Native::EditInstance() == &map && &Native::Edit() == &map &&
          &Native::Get(core) == &map && &Native::Get(&core) == &map &&
          &Native::GetInstance(map) == &map && &Native::GetInstance(&map) == &map,
          "both live overloads resolve the current concrete map");
    try {
        (void)Native::Get(nullptr);
        check(false, "null core accepted");
    } catch (const std::invalid_argument&) {}
    auto& cache = map.cache;
    cache = std::make_unique<GameCore::Cache::Map::Instance>(nullptr);
    f.yields.unowned_appeal = [](const Native::IInstance::Plot& plot) { return plot.index - 2; };
    cache->Initialize(&map, true);
    f.yields.unowned_appeal = [](const Native::IInstance::Plot&) { return 17; };
    check(cache->GetPlot(3)->GetAppeal() == 1 && f.yields.GetAppeal(*map.GetPlot(3)) == 17,
          "cached plot appeal survives a live rule change");
    check(&Native::Get(*cache) == cache.get() && &Native::Get(cache.get()) == cache.get() &&
          &Native::GetInstance(*cache) == cache.get() && &Native::GetInstance(cache.get()) == cache.get() &&
          Native::Get(*cache).GetPlot(3) != map.GetPlot(3), "cache snapshot has independent dense storage");
    const auto classes = map.terrain_classes;
    Native::UninitializeUtilities();
    check(map.terrain_classes == classes && !f.gameplay.calls && !f.map_rng.calls, "utility shutdown is empty");
    auto retained = std::move(cache);
    try {
        (void)Native::Get(*retained);
        check(false, "missing cache fell back to live data");
    } catch (const std::logic_error&) {}
    f.game.components = nullptr;
}

void route_component() {
    using Routes = GameCore::Map::Route::Manager;
    Fixture f(8, 4);
    Components::Context context;
    {
        Components::Game game(context, {}, f.config, f.map_rng, f);
        game.state->game.map = &f.map;
        game.state->game.map_instance = &f.world;
        game.map = game.CreateMap();
        game.map->RegisterComponents();
        game.map->CreateComponents();
        auto* routes = Routes::Edit(*game.map);
        check(routes && routes->parent == &f.map && routes->active &&
              game.map->GetComponentByIndex(0) == routes, "default route factory binds the concrete grid");
    }
    Components::Game components(context, {});
    components.map = components.CreateMap();
    auto& registry = *components.map;
    check(!Routes::Get(f.game) && !Routes::Edit(f.game), "standalone game has no registry");
    f.game.components = &components;
    registry.RegisterComponent("Other", Test::MapFactory("Other"));
    components.resolve_map = [&](std::string_view name) -> Components::MapFactory {
        check(name == "Route", "map requested route factory");
        return [&](GameCore::Map::IInstance* owner) {
            check(owner == &registry, "route factory parent");
            return Routes::CreateComponent(&f.world);
        };
    };
    registry.RegisterComponents();
    check(registry.route_index == 1 && !Routes::Get(registry) && !Routes::Edit(&registry),
          "registration precedes creation and uses assigned slot");
    Routes::RegisterComponent(registry, "Route", components.resolve_map("Route"));
    check(registry.route_index == 1 && registry.m_kComponentRegistry.size() == 2, "replace the same route slot");
    registry.CreateComponents();
    auto* routes = Routes::Edit(f.game);
    check(routes && Routes::Edit(registry) == routes && Routes::Edit(&registry) == routes &&
          Routes::Get(f.game) == routes && Routes::Get(registry) == routes &&
          Routes::Get(&registry) == routes && !routes->GetPortalCount(), "same live route manager");
    struct Restore {
        GameCore::Context::Instance* prior = GameCore::Context::Globals::ms_pkCurrentContext;
        ~Restore() { GameCore::Context::Globals::ms_pkCurrentContext = prior; }
    } restore;
    Test::DefinitionContext liveContext(f.game);
    using Improvements = GameCore::Map::Improvement::Manager;
    auto* keys = Routes::GetPropertyValueManager();
    check(&GameCore::Map::GetInstance() == &f.world && keys == f.map.GetPropertyValueManager() &&
          keys == Improvements::GetPropertyValueManager(), "live map property manager identity");
    f.world.InitializeComponents();
    Improvements::Initialize();
    const auto size = keys->names.size();
    Improvements::Initialize();
    check(keys->names.size() == size &&
          keys->names.at(static_cast<Hash>(GameCore::Map::Properties::Types::Route)) == "Route" &&
          keys->names.at(static_cast<Hash>(GameCore::Map::Properties::Types::Improvement)) == "Improvement",
          "distinct shared property names and idempotent improvement registration");

    auto* mountain = f.world.EditAreas().Add();
    mountain->SetMountains(true);
    f.build.tiles.at(9).area = mountain->GetID();
    f.build.tiles.at(13).area = mountain->GetID();
    const PlotCoord a{1, 2}, b{5, 2};
    routes->AddPortalAtPlot(a, {1, 1});
    routes->AddPortalAtPlot(b, {5, 1});
    check(Routes::Get(f.game)->GetSharedArea(a, b) == mountain, "live area identity");

    GameCore::Formation::Movement paths{{false, true}};
    paths.Initialize(f.map);
    Simulation::Movement::Player player{};
    SkipTurn::MoveServices services{player, f};
    services.finder = paths.finders.front().get();
    services.edge = [](PlotCoord from, PlotCoord to) {
        GameCore::Rules::Movement::Instance step{};
        step.grid = {8, 4, false, false};
        step.parameters.portal_cost = 2;
        step.from.location = from;
        step.to.location = to;
        return step;
    };
    routes->BindMovement(services);
    auto& search = services.finder->path;
    search.includes_naval = false;
    PlotCoord exit{};
    const GameCore::Pathfinder::WorkingNode node{1, 2};
    check(search.PathNodeExtraChildrenCount(node) == 1 &&
          search.PathNodeGetExtraChildren(node, 0, exit) && exit == b,
          "finder sees the live exit");
    Simulation::Movement::Values cost;
    search.queries.edge(a, b).CrossingPortal(cost);
    check(cost.regular_q8 == 512 && services.edge(a, b).portal_has_exit &&
          !services.edge(a, {0, 0}).portal_has_exit, "preview and execution use directed exits");
    auto* second = f.world.EditAreas().Add();
    second->SetMountains(true);
    f.build.tiles.at(14).area = second->GetID();
    routes->AddPortalAtPlot(b, {6, 1});
    routes->RemovePortalAtPlot(b, {5, 1});
    check(!services.edge(a, b).portal_has_exit && services.edge(b, a).portal_has_exit &&
          !search.PathNodeExtraChildrenCount(node) &&
          search.PathNodeExtraChildrenCount({5, 2}) == 1, "retained one-way link");
    routes->RemoveAllPortalsAtPlot(b);
    check(!search.PathNodeExtraChildrenCount({5, 2}) && !services.edge(b, a).portal_has_exit &&
          !search.PathNodeExtraChildrenCount(node) && !services.edge(a, b).portal_has_exit &&
          !search.queries.edge(a, b).portal_has_exit && !f.gameplay.calls && !f.map_rng.calls,
          "removing an entrance invalidates both live queries without RNG");
    f.world.UninitializeComponents();
}

void initialization_order() {
    Fixture f;
    auto& w = f.world;
    std::vector<Id> log;
    Components::Context context;
    Components::Game components(context, {});
    components.map = std::make_unique<Components::Map>(components);
    for (Hash i : {1, 2})
        components.map->AddComponent(std::make_unique<Listener>(components.map.get(), i, log), "Listener");
    components.map->RegisterComponent("uncreated", {});
    f.game.components = &components;
    w.InitializeComponents();
    w.UninitializeComponents();
    check(log == std::vector<Id>{1, 2, -2, -1}, "reverse component teardown");
    log.clear();
    w.register_key = [&](std::string_view key) {
        check(key == "Feature", "property registration");
        log.push_back(3);
    };
    w.formation_movement = [&](GameCore::Map::Instance& owner) {
        check(owner.GetRegionBuilder().initialized && owner.GetAreaBuilder().finder, "builders before movement");
        log.push_back(4);
    };
    w.trade_movement = [&](GameCore::Map::Instance&) { log.push_back(5); };
    w.initialized = [&](GameCore::Map::Instance& owner) {
        check(owner.GetUnits().FindLayer(0) && owner.GetCityPlots().initialized && owner.EditFeaturePlots().m_bInitialized,
              "signal after unit layer and plot managers");
        log.push_back(6);
    };
    f.game.allocation = {7};
    f.game.lists.ever_alive = {7};
    w.Initialize();
    check(log == std::vector<Id>{3, 4, 5, 1, 2, 6} &&
          w.GetPlayerVisibility(7).GetPlayerID() == 7, "default initialize");
    std::vector<Id> classes{9, 8, 7, 6, 5};
    InitializeUtilities(f.defs, classes);
    check(classes == std::vector<Id>{17, 8, 7, 6} && w.terrain_classes[0] == 17,
          "only first class copied, empty entries retain old value");
    auto* first = f.map.GetPlot(0);
    auto* finder = w.GetAreaBuilder().GetPathfinder();
    f.sight.EditVisibility(7).SetGroupRevealed(Visibility::own, 4, true);
    f.cities.EditCityAttributes(*first).SetPlayer(7);
    f.terrain.features.resize(2);
    f.terrain.features[0].tiles = 2;
    for (int i : {3, 4}) f.terrain.ApplyTerrainType(f.map.GetPlot(i), 0);
    check(f.terrain.SetMultiTiledFeatureType(std::vector<Id>{4, 3}, {0, 2}) &&
          w.View(3).GetFeatureLayout() && w.View(3).GetFeatureLayout() == w.View(4).GetFeatureLayout() &&
          w.View(3).GetFeatureLayout() == w.EditFeaturePlots().GetLayoutIndex(1),
          "terrain placement links both plots to the first available layout");
    check(w.GetCityPlots().Initialize() && w.EditFeaturePlots().Initialize() && w.EditFeaturePlots().GetLayoutIndex(1)->GetLowestPlotIndex() == 3 &&
          f.cities.plots.front().HasCityAttributes(), "idempotent plot manager setup");
    w.EditRegions().Add();
    w.EditContinents().push_back({});
    w.owned_plots = 8;
    f.harvest.resource_count[0] = 4;
    f.terrain.land_plots = 8;
    f.harvest.natural_wonders = 9;
    const auto* surface = w.GetUnits().FindLayer(0);
    w.EditUnits().AddUnit({PlayerTypes(7), 0x10000, ComponentID::UNIT}, first->location, 0);
    w.EditUnits().AddUnit({PlayerTypes(7), 0x10001, ComponentID::UNIT}, first->location, 8);
    f.grants.layer_zero_counts[0] = 1;
    w.View(0).EditImprovement().SetDirection(GameCore::DirectionTypes{2}, true);
    log.clear();
    w.Reset({5, 4, -111, 120, false, false, 21});
    check(w.GetUnits().FindLayer(0) == surface && w.GetUnits().GetLayerCount() == 2 &&
          !w.GetUnits().GetUnitCount(first->location, 0) && !w.GetUnits().GetUnitCount(first->location, 8) &&
          w.View(0).IsUnit() && w.View(0).GetImprovement().GetDirections() == 4,
          "reset clears unit grids before per-plot counts and properties");
    check(!w.View(3).GetFeatureLayout() && !w.View(4).GetFeatureLayout(),
          "reset releases the layout before reinitializing the plots");
    check(!w.GetCityPlots().initialized && !w.EditFeaturePlots().m_bInitialized && f.harvest.layouts.empty() &&
          !f.cities.plots[0].HasCityAttributes() && !w.GetRegions().GetCount() &&
          w.EditContinents().empty() && w.GetOwnedPlotCount() == 0 && !w.GetResourceCount(0) &&
          !w.GetNaturalWonderCount() && !w.GetLandPlotCount(), "reset counts and old containers");
    check(f.map.GetPlot(0) == first && w.GetAreaBuilder().GetPathfinder() == finder && finder->force_reset &&
          f.map.GetTopLatitude() == -90 && f.map.GetBottomLatitude() == 90 &&
          f.map.GetMapSize() == 21 && f.sight.GetPlayerCount() == 1, "same shape, independent clamp");
    w.InitPlots();
    check(!w.View(0).IsUnit() && !w.View(0).GetImprovement().GetDirections() &&
          !f.yields.plots[0].properties && w.GetUnits().FindLayer(0) == surface,
          "plot initialization clears counts and typed properties without reallocating the surface");
    check(w.GetCityPlots().initialized && w.EditFeaturePlots().m_bInitialized && f.map.GetPlot(0) == first &&
          f.sight.GetVisibility(7).IsRevealedToGroup(Visibility::own, 4), "retained visibility");
    for (int i : {6, 7}) f.terrain.ApplyTerrainType(f.map.GetPlot(i), 0);
    check(f.terrain.SetMultiTiledFeatureType(std::vector<Id>{6, 7}, {0, 3}) &&
          w.View(6).GetFeatureLayout() && w.View(6).GetFeatureLayout() == w.View(7).GetFeatureLayout() &&
          w.View(6).GetFeatureLayout() == w.EditFeaturePlots().GetLayoutIndex(1) &&
          !w.View(3).GetFeatureLayout() && !w.View(4).GetFeatureLayout() &&
          w.GetFeatureCount(71) == 1 && w.GetNaturalWonderCount() == 1,
          "reusing the layout slot after same-size reset leaves old plots detached");
    w.GetCityPlots().Uninitialize();
    w.EditFeaturePlots().Uninitialize();
    w.GetCityPlots().Uninitialize();
    w.EditFeaturePlots().Uninitialize();
    check(!w.GetCityPlots().initialized && !w.EditFeaturePlots().m_bInitialized, "repeat teardown");
    log.clear();
    w.Initialize({4, 3, 87, -88, true, false, 123});
    check(w.TerritoryBuilder().finder->GetWidth() == 4 && w.TerritoryBuilder().finder->GetHeight() == 3,
          "territory search follows new map dimensions");
    check(log == std::vector<Id>{4, 5, 1, 2, 6} && f.map.GetPlotCount() == 12 &&
          f.map.GetPlot(11)->location == PlotCoord{3, 2} && f.map.GetPlot(-1, 2)->index == 11 &&
          !f.map.GetPlot(12) && w.GetUnits().FindLayer(0)->GetWidth() == 4 && w.GetUnits().FindLayer(0)->GetHeight() == 3 &&
          f.build.tiles.size() == 12 && w.GetRegionBuilder().owners.size() == 12 &&
          f.cities.plots.size() == 12 && f.yields.plots.size() == 12 &&
          !f.sight.GetVisibility(7).IsRevealedToGroup(Visibility::own, 4), "new dimensions");
    f.sight.Destroy();
    f.sight.InitializePlayer(7);
    check(!f.sight.GetPlayerCount() && f.sight.GetVisibility(1000).GetPlayerID() == 1000,
          "destroy drops allocated players, cached all-visible instance remains");
    w.Reset({2, 6, 87, -88, false, true, 11});
    w.InitPlots();
    check(f.map.GetPlot(11)->location == PlotCoord{1, 5} && w.GetAreaBuilder().finder->GetHeight() == 6,
          "same area reshaped");
    w.Reset({7, 2, 85, -85, false, false, 12});
    check(f.map.GetPlotCount() == 14 && !f.map.GetPlot(0) && !w.EditFeaturePlots().m_bInitialized,
          "new geometry precedes allocation");
    w.InitPlots();
    check(f.map.GetPlot(13)->location == PlotCoord{6, 1}, "row-major coordinates");
    f.defs.resources.clear();
    f.harvest.resource_count = {3};
    w.Reset({2, 6, 87, -88, true, false, 11});
    check(f.harvest.resource_count == std::vector<Id>{3}, "zero definitions skip map vector edits");
    check(!f.gameplay.calls && !f.map_rng.calls, "no RNG");
}

void map_signal() {
    Fixture f;
    auto& signal = f.game.GetSignals().map_initialized;
    signal.Dispatch(nullptr);
    GameCore::Message::Handle empty;
    check(!signal.GetSubscriptionCount() && !signal.Unsubscribe(empty), "reject empty signal handle");
    std::vector<Id> log;
    GameCore::Message::Handle first, pending, appended;
    first = signal.Subscribe([&](GameCore::Map::Instance* world) {
        check(world == &f.world, "dispatch supplies the live map");
        log.push_back(1);
        check(first.Unsubscribe() && signal.Unsubscribe(pending) && !signal.Unsubscribe(pending),
              "release current and pending slots once");
        appended = signal.Subscribe([&](GameCore::Map::Instance*) { log.push_back(4); });
    });
    pending = signal.Subscribe([&](GameCore::Map::Instance*) { log.push_back(2); });
    auto third = signal.Subscribe([&](GameCore::Map::Instance*) { log.push_back(3); });
    auto null = signal.Subscribe({});
    check(signal.GetSubscriptionCount() == 4 && first.get() && first.get() != pending.get(),
          "distinct handles for every registration including an empty callback");
    signal.Dispatch(&f.world);
    check(log == std::vector<Id>{1, 3, 4} && signal.GetSubscriptionCount() == 3 && !first.get() && !pending.get(),
          "read next after invoking each callback");
    log.clear();
    f.world.Initialize();
    check(log == std::vector<Id>{3, 4} && signal.GetSubscriptionCount() == 3 &&
          !f.gameplay.calls && !f.map_rng.calls, "live map initialization dispatches surviving slots");
    check(signal.Unsubscribe(null) && third.Unsubscribe() && appended.Unsubscribe() && !signal.GetSubscriptionCount(),
          "release all callbacks");
}

void script_terrain() {
    Fixture f(5, 4, true);
    f.defs.terrains[2].hash = 0x891000;
    f.world.Initialize();
    init::ScriptMap script{f.world};
    const auto* p = f.map.GetPlot(6);
    check(script.GetGridSize() == std::array<Id, 2>{5, 4} && script.GetPlotCount() == 20 &&
          script.GetPlot(-4, 1) == p && !script.GetPlot(1, 4) &&
          script.GetPlotByIndex(6) == p && !script.GetPlotByIndex(20) &&
          script.GetAdjacentPlot(0, 1, 1) == p && !script.GetAdjacentPlot(1, 0, 3),
          "grid, wrapped and bounded script lookups");
    check(script.GetPlotXY({0, 2}) == f.map.GetPlot(1, 2) &&
          script.GetPlotXY({1, 1, 0, 1}) == f.map.GetPlot(2, 2) &&
          script.GetPlotXY({0, 1, 1}) == p && !script.GetPlotXY({0, 4}),
          "two-argument axial offset from origin and four-argument relative displacement");
    const auto* result = p;
    Id next = 0;
    check(!script.EditPlotInstance({9}, result, 1, 1, &next) && next == 1 && result == p &&
          !script.EditPlotInstance({9, 8, 7}, result, 1, 0, nullptr), "bad plot arity leaves output");
    check(script.EditPlotInstance({42, p, 4}, result, 2, 1, &next) && result == p && next == 3 &&
          script.EditPlotInstance({-4, 1}, result, 1, 0, &next) && result == p && next == 3 &&
          script.EditPlotInstance({6}, result, 1, 0, &next) && result == p && next == 2 &&
          script.EditPlotInstance({-1}, result, 1, 0, nullptr) && !result,
          "scoped plot, wrapped coordinates, index and recognized null plot");
    PlotCoord location{};
    check(script.GetPlotLocation({8, 6, 9}, location, 2, 1, &next) && next == 3 &&
          location == PlotCoord{1, 1} && script.GetPlotLocation({-4, 1}, location, 1, 0, &next) &&
          next == 3 && location == PlotCoord{-4, 1}, "locations use raw coordinate values");
    check(script.GetPlotLocation({p, 8, 9}, location, 1, 0, &next) && next == 2 &&
          location == p->location && script.GetPlotLocation({nullptr}, location, 1, 0, nullptr) &&
          location == PlotCoord{-1, -1} && !script.GetPlotLocation({1, 2, 3}, location, 1, 0, &next) &&
          next == 1 && location == PlotCoord{-1, -1} &&
          !script.GetPlotLocation({}, location, 1, 0, nullptr), "scoped location precedes arity test");

    script.SetTerrainType({6});
    script.SetTerrainType({6, 0, 0, 0});
    script.SetTerrainType({6, -9999, 0});
    script.SetTerrainType({-1, 0});
    bool failed = false;
    try { script.SetTerrainType({6, p}); }
    catch (const std::invalid_argument&) { failed = true; }
    check(failed && !f.world.GetLandPlotCount(), "bad terrain requests leave map unchanged");
    for (Id i = 0; i < 20; ++i) script.SetTerrainType({i, 0});
    script.SetTerrainType({-4, 1, 0x891000});
    check(f.yields.plots[6].terrain == 2 && f.cities.plots[6].terrain == 2 &&
          f.world.GetLandPlotCount() == 20, "terrain hash reaches live views");
    script.CalculateAreas();
    check(f.world.EditAreas().GetCount() == 1 && f.cities.plots[6].landmass == -1,
          "calculate builds only areas");
    script.SetTerrainType({p, 3});
    script.RecalculateAreas();
    check(f.world.EditAreas().GetCount() == 2 && f.cities.plots[6].landmass != -1 &&
          f.cities.plots[6].water && script.GetLandPlotCount() == 19 &&
          !f.gameplay.calls && !f.map_rng.calls, "recalculate replaces areas and landmasses");
}

void script_features() {
    using Table = init::ScriptMap::FeatureTable;
    Fixture f;
    f.terrain.features.resize(2);
    f.terrain.features[0].tiles = 2;
    for (auto& row : f.terrain.features) row.valid_terrains = {0};
    f.world.Initialize();
    init::ScriptMap script{f.world};
    for (Id i = 0; i < 20; ++i) script.SetTerrainType({i, 1});
    const auto* p = f.map.GetPlot(6);
    script.SetTerrainType({p, 0});
    Terrain::FeatureParam param(0, 4);
    Terrain::FeatureCheckOptions options;
    check(!script.GetFeatureParameters(false, param, options) && options.check_multi_tiled &&
          script.GetFeatureParameters(Table{true, true, true, 2, 1}, param, options) &&
          param.type == 1 && param.direction == 2 && options.ignore_existing &&
          !options.check_multi_tiled && script.GetFeatureParameters(Table{}, param, options) &&
          param.type == 1 && options.ignore_existing, "table field order and absent fields");
    check(script.CanHaveFeature(*p, 0) && script.CanHaveFeature(*p, 0, true) &&
          !script.CanHaveFeature(*p, 0, false) && !script.CanHaveFeature(*p, 0, Table{}) &&
          !script.CanHaveFeature(*p, 77), "default skips shape, empty table checks it");
    check(!script.GetFeaturePlacementPlotList(*p, 77) &&
          script.GetFeaturePlacementPlotList(*p, 0) == std::vector<Id>{6} &&
          !script.SetFeatureType(*p, 0) && !script.SetFeatureType(*p, 77) &&
          f.yields.plots[6].feature == -1, "failed shape preserves origin only in query");
    check(script.SetFeatureType(*p, 72) && f.cities.plots[6].feature == 1 &&
          !script.CanHaveFeature(*p, 1) && script.CanHaveFeature(*p, 1, Table{true}) &&
          script.SetFeatureType(*p, -1), "feature setter and ignore-existing check");
    script.SetTerrainType({7, 0});
    const auto pair = script.GetFeaturePlacementPlotList(*f.map.GetPlot(7), 1,
                                                        Table{false, true, false, 4, 0});
    check(pair == std::vector<Id>{7, 6} && !script.SetMultiPlotFeatureType(nullptr, 0) &&
          !script.SetMultiPlotFeatureType(&*pair, 99) && script.SetMultiPlotFeatureType(&*pair, 0) &&
          f.world.GetNaturalWonderCount() == 1 &&
          f.world.View(6).GetFeatureLayout() &&
          f.world.View(6).GetFeatureLayout()->GetPlots() == GameCore::Map::FeaturePlotArray{7, 6},
          "directed placement and explicit list preserve member order");
    check(script.GetFeatureCount(71) == 1 && !script.GetFeatureCount(77) &&
          script.GetAdjacentFeatureCount(p, 0) == 1 && !script.GetAdjacentFeatureCount(p, -1) &&
          !script.GetAdjacentFeatureCount(p, 71) && !script.GetAdjacentFeatureCount(nullptr, 0) &&
          !f.gameplay.calls && !f.map_rng.calls, "adjacent feature uses raw index and skips empty");
}

bool resource_allowed(const init::ScriptMap& script, const GameCore::Map::IInstance::Plot& plot, Hash key) {
    std::vector<bool> pushed;
    const auto results = script.CanHaveResource(plot, key, [&](bool allowed) { pushed.push_back(allowed); });
    check(results == 1 && pushed.size() == 1, "valid resource pushes a single boolean");
    return pushed.front();
}

void script_resources() {
    Fixture f;
    f.defs.resources[0].hash = 73;
    for (auto& row : f.defs.resources) row.valid_terrains = {0};
    f.world.Initialize();
    init::ScriptMap script{f.world};
    for (Id i = 0; i < 20; ++i) script.SetTerrainType({i, 0});
    script.RecalculateAreas();
    const auto& p = *f.map.GetPlot(6);
    const auto& tile = f.build.tiles.at(6);
    std::vector<std::variant<Id, bool>> stack{Id{99}, Id{71}};
    const auto results = script.CanHaveResource(p, 99, [&](bool allowed) { stack.emplace_back(allowed); });
    check(results == 1 && stack.size() == 2 && std::get<Id>(stack.back()) == 71,
          "missing resource returns one existing stack value without pushing");
    check(resource_allowed(script, p, 73) && resource_allowed(script, p, 0xabcd), "small hash and type hash");
    bool failed = false;
    try { script.SetResourceType(p, 1); }
    catch (const std::invalid_argument&) { failed = true; }
    check(failed && !f.world.GetResourceCount(1) && f.yields.plots[6].resource == -1,
          "missing quantity rejected before writing");
    script.SetResourceType(p, 0xabcd, -2);
    check(!resource_allowed(script, p, 0) && tile.resource_count == 65534 &&
          f.world.GetResourceCount(1) == 1 && f.world.EditAreas().Get(tile.area)->GetResourceCount(1) == 1,
          "type setter narrows negative count and publishes one deposit");
    script.SetResourceCount(p, -1);
    check(!tile.resource_count && f.yields.plots[6].resource == 1, "count setter clamps negative");
    script.ChangeResourceCount(p, -1);
    check(tile.resource_count == 65535, "count delta wraps");
    script.SetResourceCount(p, 3);
    script.SetResourceType(*f.map.GetPlot(7), 0, 4);
    const auto* center = f.map.GetAdjacentPlot(p.location, 0);
    check(script.GetAdjacentResourceCount({center}) == 7 &&
          script.GetAdjacentResourceCount({center->index}) == 7 &&
          script.GetAdjacentResourceCount({center->GetX(), center->GetY()}) == 7 &&
          script.GetAdjacentResourceCount({}) == 0 && f.world.GetLandResourceCount(1) == 1,
          "adjacency sums quantities of all resource types");
    script.SetTerrainType({1, 3});
    script.SetResourceType(*script.GetPlotByIndex(1), 1, 8);
    check(script.GetResourceCount(0xabcd) == 2 && script.GetLandResourceCount(1) == 1 &&
          !script.GetResourceCount(98) && !script.GetLandResourceCount(98),
          "resource counts distinguish water and land and reject unresolved rows");
    script.SetResourceType(*script.GetPlotByIndex(1), init::none);
    script.SetResourceType(p, 73, 12);
    script.SetResourceType(*f.map.GetPlot(7), init::none);
    script.ChangeResourceCount(p, 5);
    check(!f.world.GetResourceCount(1) && !f.world.GetResourceCount(0) && !tile.resource_count &&
          f.yields.plots[6].resource == -1 && !f.gameplay.calls && !f.map_rng.calls,
          "unresolved small key and explicit sentinel clear type and quantity");
}

struct GeneratedGame : Fixture {
    bool supply_both = true;
    std::optional<init::Error> error;
    GeneratedGame() {
        config.start_era = 0x10000;
        config.eras = {{0x10000, 0}};
        config.start_eras = {{0x10000, -4000}};
        config.sync_seed = 591941;
        config.EditMapConfiguration().SetSeedInput(917431);
        config.slots[0] = config.slots[2] = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, init::major};
        game.grants = &grants;
        grants.eras.resize(1);
        grants.eras[0].major_units = {{0}};
        grants.types = {{.hash = GameCore::Utilities::MakeHash("UNIT_SETTLER"), .formation_class = 1, .base_moves = 2}};
        defs.terrains[0].hash = 0x8100;
        defs.terrain_changes = {{0x8100, {py::food, 2}}};
        defs.feature_changes = {{72, {py::food, 1}}};
        defs.resources[1].changes = {py::Change{0, 3}};
        defs.resources[1].valid_terrains = {0};
        grants.plot = [&](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot& p) {
            const auto& tile = cities.plots.at(p.index);
            return init::PlacementPlot{build.tiles.at(p.index).area, tile.terrain, tile.owner,
                                       tile.impassable, false, tile.water};
        };
        terrain.features.resize(2);
    }
    void ReportError(init::Error kind, Hash) override { error = kind; }
    bool GenerateRandomMap() override {
        init::ScriptMap script{*game.EditMap()};
        check(game.GetAliveMajorIDs() == std::vector<Id>{0, 2} && map.GetPlotCount() == 18 &&
              script.GetPlayerInstance(2) == &game.players[2] && !script.GetPlayerInstance({}) &&
              !script.GetPlayerInstance(65) && !script.GetPlayerInstance(1) &&
              script.GetStartingPlot(0) == nullptr && !script.GetStartingPlot(1).has_value(),
              "generation observes roster and allocated empty starts");
        for (Id i = 0; i < 18; ++i) script.SetTerrainType({i, 0});
        script.RecalculateAreas();
        const auto& tile = *map.GetPlot(8);
        check(script.SetFeatureType(tile, 1), "feature before start assignment");
        script.SetResourceType(tile, 1, 2);
        script.SetStartingPlot(1, tile);
        check(game.starts.positions.empty(), "unknown slot cannot claim a start");
        check(resource_allowed(script, *map.GetPlot(6), 1), "available before setting start");
        script.SetStartingPlot(0, tile);
        script.SetStartingPlot(0, *map.GetPlot(6));
        if (supply_both) script.SetStartingPlot(2, *map.GetPlot(11));
        check(script.GetStartingPlot(0) == map.GetPlot(6) &&
              !game.starts.starting_plots.contains(8) && config.slots[0].position == PlotCoord{0, 1} &&
              !resource_allowed(script, *map.GetPlot(6), 1), "start relocation reaches configuration");
        return true;
    }
};

void script_starts() {
    GeneratedGame f;
    init::ScriptMap script{f.world};
    check(!script.GetPlayerInstance(0), "manager not initialized");
    check(f.game.InitializeNewGame() && !f.error && f.game.starts.starting_plots.contains(6) &&
          f.game.starts.starting_plots.contains(11) &&
          f.yields.GetPlotYield(*f.map.GetPlot(8), 0, -1, true) == 6,
          "live terrain, feature and resource yields after generation");
    check(f.world.EditTerritories().GetCount() == 1 && f.world.EditTerritories().GetAtPlot(8)->GetPlotCount() == 17,
          "generation completion fills live territories before player placement");
    for (Id id : {0, 2}) {
        const auto* plot = *script.GetStartingPlot(id);
        const auto& unit = f.grants.State(id).units.at(65536);
        check(plot && unit.operations.location == plot->location &&
              f.grants.occupants.GetUnits(plot->location).size() == 1,
              "assigned player receives first settler on live map");
    }
    check(!f.gameplay.calls && !f.map_rng.calls && f.map_rng.seed == f.config.GetMapConfiguration().GetRandomSeed() &&
          f.gameplay.seed == f.config.sync_seed,
          "explicit choices avoid draws");
    GeneratedGame rejected;
    rejected.supply_both = false;
    check(!rejected.game.InitializeNewGame() && rejected.error == init::Error::initialize_players &&
          rejected.grants.State(0).units.empty() && rejected.game.starts.starting_plots.contains(6) &&
          !rejected.gameplay.calls && !rejected.map_rng.calls &&
          rejected.gameplay.seed == rejected.config.sync_seed && rejected.map_rng.seed == rejected.config.GetMapConfiguration().GetRandomSeed(),
          "missing start keeps edits and prevents all starting grants");
}

void generation() {
    Fixture f;
    f.config.world_builder = true;
    f.config.EditMapConfiguration().SetSeedInput(113);
    std::vector<Id> shapes;
    f.world.initialized = [&](GameCore::Map::Instance& w) { shapes.push_back(w.grid.GetPlotCount()); };
    check(f.game.InitializeNewGame() && shapes == std::vector<Id>{20, 18} &&
          f.map.GetMapSize() == 97 && f.map_rng.seed == 113 && !f.map_rng.calls &&
          !f.gameplay.calls && f.grants.occupants.GetLayerCount() == 1, "live generation sequence");
}

void counts() {
    Fixture f;
    auto& w = f.world;
    w.Initialize();
    w.ChangeLandPlotCount(3);
    w.ChangeOwnedPlots(-2);
    w.ChangeNaturalWonderCount(5);
    w.ChangeResourceCount(1, 9);
    w.ChangeLandResourceCount(1, -1);
    check(w.GetOwnedPlotCount() == -2 && w.GetLandPlotCount() == 3 && w.GetNaturalWonderCount() == 5 &&
          w.GetResourceCount(0xabcd) == 9 && w.GetResourceCount(1) == 9 && !w.GetResourceCount(72) &&
          w.GetLandResourceCount(0xabcd) == -1 && !w.GetLandResourceCount(UINT32_MAX),
          "signed counts, hash and index resolution");
    f.terrain.ApplyTerrainType(f.map.GetPlot(0), 0);
    f.harvest.SetResourceType(*f.map.GetPlot(0), 1, 3);
    check(w.GetLandPlotCount() == 4 && w.GetResourceCount(1) == 10 &&
          w.GetLandResourceCount(1) == 0, "live terrain and harvest mutations");
    f.harvest.layouts[2].Add(13);
    f.harvest.layouts[2].Add(2);
    for (Id i : {2, 13, 17}) {
        f.yields.plots[i].feature = 0;
        if (i != 17) f.harvest.feature_plots[i].layout = 2;
    }
    check(f.harvest.layouts.at(2).GetLowestPlotIndex() == 2 && w.GetFeatureCount(71) == 2 &&
          w.GetFeatureCount(0) == 2 && w.GetFeatureCount(72) == 0 && !w.GetFeatureCount(73),
          "one count per layout and standalone feature");
    f.yields.plots[2].feature = -1;
    check(w.GetFeatureCount(71) == 1, "unmatched lowest member");
}

void area_copies() {
    GameCore::Map::Area::Instance empty;
    check(empty.boundaries == Boundaries{} && empty.player_yields.size() == 64 &&
          !empty.GetTotalImprovements() && !empty.GetTotalResources(), "empty area containers");
    for (const auto& row : empty.player_yields) check(row.empty(), "empty player yields");

    Fixture f;
    auto* source = f.world.EditAreas().Add();
    source->Initialize(source->id, true);
    source->ChangePlotCount(12);
    source->ChangeRiverEdgeCount(5);
    source->ChangeNaturalWonderCount(3);
    source->ChangeResourceCount(1, 11);
    f.build.areas.at(source->id).ChangeImprovementCount(2, 4);
    source->player_yields[63][1] = 37;
    source->player_units[0] = 17;
    source->boundaries.north = 2;
    source->SetMountains(true);
    GameCore::Map::Area::Instance copy(*source);
    copy.ChangeResourceCount(1, 6);
    copy.ChangeRiverEdgeCount(-2);
    copy.ChangeNaturalWonderCount(-1);
    copy.player_yields[63][1] = 18;
    check(source->GetResourceCount(1) == 11 && source->GetRiverEdgeCount() == 5 &&
          source->GetTotalNaturalWonders() == 3 && source->player_yields[63][1] == 37,
          "editing a copy leaves the live area intact");
    f.world.EditAreas().Remove(source->id);
    GameCore::Map::Area::Instance second(copy);
    copy.Reset();
    check(second.GetPlotCount() == 12 && second.GetResourceCount(1) == 17 &&
          second.GetImprovementCount(2) == 4 && second.GetRiverEdgeCount() == 3 &&
          second.GetTotalNaturalWonders() == 2 && second.player_yields[63][1] == 18 &&
          second.player_units[0] == 17 && second.boundaries.north == 2 &&
          second.IsWater() && second.IsMountains(), "copies survive pool removal and independent reset");
}

void records() {
    Fixture f;
    auto& w = f.world;
    w.Initialize();
    GameCore::Map::Area::Container empty(w);
    check(&empty.parent == &w && !empty.GetCount(), "area container constructor");
    auto& pool = w.EditAreas();
    const auto& read = w.GetAreas();
    pool.Initialize();
    check(!pool.GetCount() && !pool.Get(-1) && !read.FindBiggestArea(false), "empty area pool");
    auto* a = pool.Add();
    auto* b = pool.Add();
    auto* c = pool.Add();
    a->Initialize(a->GetID(), false);
    b->Initialize(b->GetID(), true);
    c->Initialize(c->GetID(), false);
    check(a->GetID() == 0x10000 && read.Get(0) == a && pool.Get(0x20001) == b &&
          c->GetID() == 0x30002 && read.GetAreas().entries.size() == 3 &&
          read.GetCount() == 3 && read.GetLandCount() == 2 && b->IsWater() &&
          !read.FindBiggestArea(true), "generation and empty areas");
    a->ChangePlotCount(3);
    b->ChangePlotCount(8);
    c->ChangePlotCount(3);
    check(read.FindBiggestArea(false) == a && read.FindBiggestArea(true) == b &&
          a->GetPlotCount() == 3, "first maximum");
    a->ChangeCoastalPlotCount(2);
    a->ChangeCoastalHillMountainCount(1);
    a->SetMountains(true);
    a->SetCanyons(true);
    a->ChangeRiverEdgeCount(7);
    a->ChangeNaturalWonderCount(-1);
    check(a->GetCoastalPlotCount() == 2 && a->GetCoastalHillMountainCount() == 1 &&
          !a->HasNoFlatCoast() && a->IsMountains() && a->IsCanyons() &&
          a->GetRiverEdgeCount() == 7 && a->GetTotalNaturalWonders() == -1, "area counts");
    a->ChangeCoastalHillMountainCount(1);
    a->ChangeResourceCount(0, -2);
    a->ChangeResourceCount(-1, 13);
    a->ChangeResourceCount(1, 9);
    f.build.areas.at(a->id).ChangeImprovementCount(1, 3);
    f.build.areas.at(b->id).ChangeImprovementCount(1, 4);
    check(a->HasNoFlatCoast() && a->GetResourceCount(1) == 9 && a->GetTotalResources() == 7 &&
          a->GetImprovementCount(1) == 3 && a->GetTotalImprovements() == 3 &&
          read.GetImprovementCount(1) == 7, "shared area vectors");
    Boundaries box;
    box.north = 3;
    box.south = 0;
    a->SetBoundaries(box);
    Id top = 0;
    a->GetTopAndBottomLatitudes(&top, nullptr);
    check(top == 45 && a->GetBoundaries() == box && a->GetAreaMaxLatitude() == 90 &&
          a->GetAreaMinLatitude() == 45, "absolute latitude and null output");
    a->revealed[15] = 9;
    a->player_yields.at(42).at(1) = 8;
    a->Reset();
    check(a->GetID() == 0x10000 && !a->plots && !a->mountains && !a->canyons &&
          !a->GetRiverEdgeCount() && !a->GetTotalResources() && !a->GetTotalNaturalWonders() &&
          !a->GetTotalImprovements() && !a->GetBoundaries().east && !a->revealed[15] &&
          !a->player_yields.at(42).at(1), "complete area reset preserves ID");
    b->Uninitialize();
    check(!b->plots && !b->water && b->GetID() == 0x20001, "uninitialize");
    pool.Remove(1);
    Id index = -1;
    check(read.First(index) == a && index == 1 && read.Next(index) == c && index == 3 &&
          !read.Next(index) && pool.First(index, true) == c && index == 1 &&
          pool.Next(index, true) == a && index == -1 && !pool.Next(index, true) &&
          read.First(index, true) == c && read.Next(index, true) == a && pool.First(index) == a &&
          pool.Next(index) == c, "forward and reverse iteration skip holes");
    check(pool.GetCount() == 2 && !pool.Get(1) && pool.Add()->GetID() == 0x40001 &&
          pool.Get(0x20001) == pool.Get(1), "recycle by low word");
    pool.Clear();
    check(!pool.GetCount() && f.build.areas.empty() && f.harvest.area_resources.empty() &&
          pool.Add()->GetID() == 0x10000, "clear restarts generation");
    w.Initialize({8, 4, 90, -90, false, true, 1});
    a = pool.Add();
    a->Initialize(a->GetID(), false);
    box.east = 7;
    box.west = 2;
    a->SetBoundaries(box);
    check(a->GetAreaMaxLatitude() == 225 && !a->GetAreaMinLatitude(), "vertical uses height");
}

void landmasses() {
    Fixture f;
    GameCore::Map::Landmass::Container empty(f.world);
    check(&empty.parent == &f.world && empty.slots.entries.capacity() >= 16,
          "landmass container constructor");
    auto& pool = f.world.EditLandmasses();
    const auto& read = f.world.GetLandmasses();
    check(read.GetLandmasses().entries.capacity() >= 16, "landmass reserve");
    GameCore::Map::Landmass::Instance value;
    check(value.GetID() == -1 && !value.GetPlotCount() && value.IsWater() &&
          value.GetCentroid() == PlotCoord{-1, -1}, "landmass constructor");
    value.SetID(42);
    check(value.GetID() == 42, "landmass ID");
    auto* land = pool.Add();
    check(pool.Get(0) == land && read.Get(0x10000) == land && land->GetID() == 0x10000,
          "landmass slots");
    land->Initialize(land->GetID(), false);
    land->ChangeCentroid({-5, 7});
    land->ChangePlotCount(2);
    check(!land->IsWater() && land->GetCentroid() == PlotCoord{-2, 3}, "signed centroid");
    land->ChangeCentroid({2, 3});
    land->ChangePlotCount(0);
    check(land->GetCentroid() == PlotCoord{-1, 5}, "centroid after movement");
    const GameCore::Map::Landmass::Instance copy(*land);
    land->ChangePlotCount(-3);
    check(copy.GetID() == 0x10000 && copy.GetPlotCount() == 2 && !copy.IsWater() &&
          copy.sum == PlotCoord{-3, 10} && copy.GetCentroid() == PlotCoord{-1, 5},
          "landmass copy owns both coordinates");
    check(land->GetPlotCount() == -1 && land->GetCentroid() == PlotCoord{-1, -1},
          "nonpositive size invalidates centroid");
    pool.Remove(0);
    check(!pool.Get(0) && pool.Add()->GetID() == 0x20000, "landmass removal");
    pool.Clear();
    check(!pool.Get(0) && pool.Add()->GetID() == 0x10000, "landmass clear");
}

void landmass_iteration() {
    Fixture f;
    auto& pool = f.world.EditLandmasses();
    const auto& read = f.world.GetLandmasses();
    int i = 77;
    check(!pool.First(&i, false) && i == 1 && !read.First(&i, true) && i == -1 &&
          !read.GetCountOfSize(0, false) && read.GetSizeNthSmallest(1, false) == -1,
          "empty landmass scan probes slot zero");
    for (int size : {1, 5, 2, 14, 5, 8, 6, 3, 9, 2}) {
        auto* mass = pool.Add();
        mass->Initialize(mass->GetID(), size == 14);
        mass->ChangePlotCount(size);
    }
    for (int slot : {0, 2, 5, 6, 7, 9}) pool.Remove(slot);
    const auto scan = [&](auto& masses) {
        check(masses.First(&i, false) == read.Get(1) && i == 2 &&
              masses.Next(&i, false) == read.Get(3) && i == 4 &&
              masses.Next(&i, false) == read.Get(4) && i == 5 &&
              masses.Next(&i, false) == read.Get(8) && i == 9 &&
              !masses.Next(&i, false) && i == 10 && !masses.Next(&i, false) && i == 10,
              "forward cursor scans holes through highest allocated slot");
        check(masses.First(&i, true) == read.Get(8) && i == 7 &&
              masses.Next(&i, true) == read.Get(4) && i == 3 &&
              masses.Next(&i, true) == read.Get(3) && i == 2 &&
              masses.Next(&i, true) == read.Get(1) && i == 0 &&
              !masses.Next(&i, true) && i == -1 && !masses.Next(&i, true) && i == -1,
              "reverse cursor scans holes across block boundary");
    };
    scan(pool);
    scan(read);
    check(read.GetCountOfSize(5, false) == 4 && read.GetCountOfSize(5, true) == 3 &&
          read.GetCountOfSize(6, true) == 1 && read.GetCountOfSize(15, false) == 0,
          "inclusive landmass threshold and water exclusion");
    check(read.GetSizeNthSmallest(1, false) == 14 && read.GetSizeNthSmallest(2, false) == 9 &&
          read.GetSizeNthSmallest(1, true) == 9 && read.GetSizeNthSmallest(2, true) == 5 &&
          read.GetSizeNthSmallest(3, true) == 5 && read.GetSizeNthSmallest(4, true) == -1 &&
          read.GetSizeNthSmallest(5, false) == -1 && read.GetSizeNthSmallest(0, false) == -1,
          "descending one-based ranks, duplicate sizes and both bounds");
    auto* reused = pool.Add();
    reused->ChangePlotCount(-3);
    check(read.First(&i, true) == reused && i == 8 && read.GetSizeNthSmallest(5, false) == -3,
          "recycled tail and signed size");
    pool.Clear();
    check(!read.First(&i, false) && i == 1 && !pool.First(&i, true) && i == -1,
          "clear resets both cursor bounds");
}

void landmass_cities() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    f.game.grants = &f.grants;
    auto& player = f.grants.State(0);
    GameCore::Player::Congress congress;
    auto stats = GameCore::Player::Stats::Construct(player, congress);
    check(!stats.GetNumCitiesOnLandmassOfSize(0, 10), "empty city roster");
    auto* first = f.world.EditLandmasses().Add();
    auto* second = f.world.EditLandmasses().Add();
    first->Initialize(first->GetID(), false);
    first->ChangePlotCount(5);
    second->ChangePlotCount(10);
    const auto add_city = [&](Id owner, Hash key, Id index, GameCore::Map::Landmass::Instance& mass) {
        auto& cities = f.cities.players[owner].cities;
        auto& city = cities.try_emplace(key, WorkerCityID{owner, key}, player.religion).first->second;
        city.identity.location = f.map.GetPlot(index)->location;
        f.cities.plots.at(index).landmass = mass.GetID();
    };
    add_city(0, 1, 2, *first);
    add_city(0, 4, 6, *first);
    add_city(0, 7, 9, *second);
    add_city(1, 2, 1, *first);
    check(stats.GetNumCitiesOnLandmassOfSize(5, 10) == 3 &&
          stats.GetNumCitiesOnLandmassOfSize(5, 5) == 2 &&
          stats.GetNumCitiesOnLandmassOfSize(6, 9) == 0 &&
          stats.GetNumCitiesOnLandmassOfSize(10, 5) == 0,
          "count owned cities independently, inclusive bounds and no water exclusion");
    first->ChangePlotCount(6);
    check(stats.GetNumCitiesOnLandmassOfSize(5, 10) == 1 && !f.gameplay.calls && !f.map_rng.calls,
          "live landmass mutation is visible without publication or RNG");
}

void fill() {
    Fixture f(6, 5);
    auto& w = f.world;
    w.Initialize();
    GameCore::Map::Area::Builder new_area(w);
    LandmassBuilder new_landmass(w);
    check(&new_area.parent == &w && !new_area.GetPathfinder() &&
          &new_landmass.parent == &w && !new_landmass.current, "fresh builders");
    auto& area = w.GetAreaBuilder();
    auto& land = w.GetLandmassBuilder();
    area.Initialize();
    land.Initialize();
    auto* finder = area.GetPathfinder();
    finder->path.destination = {-1, -1};
    check(finder && !finder->heuristic && finder->force_reset &&
          area.PathDest({-1, -1}) && !area.PathDest({1, -1}), "unreachable destination");
    for (Id i = 0; i < 30; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i < 12 ? 3 : 0);
    f.terrain.ApplyTerrainType(f.map.GetPlot(12), 1);
    f.yields.plots[19].terrain = 2;
    f.cities.plots[19].impassable = f.yields.plots[19].impassable = true;
    f.terrain.edges[12].rivers = 7;
    f.build.tiles[12].SetResourceCount(4);
    f.yields.plots[12].resource = 1;
    f.yields.plots[12].improvement = 1;
    f.harvest.layouts[1].Add(13);
    f.harvest.layouts[1].Add(12);
    for (Id i : {12, 13}) {
        f.harvest.feature_plots[i].layout = 1;
        f.yields.plots[i].feature = 0;
    }
    GameCore::Pathfinder::WorkingNode sea{0, 1}, coast{0, 2}, peak{1, 3}, plain{1, 2};
    check(area.AreaValid(nullptr, sea) && !area.AreaValid(&sea, coast) &&
          !area.AreaValid(&coast, peak) && area.AreaValid(&coast, plain) &&
          land.LandmassValid(nullptr, sea) && !land.LandmassValid(&sea, coast) &&
          land.LandmassValid(&coast, peak), "impassability only splits areas");
    area.current = w.EditAreas().Add();
    area.current->Initialize(area.current->id, false);
    check(area.JoinArea(coast, 2) && !area.current->plots && area.JoinArea(coast, 3) &&
          area.current->plots == 1 && area.current->GetResourceCount(1) == 8 &&
          !area.current->GetImprovementCount(1) && area.current->GetRiverEdgeCount() == 1 &&
          area.current->GetTotalNaturalWonders() == 1, "closed node resource and river quirks");
    land.current = w.EditLandmasses().Add();
    land.current->Initialize(land.current->id, false);
    check(land.JoinLandmass(coast, 1) && !land.current->plots && land.JoinLandmass(coast, 3) &&
          land.JoinLandmass(coast, 3) && land.current->plots == 1, "landmass avoids duplicate seed");
    land.Recalculate();
    land.Calculate();
    check(w.EditLandmasses().slots.entries.size() == 2 && w.EditLandmasses().Get(1)->plots == 18 &&
          w.EditLandmasses().Get(1)->centroid == PlotCoord{2, 3}, "one pass over assigned landmasses");
    area.Recalculate();
    area.Calculate();
    auto* middle = w.EditAreas().Get(1);
    check(w.EditAreas().GetCount() == 3 && w.EditAreas().Get(0)->water && w.EditAreas().Get(0)->plots == 12 &&
          middle->plots == 17 && middle->GetCoastalPlotCount() == 6 &&
          middle->GetCoastalHillMountainCount() == 1 && middle->GetTotalNaturalWonders() == 1 &&
          middle->GetRiverEdgeCount() == 1 && middle->GetResourceCount(1) == 8 &&
          w.EditAreas().Get(2)->IsMountains() && w.EditAreas().Get(2)->plots == 1, "area partition");
    check(w.View(12).GetAreaID() == middle->id && w.View(19).GetLandmass()->GetPlotCount() == 18 &&
          w.View(19).GetLandmass() == w.View(12).GetLandmass() &&
          w.GetStartPositioner().landmasses.size() == 2 && f.terrain.landmass_centroids.at(0x20001) == PlotCoord{2, 3} &&
          w.GetRegionBuilder().areas.size() == 3 && w.GetRegionBuilder().areas[2].mountains &&
          f.terrain.areas.GetCountOfSize(2, true) == 1, "plot, start and terrain bindings");
    w.GetRegionBuilder().analyze_whole_map = [](GameCore::Map::MapAnalysis&) {};
    f.terrain.AnalyzeChokepoints();
    check(w.View(12).GetRegion()->GetArea() == Hash(middle->id) && !w.View(19).GetRegion() &&
          !f.gameplay.calls && !f.map_rng.calls, "area into region pass without RNG");
}

void seam() {
    Fixture f(5, 3, true);
    auto& w = f.world;
    w.Initialize();
    for (Id i = 0; i < 15; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i % 5 == 2 ? 3 : 0);
    w.GetAreaBuilder().Recalculate();
    check(w.EditAreas().GetCount() == 2 && w.EditLandmasses().slots.entries.size() == 2 &&
          w.View(0).GetAreaID() == w.View(4).GetAreaID(), "horizontal seam");
    w.Initialize({5, 3, 90, -90, false, false, 1});
    for (Id i = 0; i < 15; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i % 5 == 2 ? 3 : 0);
    w.GetAreaBuilder().Recalculate();
    check(w.EditAreas().GetCount() == 3 && w.EditLandmasses().slots.entries.size() == 3 &&
          w.View(0).GetAreaID() != w.View(4).GetAreaID(), "reused finder changes wrap flags");
}

// Optional offline comparison. Inputs are final plot choices and selected
// definition fields. Header totals and impassability are comparison data.
void archive_choices() {
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    Fixture f(106, 66);
    init::ScriptMap script{f.world};
    Id size;
    std::cin >> size;
    f.defs.terrains.clear();
    f.defs.terrains.resize(size);
    for (Id i = 0; i < size; ++i) {
        auto& row = f.defs.terrains[i];
        bool blocked;
        std::cin >> row.hash >> row.water >> blocked;
        if (blocked) f.harvest.impassable_terrain.insert(i);
    }
    std::cin >> size;
    f.defs.features.clear();
    f.defs.features.resize(size);
    f.terrain.features.resize(size);
    for (Id i = 0; i < size; ++i) {
        auto& row = f.defs.features[i];
        bool blocked;
        std::cin >> row.hash >> row.natural_wonder >> blocked >> f.terrain.features[i].tiles;
        if (blocked) f.harvest.impassable_features.insert(i);
    }
    std::cin >> size;
    f.defs.resources.clear();
    f.defs.resources.resize(size);
    for (auto& row : f.defs.resources) std::cin >> row.hash;
    f.world.Initialize();
    f.game.DisableVisibilityUpdateMessages(true);

    struct Choice {
        Hash terrain, feature, layout, resource;
        Id quantity;
    };
    std::vector<Choice> plots(f.map.GetPlotCount());
    for (Id i = 0; i < std::ssize(plots); ++i) {
        auto& c = plots[i];
        std::cin >> c.terrain >> c.feature >> c.layout >> c.resource >> c.quantity;
        script.SetTerrainType({i, Id(c.terrain)});
    }
    for (Id i = 0; i < std::ssize(plots); ++i) {
        const auto& c = plots[i];
        if (!c.layout && c.feature != init::none)
            check(script.SetFeatureType(*f.map.GetPlot(i), Id(c.feature)), "saved single feature");
    }
    std::cin >> size;
    for (Id i = 0; i < size; ++i) {
        Id count;
        std::cin >> count;
        std::vector<Id> members(count);
        for (auto& plot : members) std::cin >> plot;
        check(script.SetMultiPlotFeatureType(&members, Id(plots.at(members.at(0)).feature)),
              "saved multi-plot feature");
    }
    for (Id i = 0; i < std::ssize(plots); ++i) {
        const auto& c = plots[i];
        if (c.resource != init::none)
            script.SetResourceType(*f.map.GetPlot(i), c.resource, c.quantity);
        bool blocked;
        std::cin >> blocked;
        const auto& live = f.yields.plots[i];
        const auto& city = f.cities.plots[i];
        const auto& tile = f.build.tiles[i];
        const auto* layout = f.world.View(i).GetFeatureLayout();
        check(f.defs.terrains.at(live.terrain).hash == c.terrain && live.terrain == city.terrain &&
              (live.feature == -1 ? init::none : f.defs.features.at(live.feature).hash) == c.feature &&
              live.feature == city.feature && (!c.layout ? !layout : layout == &f.harvest.layouts.at(c.layout)) &&
              (live.resource == -1 ? init::none : f.defs.resources.at(live.resource).hash) == c.resource &&
              tile.GetResourceCount() == c.quantity, "saved plot choices in live tables");
        check(live.impassable == blocked && city.impassable == blocked, "saved impassability");
    }
    Id land, wonders;
    std::cin >> land >> wonders;
    check(script.GetLandPlotCount() == land && f.world.GetNaturalWonderCount() == wonders,
          "archived land and wonder totals");
    Id deposits = 0, on_land = 0;
    for (const auto& row : f.defs.resources) {
        Id total, dry;
        std::cin >> total >> dry;
        check(script.GetResourceCount(row.hash) == total &&
              script.GetLandResourceCount(row.hash) == dry, "archived deposit totals");
        deposits += total;
        on_land += dry;
    }
    check(!f.gameplay.calls && !f.map_rng.calls, "supplied choices require no RNG");
    std::cout << "Supplied choices matched " << plots.size() << " plots, " << land << " land, "
              << wonders << " wonders and " << f.defs.resources.size() << " resource totals ("
              << deposits << " deposits, " << on_land << " on land).\n";
}

void archive(bool inferred) {
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    Fixture f(106, 66);
    auto& w = f.world;
    f.defs.terrains.clear();
    f.defs.terrains.resize(17);
    for (Id i = 1; i < 15; i += 3) f.defs.terrains[i].hills = true;
    f.defs.terrains[15].water = f.defs.terrains[16].water = true;
    w.Initialize();
    std::vector<Id> area(6996), land(6996);
    for (Id i = 0; i < 6996; ++i) {
        auto& plot = f.yields.plots[i];
        Id terrain;
        bool impassable;
        std::cin >> terrain >> impassable >> area[i] >> land[i];
        check(f.terrain.ApplyTerrainType(f.map.GetPlot(i), terrain), "archive terrain");
        // Restore the saved flag after the terrain setter resolves its own rules.
        f.cities.plots[i].impassable = plot.impassable = impassable;
    }
    w.GetAreaBuilder().Recalculate();
    Id areas = 0, lands = 0, bounds = 0, sums = 0;
    for (Id i = 0; i < 6996; ++i) {
        areas += area[i] == f.build.tiles[i].area;
        lands += land[i] == f.cities.plots[i].landmass;
    }
    for (Id i = 0; i < 126; ++i) {
        Id id, size;
        Boundaries b;
        bool water, mountain, canyon;
        std::cin >> id >> size >> b.east >> b.north >> b.south >> b.west >> water >> mountain >> canyon;
        auto* a = w.EditAreas().Get(id);
        bounds += a && a->id == id && a->plots == size && a->boundaries == b &&
                  a->water == water && a->mountains == mountain && a->canyons == canyon;
    }
    for (Id i = 0; i < 7; ++i) {
        Id id, size;
        bool water;
        PlotCoord sum;
        std::cin >> id >> size >> water >> sum.x >> sum.y;
        auto* a = w.EditLandmasses().Get(id);
        sums += a && a->id == id && a->plots == size && a->sum == sum && a->water == water;
    }
    if (inferred) {
        check(w.GetLandPlotCount() == 5750 && w.EditAreas().GetCount() == 126 &&
              w.EditLandmasses().slots.entries.size() == 7 && areas == 6996 && lands == 6996 &&
              bounds == 126 && sums == 7, "inferred geography differs from save");
    } else {
        check(w.GetLandPlotCount() == 5749 && w.EditAreas().GetCount() == 130 &&
              w.EditLandmasses().slots.entries.size() == 8 && areas == 5361 && lands == 6995 &&
              bounds == 17 && sums == 6, "saved-input diagnostic changed");
    }
    check(!f.gameplay.calls && !f.map_rng.calls, "archived inputs consume no RNG");
    std::cout << (inferred ? "Inferred input. " : "Saved input. ") << w.GetLandPlotCount()
              << " land plots, " << w.EditAreas().GetCount() << " areas and "
              << w.EditLandmasses().slots.entries.size() << " landmasses. Saved plot links matched "
              << areas << "/6996 areas and " << lands << "/6996 landmasses. Matching records "
              << bounds << "/126 areas and " << sums << "/7 landmasses.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2) {
        if (std::string_view(argv[1]) == "--choices") archive_choices();
        else archive(std::string_view(argv[1]) == "--inferred");
        return 0;
    }
    map_cache();
    map_children();
    access();
    restore_yields();
    value_lifetime();
    native_lifetime();
    core_access();
    teardown();
    city_manager();
    improvement_properties();
    map_queries();
    feature_layouts();
    storage();
    observer();
    propagation();
    route_component();
    initialization_order();
    map_signal();
    generation();
    script_terrain();
    script_features();
    script_resources();
    script_starts();
    counts();
    area_copies();
    records();
    landmasses();
    landmass_iteration();
    landmass_cities();
    fill();
    seam();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x286e4d0 CManager::GetTypeName
// XP2 test 0x286e520 CManager::GetTypeName
// XP2 test 0x286e550 CManager::GetOwnerName
// XP2 test 0x286e5d0 CManager::GetOwnerCivilizationAdjective
// XP2 test 0x286e650 CManager::GetName
// XP2 test 0x286e680 CManager::GetOwnerName
// XP2 test 0x286e6c0 CManager::GetOwnerName

// XP2 test 0x2a48490 Instance::RestoreVisualState
