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
    for (Hash i = 0; i < world.plots.size(); ++i)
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
    /* XP2 assembly
    0x2cebd50: mov    rdi,QWORD PTR [rdi+0x10]
    0x2cebd54: test   rdi,rdi
    0x2cebd57: je     2cebd5f
    0x2cebd59: mov    rax,QWORD PTR [rdi]
    0x2cebd5c: jmp    QWORD PTR [rax+0x8]
    0x2cebd5f: ret
    */
    throw "TODO: reconstruct 0x2cebd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Area::Container
// XP2 pending 0x2cec5b0
c6::map::Areas::~Areas() {
    /* XP2 assembly
    0x2cec5b0: add    rdi,0x8
    0x2cec5b4: jmp    1eac380 <RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x2cec5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Area::Instance
// XP2 pending 0x2d01420
c6::map::Area::~Area() {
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
    throw "TODO: reconstruct 0x2d01420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::CityPlots
// XP2 pending 0x2a41830
c6::map::CityPlots::CityPlots(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a41830: push   r14
    0x2a41832: push   rbx
    0x2a41833: push   rax
    0x2a41834: mov    r14,rsi
    0x2a41837: mov    rbx,rdi
    0x2a4183a: mov    BYTE PTR [rbx],0x0
    0x2a4183d: lea    rdi,[rbx+0x8]
    0x2a41841: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2a41846: mov    QWORD PTR [rbx+0x10],r14
    0x2a4184a: lea    rdi,[rip+0x11c459f]        # 3c05df0 <GameCore::Map::ms_kCityAttributeCache>
    0x2a41851: mov    esi,0x100
    0x2a41856: add    rsp,0x8
    0x2a4185a: pop    rbx
    0x2a4185b: pop    r14
    0x2a4185d: jmp    1e46ab0 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::Reserve(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2a41830";
}
// XP2 pending 0x2a41870
c6::map::CityPlots::~CityPlots() {
    /* XP2 assembly
    0x2a41870: push   rax
    0x2a41871: lea    rdi,[rip+0x11c4578]        # 3c05df0 <GameCore::Map::ms_kCityAttributeCache>
    0x2a41878: call   1f9bd30 <Types::SparseVector<Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, Types::LinearAlloc::Default<1u, 0u> >::destroy()@plt>
    0x2a4187d: pop    rax
    0x2a4187e: ret
    0x2a4187f: mov    rdi,rax
    0x2a41882: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2a41870";
}
// XP2 pending 0x2a41ce0
void c6::map::CityPlots::SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    /* XP2 assembly
    0x2a41ce0: push   rbx
    0x2a41ce1: mov    rbx,rdx
    0x2a41ce4: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a41ce8: mov    rcx,QWORD PTR [rdi]
    0x2a41ceb: mov    eax,DWORD PTR [rsi]
    0x2a41ced: mov    edx,DWORD PTR [rsi+0x4]
    0x2a41cf0: mov    esi,eax
    0x2a41cf2: call   QWORD PTR [rcx+0x60]
    0x2a41cf5: test   rax,rax
    0x2a41cf8: je     2a41d0f
    0x2a41cfa: mov    rcx,QWORD PTR [rax]
    0x2a41cfd: mov    rdi,rax
    0x2a41d00: call   QWORD PTR [rcx+0x40]
    0x2a41d03: mov    rdi,rax
    0x2a41d06: mov    rsi,rbx
    0x2a41d09: pop    rbx
    0x2a41d0a: jmp    1f5a6f0 <GameCore::Map::Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID const&)@plt>
    0x2a41d0f: pop    rbx
    0x2a41d10: ret
    */
    throw "TODO: reconstruct 0x2a41ce0";
}
// XP2 pending 0x2a41da0
GameCore::City::Instance * c6::map::CityPlots::EditWorkingCity(GameCore::PlotCoord kLocation) {
    /* XP2 assembly
    0x2a41da0: push   r14
    0x2a41da2: push   rbx
    0x2a41da3: push   rax
    0x2a41da4: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a41da8: mov    rcx,QWORD PTR [rdi]
    0x2a41dab: mov    eax,DWORD PTR [rsi]
    0x2a41dad: mov    edx,DWORD PTR [rsi+0x4]
    0x2a41db0: mov    esi,eax
    0x2a41db2: call   QWORD PTR [rcx+0x68]
    0x2a41db5: test   rax,rax
    0x2a41db8: je     2a41e0e
    0x2a41dba: mov    rcx,QWORD PTR [rax]
    0x2a41dbd: mov    rdi,rax
    0x2a41dc0: call   QWORD PTR [rcx+0x38]
    0x2a41dc3: mov    rbx,rsp
    0x2a41dc6: mov    rdi,rbx
    0x2a41dc9: mov    rsi,rax
    0x2a41dcc: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2a41dd1: mov    rdi,rbx
    0x2a41dd4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2a41dd9: test   al,al
    0x2a41ddb: je     2a41e0e
    0x2a41ddd: mov    r14,rsp
    0x2a41de0: mov    rdi,r14
    0x2a41de3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a41de8: mov    edi,eax
    0x2a41dea: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a41def: mov    rdi,rax
    0x2a41df2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a41df7: mov    rbx,rax
    0x2a41dfa: mov    rdi,r14
    0x2a41dfd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a41e02: mov    rdi,rbx
    0x2a41e05: mov    esi,eax
    0x2a41e07: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a41e0c: jmp    2a41e10
    0x2a41e0e: xor    eax,eax
    0x2a41e10: add    rsp,0x8
    0x2a41e14: pop    rbx
    0x2a41e15: pop    r14
    0x2a41e17: ret
    */
    throw "TODO: reconstruct 0x2a41da0";
}
// XP2 pending 0x2a41e20
GameCore::Player::CityID c6::map::CityPlots::GetWorkingCityID(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2a41e20: push   r14
    0x2a41e22: push   rbx
    0x2a41e23: push   rax
    0x2a41e24: mov    rbx,rsi
    0x2a41e27: mov    r14,rdi
    0x2a41e2a: mov    rdi,QWORD PTR [rbx+0x10]
    0x2a41e2e: mov    rax,QWORD PTR [rdi]
    0x2a41e31: mov    esi,DWORD PTR [rdx]
    0x2a41e33: mov    edx,DWORD PTR [rdx+0x4]
    0x2a41e36: call   QWORD PTR [rax+0x68]
    0x2a41e39: test   rax,rax
    0x2a41e3c: je     2a41e54
    0x2a41e3e: mov    rcx,QWORD PTR [rax]
    0x2a41e41: mov    rdi,rax
    0x2a41e44: call   QWORD PTR [rcx+0x38]
    0x2a41e47: mov    rdi,r14
    0x2a41e4a: mov    rsi,rax
    0x2a41e4d: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2a41e52: jmp    2a41e63
    0x2a41e54: add    rbx,0x8
    0x2a41e58: mov    rdi,r14
    0x2a41e5b: mov    rsi,rbx
    0x2a41e5e: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2a41e63: mov    rax,r14
    0x2a41e66: add    rsp,0x8
    0x2a41e6a: pop    rbx
    0x2a41e6b: pop    r14
    0x2a41e6d: ret
    */
    throw "TODO: reconstruct 0x2a41e20";
}
// XP2 pending 0x2a41f70
void c6::map::CityPlots::SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID) {
    /* XP2 assembly
    0x2a41f70: push   rbp
    0x2a41f71: push   r15
    0x2a41f73: push   r14
    0x2a41f75: push   rbx
    0x2a41f76: push   rax
    0x2a41f77: mov    rbx,rdx
    0x2a41f7a: mov    r14,rdi
    0x2a41f7d: mov    r15,rsp
    0x2a41f80: mov    rdi,r15
    0x2a41f83: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2a41f88: mov    rdi,rbx
    0x2a41f8b: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a41f90: mov    ebp,eax
    0x2a41f92: mov    rdi,rbx
    0x2a41f95: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a41f9a: mov    rdi,r14
    0x2a41f9d: mov    rsi,r15
    0x2a41fa0: mov    edx,ebp
    0x2a41fa2: mov    ecx,eax
    0x2a41fa4: call   1e8aa20 <GameCore::Map::CityPlots::SetPurchasedByCity(GameCore::PlotCoord, GameCore::PlayerTypes, int)@plt>
    0x2a41fa9: add    rsp,0x8
    0x2a41fad: pop    rbx
    0x2a41fae: pop    r14
    0x2a41fb0: pop    r15
    0x2a41fb2: pop    rbp
    0x2a41fb3: ret
    */
    throw "TODO: reconstruct 0x2a41f70";
}
// XP2 pending 0x2a42040
GameCore::City::Instance * c6::map::CityPlots::EditPurchasedByCity(GameCore::PlotCoord kLocation) {
    /* XP2 assembly
    0x2a42040: push   r14
    0x2a42042: push   rbx
    0x2a42043: push   rax
    0x2a42044: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a42048: mov    rcx,QWORD PTR [rdi]
    0x2a4204b: mov    eax,DWORD PTR [rsi]
    0x2a4204d: mov    edx,DWORD PTR [rsi+0x4]
    0x2a42050: mov    esi,eax
    0x2a42052: call   QWORD PTR [rcx+0x68]
    0x2a42055: test   rax,rax
    0x2a42058: je     2a420ae
    0x2a4205a: mov    rcx,QWORD PTR [rax]
    0x2a4205d: mov    rdi,rax
    0x2a42060: call   QWORD PTR [rcx+0x38]
    0x2a42063: mov    rbx,rsp
    0x2a42066: mov    rdi,rbx
    0x2a42069: mov    rsi,rax
    0x2a4206c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2a42071: mov    rdi,rbx
    0x2a42074: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2a42079: test   al,al
    0x2a4207b: je     2a420ae
    0x2a4207d: mov    r14,rsp
    0x2a42080: mov    rdi,r14
    0x2a42083: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a42088: mov    edi,eax
    0x2a4208a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a4208f: mov    rdi,rax
    0x2a42092: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a42097: mov    rbx,rax
    0x2a4209a: mov    rdi,r14
    0x2a4209d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a420a2: mov    rdi,rbx
    0x2a420a5: mov    esi,eax
    0x2a420a7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a420ac: jmp    2a420b0
    0x2a420ae: xor    eax,eax
    0x2a420b0: add    rsp,0x8
    0x2a420b4: pop    rbx
    0x2a420b5: pop    r14
    0x2a420b7: ret
    */
    throw "TODO: reconstruct 0x2a42040";
}
// XP2 pending 0x2a42370
void c6::map::CityPlots::Clear(int iX, int iY) {
    /* XP2 assembly
    0x2a42370: push   rax
    0x2a42371: mov    rdi,QWORD PTR [rdi+0x10]
    0x2a42375: mov    rax,QWORD PTR [rdi]
    0x2a42378: mov    edx,esi
    0x2a4237a: call   QWORD PTR [rax+0x60]
    0x2a4237d: test   rax,rax
    0x2a42380: je     2a42395
    0x2a42382: mov    esi,0xffffffff
    0x2a42387: mov    edx,0xffffffff
    0x2a4238c: mov    rdi,rax
    0x2a4238f: pop    rax
    0x2a42390: jmp    1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2a42395: pop    rax
    0x2a42396: ret
    */
    throw "TODO: reconstruct 0x2a42370";
}
// XP2 pending 0x2a423a0
void c6::map::CityPlots::Clear(const GameCore::Map::CityPlotArray & kPlots) {
    /* XP2 assembly
    0x2a423a0: push   r15
    0x2a423a2: push   r14
    0x2a423a4: push   rbx
    0x2a423a5: mov    r15,rsi
    0x2a423a8: mov    r14,rdi
    0x2a423ab: mov    rdi,r15
    0x2a423ae: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2a423b3: mov    rbx,rax
    0x2a423b6: jmp    2a423c4
    0x2a423b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a423c0: add    rbx,0x4
    0x2a423c4: mov    rdi,r15
    0x2a423c7: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2a423cc: cmp    rbx,rax
    0x2a423cf: je     2a423f6
    0x2a423d1: mov    rdi,QWORD PTR [r14+0x10]
    0x2a423d5: mov    rax,QWORD PTR [rdi]
    0x2a423d8: mov    esi,DWORD PTR [rbx]
    0x2a423da: call   QWORD PTR [rax+0x40]
    0x2a423dd: test   rax,rax
    0x2a423e0: je     2a423c0
    0x2a423e2: mov    esi,0xffffffff
    0x2a423e7: mov    edx,0xffffffff
    0x2a423ec: mov    rdi,rax
    0x2a423ef: call   1fb8f68 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)@plt>
    0x2a423f4: jmp    2a423c0
    0x2a423f6: pop    rbx
    0x2a423f7: pop    r14
    0x2a423f9: pop    r15
    0x2a423fb: ret
    */
    throw "TODO: reconstruct 0x2a423a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::FeatureLayout
// XP2 pending 0x2a44120
c6::map::FeatureLayout::~FeatureLayout() {
    /* XP2 assembly
    0x2a44120: add    rdi,0x8
    0x2a44124: jmp    1e00dc0 <eastl::vector<unsigned short, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2a44120";
}
// XP2 pending 0x2a44220
c6::map::FeatureLayout::FeatureLayout() {
    /* XP2 assembly
    0x2a44220: add    rdi,0x8
    0x2a44224: jmp    1e5b880 <eastl::vector<unsigned short, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2a44220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::FeaturePlots
// XP2 pending 0x2a428c0
c6::map::FeaturePlots::FeaturePlots(GameCore::Map::Instance * pkParent) {
    /* XP2 assembly
    0x2a428c0: mov    BYTE PTR [rdi],0x0
    0x2a428c3: mov    QWORD PTR [rdi+0x8],rsi
    0x2a428c7: lea    rdi,[rip+0x11c35a2]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a428ce: mov    esi,0x10
    0x2a428d3: jmp    1f86400 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::Reserve(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2a428c0";
}
// XP2 pending 0x2a428e0
c6::map::FeaturePlots::~FeaturePlots() {
    /* XP2 assembly
    0x2a428e0: ret
    */
    throw "TODO: reconstruct 0x2a428e0";
}
// XP2 pending 0x2a429b0
void c6::map::FeaturePlots::Clear(int iX, int iY) {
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
    throw "TODO: reconstruct 0x2a429b0";
}
// XP2 pending 0x2a42aa0
const GameCore::Map::FeatureLayout * c6::map::FeaturePlots::GetLayout(uint uiIndex) {
    /* XP2 assembly
    0x2a42aa0: mov    eax,edi
    0x2a42aa2: lea    rdi,[rip+0x11c33c7]        # 3c05e70 <GameCore::Map::ms_kFeatureLayoutCache>
    0x2a42aa9: mov    esi,eax
    0x2a42aab: jmp    1fa9e50 <RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>::GetAtIndex(int) const@plt>
    */
    throw "TODO: reconstruct 0x2a42aa0";
}
// XP2 pending 0x2a427c0
void c6::map::FeaturePlots::Write(Serialization::OStream & saveTo) const {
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
    throw "TODO: reconstruct 0x2a427c0";
}
// XP2 pending 0x2a42810
void c6::map::FeaturePlots::Read(Serialization::IStream & loadFrom) {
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
    throw "TODO: reconstruct 0x2a42810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Instance
// XP2 pending 0x2a47950
c6::map::Instance::~Instance() {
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
    throw "TODO: reconstruct 0x2a47950";
}
// XP2 pending 0x2a47b20
c6::map::Instance::~Instance() {
    /* XP2 assembly
    0x2a47b20: push   rbx
    0x2a47b21: mov    rbx,rdi
    0x2a47b24: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2a47b29: mov    rdi,rbx
    0x2a47b2c: pop    rbx
    0x2a47b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a47b20";
}
// XP2 pending 0x2a496d0
bool c6::map::Instance::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2a496d0: test   esi,esi
    0x2a496d2: sete   al
    0x2a496d5: ret
    */
    throw "TODO: reconstruct 0x2a496d0";
}
// XP2 pending 0x2a496e0
bool c6::map::Instance::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2a496e0: test   esi,esi
    0x2a496e2: sete   al
    0x2a496e5: ret
    */
    throw "TODO: reconstruct 0x2a496e0";
}
// XP2 pending 0x2a488a0
GameCore::Map::Improvement::Yields & c6::map::Instance::GetImprovementYields() {
    /* XP2 assembly
    0x2a488a0: mov    rax,QWORD PTR [rdi+0x288]
    0x2a488a7: add    rax,0x5a
    0x2a488ab: ret
    */
    throw "TODO: reconstruct 0x2a488a0";
}
// XP2 pending 0x2a48490
bool c6::map::Instance::RestoreVisualState() {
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
    throw "TODO: reconstruct 0x2a48490";
}
// XP2 pending 0x2a48970
const GameCore::Game::Instance & c6::map::Instance::GetParent() const {
    /* XP2 assembly
    0x2a48970: mov    rax,QWORD PTR [rdi+0x20]
    0x2a48974: ret
    */
    throw "TODO: reconstruct 0x2a48970";
}
// XP2 pending 0x2a47f30
void c6::map::Instance::Setup() {
    /* XP2 assembly
    0x2a47f30: ret
    */
    throw "TODO: reconstruct 0x2a47f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Container
// XP2 pending 0x2a48f50
c6::map::Landmasses::~Landmasses() {
    /* XP2 assembly
    0x2a48f50: add    rdi,0x8
    0x2a48f54: jmp    1e07a20 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x2a48f50";
}
// XP2 pending 0x2ceebd0
int c6::map::Landmasses::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    /* XP2 assembly
    0x2ceebd0: push   rbp
    0x2ceebd1: push   r15
    0x2ceebd3: push   r14
    0x2ceebd5: push   r13
    0x2ceebd7: push   r12
    0x2ceebd9: push   rbx
    0x2ceebda: sub    rsp,0x38
    0x2ceebde: mov    r14d,edx
    0x2ceebe1: mov    r15d,esi
    0x2ceebe4: mov    rbx,rdi
    0x2ceebe7: add    rbx,0x8
    0x2ceebeb: mov    rdi,rbx
    0x2ceebee: call   1e8d510 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::begin() const@plt>
    0x2ceebf3: mov    QWORD PTR [rsp+0x10],rax
    0x2ceebf8: mov    rdi,rbx
    0x2ceebfb: call   1ede430 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::end() const@plt>
    0x2ceec00: mov    QWORD PTR [rsp+0x8],rax
    0x2ceec05: lea    rdi,[rsp+0x10]
    0x2ceec0a: lea    rsi,[rsp+0x8]
    0x2ceec0f: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceec14: xor    r12d,r12d
    0x2ceec17: test   al,al
    0x2ceec19: je     2ceec84
    0x2ceec1b: xor    r12d,r12d
    0x2ceec1e: lea    rbp,[rsp+0x10]
    0x2ceec23: lea    rbx,[rsp+0x18]
    0x2ceec28: lea    r13,[rsp+0x8]
    0x2ceec2d: nop    DWORD PTR [rax]
    0x2ceec30: mov    rdi,rbp
    0x2ceec33: call   1f3b9f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2ceec38: mov    rdi,rbx
    0x2ceec3b: mov    rsi,rax
    0x2ceec3e: call   1eda880 <GameCore::Map::Landmass::Instance::Instance(GameCore::Map::Landmass::Instance const&)@plt>
    0x2ceec43: mov    rdi,rbx
    0x2ceec46: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2ceec4b: cmp    eax,r15d
    0x2ceec4e: jl     2ceec65
    0x2ceec50: test   r14b,r14b
    0x2ceec53: je     2ceec61
    0x2ceec55: mov    rdi,rbx
    0x2ceec58: call   1f9a660 <GameCore::Map::Landmass::Instance::IsWater() const@plt>
    0x2ceec5d: test   al,al
    0x2ceec5f: jne    2ceec65
    0x2ceec61: add    r12d,0x1
    0x2ceec65: mov    rdi,rbx
    0x2ceec68: call   1e16390 <GameCore::Map::Landmass::Instance::~Instance()@plt>
    0x2ceec6d: mov    rdi,rbp
    0x2ceec70: call   1fa4c60 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2ceec75: mov    rdi,rbp
    0x2ceec78: mov    rsi,r13
    0x2ceec7b: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceec80: test   al,al
    0x2ceec82: jne    2ceec30
    0x2ceec84: mov    eax,r12d
    0x2ceec87: add    rsp,0x38
    0x2ceec8b: pop    rbx
    0x2ceec8c: pop    r12
    0x2ceec8e: pop    r13
    0x2ceec90: pop    r14
    0x2ceec92: pop    r15
    0x2ceec94: pop    rbp
    0x2ceec95: ret
    0x2ceec96: mov    rbx,rax
    0x2ceec99: lea    rdi,[rsp+0x18]
    0x2ceec9e: call   1e16390 <GameCore::Map::Landmass::Instance::~Instance()@plt>
    0x2ceeca3: mov    rdi,rbx
    0x2ceeca6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ceebd0";
}
// XP2 pending 0x2ceecb0
int c6::map::Landmasses::GetSizeNthSmallest(int n, bool bMustBeLand) const {
    /* XP2 assembly
    0x2ceecb0: push   rbp
    0x2ceecb1: push   r15
    0x2ceecb3: push   r14
    0x2ceecb5: push   r13
    0x2ceecb7: push   r12
    0x2ceecb9: push   rbx
    0x2ceecba: sub    rsp,0x38
    0x2ceecbe: mov    r14d,edx
    0x2ceecc1: mov    r15d,esi
    0x2ceecc4: mov    rbx,rdi
    0x2ceecc7: add    rbx,0x8
    0x2ceeccb: mov    rdi,rbx
    0x2ceecce: call   1f6a690 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::Size() const@plt>
    0x2ceecd3: mov    ebp,0xffffffff
    0x2ceecd8: cmp    eax,r15d
    0x2ceecdb: jl     2ceedce
    0x2ceece1: lea    rdi,[rsp+0x18]
    0x2ceece6: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2ceeceb: mov    rdi,rbx
    0x2ceecee: call   1e8d510 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::begin() const@plt>
    0x2ceecf3: mov    DWORD PTR [rsp],r15d
    0x2ceecf7: mov    QWORD PTR [rsp+0x10],rax
    0x2ceecfc: mov    rdi,rbx
    0x2ceecff: call   1ede430 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::end() const@plt>
    0x2ceed04: mov    QWORD PTR [rsp+0x8],rax
    0x2ceed09: lea    rdi,[rsp+0x10]
    0x2ceed0e: lea    rsi,[rsp+0x8]
    0x2ceed13: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceed18: test   al,al
    0x2ceed1a: je     2ceed7a
    0x2ceed1c: lea    rbx,[rsp+0x10]
    0x2ceed21: lea    r15,[rsp+0x8]
    0x2ceed26: lea    r12,[rsp+0x18]
    0x2ceed2b: lea    r13,[rsp+0x4]
    0x2ceed30: mov    rdi,rbx
    0x2ceed33: call   1f3b9f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2ceed38: mov    rbp,rax
    0x2ceed3b: test   r14b,r14b
    0x2ceed3e: je     2ceed4c
    0x2ceed40: mov    rdi,rbp
    0x2ceed43: call   1f9a660 <GameCore::Map::Landmass::Instance::IsWater() const@plt>
    0x2ceed48: test   al,al
    0x2ceed4a: jne    2ceed63
    0x2ceed4c: mov    rdi,rbp
    0x2ceed4f: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2ceed54: mov    DWORD PTR [rsp+0x4],eax
    0x2ceed58: mov    rdi,r12
    0x2ceed5b: mov    rsi,r13
    0x2ceed5e: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x2ceed63: mov    rdi,rbx
    0x2ceed66: call   1fa4c60 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2ceed6b: mov    rdi,rbx
    0x2ceed6e: mov    rsi,r15
    0x2ceed71: call   1f6c020 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2ceed76: test   al,al
    0x2ceed78: jne    2ceed30
    0x2ceed7a: lea    rdi,[rsp+0x18]
    0x2ceed7f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ceed84: mov    ebp,0xffffffff
    0x2ceed89: mov    ebx,DWORD PTR [rsp]
    0x2ceed8c: cmp    eax,ebx
    0x2ceed8e: jl     2ceedc4
    0x2ceed90: lea    r14,[rsp+0x18]
    0x2ceed95: mov    rdi,r14
    0x2ceed98: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2ceed9d: mov    rbp,rax
    0x2ceeda0: mov    rdi,r14
    0x2ceeda3: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2ceeda8: mov    rdi,rbp
    0x2ceedab: mov    rsi,rax
    0x2ceedae: call   2ceee00 <void ASL::StdLib::Sort::sort<int*, GameCore::Map::Landmass::Container::GetSizeNthSmallest(int, bool) const::$_0>(int*, int*, GameCore::Map::Landmass::Container::GetSizeNthSmallest(int, bool) const::$_0)>
    0x2ceedb3: add    ebx,0xffffffff
    0x2ceedb6: lea    rdi,[rsp+0x18]
    0x2ceedbb: mov    esi,ebx
    0x2ceedbd: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ceedc2: mov    ebp,DWORD PTR [rax]
    0x2ceedc4: lea    rdi,[rsp+0x18]
    0x2ceedc9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ceedce: mov    eax,ebp
    0x2ceedd0: add    rsp,0x38
    0x2ceedd4: pop    rbx
    0x2ceedd5: pop    r12
    0x2ceedd7: pop    r13
    0x2ceedd9: pop    r14
    0x2ceeddb: pop    r15
    0x2ceeddd: pop    rbp
    0x2ceedde: ret
    0x2ceeddf: jmp    2ceede7
    0x2ceede1: jmp    2ceede7
    0x2ceede3: jmp    2ceede7
    0x2ceede5: jmp    2ceede7
    0x2ceede7: mov    rbx,rax
    0x2ceedea: lea    rdi,[rsp+0x18]
    0x2ceedef: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ceedf4: mov    rdi,rbx
    0x2ceedf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ceecb0";
}
// XP2 pending 0x2ceee70
const GameCore::Map::Landmass::Instance * c6::map::Landmasses::First(int * pIterIdx, bool bRev) const {
    /* XP2 assembly
    0x2ceee70: add    rdi,0x8
    0x2ceee74: test   edx,edx
    0x2ceee76: je     2ceee7d
    0x2ceee78: jmp    1e55fa0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::EndIndex(int*) const@plt>
    0x2ceee7d: jmp    1eecf30 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    */
    throw "TODO: reconstruct 0x2ceee70";
}
// XP2 pending 0x2ceee90
GameCore::Map::Landmass::Instance * c6::map::Landmasses::First(int * pIterIdx, bool bRev) {
    /* XP2 assembly
    0x2ceee90: add    rdi,0x8
    0x2ceee94: test   edx,edx
    0x2ceee96: je     2ceee9d
    0x2ceee98: jmp    1e608f0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::EndIndex(int*)@plt>
    0x2ceee9d: jmp    1e0c770 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::BeginIndex(int*)@plt>
    */
    throw "TODO: reconstruct 0x2ceee90";
}
// XP2 pending 0x2ceeeb0
const GameCore::Map::Landmass::Instance * c6::map::Landmasses::Next(int * pIterIdx, bool bRev) const {
    /* XP2 assembly
    0x2ceeeb0: add    rdi,0x8
    0x2ceeeb4: test   edx,edx
    0x2ceeeb6: je     2ceeebd
    0x2ceeeb8: jmp    1fb75c0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::PrevIndex(int*) const@plt>
    0x2ceeebd: jmp    1f2ac10 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    */
    throw "TODO: reconstruct 0x2ceeeb0";
}
// XP2 pending 0x2ceeed0
GameCore::Map::Landmass::Instance * c6::map::Landmasses::Next(int * pIterIdx, bool bRev) {
    /* XP2 assembly
    0x2ceeed0: add    rdi,0x8
    0x2ceeed4: test   edx,edx
    0x2ceeed6: je     2ceeedd
    0x2ceeed8: jmp    1e4d160 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::PrevIndex(int*)@plt>
    0x2ceeedd: jmp    1effed0 <RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>::NextIndex(int*)@plt>
    */
    throw "TODO: reconstruct 0x2ceeed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Instance
// XP2 pending 0x2cefaa0
c6::map::Landmass::Landmass(const GameCore::Map::Landmass::Instance &) {
    /* XP2 assembly
    0x2cefaa0: push   r14
    0x2cefaa2: push   rbx
    0x2cefaa3: push   rax
    0x2cefaa4: mov    r14,rsi
    0x2cefaa7: mov    rbx,rdi
    0x2cefaaa: mov    al,BYTE PTR [r14+0x8]
    0x2cefaae: mov    BYTE PTR [rbx+0x8],al
    0x2cefab1: mov    rax,QWORD PTR [r14]
    0x2cefab4: mov    QWORD PTR [rbx],rax
    0x2cefab7: lea    rdi,[rbx+0xc]
    0x2cefabb: lea    rsi,[r14+0xc]
    0x2cefabf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2cefac4: add    rbx,0x14
    0x2cefac8: add    r14,0x14
    0x2cefacc: mov    rdi,rbx
    0x2cefacf: mov    rsi,r14
    0x2cefad2: add    rsp,0x8
    0x2cefad6: pop    rbx
    0x2cefad7: pop    r14
    0x2cefad9: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x2cefaa0";
}
// XP2 pending 0x2d026c0
c6::map::Landmass::~Landmass() {
    /* XP2 assembly
    0x2d026c0: ret
    */
    throw "TODO: reconstruct 0x2d026c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::CManager
// XP2 pending 0x286e4d0
const char * c6::map::CityManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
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
    throw "TODO: reconstruct 0x286e4d0";
}
// XP2 pending 0x286e520
const char * c6::map::CityManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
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
    throw "TODO: reconstruct 0x286e520";
}
// XP2 pending 0x286e550
const char * c6::map::CityManager::GetOwnerName(const GameCore::District::Instance * pkDistrict) {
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
    throw "TODO: reconstruct 0x286e550";
}
// XP2 pending 0x286e650
const char * c6::map::CityManager::GetName(const GameCore::Player::ComponentID & kID) {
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
    throw "TODO: reconstruct 0x286e650";
}
// XP2 pending 0x286e680
const char * c6::map::CityManager::GetOwnerName(const GameCore::City::Instance * pkCity) {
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
    throw "TODO: reconstruct 0x286e680";
}
// XP2 pending 0x286e6c0
const char * c6::map::CityManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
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
    throw "TODO: reconstruct 0x286e6c0";
}
// XP2 pending 0x286e5d0
const char * c6::map::CityManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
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
    throw "TODO: reconstruct 0x286e5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::CityContainer
// XP2 pending 0x2a415f0
GameCore::Map::CityContainer::CityContainer(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a415f0: mov    QWORD PTR [rdi+0x8],rsi
    0x2a415f4: mov    QWORD PTR [rdi],0x0
    0x2a415fb: ret
    */
    throw "TODO: reconstruct 0x2a415f0";
}
// XP2 pending 0x2a41600
GameCore::Map::CityContainer::~CityContainer() {
    /* XP2 assembly
    0x2a41600: ret
    */
    throw "TODO: reconstruct 0x2a41600";
}
// XP2 pending 0x2a41610
void GameCore::Map::CityContainer::Initialize(uint uiWidth, uint uiHeight) {
    /* XP2 assembly
    0x2a41610: mov    DWORD PTR [rdi],esi
    0x2a41612: mov    DWORD PTR [rdi+0x4],edx
    0x2a41615: ret
    */
    throw "TODO: reconstruct 0x2a41610";
}
// XP2 pending 0x2a41620
void GameCore::Map::CityContainer::Uninitialize() {
    /* XP2 assembly
    0x2a41620: ret
    */
    throw "TODO: reconstruct 0x2a41620";
}
// XP2 pending 0x2a41820
void GameCore::Map::CityContainer::Clear() {
    /* XP2 assembly
    0x2a41820: ret
    */
    throw "TODO: reconstruct 0x2a41820";
}
// XP2 pending 0x2c8a870
GameCore::Player::ComponentID GameCore::Map::CityContainer::GetCity(int iX, int iY) const {
    /* XP2 assembly
    0x2c8a870: push   r15
    0x2c8a872: push   r14
    0x2c8a874: push   rbx
    0x2c8a875: sub    rsp,0x10
    0x2c8a879: mov    r14,rsi
    0x2c8a87c: mov    rbx,rdi
    0x2c8a87f: lea    r15,[rsp+0x8]
    0x2c8a884: mov    rdi,r15
    0x2c8a887: mov    esi,edx
    0x2c8a889: mov    edx,ecx
    0x2c8a88b: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c8a890: mov    rdi,rbx
    0x2c8a893: mov    rsi,r14
    0x2c8a896: mov    rdx,r15
    0x2c8a899: call   1e1a5f0 <GameCore::Map::CityContainer::GetCity(GameCore::PlotCoord const&) const@plt>
    0x2c8a89e: mov    rax,rbx
    0x2c8a8a1: add    rsp,0x10
    0x2c8a8a5: pop    rbx
    0x2c8a8a6: pop    r14
    0x2c8a8a8: pop    r15
    0x2c8a8aa: ret
    */
    throw "TODO: reconstruct 0x2c8a870";
}
// XP2 pending 0x2a41800
void GameCore::Map::CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2a41800: ret
    */
    throw "TODO: reconstruct 0x2a41800";
}
// XP2 pending 0x2a41810
void GameCore::Map::CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2a41810: ret
    */
    throw "TODO: reconstruct 0x2a41810";
}
#endif // XP2 scaffold
