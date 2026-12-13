#include "c6/terrain.hpp"
#include "c6/city_stream.hpp"
#include "c6/message_stream.hpp"
#include "c6/player_events.hpp"
#include "c6/climate.hpp"
#include "c6/map_generation.hpp"
#include "c6/map_instance.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <utility>

// Linux XP2 RVA 0x293b3e0
void c6::harvest::FeaturePlot::SetDirection(Id value) {
    if (value == -1) direction.reset();
    else direction = value;
}

namespace c6::terrain {

// Linux XP2 RVA 0x2defea0
Manager::Manager(climate::Manager& handler, const Map* map)
    : lowlands(handler), parent(map ? map : handler.map ? &handler.map->map : nullptr) {}

// Linux XP2 RVA 0x2bd7ac0
void Manager::ClearCoastalFlooding(const found_city::Record* city) {
    EditCoastalLowlands().ClearCoastalFlooding(city);
}

// Linux XP2 RVA 0x2deda20
const Manager& Manager::Get(const initialization::Initializer& game) {
    return *map::Get(game).terrain_manager;
}

// Linux XP2 RVA 0x2deda80
Manager& Manager::Edit(initialization::Initializer& game) {
    return *map::EditInstance(game).terrain_manager;
}

namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

template<class Match>
bool in_range(const Map& map, const Plot& origin, Id radius, Match match, bool strict = false) {
    for (Id dr = -radius; dr <= radius; ++dr) {
        for (Id dq = -radius; dq <= radius; ++dq) {
            const auto* p = map.GetPlotFromDelta(origin.location, dq, dr);
            if (!p || !match(*p)) continue;
            const Id distance = map.GetPlotDistance(origin.index, p->index);
            if (strict ? distance < radius : distance <= radius) return true;
        }
    }
    return false;
}

bool contains(const std::vector<Id>& rows, Id type) {
    return type != -1 && std::ranges::find(rows, type) != rows.end();
}

} // namespace

// Linux XP2 RVA 0x21d5420
const climate::Manager& Manager::GetCoastalLowlands() const {
    return lowlands;
}

// Linux XP2 RVA 0x285fc60
climate::Manager& Manager::EditCoastalLowlands() {
    return lowlands;
}

// Linux XP2 RVA 0x2974540
void Manager::FloodCoast(Id type, Id event) {
    EditCoastalLowlands().FloodCoast(type, event);
}

// Linux XP2 RVA 0x2974560
void Manager::SubmergeCoast(Id type, Id event) {
    EditCoastalLowlands().SubmergeCoast(type, event);
}

// Linux XP2 RVA 0x1fe8220
Id TerritoryStream::FeatureHashToIndex(Hash key) const {
    if (key < defs.features.size()) return Id(key);
    const auto it = std::ranges::find(defs.features, key, &plot_yield::Feature::hash);
    return it == defs.features.end() ? -1 : Id(it - defs.features.begin());
}

// Linux XP2 RVA 0x2126370
bool TerritoryStream::WriteFeatureCounts(std::ostream& out, std::span<const Id> counts) const {
    if (counts.size() < defs.features.size()) throw std::invalid_argument("short territory feature array");
    message_stream::Write(out, Hash(defs.features.size()));
    for (Hash i = 0; i < defs.features.size(); ++i) {
        message_stream::Write(out, defs.features[i].hash);
        message_stream::Write(out, counts[i]);
    }
    return true;
}

// Linux XP2 RVA 0x2129a70
bool TerritoryStream::ReadFeatureCounts(std::istream& in, std::span<Id> counts) const {
    Hash size;
    message_stream::Read(in, size);
    for (Hash i = 0; i < size; ++i) {
        Hash key;
        message_stream::Read(in, key);
        const Id index = FeatureHashToIndex(key);
        if (index >= 0 && Hash(index) >= counts.size()) throw std::invalid_argument("short territory feature array");
        Id discard;
        message_stream::Read(in, index < 0 ? discard : counts[index]);
    }
    return true;
}

// Linux XP2 RVA 0x2d511a0
Id TerritoryStream::ClassHashToIndex(Hash key) const {
    if (key < classes.size()) return Id(key);
    const auto it = std::ranges::find(classes, key);
    return it == classes.end() ? -1 : Id(it - classes.begin());
}

// Linux XP2 RVA 0x2d51820
Hash TerritoryStream::ClassIndexToHash(Hash value) const {
    if (value < classes.size()) return classes[value];
    return ClassHashToIndex(value) < 0 ? UINT32_MAX : value;
}

// Linux XP2 RVA 0x2d51170
void TerritoryStream::WriteIndexToHash(std::ostream& out, Hash value) const {
    message_stream::Write(out, ClassIndexToHash(value));
}

// Linux XP2 RVA 0x2d4f0b0
std::ostream& TerritoryStream::WriteClass(std::ostream& out, TerrainClass type) const {
    WriteIndexToHash(out, Hash(type));
    return out;
}

// Linux XP2 RVA 0x2d4f0e0
std::istream& TerritoryStream::ReadClass(std::istream& in, TerrainClass& type) const {
    Hash key;
    message_stream::Read(in, key);
    type = TerrainClass(ClassHashToIndex(key));
    return in;
}

