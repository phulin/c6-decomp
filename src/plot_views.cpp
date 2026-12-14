#include "c6/plot_views.hpp"
#include "c6/map_instance.hpp"

#include "c6/builder_operations.hpp"
#include "c6/clan_actions.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::found_city {

// Linux XP2 RVA 0x27bbc20
void Plot::Initialize(plot_yield::Plot& live) {
    SetPlayer(-1);
    live.owner = -1;
    live.wonder = -1;
    SetDistrict(UINT32_MAX);
    district = -1;
    city = false;
    live.district = nullptr;
    working.reset();
    purchased.reset();
    live.city_id = UINT32_MAX;
    yield_effect = 0;
    live.effects = nullptr;
    valid_domains = 0;
}

// Linux XP2 RVA 0x2bc80f0
void Plot::Update(const CityAttributes1& data, plot_yield::Plot& live) {
    // The reflected record contains keys. A new key invalidates a resolved view.
    if (yield_effect != data.yield_effect) live.effects = nullptr;
    if (district_id != data.district || owner != data.player) {
        district = -1;
        city = false;
        live.district = nullptr;
    }
    yield_effect = data.yield_effect;
    SetPlayer(data.player);
    live.owner = data.player;
    live.wonder = data.wonder;
    SetWorkingCity(data.working);
    SetOwningCity(data.owning);
    live.city_id = data.owning;
    SetDistrict(data.district);
    valid_domains = data.valid_domains;
}

// Linux XP2 RVA 0x2004120
Id Plot::GetPlayer() const { return static_cast<std::int8_t>(owner); }

// Linux XP2 RVA 0x27c41c0
void Plot::SetPlayer(Id player) {
    owner = static_cast<std::int8_t>(player);
    if (working) working->owner = owner;
    if (purchased) purchased->owner = owner;
}

// Linux XP2 RVA 0x27f8c40
bool Plot::IsValid() const { return GetPlayer() != -1; }

// Linux XP2 RVA 0x27c41d0
void Plot::SetOwningCity(Hash city_id) {
    if (city_id == UINT32_MAX) purchased.reset();
    else purchased = WorkerCityID{GetPlayer(), city_id};
}

// Linux XP2 RVA 0x2d67050
void Plot::SetWorkingCity(Hash city_id) {
    if (city_id == UINT32_MAX) working.reset();
    else working = WorkerCityID{GetPlayer(), city_id};
}

// Linux XP2 RVA 0x2a42640
void Plot::SetWorkingCity(WorkerCityID key) { SetWorkingCity(key.id); }

// Linux XP2 RVA 0x27c41e0
void Plot::SetDistrict(Hash id) { district_id = id; }

// Linux XP2 RVA 0x21674b0
NotificationTarget Plot::GetDistrict() const {
    return plot_views::DistrictID(GetPlayer(), district_id);
}

// Linux XP2 RVA 0x2bc8340
bool Plot::AreAllDomainsValid(Id mask) const { return (valid_domains & mask) == mask; }

// Linux XP2 RVA 0x2bc83b0
void Plot::SetDomainTypeValid(Id domain, bool enabled) {
    SetDomainValid(movement::Plot::GetDomainMask(domain), enabled);
}

// Linux XP2 RVA 0x2bca7e0
void Plot::InitializeCityAttributes() { attributes = 0; }

// Linux XP2 RVA 0x2bca780
const Plot& World::GetCityAttributes(const Map::Plot& p) const {
    return plot_views::GetAttributes(*this, plots.at(p.index));
}

// Linux XP2 RVA 0x2bca6f0
Id World::GetWorkerCount(const Map::Plot& p) const {
    const auto key = GrowthPlots::GetWorkingCity(GetCityAttributes(p));
    if (key.owner == -1 || key.id == UINT32_MAX) return 0;
    const auto player = players.find(key.owner);
    if (player == players.end()) return 0;
    const auto* city = teleport_operations::FindCity(player->second, key.id);
    return city ? city->citizens.GetPlotWorkers(Geometry(), &p) : 0;
}

// Linux XP2 RVA 0x1fe2400
bool World::IsBeingWorked(const Map::Plot& p) const { return GetWorkerCount(p) > 0; }

} // namespace c6::found_city

