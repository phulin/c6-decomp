#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <EASTL/vector.h>

#include <algorithm>
#include <bit>
#include <numeric>
#include <stdexcept>

// Linux XP2 RVA 0x2a416a0
GameCore::Player::ComponentID GameCore::Map::CityContainer::GetCity(const Simulation::PlotCoord& location) const {
    if (const auto* cache = dynamic_cast<const GameCore::Cache::Map::Instance*>(m_pkParent)) {
        const auto* plot = cache->GetPlot(location);
        if (!plot || !plot->GetCityAttributes().city) return GameCore::ObjectPairing::Manager::invalid;
        return cache->GetCityPlots().GetPurchasedByCityID(location);
    }
    const auto* live = dynamic_cast<const Simulation::Map::LiveCityMap*>(m_pkParent);
    if (!live) return GameCore::ObjectPairing::Manager::invalid;
    const auto& rules = live->yields;
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) return GameCore::ObjectPairing::Manager::invalid;
    const auto& tile = rules.plots.at(plot->index);
    return tile.IsCity(rules.defs) ? Simulation::TeleportOperations::GetOwningCity(tile)
                                   : GameCore::ObjectPairing::Manager::invalid;
}

namespace Simulation::Map {
namespace {

Id add(Id a, Id b) { return std::bit_cast<Id>(Hash(a) + Hash(b)); }

template<class Row>
Id find(const std::vector<Row>& rows, Hash key) {
    if (key < rows.size() || key == UINT32_MAX) return Id(key);
    const auto it = std::ranges::find(rows, key, &Row::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

bool first_plot(const PlotViews::Layout* layout, Id plot) {
    return !layout || GetLowestPlotIndex(*layout) == plot;
}

} // namespace

// Linux XP2 RVA 0x2a49520
Id GetLowestPlotIndex(const PlotViews::Layout& layout) {
    // FeatureLayout::Add (0x2a42840) maintains the minimum in a separate
    // uint16 field. The harvest table retains the ordered plot list.
    return layout.empty() ? -1 : *std::ranges::min_element(layout);
}

// Linux XP2 RVA 0x2a4f650
void InitializeUtilities(const GameCore::AI::ValueManager& defs, std::vector<Id>& classes) {
    classes.resize(defs.terrains.size());
    for (Hash i = 0; i < classes.size(); ++i) {
        const auto& refs = defs.terrains[i].classes;
        if (!refs.empty()) classes[i] = refs.front();
    }
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41830
CityPlots::CityPlots(GameCore::City::Placement& parent) : Simulation::Map::CityPlotView{parent} {
    // Slots are plot-backed. Reserve the allocator's recycled handles.
    world.free_attributes.reserve(256);
}

// Linux XP2 RVA 0x2a41870
CityPlots::~CityPlots() {
    std::vector<std::uint16_t>().swap(world.free_attributes);
    world.next_attribute = 1;
}

// Linux XP2 RVA 0x2a41ce0
void CityPlots::SetWorkingCity(Simulation::PlotCoord location, const Simulation::WorkerCityID& key) {
    if (const auto* plot = world.grants.game.map->GetPlot(location.x, location.y))
        world.EditCityAttributes(*plot).SetWorkingCity(key);
}

// Linux XP2 RVA 0x2a41e20
Simulation::WorkerCityID CityPlots::GetWorkingCityID(Simulation::PlotCoord location) const {
    const auto* plot = world.grants.game.map->GetPlot(location.x, location.y);
    return plot ? Simulation::GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot)) : empty;
}

} // namespace GameCore::Map

namespace Simulation::Map {

namespace {
GameCore::City::Instance* edit_plot_city(GameCore::City::Placement& world, WorkerCityID key) {
    const GameCore::Player::ComponentID city{static_cast<std::int16_t>(key.owner), 2, key.id};
    if (!city.IsValid()) return nullptr;
    const auto owner = world.players.find(city.GetOwner());
    if (owner == world.players.end()) return nullptr;
    return const_cast<GameCore::City::Instance*>(TeleportOperations::FindCity(owner->second, city.GetID()));
}
} // namespace

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41da0
GameCore::City::Instance* CityPlots::EditWorkingCity(Simulation::PlotCoord location) {
    return Simulation::Map::edit_plot_city(world, GetWorkingCityID(location));
}

// Linux XP2 RVA 0x2a41f70
void CityPlots::SetPurchasedByCity(Simulation::PlotCoord location, const Simulation::WorkerCityID& key) {
    world.SetPurchasedByCity(location, key.owner, key.id);
}

// Linux XP2 RVA 0x2a42040
GameCore::City::Instance* CityPlots::EditPurchasedByCity(Simulation::PlotCoord location) {
    return Simulation::Map::edit_plot_city(world, GetPurchasedByCityID(location));
}

// Linux XP2 RVA 0x2a42370
void CityPlots::Clear(int x, int) {
    // 0x2a42378 copies esi to edx before EditPlot, replacing y with x.
    if (const auto* plot = world.grants.game.map->GetPlot(x, x))
        world.SetOwner(*plot, -1, UINT32_MAX);
}

// Linux XP2 RVA 0x2a423a0
void CityPlots::Clear(const GameCore::Map::CityPlotArray& plots) {
    for (int index : plots)
        if (const auto* plot = world.grants.game.map->GetPlot(index))
            world.SetOwner(*plot, -1, UINT32_MAX);
}

// Linux XP2 RVA 0x2a41900
void CityPlots::RestorePlotYieldData() {
    const auto& grid = *world.grants.game.map;
    const auto count = grid.GetPlotCount();
    for (Simulation::Map::Hash i = 0; i < count; ++i) {
        const auto* plot = grid.GetPlot(i);
        if (!plot) continue;
        const auto key = Simulation::GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot));
        if (key.owner == -1 || key.id == UINT32_MAX) continue;
        const auto owner = world.players.find(key.owner);
        if (owner == world.players.end()) continue;
        const auto* city = Simulation::TeleportOperations::FindCity(owner->second, key.id);
        if (!city) continue;
        // Loaded IDs have no corresponding effect to remove in the new manager.
        const auto effect = world.AddPlotYields(*plot, *city, -1);
        world.EditCityAttributes(*plot).SetPlotYieldEffect(effect);
        if (world.yield_rules) world.yield_rules->plots.at(i).effects = world.GetPlotYields(effect);
    }
}

