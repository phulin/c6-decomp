#include "c6/map_instance.hpp"

#include "c6/builder_operations.hpp"
#include "c6/game_components.hpp"
#include "c6/player_events.hpp"
#include "c6/growth_effects.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <bit>
#include <numeric>
#include <stdexcept>

namespace c6::map {
namespace {

Id add(Id a, Id b) { return std::bit_cast<Id>(Hash(a) + Hash(b)); }

template<class Row>
Id find(const std::vector<Row>& rows, Hash key) {
    if (key < rows.size() || key == UINT32_MAX) return Id(key);
    const auto it = std::ranges::find(rows, key, &Row::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

bool first_plot(const plot_views::Layout* layout, Id plot) {
    return !layout || GetLowestPlotIndex(*layout) == plot;
}

} // namespace

// Linux XP2 RVA 0x2a49520
Id GetLowestPlotIndex(const plot_views::Layout& layout) {
    // FeatureLayout::Add (0x2a42840) maintains the minimum in a separate
    // uint16 field. The harvest table retains the ordered plot list.
    return layout.empty() ? -1 : *std::ranges::min_element(layout);
}

// Linux XP2 RVA 0x2a4f650
void InitializeUtilities(const plot_yield::Definitions& defs, std::vector<Id>& classes) {
    classes.resize(defs.terrains.size());
    for (Hash i = 0; i < classes.size(); ++i) {
        const auto& refs = defs.terrains[i].classes;
        if (!refs.empty()) classes[i] = refs.front();
    }
}

// Linux XP2 RVA 0x2a41900
void CityPlots::RestorePlotYieldData() {
    const auto& grid = *world.grants.game.map;
    const auto count = grid.GetPlotCount();
    for (Hash i = 0; i < count; ++i) {
        const auto* plot = grid.GetPlot(i);
        if (!plot) continue;
        const auto key = GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot));
        if (key.owner == -1 || key.id == UINT32_MAX) continue;
        const auto owner = world.players.find(key.owner);
        if (owner == world.players.end()) continue;
        const auto* city = teleport_operations::FindCity(owner->second, key.id);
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
    for (Hash i = 0; i < world.grants.game.map->GetPlotCount(); ++i)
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

// Linux XP2 RVA 0x2a474e0
const Instance& Get(const initialization::Initializer& game) { return *game.GetMap(); }

// Linux XP2 RVA 0x2a47570
Instance& EditInstance(initialization::Initializer& game) { return *game.EditMap(); }

// Linux XP2 RVA 0x2a47580
Instance& Edit(initialization::Initializer& game) { return *game.EditMap(); }

// Linux XP2 RVA 0x2a48960
initialization::Initializer* Instance::GetGame() const { return &game; }

// Linux XP2 RVA 0x2a496f0
Map::Plot* Instance::EditPlot(Id index) {
    return Hash(index) < grid.plots_.size() ? &grid.plots_[index] : nullptr;
}

// Linux XP2 RVA 0x2a49760
Map::Plot* Instance::EditPlotUnchecked(Id index) {
    return &grid.plots_[index];
}

// Linux XP2 RVA 0x2a48980
Map::Plot* Instance::EditPlot(Id x, Id y) {
    if (x == PlotCoord::Default().x || y == PlotCoord::Default().y) return nullptr;
    x = Map::CoordRange(x, grid.GetGridWidth(), grid.IsWrapX());
    y = Map::CoordRange(y, grid.GetGridHeight(), grid.IsWrapY());
    return grid.IsPlot(x, y) ? EditPlotUnchecked(grid.GetPlotIndex(x, y)) : nullptr;
}

// Linux XP2 RVA 0x2a48950
initialization::Initializer& Instance::EditParent() { return game; }

// Linux XP2 RVA 0x2a48c50
Map::Plot* Instance::EditPlotCheckInvalid(Id x, Id y) {
    if (x == PlotCoord::Default().x || y == PlotCoord::Default().y) return nullptr;
    return &grid.plots_.at(grid.GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48cd0
Map::Plot* Instance::EditPlotCheckInvalid(PlotCoord p) {
    if (p.x == PlotCoord::Default().x || p.y == PlotCoord::Default().y) return nullptr;
    return &grid.plots_.at(grid.GetPlotIndex(p.x, p.y));
}

// Linux XP2 RVA 0x2a48d60
Map::Plot* Instance::EditPlotUnchecked(Id x, Id y) {
    return &grid.plots_.at(grid.GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48dd0
Map::Plot* Instance::EditPlotUnchecked(PlotCoord p) {
    return &grid.plots_.at(grid.GetPlotIndex(p.x, p.y));
}

// Linux XP2 RVA 0x2a47330
InstanceValues::InstanceValues(Instance& parent, Map& grid, terrain::Builder& terrain)
    : grid(grid), terrain(terrain), resources(terrain.world), build(resources.build),
      game(build.game.grants.game), areas(parent), area_builder(parent),
      landmasses(parent), landmass_builder(parent), regions(terrain.land), starts(terrain),
      cities{build.game}, features{resources} {}

// Linux XP2 RVA 0x2a47590
Instance::Instance(Map& grid, terrain::Builder& terrain)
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

plot_views::Instance Instance::View(Id index) const {
    return {terrain, *grid.GetPlotUnchecked(index), regions.owners};
}

namespace {
template<class Match>
bool search(const Map& grid, const Map::Plot* origin, Id range, Match match) {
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

// Linux XP2 RVA 0x2a45670
bool Instance::FindWater(const Map::Plot* origin, Id range, bool fresh) const {
    return search(grid, origin, range, [&](Id i) {
        const auto& plot = build.yields.plots.at(i);
        if (fresh) return View(i).IsFreshWater() && !plot.IsNaturalWonder(build.yields.defs);
        return plot.IsWater(build.yields.defs);
    });
}

// Linux XP2 RVA 0x2a457a0
bool Instance::FindSecondContinent(const Map::Plot* origin, Id range) const {
    const auto& center = build.yields.plots.at(origin->index);
    const Id continent = center.GetContinentType();
    if (center.IsWater(build.yields.defs) || continent == -1) return false;
    return search(grid, origin, range, [&](Id i) {
        const auto& plot = build.yields.plots.at(i);
        return !plot.IsWater(build.yields.defs) && plot.GetContinentType() != continent;
    });
}

// Linux XP2 RVA 0x2a45890
bool Instance::AreSameArea(PlotCoord first, PlotCoord second) const {
    const auto* a = grid.GetPlot(first);
    const auto* b = grid.GetPlot(second);
    if (!a || !b) throw std::invalid_argument("area comparison needs two plots");
    const auto area = View(a->index).GetAreaID();
    return area == View(b->index).GetAreaID();
}

// Linux XP2 RVA 0x2a458f0
bool Instance::IsNearContinent(const Map::Plot* origin, Id continent, Id range) const {
    return search(grid, origin, range, [&](Id i) {
        return build.yields.plots.at(i).GetContinentType() == continent;
    });
}

// Linux XP2 RVA 0x2a459a0
VariantKeys& Instance::GetPropertyValueManager() const {
    return variants ? *variants : local_property_keys;
}

// Linux XP2 RVA 0x2a47a70
void Instance::Uninitialize() {
    UninitializeComponents();
    if (!grid.plots_.empty()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    std::vector<Map::Plot>().swap(grid.plots_);
    GetRegionBuilder().Uninitialize();
    EditRegions().Uninitialize();
    GetStartPositioner().Uninitialize();
    EditPlayerVisibility().Destroy();
}

// Linux XP2 RVA 0x2a47b40
void Instance::Initialize() {
    GetPropertyValueManager().emplace_back(initialization::MakeHash("Feature"), std::nullopt);
    if (register_key) register_key("Feature");
    Initialize({grid.GetGridWidth(), grid.GetGridHeight(), grid.GetTopLatitude(),
                grid.GetBottomLatitude(), grid.IsWrapX(), grid.IsWrapY(), grid.GetMapSize()});
}

// Linux XP2 RVA 0x2a47c00
void Instance::Initialize(const MapParameters& params) {
    InitializeUtilities(build.yields.defs, terrain_classes);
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
    for (Hash i = 0; i < registry->entries.size(); ++i)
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
void Instance::Reset(const MapParameters& params) {
    if (params.width <= 0 || params.height <= 0 || params.width > 32768 || params.height > 32768)
        throw std::invalid_argument("map dimensions must fit pathfinder nodes");
    if (!grid.plots_.empty()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    const auto previous = grid.GetPlotCount();
    grid.width_ = params.width;
    grid.height_ = params.height;
    if (previous != grid.GetPlotCount() || grid.plots_.empty()) {
        std::vector<Map::Plot>().swap(grid.plots_);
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
    const auto count = grid.GetPlotCount();
    const bool allocate = grid.plots_.empty() && count;
    if (allocate) grid.plots_.resize(count);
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
        for (Hash i = 0; i < count; ++i)
            *EditPlotUnchecked(i) = plot_views::Instance::Default(terrain, i, regions.owners);
    }
    EditPlayerVisibility().Initialize(grid.GetGridWidth(), grid.GetGridHeight(),
                                      grid.IsWrapX(), grid.IsWrapY());
    if (grid.plots_.empty()) return;
    for (Id y = 0; y < grid.GetGridHeight(); ++y) {
        for (Id x = 0; x < grid.GetGridWidth(); ++x) {
            const Id index = grid.GetPlotIndex(x, y);
            *EditPlotUnchecked(index) = plot_views::Instance::Initialize(terrain, index, x, y, regions.owners);
        }
    }
    GetCityPlots().Initialize();
    EditFeaturePlots().Initialize();
}

// Linux XP2 RVA 0x2a48130
Id Instance::GetResourceCount(Hash key) const {
    const auto index = find(build.yields.defs.resources, key);
    return index == -1 ? 0 : resources.resource_count.at(index);
}

// Linux XP2 RVA 0x2a48180
void Instance::ChangeResourceCount(Id index, Id delta) {
    auto& value = resources.resource_count.at(index);
    value = add(value, delta);
}

// Linux XP2 RVA 0x2a481c0
Id Instance::GetLandResourceCount(Hash key) const {
    const auto index = find(build.yields.defs.resources, key);
    return index == -1 ? 0 : resources.land_resource_count.at(index);
}

// Linux XP2 RVA 0x2a48210
void Instance::ChangeLandResourceCount(Id index, Id delta) {
    auto& value = resources.land_resource_count.at(index);
    value = add(value, delta);
}

// Linux XP2 RVA 0x2a48250
void Instance::ChangeLandPlotCount(Id delta) { terrain.land_plots = add(terrain.land_plots, delta); }

// Linux XP2 RVA 0x2a48270
void Instance::ChangeOwnedPlots(Id delta) { owned_plots = add(owned_plots, delta); }

// Linux XP2 RVA 0x2a48290
void Instance::ChangeNaturalWonderCount(Id delta) {
    resources.natural_wonders = add(resources.natural_wonders, delta);
}

// Linux XP2 RVA 0x2a482b0
Id Instance::GetFeatureCount(Hash key) const {
    const auto type = find(build.yields.defs.features, key);
    if (type == -1) return 0;
    Id count = 0;
    for (Id i = 0; i < Id(grid.GetPlotCount()); ++i) {
        const auto feature = View(i).GetFeature();
        if (feature.GetType() == type && first_plot(feature.GetLayout(), i)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a49790
Id Instance::GetLandPlotCount() const { return terrain.land_plots; }

// Linux XP2 RVA 0x2a497a0
Id Instance::GetOwnedPlotCount() const { return owned_plots; }

// Linux XP2 RVA 0x2a497b0
Id Instance::GetNaturalWonderCount() const { return resources.natural_wonders; }

// Linux XP2 RVA 0x2a48070
CityPlots& Instance::GetCityPlots() { return cities; }

// Linux XP2 RVA 0x2a48080
FeaturePlots& Instance::EditFeaturePlots() { return features; }

// Linux XP2 RVA 0x2a48090
visibility::Manager& Instance::EditPlayerVisibility() { return resources.visibility; }

// Linux XP2 RVA 0x2a480a0
AreaBuilder& Instance::GetAreaBuilder() { return area_builder; }

// Linux XP2 RVA 0x2a480b0
LandmassBuilder& Instance::GetLandmassBuilder() { return landmass_builder; }

// Linux XP2 RVA 0x2a480c0
regions::Builder& Instance::GetRegionBuilder() { return regions; }

// Linux XP2 RVA 0x2a480d0
initialization::StartRegions& Instance::GetStartPositioner() { return starts; }

// Linux XP2 RVA 0x2a484f0
harvest::World& Instance::GetResourceBuilder() { return resources; }

// Linux XP2 RVA 0x2a48500
builder::World& Instance::GetImprovementBuilder() { return build; }

// Linux XP2 RVA 0x2a48510
builder::Routes* Instance::GetRouteBuilder() { return resources.routes; }

// Linux XP2 RVA 0x2a485f0
visibility::Manager& Instance::GetPlayerVisibility() { return resources.visibility; }

// Linux XP2 RVA 0x2a48730
const visibility::Manager& Instance::GetPlayerVisibility() const { return resources.visibility; }

// Linux XP2 RVA 0x2a48740
const visibility::Instance& Instance::GetPlayerVisibility(Id player) const {
    return resources.visibility.GetVisibility(player);
}

// Linux XP2 RVA 0x2a48750
const initialization::UnitContainer& Instance::GetUnits() const {
    return build.game.grants.occupants;
}

// Linux XP2 RVA 0x2a48760
const found_city::World& Instance::GetCities() const { return build.game; }

// Linux XP2 RVA 0x2a48770
found_city::World& Instance::EditCities() { return build.game; }

// Linux XP2 RVA 0x2a48780
const Areas& Instance::GetAreas() const { return areas; }

// Linux XP2 RVA 0x2a48790
Areas& Instance::EditAreas() { return areas; }

// Linux XP2 RVA 0x2a487a0
const std::vector<terrain::Continent>& Instance::GetContinents() const { return terrain.continents; }

// Linux XP2 RVA 0x2a487b0
std::vector<terrain::Continent>& Instance::EditContinents() { return terrain.continents; }

// Linux XP2 RVA 0x2a487c0
const Landmasses& Instance::GetLandmasses() const { return landmasses; }

// Linux XP2 RVA 0x2a487d0
Landmasses& Instance::EditLandmasses() { return landmasses; }

// Linux XP2 RVA 0x2a487e0
const regions::Container& Instance::GetRegions() const { return regions.container; }

// Linux XP2 RVA 0x2a487f0
regions::Container& Instance::EditRegions() { return regions.container; }

// Linux XP2 RVA 0x2a48800
terrain::Builder& Instance::GetTerrainBuilder() { return terrain; }

// Linux XP2 RVA 0x2a48810
const terrain::Builder& Instance::GetTerrainBuilder() const { return terrain; }

// Linux XP2 RVA 0x2a48820
const builder::World& Instance::GetImprovementBuilder() const { return build; }

// Linux XP2 RVA 0x2a48830
const harvest::World& Instance::GetResourceBuilder() const { return resources; }

// Linux XP2 RVA 0x2a48840
const builder::Routes* Instance::GetRouteBuilder() const { return resources.routes; }

// Linux XP2 RVA 0x2a48850
const AreaBuilder& Instance::GetAreaBuilder() const { return area_builder; }

// Linux XP2 RVA 0x2a48860
const LandmassBuilder& Instance::GetLandmassBuilder() const { return landmass_builder; }

// Linux XP2 RVA 0x2a48870
const regions::Builder& Instance::GetRegionBuilder() const { return regions; }

// Linux XP2 RVA 0x2a48880
const initialization::StartRegions& Instance::GetStartPositioner() const { return starts; }

// Linux XP2 RVA 0x2a48890
const CityPlots& Instance::GetCityPlots() const { return cities; }

// Linux XP2 RVA 0x2a488c0
const FeaturePlots& Instance::GetFeaturePlots() const { return features; }

// Linux XP2 RVA 0x2a488d0
initialization::UnitContainer& Instance::EditUnits() { return build.game.grants.occupants; }

// Linux XP2 RVA 0x2d01350
Area::Area() = default;

// Linux XP2 RVA 0x2ced6d0
Area::Area(const Area& source) {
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

Id& Area::river_edges() { return local ? local->edges : terrain->area_river_edges[id]; }
Id& Area::natural_wonders() { return local ? local->wonders : terrain->world.area_wonders[id]; }
std::vector<Id>& Area::resources() {
    return local ? local->resources : terrain->world.area_resources[id];
}
std::vector<Id>& Area::improvements() {
    return local ? local->improvements : terrain->world.build.areas[id].counts;
}

// Linux XP2 RVA 0x2003570
Id Area::GetID() const { return id; }

// Linux XP2 RVA 0x2127c30
Id Area::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2127c40
Id Area::GetCoastalPlotCount() const { return coastal; }

// Linux XP2 RVA 0x2cc5520
Id Area::GetCoastalHillMountainCount() const { return coastal_rough; }

// Linux XP2 RVA 0x2cc5460
Id Area::GetRiverEdgeCount() const { return local ? local->edges : terrain->area_river_edges.at(id); }

// Linux XP2 RVA 0x2cc5470
bool Area::IsWater() const { return water; }

// Linux XP2 RVA 0x2bd0eb0
bool Area::IsMountains() const { return mountains; }

// Linux XP2 RVA 0x2cc5480
bool Area::IsCanyons() const { return canyons; }

// Linux XP2 RVA 0x2cc5490
bool Area::HasNoFlatCoast() const { return GetCoastalPlotCount() == GetCoastalHillMountainCount(); }

// Linux XP2 RVA 0x2cc54c0
Id Area::GetResourceCount(Id type) const {
    return (local ? local->resources : terrain->world.area_resources.at(id)).at(type);
}

// Linux XP2 RVA 0x2cc54e0
Id Area::GetImprovementCount(Id type) const {
    return (local ? local->improvements : terrain->world.build.areas.at(id).counts).at(type);
}

// Linux XP2 RVA 0x2cc5500
Id Area::GetTotalNaturalWonders() const { return local ? local->wonders : terrain->world.area_wonders.at(id); }

// Linux XP2 RVA 0x2cc5510
const Boundaries& Area::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d015f0
void Area::SetBoundaries(const Boundaries& value) { boundaries = value; }

// Linux XP2 RVA 0x2d014f0
void Area::ChangePlotCount(Id delta) { plots = add(plots, delta); }

// Linux XP2 RVA 0x2d01500
void Area::ChangeCoastalPlotCount(Id delta) { coastal = add(coastal, delta); }

// Linux XP2 RVA 0x2d01510
void Area::ChangeCoastalHillMountainCount(Id delta) { coastal_rough = add(coastal_rough, delta); }

// Linux XP2 RVA 0x2d01520
void Area::ChangeRiverEdgeCount(Id delta) {
    river_edges() = add(GetRiverEdgeCount(), delta);
}

// Linux XP2 RVA 0x2d01530
void Area::SetMountains(bool value) { mountains = value; }

// Linux XP2 RVA 0x2d01540
void Area::SetCanyons(bool value) { canyons = value; }

// Linux XP2 RVA 0x2d01550
void Area::ChangeResourceCount(Id type, Id delta) {
    if (type == -1) return;
    auto& count = resources().at(type);
    count = add(count, delta);
}

// Linux XP2 RVA 0x2d015e0
void Area::ChangeNaturalWonderCount(Id delta) {
    natural_wonders() = add(GetTotalNaturalWonders(), delta);
}

// Linux XP2 RVA 0x2d014a0
Id Area::GetTotalResources() const {
    const auto& counts = local ? local->resources : terrain->world.area_resources.at(id);
    return std::accumulate(counts.begin(), counts.end(), 0, add);
}

// Linux XP2 RVA 0x2d01590
Id Area::GetTotalImprovements() const {
    const auto& counts = local ? local->improvements : terrain->world.build.areas.at(id).counts;
    return std::accumulate(counts.begin(), counts.end(), 0, add);
}

// Linux XP2 RVA 0x2d01730
void Area::ResetPlayerYields(std::vector<Id>& values) const {
    values.assign(terrain->world.build.yields.defs.yields.size(), 0);
}

// Linux XP2 RVA 0x2d011d0
void Area::Reset() {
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
void Area::Initialize(Id value, bool is_water) {
    // The pool assigns its key before calling Initialize. It also indexes the
    // side tables used by Reset.
    id = value;
    Reset();
    water = is_water;
}

// Linux XP2 RVA 0x2d01490
void Area::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d01600
void Area::GetTopAndBottomLatitudes(Id* top, Id* bottom) const {
    const auto& grid = terrain->world.build.yields.map;
    const auto latitude = [&](Id v) {
        const auto percent = Id(Hash(v) * 100u) / grid.GetGridHeight();
        const auto span = grid.GetTopLatitude() - grid.GetBottomLatitude();
        Id value = add(grid.GetBottomLatitude(), Id(Hash(percent) * Hash(span)) / 100);
        return value < 0 ? Id(0u - Hash(value)) : value;
    };
    // The vertical cylinder uses east and west, still divided by height.
    const bool vertical = !grid.IsWrapX() && grid.IsWrapY();
    if (top) *top = latitude(vertical ? boundaries.east : boundaries.north);
    if (bottom) *bottom = latitude(vertical ? boundaries.west : boundaries.south);
}

// Linux XP2 RVA 0x2d016f0
Id Area::GetAreaMaxLatitude() const {
    Id top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d01710
Id Area::GetAreaMinLatitude() const {
    Id top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(top, bottom);
}

// Linux XP2 RVA 0x2cec590
Areas::Areas(Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cec5a0
void Areas::Initialize() {}

// Linux XP2 RVA 0x2d064d0
const regions::Slots<Area>& Areas::GetAreas() const { return slots; }

// Linux XP2 RVA 0x2cc5b20
Hash Areas::GetCount() const { return slots.entries.size() - slots.free.size(); }

// Linux XP2 RVA 0x2cec5c0
Id Areas::GetLandCount() const {
    Id count = 0;
    for (const auto& a : slots.entries)
        if (a && !a->IsWater()) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec660
Id Areas::GetImprovementCount(Id type) const {
    Id count = 0;
    for (const auto& a : slots.entries)
        if (a) count = add(count, a->GetImprovementCount(type));
    return count;
}

// Linux XP2 RVA 0x2cec7d0
const Area* Areas::Get(Id id) const { return slots.find(id); }

// Linux XP2 RVA 0x2cec7e0
Area* Areas::Get(Id id) { return slots.find(id); }

// Linux XP2 RVA 0x2cec7f0
Area* Areas::Add() {
    auto [area, id] = slots.add();
    area->local.reset();
    area->terrain = &parent.terrain;
    area->id = Id(id);
    return area;
}

// Linux XP2 RVA 0x2cec820
void Areas::Remove(Id id) {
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

// Linux XP2 RVA 0x2cec830
const Area* Areas::First(Id& cursor, bool reverse) const {
    cursor = reverse ? Id(slots.entries.size()) - 1 : 0;
    return next(slots, cursor, reverse);
}

// Linux XP2 RVA 0x2cec850
Area* Areas::First(Id& cursor, bool reverse) {
    cursor = reverse ? Id(slots.entries.size()) - 1 : 0;
    return next(slots, cursor, reverse);
}

// Linux XP2 RVA 0x2cec870
const Area* Areas::Next(Id& cursor, bool reverse) const { return next(slots, cursor, reverse); }

// Linux XP2 RVA 0x2cec890
Area* Areas::Next(Id& cursor, bool reverse) { return next(slots, cursor, reverse); }

// Linux XP2 RVA 0x2cec8b0
const Area* Areas::FindBiggestArea(bool water) const {
    const Area* best = nullptr;
    Id size = 0;
    for (const auto& a : slots.entries) {
        if (a && a->IsWater() == water && a->GetPlotCount() > size) {
            best = a.get();
            size = a->GetPlotCount();
        }
    }
    return best;
}

// Linux XP2 RVA 0x2cecaf0
void Areas::Clear() {
    slots.clear();
    parent.area_builder.current = nullptr;
    parent.terrain.area_river_edges.clear();
    parent.resources.area_resources.clear();
    parent.resources.area_wonders.clear();
    parent.build.areas.clear();
    Publish();
}

void Areas::Publish() {
    auto& regions = parent.regions.areas;
    auto& summaries = parent.terrain.areas.entries;
    regions.clear();
    summaries.clear();
    for (const auto& a : slots.entries) {
        if (!a) continue;
        regions.push_back({Hash(a->id), a->plots, a->water, a->mountains, a->canyons});
        summaries.push_back({a->plots, a->water});
    }
}

// Linux XP2 RVA 0x2d02680
Landmass::Landmass() : id(-1), plots(0), water(true), sum{0, 0}, centroid{-1, -1} {}

// Linux XP2 RVA 0x2d026d0
void Landmass::Initialize(Id value, bool is_water) {
    id = value;
    plots = 0;
    water = is_water;
    sum = {0, 0};
    centroid = {-1, -1};
}

// Linux XP2 RVA 0x2cefcd0
void Landmass::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x2907710
Id Landmass::GetID() const { return id; }

// Linux XP2 RVA 0x2907700
Id Landmass::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2d027a0
bool Landmass::IsWater() const { return water; }

// Linux XP2 RVA 0x2d19d20
const PlotCoord& Landmass::GetCentroid() const { return centroid; }

// XP2 reads the previous IsLake value, then discards it.
// Linux XP2 RVA 0x2d026f0
void Landmass::ChangePlotCount(Id delta) {
    if (!delta) return;
    plots = add(plots, delta);
    centroid = plots > 0 ? PlotCoord{sum.x / plots, sum.y / plots} : PlotCoord{-1, -1};
}

// Linux XP2 RVA 0x2d02770
void Landmass::ChangeCentroid(PlotCoord delta) {
    sum += delta;
    if (plots > 0) centroid = {sum.x / plots, sum.y / plots};
}

// Linux XP2 RVA 0x2ceeb90
Landmasses::Landmasses(Instance& instance) : parent(instance) { slots.entries.reserve(16); }

// Linux XP2 RVA 0x2ceee10
const Landmass* Landmasses::Get(Id id) const { return slots.find(id); }

// Linux XP2 RVA 0x2ceee20
Landmass* Landmasses::Get(Id id) { return slots.find(id); }

// Linux XP2 RVA 0x2d13520
const regions::Slots<Landmass>& Landmasses::GetLandmasses() const { return slots; }

// Linux XP2 RVA 0x2ceee30
Landmass* Landmasses::Add() {
    auto [land, id] = slots.add();
    land->SetID(Id(id));
    return land;
}

// Linux XP2 RVA 0x2ceee60
void Landmasses::Remove(Id id) {
    if (parent.landmass_builder.current == Get(id)) parent.landmass_builder.current = nullptr;
    slots.remove(id);
    Publish();
}

// Linux XP2 RVA 0x2ceeef0
void Landmasses::Clear() {
    slots.clear();
    parent.landmass_builder.current = nullptr;
    Publish();
}

void Landmasses::Publish() {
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

// Linux XP2 RVA 0x2cebd40
AreaBuilder::AreaBuilder(Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cebd60
void AreaBuilder::Initialize() {
    const auto& map = parent.grid;
    movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (finder && (finder->GetWidth() != grid.width || finder->GetHeight() != grid.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(grid.wrap_x, grid.wrap_y);
        finder->ForceReset();
    } else {
        landmass = nullptr;
        finder = std::make_unique<movement::TwoLayer>(grid, movement::TwoLayer::Execution{}, this);
    }
}

// Linux XP2 RVA 0x2ceea90
movement::TwoLayer* AreaBuilder::GetPathfinder() { return finder.get(); }

// Linux XP2 RVA 0x2cebf00
bool AreaBuilder::PathDest(PlotCoord p) const { return p == finder->path.destination; }

bool AreaBuilder::PathValid(movement::PathNode* from, movement::PathNode& to) {
    return landmass ? landmass->LandmassValid(from, to) : AreaValid(from, to);
}

bool AreaBuilder::PathNodeAdd(movement::PathNode& node, Id event) {
    return landmass ? landmass->JoinLandmass(node, event) : JoinArea(node, event);
}

// Linux XP2 RVA 0x2cebf40
bool AreaBuilder::AreaValid(movement::PathNode* from, movement::PathNode& to) {
    if (!from) return true;
    const auto& rules = parent.build.yields;
    const auto& a = rules.plots.at(parent.grid.GetPlotIndex(from->location()));
    const auto& b = rules.plots.at(parent.grid.GetPlotIndex(to.location()));
    return a.impassable == b.impassable && a.IsWater(rules.defs) == b.IsWater(rules.defs);
}

// Linux XP2 RVA 0x2cec000
bool AreaBuilder::JoinArea(movement::PathNode& node, Id event) {
    if (event != 3) return true;
    const Id i = parent.grid.GetPlotIndex(node.location());
    const auto view = parent.View(i);
    auto& tile = parent.build.tiles.at(i);
    const auto& rules = parent.build.yields;
    const auto& plot = rules.plots.at(i);
    tile.area = current->GetID();
    current->ChangePlotCount(1);
    if (parent.build.game.IsCoastalLand(view.plot, -1)) {
        current->ChangeCoastalPlotCount(1);
        if (plot.IsHills(rules.defs) || stats::IsMountain(plot))
            current->ChangeCoastalHillMountainCount(1);
    }
    if (view.IsNEOfRiver() || view.IsWOfRiver() || view.IsNWOfRiver())
        current->ChangeRiverEdgeCount(1);
    if (plot.resource != -1)
        current->ChangeResourceCount(plot.resource, tile.GetResourceCount());
    // XP2 passes the resource again, even for the improvement branch.
    if (plot.GetImprovementType() != -1)
        current->ChangeResourceCount(plot.resource, tile.GetResourceCount());
    if (plot.IsNaturalWonder(rules.defs) && first_plot(view.GetFeatureLayout(), i))
        current->ChangeNaturalWonderCount(1);
    return true;
}

// Linux XP2 RVA 0x2cec150
void AreaBuilder::Recalculate() {
    for (auto& tile : parent.build.tiles) tile.area = -1;
    parent.EditAreas().Clear();
    Calculate();
    parent.GetLandmassBuilder().Recalculate();
}

// Linux XP2 RVA 0x2cec1c0
void AreaBuilder::Calculate() {
    landmass = nullptr;
    const auto& map = parent.grid;
    const auto& rules = parent.build.yields;
    for (Id i = 0; i < Id(map.GetPlotCount()); ++i) {
        const auto* p = map.GetPlot(i);
        if (!p) continue;
        auto& tile = parent.build.tiles.at(i);
        auto* area = parent.EditAreas().Get(tile.area);
        if (!area) {
            const auto& plot = rules.plots.at(i);
            area = parent.EditAreas().Add();
            area->Initialize(area->GetID(), plot.IsWater(rules.defs));
            area->SetMountains(stats::IsMountain(plot));
            area->SetCanyons(plot.IsCanyon());
            tile.area = area->GetID();
            current = area;
            finder->GenerateInstancePath(nullptr, p->location, {-1, -1}, 0, false);
            Boundaries bounds;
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

// Linux XP2 RVA 0x2cee7a0
LandmassBuilder::LandmassBuilder(Instance& instance) : parent(instance) {}

// Linux XP2 RVA 0x2cee7b0
void LandmassBuilder::Initialize() {}

// Linux XP2 RVA 0x2cee9b0
bool LandmassBuilder::LandmassValid(movement::PathNode* from, movement::PathNode& to) {
    if (!from) return true;
    const auto& rules = parent.build.yields;
    const auto& a = rules.plots.at(parent.grid.GetPlotIndex(from->location()));
    const auto& b = rules.plots.at(parent.grid.GetPlotIndex(to.location()));
    return a.IsWater(rules.defs) == b.IsWater(rules.defs);
}

// Linux XP2 RVA 0x2ceea20
bool LandmassBuilder::JoinLandmass(movement::PathNode& node, Id event) {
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

// Linux XP2 RVA 0x2a48520
bool Instance::RestoreVisibility(Hash mask) {
    auto& manager = GetPlayerVisibility();
    const Id observer = game.local_observer;
    const auto& current = manager.GetVisibility(observer);
    const Hash count = grid.GetPlotCount();
    for (Hash i = 0; i < count; ++i) {
        const auto state = current.GetRevealedState(i);
        if (state != visibility::State::unknown)
            manager.RefreshVisibility(observer, i, state, mask & ~4u);
    }
    bool result = GetResourceBuilder().reveal.RestoreVisibility();
    result &= GetImprovementBuilder().RestoreVisibility();
    if (auto* routes = GetRouteBuilder()) result &= routes->RestoreVisibility();
    return result;
}

// Linux XP2 RVA 0x2a48600
bool Instance::SwapVisibility(Id previous) {
    if (previous == -1) return RestoreVisibility(0xff);
    auto& manager = GetPlayerVisibility();
    const Id observer = game.local_observer;
    if (observer == previous) return true;
    const auto& current = manager.GetVisibility(observer);
    const auto& old = manager.GetVisibility(previous);
    const Hash count = grid.GetPlotCount();
    for (Hash i = 0; i < count; ++i) {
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
bool Instance::GameSwapVisibility(Id previous) {
    return previous == -1 ? GameRestoreVisibility() : SwapVisibility(previous);
}

void Instance::BindVisibility(AutoplayEffects& hooks) {
    hooks.restore_visibility = [this] { GameRestoreVisibility(); };
    hooks.swap_visibility = [this](Id previous) { GameSwapVisibility(previous); };
}

namespace {
const found_city::Record* city_slot(const Instance& source, NotificationTarget key) {
    if (!source.build.yields.players.GetValidPlayer(key.GetOwner())) return nullptr;
    const auto& players = source.build.game.players;
    const auto it = players.find(key.GetOwner());
    return it == players.end() ? nullptr : teleport_operations::FindCity(it->second, key.GetID());
}
} // namespace

// Linux XP2 RVA 0x286dd00
const found_city::Record* CityManager::GetCityAt(Hash index) const {
    const auto key = live.GetCity(index);
    return key.IsValid() ? city_slot(live, key) : nullptr;
}

// Both the live and reflected containers index the low sixteen bits.
// Return the borrowed city behind the native interface wrapper.
// Linux XP2 RVA 0x286dd70
const found_city::Record* CityManager::GetCity(Core core, NotificationTarget key) const {
    if (!key.IsValid()) return nullptr;
    if (core == Core::live) return city_slot(live, key);
    return cache ? city_slot(*cache, key) : nullptr;
}

// Linux XP2 RVA 0x286de80
const found_city::Record* CityManager::GetCityAt(Core core, PlotCoord location) const {
    const auto* source = core == Core::live ? &live : cache;
    const auto* plot = source ? source->grid.GetPlot(location) : nullptr;
    return GetCity(core, plot ? source->GetCity(plot->index) : NotificationTarget{});
}

// Linux XP2 RVA 0x286dee0
const found_city::Record* CityManager::GetCityAt(Core core, Hash index) const {
    const auto* source = core == Core::live ? &live : cache;
    return GetCity(core, source ? source->GetCity(index) : NotificationTarget{});
}

// Linux XP2 RVA 0x286dfc0
found_city::Record* CityManager::EditCityAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto* plot = live.grid.GetPlot(location);
    if (!plot) return nullptr;
    const auto key = live.GetCity(plot->index);
    return key.IsValid() ? growth_effects::EditCity(live.build, key.GetOwner(), key.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e040
found_city::Record* CityManager::EditCityAt(Hash index) const {
    const auto key = live.GetCity(index);
    return key.IsValid() ? growth_effects::EditCity(live.build, key.GetOwner(), key.GetID()) : nullptr;
}

// Linux XP2 RVA 0x2a41630
NotificationTarget Instance::GetCity(Hash index) const {
    const auto* plot = grid.GetPlot(Id(index));
    if (plot) {
        const auto& tile = build.yields.plots.at(plot->index);
        if (tile.IsCity(build.yields.defs)) return teleport_operations::GetOwningCity(tile);
    }
    return {-1, 0, UINT32_MAX};
}

// Linux XP2 RVA 0x2a417d0
const found_city::Plot& Instance::GetCityAttributes(PlotCoord location) const {
    static const found_city::Plot empty;
    const auto* plot = grid.GetPlot(location);
    return plot ? build.game.GetCityAttributes(*plot) : empty;
}

// Linux XP2 RVA 0x2a41890
const plot_yield::PlotYieldData* CityPlots::GetPlotYieldData(Id index) const {
    const auto* plot = world.grants.game.map->GetPlot(index);
    if (!plot || !world.yield_rules) return nullptr;
    const Hash effect = world.GetCityAttributes(*plot).GetPlotYieldEffect();
    return effect ? world.GetPlotYields(effect) : nullptr;
}

// Linux XP2 RVA 0x2a420c0
WorkerCityID CityPlots::GetPurchasedByCityID(PlotCoord location) const {
    const auto* plot = world.grants.game.map->GetPlot(location.x, location.y);
    if (!plot) return {-1, UINT32_MAX};
    const auto& tile = world.GetCityAttributes(*plot);
    return {tile.GetPlayer(), tile.purchased ? tile.purchased->id : UINT32_MAX};
}

// Linux XP2 RVA 0x2a42540
found_city::Plot& CityPlots::EditAttributes(found_city::Plot& tile) {
    if (&plot_views::GetAttributes(world, tile) != &tile)
        tile.attributes = plot_views::AllocateAttributes(world);
    return tile;
}

// Linux XP2 RVA 0x2a42840
void FeatureLayout::Add(Hash index) {
    lowest = static_cast<std::uint16_t>(index);
    for (auto prior : plots) lowest = std::min(lowest, prior);
    plots.push_back(static_cast<std::uint16_t>(index));
}

// Linux XP2 RVA 0x2a428b0
void FeatureLayout::Clear() { plots.clear(); }

// Linux XP2 RVA 0x2a43040
const plot_views::Layout& FeatureLayout::GetPlots() const { return plots; }

// Linux XP2 RVA 0x2a42ab0
plot_views::Layout* FeaturePlots::EditLayout(Hash slot) {
    if (!slot && initialized) return &reserved;
    if (slot > UINT16_MAX) return nullptr;
    const auto it = world.layouts.find(static_cast<std::uint16_t>(slot));
    return it == world.layouts.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a42a60
void FeaturePlots::DeallocateLayout(Hash slot) {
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
    Hash slot = 1;
    while (slot <= UINT16_MAX && world.layouts.contains(slot)) ++slot;
    if (slot > UINT16_MAX) throw std::length_error("feature layout slots exhausted");
    world.layouts.try_emplace(slot);
    return static_cast<std::uint16_t>(slot);
}

// Linux XP2 RVA 0x2a488b0
const plot_yield::Rules& Instance::GetImprovementYields() const { return build.yields; }

// Linux XP2 RVA 0x2d1e230
terrain::Territories& Instance::EditTerritories() { return territories; }

// Linux XP2 RVA 0x2bcc170
bool Instance::CanAccessResourceForProjectProduction(const found_city::Record& city, Id type) const {
    const auto* resources = build.players.at(city.GetOwner()).stock;
    if (!resources) throw std::logic_error("project production requires the owner's resources");
    return resources->HasResource(type, ResourceOwnership::Owned) ||
           resources->HasResource(type, ResourceOwnership::Imported);
}

} // namespace c6::map

#if 0 // XP2 scaffold
// GameCore::Map::Area::Builder
// XP2 pending 0x2cebd50
c6::map::AreaBuilder::~AreaBuilder() {
    throw "TODO: reconstruct 0x2cebd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Area::Container
// XP2 pending 0x2cec5b0
c6::map::Areas::~Areas() {
    throw "TODO: reconstruct 0x2cec5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Area::Instance
// XP2 pending 0x2d01420
c6::map::Area::~Area() {
    throw "TODO: reconstruct 0x2d01420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::CityPlots
// XP2 pending 0x2a41830
c6::map::CityPlots::CityPlots(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2a41830";
}
// XP2 pending 0x2a41870
c6::map::CityPlots::~CityPlots() {
    throw "TODO: reconstruct 0x2a41870";
}
// XP2 pending 0x2a41ce0
void c6::map::CityPlots::SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    throw "TODO: reconstruct 0x2a41ce0";
}
// XP2 pending 0x2a41da0
GameCore::City::Instance * c6::map::CityPlots::EditWorkingCity(GameCore::PlotCoord kLocation) {
    throw "TODO: reconstruct 0x2a41da0";
}
// XP2 pending 0x2a41e20
GameCore::Player::CityID c6::map::CityPlots::GetWorkingCityID(GameCore::PlotCoord kLocation) const {
    throw "TODO: reconstruct 0x2a41e20";
}
// XP2 pending 0x2a41f70
void c6::map::CityPlots::SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    throw "TODO: reconstruct 0x2a41f70";
}
// XP2 pending 0x2a42040
GameCore::City::Instance * c6::map::CityPlots::EditPurchasedByCity(GameCore::PlotCoord kLocation) {
    throw "TODO: reconstruct 0x2a42040";
}
// XP2 pending 0x2a42370
void c6::map::CityPlots::Clear(int iX, int iY) {
    throw "TODO: reconstruct 0x2a42370";
}
// XP2 pending 0x2a423a0
void c6::map::CityPlots::Clear(const GameCore::Map::CityPlotArray & kPlots) {
    throw "TODO: reconstruct 0x2a423a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::FeatureLayout
// XP2 pending 0x2a44120
c6::map::FeatureLayout::~FeatureLayout() {
    throw "TODO: reconstruct 0x2a44120";
}
// XP2 pending 0x2a44220
c6::map::FeatureLayout::FeatureLayout() {
    throw "TODO: reconstruct 0x2a44220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::FeaturePlots
// XP2 pending 0x2a428c0
c6::map::FeaturePlots::FeaturePlots(GameCore::Map::Instance * pkParent) {
    throw "TODO: reconstruct 0x2a428c0";
}
// XP2 pending 0x2a428e0
c6::map::FeaturePlots::~FeaturePlots() {
    throw "TODO: reconstruct 0x2a428e0";
}
// XP2 pending 0x2a429b0
void c6::map::FeaturePlots::Clear(int iX, int iY) {
    throw "TODO: reconstruct 0x2a429b0";
}
// XP2 pending 0x2a42aa0
const GameCore::Map::FeatureLayout * c6::map::FeaturePlots::GetLayout(uint uiIndex) {
    throw "TODO: reconstruct 0x2a42aa0";
}
// XP2 pending 0x2a427c0
void c6::map::FeaturePlots::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2a427c0";
}
// XP2 pending 0x2a42810
void c6::map::FeaturePlots::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2a42810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Instance
// XP2 pending 0x2a47950
c6::map::Instance::~Instance() {
    throw "TODO: reconstruct 0x2a47950";
}
// XP2 pending 0x2a47b20
c6::map::Instance::~Instance() {
    throw "TODO: reconstruct 0x2a47b20";
}
// XP2 pending 0x2a496d0
bool c6::map::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2a496d0";
}
// XP2 pending 0x2a496e0
bool c6::map::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2a496e0";
}
// XP2 pending 0x2a488a0
GameCore::Map::Improvement::Yields & c6::map::Instance::GetImprovementYields() {
    throw "TODO: reconstruct 0x2a488a0";
}
// XP2 pending 0x2a48490
bool c6::map::Instance::RestoreVisualState() {
    throw "TODO: reconstruct 0x2a48490";
}
// XP2 pending 0x2a48970
const GameCore::Game::Instance & c6::map::Instance::GetParent() const {
    throw "TODO: reconstruct 0x2a48970";
}
// XP2 pending 0x2a47f30
void c6::map::Instance::Setup() {
    throw "TODO: reconstruct 0x2a47f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Container
// XP2 pending 0x2a48f50
c6::map::Landmasses::~Landmasses() {
    throw "TODO: reconstruct 0x2a48f50";
}
// XP2 pending 0x2ceebd0
int c6::map::Landmasses::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    throw "TODO: reconstruct 0x2ceebd0";
}
// XP2 pending 0x2ceecb0
int c6::map::Landmasses::GetSizeNthSmallest(int n, bool bMustBeLand) const {
    throw "TODO: reconstruct 0x2ceecb0";
}
// XP2 pending 0x2ceee70
const GameCore::Map::Landmass::Instance * c6::map::Landmasses::First(int * pIterIdx, bool bRev) const {
    throw "TODO: reconstruct 0x2ceee70";
}
// XP2 pending 0x2ceee90
GameCore::Map::Landmass::Instance * c6::map::Landmasses::First(int * pIterIdx, bool bRev) {
    throw "TODO: reconstruct 0x2ceee90";
}
// XP2 pending 0x2ceeeb0
const GameCore::Map::Landmass::Instance * c6::map::Landmasses::Next(int * pIterIdx, bool bRev) const {
    throw "TODO: reconstruct 0x2ceeeb0";
}
// XP2 pending 0x2ceeed0
GameCore::Map::Landmass::Instance * c6::map::Landmasses::Next(int * pIterIdx, bool bRev) {
    throw "TODO: reconstruct 0x2ceeed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Instance
// XP2 pending 0x2cefaa0
c6::map::Landmass::Landmass(const GameCore::Map::Landmass::Instance &) {
    throw "TODO: reconstruct 0x2cefaa0";
}
// XP2 pending 0x2d026c0
c6::map::Landmass::~Landmass() {
    throw "TODO: reconstruct 0x2d026c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::CManager
// XP2 pending 0x286e4d0
const char * c6::map::CityManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    throw "TODO: reconstruct 0x286e4d0";
}
// XP2 pending 0x286e520
const char * c6::map::CityManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e520";
}
// XP2 pending 0x286e550
const char * c6::map::CityManager::GetOwnerName(const GameCore::District::Instance * pkDistrict) {
    throw "TODO: reconstruct 0x286e550";
}
// XP2 pending 0x286e650
const char * c6::map::CityManager::GetName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e650";
}
// XP2 pending 0x286e680
const char * c6::map::CityManager::GetOwnerName(const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x286e680";
}
// XP2 pending 0x286e6c0
const char * c6::map::CityManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e6c0";
}
// XP2 pending 0x286e5d0
const char * c6::map::CityManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::CityContainer
// XP2 pending 0x2a415f0
GameCore::Map::CityContainer::CityContainer(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2a415f0";
}
// XP2 pending 0x2a41600
GameCore::Map::CityContainer::~CityContainer() {
    throw "TODO: reconstruct 0x2a41600";
}
// XP2 pending 0x2a41610
void GameCore::Map::CityContainer::Initialize(uint uiWidth, uint uiHeight) {
    throw "TODO: reconstruct 0x2a41610";
}
// XP2 pending 0x2a41620
void GameCore::Map::CityContainer::Uninitialize() {
    throw "TODO: reconstruct 0x2a41620";
}
// XP2 pending 0x2a41820
void GameCore::Map::CityContainer::Clear() {
    throw "TODO: reconstruct 0x2a41820";
}
// XP2 pending 0x2c8a870
GameCore::Player::ComponentID GameCore::Map::CityContainer::GetCity(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c8a870";
}
// XP2 pending 0x2a41800
void GameCore::Map::CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2a41800";
}
// XP2 pending 0x2a41810
void GameCore::Map::CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2a41810";
}
#endif // XP2 scaffold