namespace c6::plot_yield {

// Linux XP2 RVA 0x1fe23d0
Index Plot::GetOwner() const { return teleport_operations::GetOwningCity(*this).owner; }

// Linux XP2 RVA 0x213d1f0
bool Plot::IsOwned() const { return GetOwner() != -1; }

// Linux XP2 RVA 0x1fe25f0
Index Plot::GetWonderType() const { return wonder; }

// Linux XP2 RVA 0x2bc82a0
bool Plot::IsInternalOnlyDistrict(const Definitions& defs) const {
    return district && defs.districts.at(district->type).internal_only;
}

// Linux XP2 RVA 0x20e35a0
Index Plot::GetTerrainType() const { return terrain; }

// Linux XP2 RVA 0x2422b50
bool Terrain::IsHills() const { return hills; }

// Linux XP2 RVA 0x2bcade0
bool Feature::IsAddsFreshWater() const { return adds_fresh_water; }

// Linux XP2 RVA 0x2bc9a40
bool Plot::IsHills(const Definitions& defs) const {
    const Hash type = GetTerrainType();
    return type < defs.terrains.size() && defs.terrains[type].IsHills();
}

// Linux XP2 RVA 0x2bc9c00
bool Plot::IsCanyon() const { return false; }

// Linux XP2 RVA 0x2bc9ad0
bool Plot::IsAllowImpassableMovement() const { return false; }

// Linux XP2 RVA 0x2bca500
bool Plot::HasSpecialImprovement() const { return false; }

// Linux XP2 RVA 0x2cc9e00
bool Plot::IsFlatlands(const Definitions& defs) const {
    return !IsWater(defs) && !IsHills(defs) && !stats::IsMountain(*this);
}

// Linux XP2 RVA 0x2cc9e30
bool Plot::IsOpenGround(const Definitions& defs) const {
    return !IsHills(defs) && !stats::IsMountain(*this) && !IsCanyon() && !rough_feature;
}

// Linux XP2 RVA 0x2cc9e70
bool Plot::IsRoughGround(const Definitions& defs) const {
    return IsHills(defs) || stats::IsMountain(*this) || IsCanyon() || rough_feature;
}

// Linux XP2 RVA 0x2bca670
bool Plot::IsForcedWorkedState() const {
    if (GetImprovementType() == -1) return false;
    const auto instance = GetImprovement();
    const auto& properties = instance.GetProperties();
    const auto value = properties.find(0xd4c291d2);
    return value != properties.end() && value->second.AsInt() != 0;
}

// Linux XP2 RVA 0x2bc8d70
bool Plot::IsKindOf(Hash type) const { return type == 0; }

// Linux XP2 RVA 0x2dd90f0
void Plot::SetFeatureAsVolatile(bool enabled) { feature_volatile = enabled; }

} // namespace c6::plot_yield

namespace c6::builder {

// Linux XP2 RVA 0x212a1c0
Id Tile::GetResourceCount() const { return resource_count; }

// Linux XP2 RVA 0x2bca600
void Tile::SetResourceCount(Id count) { resource_count = static_cast<std::uint16_t>(count); }

// Linux XP2 RVA 0x2bca610
void Tile::ChangeResourceCount(Id delta) {
    SetResourceCount(Id(Hash(GetResourceCount()) + Hash(delta)));
}

} // namespace c6::builder

namespace c6::harvest {

// Linux XP2 RVA 0x2a43030
Id FeaturePlot::GetFeatureLayoutIndex() const { return layout; }

// Linux XP2 RVA 0x2a43070
void FeaturePlot::SetFeatureLayoutIndex(Id id) { layout = static_cast<std::uint16_t>(id); }

} // namespace c6::harvest