// Linux XP2 RVA 0x2a41bb0
bool CityPlots::Initialize() {
    if (!initialized) {
        world.free_attributes.clear();
        world.next_attribute = 1;
        for (auto& plot : world.plots) plot.InitializeCityAttributes();
        initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2a41c30
void CityPlots::Uninitialize() {
    if (!initialized) return;
    initialized = false;
    for (Simulation::Map::Hash i = 0; i < world.plots.size(); ++i)
        world.ClearCityAttributes(*world.grants.game.map->GetPlotUnchecked(i));
    world.free_attributes.clear();
    world.next_attribute = 1;
}

// Linux XP2 RVA 0x2a428f0
bool FeaturePlots::Initialize() {
    if (!initialized) {
        world.layouts.clear();
        recycled.clear();
        reserved.clear();
        initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2a42930
void FeaturePlots::Uninitialize() {
    if (!initialized) return;
    initialized = false;
    world.layouts.clear();
    recycled.clear();
    reserved.clear();
}

} // namespace GameCore::Map

namespace Simulation::Map {

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance& Get(const Initialization::Initializer& game) { return *game.GetMap(); }

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance& EditInstance(Initialization::Initializer& game) { return *game.EditMap(); }

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance& Edit(Initialization::Initializer& game) { return *game.EditMap(); }

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a48960
Simulation::Initialization::Initializer* Instance::GetGame() const { return &game; }

// Linux XP2 RVA 0x2a496f0
IInstance::Plot* Instance::EditPlot(Simulation::Map::Id index) {
    return Simulation::Map::Hash(index) < grid.plots_.size() ? &grid.plots_[index] : nullptr;
}

// Linux XP2 RVA 0x2a49760
IInstance::Plot* Instance::EditPlotUnchecked(Simulation::Map::Id index) {
    return &grid.plots_[index];
}

// Linux XP2 RVA 0x2a48980
IInstance::Plot* Instance::EditPlot(Simulation::Map::Id x, Simulation::Map::Id y) {
    if (x == Simulation::PlotCoord::Default().x || y == Simulation::PlotCoord::Default().y) return nullptr;
    x = IInstance::CoordRange(x, grid.GetGridWidth(), grid.IsWrapX());
    y = IInstance::CoordRange(y, grid.GetGridHeight(), grid.IsWrapY());
    return grid.IsPlot(x, y) ? EditPlotUnchecked(grid.GetPlotIndex(x, y)) : nullptr;
}

// Linux XP2 RVA 0x2a48950
Simulation::Initialization::Initializer& Instance::EditParent() { return game; }

// Linux XP2 RVA 0x2a48c50
IInstance::Plot* Instance::EditPlotCheckInvalid(Simulation::Map::Id x, Simulation::Map::Id y) {
    if (x == Simulation::PlotCoord::Default().x || y == Simulation::PlotCoord::Default().y) return nullptr;
    return &grid.plots_.at(grid.GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48cd0
IInstance::Plot* Instance::EditPlotCheckInvalid(Simulation::PlotCoord p) {
    if (p.x == Simulation::PlotCoord::Default().x || p.y == Simulation::PlotCoord::Default().y) return nullptr;
    return &grid.plots_.at(grid.GetPlotIndex(p.x, p.y));
}

// Linux XP2 RVA 0x2a48d60
IInstance::Plot* Instance::EditPlotUnchecked(Simulation::Map::Id x, Simulation::Map::Id y) {
    return &grid.plots_.at(grid.GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48dd0
IInstance::Plot* Instance::EditPlotUnchecked(Simulation::PlotCoord p) {
    return &grid.plots_.at(grid.GetPlotIndex(p.x, p.y));
}

// Linux XP2 RVA 0x2a47330
InstanceValues::InstanceValues(Instance& parent, IInstance& grid, GameCore::Map::Terrain::Builder& terrain)
    : grid(grid), terrain(terrain), resources(terrain.world), build(resources.build),
      game(build.game.grants.game), areas(parent), area_builder(parent),
      landmasses(parent), landmass_builder(parent), regions(terrain.land), starts(terrain),
      cities{build.game}, features{resources} {}

// Linux XP2 RVA 0x2a47590
Instance::Instance(IInstance& grid, GameCore::Map::Terrain::Builder& terrain)
    : InstanceValues(*this, grid, terrain) {
    if (game.map != &grid || &build.yields.map != &grid || &terrain.land.builder != &build)
        throw std::invalid_argument("map builders must share geometry and plot state");
    regions.Bind(terrain);
}

Instance::~Instance() {
    if (game.map_instance == this) game.map_instance = nullptr;
    terrain.recalculate_regions = {};
    terrain.build_continents = {};
}

const Plot::Instance* Instance::BorrowPlot(Simulation::Map::Id index) const {
    const auto* plot = grid.GetPlot(index);
    if (!plot) return nullptr;
    return &borrowedPlots.try_emplace(index, terrain, *plot, regions.owners).first->second;
}

GameCore::Map::Plot::Instance Instance::View(Simulation::Map::Id index) const {
    return {terrain, *grid.GetPlotUnchecked(index), regions.owners};
}

} // namespace GameCore::Map

namespace Simulation::Map {

namespace {
template<class Match>
bool search(const GameCore::Map::IInstance& grid, const GameCore::Map::IInstance::Plot* origin, Id range, Match match) {
    if (range < 0) return false;
    for (Id q = -range; q <= range; ++q) {
        for (Id r = -range; r <= range; ++r) {
            const auto* p = grid.GetPlotFromDeltaWithRangeCheck(origin->GetLocation(), q, r, range);
            if (p && match(p->index)) return true;
        }
    }
    return false;
}
} // namespace

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a45670
bool Instance::FindWater(const IInstance::Plot* origin, Simulation::Map::Id range, bool fresh) const {
    return Simulation::Map::search(grid, origin, range, [&](Simulation::Map::Id i) {
        const auto& plot = build.yields.plots.at(i);
        if (fresh) return View(i).IsFreshWater() && !plot.IsNaturalWonder(build.yields.defs);
        return plot.IsWater(build.yields.defs);
    });
}

// Linux XP2 RVA 0x2a457a0
bool Instance::FindSecondContinent(const IInstance::Plot* origin, Simulation::Map::Id range) const {
    const auto& center = build.yields.plots.at(origin->index);
    const Simulation::Map::Id continent = center.GetContinentType();
    if (center.IsWater(build.yields.defs) || continent == -1) return false;
    return Simulation::Map::search(grid, origin, range, [&](Simulation::Map::Id i) {
        const auto& plot = build.yields.plots.at(i);
        return !plot.IsWater(build.yields.defs) && plot.GetContinentType() != continent;
    });
}

// Linux XP2 RVA 0x2a45890
bool Instance::AreSameArea(Simulation::PlotCoord first, Simulation::PlotCoord second) const {
    const auto* a = grid.GetPlot(first);
    const auto* b = grid.GetPlot(second);
    if (!a || !b) throw std::invalid_argument("area comparison needs two plots");
    const auto area = View(a->index).GetAreaID();
    return area == View(b->index).GetAreaID();
}

// Linux XP2 RVA 0x2a458f0
bool Instance::IsNearContinent(const IInstance::Plot* origin, Simulation::Map::Id continent, Simulation::Map::Id range) const {
    return Simulation::Map::search(grid, origin, range, [&](Simulation::Map::Id i) {
        return build.yields.plots.at(i).GetContinentType() == continent;
    });
}

// Linux XP2 RVA 0x2a459a0
Simulation::VariantKeys& Instance::GetPropertyValueManager() const {
    return variants ? *variants : local_property_keys;
}

// Linux XP2 RVA 0x2a47a70
void Instance::Uninitialize() {
    UninitializeComponents();
    borrowedPlots.clear();
    if (!grid.plots_.empty()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    std::vector<IInstance::Plot>().swap(grid.plots_);
    GetRegionBuilder().Uninitialize();
    EditRegions().Uninitialize();
    GetStartPositioner().Uninitialize();
    EditPlayerVisibility().Destroy();
}

// Linux XP2 RVA 0x2a47b40
void Instance::Initialize() {
    GetPropertyValueManager().emplace_back(GameCore::Utilities::MakeHash("Feature"), std::nullopt);
    if (register_key) register_key("Feature");
    Initialize({grid.GetGridWidth(), grid.GetGridHeight(), grid.GetTopLatitude(),
                grid.GetBottomLatitude(), grid.IsWrapX(), grid.IsWrapY(), grid.GetMapSize()});
}

// Linux XP2 RVA 0x2a47c00
void Instance::Initialize(const Simulation::Initialization::MapParameters& params) {
    Simulation::Map::InitializeUtilities(build.yields.defs, terrain_classes);
    Reset(params);
    InitPlots();
    EditUnits().Initialize(grid.GetGridWidth(), grid.GetGridHeight());
    EditUnits().AddLayer(0, grid);
    InitializeComponents();
    if (GetGame()->signals) GetGame()->GetSignals().map_initialized.Dispatch(this);
    if (initialized) initialized(*this);
}

// Linux XP2 RVA 0x2a44590
void Instance::InitializeComponents() {
    EditTerritories().Initialize();
    territory_builder.Initialize(*this);
    auto* registry = game.components ? game.components->map.get() : nullptr;
    if (!registry) return;
    for (Simulation::Map::Hash i = 0; i < registry->entries.size(); ++i)
        registry->entries.at(i).instance->Initialize();
}

// Linux XP2 RVA 0x2a445e0
void Instance::UninitializeComponents() {
    auto* registry = game.components ? game.components->map.get() : nullptr;
    if (registry) {
        for (auto i = registry->entries.size(); i != 0; --i)
            registry->entries.at(i - 1).instance->Uninitialize();
    }
    territory_builder.Uninitialize();
    EditTerritories().Uninitialize();
}

// Linux XP2 RVA 0x2a47ca0
void Instance::Reset(const Simulation::Initialization::MapParameters& params) {
    if (params.width <= 0 || params.height <= 0 || params.width > 32768 || params.height > 32768)
        throw std::invalid_argument("map dimensions must fit pathfinder nodes");
    borrowedPlots.clear();
    if (!grid.plots_.empty()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    const auto previous = grid.GetPlotCount();
    grid.width_ = params.width;
    grid.height_ = params.height;
    if (previous != grid.GetPlotCount() || grid.plots_.empty()) {
        std::vector<IInstance::Plot>().swap(grid.plots_);
        EditPlayerVisibility().Destroy();
    }
    terrain.land_plots = owned_plots = resources.natural_wonders = 0;
    grid.top_latitude_ = std::clamp(params.top_latitude, -90, 90);
    grid.bottom_latitude_ = std::clamp(params.bottom_latitude, -90, 90);
    grid.map_size_ = params.size;
    grid.wrap_x_ = params.wrap_x;
    grid.wrap_y_ = params.wrap_y;
    const auto count = build.yields.defs.resources.size();
    if (count) {
        resources.resource_count.assign(count, 0);
        resources.land_resource_count.assign(count, 0);
    }
    EditAreas().Clear();
    EditLandmasses().Clear();
    regions.owners.clear();
    EditRegions().Clear();
    EditUnits().Clear();
    EditContinents().clear();
    GetAreaBuilder().Initialize();
    GetLandmassBuilder().Initialize();
    GetRegionBuilder().Uninitialize();
    GetRegionBuilder().Initialize();
    GetStartPositioner().Initialize();
    if (formation_movement) formation_movement(*this);
    if (trade_movement) trade_movement(*this);
}

// Linux XP2 RVA 0x2a47f40
void Instance::InitPlots() {
    borrowedPlots.clear();
    const auto count = grid.GetPlotCount();
    const bool allocate = grid.plots_.empty() && count;
    grid.plots_.resize(count);
    build.tiles.resize(count);
    build.yields.plots.resize(count);
    build.game.plots.resize(count);
    regions.owners.resize(count);
    if (resources.routes) resources.routes->map.routes.resize(count);
    if (allocate) {
        build.game.grants.layer_zero_counts.clear();
        game.starts.starting_plots.clear();
        terrain.edges.clear();
        resources.feature_plots.clear();
        if (resources.routes) resources.routes->route_era.clear();
        for (Simulation::Map::Hash i = 0; i < count; ++i)
            *EditPlotUnchecked(i) = GameCore::Map::Plot::Instance::Default(terrain, i, regions.owners);
    }
    EditPlayerVisibility().Initialize(grid.GetGridWidth(), grid.GetGridHeight(),
                                      grid.IsWrapX(), grid.IsWrapY());
    if (grid.plots_.empty()) return;
    for (Simulation::Map::Id y = 0; y < grid.GetGridHeight(); ++y) {
        for (Simulation::Map::Id x = 0; x < grid.GetGridWidth(); ++x) {
            const Simulation::Map::Id index = grid.GetPlotIndex(x, y);
            *EditPlotUnchecked(index) = GameCore::Map::Plot::Instance::Initialize(terrain, index, x, y, regions.owners);
        }
    }
    GetCityPlots().Initialize();
    EditFeaturePlots().Initialize();
}

// Linux XP2 RVA 0x2a48130
Simulation::Map::Id Instance::GetResourceCount(Simulation::Map::Hash key) const {
    const auto index = Simulation::Map::find(build.yields.defs.resources, key);
    return index == -1 ? 0 : resources.resource_count.at(index);
}

// Linux XP2 RVA 0x2a48180
void Instance::ChangeResourceCount(Simulation::Map::Id index, Simulation::Map::Id delta) {
    auto& value = resources.resource_count.at(index);
    value = Simulation::Map::add(value, delta);
}

// Linux XP2 RVA 0x2a481c0
Simulation::Map::Id Instance::GetLandResourceCount(Simulation::Map::Hash key) const {
    const auto index = Simulation::Map::find(build.yields.defs.resources, key);
    return index == -1 ? 0 : resources.land_resource_count.at(index);
}

// Linux XP2 RVA 0x2a48210
void Instance::ChangeLandResourceCount(Simulation::Map::Id index, Simulation::Map::Id delta) {
    auto& value = resources.land_resource_count.at(index);
    value = Simulation::Map::add(value, delta);
}

// Linux XP2 RVA 0x2a48250
void Instance::ChangeLandPlotCount(Simulation::Map::Id delta) { terrain.land_plots = Simulation::Map::add(terrain.land_plots, delta); }

// Linux XP2 RVA 0x2a48270
void Instance::ChangeOwnedPlots(Simulation::Map::Id delta) { owned_plots = Simulation::Map::add(owned_plots, delta); }

// Linux XP2 RVA 0x2a48290
void Instance::ChangeNaturalWonderCount(Simulation::Map::Id delta) {
    resources.natural_wonders = Simulation::Map::add(resources.natural_wonders, delta);
}

// Linux XP2 RVA 0x2a482b0
Simulation::Map::Id Instance::GetFeatureCount(Simulation::Map::Hash key) const {
    const auto type = Simulation::Map::find(build.yields.defs.features, key);
    if (type == -1) return 0;
    Simulation::Map::Id count = 0;
    for (Simulation::Map::Id i = 0; i < Simulation::Map::Id(grid.GetPlotCount()); ++i) {
        const auto feature = View(i).GetFeature();
        if (feature.GetType() == type && Simulation::Map::first_plot(feature.GetLayout(), i)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a49790
Simulation::Map::Id Instance::GetLandPlotCount() const { return terrain.land_plots; }

// Linux XP2 RVA 0x2a497a0
Simulation::Map::Id Instance::GetOwnedPlotCount() const { return owned_plots; }

// Linux XP2 RVA 0x2a497b0
Simulation::Map::Id Instance::GetNaturalWonderCount() const { return resources.natural_wonders; }

// Linux XP2 RVA 0x2a48070
CityPlots& Instance::GetCityPlots() { return cities; }

// Linux XP2 RVA 0x2a48080
FeaturePlots& Instance::EditFeaturePlots() { return features; }

// Linux XP2 RVA 0x2a48090
GameCore::Map::Player::Visibility::Manager& Instance::EditPlayerVisibility() { return resources.visibility; }

// Linux XP2 RVA 0x2a480a0
GameCore::Map::Area::Builder& Instance::GetAreaBuilder() { return area_builder; }

// Linux XP2 RVA 0x2a480b0
Simulation::Map::LandmassBuilder& Instance::GetLandmassBuilder() { return landmass_builder; }

// Linux XP2 RVA 0x2a480c0
GameCore::Map::Region::Builder& Instance::GetRegionBuilder() { return regions; }

// Linux XP2 RVA 0x2a480d0
StartPositioner& Instance::GetStartPositioner() { return starts; }

// Linux XP2 RVA 0x2a484f0
Simulation::Harvest::World& Instance::GetResourceBuilder() { return resources; }

// Linux XP2 RVA 0x2a48500
GameCore::Map::Improvement::Builder& Instance::GetImprovementBuilder() { return build; }

// Linux XP2 RVA 0x2a48510
GameCore::Map::Route::Builder* Instance::GetRouteBuilder() { return resources.routes; }

// Linux XP2 RVA 0x2a485f0
GameCore::Map::Player::Visibility::Manager& Instance::GetPlayerVisibility() { return resources.visibility; }

// Linux XP2 RVA 0x2a48730
const GameCore::Map::Player::Visibility::Manager& Instance::GetPlayerVisibility() const { return resources.visibility; }

// Linux XP2 RVA 0x2a48740
const GameCore::Map::Player::Visibility::Instance& Instance::GetPlayerVisibility(Simulation::Map::Id player) const {
    return resources.visibility.GetVisibility(player);
}

// Linux XP2 RVA 0x2a48750
const UnitContainer& Instance::GetUnits() const {
    return build.game.grants.occupants;
}

// Linux XP2 RVA 0x2a48760
const GameCore::City::Placement& Instance::GetCities() const { return build.game; }

// Linux XP2 RVA 0x2a48770
GameCore::City::Placement& Instance::EditCities() { return build.game; }

// Linux XP2 RVA 0x2a48780
const GameCore::Map::Area::Container& Instance::GetAreas() const { return areas; }

// Linux XP2 RVA 0x2a48790
GameCore::Map::Area::Container& Instance::EditAreas() { return areas; }

// Linux XP2 RVA 0x2a487a0
const std::vector<GameCore::Map::Continent::Instance>& Instance::GetContinents() const { return terrain.continents; }

// Linux XP2 RVA 0x2a487b0
std::vector<GameCore::Map::Continent::Instance>& Instance::EditContinents() { return terrain.continents; }

// Linux XP2 RVA 0x2a487c0
const GameCore::Map::Landmass::Container& Instance::GetLandmasses() const { return landmasses; }

// Linux XP2 RVA 0x2a487d0
GameCore::Map::Landmass::Container& Instance::EditLandmasses() { return landmasses; }

// Linux XP2 RVA 0x2a487e0
const GameCore::Map::Region::Container& Instance::GetRegions() const { return regions.container; }

// Linux XP2 RVA 0x2a487f0
GameCore::Map::Region::Container& Instance::EditRegions() { return regions.container; }

// Linux XP2 RVA 0x2a48800
GameCore::Map::Terrain::Builder& Instance::GetTerrainBuilder() { return terrain; }

// Linux XP2 RVA 0x2a48810
const GameCore::Map::Terrain::Builder& Instance::GetTerrainBuilder() const { return terrain; }

// Linux XP2 RVA 0x2a48820
const GameCore::Map::Improvement::Builder& Instance::GetImprovementBuilder() const { return build; }

// Linux XP2 RVA 0x2a48830
const Simulation::Harvest::World& Instance::GetResourceBuilder() const { return resources; }

// Linux XP2 RVA 0x2a48840
const GameCore::Map::Route::Builder* Instance::GetRouteBuilder() const { return resources.routes; }

// Linux XP2 RVA 0x2a48850
const GameCore::Map::Area::Builder& Instance::GetAreaBuilder() const { return area_builder; }

// Linux XP2 RVA 0x2a48860
const Simulation::Map::LandmassBuilder& Instance::GetLandmassBuilder() const { return landmass_builder; }

// Linux XP2 RVA 0x2a48870
const GameCore::Map::Region::Builder& Instance::GetRegionBuilder() const { return regions; }

// Linux XP2 RVA 0x2a48880
const StartPositioner& Instance::GetStartPositioner() const { return starts; }

// Linux XP2 RVA 0x2a48890
const CityPlots& Instance::GetCityPlots() const { return cities; }

// Linux XP2 RVA 0x2a488c0
const FeaturePlots& Instance::GetFeaturePlots() const { return features; }

// Linux XP2 RVA 0x2a488d0
UnitContainer& Instance::EditUnits() { return build.game.grants.occupants; }

} // namespace GameCore::Map

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01350
Instance::Instance() = default;

// Linux XP2 RVA 0x2ced6d0
Instance::Instance(const Instance& source) {
    *this = source;
    if (source.local) return;
    const auto& world = terrain->world;
    local = Counts{};
    if (auto it = terrain->area_river_edges.find(id); it != terrain->area_river_edges.end())
        local->edges = it->second;
    if (auto it = world.area_wonders.find(id); it != world.area_wonders.end())
        local->wonders = it->second;
    if (auto it = world.area_resources.find(id); it != world.area_resources.end())
        local->resources = it->second;
    if (auto it = world.build.areas.find(id); it != world.build.areas.end())
        local->improvements = it->second.counts;
}

Simulation::Map::Id& Instance::river_edges() { return local ? local->edges : terrain->area_river_edges[id]; }

Simulation::Map::Id& Instance::natural_wonders() { return local ? local->wonders : terrain->world.area_wonders[id]; }

std::vector<Simulation::Map::Id>& Instance::resources() {
    return local ? local->resources : terrain->world.area_resources[id];
}

std::vector<Simulation::Map::Id>& Instance::improvements() {
    return local ? local->improvements : terrain->world.build.areas[id].counts;
}

// Linux XP2 RVA 0x2003570
Simulation::Map::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2127c30
Simulation::Map::Id Instance::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2127c40
Simulation::Map::Id Instance::GetCoastalPlotCount() const { return coastal; }

// Linux XP2 RVA 0x2cc5520
Simulation::Map::Id Instance::GetCoastalHillMountainCount() const { return coastal_rough; }

// Linux XP2 RVA 0x2cc5460
Simulation::Map::Id Instance::GetRiverEdgeCount() const { return local ? local->edges : terrain->area_river_edges.at(id); }

// Linux XP2 RVA 0x2cc5470
bool Instance::IsWater() const { return water; }

// Linux XP2 RVA 0x2bd0eb0
bool Instance::IsMountains() const { return mountains; }

// Linux XP2 RVA 0x2cc5480
bool Instance::IsCanyons() const { return canyons; }

// Linux XP2 RVA 0x2cc5490
bool Instance::HasNoFlatCoast() const { return GetCoastalPlotCount() == GetCoastalHillMountainCount(); }

// Linux XP2 RVA 0x2cc54c0
Simulation::Map::Id Instance::GetResourceCount(Simulation::Map::Id type) const {
    return (local ? local->resources : terrain->world.area_resources.at(id)).at(type);
}

// Linux XP2 RVA 0x2cc54e0
Simulation::Map::Id Instance::GetImprovementCount(Simulation::Map::Id type) const {
    return (local ? local->improvements : terrain->world.build.areas.at(id).counts).at(type);
}

// Linux XP2 RVA 0x2cc5500
Simulation::Map::Id Instance::GetTotalNaturalWonders() const { return local ? local->wonders : terrain->world.area_wonders.at(id); }

// Linux XP2 RVA 0x2cc5510
const Simulation::Terrain::Boundaries& Instance::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d015f0
void Instance::SetBoundaries(const Simulation::Terrain::Boundaries& value) { boundaries = value; }

// Linux XP2 RVA 0x2d014f0
void Instance::ChangePlotCount(Simulation::Map::Id delta) { plots = Simulation::Map::add(plots, delta); }

// Linux XP2 RVA 0x2d01500
void Instance::ChangeCoastalPlotCount(Simulation::Map::Id delta) { coastal = Simulation::Map::add(coastal, delta); }

// Linux XP2 RVA 0x2d01510
void Instance::ChangeCoastalHillMountainCount(Simulation::Map::Id delta) { coastal_rough = Simulation::Map::add(coastal_rough, delta); }

// Linux XP2 RVA 0x2d01520
void Instance::ChangeRiverEdgeCount(Simulation::Map::Id delta) {
    river_edges() = Simulation::Map::add(GetRiverEdgeCount(), delta);
}

// Linux XP2 RVA 0x2d01530
void Instance::SetMountains(bool value) { mountains = value; }

// Linux XP2 RVA 0x2d01540
void Instance::SetCanyons(bool value) { canyons = value; }

// Linux XP2 RVA 0x2d01550
void Instance::ChangeResourceCount(Simulation::Map::Id type, Simulation::Map::Id delta) {
    if (type == -1) return;
    auto& count = resources().at(type);
    count = Simulation::Map::add(count, delta);
}

// Linux XP2 RVA 0x2d015e0
void Instance::ChangeNaturalWonderCount(Simulation::Map::Id delta) {
    natural_wonders() = Simulation::Map::add(GetTotalNaturalWonders(), delta);
}

// Linux XP2 RVA 0x2d014a0
Simulation::Map::Id Instance::GetTotalResources() const {
    const auto& counts = local ? local->resources : terrain->world.area_resources.at(id);
    return std::accumulate(counts.begin(), counts.end(), 0, Simulation::Map::add);
}

// Linux XP2 RVA 0x2d01590
Simulation::Map::Id Instance::GetTotalImprovements() const {
    const auto& counts = local ? local->improvements : terrain->world.build.areas.at(id).counts;
    return std::accumulate(counts.begin(), counts.end(), 0, Simulation::Map::add);
}

// Linux XP2 RVA 0x2d01730
void Instance::ResetPlayerYields(std::vector<Simulation::Map::Id>& values) const {
    values.assign(terrain->world.build.yields.defs.yields.size(), 0);
}

// Linux XP2 RVA 0x2d011d0
void Instance::Reset() {
    auto& world = terrain->world;
    const auto& defs = world.build.yields.defs;
    water = mountains = canyons = false;
    plots = coastal = coastal_rough = 0;
    owned = units = cities = population = starts = 0;
    river_edges() = natural_wonders() = 0;
    player_units.fill(0);
    player_cities.fill(0);
    player_population.fill(0);
    free_specialists.fill(0);
    for (auto& yields : player_yields) ResetPlayerYields(yields);
    revealed.fill(0);
    boundaries.north = boundaries.south = boundaries.east = boundaries.west = 0;
    resources().assign(defs.resources.size(), 0);
    improvements().assign(world.build.definitions.size(), 0);
}

// Linux XP2 RVA 0x2d01470
void Instance::Initialize(Simulation::Map::Id value, bool is_water) {
    // The pool assigns its key before calling Initialize. It also indexes the
    // side tables used by Reset.
    id = value;
    Reset();
    water = is_water;
}

// Linux XP2 RVA 0x2d01490
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d01600
void Instance::GetTopAndBottomLatitudes(Simulation::Map::Id* top, Simulation::Map::Id* bottom) const {
    const auto& grid = terrain->world.build.yields.map;
    const auto latitude = [&](Simulation::Map::Id v) {
        const auto percent = Simulation::Map::Id(Simulation::Map::Hash(v) * 100u) / grid.GetGridHeight();
        const auto span = grid.GetTopLatitude() - grid.GetBottomLatitude();
        Simulation::Map::Id value = Simulation::Map::add(grid.GetBottomLatitude(), Simulation::Map::Id(Simulation::Map::Hash(percent) * Simulation::Map::Hash(span)) / 100);
        return value < 0 ? Simulation::Map::Id(0u - Simulation::Map::Hash(value)) : value;
    };
    // The vertical cylinder uses east and west, still divided by height.
    const bool vertical = !grid.IsWrapX() && grid.IsWrapY();
    if (top) *top = latitude(vertical ? boundaries.east : boundaries.north);
    if (bottom) *bottom = latitude(vertical ? boundaries.west : boundaries.south);
}

// Linux XP2 RVA 0x2d016f0
Simulation::Map::Id Instance::GetAreaMaxLatitude() const {
    Simulation::Map::Id top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d01710
Simulation::Map::Id Instance::GetAreaMinLatitude() const {
    Simulation::Map::Id top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(top, bottom);
}

// Linux XP2 RVA 0x2cec590
Container::Container(GameCore::Map::Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cec5a0
void Container::Initialize() {}

// Linux XP2 RVA 0x2d064d0
const Simulation::Regions::Slots<Instance>& Container::GetAreas() const { return slots; }

// Linux XP2 RVA 0x2cc5b20
Simulation::Map::Hash Container::GetCount() const { return slots.entries.size() - slots.free.size(); }

// Linux XP2 RVA 0x2cec5c0
Simulation::Map::Id Container::GetLandCount() const {
    Simulation::Map::Id count = 0;
    for (const auto& a : slots.entries)
        if (a && !a->IsWater()) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec660
Simulation::Map::Id Container::GetImprovementCount(Simulation::Map::Id type) const {
    Simulation::Map::Id count = 0;
    for (const auto& a : slots.entries)
        if (a) count = Simulation::Map::add(count, a->GetImprovementCount(type));
    return count;
}

// Linux XP2 RVA 0x2cec7d0
const Instance* Container::Get(Simulation::Map::Id id) const { return slots.find(id); }

// Linux XP2 RVA 0x2cec7e0
Instance* Container::Get(Simulation::Map::Id id) { return slots.find(id); }

// Linux XP2 RVA 0x2cec7f0
Instance* Container::Add() {
    auto [area, id] = slots.add();
    area->local.reset();
    area->terrain = &parent.terrain;
    area->id = Simulation::Map::Id(id);
    return area;
}

// Linux XP2 RVA 0x2cec820
void Container::Remove(Simulation::Map::Id id) {
    auto* area = Get(id);
    if (!area) return;
    const auto key = area->GetID();
    if (parent.area_builder.current == area) parent.area_builder.current = nullptr;
    parent.terrain.area_river_edges.erase(key);
    parent.resources.area_resources.erase(key);
    parent.resources.area_wonders.erase(key);
    parent.build.areas.erase(key);
    slots.remove(id);
    Publish();
}

} // namespace GameCore::Map::Area

namespace Simulation::Map {

namespace {
template<class Pool>
auto next(Pool& slots, Id& cursor, bool reverse) {
    using Pointer = decltype(slots.find(0));
    while (Hash(cursor) < slots.entries.size()) {
        auto* value = slots.find(cursor);
        cursor += reverse ? -1 : 1;
        if (value) return value;
    }
    return Pointer{};
}
}

}

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec830
const Instance* Container::First(Simulation::Map::Id& cursor, bool reverse) const {
    cursor = reverse ? Simulation::Map::Id(slots.entries.size()) - 1 : 0;
    return Simulation::Map::next(slots, cursor, reverse);
}

// Linux XP2 RVA 0x2cec850
Instance* Container::First(Simulation::Map::Id& cursor, bool reverse) {
    cursor = reverse ? Simulation::Map::Id(slots.entries.size()) - 1 : 0;
    return Simulation::Map::next(slots, cursor, reverse);
}

// Linux XP2 RVA 0x2cec870
const Instance* Container::Next(Simulation::Map::Id& cursor, bool reverse) const { return Simulation::Map::next(slots, cursor, reverse); }

// Linux XP2 RVA 0x2cec890
Instance* Container::Next(Simulation::Map::Id& cursor, bool reverse) { return Simulation::Map::next(slots, cursor, reverse); }

// Linux XP2 RVA 0x2cec8b0
const Instance* Container::FindBiggestArea(bool water) const {
    const Instance* best = nullptr;
    Simulation::Map::Id size = 0;
    for (const auto& a : slots.entries) {
        if (a && a->IsWater() == water && a->GetPlotCount() > size) {
            best = a.get();
            size = a->GetPlotCount();
        }
    }
    return best;
}

// Linux XP2 RVA 0x2cecaf0
void Container::Clear() {
    slots.clear();
    parent.area_builder.current = nullptr;
    parent.terrain.area_river_edges.clear();
    parent.resources.area_resources.clear();
    parent.resources.area_wonders.clear();
    parent.build.areas.clear();
    Publish();
}

void Container::Publish() {
    auto& regions = parent.regions.areas;
    auto& summaries = parent.terrain.areas.entries;
    regions.clear();
    summaries.clear();
    for (const auto& a : slots.entries) {
        if (!a) continue;
        regions.push_back({Simulation::Map::Hash(a->id), a->plots, a->water, a->mountains, a->canyons});
        summaries.push_back({a->plots, a->water});
    }
}

} // namespace GameCore::Map::Area

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2d02680
Instance::Instance() : id(-1), plots(0), water(true), sum{0, 0}, centroid{-1, -1} {}

// Linux XP2 RVA 0x2cefaa0
Instance::Instance(const Instance&) = default;

// Linux XP2 RVA 0x2d026c0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2d026d0
void Instance::Initialize(Simulation::Map::Id value, bool is_water) {
    id = value;
    plots = 0;
    water = is_water;
    sum = {0, 0};
    centroid = {-1, -1};
}

// Linux XP2 RVA 0x2cefcd0
void Instance::SetID(Simulation::Map::Id value) { id = value; }

// Linux XP2 RVA 0x2907710
Simulation::Map::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2907700
Simulation::Map::Id Instance::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2d027a0
bool Instance::IsWater() const { return water; }

// Linux XP2 RVA 0x2d19d20
const Simulation::PlotCoord& Instance::GetCentroid() const { return centroid; }

// XP2 reads the previous IsLake value, then discards it.
// Linux XP2 RVA 0x2d026f0
void Instance::ChangePlotCount(Simulation::Map::Id delta) {
    if (!delta) return;
    plots = Simulation::Map::add(plots, delta);
    centroid = plots > 0 ? Simulation::PlotCoord{sum.x / plots, sum.y / plots} : Simulation::PlotCoord{-1, -1};
}

// Linux XP2 RVA 0x2d02770
void Instance::ChangeCentroid(Simulation::PlotCoord delta) {
    sum += delta;
    if (plots > 0) centroid = {sum.x / plots, sum.y / plots};
}

// Linux XP2 RVA 0x2ceeb90
Container::Container(GameCore::Map::Instance& instance) : parent(instance) { slots.entries.reserve(16); }

// Linux XP2 RVA 0x2a48f50
Container::~Container() = default;

// Linux XP2 RVA 0x2ceebd0
int Container::GetCountOfSize(int minimum, bool land_only) const {
    int count = 0;
    for (const auto& entry : slots.entries) {
        if (!entry) continue;
        const Instance mass = *entry;
        if (mass.GetPlotCount() >= minimum && (!land_only || !mass.IsWater())) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ceecb0
int Container::GetSizeNthSmallest(int rank, bool land_only) const {
    if (rank <= 0 || rank > std::ssize(slots.entries) - std::ssize(slots.free)) return -1;
    eastl::vector<int> sizes;
    for (const auto& entry : slots.entries)
        if (entry && (!land_only || !entry->IsWater())) sizes.push_back(entry->GetPlotCount());
    if (rank > int(sizes.size())) return -1;
    // XP2's predicate at 0x2cef3e0 uses signed greater-than.
    std::sort(sizes.begin(), sizes.end(), std::greater<int>{});
    return sizes[rank - 1];
}

// Linux XP2 RVA 0x2ceee10
const Instance* Container::Get(Simulation::Map::Id id) const { return slots.find(id); }

// Linux XP2 RVA 0x2ceee20
Instance* Container::Get(Simulation::Map::Id id) { return slots.find(id); }

// Linux XP2 RVA 0x2d13520
const Simulation::Regions::Slots<Instance>& Container::GetLandmasses() const { return slots; }

// Linux XP2 RVA 0x2ceee30
Instance* Container::Add() {
    auto [land, id] = slots.add();
    land->SetID(Simulation::Map::Id(id));
    return land;
}

// Linux XP2 RVA 0x2ceee60
void Container::Remove(Simulation::Map::Id id) {
    if (parent.landmass_builder.current == Get(id)) parent.landmass_builder.current = nullptr;
    slots.remove(id);
    Publish();
}

} // namespace GameCore::Map::Landmass

namespace Simulation::Map {

namespace {
// XP2 starts the high slot at zero and retains it across removals.
int last_landmass_index(const Regions::Slots<GameCore::Map::Landmass::Instance>& slots) {
    return slots.entries.empty() ? 0 : int(slots.entries.size()) - 1;
}

GameCore::Map::Landmass::Instance* step_landmass(const Regions::Slots<GameCore::Map::Landmass::Instance>& slots, int* index, bool reverse) {
    while (reverse ? *index >= 0 : *index <= last_landmass_index(slots)) {
        const auto slot = static_cast<std::size_t>(*index);
        *index += reverse ? -1 : 1;
        if (slot < slots.entries.size() && slots.entries[slot]) return slots.entries[slot].get();
    }
    return nullptr;
}
} // namespace

}

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2ceee70
const Instance* Container::First(int* index, bool reverse) const {
    *index = reverse ? Simulation::Map::last_landmass_index(slots) : 0;
    return Simulation::Map::step_landmass(slots, index, reverse);
}

// Linux XP2 RVA 0x2ceee90
Instance* Container::First(int* index, bool reverse) {
    *index = reverse ? Simulation::Map::last_landmass_index(slots) : 0;
    return Simulation::Map::step_landmass(slots, index, reverse);
}

// Linux XP2 RVA 0x2ceeeb0
const Instance* Container::Next(int* index, bool reverse) const {
    return Simulation::Map::step_landmass(slots, index, reverse);
}

// Linux XP2 RVA 0x2ceeed0
Instance* Container::Next(int* index, bool reverse) {
    return Simulation::Map::step_landmass(slots, index, reverse);
}

// Linux XP2 RVA 0x2ceeef0
void Container::Clear() {
    slots.clear();
    parent.landmass_builder.current = nullptr;
    Publish();
}

void Container::Publish() {
    auto& starts = parent.starts.landmasses;
    auto& sizes = parent.build.game.landmass_sizes;
    auto& centroids = parent.terrain.landmass_centroids;
    starts.clear();
    sizes.clear();
    centroids.clear();
    for (const auto& a : slots.entries) {
        if (!a) continue;
        starts.push_back({a->id, a->plots, a->water});
        sizes.emplace(a->id, a->plots);
        centroids.emplace(a->id, a->centroid);
    }
}

} // namespace GameCore::Map::Landmass

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cebd40
Builder::Builder(GameCore::Map::Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cebd60
void Builder::Initialize() {
    const auto& map = parent.grid;
    Simulation::Movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (finder && (finder->GetWidth() != grid.width || finder->GetHeight() != grid.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(grid.wrap_x, grid.wrap_y);
        finder->ForceReset();
    } else {
        landmass = nullptr;
        finder = std::make_unique<GameCore::Pathfinder::TwoLayer>(grid, GameCore::Pathfinder::TwoLayer::Execution{}, this);
    }
}

// Linux XP2 RVA 0x2ceea90
GameCore::Pathfinder::TwoLayer* Builder::GetPathfinder() { return finder.get(); }

// Linux XP2 RVA 0x2cebf00
bool Builder::PathDest(Simulation::PlotCoord p) const { return p == finder->path.destination; }

bool Builder::PathValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) {
    return landmass ? landmass->LandmassValid(from, to) : AreaValid(from, to);
}

bool Builder::PathNodeAdd(GameCore::Pathfinder::WorkingNode& node, Simulation::Map::Id event) {
    return landmass ? landmass->JoinLandmass(node, event) : JoinArea(node, event);
}

// Linux XP2 RVA 0x2cebf40
bool Builder::AreaValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) {
    if (!from) return true;
    const auto& rules = parent.build.yields;
    const auto& a = rules.plots.at(parent.grid.GetPlotIndex(from->location()));
    const auto& b = rules.plots.at(parent.grid.GetPlotIndex(to.location()));
    return a.impassable == b.impassable && a.IsWater(rules.defs) == b.IsWater(rules.defs);
}

// Linux XP2 RVA 0x2cec000
bool Builder::JoinArea(GameCore::Pathfinder::WorkingNode& node, Simulation::Map::Id event) {
    if (event != 3) return true;
    const Simulation::Map::Id i = parent.grid.GetPlotIndex(node.location());
    const auto view = parent.View(i);
    auto& tile = parent.build.tiles.at(i);
    const auto& rules = parent.build.yields;
    const auto& plot = rules.plots.at(i);
    tile.area = current->GetID();
    current->ChangePlotCount(1);
    if (parent.build.game.IsCoastalLand(view.plot, -1)) {
        current->ChangeCoastalPlotCount(1);
        if (plot.IsHills(rules.defs) || Simulation::Stats::IsMountain(plot))
            current->ChangeCoastalHillMountainCount(1);
    }
    if (view.IsNEOfRiver() || view.IsWOfRiver() || view.IsNWOfRiver())
        current->ChangeRiverEdgeCount(1);
    if (plot.resource != -1)
        current->ChangeResourceCount(plot.resource, tile.GetResourceCount());
    // XP2 passes the resource again, even for the improvement branch.
    if (plot.GetImprovementType() != -1)
        current->ChangeResourceCount(plot.resource, tile.GetResourceCount());
    if (plot.IsNaturalWonder(rules.defs) && Simulation::Map::first_plot(view.GetFeatureLayout(), i))
        current->ChangeNaturalWonderCount(1);
    return true;
}

// Linux XP2 RVA 0x2cec150
void Builder::Recalculate() {
    for (auto& tile : parent.build.tiles) tile.area = -1;
    parent.EditAreas().Clear();
    Calculate();
    parent.GetLandmassBuilder().Recalculate();
}

// Linux XP2 RVA 0x2cec1c0
void Builder::Calculate() {
    landmass = nullptr;
    const auto& map = parent.grid;
    const auto& rules = parent.build.yields;
    for (Simulation::Map::Id i = 0; i < Simulation::Map::Id(map.GetPlotCount()); ++i) {
        const auto* p = map.GetPlot(i);
        if (!p) continue;
        auto& tile = parent.build.tiles.at(i);
        auto* area = parent.EditAreas().Get(tile.area);
        if (!area) {
            const auto& plot = rules.plots.at(i);
            area = parent.EditAreas().Add();
            area->Initialize(area->GetID(), plot.IsWater(rules.defs));
            area->SetMountains(Simulation::Stats::IsMountain(plot));
            area->SetCanyons(plot.IsCanyon());
            tile.area = area->GetID();
            current = area;
            finder->GenerateInstancePath(nullptr, p->location, {-1, -1}, 0, false);
            Simulation::Terrain::Boundaries bounds;
            bounds.east = bounds.west = p->GetX();
            bounds.north = bounds.south = p->GetY();
            area->SetBoundaries(bounds);
        } else {
            // Only one edge changes on a visit, even at a new corner.
            auto bounds = area->GetBoundaries();
            if (p->GetX() < bounds.west) bounds.west = p->GetX();
            else if (p->GetX() > bounds.east) bounds.east = p->GetX();
            else if (p->GetY() < bounds.south) bounds.south = p->GetY();
            else if (p->GetY() > bounds.north) bounds.north = p->GetY();
            area->SetBoundaries(bounds);
        }
    }
    parent.areas.Publish();
}

} // namespace GameCore::Map::Area

namespace Simulation::Map {

// Linux XP2 RVA 0x2cee7a0
LandmassBuilder::LandmassBuilder(GameCore::Map::Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cee7b0
void LandmassBuilder::Initialize() {}

// Linux XP2 RVA 0x2cee9b0
bool LandmassBuilder::LandmassValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) {
    if (!from) return true;
    const auto& rules = parent.build.yields;
    const auto& a = rules.plots.at(parent.grid.GetPlotIndex(from->location()));
    const auto& b = rules.plots.at(parent.grid.GetPlotIndex(to.location()));
    return a.IsWater(rules.defs) == b.IsWater(rules.defs);
}

// Linux XP2 RVA 0x2ceea20
bool LandmassBuilder::JoinLandmass(GameCore::Pathfinder::WorkingNode& node, Id event) {
    if (event != 3) return true;
    auto& id = parent.build.game.plots.at(parent.grid.GetPlotIndex(node.location())).landmass;
    if (id != current->GetID()) {
        id = current->GetID();
        current->ChangePlotCount(1);
        current->ChangeCentroid(node.location());
    }
    return true;
}

// Linux XP2 RVA 0x2cee7c0
void LandmassBuilder::Recalculate() {
    for (auto& tile : parent.build.game.plots) tile.landmass = -1;
    parent.EditLandmasses().Clear();
    Calculate();
}

// Linux XP2 RVA 0x2cee820
void LandmassBuilder::Calculate() {
    auto& area = parent.GetAreaBuilder();
    auto* finder = area.GetPathfinder();
    area.landmass = this;
    const auto& rules = parent.build.yields;
    for (Id i = 0; i < Id(parent.grid.GetPlotCount()); ++i) {
        auto& plot = parent.build.game.plots.at(i);
        if (parent.landmasses.Get(plot.landmass)) continue;
        auto* land = parent.EditLandmasses().Add();
        land->Initialize(land->GetID(), rules.plots.at(i).IsWater(rules.defs));
        plot.landmass = land->GetID();
        land->ChangePlotCount(1);
        const auto* seed = parent.grid.GetPlotUnchecked(i);
        land->ChangeCentroid(seed->GetLocation());
        current = land;
        finder->GenerateInstancePath(nullptr, seed->location, {-1, -1}, 0, false);
    }
    parent.landmasses.Publish();
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a48520
bool Instance::RestoreVisibility(Simulation::Map::Hash mask) {
    auto& manager = GetPlayerVisibility();
    const Simulation::Map::Id observer = game.local_observer;
    const auto& current = manager.GetVisibility(observer);
    const Simulation::Map::Hash count = grid.GetPlotCount();
    for (Simulation::Map::Hash i = 0; i < count; ++i) {
        const auto state = current.GetRevealedState(i);
        if (state != Simulation::Visibility::State::unknown)
            manager.RefreshVisibility(observer, i, state, mask & ~4u);
    }
    bool result = GetResourceBuilder().reveal.RestoreVisibility();
    result &= GetImprovementBuilder().RestoreVisibility();
    if (auto* routes = GetRouteBuilder()) result &= routes->RestoreVisibility();
    return result;
}

// Linux XP2 RVA 0x2a48600
bool Instance::SwapVisibility(Simulation::Map::Id previous) {
    if (previous == -1) return RestoreVisibility(0xff);
    auto& manager = GetPlayerVisibility();
    const Simulation::Map::Id observer = game.local_observer;
    if (observer == previous) return true;
    const auto& current = manager.GetVisibility(observer);
    const auto& old = manager.GetVisibility(previous);
    const Simulation::Map::Hash count = grid.GetPlotCount();
    for (Simulation::Map::Hash i = 0; i < count; ++i) {
        const auto state = current.GetRevealedState(i);
        if (state != old.GetRevealedState(i))
            manager.RefreshVisibility(observer, i, state, 0xff);
    }
    bool result = GetResourceBuilder().reveal.SwapVisibility(previous);
    result &= GetImprovementBuilder().SwapVisibility(previous);
    if (auto* routes = GetRouteBuilder()) result &= routes->SwapVisibility(previous);
    return result;
}

// Linux XP2 RVA 0x26618f0
bool Instance::GameRestoreVisibility() {
    return RestoreVisibility(0xff);
}

// Linux XP2 RVA 0x2661910
bool Instance::GameSwapVisibility(Simulation::Map::Id previous) {
    return previous == -1 ? GameRestoreVisibility() : SwapVisibility(previous);
}

void Instance::BindVisibility(Simulation::AutoplayEffects& hooks) {
    hooks.restore_visibility = [this] { GameRestoreVisibility(); };
    hooks.swap_visibility = [this](Simulation::Map::Id previous) { GameSwapVisibility(previous); };
}

} // namespace GameCore::Map

namespace Simulation::Map {

namespace {
const GameCore::City::Instance* city_slot(const GameCore::Map::Instance& source, GameCore::Player::ComponentID key) {
    if (!source.build.yields.players.GetValidPlayer(key.GetOwner())) return nullptr;
    const auto& players = source.build.game.players;
    const auto it = players.find(key.GetOwner());
    return it == players.end() ? nullptr : TeleportOperations::FindCity(it->second, key.GetID());
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x286dd00
const Instance* CManager::GetCityAt(Simulation::Map::Hash index) const {
    const auto key = live.GetCity(index);
    return key.IsValid() ? Simulation::Map::city_slot(live, key) : nullptr;
}

// Linux XP2 RVA 0x286dc00
const Instance* CManager::GetCity(const Player::ComponentID& id, const Map::Improvement::Builder& builder) {
    return id.IsValid() ? GetCity(PlayerTypes(id.GetOwner()), id.GetID(), builder) : nullptr;
}

// Linux XP2 RVA 0x286dc40
const Instance* CManager::GetCity(PlayerTypes owner, unsigned id, const Map::Improvement::Builder& builder) {
    if (!builder.yields.players.GetValidPlayer(int(owner))) return nullptr;
    const auto& players = builder.game.players;
    const auto player = players.find(int(owner));
    return player == players.end() ? nullptr : Simulation::TeleportOperations::FindCity(player->second, id);
}

// Both the live and reflected containers index the low sixteen bits.
// Return the borrowed city behind the native interface wrapper.
// Linux XP2 RVA 0x286dd70
const Instance* CManager::GetCity(Core core, GameCore::Player::ComponentID key) const {
    if (!key.IsValid()) return nullptr;
    if (core == Core::live) return Simulation::Map::city_slot(live, key);
    return cache ? Simulation::Map::city_slot(*cache, key) : nullptr;
}

// Linux XP2 RVA 0x286de80
const Instance* CManager::GetCityAt(Core core, Simulation::PlotCoord location) const {
    const auto* source = core == Core::live ? &live : cache;
    if (!source) return nullptr;
    Simulation::Map::LiveCityMap parent(source->build.yields);
    const GameCore::Map::CityContainer cities(&parent);
    return GetCity(core, cities.GetCity(location));
}

// Linux XP2 RVA 0x286dee0
const Instance* CManager::GetCityAt(Core core, Simulation::Map::Hash index) const {
    const auto* source = core == Core::live ? &live : cache;
    return GetCity(core, source ? source->GetCity(index) : GameCore::Player::ComponentID{});
}

// Linux XP2 RVA 0x286dfc0
Instance* CManager::EditCityAt(Simulation::PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto* plot = live.grid.GetPlot(location);
    if (!plot) return nullptr;
    const auto key = live.GetCity(plot->index);
    return key.IsValid() ? Simulation::GrowthEffects::EditCity(live.build, key.GetOwner(), key.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e040
Instance* CManager::EditCityAt(Simulation::Map::Hash index) const {
    const auto key = live.GetCity(index);
    return key.IsValid() ? Simulation::GrowthEffects::EditCity(live.build, key.GetOwner(), key.GetID()) : nullptr;
}

} // namespace GameCore::City

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41630
GameCore::Player::ComponentID Instance::GetCity(Simulation::Map::Hash index) const {
    const auto* plot = grid.GetPlot(Simulation::Map::Id(index));
    if (plot) {
        const auto& tile = build.yields.plots.at(plot->index);
        if (tile.IsCity(build.yields.defs)) return Simulation::TeleportOperations::GetOwningCity(tile);
    }
    return {-1, 0, UINT32_MAX};
}

// Linux XP2 RVA 0x2a417d0
const GameCore::Map::Plot::CityAttributes& Instance::GetCityAttributes(Simulation::PlotCoord location) const {
    static const GameCore::Map::Plot::CityAttributes empty;
    const auto* plot = grid.GetPlot(location);
    return plot ? build.game.GetCityAttributes(*plot) : empty;
}

// Linux XP2 RVA 0x2a41890
const GameEffects::PlotYieldData* CityPlots::GetPlotYieldData(Simulation::Map::Id index) const {
    const auto* plot = world.grants.game.map->GetPlot(index);
    if (!plot || !world.yield_rules) return nullptr;
    const Simulation::Map::Hash effect = world.GetCityAttributes(*plot).GetPlotYieldEffect();
    return effect ? world.GetPlotYields(effect) : nullptr;
}

} // namespace GameCore::Map

namespace Simulation::Map {

// Linux XP2 RVA 0x2a420c0
WorkerCityID CityPlotView::GetPurchasedByCityID(PlotCoord location) const {
    const auto* plot = world.grants.game.map->GetPlot(location.x, location.y);
    if (!plot) return {-1, UINT32_MAX};
    const auto& tile = world.GetCityAttributes(*plot);
    return {tile.GetPlayer(), tile.purchased ? tile.purchased->id : UINT32_MAX};
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a42540
GameCore::Map::Plot::CityAttributes& CityPlots::EditAttributes(GameCore::Map::Plot::CityAttributes& tile) {
    if (&Simulation::PlotViews::GetAttributes(world, tile) != &tile)
        tile.attributes = Simulation::PlotViews::AllocateAttributes(world);
    return tile;
}

// Linux XP2 RVA 0x2a42840
void FeatureLayout::Add(Simulation::Map::Hash index) {
    lowest = static_cast<std::uint16_t>(index);
    for (auto prior : plots) lowest = std::min(lowest, prior);
    plots.push_back(static_cast<std::uint16_t>(index));
}

// Linux XP2 RVA 0x2a428b0
void FeatureLayout::Clear() { plots.clear(); }

// Linux XP2 RVA 0x2a43040
const Simulation::PlotViews::Layout& FeatureLayout::GetPlots() const { return plots; }

// Linux XP2 RVA 0x2a42ab0
Simulation::PlotViews::Layout* FeaturePlots::EditLayout(Simulation::Map::Hash slot) {
    if (!slot && initialized) return &reserved;
    if (slot > UINT16_MAX) return nullptr;
    const auto it = world.layouts.find(static_cast<std::uint16_t>(slot));
    return it == world.layouts.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a42a60
void FeaturePlots::DeallocateLayout(Simulation::Map::Hash slot) {
    if (!slot) return;
    if (auto* entry = EditLayout(slot)) {
        FeatureLayout{*entry}.Clear();
        world.layouts.erase(slot);
        recycled.push_back(static_cast<std::uint16_t>(slot));
    }
}

// Linux XP2 RVA 0x2a42ac0
std::uint16_t FeaturePlots::AllocateLayout() {
    while (!recycled.empty()) {
        const auto slot = recycled.back();
        recycled.pop_back();
        if (world.layouts.try_emplace(slot).second) return slot;
    }
    Simulation::Map::Hash slot = 1;
    while (slot <= UINT16_MAX && world.layouts.contains(slot)) ++slot;
    if (slot > UINT16_MAX) throw std::length_error("feature layout slots exhausted");
    world.layouts.try_emplace(slot);
    return static_cast<std::uint16_t>(slot);
}

// Linux XP2 RVA 0x2a488a0
GameCore::Map::Improvement::Yields& Instance::GetImprovementYields() { return build.yields; }

// Linux XP2 RVA 0x2a488b0
const GameCore::Map::Improvement::Yields& Instance::GetImprovementYields() const { return build.yields; }

// Linux XP2 RVA 0x2d1e230
GameCore::Map::Territory::Container& Instance::EditTerritories() { return territories; }

// Linux XP2 RVA 0x2bcc170
bool Instance::CanAccessResourceForProjectProduction(const GameCore::City::Instance& city, Simulation::Map::Id type) const {
    const auto* resources = build.players.at(city.GetOwner()).stock;
    if (!resources) throw std::logic_error("project production requires the owner's resources");
    return resources->HasResource(type, Simulation::ResourceOwnership::Owned) ||
           resources->HasResource(type, Simulation::ResourceOwnership::Imported);
}

} // namespace GameCore::Map

namespace GameCore::City {

// XP2 pending 0x286e4d0
const char * CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x286e4d0: push   r14
    0x286e4d2: push   rbx
    0x286e4d3: push   rax
    0x286e4d4: mov    rbx,rdi
    0x286e4d7: test   rbx,rbx
    0x286e4da: je     286e50a
    0x286e4dc: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x286e4e1: mov    r14,rax
    0x286e4e4: mov    rdi,rbx
    0x286e4e7: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x286e4ec: mov    rdi,r14
    0x286e4ef: mov    esi,eax
    0x286e4f1: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x286e4f6: test   rax,rax
    0x286e4f9: je     286e50a
    0x286e4fb: mov    rdi,rax
    0x286e4fe: add    rsp,0x8
    0x286e502: pop    rbx
    0x286e503: pop    r14
    0x286e505: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x286e50a: lea    rax,[rip+0x6b2e9c]        # 2f213ad <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x2d>
    0x286e511: add    rsp,0x8
    0x286e515: pop    rbx
    0x286e516: pop    r14
    0x286e518: ret
    */
    ::xp2::unimplemented(0x286e4d0);
}

// XP2 pending 0x286e520
const char * CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e520: push   rbx
    0x286e521: mov    rbx,rdi
    0x286e524: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e529: cmp    eax,0x3
    0x286e52c: jne    286e53f
    0x286e52e: mov    rdi,rbx
    0x286e531: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x286e536: mov    rdi,rax
    0x286e539: pop    rbx
    0x286e53a: jmp    1e0f9d0 <GameCore::City::CManager::GetTypeName(GameCore::District::Instance const*)@plt>
    0x286e53f: lea    rax,[rip+0x6b2e67]        # 2f213ad <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x2d>
    0x286e546: pop    rbx
    0x286e547: ret
    */
    ::xp2::unimplemented(0x286e520);
}

// XP2 pending 0x286e550
const char * CManager::GetOwnerName(const GameCore::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x286e550: push   rbx
    0x286e551: test   rdi,rdi
    0x286e554: je     286e57f
    0x286e556: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x286e55b: mov    ebx,eax
    0x286e55d: cmp    ebx,0xffffffff
    0x286e560: je     286e57f
    0x286e562: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e567: mov    rdi,rax
    0x286e56a: mov    esi,ebx
    0x286e56c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e571: test   rax,rax
    0x286e574: je     286e57f
    0x286e576: mov    rdi,rax
    0x286e579: pop    rbx
    0x286e57a: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e57f: lea    rax,[rip+0x6b2e3d]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e586: pop    rbx
    0x286e587: ret
    */
    ::xp2::unimplemented(0x286e550);
}

// XP2 pending 0x286e5d0
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e5d0: push   rbx
    0x286e5d1: mov    rbx,rdi
    0x286e5d4: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e5d9: cmp    eax,0x3
    0x286e5dc: jne    286e617
    0x286e5de: mov    rdi,rbx
    0x286e5e1: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x286e5e6: test   rax,rax
    0x286e5e9: je     286e617
    0x286e5eb: mov    rdi,rax
    0x286e5ee: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x286e5f3: mov    ebx,eax
    0x286e5f5: cmp    ebx,0xffffffff
    0x286e5f8: je     286e617
    0x286e5fa: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e5ff: mov    rdi,rax
    0x286e602: mov    esi,ebx
    0x286e604: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e609: test   rax,rax
    0x286e60c: je     286e617
    0x286e60e: mov    rdi,rax
    0x286e611: pop    rbx
    0x286e612: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x286e617: lea    rax,[rip+0x6b2da5]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e61e: pop    rbx
    0x286e61f: ret
    */
    ::xp2::unimplemented(0x286e5d0);
}

// XP2 pending 0x286e650
const char * CManager::GetName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e650: push   rbx
    0x286e651: mov    rbx,rdi
    0x286e654: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x286e659: cmp    eax,0x2
    0x286e65c: jne    286e66f
    0x286e65e: mov    rdi,rbx
    0x286e661: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x286e666: mov    rdi,rax
    0x286e669: pop    rbx
    0x286e66a: jmp    1e776a0 <GameCore::City::CManager::GetName(GameCore::City::Instance const*)@plt>
    0x286e66f: lea    rax,[rip+0x63698d]        # 2ea5003 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8d3>
    0x286e676: pop    rbx
    0x286e677: ret
    */
    ::xp2::unimplemented(0x286e650);
}

// XP2 pending 0x286e680
const char * CManager::GetOwnerName(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x286e680: push   rbx
    0x286e681: test   rdi,rdi
    0x286e684: je     286e6af
    0x286e686: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x286e68b: mov    ebx,eax
    0x286e68d: cmp    ebx,0xffffffff
    0x286e690: je     286e6af
    0x286e692: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e697: mov    rdi,rax
    0x286e69a: mov    esi,ebx
    0x286e69c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e6a1: test   rax,rax
    0x286e6a4: je     286e6af
    0x286e6a6: mov    rdi,rax
    0x286e6a9: pop    rbx
    0x286e6aa: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e6af: lea    rax,[rip+0x6b2d0d]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e6b6: pop    rbx
    0x286e6b7: ret
    */
    ::xp2::unimplemented(0x286e680);
}

// XP2 pending 0x286e6c0
const char * CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x286e6c0: push   r14
    0x286e6c2: push   rbx
    0x286e6c3: push   rax
    0x286e6c4: mov    rbx,rdi
    0x286e6c7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x286e6cc: test   al,al
    0x286e6ce: je     286e6fe
    0x286e6d0: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x286e6d5: mov    r14,rax
    0x286e6d8: mov    rdi,rbx
    0x286e6db: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x286e6e0: mov    rdi,r14
    0x286e6e3: mov    esi,eax
    0x286e6e5: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x286e6ea: test   rax,rax
    0x286e6ed: je     286e6fe
    0x286e6ef: mov    rdi,rax
    0x286e6f2: add    rsp,0x8
    0x286e6f6: pop    rbx
    0x286e6f7: pop    r14
    0x286e6f9: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x286e6fe: lea    rax,[rip+0x6b2cbe]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x286e705: add    rsp,0x8
    0x286e709: pop    rbx
    0x286e70a: pop    r14
    0x286e70c: ret
    */
    ::xp2::unimplemented(0x286e6c0);
}

} // namespace GameCore::City

namespace GameCore::Map::Area {

// XP2 pending 0x2cebd50
void Builder::Destruct() {
    /* XP2 assembly
    0x2cebd50: mov    rdi,QWORD PTR [rdi+0x10]
    0x2cebd54: test   rdi,rdi
    0x2cebd57: je     2cebd5f
    0x2cebd59: mov    rax,QWORD PTR [rdi]
    0x2cebd5c: jmp    QWORD PTR [rax+0x8]
    0x2cebd5f: ret
    */
    ::xp2::unimplemented(0x2cebd50);
}

// XP2 pending 0x2cec5b0
void Container::Destruct() {
    /* XP2 assembly
    0x2cec5b0: add    rdi,0x8
    0x2cec5b4: jmp    1eac380 <RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    ::xp2::unimplemented(0x2cec5b0);
}

// XP2 pending 0x2d01420
void Instance::Destruct() {
    /* XP2 assembly
    0x2d01420: push   r14
    0x2d01422: push   rbx
    0x2d01423: push   rax
    0x2d01424: mov    r14,rdi
    0x2d01427: lea    rdi,[r14+0xd50]
    0x2d0142e: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d01433: lea    rdi,[r14+0xd30]
    0x2d0143a: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d0143f: add    r14,0xd10
    0x2d01446: mov    rbx,0xfffffffffffff800
    0x2d0144d: nop    DWORD PTR [rax]
    0x2d01450: mov    rdi,r14
    0x2d01453: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2d01458: add    r14,0xffffffffffffffe0
    0x2d0145c: add    rbx,0x20
    0x2d01460: jne    2d01450
    0x2d01462: add    rsp,0x8
    0x2d01466: pop    rbx
    0x2d01467: pop    r14
    0x2d01469: ret
    */
    ::xp2::unimplemented(0x2d01420);
}

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// XP2 pending 0x2a44120
void FeatureLayout::Destruct() {
    /* XP2 assembly
    0x2a44120: add    rdi,0x8
    0x2a44124: jmp    1e00dc0 <eastl::vector<unsigned short, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2a44120);
}

// XP2 pending 0x2a44220
void FeatureLayout::Construct() {
    /* XP2 assembly
    0x2a44220: add    rdi,0x8
    0x2a44224: jmp    1e5b880 <eastl::vector<unsigned short, eastl::allocator>::vector()@plt>
    */
    ::xp2::unimplemented(0x2a44220);
}

// XP2 pending 0x2a427c0
void FeaturePlots::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a427c0: push   rbx
    0x2a427c1: mov    rbx,rsi
    0x2a427c4: lea    rsi,[rip+0x513841]        # 2f5600c <GameCore::Map::CurrentVersion>
    0x2a427cb: mov    rdi,rbx
    0x2a427ce: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2a427d3: lea    rsi,[rip+0x11c3696]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a427da: mov    rdi,rbx
    0x2a427dd: pop    rbx
    0x2a427de: jmp    1f9dce0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u> const&)@plt>
    */
    ::xp2::unimplemented(0x2a427c0);
}

// XP2 pending 0x2a42810
void FeaturePlots::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2a42810: push   rbx
    0x2a42811: sub    rsp,0x10
    0x2a42815: mov    rbx,rsi
    0x2a42818: lea    rsi,[rsp+0xc]
    0x2a4281d: mov    rdi,rbx
    0x2a42820: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2a42825: lea    rsi,[rip+0x11c3644]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a4282c: mov    rdi,rbx
    0x2a4282f: call   1f9d710 <Serialization::IStream& Serialization::operator>><GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>&)@plt>
    0x2a42834: add    rsp,0x10
    0x2a42838: pop    rbx
    0x2a42839: ret
    */
    ::xp2::unimplemented(0x2a42810);
}

// XP2 pending 0x2a428c0
void FeaturePlots::Construct(GameCore::Map::Instance * pkParent) {
    /* XP2 assembly
    0x2a428c0: mov    BYTE PTR [rdi],0x0
    0x2a428c3: mov    QWORD PTR [rdi+0x8],rsi
    0x2a428c7: lea    rdi,[rip+0x11c35a2]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a428ce: mov    esi,0x10
    0x2a428d3: jmp    1f86400 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::Reserve(unsigned int)@plt>
    */
    ::xp2::unimplemented(0x2a428c0);
}

// XP2 pending 0x2a428e0
void FeaturePlots::Destruct() {
    /* XP2 assembly
    0x2a428e0: ret
    */
    ::xp2::unimplemented(0x2a428e0);
}

// XP2 pending 0x2a429b0
void FeaturePlots::Clear(int iX, int iY) {
    /* XP2 assembly
    0x2a429b0: push   rbp
    0x2a429b1: push   r15
    0x2a429b3: push   r14
    0x2a429b5: push   rbx
    0x2a429b6: push   rax
    0x2a429b7: mov    rdi,QWORD PTR [rdi+0x8]
    0x2a429bb: mov    rax,QWORD PTR [rdi]
    0x2a429be: call   QWORD PTR [rax+0x68]
    0x2a429c1: test   rax,rax
    0x2a429c4: je     2a42a3f
    0x2a429c6: mov    rdi,rax
    0x2a429c9: call   1ee8d10 <GameCore::Map::Plot::Instance::GetFeatureLayoutIndex() const@plt>
    0x2a429ce: test   ax,ax
    0x2a429d1: je     2a42a3f
    0x2a429d3: movzx  r14d,ax
    0x2a429d7: lea    rdi,[rip+0x11c3492]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a429de: mov    esi,r14d
    0x2a429e1: call   1fa9e50 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::GetAtIndex(int) const@plt>
    0x2a429e6: mov    rdi,rax
    0x2a429e9: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2a429ee: mov    r15,rax
    0x2a429f1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2a429f6: mov    rbp,rax
    0x2a429f9: mov    rdi,r15
    0x2a429fc: call   1e92cb0 <eastl::vector<unsigned short, eastl::allocator>::begin() const@plt>
    0x2a42a01: mov    rbx,rax
    0x2a42a04: jmp    2a42a14
    0x2a42a06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2a42a10: add    rbx,0x2
    0x2a42a14: mov    rdi,r15
    0x2a42a17: call   1ef1630 <eastl::vector<unsigned short, eastl::allocator>::end() const@plt>
    0x2a42a1c: cmp    rbx,rax
    0x2a42a1f: je     2a42a4a
    0x2a42a21: mov    rax,QWORD PTR [rbp+0x0]
    0x2a42a25: movzx  esi,WORD PTR [rbx]
    0x2a42a28: mov    rdi,rbp
    0x2a42a2b: call   QWORD PTR [rax+0x40]
    0x2a42a2e: test   rax,rax
    0x2a42a31: je     2a42a10
    0x2a42a33: xor    esi,esi
    0x2a42a35: mov    rdi,rax
    0x2a42a38: call   1fb74e0 <GameCore::Map::Plot::Instance::SetFeatureLayoutIndex(int)@plt>
    0x2a42a3d: jmp    2a42a10
    0x2a42a3f: add    rsp,0x8
    0x2a42a43: pop    rbx
    0x2a42a44: pop    r14
    0x2a42a46: pop    r15
    0x2a42a48: pop    rbp
    0x2a42a49: ret
    0x2a42a4a: mov    edi,r14d
    0x2a42a4d: add    rsp,0x8
    0x2a42a51: pop    rbx
    0x2a42a52: pop    r14
    0x2a42a54: pop    r15
    0x2a42a56: pop    rbp
    0x2a42a57: jmp    1ef8010 <GameCore::Map::FeaturePlots::DeallocateLayout(unsigned int)@plt>
    */
    ::xp2::unimplemented(0x2a429b0);
}

// XP2 pending 0x2a42aa0
const GameCore::Map::FeatureLayout * FeaturePlots::GetLayout(unsigned int uiIndex) {
    /* XP2 assembly
    0x2a42aa0: mov    eax,edi
    0x2a42aa2: lea    rdi,[rip+0x11c33c7]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a42aa9: mov    esi,eax
    0x2a42aab: jmp    1fa9e50 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::GetAtIndex(int) const@plt>
    */
    ::xp2::unimplemented(0x2a42aa0);
}

// XP2 pending 0x2a47950
// XP2 pending 0x2a47b20
void Instance::Destruct() {
    /* XP2 assembly
    0x2a47950: push   r14
    0x2a47952: push   rbx
    0x2a47953: push   rax
    0x2a47954: mov    rbx,rdi
    0x2a47957: mov    rax,QWORD PTR [rip+0x10bfcba]        # 3b07618 <vtable for GameCore::Map::Instance+0x322c8>
    0x2a4795e: add    rax,0x10
    0x2a47962: mov    QWORD PTR [rbx],rax
    0x2a47965: call   1f09a40 <GameCore::Map::Instance::Uninitialize()@plt>
    0x2a4796a: mov    r14,QWORD PTR [rbx+0x288]
    0x2a47971: test   r14,r14
    0x2a47974: je     2a47986
    0x2a47976: mov    rdi,r14
    0x2a47979: call   1f5e860 <GameCore::Map::InstanceValues::~InstanceValues()@plt>
    0x2a4797e: mov    rdi,r14
    0x2a47981: call   1e79f60 <operator delete(void*)@plt>
    0x2a47986: lea    rdi,[rbx+0x1d0]
    0x2a4798d: call   1e12990 <FAutoVariable<GameCore::Map::UnitContainer, void>::~FAutoVariable()@plt>
    0x2a47992: lea    rdi,[rbx+0x1a0]
    0x2a47999: call   1ec3260 <FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a4799e: lea    rdi,[rbx+0x170]
    0x2a479a5: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a479aa: lea    rdi,[rbx+0x140]
    0x2a479b1: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a479b6: lea    rdi,[rbx+0x128]
    0x2a479bd: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479c2: lea    rdi,[rbx+0x110]
    0x2a479c9: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479ce: lea    rdi,[rbx+0xf8]
    0x2a479d5: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a479da: lea    rdi,[rbx+0x60]
    0x2a479de: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a479e3: mov    rdi,rbx
    0x2a479e6: add    rsp,0x8
    0x2a479ea: pop    rbx
    0x2a479eb: pop    r14
    0x2a479ed: jmp    1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    0x2a479f2: mov    r14,rax
    0x2a479f5: lea    rdi,[rbx+0x1d0]
    0x2a479fc: call   1e12990 <FAutoVariable<GameCore::Map::UnitContainer, void>::~FAutoVariable()@plt>
    0x2a47a01: lea    rdi,[rbx+0x1a0]
    0x2a47a08: call   1ec3260 <FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a0d: lea    rdi,[rbx+0x170]
    0x2a47a14: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a19: lea    rdi,[rbx+0x140]
    0x2a47a20: call   1e0db20 <FAutoVariable<eastl::vector<int, eastl::allocator>, void>::~FAutoVariable()@plt>
    0x2a47a25: lea    rdi,[rbx+0x128]
    0x2a47a2c: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a31: lea    rdi,[rbx+0x110]
    0x2a47a38: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a3d: lea    rdi,[rbx+0xf8]
    0x2a47a44: call   1eaf310 <FAutoVariable<int, void>::~FAutoVariable()@plt>
    0x2a47a49: lea    rdi,[rbx+0x60]
    0x2a47a4d: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a47a52: mov    rdi,rbx
    0x2a47a55: call   1f57190 <GameCore::Map::IInstance::~IInstance()@plt>
    0x2a47a5a: mov    rdi,r14
    0x2a47a5d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2a47b20: push   rbx
    0x2a47b21: mov    rbx,rdi
    0x2a47b24: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2a47b29: mov    rdi,rbx
    0x2a47b2c: pop    rbx
    0x2a47b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a47950);
}

// Linux XP2 RVA 0x2a47f30
void Instance::Setup() {}

// XP2 pending 0x2a48490
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2a48490: push   rbp
    0x2a48491: push   r14
    0x2a48493: push   rbx
    0x2a48494: mov    rbx,rdi
    0x2a48497: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2a4849c: mov    rdi,rax
    0x2a4849f: call   1f16400 <GameCore::Map::Resource::Builder::RestoreVisualState()@plt>
    0x2a484a4: mov    ebp,eax
    0x2a484a6: mov    rdi,rbx
    0x2a484a9: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2a484ae: mov    rdi,rax
    0x2a484b1: call   1ea9010 <GameCore::Map::Improvement::Builder::RestoreVisualState()@plt>
    0x2a484b6: mov    r14d,eax
    0x2a484b9: and    r14b,bpl
    0x2a484bc: mov    rdi,rbx
    0x2a484bf: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2a484c4: mov    rdi,rax
    0x2a484c7: call   1e89e10 <GameCore::Map::Route::Builder::RestoreVisualState()@plt>
    0x2a484cc: mov    ebp,eax
    0x2a484ce: mov    rdi,rbx
    0x2a484d1: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2a484d6: mov    rdi,rax
    0x2a484d9: call   1f91bb0 <GameCore::Map::StartPositioner::RestoreVisualState()@plt>
    0x2a484de: and    al,bpl
    0x2a484e1: and    al,r14b
    0x2a484e4: pop    rbx
    0x2a484e5: pop    r14
    0x2a484e7: pop    rbp
    0x2a484e8: ret
    */
    ::xp2::unimplemented(0x2a48490);
}

// XP2 pending 0x2a48970
const GameCore::Game::Instance & Instance::GetParent() const {
    /* XP2 assembly
    0x2a48970: mov    rax,QWORD PTR [rdi+0x20]
    0x2a48974: ret
    */
    ::xp2::unimplemented(0x2a48970);
}

// XP2 pending 0x2a496d0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2a496d0: test   esi,esi
    0x2a496d2: sete   al
    0x2a496d5: ret
    */
    ::xp2::unimplemented(0x2a496d0);
}

// XP2 pending 0x2a496e0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2a496e0: test   esi,esi
    0x2a496e2: sete   al
    0x2a496e5: ret
    */
    ::xp2::unimplemented(0x2a496e0);
}

// XP2 pending 0x2a49220
void InstanceValues::Destruct() {
    /* XP2 assembly
    0x2a49220: push   rbx
    0x2a49221: mov    rbx,rdi
    0x2a49224: lea    rdi,[rbx+0x3b0]
    0x2a4922b: call   1e98e00 <GameCore::Map::CityContainer::~CityContainer()@plt>
    0x2a49230: lea    rdi,[rbx+0x3a0]
    0x2a49237: call   1efa340 <GameCore::Map::FeaturePlots::~FeaturePlots()@plt>
    0x2a4923c: lea    rdi,[rbx+0x388]
    0x2a49243: call   1e5a520 <GameCore::Map::CityPlots::~CityPlots()@plt>
    0x2a49248: lea    rdi,[rbx+0x368]
    0x2a4924f: call   1f4dce0 <eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>::~vector()@plt>
    0x2a49254: lea    rdi,[rbx+0x2a8]
    0x2a4925b: call   1e50500 <GameCore::Map::StartPositioner::~StartPositioner()@plt>
    0x2a49260: lea    rdi,[rbx+0x1c0]
    0x2a49267: call   1eb1fb0 <GameCore::Map::Region::Builder::~Builder()@plt>
    0x2a4926c: lea    rdi,[rbx+0x128]
    0x2a49273: call   1f22f30 <GameCore::Map::Region::Container::~Container()@plt>
    0x2a49278: lea    rdi,[rbx+0xc8]
    0x2a4927f: call   1e53c40 <GameCore::Map::Landmass::Container::~Container()@plt>
    0x2a49284: lea    rdi,[rbx+0xb0]
    0x2a4928b: call   1f44010 <GameCore::Map::Area::Builder::~Builder()@plt>
    0x2a49290: lea    rdi,[rbx+0x60]
    0x2a49294: call   1f7c520 <GameCore::Map::Area::Container::~Container()@plt>
    0x2a49299: mov    rdi,rbx
    0x2a4929c: pop    rbx
    0x2a4929d: jmp    1f9ee00 <GameCore::Map::Player::Visibility::Manager::~Manager()@plt>
    */
    ::xp2::unimplemented(0x2a49220);
}

} // namespace GameCore::Map
