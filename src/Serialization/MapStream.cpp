#include "Serialization/Bitfield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/MapStream.hpp"
#include "Serialization/CityStream.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/RecycledStream.hpp"
#include "Serialization/MapResources.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <EASTL/vector.h>
#include <algorithm>
#include <stdexcept>

namespace Simulation::Map {
namespace wire = MessageStream;
namespace {
template<class T>
T read(std::istream& in) {
    T value;
    wire::Read(in, value);
    return value;
}

Hash key(Hash hash) { return hash; }

template<class T>
Hash key(const T& row) { return row.hash; }

template<class Rows>
Id lookup(const Rows& rows, Hash value) {
    if (value < rows.size()) return Id(value);
    if (value == UINT32_MAX) return -1;
    const auto it = std::ranges::find_if(rows, [value](const auto& row) { return value == key(row); });
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

template<class Rows>
Hash encode(const Rows& rows, Hash value) {
    if (value < rows.size()) return key(rows[value]);
    return lookup(rows, value) == -1 ? UINT32_MAX : value;
}
} // namespace

// Linux XP2 RVA 0x2d4f040
void Stream::WriteTerrain(std::ostream& out, Id value) const {
    wire::Write(out, encode(map.build.yields.defs.terrains, value));
}

// Linux XP2 RVA 0x2d4f070
Id Stream::ReadTerrain(std::istream& in) const {
    return lookup(map.build.yields.defs.terrains, read<Hash>(in));
}

// Linux XP2 RVA 0x2d4f120
void Stream::WriteFeature(std::ostream& out, Id value) const {
    wire::Write(out, encode(map.build.yields.defs.features, value));
}

// Linux XP2 RVA 0x2d4f150
Id Stream::ReadFeature(std::istream& in) const {
    return lookup(map.build.yields.defs.features, read<Hash>(in));
}

// Linux XP2 RVA 0x2d4efd0
void Stream::WriteContinentType(std::ostream& out, Id value) const {
    wire::Write(out, encode(continents, value));
}

// Linux XP2 RVA 0x2d4f000
Id Stream::ReadContinentType(std::istream& in) const {
    return lookup(continents, read<Hash>(in));
}

// Linux XP2 RVA 0x2d4ef60
void Stream::WriteSize(std::ostream& out, Hash value) const {
    wire::Write(out, encode(sizes, value));
}

// Linux XP2 RVA 0x2d4ef90
Hash Stream::ReadSize(std::istream& in) const {
    return Hash(lookup(sizes, read<Hash>(in)));
}

// Linux XP2 RVA 0x1fe6a00
bool WriteResourceCounts(std::ostream& out, const TradeOperations::Resources& table,
                         std::span<const Id> counts) {
    const auto& rows = table.definitions.resources;
    if (counts.size() < rows.size()) throw std::invalid_argument("short map resource array");
    wire::Write(out, Hash(rows.size()));
    for (Hash i = 0; i < rows.size(); ++i) {
        wire::Write(out, rows[i].hash);
        wire::Write(out, counts[i]);
    }
    return true;
}

// Linux XP2 RVA 0x1ffc600
bool ReadResourceCounts(std::istream& in, const TradeOperations::Resources& table, std::span<Id> counts) {
    for (Hash n = read<Hash>(in); n; --n) {
        const auto index = lookup(table.definitions.resources, read<Hash>(in));
        if (index < 0) read<Id>(in);
        else {
            if (Hash(index) >= counts.size()) throw std::invalid_argument("short map resource array");
            wire::Read(in, counts[index]);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d01750
std::ostream& Stream::WriteContinent(std::ostream& out, const GameCore::Map::Continent::Instance& row) const {
    wire::Write(out, Id{1});
    wire::Write(out, row.id);
    WriteContinentType(out, static_cast<Id>(row.type));
    wire::Write(out, row.plots);
    return wire::Write(out, row.fertility);
}

// Linux XP2 RVA 0x2d017b0
std::istream& Stream::ReadContinent(std::istream& in, GameCore::Map::Continent::Instance& row) const {
    read<Id>(in);
    wire::Read(in, row.id);
    row.type = GameCore::ContinentTypes{ReadContinentType(in)};
    wire::Read(in, row.plots);
    return wire::Read(in, row.fertility);
}

// Linux XP2 RVA 0x2bc8030
bool Stream::WriteAttributes(std::ostream& out, const GameCore::Map::Plot::CityAttributes& city,
                             const PlotYield::Plot& live) const {
    wire::Write(out, city.working ? city.working->id : UINT32_MAX);
    wire::Write(out, city.purchased ? city.purchased->id : UINT32_MAX);
    wire::Write(out, city.district_id);
    wire::Write(out, std::int8_t(city.GetPlayer()));
    Serialization::WriteIndexToHash(out, live.wonder, buildings);
    return true;
}

// Linux XP2 RVA 0x2bc8090
bool Stream::ReadAttributes(std::istream& in, GameCore::Map::Plot::CityAttributes& city, PlotYield::Plot& live, Id) const {
    city.SetWorkingCity(read<Hash>(in));
    city.SetOwningCity(read<Hash>(in));
    live.city_id = city.purchased ? city.purchased->id : UINT32_MAX;
    const auto prior = city.GetDistrict();
    auto invalidate_district = [&] {
        city.district = -1;
        city.city = false;
        live.district = nullptr;
    };
    city.SetDistrict(read<Hash>(in));
    if (prior.GetID() != city.district_id) invalidate_district();
    wire::Read(in, live.owner);
    city.SetPlayer(live.owner);
    if (int(prior.GetOwner()) != live.owner) invalidate_district();
    live.wonder = std::int16_t(Serialization::ReadHashToIndex(in, buildings));
    return true;
}

namespace {
using Properties = PlotYield::PropertyMap;

// Only the feature direction still lives outside the plot's property map.
Properties plot_properties(const PlotYield::Plot& live, const Harvest::FeaturePlot& feature) {
    Properties result = live.GetDynamicProperties();
    auto group = [&](Hash key) -> Properties& {
        auto& value = result[key];
        if (value.type != 0 && value.type != 10) throw std::invalid_argument("plot property group");
        value.type = 10;
        value.entries = std::make_shared<Properties>(live.GetDynamicProperties(key));
        return *value.entries;
    };
    if (feature.direction) group(0x2f95b305)[0x4344acef].Set(*feature.direction);
    return result;
}

template<class T>
const typename T::mapped_type& find_or_default(const T& table, Id index) {
    static const typename T::mapped_type empty{};
    const auto it = table.find(index);
    return it == table.end() ? empty : it->second;
}

Hash bit(bool value, unsigned position) { return Hash(value) << position; }
} // namespace

// Linux XP2 RVA 0x2bc84d0
bool Stream::WritePlot(std::ostream& out, Id index) const {
    const auto& tile = map.build.tiles.at(index);
    const auto& city = map.build.game.plots.at(index);
    const auto& live = map.build.yields.plots.at(index);
    const auto& feature = find_or_default(map.GetTerrainBuilder().world.feature_plots, index);
    const auto& edges = find_or_default(map.GetTerrainBuilder().edges, index);
    const auto view = map.View(index);
    const auto* area = map.GetAreas().Get(tile.area);
    if (!area) throw std::logic_error("missing plot area");
    wire::Write(out, area->GetID());
    const auto* land = map.GetLandmasses().Get(city.landmass);
    if (!land) throw std::logic_error("missing plot landmass");
    wire::Write(out, land->GetID());
    const auto* region = view.GetRegion();
    wire::Write(out, region ? region->GetID() : UINT32_MAX);
    WriteTerrain(out, live.terrain);
    WriteFeature(out, live.feature);
    wire::Write(out, feature.layout);
    WriteContinentType(out, live.continent);
    wire::Write(out, std::int8_t(Initialization::GetUnitCount(map.build.game.grants, view.plot)));
    WriteResource(out, {map.build.yields.defs}, live.resource);
    wire::Write(out, tile.resource_count);
    WriteImprovement(out, {map.build}, live.improvement);
    wire::Write(out, std::int8_t(city.improvement_owner));

    const auto* routes = map.GetRouteBuilder();
    const UnitPillage::Route empty;
    const auto& route = routes ? routes->map.routes.at(index) : empty;
    wire::Write(out, route.type);
    wire::Write(out, static_cast<std::int8_t>(view.GetRouteEra()));
    wire::Write(out, live.appeal);
    for (auto flow : edges.flow) wire::Write(out, flow);
    wire::Write(out, edges.river_count);
    wire::Write(out, edges.river_crossings);
    wire::Write(out, edges.cliff_crossings);

    const bool attributes = city.HasCityAttributes();
    Serialization::Bitfield<24> flags;
    flags.Add(live.pillaged);
    flags.Add(route.movement.pillaged);
    flags.Add(route.movement.bridged);
    flags.Add(map.game.starts.starting_plots.contains(index));
    flags.Add(edges.hills);
    flags.Add(view.IsNEOfRiver());
    flags.Add(view.IsWOfRiver());
    flags.Add(view.IsNWOfRiver());
    flags.Add(view.IsNEOfCliff());
    flags.Add(view.IsWOfCliff());
    flags.Add(view.IsNWOfCliff());
    flags.Add(live.rough_feature);
    flags.Add(edges.adjacent_to_land);
    flags.Add(live.impassable);
    flags.Add(attributes);
    flags.Add(feature.added);
    flags.Add(live.feature_volatile);
    Serialization::OStream output{out, map.build.yields.defs, {}};
    flags.Write(output);
    if (!out) throw std::runtime_error("plot flag write failed");

    const auto properties = plot_properties(live, feature);
    wire::Write(out, Hash(properties.size()));
    if (!properties.empty()) wire::WriteProperties(out, properties, wire::PropertyKeys::hashes);
    if (attributes) {
        const auto& data = map.build.game.GetCityAttributes(view.plot);
        static const PlotYield::Plot reserved;
        WriteAttributes(out, data, &data == &city ? live : reserved);
    }
    return true;
}

// Linux XP2 RVA 0x2bc84b0
std::ostream& operator<<(std::ostream& out, PlotRecord plot) {
    plot.stream.WritePlot(out, plot.index);
    return out;
}

// Linux XP2 RVA 0x2bc8820
bool Stream::ReadPlot(std::istream& in, Id index, Id version) const {
    auto& tile = map.build.tiles.at(index);
    auto& city = map.build.game.plots.at(index);
    auto& live = map.build.yields.plots.at(index);
    const auto* area = map.GetAreas().Get(read<Id>(in));
    tile.area = area ? area->GetID() : -1;
    const auto* land = map.GetLandmasses().Get(read<Id>(in));
    city.landmass = land ? land->GetID() : -1;
    const auto region = read<Id>(in);
    map.GetRegionBuilder().owners.at(index) = region == -1 ? nullptr : map.EditRegions().Get(region);

    live.terrain = std::int16_t(ReadTerrain(in));
    city.terrain = live.terrain;
    city.water = live.IsWater(map.build.yields.defs);
    live.feature = std::int16_t(ReadFeature(in));
    city.feature = live.feature;
    auto& feature = map.GetTerrainBuilder().world.feature_plots[index];
    feature.layout = version >= 2 ? read<std::uint16_t>(in) : 0;
    live.continent = city.continent = ReadContinentType(in);
    map.build.game.grants.layer_zero_counts[index] = read<std::uint8_t>(in);
    live.resource = std::int16_t(ReadResource(in, {map.build.yields.defs}));
    wire::Read(in, tile.resource_count);
    live.improvement = std::int16_t(ReadImprovement(in, {map.build}));
    city.improvement = live.improvement;
    city.improvement_owner = read<std::int8_t>(in);

    auto* routes = map.GetRouteBuilder();
    UnitPillage::Route empty;
    auto& route = routes ? routes->map.routes.at(index) : empty;
    wire::Read(in, route.type);
    route.movement.cost.reset();
    if (routes && Hash(route.type) < routes->definitions.size())
        route.movement.cost = routes->definitions[route.type]->movement_cost;
    const auto era = read<std::int8_t>(in);
    if (routes) routes->route_era[index] = era;
    else if (route.type != -1 || era != -1) throw std::logic_error("missing map route builder");
    live.appeal = version >= 4 ? read<std::int16_t>(in) : 0;
    auto& edges = map.GetTerrainBuilder().edges[index];
    for (auto& flow : edges.flow) wire::Read(in, flow);
    wire::Read(in, edges.river_count);
    live.river = edges.river_count > 0;
    wire::Read(in, edges.river_crossings);
    wire::Read(in, edges.cliff_crossings);

    Serialization::Bitfield<24> flags;
    Serialization::IStream input{in, map.build.yields.defs, {}};
    flags.Read(input, version >= 5 ? 24 : 16);
    if (!in) throw std::runtime_error("short plot flags");
    live.pillaged = flags.GetNext();
    route.movement.pillaged = flags.GetNext();
    route.movement.bridged = flags.GetNext();
    if (!routes && (route.movement.pillaged || route.movement.bridged))
        throw std::logic_error("missing map route flags");
    PlotViews::SetStartingPlot(map.game.starts, index, flags.GetNext());
    edges.hills = flags.GetNext();
    auto edgeMask = [&] {
        const bool ne = flags.GetNext();
        const bool west = flags.GetNext();
        const bool nw = flags.GetNext();
        return bit(ne, 3) | bit(west, 1) | bit(nw, 2);
    };
    edges.rivers = edgeMask();
    edges.cliffs = edgeMask();
    live.rough_feature = flags.GetNext();
    edges.adjacent_to_land = flags.GetNext();
    city.impassable = live.impassable = flags.GetNext();
    const bool attributes = flags.GetNext();
    feature.added = flags.GetNext();
    live.feature_volatile = flags.GetNext();
    if (version == 3 || version == 4) wire::Read(in, feature.added);
    if (version <= 5) live.feature_volatile = false;

    if (read<Hash>(in)) {
        wire::ReadProperties(in, live.EditDynamicProperties());
        feature.direction.reset();
        const auto& properties = live.GetDynamicProperties(0x2f95b305);
        if (auto it = properties.find(0x4344acef); it != properties.end())
            feature.direction = it->second.AsInt();
    }
    // A load detaches the old sparse handle without running gameplay cleanup.
    city.InitializeCityAttributes();
    city.Initialize(live);
    if (attributes) {
        auto& data = map.build.game.EditCityAttributes(*map.grid.GetPlotUnchecked(index));
        ReadAttributes(in, data, live, version);
    }
    return true;
}

// Linux XP2 RVA 0x2bc8800
std::istream& operator>>(std::istream& in, PlotRecord plot) {
    plot.stream.ReadPlot(in, plot.index, 6);
    return in;
}

}

namespace GameCore::Map {

Simulation::Map::Hash Instance::StoredPlotCount() const {
    return static_cast<Simulation::Map::Hash>(storage().plots_.size());
}

void Instance::ResizePlotStorage(Simulation::Map::Hash count) {
    if (count > INT32_MAX) throw std::length_error("plot index exceeds signed range");
    ownsPlots = true;
    const Simulation::Map::Hash old = StoredPlotCount();
    if (old != count) borrowedPlots.clear();
    storage().plots_.resize(count);
    build.tiles.resize(count);
    build.yields.plots.resize(count);
    build.game.plots.resize(count);
    auto& terrain = GetTerrainBuilder();
    auto& resources = terrain.world;
    auto& regions = GetRegionBuilder();
    regions.owners.resize(count);
    if (resources.routes) resources.routes->map.routes.resize(count);
    if (count < old) {
        auto trim = [count](auto& rows) { rows.erase(rows.lower_bound(Simulation::Map::Id(count)), rows.end()); };
        trim(build.game.grants.layer_zero_counts);
        trim(game.starts.starting_plots);
        trim(terrain.edges);
        trim(resources.feature_plots);
        if (resources.routes) trim(resources.routes->route_era);
    }
    // Vector growth invokes the plot default constructor, not map initialization.
    for (Simulation::Map::Hash i = old; i < count; ++i)
        storage().plots_[i] = GameCore::Map::Plot::Instance::Default(terrain, i, regions.owners);
}

} // namespace GameCore::Map

namespace Simulation::Map {

// Linux XP2 RVA 0x2a47240
std::ostream& Stream::WritePlots(std::ostream& out) const {
    wire::Write(out, GameCore::Map::Plot::Instance::GetSerializationVersion());
    const auto count = map.StoredPlotCount();
    wire::Write(out, count);
    for (Hash i = 0; i < count; ++i) WritePlot(out, Id(i));
    return out;
}

// Linux XP2 RVA 0x2a472c0
std::istream& Stream::ReadPlots(std::istream& in) const {
    const auto version = read<Id>(in);
    const auto count = read<Hash>(in);
    map.ResizePlotStorage(count);
    for (Hash i = 0; i < count; ++i) ReadPlot(in, Id(i), version);
    return in;
}

// Linux XP2 RVA 0x2a46df0
bool Stream::Write(std::ostream& out) const {
    const auto& grid = map.grid;
    wire::Write(out, Id{4});
    wire::Write(out, grid.GetGridWidth());
    wire::Write(out, grid.GetGridHeight());
    wire::Write(out, grid.GetTopLatitude());
    wire::Write(out, grid.GetBottomLatitude());
    wire::Write(out, grid.IsWrapX());
    wire::Write(out, grid.IsWrapY());
    WriteSize(out, grid.GetMapSize());
    wire::Write(out, map.GetLandPlotCount());
    wire::Write(out, map.GetOwnedPlotCount());
    wire::Write(out, map.GetNaturalWonderCount());
    const TradeOperations::Resources table{map.build.yields.defs};
    WriteResourceCounts(out, table, map.GetTerrainBuilder().world.resource_count);
    WriteResourceCounts(out, table, map.GetTerrainBuilder().world.land_resource_count);
    Serialization::OStream geography{out, map.build.yields.defs, {}};
    geography << map.GetPlayerVisibility() << map.GetAreas() << map.GetLandmasses() << map.GetRegions();
    wire::Write(out, Hash(map.GetContinents().size()));
    for (const auto& row : map.GetContinents()) WriteContinent(out, row);
    geography << map.GetFeaturePlots();
    WritePlots(out);
    geography << map.GetUnits();
    geography.map = this;
    return WriteComponents(geography);
}

// Linux XP2 RVA 0x2a46dd0
std::ostream& operator<<(std::ostream& out, const Stream& body) {
    body.Write(out);
    return out;
}

// Linux XP2 RVA 0x2a47010
bool Stream::Read(std::istream& in) const {
    const Id version = read<Id>(in);
    MapParameters params{0, 0, 90, -90, true, false, UINT32_MAX};
    wire::Read(in, params.width);
    wire::Read(in, params.height);
    wire::Read(in, params.top_latitude);
    wire::Read(in, params.bottom_latitude);
    wire::Read(in, params.wrap_x);
    wire::Read(in, params.wrap_y);
    map.Initialize(params);
    if (version == 1) {
        read<Id>(in);
        read<Id>(in);
    }
    map.RestoreMapSize(ReadSize(in));
    wire::Read(in, map.GetTerrainBuilder().land_plots);
    wire::Read(in, map.owned_plots);
    wire::Read(in, map.GetTerrainBuilder().world.natural_wonders);
    const TradeOperations::Resources table{map.build.yields.defs};
    ReadResourceCounts(in, table, map.GetTerrainBuilder().world.resource_count);
    ReadResourceCounts(in, table, map.GetTerrainBuilder().world.land_resource_count);
    Serialization::IStream geography{in, map.build.yields.defs, {}};
    geography >> map.EditPlayerVisibility() >> map.EditAreas() >> map.EditLandmasses() >> map.EditRegions();
    auto& rows = map.EditContinents();
    rows.clear();
    for (Hash n = read<Hash>(in); n; --n) ReadContinent(in, rows.emplace_back());
    if (version >= 3) geography >> map.EditFeaturePlots();
    ReadPlots(in);
    geography >> map.EditUnits();
    geography.map = this;
    return version < 4 || ReadComponents(geography);
}

// Linux XP2 RVA 0x2a46ff0
std::istream& operator>>(std::istream& in, const Stream& body) {
    body.Read(in);
    return in;
}

} // namespace Simulation::Map

namespace Serialization {
namespace {
namespace wire = Simulation::MessageStream;
namespace pool = Simulation::RecycledStream;
using Simulation::Map::Hash;
using Simulation::Map::Id;

template<class T>
T take(std::istream& in) {
    T value;
    wire::Read(in, value);
    return value;
}

void write_vector(std::ostream& out, const auto& values) {
    if (values.size() > UINT32_MAX) throw std::length_error("geography vector too long");
    wire::Write(out, Hash(values.size()));
    for (const auto& value : values) wire::Write(out, value);
}

void read_vector(std::istream& in, auto& values) {
    const auto count = pool::word(in);
    values.clear();
    for (Hash i = 0; i < count; ++i)
        values.push_back(take<typename std::remove_reference_t<decltype(values)>::value_type>(in));
}

// The gameplay tables keep ordered definitions. Missing hashes still consume
// their values and a repeated hash overwrites its earlier count.
void write_counts(std::ostream& out, const auto& rows, auto count) {
    wire::Write(out, Hash(rows.size()));
    for (Hash i = 0; i < rows.size(); ++i) {
        wire::Write(out, rows[i].hash);
        wire::Write(out, count(i));
    }
}

void read_counts(std::istream& in, const auto& rows, std::vector<Id>& values) {
    values.assign(rows.size(), 0);
    for (auto n = pool::word(in); n; --n) {
        const auto hash = pool::word(in);
        const auto value = take<Id>(in);
        const auto it = std::ranges::find_if(rows, [hash](const auto& row) { return row.hash == hash; });
        if (it != rows.end()) values[it - rows.begin()] = value;
    }
}

} // namespace

// Linux XP2 RVA 0x2d03e70
OStream& operator<<(OStream& out, const Simulation::Terrain::Territory& row) {
    const Simulation::CityStream text{{out.map->map.grid}, {}, {}, {}};
    row.Write(out.bytes, {out.definitions, out.map->terrain_classes, text});
    return out;
}

// Linux XP2 RVA 0x2d03fa0
IStream& operator>>(IStream& in, Simulation::Terrain::Territory& row) {
    const Simulation::CityStream text{{in.map->map.grid}, {}, {}, {}};
    row.Read(in.bytes, {in.definitions, in.map->terrain_classes, text});
    return in;
}

namespace {
// All six collections use RecycledIDContainer<T, 8, 16>. The entry key
// precedes each record and is independent of the high word of its ID.
void write_pool(OStream& out, Hash capacity, Hash generation, const std::vector<Hash>& free, auto get) {
    wire::Write(out.bytes, 0x10001u);
    wire::Write(out.bytes, 16u);
    wire::Write(out.bytes, capacity);
    wire::Write(out.bytes, Hash(capacity - free.size()));
    for (Hash i = 0; i < capacity; ++i) {
        if (const auto* row = get(i)) {
            wire::Write(out.bytes, Id(i));
            out << *row;
        }
    }
    wire::Write(out.bytes, generation);
    wire::Write(out.bytes, Hash(free.size()));
    wire::Write(out.bytes, free.empty() ? UINT32_MAX : free.front());
    wire::Write(out.bytes, free.empty() ? UINT32_MAX : free.back());
    for (auto index : free) wire::Write(out.bytes, index);
}

void read_pool(IStream& in, auto reserve, auto add_at, auto size, Hash& generation, auto restore) {
    if (pool::word(in.bytes) != 0x10001 || pool::word(in.bytes) != 16)
        throw std::invalid_argument("unsupported geography pool format");
    const auto capacity = pool::word(in.bytes);
    if (capacity > 65536 || capacity % 8) throw std::invalid_argument("invalid geography capacity");
    reserve(capacity);
    const auto count = pool::word(in.bytes);
    if (count > capacity || count < size()) throw std::invalid_argument("invalid geography count");
    std::vector<bool> used(capacity);
    for (Hash n = 0; n < count; ++n) {
        const auto index = take<Id>(in.bytes);
        if (Hash(index) >= capacity || used[index]) throw std::invalid_argument("invalid geography slot");
        used[index] = true;
        auto& row = *add_at(Hash(index));
        in >> row;
        if constexpr (requires { row.GetID(); }) {
            if ((Hash(row.GetID()) & 0xffff) != Hash(index))
                throw std::invalid_argument("geography ID differs from slot");
        }
    }
    generation = pool::generation(in.bytes);
    restore(pool::links(in.bytes, used, count, size()));
}

template<class T>
void write_slots(OStream& out, const Simulation::Regions::Slots<T>& slots) {
    const auto capacity = slots.capacity;
    std::vector<Hash> free(slots.free.rbegin(), slots.free.rend());
    for (Hash i = slots.entries.size(); i < capacity; ++i) free.push_back(i);
    write_pool(out, capacity, slots.serial, free, [&](Hash index) { return slots.find(index); });
}

template<class T>
void read_slots(IStream& in, Simulation::Regions::Slots<T>& slots, auto clear, auto add) {
    read_pool(in, [&](Hash capacity) {
        if (capacity != slots.capacity) {
            clear();
            slots.capacity = capacity;
        }
        // Materialize fresh slots after any released entries.
        const Hash extent = slots.entries.size();
        slots.entries.resize(capacity);
        slots.free.insert(slots.free.begin(), capacity - extent, 0);
        for (Hash i = extent; i < capacity; ++i) slots.free[capacity - 1 - i] = i;
    }, [&](Hash slot) {
        if (auto* existing = slots.find(slot)) return existing;
        // Use the container's own constructor and world bindings. AddAt does
        // not advance the generation, which follows the records in the stream.
        auto next = std::find(slots.free.rbegin(), slots.free.rend(), slot);
        if (next == slots.free.rend()) throw std::invalid_argument("missing free geography slot");
        std::iter_swap(next, slots.free.rbegin());
        auto* row = add();
        slots.serial -= 0x10000u;
        return row;
    }, [&] { return slots.entries.size() - slots.free.size(); }, slots.serial, [&](const auto& order) {
        slots.free.assign(order.rbegin(), order.rend());
    });
}
} // namespace

// Linux XP2 RVA 0x2cec530
OStream& operator<<(OStream& out, const GameCore::Map::Area::Container& areas) {
    wire::Write(out.bytes, Id{1});
    write_slots(out, areas.slots);
    return out;
}

// Linux XP2 RVA 0x2cec560
IStream& operator>>(IStream& in, GameCore::Map::Area::Container& areas) {
    take<Id>(in.bytes);
    read_slots(in, areas.slots, [&] { areas.Clear(); }, [&] { return areas.Add(); });
    areas.Publish();
    return in;
}

// Linux XP2 RVA 0x2ceeb30
OStream& operator<<(OStream& out, const GameCore::Map::Landmass::Container& lands) {
    wire::Write(out.bytes, Id{1});
    write_slots(out, lands.slots);
    return out;
}

// Linux XP2 RVA 0x2ceeb60
IStream& operator>>(IStream& in, GameCore::Map::Landmass::Container& lands) {
    take<Id>(in.bytes);
    read_slots(in, lands.slots, [&] { lands.Clear(); }, [&] { return lands.Add(); });
    lands.Publish();
    return in;
}

// Linux XP2 RVA 0x2d09830
OStream& operator<<(OStream& out, const GameCore::Map::Region::Container& regions) {
    wire::Write(out.bytes, Id{1});
    const auto& slots = regions.instances;
    write_pool(out, slots.Capacity(), slots.Generation(), slots.FreeIndices(),
               [&](Hash index) { return slots.GetAtIndex(index); });
    write_slots(out, regions.chokepoints);
    return out;
}

// Linux XP2 RVA 0x2d09870
IStream& operator>>(IStream& in, GameCore::Map::Region::Container& regions) {
    take<Id>(in.bytes);
    auto& slots = regions.instances;
    read_pool(in, [&](Hash capacity) {
        if (capacity != slots.Capacity()) {
            slots.Destroy();
            slots.Reserve(capacity);
        }
    }, [&](Hash index) { return slots.AddAt(index); }, [&] { return slots.size(); },
    slots.Generation(), [&](const auto& order) { slots.RestoreFreeIndices(order); });
    read_slots(in, regions.chokepoints, [&] { regions.chokepoints.clear(); }, [&] { return regions.AddChokepoint(); });
    return in;
}

// Linux XP2 RVA 0x2d00dc0
OStream& operator<<(OStream& out, const GameCore::Map::Area::Instance& area) {
    auto& bytes = out.bytes;
    wire::Write(bytes, Id{2});
    wire::Write(bytes, area.id);
    wire::Write(bytes, area.plots);
    wire::Write(bytes, area.coastal);
    wire::Write(bytes, area.coastal_rough);
    wire::Write(bytes, area.owned);
    wire::Write(bytes, area.GetRiverEdgeCount());
    wire::Write(bytes, area.units);
    wire::Write(bytes, area.cities);
    wire::Write(bytes, area.population);
    wire::Write(bytes, area.starts);
    wire::Write(bytes, area.GetTotalNaturalWonders());
    wire::WriteArray(bytes, area.player_units);
    wire::WriteArray(bytes, area.player_cities);
    wire::WriteArray(bytes, area.player_population);
    wire::WriteArray(bytes, area.free_specialists);
    wire::WriteArray(bytes, area.revealed);
    for (const auto& values : area.player_yields)
        write_counts(bytes, out.definitions.yields, [&](Hash i) { return values.at(i); });
    write_counts(bytes, out.definitions.resources, [&](Hash i) { return area.GetResourceCount(i); });
    write_counts(bytes, out.definitions.improvements, [&](Hash i) { return area.GetImprovementCount(i); });
    wire::Write(bytes, area.boundaries.east);
    wire::Write(bytes, area.boundaries.north);
    wire::Write(bytes, area.boundaries.south);
    wire::Write(bytes, area.boundaries.west);
    wire::Write(bytes, area.water);
    wire::Write(bytes, area.mountains);
    wire::Write(bytes, area.canyons);
    return out;
}

// Linux XP2 RVA 0x2d00fb0
IStream& operator>>(IStream& in, GameCore::Map::Area::Instance& area) {
    auto& bytes = in.bytes;
    if (area.terrain) area.Reset();
    else area = GameCore::Map::Area::Instance{};
    const auto version = take<Id>(bytes);
    const auto key = take<Id>(bytes);
    if (key != area.id && !area.local) {
        auto& world = area.terrain->world;
        area.terrain->area_river_edges.erase(area.id);
        world.area_wonders.erase(area.id);
        world.area_resources.erase(area.id);
        world.build.areas.erase(area.id);
    }
    area.id = key;
    wire::Read(bytes, area.plots);
    wire::Read(bytes, area.coastal);
    if (version >= 2) wire::Read(bytes, area.coastal_rough);
    wire::Read(bytes, area.owned);
    wire::Read(bytes, area.river_edges());
    wire::Read(bytes, area.units);
    wire::Read(bytes, area.cities);
    wire::Read(bytes, area.population);
    wire::Read(bytes, area.starts);
    wire::Read(bytes, area.natural_wonders());
    wire::ReadArray(bytes, area.player_units);
    wire::ReadArray(bytes, area.player_cities);
    wire::ReadArray(bytes, area.player_population);
    wire::ReadArray(bytes, area.free_specialists);
    wire::ReadArray(bytes, area.revealed);
    for (auto& values : area.player_yields) read_counts(bytes, in.definitions.yields, values);
    read_counts(bytes, in.definitions.resources, area.resources());
    read_counts(bytes, in.definitions.improvements, area.improvements());
    wire::Read(bytes, area.boundaries.east);
    wire::Read(bytes, area.boundaries.north);
    wire::Read(bytes, area.boundaries.south);
    wire::Read(bytes, area.boundaries.west);
    wire::Read(bytes, area.water);
    wire::Read(bytes, area.mountains);
    wire::Read(bytes, area.canyons);
    return in;
}

// Linux XP2 RVA 0x2d025c0
OStream& operator<<(OStream& out, const GameCore::Map::Landmass::Instance& land) {
    wire::Write(out.bytes, Id{1});
    wire::Write(out.bytes, land.id);
    wire::Write(out.bytes, land.plots);
    wire::Write(out.bytes, land.water);
    wire::Write(out.bytes, land.sum);
    return out;
}

// Linux XP2 RVA 0x2d02620
IStream& operator>>(IStream& in, GameCore::Map::Landmass::Instance& land) {
    take<Id>(in.bytes);
    wire::Read(in.bytes, land.id);
    wire::Read(in.bytes, land.plots);
    wire::Read(in.bytes, land.water);
    wire::Read(in.bytes, land.sum);
    return in;
}

// Linux XP2 RVA 0x2d027d0
OStream& operator<<(OStream& out, const GameCore::Map::Region::Instance& region) {
    wire::Write(out.bytes, Id{1});
    wire::Write(out.bytes, region.id);
    wire::Write(out.bytes, region.plots);
    wire::Write(out.bytes, region.chokepoint);
    wire::Write(out.bytes, region.area);
    write_vector(out.bytes, region.links);
    return out;
}

// Linux XP2 RVA 0x2d02830
IStream& operator>>(IStream& in, GameCore::Map::Region::Instance& region) {
    take<Id>(in.bytes);
    wire::Read(in.bytes, region.id);
    wire::Read(in.bytes, region.plots);
    wire::Read(in.bytes, region.chokepoint);
    wire::Read(in.bytes, region.area);
    read_vector(in.bytes, region.links);
    return in;
}

// Linux XP2 RVA 0x2d028a0
OStream& operator<<(OStream& out, const GameCore::Map::Region::Chokepoint& point) {
    wire::Write(out.bytes, Id{1});
    wire::Write(out.bytes, point.id);
    wire::Write(out.bytes, point.initialized);
    write_vector(out.bytes, point.endpoints);
    write_vector(out.bytes, point.points);
    write_vector(out.bytes, point.regions);
    return out;
}

// Linux XP2 RVA 0x2d02900
IStream& operator>>(IStream& in, GameCore::Map::Region::Chokepoint& point) {
    point.Reset();
    take<Id>(in.bytes);
    wire::Read(in.bytes, point.id);
    wire::Read(in.bytes, point.initialized);
    read_vector(in.bytes, point.endpoints);
    read_vector(in.bytes, point.points);
    read_vector(in.bytes, point.regions);
    return in;
}

// Linux XP2 RVA 0x2a42740
OStream& operator<<(OStream& out, const GameCore::Map::FeatureLayout& layout) {
    wire::Write(out.bytes, layout.m_uiLowestPlot);
    write_vector(out.bytes, layout.m_kPlots);
    return out;
}

// Linux XP2 RVA 0x2a42770
IStream& operator>>(IStream& in, GameCore::Map::FeatureLayout& layout) {
    wire::Read(in.bytes, layout.m_uiLowestPlot);
    read_vector(in.bytes, layout.m_kPlots);
    return in;
}

// Linux XP2 RVA 0x2a427a0
OStream& operator<<(OStream& out, const GameCore::Map::FeaturePlots& plots) {
    plots.Write(out);
    return out;
}

// Linux XP2 RVA 0x2a427f0
IStream& operator>>(IStream& in, GameCore::Map::FeaturePlots& plots) {
    plots.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2a427c0
void FeaturePlots::Write(Serialization::OStream& saveTo) const {
    Simulation::MessageStream::Write(saveTo.bytes, 1);
    const auto& layouts = m_pkParent->GetTerrainBuilder().world.layouts;
    Serialization::write_pool(saveTo, layouts.Capacity(), layouts.Generation(), layouts.FreeIndices(),
                              [&](unsigned i) { return layouts.GetAtIndex(i); });
}

// Linux XP2 RVA 0x2a42810
void FeaturePlots::Read(Serialization::IStream& loadFrom) {
    Serialization::take<int>(loadFrom.bytes);
    auto& layouts = m_pkParent->GetTerrainBuilder().world.layouts;
    Serialization::read_pool(loadFrom, [&](unsigned capacity) {
        if (capacity != layouts.Capacity()) {
            layouts.Destroy();
            layouts.Reserve(capacity);
        }
    }, [&](unsigned index) { return layouts.AddAt(index); },
    [&] { return layouts.size(); }, layouts.Generation(),
    [&](const auto& order) { layouts.RestoreFreeIndices(order); });
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1ea10
bool Container::Write(Serialization::OStream& out) const {
    Simulation::MessageStream::Write(out.bytes, 1);
    const unsigned capacity = (unsigned(next_slot) + 7u) & ~7u;
    std::vector<unsigned> free(recycled.rbegin(), recycled.rend());
    for (unsigned i = next_slot; i < capacity; ++i) free.push_back(i);
    Serialization::write_pool(out, capacity, serial, free, [&](unsigned index) { return Get(index); });
    Serialization::write_vector(out.bytes, by_plot);
    return true;
}

// Linux XP2 RVA 0x2d1e9d0
bool Container::Read(Serialization::IStream& in, unsigned) {
    if (Serialization::take<int>(in.bytes) != 1) throw std::runtime_error("unsupported territory container");
    Serialization::read_pool(in, [&](unsigned capacity) {
        entries.clear();
        next_slot = capacity;
        recycled.clear();
    }, [&](unsigned slot) { return &entries.try_emplace(slot).first->second; },
    [&] { return entries.size(); }, serial,
    [&](const auto& free) { recycled.assign(free.rbegin(), free.rend()); });
    Serialization::read_vector(in.bytes, by_plot);
    return true;
}

} // namespace GameCore::Map::Territory
