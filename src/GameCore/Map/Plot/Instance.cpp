#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>
#include <stdexcept>

namespace {
GameCore::Player::ComponentID improvementID(int owner, int index) noexcept {
    return {GameCore::PlayerTypes(owner), static_cast<unsigned>(index), GameCore::Player::ComponentID::IMPROVEMENT};
}
}

GameCore::Player::ComponentID Simulation::CapturePlot::GetImprovementID(std::int32_t index) const noexcept {
    return improvementID(improvement_owner, index);
}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x27bbc20
void CityAttributes::Initialize(Simulation::PlotYield::Plot& live) {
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
void CityAttributes::Update(const Simulation::FoundCity::CityAttributes1& data, Simulation::PlotYield::Plot& live) {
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
Simulation::FoundCity::Id CityAttributes::GetPlayer() const { return static_cast<std::int8_t>(owner); }

// Linux XP2 RVA 0x27c41c0
void CityAttributes::SetPlayer(Simulation::FoundCity::Id player) {
    owner = static_cast<std::int8_t>(player);
    if (working) working->owner = owner;
    if (purchased) purchased->owner = owner;
}

// Linux XP2 RVA 0x27f8c40
bool CityAttributes::IsValid() const { return GetPlayer() != -1; }

// Linux XP2 RVA 0x27c41d0
void CityAttributes::SetOwningCity(Simulation::FoundCity::Hash city_id) {
    if (city_id == UINT32_MAX) purchased.reset();
    else purchased = Simulation::WorkerCityID{GetPlayer(), city_id};
}

// Linux XP2 RVA 0x2d67050
void CityAttributes::SetWorkingCity(Simulation::FoundCity::Hash city_id) {
    if (city_id == UINT32_MAX) working.reset();
    else working = Simulation::WorkerCityID{GetPlayer(), city_id};
}

// Linux XP2 RVA 0x2a42640
void CityAttributes::SetWorkingCity(Simulation::WorkerCityID key) { SetWorkingCity(key.id); }

// Linux XP2 RVA 0x27c41e0
void CityAttributes::SetDistrict(Simulation::FoundCity::Hash id) { district_id = id; }

// Linux XP2 RVA 0x21674b0
GameCore::Player::ComponentID CityAttributes::GetDistrict() const {
    return Simulation::PlotViews::DistrictID(GetPlayer(), district_id);
}

// Linux XP2 RVA 0x2bc8340
bool CityAttributes::AreAllDomainsValid(Simulation::FoundCity::Id mask) const { return (valid_domains & mask) == mask; }

// Linux XP2 RVA 0x2bc83b0
void CityAttributes::SetDomainTypeValid(Simulation::FoundCity::Id domain, bool enabled) {
    SetDomainValid(Simulation::Movement::Plot::GetDomainMask(domain), enabled);
}

// Linux XP2 RVA 0x2bca7e0
void CityAttributes::InitializeCityAttributes() { attributes = 0; }

} // namespace GameCore::Map::Plot

namespace GameCore::City {

// Linux XP2 RVA 0x2bca780
const GameCore::Map::Plot::CityAttributes& Placement::GetCityAttributes(const GameCore::Map::IInstance::Plot& p) const {
    return Simulation::PlotViews::GetAttributes(*this, plots.at(p.index));
}

// Linux XP2 RVA 0x2bca6f0
Simulation::FoundCity::Id Placement::GetWorkerCount(const GameCore::Map::IInstance::Plot& p) const {
    const auto key = Simulation::GrowthPlots::GetWorkingCity(GetCityAttributes(p));
    if (key.owner == -1 || key.id == UINT32_MAX) return 0;
    const auto player = players.find(key.owner);
    if (player == players.end()) return 0;
    const auto* city = Simulation::TeleportOperations::FindCity(player->second, key.id);
    return city ? city->citizens.GetPlotWorkers(Geometry(), &p) : 0;
}

// Linux XP2 RVA 0x1fe2400
bool Placement::IsBeingWorked(const GameCore::Map::IInstance::Plot& p) const { return GetWorkerCount(p) > 0; }

} // namespace GameCore::City

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x1fe23d0
Index Plot::GetOwner() const { return int(TeleportOperations::GetOwningCity(*this).GetOwner()); }

// Linux XP2 RVA 0x213d1f0
bool Plot::IsOwned() const { return GetOwner() != -1; }

// Linux XP2 RVA 0x1fe25f0
Index Plot::GetWonderType() const { return wonder; }

// Linux XP2 RVA 0x2bc82a0
bool Plot::IsInternalOnlyDistrict(const GameCore::AI::ValueManager& defs) const {
    return district && defs.districts.at(district->type).internal_only;
}

// Linux XP2 RVA 0x20e35a0
Index Plot::GetTerrainType() const { return terrain; }

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2422b50
bool Terrain::IsHills() const { return hills; }

// Linux XP2 RVA 0x2bcade0
bool Feature::IsAddsFreshWater() const { return adds_fresh_water; }

} // namespace GameCore::Definition

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2bc9a40
bool Plot::IsHills(const GameCore::AI::ValueManager& defs) const {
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
bool Plot::IsFlatlands(const GameCore::AI::ValueManager& defs) const {
    return !IsWater(defs) && !IsHills(defs) && !Stats::IsMountain(*this);
}

// Linux XP2 RVA 0x2cc9e30
bool Plot::IsOpenGround(const GameCore::AI::ValueManager& defs) const {
    return !IsHills(defs) && !Stats::IsMountain(*this) && !IsCanyon() && !rough_feature;
}

// Linux XP2 RVA 0x2cc9e70
bool Plot::IsRoughGround(const GameCore::AI::ValueManager& defs) const {
    return IsHills(defs) || Stats::IsMountain(*this) || IsCanyon() || rough_feature;
}

// Linux XP2 RVA 0x2bca670
bool Plot::IsForcedWorkedState() const {
    if (GetImprovementType() == -1) return false;
    const auto& properties = GetDynamicProperties(improvement_properties);
    const auto* value = properties.FindVariant(static_cast<Data::VariantKey>(
        GameCore::Map::Improvement::Properties::Types::VisibilityState));
    return value && value->AsInt() != 0;
}

// Linux XP2 RVA 0x2bc8d70
bool Plot::IsKindOf(Hash type) const { return type == 0; }

// Linux XP2 RVA 0x2dd90f0
void Plot::SetFeatureAsVolatile(bool enabled) { feature_volatile = enabled; }

} // namespace Simulation::PlotYield