// Linux XP2 RVA 0x2d03e90
bool Territory::Write(std::ostream& out, const TerritoryStream& stream) const {
    message_stream::Write(out, Id{2});
    message_stream::Write(out, id);
    stream.WriteClass(out, primary);
    for (Id count : {plots, coastal, coastal_rough, river_edges, natural_wonders, total_features})
        message_stream::Write(out, count);
    message_stream::Write(out, lake);
    message_stream::Write(out, sea);
    for (Id edge : {boundaries.east, boundaries.north, boundaries.south, boundaries.west})
        message_stream::Write(out, edge);
    message_stream::Write(out, sum);
    stream.WriteFeatureCounts(out, feature_counts);
    stream.text.Write(out, name);
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Territory::Read(std::istream& in, const TerritoryStream& stream) {
    Reset(stream.defs);
    Id version;
    message_stream::Read(in, version);
    if (version != 2) throw std::runtime_error("unsupported territory version");
    message_stream::Read(in, id);
    stream.ReadClass(in, primary);
    message_stream::Read(in, plots);
    message_stream::Read(in, coastal);
    message_stream::Read(in, coastal_rough);
    message_stream::Read(in, river_edges);
    message_stream::Read(in, natural_wonders);
    message_stream::Read(in, total_features);
    message_stream::Read(in, lake);
    message_stream::Read(in, sea);
    message_stream::Read(in, boundaries.east);
    message_stream::Read(in, boundaries.north);
    message_stream::Read(in, boundaries.south);
    message_stream::Read(in, boundaries.west);
    message_stream::Read(in, sum);
    stream.ReadFeatureCounts(in, feature_counts);
    stream.text.Read(in, name);
    centroid = plots ? PlotCoord{sum.x / plots, sum.y / plots} : PlotCoord{-1, -1};
    return true;
}

// Linux XP2 RVA 0x2d04540
TerritoryBoundaries::TerritoryBoundaries() : north(-1), south(-1), east(-1), west(-1) {}

// Linux XP2 RVA 0x2d04130
Territory::Territory() = default;

// Linux XP2 RVA 0x2d1f470
Territory::Territory(const Territory&) = default;

// Linux XP2 RVA 0x2d04190
Territory::~Territory() = default;

// Linux XP2 RVA 0x2d041b0
void Territory::Initialize(std::uint32_t value, TerrainClass type, const plot_yield::Definitions& defs) {
    Reset(defs);
    id = Id(value);
    primary = type;
    sum = {0, 0};
    centroid = {-1, -1};
    feature_counts.assign(defs.features.size(), 0);
}

// Linux XP2 RVA 0x2d04210
void Territory::Reset(const plot_yield::Definitions& defs) {
    primary = TerrainClass::none;
    plots = coastal = coastal_rough = river_edges = natural_wonders = total_features = 0;
    lake = sea = false;
    boundaries.north = boundaries.south = boundaries.east = boundaries.west = 0;
    name = {};
    feature_counts.clear();
    feature_counts.assign(defs.features.size(), 0);
}

// Linux XP2 RVA 0x2d04280
void Territory::Uninitialize(const plot_yield::Definitions& defs) { Reset(defs); }

// Linux XP2 RVA 0x2d04290
void Territory::ChangeCentroid(const PlotCoord& delta) {
    sum += delta;
    if (plots > 0) centroid = {sum.x / plots, sum.y / plots};
}

// Linux XP2 RVA 0x2ccf780
const PlotCoord& Territory::GetCentroid() const { return centroid; }

// Linux XP2 RVA 0x2d042c0
void Territory::ChangePlotCount(Id delta) {
    plots = add(plots, delta);
    centroid = plots > 0 ? PlotCoord{sum.x / plots, sum.y / plots} : PlotCoord{-1, -1};
}

// Linux XP2 RVA 0x2d042f0
void Territory::ChangeCoastalPlotCount(Id delta) { coastal = add(coastal, delta); }

// Linux XP2 RVA 0x2d04300
void Territory::ChangeCoastalHillMountainCount(Id delta) { coastal_rough = add(coastal_rough, delta); }

// Linux XP2 RVA 0x2ccf720
Id Territory::GetRiverEdgeCount() const { return river_edges; }

// Linux XP2 RVA 0x2d04310
void Territory::ChangeRiverEdgeCount(Id delta) { river_edges = add(river_edges, delta); }

// Linux XP2 RVA 0x2ccf730
Id Territory::GetTotalNaturalWonders() const { return natural_wonders; }

// Linux XP2 RVA 0x2d04320
void Territory::ChangeNaturalWonderCount(Id delta) { natural_wonders = add(natural_wonders, delta); }

// Linux XP2 RVA 0x2d04330
Id Territory::GetFeatureCount(Id feature) const {
    return Hash(feature) < feature_counts.size() ? feature_counts[feature] : 0;
}

// Linux XP2 RVA 0x2ccf760
Id Territory::GetTotalFeatures() const { return total_features; }

// Linux XP2 RVA 0x2d04370
void Territory::ChangeFeatureCount(Id feature, Id delta) {
    if (Hash(feature) >= feature_counts.size()) return;
    feature_counts[feature] = add(feature_counts[feature], delta);
    total_features = add(total_features, delta);
}

// Linux XP2 RVA 0x2d043c0
void Territory::SetIsLake(bool value) { lake = value; }

// Linux XP2 RVA 0x2d043e0
void Territory::SetIsSea(bool value) { sea = value; }

// Linux XP2 RVA 0x2ccf770
const TerritoryBoundaries& Territory::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d04400
void Territory::SetBoundaries(const TerritoryBoundaries& value) { boundaries = value; }

// Linux XP2 RVA 0x2d04410
void Territory::GetTopAndBottomLatitudes(const Map& map, Id* top, Id* bottom) const {
    const auto height = map.GetGridHeight();
    const bool vertical = !map.IsWrapX() && map.IsWrapY();
    const Id high = Id(Hash(vertical ? boundaries.east : boundaries.north) * 100u) / height;
    const Id low = Id(Hash(vertical ? boundaries.west : boundaries.south) * 100u) / height;
    const Id upper = map.GetTopLatitude();
    const Id lower = map.GetBottomLatitude();
    const auto latitude = [&](Id percent) {
        const Id value = add(lower, Id(Hash(percent) * Hash(upper - lower)) / 100);
        return value < 0 ? Id(0u - Hash(value)) : value;
    };
    const Id low_latitude = latitude(low);
    if (top) *top = latitude(high);
    if (bottom) *bottom = low_latitude;
}

// Linux XP2 RVA 0x2d044f0
Id Territory::GetMaxLatitude(const Map& map) const {
    Id top, bottom;
    GetTopAndBottomLatitudes(map, &top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d04510
Id Territory::GetMinLatitude(const Map& map) const {
    Id top, bottom;
    GetTopAndBottomLatitudes(map, &top, &bottom);
    return std::min(top, bottom);
}

// Linux XP2 RVA 0x2ccf6f0
Id Territory::GetID() const { return id; }

// Linux XP2 RVA 0x2ccf700
TerrainClass Territory::GetPrimaryTerrainClass() const { return primary; }

// Linux XP2 RVA 0x2ccf710
Id Territory::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2ccf740
bool Territory::IsLake() const { return lake; }

// Linux XP2 RVA 0x2ccf750
bool Territory::IsSea() const { return sea; }

// Linux XP2 RVA 0x2bf1f60
const std::string& Territory::GetName() const { return name.key; }

// Linux XP2 RVA 0x2d04530
void Territory::SetName(const std::string& value) { name = SavedText{value}; }

// Linux XP2 RVA 0x2d1e380
Territories::Territories(const Map& grid) : map(grid) {}

// Linux XP2 RVA 0x2d1e1f0
const Territories& Territories::Get(const map::Instance* parent) { return parent->territories; }

// Linux XP2 RVA 0x2d1e210
const Territories& Territories::Get(const map::Instance& parent) { return parent.territories; }

// Linux XP2 RVA 0x2d1e250
Territories& Territories::Edit(map::Instance* parent) { return parent->territories; }

// Linux XP2 RVA 0x2d1e270
Territories& Territories::Edit(map::Instance& parent) { return parent.territories; }

// Linux XP2 RVA 0x2ccef60
Id Territories::GetCount() const { return Id(entries.size()); }

// Linux XP2 RVA 0x2d1e430
Id Territories::GetLandCount() const {
    Id count = 0;
    for (const auto& [slot, t] : entries)
        count += t.GetPrimaryTerrainClass() != TerrainClass::water;
    return count;
}

// Linux XP2 RVA 0x2d1e4e0
Id Territories::GetCountOfSize(Id minimum, bool land_only) const {
    Id count = 0;
    for (const auto& [slot, t] : entries)
        if (t.GetPlotCount() >= minimum && (!land_only || t.GetPrimaryTerrainClass() != TerrainClass::water))
            ++count;
    return count;
}

// Linux XP2 RVA 0x2d1e5c0
const Territory* Territories::Get(Id id) const { return Find(id); }

// Linux XP2 RVA 0x2d1e5d0
Territory* Territories::Get(Id id) { return const_cast<Territory*>(Find(id)); }

// Linux XP2 RVA 0x2d1e5e0
Territory* Territories::Add() {
    Id slot;
    if (recycled.empty()) {
        while (next_slot <= UINT16_MAX && entries.contains(next_slot)) ++next_slot;
        if (next_slot > UINT16_MAX) throw std::overflow_error("territory slots exhausted");
        slot = next_slot++;
    } else {
        slot = recycled.back();
        recycled.pop_back();
    }
    auto& t = entries.try_emplace(slot).first->second;
    serial += 0x10000u;
    t.id = Id(serial | Hash(slot));
    return &t;
}

// Linux XP2 RVA 0x2d1e610
void Territories::Remove(Id id) {
    const auto slot = std::uint16_t(id);
    if (entries.erase(slot)) recycled.push_back(slot);
}

// Linux XP2 RVA 0x2d1ea50
const Territory* Territories::GetAtPlot(Id plot) const {
    if (Hash(plot) >= by_plot.size() || by_plot[plot] == -1) return nullptr;
    return Find(by_plot[plot]);
}

// Linux XP2 RVA 0x2d1eaa0
const Territory* Territories::GetAtPlot(PlotCoord p) const {
    return GetAtPlot(GetParent().GetPlotIndex(p));
}

// Linux XP2 RVA 0x2d1e620
const Territory* Territories::First(Id& cursor, bool reverse) const {
    const auto last = entries.empty() ? 0 : Id(entries.rbegin()->first);
    cursor = reverse ? std::max(last, next_slot - 1) : 0;
    return Next(cursor, reverse);
}

// Linux XP2 RVA 0x2d1e640
Territory* Territories::First(Id& cursor, bool reverse) {
    return const_cast<Territory*>(std::as_const(*this).First(cursor, reverse));
}

// Linux XP2 RVA 0x2d1e660
const Territory* Territories::Next(Id& cursor, bool reverse) const {
    const auto last = std::max(entries.empty() ? 0 : Id(entries.rbegin()->first), next_slot - 1);
    while (reverse ? cursor >= 0 : cursor <= last) {
        const Id slot = cursor;
        cursor += reverse ? -1 : 1;
        if (const auto* t = Find(slot)) return t;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d1e680
Territory* Territories::Next(Id& cursor, bool reverse) {
    return const_cast<Territory*>(std::as_const(*this).Next(cursor, reverse));
}

// Linux XP2 RVA 0x2d1e6a0
const Territory* Territories::FindLargest(bool water) const {
    const Territory* largest = nullptr;
    Id size = 0;
    for (const auto& [slot, t] : entries) {
        if ((t.GetPrimaryTerrainClass() == TerrainClass::water) != water) continue;
        if (t.GetPlotCount() > size) {
            size = t.GetPlotCount();
            largest = &t;
        }
    }
    return largest;
}

// Linux XP2 RVA 0x2d1e770
Id Territories::GetSizeNthSmallest(Id n, bool must_be_land) {
    if (n <= 0 || n > GetCount()) return -1;
    // XP2 keeps water when the flag is set and compares sizes with signed greater-than.
    std::vector<Id> sizes;
    sizes.reserve(entries.size());
    for (const auto& [slot, t] : entries)
        if (!must_be_land || t.GetPrimaryTerrainClass() == TerrainClass::water)
            sizes.push_back(t.GetPlotCount());
    if (n > Id(sizes.size())) return -1;
    std::ranges::sort(sizes, std::greater{});
    return sizes[n - 1];
}

// Linux XP2 RVA 0x2d1e8f0
void Territories::Initialize() {
    by_plot.assign(map.GetPlotCount(), -1);
}

// Linux XP2 RVA 0x2d1e940
void Territories::Uninitialize() {
    entries.clear();
    recycled.clear();
    serial = next_slot = 0;
    by_plot.clear();
}

// Linux XP2 RVA 0x2d1e970
void Territories::Reset() {
    by_plot.assign(map.GetPlotCount(), -1);
    entries.clear();
    recycled.clear();
    serial = next_slot = 0;
}

// Linux XP2 RVA 0x2d1fee0
const Map& Territories::GetParent() const { return map; }

// Linux XP2 RVA 0x2d1f500
const Territory* Territories::Find(Id id) const {
    if (id == -1) return nullptr;
    const auto it = entries.find(std::uint16_t(id));
    return it == entries.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2d1ead0
Territory* Territories::EditAtPlot(Id plot) {
    if (Hash(plot) >= by_plot.size() || by_plot[plot] == -1) return nullptr;
    return Get(by_plot[plot]);
}

// Linux XP2 RVA 0x2d1eb20
Territory* Territories::EditAtPlot(PlotCoord location) {
    return EditAtPlot(GetParent().GetPlotIndex(location));
}

// Linux XP2 RVA 0x2d1eb50
void Territories::SetAtPlot(Id plot, const Territory& territory) {
    if (Hash(plot) < by_plot.size()) by_plot[plot] = territory.GetID();
}

// Linux XP2 RVA 0x2d1eb90
void Territories::SetAtPlot(PlotCoord location, const Territory& territory) {
    SetAtPlot(GetParent().GetPlotIndex(location), territory);
}

// Linux XP2 RVA 0x2df0100
void Manager::Initialize(const Map* map) {
    parent = map;
    Reset();
}

// Linux XP2 RVA 0x2df0110
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2df2770
const Map* Manager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    deserts.clear();
    mountains.clear();
    lakes.clear();
    oceans.clear();
    seas.clear();
}

// Linux XP2 RVA 0x2df1410
bool IsNamedTerritoryInList(std::span<const NamedTerritory> list, Id type) {
    return std::ranges::find(list, type, &NamedTerritory::type) != list.end();
}

// Linux XP2 RVA 0x2df1220
bool Manager::IsDesertInGame(Id type) const {
    return IsNamedTerritoryInList(deserts, type);
}

// Linux XP2 RVA 0x2df1380
bool Manager::IsMountainInGame(Id type) const {
    return IsNamedTerritoryInList(mountains, type);
}

// Linux XP2 RVA 0x2df13e0
bool Manager::IsLakeInGame(Id type) const {
    return IsNamedTerritoryInList(lakes, type);
}

// Linux XP2 RVA 0x2df13f0
bool Manager::IsOceanInGame(Id type) const {
    return IsNamedTerritoryInList(oceans, type);
}

// Linux XP2 RVA 0x2df1400
bool Manager::IsSeaInGame(Id type) const {
    return IsNamedTerritoryInList(seas, type);
}

// Linux XP2 RVA 0x2df1280
bool IsNameUsable(std::span<const std::optional<Hash>> links,
                  std::span<const Hash> ever_alive_majors, Hash civilization) {
    for (auto other : links) {
        if (other && *other != civilization &&
            std::ranges::find(ever_alive_majors, *other) != ever_alive_majors.end()) return false;
    }
    return true;
}

namespace {
template<class InUse>
Id choose_name(const NamePool& pool, std::span<const Hash> majors, Hash civ, Random& gameplay,
               InUse in_use) {
    std::vector<Id> choices;
    for (const auto& link : pool.links) {
        if (link.civilization == civ && link.type && !in_use(*link.type))
            choices.push_back(*link.type);
    }
    if (choices.empty()) {
        for (const auto& row : pool.definitions)
            if (!in_use(row.type) && IsNameUsable(row.civilizations, majors, civ))
                choices.push_back(row.type);
    }
    return choices.empty() ? -1 : choices[gameplay.Get(std::uint16_t(choices.size()))];
}
} // namespace

// Linux XP2 RVA 0x2df0a20
Id Manager::ChooseDesertName(Hash civ, Random& gameplay) const {
    return choose_name(desert_names, ever_alive_major_civs, civ, gameplay,
                       [&](Id type) { return IsDesertInGame(type); });
}

// Linux XP2 RVA 0x2df0820
Id Manager::ChooseMountainName(Hash civ, Random& gameplay) const {
    return choose_name(mountain_names, ever_alive_major_civs, civ, gameplay,
                       [&](Id type) { return IsMountainInGame(type); });
}

// Linux XP2 RVA 0x2df0c20
Id Manager::ChooseLakeName(Hash civ, Random& gameplay) const {
    return choose_name(lake_names, ever_alive_major_civs, civ, gameplay,
                       [&](Id type) { return IsLakeInGame(type); });
}

// Linux XP2 RVA 0x2df1020
Id Manager::ChooseOceanName(Hash civ, Random& gameplay) const {
    return choose_name(ocean_names, ever_alive_major_civs, civ, gameplay,
                       [&](Id type) { return IsOceanInGame(type); });
}

// Linux XP2 RVA 0x2df0e20
Id Manager::ChooseSeaName(Hash civ, Random& gameplay) const {
    return choose_name(sea_names, ever_alive_major_civs, civ, gameplay,
                       [&](Id type) { return IsSeaInGame(type); });
}

// Linux XP2 RVA 0x2df0340
void Manager::DiscoverTerritory(Territory& territory, Id, Hash civ, Random& gameplay) {
    if (!thresholds) return;
    const auto discover = [&](Id minimum, auto choose, auto& used, const NamePool& names) {
        if (territory.GetPlotCount() < minimum) return;
        const Id type = (this->*choose)(civ, gameplay);
        if (type == -1) return;
        used.push_back({type, territory.GetID(), civ});
        const auto row = std::ranges::find(names.definitions, type, &NamePool::Definition::type);
        if (row != names.definitions.end()) territory.SetName(row->name);
    };
    switch (territory.GetPrimaryTerrainClass()) {
    case TerrainClass::mountain:
        discover(thresholds->mountain, &Manager::ChooseMountainName, mountains, mountain_names);
        break;
    case TerrainClass::desert:
        discover(thresholds->desert, &Manager::ChooseDesertName, deserts, desert_names);
        break;
    case TerrainClass::water:
        if (territory.IsLake()) discover(thresholds->lake, &Manager::ChooseLakeName, lakes, lake_names);
        else if (territory.IsSea()) discover(thresholds->sea, &Manager::ChooseSeaName, seas, sea_names);
        else discover(thresholds->ocean, &Manager::ChooseOceanName, oceans, ocean_names);
        break;
    case TerrainClass::none:
    case TerrainClass::other: break;
    }
}

// Linux XP2 RVA 0x2d14690
Random& Builder::GetRandom() const {
    return initialization::Generator::GetRandom(world.build.game.grants.game);
}

// Linux XP2 RVA 0x2d57e00
void ShuffleArray(std::span<Id> values, Random& random) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        const auto offset = random.Get(std::uint16_t(values.size() - i));
        if (offset) std::swap(values[i], values[i + offset]);
    }
}

// Linux XP2 RVA 0x2d57890
void MakeShuffledArray(std::span<Id> values, Random& random) {
    std::iota(values.begin(), values.end(), 0);
    ShuffleArray(values, random);
}

// Linux XP2 RVA 0x2d16920
bool Builder::HasCoastAtSECorner(const Plot& p) const {
    const auto& rules = world.build.yields;
    if (rules.plots.at(p.index).IsWater(rules.defs)) return true;
    for (Id d : {1, 2}) {
        const auto* other = rules.map.GetAdjacentPlot(p.location, d);
        if (other && rules.plots.at(other->index).IsWater(rules.defs)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d16800
const Plot* Builder::GetInlandCorner(const Plot& p) const {
    std::array<Id, 4> order;
    MakeShuffledArray(order, GetRandom());
    const auto& map = world.build.yields.map;
    constexpr Id directions[]{-1, 0, 5, 4};
    for (Id index : order) {
        const auto* other = index == 0 ? map.GetPlot(p.location)
                                      : map.GetAdjacentPlot(p.location, directions[index]);
        if (other && !HasCoastAtSECorner(*other)) return other;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2cec430
Boundaries::Boundaries() : north(-1), south(-1), east(-1), west(-1) {}

// Linux XP2 RVA 0x2d01860
Id Continent::GetContinentType() const { return type; }

// Linux XP2 RVA 0x2d01870
void Continent::SetContinentType(Id value) { type = value; }

// Linux XP2 RVA 0x2d01880
void Continent::ChangePlotCount(Id delta) {
    if (delta) plots = Id(Hash(plots) + Hash(delta));
}

// Linux XP2 RVA 0x2d12ff0
void Continent::ChangeFertility(Hash delta) { fertility += delta; }

// Linux XP2 RVA 0x2cc4af0
const Boundaries& Continent::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d01890
void Continent::SetBoundaries(const Boundaries& value) { boundaries = value; }

// Linux XP2 RVA 0x2a48370
Continent* Builder::GetContinentInUse(Id type) {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(continents, type, &Continent::GetContinentType);
    return it == continents.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a483e0
Continent* Builder::AddContinentInUse(Id type) {
    if (type == -1) return nullptr;
    if (auto* previous = GetContinentInUse(type)) return previous;
    continents.emplace_back().SetContinentType(type);
    return &continents.back();
}

// Linux XP2 RVA 0x2d159f0
void Builder::SetContinentType(const Plot& p, Id type) {
    auto& rules = world.build.yields;
    auto& plot = rules.plots.at(p.index);
    if (plot.IsWater(rules.defs) && !land.IsLake(p)) type = -1;
    plot.continent = type;
    world.build.game.plots.at(p.index).continent = type;
    auto* continent = AddContinentInUse(type);
    if (!continent) return;
    auto bounds = continent->GetBoundaries();
    const auto [x, y] = p.location;
    if (bounds.west == -1 || x < bounds.west) bounds.west = x;
    if (bounds.east == -1 || x > bounds.east) bounds.east = x;
    if (bounds.south == -1 || y < bounds.south) bounds.south = y;
    if (bounds.north == -1 || y > bounds.north) bounds.north = y;
    continent->SetBoundaries(bounds);
}

namespace {
Id search_radius(const Map& map) {
    const Id size = std::max(map.GetGridWidth(), map.GetGridHeight());
    return size / 2 + (size & 1);
}
} // namespace

// Linux XP2 RVA 0x2d194c0
Id Builder::FindClosestPrimaryContinent(PlotCoord centroid,
        std::span<const std::pair<Id, Id>> landmass_continents) const {
    Id result = -1;
    Id best = INT32_MAX;
    for (const auto& [mass, continent] : landmass_continents) {
        const auto it = landmass_centroids.find(mass);
        if (it == landmass_centroids.end()) continue;
        const Id distance = world.build.yields.map.GetPlotDistance(centroid, it->second);
        if (distance < best) {
            best = distance;
            result = continent;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2d19770
void Builder::VisitContinent(const Plot& p, Id& result) const {
    if (result != -1) return;
    const Id type = world.build.yields.plots.at(p.index).GetContinentType();
    if (type != -1) result = type;
}

// Linux XP2 RVA 0x2d17090
Id Builder::GetClosestContinentType(PlotCoord origin) const {
    const auto& map = world.build.yields.map;
    const Id limit = search_radius(map);
    Id result = -1;
    for (Id ring = 1; ring <= limit && result == -1; ++ring)
        map.IterateRing(origin, ring, [&](const Plot* p) { VisitContinent(*p, result); });
    return result;
}

// Linux XP2 RVA 0x2d19880
void Builder::VisitWater(const Plot& p, Id options, WaterSearch& result) const {
    const auto& rules = world.build.yields;
    const auto& tile = rules.plots.at(p.index);
    if (!tile.IsWater(rules.defs)) return;
    const bool lake = land.IsLake(p);
    auto& first = lake ? result.first_lake : result.first_sea;
    if (!(options & (lake ? WaterSearch::lake : WaterSearch::sea)) || first) return;
    const bool shallow = land.shallow_terrains.contains(tile.terrain);
    if (options & (shallow ? WaterSearch::shallow : WaterSearch::deep)) first = &p;
}

// Linux XP2 RVA 0x2d17170
PlotCoord Builder::GetClosestWater(PlotCoord origin, Id options, Id maximum) const {
    const auto& map = world.build.yields.map;
    Id limit = search_radius(map);
    if (maximum > 0) limit = std::min(limit, maximum);
    const Plot* fallback = nullptr;
    for (Id ring = 1; ring <= limit; ++ring) {
        WaterSearch found;
        map.IterateRing(origin, ring, [&](const Plot* p) { VisitWater(*p, options, found); });
        if (found.first_sea && !(options & WaterSearch::skip_sea)) return found.first_sea->location;
        // The 0x20 path also reads the lake slot at 0x2d172bd.
        if (!found.first_lake) continue;
        if (!(options & WaterSearch::defer_lake)) return found.first_lake->location;
        if (!fallback) fallback = found.first_lake;
    }
    return fallback ? fallback->location : PlotCoord::Default();
}

// Linux XP2 RVA 0x2cec700
Id Areas::GetCountOfSize(Id minimum, bool land_only) const {
    return Id(std::ranges::count_if(entries, [&](const Area& area) {
        return area.plots >= minimum && (!land_only || !area.water);
    }));
}

// Linux XP2 RVA 0x2cecfe0
bool Areas::LargerFirst(Id lhs, Id rhs) { return lhs > rhs; }

// Linux XP2 RVA 0x2cec970
Id Areas::GetSizeNthSmallest(Id rank, bool land_only) const {
    if (rank <= 0 || rank > std::ssize(entries)) return -1;
    std::vector<Id> sizes;
    for (const auto& area : entries)
        if (!land_only || !area.water) sizes.push_back(area.plots);
    if (rank > std::ssize(sizes)) return -1;
    std::ranges::sort(sizes, LargerFirst);
    return sizes[rank - 1];
}

// Linux XP2 RVA 0x2d173c0
void Builder::AnalyzeChokepoints() {
    recalculate_regions();
}

// Linux XP2 RVA 0x2d19af0
void ShuffleContinents(std::span<Id> values, Random& random) {
    ShuffleArray(values, random);
}

// Linux XP2 RVA 0x2d17620
void Builder::StampContinentsByArea(Id count, Id minimum, std::span<Id> types) {
    build_continents(count, minimum, types);
}

// Linux XP2 RVA 0x2d173e0
void Builder::StampContinents(Id count, std::span<const Id> definitions) {
    count = std::max(count, 1);
    std::vector<Id> types(definitions.begin(), definitions.end());
    ShuffleContinents(types, GetRandom());
    Id minimum = land_plots / count / 3;
    if (areas.GetCountOfSize(minimum, true) == 0) {
        minimum = areas.GetSizeNthSmallest(count, true);
        if (minimum == -1 || areas.GetCountOfSize(minimum, true) < count) return;
    }
    StampContinentsByArea(count, minimum, types);
}

// Linux XP2 RVA 0x2d17390
Id Builder::GetFractalFlags() const {
    const auto& map = world.build.yields.map;
    return Id(map.IsWrapX()) + 2 * Id(map.IsWrapY());
}

// Linux XP2 RVA 0x2cce650
FeatureParam::FeatureParam(Id type) : type(type), direction(-1) {}

// Linux XP2 RVA 0x2cce680
FeatureParam::FeatureParam(Id type, Id direction) : type(type), direction(direction) {}

// Linux XP2 RVA 0x2cce690
FeatureCheckOptions::FeatureCheckOptions() : check_multi_tiled(true), ignore_existing(false) {}

// Linux XP2 RVA 0x2d73af0
FeatureCheckOptions::FeatureCheckOptions(bool check) : check_multi_tiled(check), ignore_existing(false) {}

// Linux XP2 RVA 0x2d19ba0
FeatureCheckOptions::FeatureCheckOptions(bool check, bool ignore)
    : check_multi_tiled(check), ignore_existing(ignore) {}

// Linux XP2 RVA 0x26b0f80
bool Edges::IsRiverCrossing(Id direction) const {
    return direction != -1 && (Hash(river_crossings) & (1u << (Hash(direction) & 31)));
}

// Linux XP2 RVA 0x2bc9e80
bool Builder::IsRiverSide(const Plot& p) const {
    const auto& map = world.build.yields.map;
    auto it = edges.find(p.index);
    if (it == edges.end()) return false;
    for (Id d = 0; d < 6; ++d) {
        const auto* next = map.GetAdjacentPlot(p.location, d);
        if (next && it->second.IsRiverCrossing(map.GetDirectionToPlot(p.location, next->location)))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9f10
bool Builder::IsRiverAdjacent(const Plot& p) const {
    const auto& rules = world.build.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* next = rules.map.GetAdjacentPlot(p.location, d);
        if (next && rules.plots.at(next->index).river) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d17d50
bool Builder::NaturalWonderDistanceCheck(const Plot& p, Id feature) const {
    const Id radius = features.at(feature).min_distance_wonder;
    const auto& rules = world.build.yields;
    return radius <= 0 || !in_range(rules.map, p, radius, [&](const Plot& candidate) {
        return rules.plots.at(candidate.index).IsNaturalWonder(rules.defs);
    });
}

// Linux XP2 RVA 0x2d17ee0
bool Builder::IsNearFeature(const Plot& p, Id feature) const {
    const auto& rules = world.build.yields;
    const Id multiplier = Id(std::floor(avoid_feature_max_multiplier * 256));
    const Id count = Id(rules.map.GetPlotCount() << 8);
    const Id scaled = Id((std::int64_t{count} * multiplier) >> 8);
    const Id radius = std::min(avoid_feature_max_threshold, scaled >> 8);
    return radius > 0 && in_range(rules.map, p, radius, [&](const Plot& candidate) {
        return candidate.index != p.index && rules.plots.at(candidate.index).feature == feature;
    });
}

// Linux XP2 RVA 0x2d17660
bool Builder::CanHaveFeature(const Plot& p, Id feature) const {
    return CanHaveFeature(p, FeatureParam(feature), {true, false});
}

// Linux XP2 RVA 0x2d176c0
bool Builder::CanHaveFeature(const Plot& p, FeatureParam param, FeatureCheckOptions options) const {
    if (param.type == -1) return true;
    const auto& rules = world.build.yields;
    const auto& plot = rules.plots.at(p.index);
    if (plot.feature != -1 && !options.ignore_existing) return false;
    if (plot.IsCity(rules.defs) || Hash(param.type) >= rules.defs.features.size()) return false;
    const auto& def = features.at(param.type);
    const auto& config = initialization::map_configuration::GetInstance(world.build.game.grants.game.config);
    if (!config.IsWorldBuilder() || def.follow_rules_in_wb) {
        const bool river = plot.river || IsRiverSide(p);
        const bool coast = world.build.game.IsCoastalLand(p, -1);
        if (coast ? def.no_coast : def.coast) return false;
        if (def.no_river && (plot.river || IsRiverAdjacent(p))) return false;
        if (def.requires_river && !river) return false;
        if (land.IsLake(p) && !def.lake) return false;

        std::array<const Plot*, 6> adjacent{};
        for (Id d = 0; d < 6; ++d) adjacent[d] = rules.map.GetAdjacentPlot(p.location, d);
        const auto any = [&](auto matches) {
            return std::ranges::any_of(adjacent, [&](const Plot* other) {
                return other && matches(*other);
            });
        };
        if (def.no_adjacent_features && any([&](const Plot& other) {
            return rules.plots.at(other.index).feature != -1;
        })) return false;
        if (def.lake && any([&](const Plot& other) { return land.IsLake(other); })) return false;

        const auto is_land = [&](const Plot& other) {
            return !rules.plots.at(other.index).IsWater(rules.defs);
        };
        if (def.max_distance_land > 0 && !in_range(rules.map, p, def.max_distance_land, is_land))
            return false;
        if (def.min_distance_land >= 2 && in_range(rules.map, p, def.min_distance_land, is_land, true))
            return false;
        if (!NaturalWonderDistanceCheck(p, param.type)) return false;
        const auto matches = [&](const auto& list, auto field) {
            return any([&](const Plot& other) { return contains(list, rules.plots.at(other.index).*field); });
        };
        if (!def.adjacent_terrains.empty() && !matches(def.adjacent_terrains, &plot_yield::Plot::terrain))
            return false;
        if (!def.adjacent_features.empty() && !matches(def.adjacent_features, &plot_yield::Plot::feature))
            return false;
        if (matches(def.not_adjacent_terrains, &plot_yield::Plot::terrain)) return false;
    }
    if (def.tiles >= 2 && options.check_multi_tiled && !CanHaveMultiTiled(p, param, options))
        return false;
    for (Id type : def.not_near_features)
        if (type != -1 && IsNearFeature(p, type)) return false;
    return Hash(plot.terrain) >= rules.defs.terrains.size() ||
           contains(def.valid_terrains, plot.terrain) || (def.lake && land.IsLake(p));
}

// Linux XP2 RVA 0x2d17e70
bool Builder::CanHaveMultiTiled(const Plot& p, FeatureParam param, FeatureCheckOptions options) const {
    std::vector<Id> plots;
    return GetMultiTileFeaturePlotList(p, param, options, plots);
}

// Linux XP2 RVA 0x2d19650
bool ContainsIndex(Id index, std::span<const Id> plots) {
    return std::ranges::find(plots, index) != plots.end();
}

// Linux XP2 RVA 0x2d195a0
bool Builder::HasAdjacentLake(const std::vector<Id>& plots) const {
    const auto& map = world.build.yields.map;
    for (Id id : plots) {
        for (Id direction = 0; direction < 6; ++direction) {
            const auto* other = map.GetAdjacentPlot(map.GetPlotXY(id), direction);
            if (other && !ContainsIndex(other->index, plots) && land.IsLake(*other)) return true;
        }
    }
    return false;
}

namespace {

// Each step starts at a previously accepted plot and rotates from the requested direction.
struct Step { Id from, turn; };

bool try_steps(const Builder& builder, PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
               std::vector<Id>& out, std::initializer_list<Step> steps, bool check_lakes) {
    const auto& map = builder.world.build.yields.map;
    if (Hash(param.direction) >= 6) return false;
    std::array<PlotCoord, 4> positions{origin};
    std::array<Id, 3> indices{};
    Id n = 0;
    for (const auto& [from, turn] : steps) {
        const auto* other = map.GetAdjacentPlot(positions[from], (param.direction + turn + 6) % 6);
        if (!other || !builder.CanHaveFeature(*other, FeatureParam(param.type, -1), options)) return false;
        indices[n++] = other->index;
        positions[n] = other->location;
    }
    out.insert(out.end(), indices.begin(), indices.begin() + n);
    // These callers preserve success across the adjacent-lake scan.
    if (check_lakes && builder.features.at(param.type).lake) (void)builder.HasAdjacentLake(out);
    return true;
}

using Shape = bool (Builder::*)(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;

bool try_shape(const Builder& builder, PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
               std::vector<Id>& out, Shape shape) {
    if (param.direction != -1) return (builder.*shape)(origin, param, options, out);
    for (Id d = 0; d < 6; ++d)
        if ((builder.*shape)(origin, {param.type, d}, options, out)) return true;
    return false;
}

} // namespace

// Linux XP2 RVA 0x2d18b10
bool Builder::TwoAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                          std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, &Builder::TryTwoAdjacent);
}

// Linux XP2 RVA 0x2d18bd0
bool Builder::TryTwoAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                             std::vector<Id>& out) const {
    return try_steps(*this, origin, param, options, out, {{0, 0}}, true);
}

// Linux XP2 RVA 0x2d18c70
bool Builder::ThreeAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                            std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, &Builder::TryThreeAdjacent);
}

// Linux XP2 RVA 0x2d18d20
bool Builder::TryThreeAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                               std::vector<Id>& out) const {
    return try_steps(*this, origin, param, options, out, {{0, 0}, {1, 0}}, false);
}

// Linux XP2 RVA 0x2d18e40
bool Builder::ThreeTriangle(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                            std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, &Builder::TryThreeTriangle);
}

// Linux XP2 RVA 0x2d18f00
bool Builder::TryThreeTriangle(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                               std::vector<Id>& out) const {
    return try_steps(*this, origin, param, options, out, {{0, 0}, {0, 1}}, true);
}

// Linux XP2 RVA 0x2d19020
bool Builder::FourL(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                    std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, &Builder::TryFourL);
}

// Linux XP2 RVA 0x2d190d0
bool Builder::TryFourL(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                       std::vector<Id>& out) const {
    return try_steps(*this, origin, param, options, out, {{0, 0}, {1, 0}, {0, -1}}, false);
}

// Linux XP2 RVA 0x2d19260
bool Builder::FourParallelogram(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                                std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, &Builder::TryFourParallelogram);
}

// Linux XP2 RVA 0x2d19320
bool Builder::TryFourParallelogram(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                                   std::vector<Id>& out) const {
    return try_steps(*this, origin, param, options, out, {{0, 0}, {0, 1}, {2, 0}}, true);
}

// Linux XP2 RVA 0x2d161c0
bool Builder::GetFeaturePlacementPlotList(Id x, Id y, FeatureParam param, FeatureCheckOptions options,
                                          std::vector<Id>& out) const {
    const auto* p = world.build.yields.map.GetPlot(x, y);
    if (p) return GetFeaturePlacementPlotList(*p, param, options, out);
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2d16210
bool Builder::GetFeaturePlacementPlotList(const Plot& p, FeatureParam param, FeatureCheckOptions options,
                                          std::vector<Id>& out) const {
    out.clear();
    const Id type = FindFeature(param.type);
    if (type == -1) return false;
    if (features.at(type).tiles >= 2) return GetMultiTileFeaturePlotList(p, param, options, out);
    out.push_back(p.index);
    return true;
}

// Linux XP2 RVA 0x2d16520
bool Builder::GetFeaturePlotList(Id x, Id y, std::vector<Id>& out) const {
    const auto* p = world.build.yields.map.GetPlot(x, y);
    if (p) return GetFeaturePlotList(*p, out);
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2d16550
bool Builder::GetFeaturePlotList(const Plot& p, std::vector<Id>& out) const {
    out.clear();
    if (world.build.yields.plots.at(p.index).feature == -1) return false;
    const auto it = world.feature_plots.find(p.index);
    if (it != world.feature_plots.end() && it->second.layout) {
        const auto layout = world.layouts.find(it->second.layout);
        if (layout != world.layouts.end()) {
            out.assign(layout->second.begin(), layout->second.end());
            return true;
        }
    }
    out.push_back(p.index);
    return true;
}

// Linux XP2 RVA 0x2d162b0
bool Builder::GetMultiTileFeaturePlotList(const Plot& p, FeatureParam param, FeatureCheckOptions options,
                                          std::vector<Id>& out) const {
    out.clear();
    const auto& def = features.at(param.type);
    options.check_multi_tiled = false;
    if (!CanHaveFeature(p, param, options)) return false;
    out.push_back(p.index);
    const auto& placement = def.custom_placement;
    if (param.direction == -1 && !placement.empty() &&
        initialization::map_configuration::GetInstance(world.build.game.grants.game.config).IsWorldBuilder()) {
        const Id result = custom_placement(p, param.type, placement, out);
        if (result != 0) return result == 1;
    }
    switch (def.tiles) {
    case 2: return TwoAdjacent(p.location, param, options, out);
    case 3:
        if (placement == "PLACEMENT_ZHANGYE_DANXIA") return ThreeAdjacent(p.location, param, options, out);
        return ThreeTriangle(p.location, param, options, out);
    case 4:
        if (placement == "PLACEMENT_RORAIMA") return FourL(p.location, param, options, out);
        return FourParallelogram(p.location, param, options, out);
    default: return false;
    }
}

namespace {

bool local_edge(Id direction) { return direction >= 1 && direction <= 3; }

std::uint8_t edge_bit(Id direction) {
    return std::uint8_t(1u << (local_edge(direction) ? direction : (direction + 3) % 6));
}

} // namespace

// Linux XP2 RVA 0x2bc9c10
void Builder::UpdateRiverCrossing(const Plot& p, Id d) {
    if (d == -1) return;
    auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    auto& tile = rules.plots.at(p.index);
    auto& state = edges[p.index];
    bool crosses = false;
    if (!other || (!rules.plots.at(other->index).IsWater(rules.defs) && !tile.IsWater(rules.defs))) {
        if (local_edge(d)) crosses = state.rivers & edge_bit(d);
        else if (other) crosses = edges[other->index].rivers & edge_bit(d);
    }
    if (crosses != state.IsRiverCrossing(d)) {
        state.river_crossings ^= 1 << d;
        state.river_count = std::int8_t(state.river_count + (crosses ? 1 : -1));
        tile.river = state.river_count > 0;
    }
}

// Linux XP2 RVA 0x2bc9d40
void Builder::UpdateRiverCrossing(const Plot& p) {
    for (Id d = 0; d < 6; ++d) UpdateRiverCrossing(p, d);
}

// Linux XP2 RVA 0x2bca080
void Builder::UpdateCliffCrossing(const Plot& p, Id d) {
    if (d == -1) return;
    const auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    if (!other) return;
    auto& state = edges[p.index];
    const bool shore = rules.plots.at(other->index).IsWater(rules.defs) !=
                       rules.plots.at(p.index).IsWater(rules.defs);
    const bool crosses = shore && (edges[local_edge(d) ? p.index : other->index].cliffs & edge_bit(d));
    if (crosses) state.cliff_crossings |= 1 << d;
    else state.cliff_crossings &= ~(1 << d);
}

// Linux XP2 RVA 0x2bca190
void Builder::UpdateCliffCrossing(const Plot& p) {
    for (Id d = 0; d < 6; ++d) UpdateCliffCrossing(p, d);
}

// Linux XP2 RVA 0x2d16ac0
void Builder::SendRiverChangedEvent(const Plot& p, Id d, bool added) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    const auto to = world.build.yields.map.GetAdjacentPlotLocation(p.location, d);
    if (edge_report) edge_report(added ? 0x2d1591e5 : 0x932ee748, p.location, d, to);
}

void Builder::SetRiver(const Plot& p, Id d, bool present, Id flow) {
    auto& state = edges[p.index];
    const auto mask = edge_bit(d);
    auto& previous = state.flow[d - 1];
    if (bool(state.rivers & mask) != present) {
        state.rivers ^= mask;
        UpdateRiverCrossing(p);
        const auto& map = world.build.yields.map;
        for (Id i = 0; i < 6; ++i)
            if (const auto* other = map.GetAdjacentPlot(p.location, i)) UpdateRiverCrossing(*other);
        const Id area = world.build.tiles.at(p.index).area;
        if (area != -1) area_river_edges[area] = add(area_river_edges[area], present ? 1 : -1);
        SendRiverChangedEvent(p, d, present);
    } else if (previous == flow) return;
    previous = std::int8_t(flow);
}

// Linux XP2 RVA 0x2d169c0
void Builder::SetNEOfRiver(const Plot& p, bool present, Id flow) {
    SetRiver(p, 3, present, flow);
}

// Linux XP2 RVA 0x2d16b50
void Builder::SetWOfRiver(const Plot& p, bool present, Id flow) {
    SetRiver(p, 1, present, flow);
}

// Linux XP2 RVA 0x2d16c50
void Builder::SetNWOfRiver(const Plot& p, bool present, Id flow) {
    SetRiver(p, 2, present, flow);
}

void RiverEdits::UpdateMembership(const Plot& p, map_turn::RiverDirection d,
                                  bool present, std::optional<Id> id) {
    if (present) {
        if (id && rivers.AddRiver(*id)) rivers.AddRiverEdge(p.index, d, *id);
    } else {
        const Id old = rivers.GetRiverIDAtEdge(p.index, d);
        if (old != -1) rivers.RemoveRiverEdge(p.index, d, old);
    }
}

// Linux XP2 RVA 0x2ccde60
void RiverEdits::SetNEOfRiver(const Plot& p, bool present, Id flow, std::optional<Id> river) {
    builder.SetNEOfRiver(p, present, flow);
    UpdateMembership(p, map_turn::RiverDirection::southwest, present, river);
}

// Linux XP2 RVA 0x2ccdf70
void RiverEdits::SetWOfRiver(const Plot& p, bool present, Id flow, std::optional<Id> river) {
    builder.SetWOfRiver(p, present, flow);
    UpdateMembership(p, map_turn::RiverDirection::east, present, river);
}

// Linux XP2 RVA 0x2cce080
void RiverEdits::SetNWOfRiver(const Plot& p, bool present, Id flow, std::optional<Id> river) {
    builder.SetNWOfRiver(p, present, flow);
    UpdateMembership(p, map_turn::RiverDirection::southeast, present, river);
}

// Linux XP2 RVA 0x2d16df0
void Builder::SendCliffChangedEvent(const Plot& p, Id d, bool added) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    const auto to = world.build.yields.map.GetAdjacentPlotLocation(p.location, d);
    if (edge_report) edge_report(added ? 0x1ee4173a : 0xbad6985f, p.location, d, to);
}

void Builder::SetCliff(const Plot& p, Id d, bool present) {
    auto& state = edges[p.index];
    const auto mask = edge_bit(d);
    if (bool(state.cliffs & mask) == present) return;
    state.cliffs ^= mask;
    UpdateCliffCrossing(p);
    if (const auto* other = world.build.yields.map.GetAdjacentPlot(p.location, d))
        UpdateCliffCrossing(*other);
    SendCliffChangedEvent(p, d, present);
}

// Linux XP2 RVA 0x2d16d50
void Builder::SetNEOfCliff(const Plot& p, bool present) {
    SetCliff(p, 3, present);
}

// Linux XP2 RVA 0x2d16e80
void Builder::SetWOfCliff(const Plot& p, bool present) {
    SetCliff(p, 1, present);
}

// Linux XP2 RVA 0x2d16f20
void Builder::SetNWOfCliff(const Plot& p, bool present) {
    SetCliff(p, 2, present);
}

// Linux XP2 RVA 0x2d16fc0
void Builder::SetCliffOnEdge(const Plot* p, Id direction, bool present) {
    if (!p || direction == -1) return;
    const auto opposite = Hexspace::Direction::TurnAround(direction);
    const auto* other = world.build.yields.map.GetAdjacentPlot(p->location, opposite);
    if (!other) return;
    switch (direction) {
    case 0: SetNEOfCliff(*other, present); break;
    case 1: SetWOfCliff(*p, present); break;
    case 2: SetNWOfCliff(*p, present); break;
    case 3: SetNEOfCliff(*p, present); break;
    case 4: SetWOfCliff(*other, present); break;
    case 5: SetNWOfCliff(*other, present); break;
    }
}

void Builder::ClearEdges(const Plot& p, bool rivers) {
    const auto& map = world.build.yields.map;
    Id removed = 0;
    for (Id d : {3, 2, 1, 0, 5, 4}) {
        const auto* neighbor = map.GetAdjacentPlot(p.location, d);
        if (!neighbor) continue;
        auto& state = edges[local_edge(d) ? p.index : neighbor->index];
        auto& flags = rivers ? state.rivers : state.cliffs;
        if (!(flags & edge_bit(d))) continue;
        flags &= ~edge_bit(d);
        ++removed;
        if (edge_report) {
            auto to = neighbor->location;
            if (rivers && d == 0) to.y = to.x; // Two GetX calls at 0x2d14a25 and 0x2d14a2f.
            edge_report(rivers ? 0x932ee748 : 0xbad6985f, p.location, d, to);
        }
    }
    if (!rivers && !removed) return;
    const auto refresh = [&](const Plot& plot) {
        if (rivers) UpdateRiverCrossing(plot);
        else UpdateCliffCrossing(plot);
    };
    refresh(p);
    for (Id d = 0; d < 6; ++d)
        if (const auto* neighbor = map.GetAdjacentPlot(p.location, d)) refresh(*neighbor);
    const Id area = world.build.tiles.at(p.index).area;
    if (rivers && area != -1) area_river_edges[area] = add(area_river_edges[area], -removed);
}

// Linux XP2 RVA 0x2d14770
bool Builder::ApplyTerrainType(const Plot* p, Id key) {
    if (!p) return false;
    auto& rules = world.build.yields;
    auto& plot = rules.plots.at(p->index);
    const Id old = plot.terrain;
    if (old == key) return false;

    const auto& rows = rules.defs.terrains;
    const auto lookup = [&](Hash hash) {
        auto it = std::ranges::find(rows, hash, &plot_yield::Terrain::hash);
        return it == rows.end() ? -1 : Id(it - rows.begin());
    };
    Id type = key;
    if (key != -1 && Hash(key) >= rows.size()) {
        type = IsHash(key) ? lookup(key) : -1;
        if (type == -1) {
            type = lookup(0x83e7c630);
            if (type == -1 && !rows.empty()) type = 0;
            if (old == type) return false;
        }
    }

    const bool was_water = plot.IsWater(rules.defs);
    const bool water = type != -1 && rows[type].water;
    if (!was_water && old != -1 && water) {
        land_plots = add(land_plots, -1);
        if (!world_builder_active) {
            if (plot.river) ClearEdges(*p, true);
            ClearEdges(*p, false);
        }
    } else if (!water && (old == -1 || was_water)) {
        land_plots = add(land_plots, 1);
        if (old != -1 && !world_builder_active) ClearEdges(*p, false);
    }
    plot.terrain = std::int16_t(type);
    auto& city_plot = world.build.game.plots.at(p->index);
    city_plot.terrain = plot.terrain;
    city_plot.water = plot.IsWater(rules.defs);
    world.OnTerrainOrFeatureChanged(*p);
    if (plot.resource >= 0 && !world_builder_active &&
        !world.reveal.CanHaveResource(p, plot.resource, true, land))
        world.SetResourceType(*p, -1, 0);
    return true;
}

// Linux XP2 RVA 0x2d146a0
void Builder::SetTerrainType(Id x, Id y, Id terrain) {
    SetTerrainType(world.build.yields.map.GetPlot(x, y), terrain);
}

// Linux XP2 RVA 0x2d146e0
void Builder::SetTerrainType(const Plot* p, Id terrain) {
    if (ApplyTerrainType(p, terrain)) ReportTerrain(*p, terrain);
}

// Linux XP2 RVA 0x2d15910
void Builder::SetTerrainType(Id x, Id y, Id terrain, Id continent) {
    SetTerrainType(world.build.yields.map.GetPlot(x, y), terrain, continent);
}

// Linux XP2 RVA 0x2d15950
void Builder::SetTerrainType(const Plot* p, Id terrain, Id continent) {
    if (!ApplyTerrainType(p, terrain)) return;
    SetContinentType(*p, continent);
    ReportTerrain(*p, terrain);
}

void Builder::ReportTerrain(const Plot& p, Id terrain) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    if (world.terrain_report) world.terrain_report(0x13ae3a55, p.location, terrain);
    if (world.update_appeal) world.update_appeal(p);
}

Id Builder::FindFeature(Id key) const {
    const auto& rows = world.build.yields.defs.features;
    if (Hash(key) < rows.size() || key == -1) return key;
    auto it = std::ranges::find(rows, Hash(key), &plot_yield::Feature::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

// Linux XP2 RVA 0x2dd5ea0
Builder::VolcanoAt Builder::GetVolcanoAt(Id plot) const {
    const auto entry = volcano_by_plot.find(plot);
    if (entry == volcano_by_plot.end()) return {};
    if (!volcanoes) throw std::logic_error("missing volcano lists");
    const auto [wonder, index] = entry->second;
    if (wonder) return &volcanoes->wonders.at(index);
    return &volcanoes->normal.at(index);
}

// Linux XP2 RVA 0x2dd5dd0
bool Builder::IsVolcano(Id plot) const {
    return !std::holds_alternative<std::monostate>(GetVolcanoAt(plot));
}

// Linux XP2 RVA 0x2dd6c30
bool Builder::IsVolcanoInGame(Id type) const {
    if (!volcanoes) return false;
    return std::ranges::find(volcanoes->normal, type, &world::Volcano::type) != volcanoes->normal.end();
}

// Linux XP2 RVA 0x2dd3f30
Id Discovery::ChooseVolcanoName(Hash civ) const {
    return choose_name(volcano_names, terrain.ever_alive_major_civs, civ,
                       builder.world.build.game.grants.game.gameplay,
                       [&](Id type) { return builder.IsVolcanoInGame(type); });
}

// Linux XP2 RVA 0x2dd3eb0
void Discovery::DiscoverVolcano(Id plot, Hash civ) {
    if (!builder.volcanoes) return;
    for (auto& site : builder.volcanoes->normal) {
        if (site.plot != plot) continue;
        if (site.discovering_civ) break;
        site.discovering_civ = civ;
        site.type = ChooseVolcanoName(civ);
    }
}

// Linux XP2 RVA 0x2bf1a80
void Discovery::OnPlotVisibilityChanged(const Plot& p, Id player, NotificationTarget source, Id, bool) {
    auto& grants = builder.world.build.game.grants;
    auto& game = grants.game;
    if (!game.IsMajor(player)) return;
    const Hash civ = game.GetConfiguration(player).civilization;
    initialization::StartingUnit* unit = nullptr;
    if (source.type == 1) {
        const auto it = grants.players.find(source.owner);
        if (it != grants.players.end()) unit = it->second.FindByID(source.id);
    }
    const auto send = [&](Hash event) {
        if (report) report(event, p.location, player);
    };
    if (builder.IsVolcano(p.index)) {
        DiscoverVolcano(p.index, civ);
        if (unit && unit_volcano) unit_volcano(*unit, p.index);
        send(0x7d35ca0c);
    }

    const auto& rules = builder.world.build.yields;
    const auto& tile = rules.plots.at(p.index);
    const auto matches = [&](const char* name) {
        const auto& rows = rules.defs.features;
        const auto it = std::ranges::find(rows, initialization::MakeHash(name), &plot_yield::Feature::hash);
        return it != rows.end() && tile.feature == it - rows.begin();
    };
    for (const char* name : {"FEATURE_FLOODPLAINS_GRASSLAND", "FEATURE_FLOODPLAINS_PLAINS",
                             "FEATURE_FLOODPLAINS"})
        if (matches(name)) send(0xee846031);
    // The additional comparison at 0x2bf1cb3 against 0x52b57726 cannot
    // match GetFeatureType's sign-extended 16-bit field.
    if (matches("FEATURE_GEOTHERMAL_FISSURE")) send(0x8bed8ec4);
    if (tile.river) rivers.DiscoverRiver(p.index, civ, game.gameplay);
    auto* site = territories.EditAtPlot(p.location);
    if (site && site->GetName().empty()) terrain.DiscoverTerritory(*site, p.index, civ, game.gameplay);
}

// Linux XP2 RVA 0x2dd3dd0
void Builder::AddVolcano(Id plot) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    if (!store_volcano_data) throw std::logic_error("missing normal volcano data binding");
    world::Volcano site;
    site.plot = plot;
    auto& list = volcanoes->normal;
    list.push_back(site);
    volcano_by_plot[plot] = {false, Hash(list.size() - 1)};
    store_volcano_data(list.back());
}

// Linux XP2 RVA 0x2dd6dc0
void Builder::AddNaturalWonderVolcano(const std::vector<Id>& plots, Id feature) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    world::NaturalWonderVolcano site;
    site.plots = plots;
    site.feature = feature;
    auto& list = volcanoes->wonders;
    list.push_back(site);
    for (Id plot : plots) volcano_by_plot[plot] = {true, Hash(list.size() - 1)};
}

// Linux XP2 RVA 0x2dd8310
void Builder::OnFeatureChanged(Id plot, Id feature, Id) {
    const Id index = FindFeature(feature);
    if (index == -1) return;
    const auto& def = features.at(index);
    if (def.tiles != 1 || !def.volcano) return;
    if (world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano({plot}, feature);
    else AddVolcano(plot);
}

// Linux XP2 RVA 0x2dd8400
void Builder::OnFeatureChanged(const std::vector<Id>& plots, Id feature, Id) {
    const Id index = FindFeature(feature);
    if (index != -1 && features.at(index).volcano && world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano(plots, feature);
}

// Linux XP2 RVA 0x2d16610
bool Builder::SetMultiTiledFeatureType(const std::vector<Id>& plots, FeatureParam param) {
    const Id index = FindFeature(param.type);
    if (index == -1) return false;
    const auto& rules = world.build.yields;
    const Id old = plots.empty() ? -1 : rules.plots.at(plots.front()).feature;
    for (Id id : plots) {
        const auto& p = *rules.map.GetPlot(id);
        world.RemoveFeature(p, 0);
        if (features.at(index).lake) SetTerrainType(&p, 15);
    }
    auto* parent = world.build.game.grants.game.map_instance;
    Hash slot = 1;
    if (!allocate_layout && parent && &parent->resources == &world) {
        slot = map::Edit(world.build.game.grants.game).EditFeaturePlots().AllocateLayout();
    } else {
        if (allocate_layout) slot = allocate_layout();
        else while (slot <= UINT16_MAX && world.layouts.contains(slot)) ++slot;
        if (!slot || slot > UINT16_MAX || !world.layouts.try_emplace(slot).second)
            throw std::logic_error("invalid feature layout allocation");
    }
    map::FeatureLayout layout{world.layouts.at(slot)};
    bool success = true;
    Hash position = 0;
    for (Id id : plots) {
        success &= ApplyFeatureType(*rules.map.GetPlot(id), param, ++position);
        layout.Add(id);
        world.feature_plots[id].layout = std::uint16_t(slot);
    }
    OnFeatureChanged(plots, param.type, old);
    return success;
}

// Linux XP2 RVA 0x2d15eb0
bool Builder::SetMultiTiledFeatureType(const Plot& p, FeatureParam param) {
    if (Hash(param.type) >= world.build.yields.defs.features.size()) return false;
    std::vector<Id> plots;
    return GetMultiTileFeaturePlotList(p, param, {true, true}, plots) &&
           SetMultiTiledFeatureType(plots, param);
}

// Linux XP2 RVA 0x2d15b60
bool Builder::ApplyFeatureType(const Plot& p, FeatureParam param, Hash position) {
    const Id type = FindFeature(param.type);
    if (param.type != -1) {
        if (type == -1) return false;
        const auto& def = features.at(type);
        if (!position && def.tiles >= 2) return SetMultiTiledFeatureType(p, {type, param.direction});
        if (def.tiles == 1 && def.lake) SetTerrainType(&p, 15);
    }

    auto& plot = world.build.yields.plots.at(p.index);
    const Id old = plot.feature;
    if (type == old) return true;
    if (old != -1) world.RemoveFeature(p, 0);
    plot.feature = std::int16_t(type);
    world.build.game.plots.at(p.index).feature = plot.feature;
    OnFeatureChanged(p.index, type, old);
    if (type != -1) {
        world.feature_plots[p.index].SetDirection(param.direction);
        if (position <= 1 && world.build.yields.defs.features[type].natural_wonder) {
            world.natural_wonders = add(world.natural_wonders, 1);
            const Id area = world.build.tiles.at(p.index).area;
            if (area != -1) world.area_wonders[area] = add(world.area_wonders[area], 1);
        }
    }
    world.OnTerrainOrFeatureChanged(p);
    auto& signals = world.build.game.grants.game.GetSignals();
    signals.feature_placed.Emit(&p, type);
    if (world.feature_changed) world.feature_changed(p, type);
    signals.feature_removed.Emit(&p, old);
    if (world.feature_removed) world.feature_removed(p, old);
    if (type != -1 && !world.visibility.AreVisibilityUpdateMessagesDisabled()) {
        if (world.terrain_report) {
            world.terrain_report(0xb39c906a, p.location, type);
            world.terrain_report(0xf7807ff9, p.location, type);
            const Id local = world.build.game.grants.game.local_observer;
            if (world.visibility.GetVisibility(local).GetRevealedState(p.index) == visibility::State::visible)
                world.terrain_report(0x878cd252, p.location, 2);
        }
        if (world.update_appeal) world.update_appeal(p);
    }
    return true;
}

// Linux XP2 RVA 0x2d15b30
bool Builder::SetFeatureType(const Plot& p, Id feature, Id direction) {
    return ApplyFeatureType(p, {feature, direction}, 0);
}

// Linux XP2 RVA 0x2d15ea0
bool Builder::SetFeatureType(const Plot& p, FeatureParam param) {
    return ApplyFeatureType(p, param, 0);
}

// Linux XP2 RVA 0x2d15af0
bool Builder::SetFeatureType(Id x, Id y, Id type, Id direction) {
    const auto* plot = world.build.yields.map.GetPlot(x, y);
    return plot && SetFeatureType(*plot, type, direction);
}

// Linux XP2 RVA 0x2d15e60
bool Builder::SetFeatureType(Id x, Id y, FeatureParam param) {
    const auto* plot = world.build.yields.map.GetPlot(x, y);
    return plot && SetFeatureType(*plot, param);
}

} // namespace c6::terrain

#if 0 // XP2 scaffold
// GameCore::Map::Continent::Instance
// XP2 pending 0x2d01810
c6::terrain::Continent::Continent() {
    throw "TODO: reconstruct 0x2d01810";
}
// XP2 pending 0x2d01830
c6::terrain::Continent::~Continent() {
    throw "TODO: reconstruct 0x2d01830";
}
// XP2 pending 0x2d01840
void c6::terrain::Continent::Initialize(int iID, bool bWater) {
    throw "TODO: reconstruct 0x2d01840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled
// XP2 pending 0x2cce6d0
GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value eValue) {
    throw "TODO: reconstruct 0x2cce6d0";
}
// XP2 pending 0x2d19c90
GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    throw "TODO: reconstruct 0x2d19c90";
}
// XP2 pending 0x2cce670
GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled & GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::operator=(bool bState) {
    throw "TODO: reconstruct 0x2cce670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature
// XP2 pending 0x2cce6e0
GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value eValue) {
    throw "TODO: reconstruct 0x2cce6e0";
}
// XP2 pending 0x2d19bb0
GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    throw "TODO: reconstruct 0x2d19bb0";
}
// XP2 pending 0x2cce660
GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature & GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool bState) {
    throw "TODO: reconstruct 0x2cce660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureParam
// XP2 pending 0x2d45630
c6::terrain::FeatureParam::FeatureParam() {
    throw "TODO: reconstruct 0x2d45630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Manager
// XP2 pending 0x2df3290
c6::terrain::Manager::~Manager() {
    throw "TODO: reconstruct 0x2df3290";
}
// XP2 pending 0x2df3300
c6::terrain::Manager::~Manager() {
    throw "TODO: reconstruct 0x2df3300";
}
// XP2 pending 0x2deda40
const GameCore::Map::Terrain::Manager & c6::terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2deda40";
}
// XP2 pending 0x2deda60
const GameCore::Map::Terrain::Manager & c6::terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2deda60";
}
// XP2 pending 0x2dedaa0
GameCore::Map::Terrain::Manager & c6::terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dedaa0";
}
// XP2 pending 0x2dedac0
GameCore::Map::Terrain::Manager & c6::terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2dedac0";
}
// XP2 pending 0x2dedae0
void c6::terrain::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2dedae0";
}
// XP2 pending 0x2dedb50
GameCore::Map::Terrain::Manager * c6::terrain::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dedb50";
}
// XP2 pending 0x2df0190
bool c6::terrain::Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    throw "TODO: reconstruct 0x2df0190";
}
// XP2 pending 0x2df02b0
bool c6::terrain::Manager::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2df02b0";
}
// XP2 pending 0x2ccea80
void c6::terrain::Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    throw "TODO: reconstruct 0x2ccea80";
}
// XP2 pending 0x2df1450
bool c6::terrain::Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    throw "TODO: reconstruct 0x2df1450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Container
// XP2 pending 0x2d1e1d0
const GameCore::Map::Territory::Container & c6::terrain::Territories::Get() {
    throw "TODO: reconstruct 0x2d1e1d0";
}
// XP2 pending 0x2d1e290
void c6::terrain::Territories::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2d1e290";
}
// XP2 pending 0x2d1e300
GameCore::Map::Territory::Container * c6::terrain::Territories::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1e300";
}
// XP2 pending 0x2d1e3e0
c6::terrain::Territories::~Territories() {
    throw "TODO: reconstruct 0x2d1e3e0";
}
// XP2 pending 0x2d1e410
c6::terrain::Territories::~Territories() {
    throw "TODO: reconstruct 0x2d1e410";
}
// XP2 pending 0x2d1e9d0
bool c6::terrain::Territories::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    throw "TODO: reconstruct 0x2d1e9d0";
}
// XP2 pending 0x2d1ea10
bool c6::terrain::Territories::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2d1ea10";
}
#endif // XP2 scaffold