namespace c6::plot_views {

// Linux XP2 RVA 0x2a42500
const found_city::Plot& GetAttributes(const found_city::World& world, const found_city::Plot& tile) {
    static const found_city::Plot empty;
    if (!tile.attributes || tile.attributes >= world.next_attribute ||
        std::ranges::find(world.free_attributes, tile.attributes) != world.free_attributes.end()) return empty;
    return tile;
}

// Linux XP2 RVA 0x2a42580
std::uint16_t AllocateAttributes(found_city::World& world) {
    if (world.free_attributes.empty()) {
        if (world.next_attribute > UINT16_MAX) throw std::length_error("city attribute slots exhausted");
        return static_cast<std::uint16_t>(world.next_attribute++);
    }
    const auto handle = world.free_attributes.front();
    world.free_attributes.erase(world.free_attributes.begin());
    return handle;
}

// Linux XP2 RVA 0x2a42590
void DeallocateAttributes(found_city::World& world, const found_city::Plot& tile) {
    const auto handle = tile.attributes;
    if (!handle || &GetAttributes(world, tile) != &tile) return;
    if (tile.GetPlotYieldEffect()) world.RemovePlotYields(tile.GetPlotYieldEffect());
    // SparseVector::Free inserts before the head or immediately after it.
    auto pos = world.free_attributes.begin();
    if (pos != world.free_attributes.end() && *pos < handle) ++pos;
    world.free_attributes.insert(pos, handle);
}

// Linux XP2 RVA 0x206f2f0
NotificationTarget DistrictID(Id owner, Hash id) {
    return {static_cast<std::int16_t>(owner), 3, id};
}

// Linux XP2 RVA 0x286dc00
const found_city::Record* FindCity(const teleport_operations::World& manager, NotificationTarget key) {
    return key.IsValid() ? manager.GetCity(key.owner, key.id) : nullptr;
}

// Linux XP2 RVA 0x286e0b0
const CaptureDistrict* FindDistrict(const teleport_operations::World& manager, NotificationTarget key) {
    if (!key.IsValid() || !manager.terrain.builder.yields.players.GetValidPlayer(key.owner)) return nullptr;
    return manager.districts.GetDistrict(key.owner, key.id);
}

// Linux XP2 RVA 0x2bc8310
const found_city::Record* GetCity(const teleport_operations::World& manager, NotificationTarget key) {
    return FindCity(manager, key);
}

// Linux XP2 RVA 0x2bc8320
const CaptureDistrict* GetDistrict(const teleport_operations::World& manager, NotificationTarget key) {
    return FindDistrict(manager, key);
}

// Linux XP2 RVA 0x2a4f620
Id GetTerrainClassType(std::span<const Id> by_terrain, Id terrain) {
    return Hash(terrain) < by_terrain.size() ? by_terrain[terrain] : -1;
}

// Linux XP2 RVA 0x2bca9a0
Id Instance::GetTerrainClassType(std::span<const Id> by_terrain) const {
    return plot_views::GetTerrainClassType(by_terrain,
        tile().GetTerrainType());
}

// Linux XP2 RVA 0x2beef70
bool IsRouteBridged(const unit_pillage::Route& route) { return route.movement.bridged; }

// Linux XP2 RVA 0x2d13480
void SetStartingPlot(initialization::StartPositioner& starts, Id index, bool starting) {
    if (starting) starts.starting_plots.insert(index);
    else starts.starting_plots.erase(index);
}

namespace {

const harvest::FeaturePlot& feature_plot(const harvest::World& world, const Map::Plot& p) {
    static const harvest::FeaturePlot empty;
    const auto it = world.feature_plots.find(p.index);
    return it == world.feature_plots.end() ? empty : it->second;
}

} // namespace

// Linux XP2 RVA 0x2a42950
const Layout* GetLayoutIndex(const harvest::World& world, Hash slot) {
    if (!slot || slot > UINT16_MAX) return nullptr;
    const auto it = world.layouts.find(static_cast<std::uint16_t>(slot));
    return it == world.layouts.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a42970
const Layout* GetLayout(const harvest::World& world, Id x, Id y) {
    const auto* p = world.build.yields.map.GetPlot(x, y);
    if (!p) return nullptr;
    const auto slot = feature_plot(world, *p).GetFeatureLayoutIndex();
    return slot ? GetLayoutIndex(world, slot) : nullptr;
}

// Linux XP2 RVA 0x2bca9b0
const Layout* Instance::GetFeatureLayout() const {
    const auto& feature = copy ? copy->feature : feature_plot(terrain.world, plot);
    return GetLayoutIndex(terrain.world, feature.GetFeatureLayoutIndex());
}

// Linux XP2 RVA 0x2bcae60
Feature::Feature(const harvest::World* world, const Map::Plot* plot) : world(world), plot(plot) {}

// Linux XP2 RVA 0x2bca9f0
Feature Instance::GetFeature() const {
    Feature result(&terrain.world, &plot);
    result.copy = copy;
    return result;
}

// Linux XP2 RVA 0x2bcaa10
Feature Instance::EditFeature() {
    auto result = GetFeature();
    result.editable = &terrain.world;
    return result;
}

// Linux XP2 RVA 0x2c8af80
bool Feature::IsValid() const { return plot != nullptr; }

// Linux XP2 RVA 0x293b370
Id Feature::GetType() const {
    return teleport_operations::GetFeatureType(copy ? copy->tile : world->build.yields.plots.at(plot->index));
}

// Linux XP2 RVA 0x293b380
const Layout* Feature::GetLayout() const {
    const auto& feature = copy ? copy->feature : feature_plot(*world, *plot);
    return GetLayoutIndex(*world, feature.GetFeatureLayoutIndex());
}

// Linux XP2 RVA 0x293b3c0
const plot_yield::PropertyMap& Feature::GetProperties() const {
    return (copy ? copy->tile : world->build.yields.plots.at(plot->index)).GetDynamicProperties(0x2f95b305);
}

// Linux XP2 RVA 0x293b420
plot_yield::PropertyMap* Feature::EditProperties() {
    if (!editable) throw std::invalid_argument("feature is read-only");
    return (copy ? copy->tile : editable->build.yields.plots.at(plot->index)).EditDynamicProperties(0x2f95b305);
}

// Linux XP2 RVA 0x293b390
Id Feature::GetDirection() const {
    const auto& properties = GetProperties();
    const auto value = properties.find(0x4344acef);
    if (value != properties.end()) return value->second.AsInt();
    // The terrain builder stores the optional direction on the feature layer.
    return (copy ? copy->feature : feature_plot(*world, *plot)).direction.value_or(-1);
}

// Linux XP2 RVA 0x2bc8c60
Id Instance::GetSerializationVersion() { return 6; }

// Linux XP2 RVA 0x2bc8c70
Map::Plot Instance::Default(terrain::Builder& terrain, Id index, std::span<regions::Instance*> owners) {
    return Initialize(terrain, index, -9999, -9999, owners);
}

// Linux XP2 RVA 0x2bc8cb0
Map::Plot Instance::Initialize(terrain::Builder& terrain, Id index, Id x, Id y,
                               std::span<regions::Instance*> owners) {
    auto& world = terrain.world;
    auto& build = world.build;
    auto& city = build.game.plots.at(index);
    auto& tile = build.tiles.at(index);
    auto& live = build.yields.plots.at(index);
    tile.area = -1;
    city.landmass = -1;
    if (!owners.empty()) owners[index] = nullptr;
    const Map::Plot identity{index, {static_cast<std::int16_t>(x), static_cast<std::int16_t>(y)}};
    // A reset detaches the attribute handle without freeing a sparse slot.
    city.InitializeCityAttributes();
    live = {};
    city.Initialize(live);
    city.terrain = city.continent = city.feature = city.improvement = city.improvement_owner = -1;
    city.water = city.impassable = false;
    world.feature_plots.erase(index);
    tile.SetResourceCount(0);
    tile.directions.reset();
    tile.visibility_count.reset();
    tile.mountain = tile.canyon = tile.coastal_land = false;
    terrain.edges.erase(index);
    build.game.grants.layer_zero_counts.erase(index);
    if (world.routes) {
        world.routes->map.routes.at(index) = {};
        world.routes->route_era.erase(index);
    }
    SetStartingPlot(build.game.grants.game.starts, index, false);
    return identity;
}

// Linux XP2 RVA 0x2a49ca0
Instance::Instance(const Instance& other)
    : terrain(other.terrain), plot(other.plot), regions(other.regions) {
    if (other.copy) {
        copy = std::make_shared<PlotCopy>(*other.copy);
        return;
    }
    const auto i = plot.index;
    auto& build = terrain.world.build;
    const auto& source = build.tiles.at(i);
    const auto& city = build.game.plots.at(i);
    copy = std::make_shared<PlotCopy>();
    const auto area = build.areas.find(source.area);
    if (area != build.areas.end()) copy->area = &*area;
    copy->landmass = other.GetLandmass();
    copy->region = regions.empty() ? nullptr : regions[i];
    copy->tile = other.tile();
    copy->edges = other.edges();
    copy->feature = feature_plot(terrain.world, plot);
    copy->resources = source.resource_count;
    copy->attributes = city.attributes;
    copy->units = initialization::GetUnitCount(build.game.grants, plot);
    copy->improvement_owner = static_cast<std::int8_t>(city.improvement_owner);
    copy->starting = build.game.grants.game.starts.starting_plots.contains(i);
    if (auto* routes = terrain.world.routes) {
        const auto& route = routes->map.routes.at(i);
        copy->route = route.type;
        copy->route_pillaged = route.movement.pillaged;
        copy->bridged = route.movement.bridged;
        if (routes->route_era.contains(i)) copy->route_era = routes->route_era.at(i);
    }
}

const plot_yield::Plot& Instance::tile() const {
    return copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index);
}

// Linux XP2 RVA 0x2bcaad0
const Map& Instance::GetMap() const { return terrain.world.build.yields.map; }

// Linux XP2 RVA 0x2bcaae0
map::Instance& Instance::EditMap() {
    return map::EditInstance(terrain.world.build.game.grants.game);
}

// Linux XP2 RVA 0x2cc9d30
bool Instance::IsAt(Id x, Id y) const { return plot.GetX() == x && plot.GetY() == y; }

// Linux XP2 RVA 0x294af40
bool Instance::IsUnit() const {
    return (copy ? copy->units : initialization::GetUnitCount(terrain.world.build.game.grants, plot)) > 0;
}

// Linux XP2 RVA 0x21d5a10
Id Instance::GetDistrictType() const {
    return terrain.world.build.yields.plots.at(plot.index).GetDistrictType();
}

// Linux XP2 RVA 0x28bdf20
bool Instance::IsDistrict() const { return GetDistrictType() != -1; }

// Linux XP2 RVA 0x2003560
const Area* Instance::GetArea() const {
    if (copy) return copy->area;
    const auto& build = terrain.world.build;
    const auto it = build.areas.find(build.tiles.at(plot.index).area);
    return it == build.areas.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a3ddd0
Area* Instance::GetArea() {
    if (copy) return copy->area;
    auto& build = terrain.world.build;
    const auto it = build.areas.find(build.tiles.at(plot.index).area);
    return it == build.areas.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2bc9820
Id Instance::GetAreaID() const {
    const auto* area = GetArea();
    if (!area) throw std::logic_error("plot requires a resolved area");
    return area->first;
}

// Linux XP2 RVA 0x28bdf40
const Landmass* Instance::GetLandmass() const {
    if (copy) return copy->landmass;
    const auto& game = terrain.world.build.game;
    const auto it = game.landmass_sizes.find(game.plots.at(plot.index).landmass);
    return it == game.landmass_sizes.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2002a50
const regions::Instance* Instance::GetRegion() const {
    if (copy) return copy->region;
    return regions.empty() ? nullptr : regions[plot.index];
}

// Linux XP2 RVA 0x2d06400
regions::Instance* Instance::GetRegion() {
    if (copy) return copy->region;
    return regions.empty() ? nullptr : regions[plot.index];
}

// Linux XP2 RVA 0x2bc9830
bool Instance::IsAdjacentToArea(Id area) const {
    for (Id d = 0; d < 6; ++d) {
        const auto* other = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (other && Instance{terrain, *other}.GetAreaID() == area) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc98a0
bool Instance::SharesAdjacentArea(const Instance& other) const {
    Id previous = -1;
    for (Id d = 0; d < 6; ++d) {
        const auto* neighbor = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (!neighbor) continue;
        const Id id = Instance{terrain, *neighbor}.GetAreaID();
        if (id == previous) continue;
        if (other.IsAdjacentToArea(id)) return true;
        previous = id;
    }
    return false;
}

// Linux XP2 RVA 0x2bca1f0
const Map::Plot* Instance::GetNearestLandPlot(Id distance) const {
    const auto& map = GetMap();
    const auto& rules = terrain.world.build.yields;
    const auto center = plot.GetLocation();
    // XP2 advances to the next distance recursively. Deltas run q first,
    // then r. The distance test uses the wrapped result, center first.
    for (std::int64_t radius = std::max(0, distance);
         radius <= map.GetGridHeight() || radius <= map.GetGridWidth(); ++radius) {
        for (auto q = -radius; q <= radius; ++q) {
            for (auto r = -radius; r <= radius; ++r) {
                const auto* candidate = map.GetPlotFromDelta(center, q, r);
                if (candidate && !rules.plots.at(candidate->index).IsWater(rules.defs) &&
                    map.GetPlotDistance(center.x, center.y, candidate->GetX(), candidate->GetY()) == radius)
                    return candidate;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bca1e0
const Map::Plot* Instance::GetNearestLandPlot() const { return GetNearestLandPlot(0); }

// Linux XP2 RVA 0x2bca1c0
const Area* Instance::GetNearestLandArea() const {
    const auto* p = GetNearestLandPlot();
    return p ? Instance{terrain, *p}.GetArea() : nullptr;
}

// Linux XP2 RVA 0x2bca350
bool Instance::IsAdjacentOwned() const {
    const auto& rules = terrain.world.build.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (p && rules.plots.at(p->index).GetOwner() != -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca3b0
bool Instance::IsAdjacentPlayer(Id player, bool land_only) const {
    const auto& rules = terrain.world.build.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (!p) continue;
        const auto& tile = rules.plots.at(p->index);
        if (tile.GetOwner() == player && (!land_only || !tile.IsWater(rules.defs))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca430
bool Instance::IsAdjacentOwnedByOtherPlayer(Id player) const {
    const auto& rules = terrain.world.build.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (!p) continue;
        const auto& tile = rules.plots.at(p->index);
        if (tile.GetOwner() != -1 && tile.GetOwner() != player) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9b00
bool Instance::IsFreshWater() const {
    const auto& rules = terrain.world.build.yields;
    const auto& tile = this->tile();
    if (tile.IsWater(rules.defs) || tile.impassable || stats::IsMountain(tile)) return false;
    if (IsRiver()) return true;
    for (Id q = -1; q <= 1; ++q) {
        for (Id r = -1; r <= 1; ++r) {
            const auto* p = GetMap().GetPlotFromDeltaWithRangeCheck(plot.GetLocation(), q, r, 1);
            if (!p) continue;
            if (terrain.land.IsLake(*p)) return true;
            const Id type = teleport_operations::GetFeatureType(rules.plots.at(p->index));
            if (type != -1 && rules.defs.features.at(type).IsAddsFreshWater()) return true;
        }
    }
    return false;
}

const terrain::Edges& Instance::edges() const {
    if (copy) return copy->edges;
    static const terrain::Edges empty;
    const auto it = terrain.edges.find(plot.index);
    return it == terrain.edges.end() ? empty : it->second;
}

// Linux XP2 RVA 0x20ded90
bool Instance::IsRiver() const { return edges().river_count > 0; }

// Linux XP2 RVA 0x2c929e0
Id Instance::GetRiverCrossingCount() const { return edges().river_count; }

// Linux XP2 RVA 0x2bc9d30
void Instance::ChangeRiverCrossingCount(Id delta) {
    auto& count = (copy ? copy->edges : terrain.edges[plot.index]).river_count;
    count = static_cast<std::int8_t>(Hash(count) + Hash(delta));
    (copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index)).river = count > 0;
}

// Linux XP2 RVA 0x2bc9e50
Id Instance::GetRiverSWFlowDirection() const { return edges().flow[2]; }

// Linux XP2 RVA 0x2bc9e60
Id Instance::GetRiverEFlowDirection() const { return edges().flow[0]; }

// Linux XP2 RVA 0x2bc9e70
Id Instance::GetRiverSEFlowDirection() const { return edges().flow[1]; }

// Linux XP2 RVA 0x2bcadf0
bool Instance::IsNEOfRiver() const { return edges().rivers & (1 << 3); }

// Linux XP2 RVA 0x2bcae00
bool Instance::IsWOfRiver() const { return edges().rivers & (1 << 1); }

// Linux XP2 RVA 0x2bcae10
bool Instance::IsNWOfRiver() const { return edges().rivers & (1 << 2); }

// Linux XP2 RVA 0x2bcae20
bool Instance::IsNEOfCliff() const { return edges().cliffs & (1 << 3); }

// Linux XP2 RVA 0x2bcae30
bool Instance::IsWOfCliff() const { return edges().cliffs & (1 << 1); }

// Linux XP2 RVA 0x2bcae40
bool Instance::IsNWOfCliff() const { return edges().cliffs & (1 << 2); }

// Linux XP2 RVA 0x2bc9d70
bool Instance::IsRiverCrossingFlowClockwise(Id direction) const {
    switch (direction) {
    case 1: return GetRiverEFlowDirection() == 3;
    case 2: return GetRiverSEFlowDirection() == 4;
    case 3: return GetRiverSWFlowDirection() == 5;
    case 0: case 4: case 5: {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), direction);
        if (!p) return false;
        const Instance neighbor{terrain, *p};
        if (direction == 0) return neighbor.GetRiverSWFlowDirection() == 2;
        if (direction == 4) return neighbor.GetRiverEFlowDirection() == 0;
        return neighbor.GetRiverSEFlowDirection() == 1;
    }
    default: return false;
    }
}

// Linux XP2 RVA 0x2bc9f80
bool Instance::IsRiverConnection(Id direction) const {
    if (Hash(direction) >= 6) return false;
    return edges().IsRiverCrossing((direction + 5) % 6) ||
           edges().IsRiverCrossing((direction + 1) % 6);
}

// Linux XP2 RVA 0x2bca020
void Instance::GetRiverInfo(RiverInfo* out) const {
    if (!out) return;
    out->flow = {edges().flow[0], edges().flow[1], edges().flow[2], -1, -1, -1};
    out->count = edges().river_count;
    out->crossings = edges().river_crossings;
    out->edges = {IsWOfRiver(), IsNWOfRiver(), IsNEOfRiver(), false, false, false};
}

} // namespace c6::plot_views

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Instance
// XP2 pending 0x2a4a020
GameCore::Map::Plot::Instance & c6::plot_views::Instance::operator=(const GameCore::Map::Plot::Instance &) {
    /* XP2 assembly
    0x2a4a020: push   r14
    0x2a4a022: push   rbx
    0x2a4a023: push   rax
    0x2a4a024: mov    r14,rsi
    0x2a4a027: mov    rbx,rdi
    0x2a4a02a: call   1e24e00 <GameCore::Map::Plot::IInstance::operator=(GameCore::Map::Plot::IInstance const&)@plt>
    0x2a4a02f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x2a4a034: movups xmm1,XMMWORD PTR [r14+0x18]
    0x2a4a039: movups xmm2,XMMWORD PTR [r14+0x28]
    0x2a4a03e: movups xmm3,XMMWORD PTR [r14+0x38]
    0x2a4a043: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2a4a047: movups XMMWORD PTR [rbx+0x18],xmm1
    0x2a4a04b: movups XMMWORD PTR [rbx+0x28],xmm2
    0x2a4a04f: movups XMMWORD PTR [rbx+0x38],xmm3
    0x2a4a053: mov    rax,QWORD PTR [r14+0x48]
    0x2a4a057: mov    QWORD PTR [rbx+0x48],rax
    0x2a4a05b: mov    rax,rbx
    0x2a4a05e: add    rsp,0x8
    0x2a4a062: pop    rbx
    0x2a4a063: pop    r14
    0x2a4a065: ret
    */
    throw "TODO: reconstruct 0x2a4a020";
}
// XP2 pending 0x2bc8d20
c6::plot_views::Instance::~Instance() {
    /* XP2 assembly
    0x2bc8d20: push   rbx
    0x2bc8d21: mov    rbx,rdi
    0x2bc8d24: mov    rax,QWORD PTR [rip+0xf4978d]        # 3b124b8 <vtable for GameCore::Map::Plot::Instance+0x30128>
    0x2bc8d2b: add    rax,0x10
    0x2bc8d2f: mov    QWORD PTR [rbx],rax
    0x2bc8d32: mov    rdi,QWORD PTR [rbx+0x20]
    0x2bc8d36: test   rdi,rdi
    0x2bc8d39: je     2bc8d41
    0x2bc8d3b: mov    rax,QWORD PTR [rdi]
    0x2bc8d3e: call   QWORD PTR [rax+0x8]
    0x2bc8d41: mov    rdi,rbx
    0x2bc8d44: pop    rbx
    0x2bc8d45: jmp    1e1b6f0 <GameCore::Map::Plot::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2bc8d20";
}
// XP2 pending 0x2bc8d50
c6::plot_views::Instance::~Instance() {
    /* XP2 assembly
    0x2bc8d50: push   rbx
    0x2bc8d51: mov    rbx,rdi
    0x2bc8d54: call   1fa4b60 <GameCore::Map::Plot::Instance::~Instance()@plt>
    0x2bc8d59: mov    rdi,rbx
    0x2bc8d5c: pop    rbx
    0x2bc8d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bc8d50";
}
// XP2 pending 0x2cc9890
GameCore::Map::Plot::PlotID c6::plot_views::Instance::GetComponentID() const {
    /* XP2 assembly
    0x2cc9890: push   rbx
    0x2cc9891: mov    rbx,rdi
    0x2cc9894: mov    rdi,rsi
    0x2cc9897: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc989c: mov    esi,0xffffffff
    0x2cc98a1: mov    ecx,0x4e
    0x2cc98a6: mov    rdi,rbx
    0x2cc98a9: mov    edx,eax
    0x2cc98ab: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cc98b0: mov    rax,rbx
    0x2cc98b3: pop    rbx
    0x2cc98b4: ret
    */
    throw "TODO: reconstruct 0x2cc9890";
}
// XP2 pending 0x2d66fb0
GameCore::EraTypes c6::plot_views::Instance::GetRouteEra() const {
    /* XP2 assembly
    0x2d66fb0: movsx  eax,BYTE PTR [rdi+0x48]
    0x2d66fb4: ret
    */
    throw "TODO: reconstruct 0x2d66fb0";
}
// XP2 pending 0x2bcaa50
const GameCore::Map::Route::Instance c6::plot_views::Instance::GetRoute() const {
    /* XP2 assembly
    0x2bcaa50: push   rax
    0x2bcaa51: mov    rax,rdi
    0x2bcaa54: mov    rdi,rsp
    0x2bcaa57: mov    rsi,rax
    0x2bcaa5a: call   1e14820 <GameCore::Map::Route::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2bcaa5f: mov    rax,QWORD PTR [rsp]
    0x2bcaa63: pop    rcx
    0x2bcaa64: ret
    */
    throw "TODO: reconstruct 0x2bcaa50";
}
// XP2 pending 0x2bcaa70
GameCore::Map::Route::Instance c6::plot_views::Instance::EditRoute() {
    /* XP2 assembly
    0x2bcaa70: push   rax
    0x2bcaa71: mov    rax,rdi
    0x2bcaa74: mov    rdi,rsp
    0x2bcaa77: mov    rsi,rax
    0x2bcaa7a: call   1e14820 <GameCore::Map::Route::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2bcaa7f: mov    rax,QWORD PTR [rsp]
    0x2bcaa83: pop    rcx
    0x2bcaa84: ret
    */
    throw "TODO: reconstruct 0x2bcaa70";
}
// XP2 pending 0x2bcaa90
int c6::plot_views::Instance::GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2bcaa90: push   rbp
    0x2bcaa91: push   r15
    0x2bcaa93: push   r14
    0x2bcaa95: push   r12
    0x2bcaa97: push   rbx
    0x2bcaa98: mov    r14d,r8d
    0x2bcaa9b: mov    r15d,ecx
    0x2bcaa9e: mov    r12d,edx
    0x2bcaaa1: mov    ebp,esi
    0x2bcaaa3: mov    rbx,rdi
    0x2bcaaa6: call   1e558b0 <GameCore::Rules::Yields::Get()@plt>
    0x2bcaaab: mov    rdi,rax
    0x2bcaaae: mov    rsi,rbx
    0x2bcaab1: mov    edx,ebp
    0x2bcaab3: mov    ecx,r12d
    0x2bcaab6: mov    r8d,r15d
    0x2bcaab9: mov    r9d,r14d
    0x2bcaabc: pop    rbx
    0x2bcaabd: pop    r12
    0x2bcaabf: pop    r14
    0x2bcaac1: pop    r15
    0x2bcaac3: pop    rbp
    0x2bcaac4: jmp    1f93490 <GameCore::Rules::Yields::Instance::GetAdjacencyYield(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes)@plt>
    */
    throw "TODO: reconstruct 0x2bcaa90";
}
// XP2 pending 0x2bc84a0
AutoVariableString c6::plot_views::Instance::toString() const {
    /* XP2 assembly
    0x2bc84a0: push   rbx
    0x2bc84a1: mov    rbx,rdi
    0x2bc84a4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bc84a9: mov    rax,rbx
    0x2bc84ac: pop    rbx
    0x2bc84ad: ret
    */
    throw "TODO: reconstruct 0x2bc84a0";
}
#endif // XP2 scaffold