namespace Simulation::Builder {

// Linux XP2 RVA 0x212a1c0
Id Tile::GetResourceCount() const { return resource_count; }

// Linux XP2 RVA 0x2bca600
void Tile::SetResourceCount(Id count) { resource_count = static_cast<std::uint16_t>(count); }

// Linux XP2 RVA 0x2bca610
void Tile::ChangeResourceCount(Id delta) {
    SetResourceCount(Id(Hash(GetResourceCount()) + Hash(delta)));
}

} // namespace Simulation::Builder

namespace Simulation::Harvest {

// Linux XP2 RVA 0x2a43030
Id FeaturePlot::GetFeatureLayoutIndex() const { return layout; }

// Linux XP2 RVA 0x2a43070
void FeaturePlot::SetFeatureLayoutIndex(Id id) { layout = static_cast<std::uint16_t>(id); }

} // namespace Simulation::Harvest

namespace Simulation::PlotViews {

// Linux XP2 RVA 0x2a42500
const GameCore::Map::Plot::CityAttributes& GetAttributes(const GameCore::City::Placement& world, const GameCore::Map::Plot::CityAttributes& tile) {
    static const GameCore::Map::Plot::CityAttributes empty;
    if (!tile.attributes || tile.attributes >= world.next_attribute ||
        std::ranges::find(world.free_attributes, tile.attributes) != world.free_attributes.end()) return empty;
    return tile;
}

// Linux XP2 RVA 0x2a42580
std::uint16_t AllocateAttributes(GameCore::City::Placement& world) {
    if (world.free_attributes.empty()) {
        if (world.next_attribute > UINT16_MAX) throw std::length_error("city attribute slots exhausted");
        return static_cast<std::uint16_t>(world.next_attribute++);
    }
    const auto handle = world.free_attributes.front();
    world.free_attributes.erase(world.free_attributes.begin());
    return handle;
}

// Linux XP2 RVA 0x2a42590
void DeallocateAttributes(GameCore::City::Placement& world, const GameCore::Map::Plot::CityAttributes& tile) {
    const auto handle = tile.attributes;
    if (!handle || &GetAttributes(world, tile) != &tile) return;
    if (tile.GetPlotYieldEffect()) world.RemovePlotYields(tile.GetPlotYieldEffect());
    // SparseVector::Free inserts before the head or immediately after it.
    auto pos = world.free_attributes.begin();
    if (pos != world.free_attributes.end() && *pos < handle) ++pos;
    world.free_attributes.insert(pos, handle);
}

// Linux XP2 RVA 0x206f2f0
GameCore::Player::ComponentID DistrictID(Id owner, Hash id) {
    return {GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::DISTRICT};
}

const GameCore::City::Instance* FindCity(const TeleportOperations::World& manager, GameCore::Player::ComponentID key) {
    return GameCore::City::CManager::GetCity(key, manager.terrain.builder);
}

// Linux XP2 RVA 0x286e0b0
const CaptureDistrict* FindDistrict(const TeleportOperations::World& manager, GameCore::Player::ComponentID key) {
    if (!key.IsValid() || !manager.terrain.builder.yields.players.GetValidPlayer(int(key.GetOwner()))) return nullptr;
    return manager.districts.GetDistrict(int(key.GetOwner()), key.GetID());
}

// Linux XP2 RVA 0x2bc8310
const GameCore::City::Instance* GetCity(const TeleportOperations::World& manager, GameCore::Player::ComponentID key) {
    return FindCity(manager, key);
}

// Linux XP2 RVA 0x2bc8320
const CaptureDistrict* GetDistrict(const TeleportOperations::World& manager, GameCore::Player::ComponentID key) {
    return FindDistrict(manager, key);
}

// Linux XP2 RVA 0x2a4f620
Id GetTerrainClassType(std::span<const Id> by_terrain, Id terrain) {
    return Hash(terrain) < by_terrain.size() ? by_terrain[terrain] : -1;
}

}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca9a0
Simulation::PlotViews::Id Instance::GetTerrainClassType(std::span<const Simulation::PlotViews::Id> by_terrain) const {
    return Simulation::PlotViews::GetTerrainClassType(by_terrain,
        tile().GetTerrainType());
}

} // namespace GameCore::Map::Plot

