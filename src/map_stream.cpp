#include "c6/map_stream.hpp"

#include "c6/builder_operations.hpp"
#include "c6/clan_actions.hpp"
#include "c6/message_stream.hpp"
#include "c6/resource_stream.hpp"
#include "c6/trade_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::map {
namespace wire = message_stream;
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
bool WriteResourceCounts(std::ostream& out, const trade_operations::Resources& table,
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
bool ReadResourceCounts(std::istream& in, const trade_operations::Resources& table, std::span<Id> counts) {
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
std::ostream& Stream::WriteContinent(std::ostream& out, const terrain::Continent& row) const {
    wire::Write(out, Id{1});
    wire::Write(out, row.id);
    WriteContinentType(out, row.type);
    wire::Write(out, row.plots);
    return wire::Write(out, row.fertility);
}

// Linux XP2 RVA 0x2d017b0
std::istream& Stream::ReadContinent(std::istream& in, terrain::Continent& row) const {
    read<Id>(in);
    wire::Read(in, row.id);
    row.type = ReadContinentType(in);
    wire::Read(in, row.plots);
    return wire::Read(in, row.fertility);
}

// Linux XP2 RVA 0x2bc8030
bool Stream::WriteAttributes(std::ostream& out, const found_city::Plot& city,
                             const plot_yield::Plot& live) const {
    wire::Write(out, city.working ? city.working->id : UINT32_MAX);
    wire::Write(out, city.purchased ? city.purchased->id : UINT32_MAX);
    wire::Write(out, city.district_id);
    wire::Write(out, std::int8_t(city.GetPlayer()));
    buildings.Write(out, live.wonder);
    return true;
}

// Linux XP2 RVA 0x2bc8090
bool Stream::ReadAttributes(std::istream& in, found_city::Plot& city, plot_yield::Plot& live, Id) const {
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
    if (prior.id != city.district_id) invalidate_district();
    wire::Read(in, live.owner);
    city.SetPlayer(live.owner);
    if (prior.owner != live.owner) invalidate_district();
    live.wonder = std::int16_t(buildings.Read(in));
    return true;
}

namespace {
// Host TypedVariantMap, option zero. The plot property model supports
// immediate values and nested typed maps. Reject unsupported payloads.
using Properties = plot_yield::PropertyMap;
constexpr Hash typed_map = 0x05000000, wide = 0x80000000;

void write_properties(std::ostream& out, const Properties& entries, unsigned depth = 0) {
    if (depth > 64) throw std::invalid_argument("plot property nesting");
    wire::Write(out, Hash(entries.size()));
    for (const auto& [hash, value] : entries) {
        wire::Write(out, hash);
        wire::Write(out, value.type);
        wire::Write(out, std::uint16_t{0});
        if (value.type == 10 && value.entries) {
            wire::Write(out, typed_map);
            wire::Write(out, 0u);
            write_properties(out, *value.entries, depth + 1);
        } else {
            if (value.entries || (value.flags & ~wide) || value.type == 10)
                throw std::invalid_argument("unsupported plot property");
            wire::Write(out, value.flags);
            wire::Write(out, 0u);
            wire::Write(out, Hash(value.bits));
            if (value.flags & wide) wire::Write(out, Hash(value.bits >> 32));
        }
    }
}

void read_properties(std::istream& in, Properties& entries, unsigned depth = 0) {
    if (depth > 64) throw std::runtime_error("plot property nesting");
    entries.clear();
    const auto header = read<Hash>(in);
    const auto count = header >> 31 ? read<Hash>(in) : header;
    for (Hash i = 0; i < count; ++i) {
        const auto hash = read<Hash>(in);
        if ((header & 0x80000001) == 0x80000001) in.ignore(read<std::uint16_t>(in));
        plot_yield::Property value;
        wire::Read(in, value.type);
        const auto modifiers = read<std::uint16_t>(in);
        wire::Read(in, value.flags);
        const auto width = read<Hash>(in);
        if (modifiers || width) throw std::runtime_error("unsupported plot property header");
        if (value.type == 10 && value.flags == typed_map) {
            value.entries = std::make_shared<Properties>();
            read_properties(in, *value.entries, depth + 1);
        } else {
            if ((value.flags & ~wide) || value.type == 10)
                throw std::runtime_error("unsupported plot property");
            value.bits = read<Hash>(in);
            if (value.flags & wide) value.bits |= std::uint64_t(read<Hash>(in)) << 32;
        }
        entries.insert_or_assign(hash, std::move(value));
    }
}

// The builders keep these keyed values in their own live views. Merge them
// into a temporary map, without creating properties on the source plot.
Properties plot_properties(const plot_yield::Plot& live, const harvest::FeaturePlot& feature,
                           const builder::Tile& tile) {
    Properties result = live.GetDynamicProperties();
    auto group = [&](Hash key) -> Properties& {
        auto& value = result[key];
        if (value.type != 0 && value.type != 10) throw std::invalid_argument("plot property group");
        value.type = 10;
        value.entries = std::make_shared<Properties>(live.GetDynamicProperties(key));
        return *value.entries;
    };
    if (feature.direction) group(0x2f95b305)[0x4344acef].Set(*feature.direction);
    if (tile.directions || tile.visibility_count) {
        auto& improvement = group(plot_yield::improvement_properties);
        if (tile.directions) improvement[plot_yield::directions] = {3, *tile.directions};
        if (tile.visibility_count) improvement[0xd4c291d2].Set(*tile.visibility_count);
    }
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
    const auto& feature = find_or_default(map.resources.feature_plots, index);
    const auto& edges = find_or_default(map.terrain.edges, index);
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
    wire::Write(out, std::int8_t(initialization::GetUnitCount(map.build.game.grants, view.plot)));
    WriteResource(out, {map.build.yields.defs}, live.resource);
    wire::Write(out, tile.resource_count);
    WriteImprovement(out, {map.build}, live.improvement);
    wire::Write(out, std::int8_t(city.improvement_owner));

    const auto* routes = map.GetRouteBuilder();
    const unit_pillage::Route empty;
    const auto& route = routes ? routes->map.routes.at(index) : empty;
    wire::Write(out, route.type);
    wire::Write(out, routes && routes->route_era.contains(index) ? routes->route_era.at(index) : std::int8_t{-1});
    wire::Write(out, live.appeal);
    for (auto flow : edges.flow) wire::Write(out, flow);
    wire::Write(out, edges.river_count);
    wire::Write(out, edges.river_crossings);
    wire::Write(out, edges.cliff_crossings);

    const bool attributes = city.HasCityAttributes();
    const auto flags = bit(live.pillaged, 0) | bit(route.movement.pillaged, 1)
        | bit(route.movement.bridged, 2) | bit(map.game.starts.starting_plots.contains(index), 3)
        | bit(edges.hills, 4) | bit(view.IsNEOfRiver(), 5) | bit(view.IsWOfRiver(), 6)
        | bit(view.IsNWOfRiver(), 7) | bit(view.IsNEOfCliff(), 8) | bit(view.IsWOfCliff(), 9)
        | bit(view.IsNWOfCliff(), 10) | bit(live.rough_feature, 11) | bit(edges.adjacent_to_land, 12)
        | bit(live.impassable, 13) | bit(attributes, 14) | bit(feature.added, 15)
        | bit(live.feature_volatile, 16);
    for (unsigned i = 0; i < 3; ++i) wire::Write(out, std::uint8_t(flags >> (8 * i)));

    const auto properties = plot_properties(live, feature, tile);
    wire::Write(out, Hash(properties.size()));
    if (!properties.empty()) write_properties(out, properties);
    if (attributes) {
        const auto& data = map.build.game.GetCityAttributes(view.plot);
        static const plot_yield::Plot reserved;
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
    map.regions.owners.at(index) = region == -1 ? nullptr : map.EditRegions().Get(region);

    live.terrain = std::int16_t(ReadTerrain(in));
    city.terrain = live.terrain;
    city.water = live.IsWater(map.build.yields.defs);
    live.feature = std::int16_t(ReadFeature(in));
    city.feature = live.feature;
    auto& feature = map.resources.feature_plots[index];
    feature.layout = version >= 2 ? read<std::uint16_t>(in) : 0;
    live.continent = city.continent = ReadContinentType(in);
    map.build.game.grants.layer_zero_counts[index] = read<std::uint8_t>(in);
    live.resource = std::int16_t(ReadResource(in, {map.build.yields.defs}));
    wire::Read(in, tile.resource_count);
    live.improvement = std::int16_t(ReadImprovement(in, {map.build}));
    city.improvement = live.improvement;
    city.improvement_owner = read<std::int8_t>(in);

    auto* routes = map.GetRouteBuilder();
    unit_pillage::Route empty;
    auto& route = routes ? routes->map.routes.at(index) : empty;
    wire::Read(in, route.type);
    route.movement.cost.reset();
    if (routes && Hash(route.type) < routes->definitions.size())
        route.movement.cost = routes->definitions[route.type].movement_cost;
    const auto era = read<std::int8_t>(in);
    if (routes) routes->route_era[index] = era;
    else if (route.type != -1 || era != -1) throw std::logic_error("missing map route builder");
    live.appeal = version >= 4 ? read<std::int16_t>(in) : 0;
    auto& edges = map.terrain.edges[index];
    for (auto& flow : edges.flow) wire::Read(in, flow);
    wire::Read(in, edges.river_count);
    live.river = edges.river_count > 0;
    wire::Read(in, edges.river_crossings);
    wire::Read(in, edges.cliff_crossings);

    Hash flags = read<std::uint16_t>(in);
    if (version >= 5) flags |= Hash(read<std::uint8_t>(in)) << 16;
    auto flag = [flags](unsigned i) { return (flags & (1u << i)) != 0; };
    live.pillaged = flag(0);
    route.movement.pillaged = flag(1);
    route.movement.bridged = flag(2);
    if (!routes && (flag(1) || flag(2))) throw std::logic_error("missing map route flags");
    plot_views::SetStartingPlot(map.game.starts, index, flag(3));
    edges.hills = flag(4);
    // Local edge masks use direction 3 (NE of), 1 (W of) and 2 (NW of).
    edges.rivers = bit(flag(5), 3) | bit(flag(6), 1) | bit(flag(7), 2);
    edges.cliffs = bit(flag(8), 3) | bit(flag(9), 1) | bit(flag(10), 2);
    live.rough_feature = flag(11);
    edges.adjacent_to_land = flag(12);
    city.impassable = live.impassable = flag(13);
    const bool attributes = flag(14);
    feature.added = flag(15);
    live.feature_volatile = flag(16);
    if (version == 3 || version == 4) wire::Read(in, feature.added);
    if (version <= 5) live.feature_volatile = false;

    if (read<Hash>(in)) {
        read_properties(in, live.EditDynamicProperties());
        feature.direction.reset();
        tile.directions.reset();
        tile.visibility_count.reset();
        const auto& improvement = live.GetDynamicProperties(plot_yield::improvement_properties);
        if (auto it = improvement.find(plot_yield::directions); it != improvement.end())
            tile.directions = it->second.AsUnsigned();
        if (auto it = improvement.find(0xd4c291d2); it != improvement.end())
            tile.visibility_count = it->second.AsInt();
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

// Linux XP2 RVA 0x2a47240
std::ostream& Stream::WritePlots(std::ostream& out) const {
    wire::Write(out, plot_views::Instance::GetSerializationVersion());
    wire::Write(out, map.grid.GetPlotCount());
    for (Hash i = 0; i < map.grid.GetPlotCount(); ++i) WritePlot(out, Id(i));
    return out;
}

// Linux XP2 RVA 0x2a472c0
std::istream& Stream::ReadPlots(std::istream& in) const {
    const auto version = read<Id>(in);
    const auto count = read<Hash>(in);
    // The geometry and the parallel gameplay tables were sized by Initialize.
    if (count != map.grid.GetPlotCount()) throw std::runtime_error("map plot count differs from dimensions");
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
    const trade_operations::Resources table{map.build.yields.defs};
    WriteResourceCounts(out, table, map.resources.resource_count);
    WriteResourceCounts(out, table, map.resources.land_resource_count);
    write_section(Section::visibility, map, out);
    write_section(Section::areas, map, out);
    write_section(Section::landmasses, map, out);
    write_section(Section::regions, map, out);
    wire::Write(out, Hash(map.GetContinents().size()));
    for (const auto& row : map.GetContinents()) WriteContinent(out, row);
    write_section(Section::feature_layouts, map, out);
    WritePlots(out);
    write_section(Section::units, map, out);
    return write_section(Section::components, map, out);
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
    wire::Read(in, map.terrain.land_plots);
    wire::Read(in, map.owned_plots);
    wire::Read(in, map.resources.natural_wonders);
    const trade_operations::Resources table{map.build.yields.defs};
    ReadResourceCounts(in, table, map.resources.resource_count);
    ReadResourceCounts(in, table, map.resources.land_resource_count);
    read_section(Section::visibility, map, in);
    read_section(Section::areas, map, in);
    read_section(Section::landmasses, map, in);
    read_section(Section::regions, map, in);
    auto& rows = map.EditContinents();
    rows.clear();
    for (Hash n = read<Hash>(in); n; --n) ReadContinent(in, rows.emplace_back());
    if (version >= 3) read_section(Section::feature_layouts, map, in);
    ReadPlots(in);
    read_section(Section::units, map, in);
    return version < 4 || read_section(Section::components, map, in);
}

// Linux XP2 RVA 0x2a46ff0
std::istream& operator>>(std::istream& in, const Stream& body) {
    body.Read(in);
    return in;
}

} // namespace c6::map