namespace Simulation::PlotViews {

// Linux XP2 RVA 0x2beef70
bool IsRouteBridged(const UnitPillage::Route& route) { return route.movement.bridged; }

// Linux XP2 RVA 0x2d13480
void SetStartingPlot(Initialization::StartPositioner& starts, Id index, bool starting) {
    if (starting) starts.starting_plots.insert(index);
    else starts.starting_plots.erase(index);
}

namespace {

const Harvest::FeaturePlot& feature_plot(const Harvest::World& world, const GameCore::Map::IInstance::Plot& p) {
    static const Harvest::FeaturePlot empty;
    const auto it = world.feature_plots.find(p.index);
    return it == world.feature_plots.end() ? empty : it->second;
}

const GameCore::Map::FeatureLayout* feature_layout(const Harvest::World& world, unsigned slot) {
    const auto* parent = world.build.game.grants.game.map_instance;
    if (parent && &parent->GetTerrainBuilder().world == &world)
        return parent->GetFeaturePlots().GetLayoutIndex(slot);
    return slot ? GameCore::Map::FeaturePlots::GetLayout(world.layouts, slot) : nullptr;
}

} // namespace
} // namespace Simulation::PlotViews

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca9b0
const FeatureLayout* Instance::GetFeatureLayout() const {
    const auto& feature = copy ? copy->feature : Simulation::PlotViews::feature_plot(terrain.world, plot);
    return Simulation::PlotViews::feature_layout(terrain.world, feature.GetFeatureLayoutIndex());
}

} // namespace GameCore::Map::Plot

namespace Simulation::PlotViews {

// Linux XP2 RVA 0x2bcae60
Feature::Feature(const Harvest::World* world, const GameCore::Map::IInstance::Plot* plot) : world(world), plot(plot) {}

}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca9f0
Simulation::PlotViews::Feature Instance::GetFeature() const {
    Simulation::PlotViews::Feature result(&terrain.world, &plot);
    result.copy = copy;
    return result;
}

// Linux XP2 RVA 0x2bcaa10
Simulation::PlotViews::Feature Instance::EditFeature() {
    auto result = GetFeature();
    result.editable = &terrain.world;
    return result;
}

} // namespace GameCore::Map::Plot

namespace Simulation::PlotViews {

// Linux XP2 RVA 0x2c8af80
bool Feature::IsValid() const { return plot != nullptr; }

// Linux XP2 RVA 0x293b370
Id Feature::GetType() const {
    return TeleportOperations::GetFeatureType(copy ? copy->tile : world->build.yields.plots.at(plot->index));
}

// Linux XP2 RVA 0x293b380
const GameCore::Map::FeatureLayout* Feature::GetLayout() const {
    const auto& feature = copy ? copy->feature : feature_plot(*world, *plot);
    return feature_layout(*world, feature.GetFeatureLayoutIndex());
}

// Linux XP2 RVA 0x293b3c0
const PlotYield::PropertyMap& Feature::GetProperties() const {
    return (copy ? copy->tile : world->build.yields.plots.at(plot->index)).GetDynamicProperties(0x2f95b305);
}

// Linux XP2 RVA 0x293b420
PlotYield::PropertyMap* Feature::EditProperties() {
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

}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc8c60
Simulation::PlotViews::Id Instance::GetSerializationVersion() { return 6; }

// Linux XP2 RVA 0x2bc8c70
GameCore::Map::IInstance::Plot Instance::Default(GameCore::Map::Terrain::Builder& terrain, Simulation::PlotViews::Id index, std::span<GameCore::Map::Region::Instance*> owners) {
    return Initialize(terrain, index, -9999, -9999, owners);
}

// Linux XP2 RVA 0x2bc8cb0
GameCore::Map::IInstance::Plot Instance::Initialize(GameCore::Map::Terrain::Builder& terrain, Simulation::PlotViews::Id index, Simulation::PlotViews::Id x, Simulation::PlotViews::Id y,
                               std::span<GameCore::Map::Region::Instance*> owners) {
    auto& world = terrain.world;
    auto& build = world.build;
    auto& city = build.game.plots.at(index);
    auto& tile = build.tiles.at(index);
    auto& live = build.yields.plots.at(index);
    tile.area = -1;
    city.landmass = -1;
    if (!owners.empty()) owners[index] = nullptr;
    const GameCore::Map::IInstance::Plot identity{index, {static_cast<std::int16_t>(x), static_cast<std::int16_t>(y)}};
    // A reset detaches the attribute handle without freeing a sparse slot.
    city.InitializeCityAttributes();
    live = {};
    city.Initialize(live);
    city.terrain = city.continent = city.feature = city.improvement = city.improvement_owner = -1;
    city.water = city.impassable = false;
    world.feature_plots.erase(index);
    tile.SetResourceCount(0);
    tile.mountain = tile.canyon = tile.coastal_land = false;
    terrain.edges.erase(index);
    build.game.grants.layer_zero_counts.erase(index);
    if (world.routes) {
        world.routes->map.routes.at(index) = {};
        world.routes->route_era.erase(index);
    }
    Simulation::PlotViews::SetStartingPlot(build.game.grants.game.starts, index, false);
    return identity;
}

// Linux XP2 RVA 0x2a49ca0
Instance::Instance(const Instance& other)
    : terrain(other.terrain), plot(other.plot), regions(other.regions) {
    if (other.copy) {
        copy = std::make_shared<Simulation::PlotViews::PlotCopy>(*other.copy);
        return;
    }
    const auto i = plot.index;
    auto& build = terrain.world.build;
    const auto& source = build.tiles.at(i);
    const auto& city = build.game.plots.at(i);
    copy = std::make_shared<Simulation::PlotViews::PlotCopy>();
    const auto area = build.areas.find(source.area);
    if (area != build.areas.end()) copy->area = &*area;
    copy->landmass = other.GetLandmass();
    copy->region = regions.empty() ? nullptr : regions[i];
    copy->tile = other.tile();
    copy->edges = other.edges();
    copy->feature = Simulation::PlotViews::feature_plot(terrain.world, plot);
    copy->resources = source.resource_count;
    copy->attributes = city.attributes;
    copy->units = Simulation::Initialization::GetUnitCount(build.game.grants, plot);
    copy->improvement_owner = static_cast<std::int8_t>(city.improvement_owner);
    copy->starting = build.game.grants.game.starts.starting_plots.contains(i);
    if (auto* routes = terrain.world.routes) {
        const auto& route = routes->map.routes.at(i);
        copy->route = route.type;
        copy->route_pillaged = route.movement.pillaged;
        copy->bridged = route.movement.bridged;
        copy->route_era = static_cast<std::int8_t>(other.GetRouteEra());
    }
}

const Simulation::PlotYield::Plot& Instance::tile() const {
    return copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index);
}

// Linux XP2 RVA 0x2bcaad0
const GameCore::Map::IInstance& Instance::GetMap() const { return terrain.world.build.yields.map; }

// Linux XP2 RVA 0x2bcaae0
GameCore::Map::Instance& Instance::EditMap() {
    return Simulation::Map::EditInstance(terrain.world.build.game.grants.game);
}

// Linux XP2 RVA 0x2cc9d30
bool Instance::IsAt(Simulation::PlotViews::Id x, Simulation::PlotViews::Id y) const { return plot.GetX() == x && plot.GetY() == y; }

// Linux XP2 RVA 0x294af40
bool Instance::IsUnit() const {
    return (copy ? copy->units : Simulation::Initialization::GetUnitCount(terrain.world.build.game.grants, plot)) > 0;
}

// Linux XP2 RVA 0x21d5a10
Simulation::PlotViews::Id Instance::GetDistrictType() const {
    return terrain.world.build.yields.plots.at(plot.index).GetDistrictType();
}

// Linux XP2 RVA 0x28bdf20
bool Instance::IsDistrict() const { return GetDistrictType() != -1; }

// Linux XP2 RVA 0x2003560
const Simulation::PlotViews::Area* Instance::GetArea() const {
    if (copy) return copy->area;
    const auto& build = terrain.world.build;
    const auto it = build.areas.find(build.tiles.at(plot.index).area);
    return it == build.areas.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a3ddd0
Simulation::PlotViews::Area* Instance::GetArea() {
    if (copy) return copy->area;
    auto& build = terrain.world.build;
    const auto it = build.areas.find(build.tiles.at(plot.index).area);
    return it == build.areas.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2bc9820
Simulation::PlotViews::Id Instance::GetAreaID() const {
    const auto* area = GetArea();
    if (!area) throw std::logic_error("plot requires a resolved area");
    return area->first;
}

// Linux XP2 RVA 0x28bdf40
const Simulation::PlotViews::Landmass* Instance::GetLandmass() const {
    if (copy) return copy->landmass;
    const auto& game = terrain.world.build.game;
    const auto* map = game.grants.game.GetMap();
    return map ? map->GetLandmasses().Get(game.plots.at(plot.index).landmass) : nullptr;
}

// Linux XP2 RVA 0x2002a50
const GameCore::Map::Region::Instance* Instance::GetRegion() const {
    if (copy) return copy->region;
    return regions.empty() ? nullptr : regions[plot.index];
}

// Linux XP2 RVA 0x2d06400
GameCore::Map::Region::Instance* Instance::GetRegion() {
    if (copy) return copy->region;
    return regions.empty() ? nullptr : regions[plot.index];
}

// Linux XP2 RVA 0x2bc9830
bool Instance::IsAdjacentToArea(Simulation::PlotViews::Id area) const {
    for (Simulation::PlotViews::Id d = 0; d < 6; ++d) {
        const auto* other = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (other && Instance{terrain, *other}.GetAreaID() == area) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc98a0
bool Instance::SharesAdjacentArea(const Instance& other) const {
    Simulation::PlotViews::Id previous = -1;
    for (Simulation::PlotViews::Id d = 0; d < 6; ++d) {
        const auto* neighbor = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (!neighbor) continue;
        const Simulation::PlotViews::Id id = Instance{terrain, *neighbor}.GetAreaID();
        if (id == previous) continue;
        if (other.IsAdjacentToArea(id)) return true;
        previous = id;
    }
    return false;
}

// Linux XP2 RVA 0x2bca1f0
const GameCore::Map::IInstance::Plot* Instance::GetNearestLandPlot(Simulation::PlotViews::Id distance) const {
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
const GameCore::Map::IInstance::Plot* Instance::GetNearestLandPlot() const { return GetNearestLandPlot(0); }

// Linux XP2 RVA 0x2bca1c0
const Simulation::PlotViews::Area* Instance::GetNearestLandArea() const {
    const auto* p = GetNearestLandPlot();
    return p ? Instance{terrain, *p}.GetArea() : nullptr;
}

// Linux XP2 RVA 0x2bca350
bool Instance::IsAdjacentOwned() const {
    const auto& rules = terrain.world.build.yields;
    for (Simulation::PlotViews::Id d = 0; d < 6; ++d) {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (p && rules.plots.at(p->index).GetOwner() != -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca3b0
bool Instance::IsAdjacentPlayer(Simulation::PlotViews::Id player, bool land_only) const {
    const auto& rules = terrain.world.build.yields;
    for (Simulation::PlotViews::Id d = 0; d < 6; ++d) {
        const auto* p = GetMap().GetAdjacentPlot(plot.GetLocation(), d);
        if (!p) continue;
        const auto& tile = rules.plots.at(p->index);
        if (tile.GetOwner() == player && (!land_only || !tile.IsWater(rules.defs))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca430
bool Instance::IsAdjacentOwnedByOtherPlayer(Simulation::PlotViews::Id player) const {
    const auto& rules = terrain.world.build.yields;
    for (Simulation::PlotViews::Id d = 0; d < 6; ++d) {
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
    if (tile.IsWater(rules.defs) || tile.impassable || Simulation::Stats::IsMountain(tile)) return false;
    if (IsRiver()) return true;
    for (Simulation::PlotViews::Id q = -1; q <= 1; ++q) {
        for (Simulation::PlotViews::Id r = -1; r <= 1; ++r) {
            const auto* p = GetMap().GetPlotFromDeltaWithRangeCheck(plot.GetLocation(), q, r, 1);
            if (!p) continue;
            if (terrain.land.IsLake(*p)) return true;
            const Simulation::PlotViews::Id type = Simulation::TeleportOperations::GetFeatureType(rules.plots.at(p->index));
            if (type != -1 && rules.defs.features.at(type).IsAddsFreshWater()) return true;
        }
    }
    return false;
}

const Simulation::Terrain::Edges& Instance::edges() const {
    if (copy) return copy->edges;
    static const Simulation::Terrain::Edges empty;
    const auto it = terrain.edges.find(plot.index);
    return it == terrain.edges.end() ? empty : it->second;
}

// Linux XP2 RVA 0x20ded90
bool Instance::IsRiver() const { return edges().river_count > 0; }

// Linux XP2 RVA 0x2c929e0
Simulation::PlotViews::Id Instance::GetRiverCrossingCount() const { return edges().river_count; }

// Linux XP2 RVA 0x2bc9d30
void Instance::ChangeRiverCrossingCount(Simulation::PlotViews::Id delta) {
    auto& count = (copy ? copy->edges : terrain.edges[plot.index]).river_count;
    count = static_cast<std::int8_t>(Simulation::PlotViews::Hash(count) + Simulation::PlotViews::Hash(delta));
    (copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index)).river = count > 0;
}

// Linux XP2 RVA 0x2bc9e50
Simulation::PlotViews::Id Instance::GetRiverSWFlowDirection() const { return edges().flow[2]; }

// Linux XP2 RVA 0x2bc9e60
Simulation::PlotViews::Id Instance::GetRiverEFlowDirection() const { return edges().flow[0]; }

// Linux XP2 RVA 0x2bc9e70
Simulation::PlotViews::Id Instance::GetRiverSEFlowDirection() const { return edges().flow[1]; }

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
bool Instance::IsRiverCrossingFlowClockwise(Simulation::PlotViews::Id direction) const {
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
bool Instance::IsRiverConnection(Simulation::PlotViews::Id direction) const {
    if (Simulation::PlotViews::Hash(direction) >= 6) return false;
    return edges().IsRiverCrossing((direction + 5) % 6) ||
           edges().IsRiverCrossing((direction + 1) % 6);
}

// Linux XP2 RVA 0x2bca020
void Instance::GetRiverInfo(Simulation::PlotViews::RiverInfo* out) const {
    if (!out) return;
    out->flow = {edges().flow[0], edges().flow[1], edges().flow[2], -1, -1, -1};
    out->count = edges().river_count;
    out->crossings = edges().river_crossings;
    out->edges = {IsWOfRiver(), IsNWOfRiver(), IsNEOfRiver(), false, false, false};
}

// XP2 pending 0x2a4a020
GameCore::Map::Plot::Instance & Instance::Assign(const GameCore::Map::Plot::Instance &) {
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
    ::xp2::unimplemented(0x2a4a020);
}

// XP2 pending 0x2bc84a0
AutoVariableString Instance::toString() const {
    /* XP2 assembly
    0x2bc84a0: push   rbx
    0x2bc84a1: mov    rbx,rdi
    0x2bc84a4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bc84a9: mov    rax,rbx
    0x2bc84ac: pop    rbx
    0x2bc84ad: ret
    */
    ::xp2::unimplemented(0x2bc84a0);
}

// XP2 pending 0x2bc8d20
// XP2 pending 0x2bc8d50
void Instance::Destruct() {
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
    /* XP2 assembly
    0x2bc8d50: push   rbx
    0x2bc8d51: mov    rbx,rdi
    0x2bc8d54: call   1fa4b60 <GameCore::Map::Plot::Instance::~Instance()@plt>
    0x2bc8d59: mov    rdi,rbx
    0x2bc8d5c: pop    rbx
    0x2bc8d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bc8d20);
}

const Data::TypedVariantKeyedContainer& Instance::GetDynamicProperties(Properties::Types type) const {
    return tile().GetDynamicProperties(static_cast<Data::VariantKey>(type));
}

Data::TypedVariantKeyedContainer& Instance::EditDynamicProperties(Properties::Types type) {
    auto& owner = copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index);
    auto* group = owner.EditDynamicProperties(static_cast<Data::VariantKey>(type));
    if (!group) throw std::logic_error("plot property group is not a keyed container");
    return *group;
}

// Linux XP2 RVA 0x2bca6d0
const Improvement::Instance Instance::GetImprovement() const {
    return Improvement::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa30
Improvement::Instance Instance::EditImprovement() {
    return Improvement::Instance(this);
}

// Linux XP2 RVA 0x1fe2430
ImprovementTypes Instance::GetImprovementType() const {
    return ImprovementTypes{tile().GetImprovementType()};
}

// Linux XP2 RVA 0x242e6d0
PlayerTypes Instance::GetImprovementOwner() const {
    return PlayerTypes{copy ? copy->improvement_owner :
        terrain.world.build.game.plots.at(plot.index).GetImprovementOwner()};
}

// Linux XP2 RVA 0x26b11b0
GameCore::Player::ComponentID Instance::GetImprovementID() const {
    return improvementID(int(GetImprovementOwner()), plot.index);
}

// Linux XP2 RVA 0x1fe2440
bool Instance::IsImprovementPillaged() const {
    return tile().IsImprovementPillaged();
}

// Linux XP2 RVA 0x2bcaa50
const GameCore::Map::Route::Instance Instance::GetRoute() const {
    return Route::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa70
GameCore::Map::Route::Instance Instance::EditRoute() {
    return Route::Instance(this);
}

// Linux XP2 RVA 0x2bcaa90
Simulation::PlotViews::Id Instance::GetAdjacencyYield(Simulation::PlotViews::Id player, Simulation::PlotViews::Hash city, Simulation::PlotViews::Id district, Simulation::PlotViews::Id yield) const {
    auto& game = terrain.world.build.game.grants.game;
    auto& rules = GameCore::Rules::Manager::Get(Simulation::Components::Game::Edit(game));
    return GameCore::Rules::Yields::Instance::Get(rules)->GetAdjacencyYield(Simulation::Map::Get(game), plot,
        player, city, district, yield);
}

// Linux XP2 RVA 0x2cc9890
GameCore::Map::Plot::PlotID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(-1), Simulation::PlotViews::Hash(plot.GetIndex(GetMap())), GameCore::Player::ComponentID::MAP_PLOT};
}

// Linux XP2 RVA 0x2d66fb0
GameCore::EraTypes Instance::GetRouteEra() const {
    if (copy) return static_cast<EraTypes>(copy->route_era);
    if (const auto* routes = terrain.world.routes) {
        const auto it = routes->route_era.find(plot.index);
        if (it != routes->route_era.end()) return static_cast<EraTypes>(it->second);
    }
    return static_cast<EraTypes>(-1);
}

Instance::Instance(GameCore::Map::Terrain::Builder& builder, const GameCore::Map::IInstance::Plot& tile,
         std::span<GameCore::Map::Region::Instance* const> owners)
    : terrain(builder), plot(tile), regions(owners) {}

const Simulation::PlotYield::PropertyMap& Instance::GetDynamicProperties() const {
    return tile().GetDynamicProperties();
}

Simulation::PlotYield::PropertyMap& Instance::EditDynamicProperties() {
    auto& owner = copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index);
    return owner.EditDynamicProperties();
}

const Simulation::PlotViews::PlotCopy* Instance::CopiedFields() const { return copy.get(); }

} // namespace GameCore::Map::Plot
