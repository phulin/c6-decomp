#include "GameCore/Player/CityID.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "Serialization/CityStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <utility>

// Linux XP2 RVA 0x293b3e0
void Simulation::Harvest::FeaturePlot::SetDirection(Id value) {
    if (value == -1) direction.reset();
    else direction = value;
}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2defea0
Manager::Manager(GameCore::Game::Climate::Manager& handler, const GameCore::Map::IInstance* map)
    : lowlands(handler), parent(map ? map : handler.map ? &handler.map->map : nullptr) {}

// Linux XP2 RVA 0x2bd7ac0
void Manager::ClearCoastalFlooding(const GameCore::City::Instance* city) {
    EditCoastalLowlands().ClearCoastalFlooding(city);
}

// Linux XP2 RVA 0x2deda20
const Manager& Manager::Get(const Simulation::Initialization::Initializer& game) {
    return *Simulation::Map::Get(game).terrain_manager;
}

// Linux XP2 RVA 0x2deda80
Manager& Manager::Edit(Simulation::Initialization::Initializer& game) {
    return *Simulation::Map::EditInstance(game).terrain_manager;
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

template<class Match>
bool in_range(const GameCore::Map::IInstance& map, const Plot& origin, Id radius, Match match, bool strict = false) {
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

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x21d5420
const GameCore::Game::Climate::Manager& Manager::GetCoastalLowlands() const {
    return lowlands;
}

// Linux XP2 RVA 0x285fc60
GameCore::Game::Climate::Manager& Manager::EditCoastalLowlands() {
    return lowlands;
}

// Linux XP2 RVA 0x2974540
void Manager::FloodCoast(Simulation::Terrain::Id type, Simulation::Terrain::Id event) {
    EditCoastalLowlands().FloodCoast(type, event);
}

// Linux XP2 RVA 0x2974560
void Manager::SubmergeCoast(Simulation::Terrain::Id type, Simulation::Terrain::Id event) {
    EditCoastalLowlands().SubmergeCoast(type, event);
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x1fe8220
Id TerritoryStream::FeatureHashToIndex(Hash key) const {
    if (key < defs.features.size()) return Id(key);
    const auto it = std::ranges::find(defs.features, key, &GameCore::Definition::Feature::hash);
    return it == defs.features.end() ? -1 : Id(it - defs.features.begin());
}

// Linux XP2 RVA 0x2126370
bool TerritoryStream::WriteFeatureCounts(std::ostream& out, std::span<const Id> counts) const {
    if (counts.size() < defs.features.size()) throw std::invalid_argument("short territory feature array");
    MessageStream::Write(out, Hash(defs.features.size()));
    for (Hash i = 0; i < defs.features.size(); ++i) {
        MessageStream::Write(out, defs.features[i].hash);
        MessageStream::Write(out, counts[i]);
    }
    return true;
}

// Linux XP2 RVA 0x2129a70
bool TerritoryStream::ReadFeatureCounts(std::istream& in, std::span<Id> counts) const {
    Hash size;
    MessageStream::Read(in, size);
    for (Hash i = 0; i < size; ++i) {
        Hash key;
        MessageStream::Read(in, key);
        const Id index = FeatureHashToIndex(key);
        if (index >= 0 && Hash(index) >= counts.size()) throw std::invalid_argument("short territory feature array");
        Id discard;
        MessageStream::Read(in, index < 0 ? discard : counts[index]);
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
    MessageStream::Write(out, ClassIndexToHash(value));
}

// Linux XP2 RVA 0x2d4f0b0
std::ostream& TerritoryStream::WriteClass(std::ostream& out, TerrainClass type) const {
    WriteIndexToHash(out, Hash(type));
    return out;
}

// Linux XP2 RVA 0x2d4f0e0
std::istream& TerritoryStream::ReadClass(std::istream& in, TerrainClass& type) const {
    Hash key;
    MessageStream::Read(in, key);
    type = TerrainClass(ClassHashToIndex(key));
    return in;
}

// Linux XP2 RVA 0x2d03e90
bool Territory::Write(std::ostream& out, const TerritoryStream& stream) const {
    MessageStream::Write(out, Id{2});
    MessageStream::Write(out, id);
    stream.WriteClass(out, primary);
    for (Id count : {plots, coastal, coastal_rough, river_edges, natural_wonders, total_features})
        MessageStream::Write(out, count);
    MessageStream::Write(out, lake);
    MessageStream::Write(out, sea);
    for (Id edge : {boundaries.east, boundaries.north, boundaries.south, boundaries.west})
        MessageStream::Write(out, edge);
    MessageStream::Write(out, sum);
    stream.WriteFeatureCounts(out, feature_counts);
    stream.text.Write(out, name);
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Territory::Read(std::istream& in, const TerritoryStream& stream) {
    Reset(stream.defs);
    Id version;
    MessageStream::Read(in, version);
    if (version != 2) throw std::runtime_error("unsupported territory version");
    MessageStream::Read(in, id);
    stream.ReadClass(in, primary);
    MessageStream::Read(in, plots);
    MessageStream::Read(in, coastal);
    MessageStream::Read(in, coastal_rough);
    MessageStream::Read(in, river_edges);
    MessageStream::Read(in, natural_wonders);
    MessageStream::Read(in, total_features);
    MessageStream::Read(in, lake);
    MessageStream::Read(in, sea);
    MessageStream::Read(in, boundaries.east);
    MessageStream::Read(in, boundaries.north);
    MessageStream::Read(in, boundaries.south);
    MessageStream::Read(in, boundaries.west);
    MessageStream::Read(in, sum);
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
void Territory::Initialize(std::uint32_t value, TerrainClass type, const GameCore::AI::ValueManager& defs) {
    Reset(defs);
    id = Id(value);
    primary = type;
    sum = {0, 0};
    centroid = {-1, -1};
    feature_counts.assign(defs.features.size(), 0);
}

// Linux XP2 RVA 0x2d04210
void Territory::Reset(const GameCore::AI::ValueManager& defs) {
    primary = TerrainClass::none;
    plots = coastal = coastal_rough = river_edges = natural_wonders = total_features = 0;
    lake = sea = false;
    boundaries.north = boundaries.south = boundaries.east = boundaries.west = 0;
    name = {};
    feature_counts.clear();
    feature_counts.assign(defs.features.size(), 0);
}

// Linux XP2 RVA 0x2d04280
void Territory::Uninitialize(const GameCore::AI::ValueManager& defs) { Reset(defs); }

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
void Territory::GetTopAndBottomLatitudes(const GameCore::Map::IInstance& map, Id* top, Id* bottom) const {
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
Id Territory::GetMaxLatitude(const GameCore::Map::IInstance& map) const {
    Id top, bottom;
    GetTopAndBottomLatitudes(map, &top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d04510
Id Territory::GetMinLatitude(const GameCore::Map::IInstance& map) const {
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

}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e380
Container::Container(const GameCore::Map::IInstance& grid) : map(grid) {}

// Linux XP2 RVA 0x2d1e1d0
const Container& Container::Get(const Simulation::Initialization::Initializer& game) {
    return Simulation::Map::Get(game).territories;
}

// Linux XP2 RVA 0x2d1e1f0
const Container& Container::Get(const GameCore::Map::Instance* parent) { return parent->territories; }

// Linux XP2 RVA 0x2d1e210
const Container& Container::Get(const GameCore::Map::Instance& parent) { return parent.territories; }

// Linux XP2 RVA 0x2d1e250
Container& Container::Edit(GameCore::Map::Instance* parent) { return parent->territories; }

// Linux XP2 RVA 0x2d1e270
Container& Container::Edit(GameCore::Map::Instance& parent) { return parent.territories; }

// Linux XP2 RVA 0x2ccef60
Simulation::Terrain::Id Container::GetCount() const { return Simulation::Terrain::Id(entries.size()); }

// Linux XP2 RVA 0x2d1e430
Simulation::Terrain::Id Container::GetLandCount() const {
    Simulation::Terrain::Id count = 0;
    for (const auto& [slot, t] : entries)
        count += t.GetPrimaryTerrainClass() != Simulation::Terrain::TerrainClass::water;
    return count;
}

// Linux XP2 RVA 0x2d1e4e0
Simulation::Terrain::Id Container::GetCountOfSize(Simulation::Terrain::Id minimum, bool land_only) const {
    Simulation::Terrain::Id count = 0;
    for (const auto& [slot, t] : entries)
        if (t.GetPlotCount() >= minimum && (!land_only || t.GetPrimaryTerrainClass() != Simulation::Terrain::TerrainClass::water))
            ++count;
    return count;
}

// Linux XP2 RVA 0x2d1e5c0
const Simulation::Terrain::Territory* Container::Get(Simulation::Terrain::Id id) const { return Find(id); }

// Linux XP2 RVA 0x2d1e5d0
Simulation::Terrain::Territory* Container::Get(Simulation::Terrain::Id id) { return const_cast<Simulation::Terrain::Territory*>(Find(id)); }

// Linux XP2 RVA 0x2d1e5e0
Simulation::Terrain::Territory* Container::Add() {
    Simulation::Terrain::Id slot;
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
    t.id = Simulation::Terrain::Id(serial | Simulation::Terrain::Hash(slot));
    return &t;
}

// Linux XP2 RVA 0x2d1e610
void Container::Remove(Simulation::Terrain::Id id) {
    const auto slot = std::uint16_t(id);
    if (entries.erase(slot)) recycled.push_back(slot);
}

// Linux XP2 RVA 0x2d1ea50
const Simulation::Terrain::Territory* Container::GetAtPlot(Simulation::Terrain::Id plot) const {
    if (Simulation::Terrain::Hash(plot) >= by_plot.size() || by_plot[plot] == -1) return nullptr;
    return Find(by_plot[plot]);
}

// Linux XP2 RVA 0x2d1eaa0
const Simulation::Terrain::Territory* Container::GetAtPlot(Simulation::PlotCoord p) const {
    return GetAtPlot(GetParent().GetPlotIndex(p));
}

// Linux XP2 RVA 0x2d1e620
const Simulation::Terrain::Territory* Container::First(Simulation::Terrain::Id& cursor, bool reverse) const {
    const auto last = entries.empty() ? 0 : Simulation::Terrain::Id(entries.rbegin()->first);
    cursor = reverse ? std::max(last, next_slot - 1) : 0;
    return Next(cursor, reverse);
}

// Linux XP2 RVA 0x2d1e640
Simulation::Terrain::Territory* Container::First(Simulation::Terrain::Id& cursor, bool reverse) {
    return const_cast<Simulation::Terrain::Territory*>(std::as_const(*this).First(cursor, reverse));
}

// Linux XP2 RVA 0x2d1e660
const Simulation::Terrain::Territory* Container::Next(Simulation::Terrain::Id& cursor, bool reverse) const {
    const auto last = std::max(entries.empty() ? 0 : Simulation::Terrain::Id(entries.rbegin()->first), next_slot - 1);
    while (reverse ? cursor >= 0 : cursor <= last) {
        const Simulation::Terrain::Id slot = cursor;
        cursor += reverse ? -1 : 1;
        if (const auto* t = Find(slot)) return t;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d1e680
Simulation::Terrain::Territory* Container::Next(Simulation::Terrain::Id& cursor, bool reverse) {
    return const_cast<Simulation::Terrain::Territory*>(std::as_const(*this).Next(cursor, reverse));
}

// Linux XP2 RVA 0x2d1e6a0
const Simulation::Terrain::Territory* Container::FindLargest(bool water) const {
    const Simulation::Terrain::Territory* largest = nullptr;
    Simulation::Terrain::Id size = 0;
    for (const auto& [slot, t] : entries) {
        if ((t.GetPrimaryTerrainClass() == Simulation::Terrain::TerrainClass::water) != water) continue;
        if (t.GetPlotCount() > size) {
            size = t.GetPlotCount();
            largest = &t;
        }
    }
    return largest;
}

// Linux XP2 RVA 0x2d1e770
Simulation::Terrain::Id Container::GetSizeNthSmallest(Simulation::Terrain::Id n, bool must_be_land) {
    if (n <= 0 || n > GetCount()) return -1;
    // XP2 keeps water when the flag is set and compares sizes with signed greater-than.
    std::vector<Simulation::Terrain::Id> sizes;
    sizes.reserve(entries.size());
    for (const auto& [slot, t] : entries)
        if (!must_be_land || t.GetPrimaryTerrainClass() == Simulation::Terrain::TerrainClass::water)
            sizes.push_back(t.GetPlotCount());
    if (n > Simulation::Terrain::Id(sizes.size())) return -1;
    std::ranges::sort(sizes, std::greater{});
    return sizes[n - 1];
}

// Linux XP2 RVA 0x2d1e8f0
void Container::Initialize() {
    by_plot.assign(map.GetPlotCount(), -1);
}

// Linux XP2 RVA 0x2d1e940
void Container::Uninitialize() {
    entries.clear();
    recycled.clear();
    serial = next_slot = 0;
    by_plot.clear();
}

// Linux XP2 RVA 0x2d1e970
void Container::Reset() {
    by_plot.assign(map.GetPlotCount(), -1);
    entries.clear();
    recycled.clear();
    serial = next_slot = 0;
}

// Linux XP2 RVA 0x2d1fee0
const GameCore::Map::IInstance& Container::GetParent() const { return map; }

// Linux XP2 RVA 0x2d1f500
const Simulation::Terrain::Territory* Container::Find(Simulation::Terrain::Id id) const {
    if (id == -1) return nullptr;
    const auto it = entries.find(RecycledIDContainer<Simulation::Terrain::Territory>::Slot(id));
    return it == entries.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2d1ead0
Simulation::Terrain::Territory* Container::EditAtPlot(Simulation::Terrain::Id plot) {
    if (Simulation::Terrain::Hash(plot) >= by_plot.size() || by_plot[plot] == -1) return nullptr;
    return Get(by_plot[plot]);
}

// Linux XP2 RVA 0x2d1eb20
Simulation::Terrain::Territory* Container::EditAtPlot(Simulation::PlotCoord location) {
    return EditAtPlot(GetParent().GetPlotIndex(location));
}

// Linux XP2 RVA 0x2d1eb50
void Container::SetAtPlot(Simulation::Terrain::Id plot, const Simulation::Terrain::Territory& territory) {
    if (Simulation::Terrain::Hash(plot) < by_plot.size()) by_plot[plot] = territory.GetID();
}

// Linux XP2 RVA 0x2d1eb90
void Container::SetAtPlot(Simulation::PlotCoord location, const Simulation::Terrain::Territory& territory) {
    SetAtPlot(GetParent().GetPlotIndex(location), territory);
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df0100
void Manager::Initialize(const GameCore::Map::IInstance* map) {
    parent = map;
    Reset();
}

// Linux XP2 RVA 0x2df0110
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2df2770
const GameCore::Map::IInstance* Manager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    deserts.clear();
    mountains.clear();
    lakes.clear();
    oceans.clear();
    seas.clear();
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x2df1410
bool IsNamedTerritoryInList(std::span<const NamedTerritory> list, Id type) {
    return std::ranges::find(list, type, &NamedTerritory::type) != list.end();
}

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df1220
bool Manager::IsDesertInGame(Simulation::Terrain::Id type) const {
    return Simulation::Terrain::IsNamedTerritoryInList(deserts, type);
}

// Linux XP2 RVA 0x2df1380
bool Manager::IsMountainInGame(Simulation::Terrain::Id type) const {
    return Simulation::Terrain::IsNamedTerritoryInList(mountains, type);
}

// Linux XP2 RVA 0x2df13e0
bool Manager::IsLakeInGame(Simulation::Terrain::Id type) const {
    return Simulation::Terrain::IsNamedTerritoryInList(lakes, type);
}

// Linux XP2 RVA 0x2df13f0
bool Manager::IsOceanInGame(Simulation::Terrain::Id type) const {
    return Simulation::Terrain::IsNamedTerritoryInList(oceans, type);
}

// Linux XP2 RVA 0x2df1400
bool Manager::IsSeaInGame(Simulation::Terrain::Id type) const {
    return Simulation::Terrain::IsNamedTerritoryInList(seas, type);
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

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
Id choose_name(const NamePool& pool, std::span<const Hash> majors, Hash civ, GameCore::Random& gameplay,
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

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df0a20
Simulation::Terrain::Id Manager::ChooseDesertName(Simulation::Terrain::Hash civ, GameCore::Random& gameplay) const {
    return Simulation::Terrain::choose_name(desert_names, ever_alive_major_civs, civ, gameplay,
                       [&](Simulation::Terrain::Id type) { return IsDesertInGame(type); });
}

// Linux XP2 RVA 0x2df0820
Simulation::Terrain::Id Manager::ChooseMountainName(Simulation::Terrain::Hash civ, GameCore::Random& gameplay) const {
    return Simulation::Terrain::choose_name(mountain_names, ever_alive_major_civs, civ, gameplay,
                       [&](Simulation::Terrain::Id type) { return IsMountainInGame(type); });
}

// Linux XP2 RVA 0x2df0c20
Simulation::Terrain::Id Manager::ChooseLakeName(Simulation::Terrain::Hash civ, GameCore::Random& gameplay) const {
    return Simulation::Terrain::choose_name(lake_names, ever_alive_major_civs, civ, gameplay,
                       [&](Simulation::Terrain::Id type) { return IsLakeInGame(type); });
}

// Linux XP2 RVA 0x2df1020
Simulation::Terrain::Id Manager::ChooseOceanName(Simulation::Terrain::Hash civ, GameCore::Random& gameplay) const {
    return Simulation::Terrain::choose_name(ocean_names, ever_alive_major_civs, civ, gameplay,
                       [&](Simulation::Terrain::Id type) { return IsOceanInGame(type); });
}

// Linux XP2 RVA 0x2df0e20
Simulation::Terrain::Id Manager::ChooseSeaName(Simulation::Terrain::Hash civ, GameCore::Random& gameplay) const {
    return Simulation::Terrain::choose_name(sea_names, ever_alive_major_civs, civ, gameplay,
                       [&](Simulation::Terrain::Id type) { return IsSeaInGame(type); });
}

// Linux XP2 RVA 0x2df0340
void Manager::DiscoverTerritory(Simulation::Terrain::Territory& territory, Simulation::Terrain::Id, Simulation::Terrain::Hash civ, GameCore::Random& gameplay) {
    if (!thresholds) return;
    const auto discover = [&](Simulation::Terrain::Id minimum, auto choose, auto& used, const Simulation::Terrain::NamePool& names) {
        if (territory.GetPlotCount() < minimum) return;
        const Simulation::Terrain::Id type = (this->*choose)(civ, gameplay);
        if (type == -1) return;
        used.push_back({type, territory.GetID(), civ});
        const auto row = std::ranges::find(names.definitions, type, &Simulation::Terrain::NamePool::Definition::type);
        if (row != names.definitions.end()) territory.SetName(row->name);
    };
    switch (territory.GetPrimaryTerrainClass()) {
    case Simulation::Terrain::TerrainClass::mountain:
        discover(thresholds->mountain, &Manager::ChooseMountainName, mountains, mountain_names);
        break;
    case Simulation::Terrain::TerrainClass::desert:
        discover(thresholds->desert, &Manager::ChooseDesertName, deserts, desert_names);
        break;
    case Simulation::Terrain::TerrainClass::water:
        if (territory.IsLake()) discover(thresholds->lake, &Manager::ChooseLakeName, lakes, lake_names);
        else if (territory.IsSea()) discover(thresholds->sea, &Manager::ChooseSeaName, seas, sea_names);
        else discover(thresholds->ocean, &Manager::ChooseOceanName, oceans, ocean_names);
        break;
    case Simulation::Terrain::TerrainClass::none:
    case Simulation::Terrain::TerrainClass::other: break;
    }
}

// Linux XP2 RVA 0x2d14690
GameCore::Random& Builder::GetRandom() const {
    return Simulation::Initialization::Generator::GetRandom(world.build.game.grants.game);
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x2d57e00
void ShuffleArray(std::span<Id> values, GameCore::Random& random) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        const auto offset = random.Get(std::uint16_t(values.size() - i));
        if (offset) std::swap(values[i], values[i + offset]);
    }
}

// Linux XP2 RVA 0x2d57890
void MakeShuffledArray(std::span<Id> values, GameCore::Random& random) {
    std::iota(values.begin(), values.end(), 0);
    ShuffleArray(values, random);
}

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d16920
bool Builder::HasCoastAtSECorner(const Simulation::Terrain::Plot& p) const {
    const auto& rules = world.build.yields;
    if (rules.plots.at(p.index).IsWater(rules.defs)) return true;
    for (Simulation::Terrain::Id d : {1, 2}) {
        const auto* other = rules.map.GetAdjacentPlot(p.location, d);
        if (other && rules.plots.at(other->index).IsWater(rules.defs)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d16800
const Simulation::Terrain::Plot* Builder::GetInlandCorner(const Simulation::Terrain::Plot& p) const {
    std::array<Simulation::Terrain::Id, 4> order;
    Simulation::Terrain::MakeShuffledArray(order, GetRandom());
    const auto& map = world.build.yields.map;
    constexpr Simulation::Terrain::Id directions[]{-1, 0, 5, 4};
    for (Simulation::Terrain::Id index : order) {
        const auto* other = index == 0 ? map.GetPlot(p.location)
                                      : map.GetAdjacentPlot(p.location, directions[index]);
        if (other && !HasCoastAtSECorner(*other)) return other;
    }
    return nullptr;
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x2cec430
Boundaries::Boundaries() : north(-1), south(-1), east(-1), west(-1) {}

}

namespace GameCore::Map::Continent {

// Linux XP2 RVA 0x2d01840
void Instance::Initialize(Simulation::Terrain::Id value, bool) {
    id = value;
    type = -1;
    plots = 0;
    fertility = 0;
}

// Linux XP2 RVA 0x2d01860
Simulation::Terrain::Id Instance::GetContinentType() const { return type; }

// Linux XP2 RVA 0x2d01870
void Instance::SetContinentType(Simulation::Terrain::Id value) { type = value; }

// Linux XP2 RVA 0x2d01880
void Instance::ChangePlotCount(Simulation::Terrain::Id delta) {
    if (delta) plots = Simulation::Terrain::Id(Simulation::Terrain::Hash(plots) + Simulation::Terrain::Hash(delta));
}

// Linux XP2 RVA 0x2d12ff0
void Instance::ChangeFertility(Simulation::Terrain::Hash delta) { fertility += delta; }

// Linux XP2 RVA 0x2cc4af0
const Simulation::Terrain::Boundaries& Instance::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d01890
void Instance::SetBoundaries(const Simulation::Terrain::Boundaries& value) { boundaries = value; }

} // namespace GameCore::Map::Continent

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2a48370
GameCore::Map::Continent::Instance* Builder::GetContinentInUse(Simulation::Terrain::Id type) {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(continents, type, &GameCore::Map::Continent::Instance::GetContinentType);
    return it == continents.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a483e0
GameCore::Map::Continent::Instance* Builder::AddContinentInUse(Simulation::Terrain::Id type) {
    if (type == -1) return nullptr;
    if (auto* previous = GetContinentInUse(type)) return previous;
    continents.emplace_back().SetContinentType(type);
    return &continents.back();
}

// Linux XP2 RVA 0x2d159f0
void Builder::SetContinentType(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id type) {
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

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

namespace {
Id search_radius(const GameCore::Map::IInstance& map) {
    const Id size = std::max(map.GetGridWidth(), map.GetGridHeight());
    return size / 2 + (size & 1);
}
} // namespace

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d194c0
Simulation::Terrain::Id Builder::FindClosestPrimaryContinent(Simulation::PlotCoord centroid,
        std::span<const std::pair<Simulation::Terrain::Id, Simulation::Terrain::Id>> landmass_continents) const {
    Simulation::Terrain::Id result = -1;
    Simulation::Terrain::Id best = INT32_MAX;
    for (const auto& [mass, continent] : landmass_continents) {
        const auto it = landmass_centroids.find(mass);
        if (it == landmass_centroids.end()) continue;
        const Simulation::Terrain::Id distance = world.build.yields.map.GetPlotDistance(centroid, it->second);
        if (distance < best) {
            best = distance;
            result = continent;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2d19770
void Builder::VisitContinent(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id& result) const {
    if (result != -1) return;
    const Simulation::Terrain::Id type = world.build.yields.plots.at(p.index).GetContinentType();
    if (type != -1) result = type;
}

// Linux XP2 RVA 0x2d17090
Simulation::Terrain::Id Builder::GetClosestContinentType(Simulation::PlotCoord origin) const {
    const auto& map = world.build.yields.map;
    const Simulation::Terrain::Id limit = Simulation::Terrain::search_radius(map);
    Simulation::Terrain::Id result = -1;
    for (Simulation::Terrain::Id ring = 1; ring <= limit && result == -1; ++ring)
        map.IterateRing(origin, ring, [&](const Simulation::Terrain::Plot* p) { VisitContinent(*p, result); });
    return result;
}

// Linux XP2 RVA 0x2d19880
void Builder::VisitWater(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id options, Simulation::Terrain::WaterSearch& result) const {
    const auto& rules = world.build.yields;
    const auto& tile = rules.plots.at(p.index);
    if (!tile.IsWater(rules.defs)) return;
    const bool lake = land.IsLake(p);
    auto& first = lake ? result.first_lake : result.first_sea;
    if (!(options & (lake ? Simulation::Terrain::WaterSearch::lake : Simulation::Terrain::WaterSearch::sea)) || first) return;
    const bool shallow = land.shallow_terrains.contains(tile.terrain);
    if (options & (shallow ? Simulation::Terrain::WaterSearch::shallow : Simulation::Terrain::WaterSearch::deep)) first = &p;
}

// Linux XP2 RVA 0x2d17170
Simulation::PlotCoord Builder::GetClosestWater(Simulation::PlotCoord origin, Simulation::Terrain::Id options, Simulation::Terrain::Id maximum) const {
    const auto& map = world.build.yields.map;
    Simulation::Terrain::Id limit = Simulation::Terrain::search_radius(map);
    if (maximum > 0) limit = std::min(limit, maximum);
    const Simulation::Terrain::Plot* fallback = nullptr;
    for (Simulation::Terrain::Id ring = 1; ring <= limit; ++ring) {
        Simulation::Terrain::WaterSearch found;
        map.IterateRing(origin, ring, [&](const Simulation::Terrain::Plot* p) { VisitWater(*p, options, found); });
        if (found.first_sea && !(options & Simulation::Terrain::WaterSearch::skip_sea)) return found.first_sea->location;
        // The 0x20 path also reads the lake slot at 0x2d172bd.
        if (!found.first_lake) continue;
        if (!(options & Simulation::Terrain::WaterSearch::defer_lake)) return found.first_lake->location;
        if (!fallback) fallback = found.first_lake;
    }
    return fallback ? fallback->location : Simulation::PlotCoord::Default();
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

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

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d173c0
void Builder::AnalyzeChokepoints() {
    recalculate_regions();
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x2d19af0
void ShuffleContinents(std::span<Id> values, GameCore::Random& random) {
    ShuffleArray(values, random);
}

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d17620
void Builder::StampContinentsByArea(Simulation::Terrain::Id count, Simulation::Terrain::Id minimum, std::span<Simulation::Terrain::Id> types) {
    build_continents(count, minimum, types);
}

// Linux XP2 RVA 0x2d173e0
void Builder::StampContinents(Simulation::Terrain::Id count, std::span<const Simulation::Terrain::Id> definitions) {
    count = std::max(count, 1);
    std::vector<Simulation::Terrain::Id> types(definitions.begin(), definitions.end());
    Simulation::Terrain::ShuffleContinents(types, GetRandom());
    Simulation::Terrain::Id minimum = land_plots / count / 3;
    if (areas.GetCountOfSize(minimum, true) == 0) {
        minimum = areas.GetSizeNthSmallest(count, true);
        if (minimum == -1 || areas.GetCountOfSize(minimum, true) < count) return;
    }
    StampContinentsByArea(count, minimum, types);
}

// Linux XP2 RVA 0x2d17390
Simulation::Terrain::Id Builder::GetFractalFlags() const {
    const auto& map = world.build.yields.map;
    return Simulation::Terrain::Id(map.IsWrapX()) + 2 * Simulation::Terrain::Id(map.IsWrapY());
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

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

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2bc9e80
bool Builder::IsRiverSide(const Simulation::Terrain::Plot& p) const {
    const auto& map = world.build.yields.map;
    auto it = edges.find(p.index);
    if (it == edges.end()) return false;
    for (Simulation::Terrain::Id d = 0; d < 6; ++d) {
        const auto* next = map.GetAdjacentPlot(p.location, d);
        if (next && it->second.IsRiverCrossing(map.GetDirectionToPlot(p.location, next->location)))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9f10
bool Builder::IsRiverAdjacent(const Simulation::Terrain::Plot& p) const {
    const auto& rules = world.build.yields;
    for (Simulation::Terrain::Id d = 0; d < 6; ++d) {
        const auto* next = rules.map.GetAdjacentPlot(p.location, d);
        if (next && rules.plots.at(next->index).river) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d17d50
bool Builder::NaturalWonderDistanceCheck(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id feature) const {
    const Simulation::Terrain::Id radius = features.at(feature).min_distance_wonder;
    const auto& rules = world.build.yields;
    return radius <= 0 || !Simulation::Terrain::in_range(rules.map, p, radius, [&](const Simulation::Terrain::Plot& candidate) {
        return rules.plots.at(candidate.index).IsNaturalWonder(rules.defs);
    });
}

// Linux XP2 RVA 0x2d17ee0
bool Builder::IsNearFeature(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id feature) const {
    const auto& rules = world.build.yields;
    const Simulation::Terrain::Id multiplier = Simulation::Terrain::Id(std::floor(avoid_feature_max_multiplier * 256));
    const Simulation::Terrain::Id count = Simulation::Terrain::Id(rules.map.GetPlotCount() << 8);
    const Simulation::Terrain::Id scaled = Simulation::Terrain::Id((std::int64_t{count} * multiplier) >> 8);
    const Simulation::Terrain::Id radius = std::min(avoid_feature_max_threshold, scaled >> 8);
    return radius > 0 && Simulation::Terrain::in_range(rules.map, p, radius, [&](const Simulation::Terrain::Plot& candidate) {
        return candidate.index != p.index && rules.plots.at(candidate.index).feature == feature;
    });
}

// Linux XP2 RVA 0x2d17660
bool Builder::CanHaveFeature(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id feature) const {
    return CanHaveFeature(p, Simulation::Terrain::FeatureParam(feature), {true, false});
}

// Linux XP2 RVA 0x2d176c0
bool Builder::CanHaveFeature(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options) const {
    if (param.type == -1) return true;
    const auto& rules = world.build.yields;
    const auto& plot = rules.plots.at(p.index);
    if (plot.feature != -1 && !options.ignore_existing) return false;
    if (plot.IsCity(rules.defs) || Simulation::Terrain::Hash(param.type) >= rules.defs.features.size()) return false;
    const auto& def = features.at(param.type);
    const auto& config = Simulation::Initialization::MapConfiguration::GetInstance(world.build.game.grants.game.config);
    if (!config.IsWorldBuilder() || def.follow_rules_in_wb) {
        const bool river = plot.river || IsRiverSide(p);
        const bool coast = world.build.game.IsCoastalLand(p, -1);
        if (coast ? def.no_coast : def.coast) return false;
        if (def.no_river && (plot.river || IsRiverAdjacent(p))) return false;
        if (def.requires_river && !river) return false;
        if (land.IsLake(p) && !def.lake) return false;

        std::array<const Simulation::Terrain::Plot*, 6> adjacent{};
        for (Simulation::Terrain::Id d = 0; d < 6; ++d) adjacent[d] = rules.map.GetAdjacentPlot(p.location, d);
        const auto any = [&](auto matches) {
            return std::ranges::any_of(adjacent, [&](const Simulation::Terrain::Plot* other) {
                return other && matches(*other);
            });
        };
        if (def.no_adjacent_features && any([&](const Simulation::Terrain::Plot& other) {
            return rules.plots.at(other.index).feature != -1;
        })) return false;
        if (def.lake && any([&](const Simulation::Terrain::Plot& other) { return land.IsLake(other); })) return false;

        const auto is_land = [&](const Simulation::Terrain::Plot& other) {
            return !rules.plots.at(other.index).IsWater(rules.defs);
        };
        if (def.max_distance_land > 0 && !Simulation::Terrain::in_range(rules.map, p, def.max_distance_land, is_land))
            return false;
        if (def.min_distance_land >= 2 && Simulation::Terrain::in_range(rules.map, p, def.min_distance_land, is_land, true))
            return false;
        if (!NaturalWonderDistanceCheck(p, param.type)) return false;
        const auto matches = [&](const auto& list, auto field) {
            return any([&](const Simulation::Terrain::Plot& other) { return Simulation::Terrain::contains(list, rules.plots.at(other.index).*field); });
        };
        if (!def.adjacent_terrains.empty() && !matches(def.adjacent_terrains, &Simulation::PlotYield::Plot::terrain))
            return false;
        if (!def.adjacent_features.empty() && !matches(def.adjacent_features, &Simulation::PlotYield::Plot::feature))
            return false;
        if (matches(def.not_adjacent_terrains, &Simulation::PlotYield::Plot::terrain)) return false;
    }
    if (def.tiles >= 2 && options.check_multi_tiled && !CanHaveMultiTiled(p, param, options))
        return false;
    for (Simulation::Terrain::Id type : def.not_near_features)
        if (type != -1 && IsNearFeature(p, type)) return false;
    return Simulation::Terrain::Hash(plot.terrain) >= rules.defs.terrains.size() ||
           Simulation::Terrain::contains(def.valid_terrains, plot.terrain) || (def.lake && land.IsLake(p));
}

// Linux XP2 RVA 0x2d17e70
bool Builder::CanHaveMultiTiled(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options) const {
    std::vector<Simulation::Terrain::Id> plots;
    return GetMultiTileFeaturePlotList(p, param, options, plots);
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

// Linux XP2 RVA 0x2d19650
bool ContainsIndex(Id index, std::span<const Id> plots) {
    return std::ranges::find(plots, index) != plots.end();
}

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d195a0
bool Builder::HasAdjacentLake(const std::vector<Simulation::Terrain::Id>& plots) const {
    const auto& map = world.build.yields.map;
    for (Simulation::Terrain::Id id : plots) {
        for (Simulation::Terrain::Id direction = 0; direction < 6; ++direction) {
            const auto* other = map.GetAdjacentPlot(map.GetPlotXY(id), direction);
            if (other && !Simulation::Terrain::ContainsIndex(other->index, plots) && land.IsLake(*other)) return true;
        }
    }
    return false;
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

namespace {

// Each step starts at a previously accepted plot and rotates from the requested direction.
struct Step { Id from, turn; };

bool try_steps(const GameCore::Map::Terrain::Builder& builder, PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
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

using Shape = bool (GameCore::Map::Terrain::Builder::*)(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;

bool try_shape(const GameCore::Map::Terrain::Builder& builder, PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
               std::vector<Id>& out, Shape shape) {
    if (param.direction != -1) return (builder.*shape)(origin, param, options, out);
    for (Id d = 0; d < 6; ++d)
        if ((builder.*shape)(origin, {param.type, d}, options, out)) return true;
    return false;
}

} // namespace

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d18b10
bool Builder::TwoAdjacent(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                          std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_shape(*this, origin, param, options, out, &Builder::TryTwoAdjacent);
}

// Linux XP2 RVA 0x2d18bd0
bool Builder::TryTwoAdjacent(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                             std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_steps(*this, origin, param, options, out, {{0, 0}}, true);
}

// Linux XP2 RVA 0x2d18c70
bool Builder::ThreeAdjacent(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                            std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_shape(*this, origin, param, options, out, &Builder::TryThreeAdjacent);
}

// Linux XP2 RVA 0x2d18d20
bool Builder::TryThreeAdjacent(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                               std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_steps(*this, origin, param, options, out, {{0, 0}, {1, 0}}, false);
}

// Linux XP2 RVA 0x2d18e40
bool Builder::ThreeTriangle(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                            std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_shape(*this, origin, param, options, out, &Builder::TryThreeTriangle);
}

// Linux XP2 RVA 0x2d18f00
bool Builder::TryThreeTriangle(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                               std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_steps(*this, origin, param, options, out, {{0, 0}, {0, 1}}, true);
}

// Linux XP2 RVA 0x2d19020
bool Builder::FourL(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                    std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_shape(*this, origin, param, options, out, &Builder::TryFourL);
}

// Linux XP2 RVA 0x2d190d0
bool Builder::TryFourL(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                       std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_steps(*this, origin, param, options, out, {{0, 0}, {1, 0}, {0, -1}}, false);
}

// Linux XP2 RVA 0x2d19260
bool Builder::FourParallelogram(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                                std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_shape(*this, origin, param, options, out, &Builder::TryFourParallelogram);
}

// Linux XP2 RVA 0x2d19320
bool Builder::TryFourParallelogram(Simulation::PlotCoord origin, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                                   std::vector<Simulation::Terrain::Id>& out) const {
    return Simulation::Terrain::try_steps(*this, origin, param, options, out, {{0, 0}, {0, 1}, {2, 0}}, true);
}

// Linux XP2 RVA 0x2d161c0
bool Builder::GetFeaturePlacementPlotList(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                                          std::vector<Simulation::Terrain::Id>& out) const {
    const auto* p = world.build.yields.map.GetPlot(x, y);
    if (p) return GetFeaturePlacementPlotList(*p, param, options, out);
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2d16210
bool Builder::GetFeaturePlacementPlotList(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                                          std::vector<Simulation::Terrain::Id>& out) const {
    out.clear();
    const Simulation::Terrain::Id type = FindFeature(param.type);
    if (type == -1) return false;
    if (features.at(type).tiles >= 2) return GetMultiTileFeaturePlotList(p, param, options, out);
    out.push_back(p.index);
    return true;
}

// Linux XP2 RVA 0x2d16520
bool Builder::GetFeaturePlotList(Simulation::Terrain::Id x, Simulation::Terrain::Id y, std::vector<Simulation::Terrain::Id>& out) const {
    const auto* p = world.build.yields.map.GetPlot(x, y);
    if (p) return GetFeaturePlotList(*p, out);
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2d16550
bool Builder::GetFeaturePlotList(const Simulation::Terrain::Plot& p, std::vector<Simulation::Terrain::Id>& out) const {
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
bool Builder::GetMultiTileFeaturePlotList(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param, Simulation::Terrain::FeatureCheckOptions options,
                                          std::vector<Simulation::Terrain::Id>& out) const {
    out.clear();
    const auto& def = features.at(param.type);
    options.check_multi_tiled = false;
    if (!CanHaveFeature(p, param, options)) return false;
    out.push_back(p.index);
    const auto& placement = def.custom_placement;
    if (param.direction == -1 && !placement.empty() &&
        Simulation::Initialization::MapConfiguration::GetInstance(world.build.game.grants.game.config).IsWorldBuilder()) {
        const Simulation::Terrain::Id result = custom_placement(p, param.type, placement, out);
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

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

namespace {

bool local_edge(Id direction) { return direction >= 1 && direction <= 3; }

std::uint8_t edge_bit(Id direction) {
    return std::uint8_t(1u << (local_edge(direction) ? direction : (direction + 3) % 6));
}

} // namespace

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2bc9c10
void Builder::UpdateRiverCrossing(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d) {
    if (d == -1) return;
    auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    auto& tile = rules.plots.at(p.index);
    auto& state = edges[p.index];
    bool crosses = false;
    if (!other || (!rules.plots.at(other->index).IsWater(rules.defs) && !tile.IsWater(rules.defs))) {
        if (Simulation::Terrain::local_edge(d)) crosses = state.rivers & Simulation::Terrain::edge_bit(d);
        else if (other) crosses = edges[other->index].rivers & Simulation::Terrain::edge_bit(d);
    }
    if (crosses != state.IsRiverCrossing(d)) {
        state.river_crossings ^= 1 << d;
        state.river_count = std::int8_t(state.river_count + (crosses ? 1 : -1));
        tile.river = state.river_count > 0;
    }
}

// Linux XP2 RVA 0x2bc9d40
void Builder::UpdateRiverCrossing(const Simulation::Terrain::Plot& p) {
    for (Simulation::Terrain::Id d = 0; d < 6; ++d) UpdateRiverCrossing(p, d);
}

// Linux XP2 RVA 0x2bca080
void Builder::UpdateCliffCrossing(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d) {
    if (d == -1) return;
    const auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    if (!other) return;
    auto& state = edges[p.index];
    const bool shore = rules.plots.at(other->index).IsWater(rules.defs) !=
                       rules.plots.at(p.index).IsWater(rules.defs);
    const bool crosses = shore && (edges[Simulation::Terrain::local_edge(d) ? p.index : other->index].cliffs & Simulation::Terrain::edge_bit(d));
    if (crosses) state.cliff_crossings |= 1 << d;
    else state.cliff_crossings &= ~(1 << d);
}

// Linux XP2 RVA 0x2bca190
void Builder::UpdateCliffCrossing(const Simulation::Terrain::Plot& p) {
    for (Simulation::Terrain::Id d = 0; d < 6; ++d) UpdateCliffCrossing(p, d);
}

// Linux XP2 RVA 0x2d16ac0
void Builder::SendRiverChangedEvent(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d, bool added) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    const auto to = world.build.yields.map.GetAdjacentPlotLocation(p.location, d);
    if (edge_report) edge_report(added ? 0x2d1591e5 : 0x932ee748, p.location, d, to);
}

void Builder::SetRiver(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d, bool present, Simulation::Terrain::Id flow) {
    auto& state = edges[p.index];
    const auto mask = Simulation::Terrain::edge_bit(d);
    auto& previous = state.flow[d - 1];
    if (bool(state.rivers & mask) != present) {
        state.rivers ^= mask;
        UpdateRiverCrossing(p);
        const auto& map = world.build.yields.map;
        for (Simulation::Terrain::Id i = 0; i < 6; ++i)
            if (const auto* other = map.GetAdjacentPlot(p.location, i)) UpdateRiverCrossing(*other);
        const Simulation::Terrain::Id area = world.build.tiles.at(p.index).area;
        if (area != -1) area_river_edges[area] = Simulation::Terrain::add(area_river_edges[area], present ? 1 : -1);
        SendRiverChangedEvent(p, d, present);
    } else if (previous == flow) return;
    previous = std::int8_t(flow);
}

// Linux XP2 RVA 0x2d169c0
void Builder::SetNEOfRiver(const Simulation::Terrain::Plot& p, bool present, Simulation::Terrain::Id flow) {
    SetRiver(p, 3, present, flow);
}

// Linux XP2 RVA 0x2d16b50
void Builder::SetWOfRiver(const Simulation::Terrain::Plot& p, bool present, Simulation::Terrain::Id flow) {
    SetRiver(p, 1, present, flow);
}

// Linux XP2 RVA 0x2d16c50
void Builder::SetNWOfRiver(const Simulation::Terrain::Plot& p, bool present, Simulation::Terrain::Id flow) {
    SetRiver(p, 2, present, flow);
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

void RiverEdits::UpdateMembership(const Plot& p, MapTurn::RiverDirection d,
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
    UpdateMembership(p, MapTurn::RiverDirection::southwest, present, river);
}

// Linux XP2 RVA 0x2ccdf70
void RiverEdits::SetWOfRiver(const Plot& p, bool present, Id flow, std::optional<Id> river) {
    builder.SetWOfRiver(p, present, flow);
    UpdateMembership(p, MapTurn::RiverDirection::east, present, river);
}

// Linux XP2 RVA 0x2cce080
void RiverEdits::SetNWOfRiver(const Plot& p, bool present, Id flow, std::optional<Id> river) {
    builder.SetNWOfRiver(p, present, flow);
    UpdateMembership(p, MapTurn::RiverDirection::southeast, present, river);
}

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d16df0
void Builder::SendCliffChangedEvent(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d, bool added) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    const auto to = world.build.yields.map.GetAdjacentPlotLocation(p.location, d);
    if (edge_report) edge_report(added ? 0x1ee4173a : 0xbad6985f, p.location, d, to);
}

void Builder::SetCliff(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id d, bool present) {
    auto& state = edges[p.index];
    const auto mask = Simulation::Terrain::edge_bit(d);
    if (bool(state.cliffs & mask) == present) return;
    state.cliffs ^= mask;
    UpdateCliffCrossing(p);
    if (const auto* other = world.build.yields.map.GetAdjacentPlot(p.location, d))
        UpdateCliffCrossing(*other);
    SendCliffChangedEvent(p, d, present);
}

// Linux XP2 RVA 0x2d16d50
void Builder::SetNEOfCliff(const Simulation::Terrain::Plot& p, bool present) {
    SetCliff(p, 3, present);
}

// Linux XP2 RVA 0x2d16e80
void Builder::SetWOfCliff(const Simulation::Terrain::Plot& p, bool present) {
    SetCliff(p, 1, present);
}

// Linux XP2 RVA 0x2d16f20
void Builder::SetNWOfCliff(const Simulation::Terrain::Plot& p, bool present) {
    SetCliff(p, 2, present);
}

// Linux XP2 RVA 0x2d16fc0
void Builder::SetCliffOnEdge(const Simulation::Terrain::Plot* p, Simulation::Terrain::Id direction, bool present) {
    if (!p || direction == -1) return;
    const auto opposite = Simulation::Hexspace::Direction::TurnAround(direction);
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

void Builder::ClearEdges(const Simulation::Terrain::Plot& p, bool rivers) {
    const auto& map = world.build.yields.map;
    Simulation::Terrain::Id removed = 0;
    for (Simulation::Terrain::Id d : {3, 2, 1, 0, 5, 4}) {
        const auto* neighbor = map.GetAdjacentPlot(p.location, d);
        if (!neighbor) continue;
        auto& state = edges[Simulation::Terrain::local_edge(d) ? p.index : neighbor->index];
        auto& flags = rivers ? state.rivers : state.cliffs;
        if (!(flags & Simulation::Terrain::edge_bit(d))) continue;
        flags &= ~Simulation::Terrain::edge_bit(d);
        ++removed;
        if (edge_report) {
            auto to = neighbor->location;
            if (rivers && d == 0) to.y = to.x; // Two GetX calls at 0x2d14a25 and 0x2d14a2f.
            edge_report(rivers ? 0x932ee748 : 0xbad6985f, p.location, d, to);
        }
    }
    if (!rivers && !removed) return;
    const auto refresh = [&](const Simulation::Terrain::Plot& plot) {
        if (rivers) UpdateRiverCrossing(plot);
        else UpdateCliffCrossing(plot);
    };
    refresh(p);
    for (Simulation::Terrain::Id d = 0; d < 6; ++d)
        if (const auto* neighbor = map.GetAdjacentPlot(p.location, d)) refresh(*neighbor);
    const Simulation::Terrain::Id area = world.build.tiles.at(p.index).area;
    if (rivers && area != -1) area_river_edges[area] = Simulation::Terrain::add(area_river_edges[area], -removed);
}

// Linux XP2 RVA 0x2d14770
bool Builder::ApplyTerrainType(const Simulation::Terrain::Plot* p, Simulation::Terrain::Id key) {
    if (!p) return false;
    auto& rules = world.build.yields;
    auto& plot = rules.plots.at(p->index);
    const Simulation::Terrain::Id old = plot.terrain;
    if (old == key) return false;

    const auto& rows = rules.defs.terrains;
    const auto lookup = [&](Simulation::Terrain::Hash hash) {
        auto it = std::ranges::find(rows, hash, &GameCore::Definition::Terrain::hash);
        return it == rows.end() ? -1 : Simulation::Terrain::Id(it - rows.begin());
    };
    Simulation::Terrain::Id type = key;
    if (key != -1 && Simulation::Terrain::Hash(key) >= rows.size()) {
        type = Simulation::IsHash(key) ? lookup(key) : -1;
        if (type == -1) {
            type = lookup(0x83e7c630);
            if (type == -1 && !rows.empty()) type = 0;
            if (old == type) return false;
        }
    }

    const bool was_water = plot.IsWater(rules.defs);
    const bool water = type != -1 && rows[type].water;
    if (!was_water && old != -1 && water) {
        land_plots = Simulation::Terrain::add(land_plots, -1);
        if (!world_builder_active) {
            if (plot.river) ClearEdges(*p, true);
            ClearEdges(*p, false);
        }
    } else if (!water && (old == -1 || was_water)) {
        land_plots = Simulation::Terrain::add(land_plots, 1);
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
void Builder::SetTerrainType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id terrain) {
    SetTerrainType(world.build.yields.map.GetPlot(x, y), terrain);
}

// Linux XP2 RVA 0x2d146e0
void Builder::SetTerrainType(const Simulation::Terrain::Plot* p, Simulation::Terrain::Id terrain) {
    if (ApplyTerrainType(p, terrain)) ReportTerrain(*p, terrain);
}

// Linux XP2 RVA 0x2d15910
void Builder::SetTerrainType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id terrain, Simulation::Terrain::Id continent) {
    SetTerrainType(world.build.yields.map.GetPlot(x, y), terrain, continent);
}

// Linux XP2 RVA 0x2d15950
void Builder::SetTerrainType(const Simulation::Terrain::Plot* p, Simulation::Terrain::Id terrain, Simulation::Terrain::Id continent) {
    if (!ApplyTerrainType(p, terrain)) return;
    SetContinentType(*p, continent);
    ReportTerrain(*p, terrain);
}

void Builder::ReportTerrain(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id terrain) const {
    if (world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    if (world.terrain_report) world.terrain_report(0x13ae3a55, p.location, terrain);
    if (world.update_appeal) world.update_appeal(p);
}

Simulation::Terrain::Id Builder::FindFeature(Simulation::Terrain::Id key) const {
    const auto& rows = world.build.yields.defs.features;
    if (Simulation::Terrain::Hash(key) < rows.size() || key == -1) return key;
    auto it = std::ranges::find(rows, Simulation::Terrain::Hash(key), &GameCore::Definition::Feature::hash);
    return it == rows.end() ? -1 : Simulation::Terrain::Id(it - rows.begin());
}

// Linux XP2 RVA 0x2dd5ea0
Builder::VolcanoAt Builder::GetVolcanoAt(Simulation::Terrain::Id plot) const {
    const auto entry = volcano_by_plot.find(plot);
    if (entry == volcano_by_plot.end()) return {};
    if (!volcanoes) throw std::logic_error("missing volcano lists");
    const auto [wonder, index] = entry->second;
    if (wonder) return &volcanoes->wonders.at(index);
    return &volcanoes->normal.at(index);
}

// Linux XP2 RVA 0x2dd5dd0
bool Builder::IsVolcano(Simulation::Terrain::Id plot) const {
    return !std::holds_alternative<std::monostate>(GetVolcanoAt(plot));
}

// Linux XP2 RVA 0x2dd6c30
bool Builder::IsVolcanoInGame(Simulation::Terrain::Id type) const {
    if (!volcanoes) return false;
    return std::ranges::find(volcanoes->normal, type, &GameCore::Map::Feature::Volcano::type) != volcanoes->normal.end();
}

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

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
void Discovery::OnPlotVisibilityChanged(const Plot& p, Id player, GameCore::Player::ComponentID source, Id, bool) {
    auto& grants = builder.world.build.game.grants;
    auto& game = grants.game;
    if (!game.IsMajor(player)) return;
    const Hash civ = game.GetConfiguration(player).civilization;
    GameCore::Unit::Instance* unit = nullptr;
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
        const auto it = std::ranges::find(rows, GameCore::Utilities::MakeHash(name), &GameCore::Definition::Feature::hash);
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

}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dd3dd0
void Builder::AddVolcano(Simulation::Terrain::Id plot) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    if (!store_volcano_data) throw std::logic_error("missing normal volcano data binding");
    GameCore::Map::Feature::Volcano site;
    site.plot = plot;
    auto& list = volcanoes->normal;
    list.push_back(site);
    volcano_by_plot[plot] = {false, Simulation::Terrain::Hash(list.size() - 1)};
    store_volcano_data(list.back());
}

// Linux XP2 RVA 0x2dd6dc0
void Builder::AddNaturalWonderVolcano(const std::vector<Simulation::Terrain::Id>& plots, Simulation::Terrain::Id feature) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    GameCore::Map::Feature::NaturalWonderVolcano site;
    site.plots = plots;
    site.feature = feature;
    auto& list = volcanoes->wonders;
    list.push_back(site);
    for (Simulation::Terrain::Id plot : plots) volcano_by_plot[plot] = {true, Simulation::Terrain::Hash(list.size() - 1)};
}

// Linux XP2 RVA 0x2dd8310
void Builder::OnFeatureChanged(Simulation::Terrain::Id plot, Simulation::Terrain::Id feature, Simulation::Terrain::Id) {
    const Simulation::Terrain::Id index = FindFeature(feature);
    if (index == -1) return;
    const auto& def = features.at(index);
    if (def.tiles != 1 || !def.volcano) return;
    if (world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano({plot}, feature);
    else AddVolcano(plot);
}

// Linux XP2 RVA 0x2dd8400
void Builder::OnFeatureChanged(const std::vector<Simulation::Terrain::Id>& plots, Simulation::Terrain::Id feature, Simulation::Terrain::Id) {
    const Simulation::Terrain::Id index = FindFeature(feature);
    if (index != -1 && features.at(index).volcano && world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano(plots, feature);
}

// Linux XP2 RVA 0x2d16610
bool Builder::SetMultiTiledFeatureType(const std::vector<Simulation::Terrain::Id>& plots, Simulation::Terrain::FeatureParam param) {
    const Simulation::Terrain::Id index = FindFeature(param.type);
    if (index == -1) return false;
    const auto& rules = world.build.yields;
    const Simulation::Terrain::Id old = plots.empty() ? -1 : rules.plots.at(plots.front()).feature;
    for (Simulation::Terrain::Id id : plots) {
        const auto& p = *rules.map.GetPlot(id);
        world.RemoveFeature(p, 0);
        if (features.at(index).lake) SetTerrainType(&p, 15);
    }
    auto* parent = world.build.game.grants.game.map_instance;
    Simulation::Terrain::Hash slot = 1;
    if (!allocate_layout && parent && &parent->resources == &world) {
        slot = Simulation::Map::Edit(world.build.game.grants.game).EditFeaturePlots().AllocateLayout();
    } else {
        if (allocate_layout) slot = allocate_layout();
        else while (slot <= UINT16_MAX && world.layouts.contains(slot)) ++slot;
        if (!slot || slot > UINT16_MAX || !world.layouts.try_emplace(slot).second)
            throw std::logic_error("invalid feature layout allocation");
    }
    GameCore::Map::FeatureLayout layout{world.layouts.at(slot)};
    bool success = true;
    Simulation::Terrain::Hash position = 0;
    for (Simulation::Terrain::Id id : plots) {
        success &= ApplyFeatureType(*rules.map.GetPlot(id), param, ++position);
        layout.Add(id);
        world.feature_plots[id].layout = std::uint16_t(slot);
    }
    OnFeatureChanged(plots, param.type, old);
    return success;
}

// Linux XP2 RVA 0x2d15eb0
bool Builder::SetMultiTiledFeatureType(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param) {
    if (Simulation::Terrain::Hash(param.type) >= world.build.yields.defs.features.size()) return false;
    std::vector<Simulation::Terrain::Id> plots;
    return GetMultiTileFeaturePlotList(p, param, {true, true}, plots) &&
           SetMultiTiledFeatureType(plots, param);
}

// Linux XP2 RVA 0x2d15b60
bool Builder::ApplyFeatureType(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param, Simulation::Terrain::Hash position) {
    const Simulation::Terrain::Id type = FindFeature(param.type);
    if (param.type != -1) {
        if (type == -1) return false;
        const auto& def = features.at(type);
        if (!position && def.tiles >= 2) return SetMultiTiledFeatureType(p, {type, param.direction});
        if (def.tiles == 1 && def.lake) SetTerrainType(&p, 15);
    }

    auto& plot = world.build.yields.plots.at(p.index);
    const Simulation::Terrain::Id old = plot.feature;
    if (type == old) return true;
    if (old != -1) world.RemoveFeature(p, 0);
    plot.feature = std::int16_t(type);
    world.build.game.plots.at(p.index).feature = plot.feature;
    OnFeatureChanged(p.index, type, old);
    if (type != -1) {
        world.feature_plots[p.index].SetDirection(param.direction);
        if (position <= 1 && world.build.yields.defs.features[type].natural_wonder) {
            world.natural_wonders = Simulation::Terrain::add(world.natural_wonders, 1);
            const Simulation::Terrain::Id area = world.build.tiles.at(p.index).area;
            if (area != -1) world.area_wonders[area] = Simulation::Terrain::add(world.area_wonders[area], 1);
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
            const Simulation::Terrain::Id local = world.build.game.grants.game.local_observer;
            if (world.visibility.GetVisibility(local).GetRevealedState(p.index) == Simulation::Visibility::State::visible)
                world.terrain_report(0x878cd252, p.location, 2);
        }
        if (world.update_appeal) world.update_appeal(p);
    }
    return true;
}

// Linux XP2 RVA 0x2d15b30
bool Builder::SetFeatureType(const Simulation::Terrain::Plot& p, Simulation::Terrain::Id feature, Simulation::Terrain::Id direction) {
    return ApplyFeatureType(p, {feature, direction}, 0);
}

// Linux XP2 RVA 0x2d15ea0
bool Builder::SetFeatureType(const Simulation::Terrain::Plot& p, Simulation::Terrain::FeatureParam param) {
    return ApplyFeatureType(p, param, 0);
}

// Linux XP2 RVA 0x2d15af0
bool Builder::SetFeatureType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id type, Simulation::Terrain::Id direction) {
    const auto* plot = world.build.yields.map.GetPlot(x, y);
    return plot && SetFeatureType(*plot, type, direction);
}

// Linux XP2 RVA 0x2d15e60
bool Builder::SetFeatureType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::FeatureParam param) {
    const auto* plot = world.build.yields.map.GetPlot(x, y);
    return plot && SetFeatureType(*plot, param);
}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Continent {

// XP2 pending 0x2d01810
void Instance::Construct() {
    /* XP2 assembly
    0x2d01810: mov    eax,0xffffffff
    0x2d01815: mov    QWORD PTR [rdi+0x4],rax
    0x2d01819: mov    DWORD PTR [rdi+0xc],0x0
    0x2d01820: add    rdi,0x10
    0x2d01824: jmp    1e6af70 <GameCore::Map::Area::Boundaries::Boundaries()@plt>
    */
    ::xp2::unimplemented(0x2d01810);
}

// XP2 pending 0x2d01830
void Instance::Destruct() {
    /* XP2 assembly
    0x2d01830: ret
    */
    ::xp2::unimplemented(0x2d01830);
}

} // namespace GameCore::Map::Continent

namespace Simulation::Terrain {

// XP2 pending 0x2d45630
void FeatureParam::Construct() {
    /* XP2 assembly
    0x2d45630: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2d45637: ret
    */
    ::xp2::unimplemented(0x2d45630);
}

// XP2 pending 0x2cce670
FeatureCheckOptions::CheckMultiTiled & FeatureCheckOptions::CheckMultiTiled::Assign(bool bState) {
    /* XP2 assembly
    0x2cce670: mov    BYTE PTR [rdi],sil
    0x2cce673: mov    rax,rdi
    0x2cce676: ret
    */
    ::xp2::unimplemented(0x2cce670);
}

// XP2 pending 0x2cce6d0
FeatureCheckOptions::CheckMultiTiled::CheckMultiTiled(::xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value"> eValue) {
    /* XP2 assembly
    0x2cce6d0: mov    BYTE PTR [rdi],sil
    0x2cce6d3: ret
    */
    ::xp2::unimplemented(0x2cce6d0);
}

// XP2 pending 0x2d19c90
FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    /* XP2 assembly
    0x2d19c90: mov    al,BYTE PTR [rdi]
    0x2d19c92: ret
    */
    ::xp2::unimplemented(0x2d19c90);
}

// XP2 pending 0x2cce660
FeatureCheckOptions::IgnoreExistingFeature & FeatureCheckOptions::IgnoreExistingFeature::Assign(bool bState) {
    /* XP2 assembly
    0x2cce660: mov    BYTE PTR [rdi],sil
    0x2cce663: mov    rax,rdi
    0x2cce666: ret
    */
    ::xp2::unimplemented(0x2cce660);
}

// XP2 pending 0x2cce6e0
FeatureCheckOptions::IgnoreExistingFeature::IgnoreExistingFeature(::xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value"> eValue) {
    /* XP2 assembly
    0x2cce6e0: mov    BYTE PTR [rdi],sil
    0x2cce6e3: ret
    */
    ::xp2::unimplemented(0x2cce6e0);
}

// XP2 pending 0x2d19bb0
FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    /* XP2 assembly
    0x2d19bb0: mov    al,BYTE PTR [rdi]
    0x2d19bb2: ret
    */
    ::xp2::unimplemented(0x2d19bb0);
}

} // namespace Simulation::Terrain

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2ccea80
void Manager::ClearCoastalFlooding(Simulation::WorkerCityID city) {
    EditCoastalLowlands().ClearCoastalFlooding(city);
}

// Linux XP2 RVA 0x2deda40
const Manager& Manager::Get(const GameCore::Map::Instance* parent) {
    return *parent->terrain_manager;
}

// Linux XP2 RVA 0x2deda60
const Manager& Manager::Get(const GameCore::Map::Instance& parent) {
    return *parent.terrain_manager;
}

// Linux XP2 RVA 0x2dedaa0
Manager& Manager::Edit(GameCore::Map::Instance* parent) {
    return *parent->terrain_manager;
}

// Linux XP2 RVA 0x2dedac0
Manager& Manager::Edit(GameCore::Map::Instance& parent) {
    return *parent.terrain_manager;
}

// XP2 pending 0x2dedae0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2dedae0: push   r15
    0x2dedae2: push   r14
    0x2dedae4: push   r12
    0x2dedae6: push   rbx
    0x2dedae7: sub    rsp,0x38
    0x2dedaeb: mov    rbx,rsi
    0x2dedaee: mov    r14,rdi
    0x2dedaf1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2dedaf6: mov    r15,rax
    0x2dedaf9: mov    r12,rsp
    0x2dedafc: mov    rdi,r12
    0x2dedaff: mov    rsi,rbx
    0x2dedb02: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2dedb07: mov    rdi,r15
    0x2dedb0a: mov    rsi,r14
    0x2dedb0d: mov    rdx,r12
    0x2dedb10: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2dedb15: mov    rcx,QWORD PTR [rip+0xd1d9bc]        # 3b0b4d8 <GameCore::Map::Terrain::Manager::ms_uiComponentIndex-0xf51bc>
    0x2dedb1c: mov    DWORD PTR [rcx],eax
    0x2dedb1e: mov    rdi,rsp
    0x2dedb21: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2dedb26: add    rsp,0x38
    0x2dedb2a: pop    rbx
    0x2dedb2b: pop    r12
    0x2dedb2d: pop    r14
    0x2dedb2f: pop    r15
    0x2dedb31: ret
    0x2dedb32: mov    rbx,rax
    0x2dedb35: mov    rdi,rsp
    0x2dedb38: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2dedb3d: mov    rdi,rbx
    0x2dedb40: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dedae0);
}

// XP2 pending 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dedb50: push   rbp
    0x2dedb51: push   r14
    0x2dedb53: push   rbx
    0x2dedb54: mov    rbp,rdi
    0x2dedb57: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dedb5c: mov    r14d,eax
    0x2dedb5f: lea    rdx,[rip+0x1af72d]        # 2f9d293 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x63>
    0x2dedb66: mov    edi,0x1f8
    0x2dedb6b: mov    ecx,0x118
    0x2dedb70: mov    r8d,0x33
    0x2dedb76: xor    r9d,r9d
    0x2dedb79: mov    esi,r14d
    0x2dedb7c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dedb81: mov    rbx,rax
    0x2dedb84: mov    rdi,rbx
    0x2dedb87: mov    rsi,rbp
    0x2dedb8a: call   1e8cfa0 <GameCore::Map::Terrain::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2dedb8f: mov    rax,rbx
    0x2dedb92: pop    rbx
    0x2dedb93: pop    r14
    0x2dedb95: pop    rbp
    0x2dedb96: ret
    0x2dedb97: mov    rbp,rax
    0x2dedb9a: lea    rdx,[rip+0x1af6f2]        # 2f9d293 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x63>
    0x2dedba1: mov    ecx,0x118
    0x2dedba6: mov    r8d,0x33
    0x2dedbac: xor    r9d,r9d
    0x2dedbaf: mov    rdi,rbx
    0x2dedbb2: mov    esi,r14d
    0x2dedbb5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dedbba: mov    rdi,rbp
    0x2dedbbd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dedb50);
}

// XP2 pending 0x2df0190
bool Manager::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2df0190: push   rbp
    0x2df0191: push   r15
    0x2df0193: push   r14
    0x2df0195: push   r12
    0x2df0197: push   rbx
    0x2df0198: sub    rsp,0x10
    0x2df019c: mov    r14,rsi
    0x2df019f: mov    rbx,rdi
    0x2df01a2: lea    rsi,[rsp+0xc]
    0x2df01a7: mov    rdi,r14
    0x2df01aa: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2df01af: lea    r15,[rbx+0xb0]
    0x2df01b6: mov    rdi,r15
    0x2df01b9: call   1f3af60 <GameCore::Map::Terrain::CoastalLowlandDataHandler::EditList()@plt>
    0x2df01be: mov    r12,rax
    0x2df01c1: mov    ebp,DWORD PTR [rsp+0xc]
    0x2df01c5: mov    DWORD PTR [rsp+0x8],0x2
    0x2df01cd: mov    rdi,r15
    0x2df01d0: call   1f3af60 <GameCore::Map::Terrain::CoastalLowlandDataHandler::EditList()@plt>
    0x2df01d5: lea    rcx,[rsp+0x8]
    0x2df01da: mov    rdi,r14
    0x2df01dd: mov    rsi,r12
    0x2df01e0: mov    edx,ebp
    0x2df01e2: mov    r8,rax
    0x2df01e5: call   1e38ba0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&>(Serialization::IStream&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&, int, int&&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>&)@plt>
    0x2df01ea: lea    rsi,[rbx+0x108]
    0x2df01f1: mov    edx,DWORD PTR [rsp+0xc]
    0x2df01f5: mov    DWORD PTR [rsp+0x8],0x5
    0x2df01fd: lea    rcx,[rsp+0x8]
    0x2df0202: mov    rdi,r14
    0x2df0205: mov    r8,rsi
    0x2df0208: call   1e4c8f0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df020d: lea    rsi,[rbx+0x138]
    0x2df0214: mov    edx,DWORD PTR [rsp+0xc]
    0x2df0218: mov    DWORD PTR [rsp+0x8],0x5
    0x2df0220: lea    rcx,[rsp+0x8]
    0x2df0225: mov    rdi,r14
    0x2df0228: mov    r8,rsi
    0x2df022b: call   1f78e30 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0230: lea    rsi,[rbx+0x168]
    0x2df0237: mov    edx,DWORD PTR [rsp+0xc]
    0x2df023b: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0243: lea    rcx,[rsp+0x8]
    0x2df0248: mov    rdi,r14
    0x2df024b: mov    r8,rsi
    0x2df024e: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0253: lea    rsi,[rbx+0x198]
    0x2df025a: mov    edx,DWORD PTR [rsp+0xc]
    0x2df025e: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0266: lea    rcx,[rsp+0x8]
    0x2df026b: mov    rdi,r14
    0x2df026e: mov    r8,rsi
    0x2df0271: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df0276: add    rbx,0x1c8
    0x2df027d: mov    edx,DWORD PTR [rsp+0xc]
    0x2df0281: mov    DWORD PTR [rsp+0x8],0x6
    0x2df0289: lea    rcx,[rsp+0x8]
    0x2df028e: mov    rdi,r14
    0x2df0291: mov    rsi,rbx
    0x2df0294: mov    r8,rbx
    0x2df0297: call   1f77cb0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>&)@plt>
    0x2df029c: mov    al,0x1
    0x2df029e: add    rsp,0x10
    0x2df02a2: pop    rbx
    0x2df02a3: pop    r12
    0x2df02a5: pop    r14
    0x2df02a7: pop    r15
    0x2df02a9: pop    rbp
    0x2df02aa: ret
    */
    ::xp2::unimplemented(0x2df0190);
}

// XP2 pending 0x2df02b0
bool Manager::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2df02b0: push   r14
    0x2df02b2: push   rbx
    0x2df02b3: push   rax
    0x2df02b4: mov    rbx,rsi
    0x2df02b7: mov    r14,rdi
    0x2df02ba: lea    rsi,[rip+0x1ace8f]        # 2f9d150 <GameCore::Map::Terrain::Manager_CurrentVersion>
    0x2df02c1: mov    rdi,rbx
    0x2df02c4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2df02c9: lea    rdi,[r14+0xb0]
    0x2df02d0: call   1e0ffa0 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetList() const@plt>
    0x2df02d5: mov    rdi,rbx
    0x2df02d8: mov    rsi,rax
    0x2df02db: call   1e9aa60 <Serialization::OStream& Serialization::operator<< <GameCore::Map::Terrain::CoastalLowland>(Serialization::OStream&, eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator> const&)@plt>
    0x2df02e0: lea    rsi,[r14+0x108]
    0x2df02e7: mov    rdi,rbx
    0x2df02ea: call   1f85310 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df02ef: lea    rsi,[r14+0x138]
    0x2df02f6: mov    rdi,rbx
    0x2df02f9: call   1e75810 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df02fe: lea    rsi,[r14+0x168]
    0x2df0305: mov    rdi,rbx
    0x2df0308: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df030d: lea    rsi,[r14+0x198]
    0x2df0314: mov    rdi,rbx
    0x2df0317: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df031c: lea    rsi,[r14+0x1c8]
    0x2df0323: mov    rdi,rbx
    0x2df0326: call   1fb06a0 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager> const&)@plt>
    0x2df032b: mov    al,0x1
    0x2df032d: add    rsp,0x8
    0x2df0331: pop    rbx
    0x2df0332: pop    r14
    0x2df0334: ret
    */
    ::xp2::unimplemented(0x2df02b0);
}

// Linux XP2 RVA 0x2df1450
bool Manager::FillCache(Simulation::Terrain::Id plot, Simulation::Climate::Lowland* out) const {
    if (!out) return false;
    const auto* tile = GetCoastalLowlands().GetCoastalLowLand(plot);
    if (!tile) return false;
    *out = *tile;
    return true;
}

// XP2 pending 0x2df3290
// XP2 pending 0x2df3300
void Manager::Destruct() {
    /* XP2 assembly
    0x2df3290: push   rbx
    0x2df3291: mov    rbx,rdi
    0x2df3294: mov    rax,QWORD PTR [rip+0xd2ec65]        # 3b21f00 <vtable for GameCore::Map::Terrain::Manager+0x1c8c0>
    0x2df329b: add    rax,0x10
    0x2df329f: mov    QWORD PTR [rbx],rax
    0x2df32a2: lea    rdi,[rbx+0x1c8]
    0x2df32a9: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32ae: lea    rdi,[rbx+0x198]
    0x2df32b5: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32ba: lea    rdi,[rbx+0x168]
    0x2df32c1: call   1ef2870 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32c6: lea    rdi,[rbx+0x138]
    0x2df32cd: call   1f88090 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::MountainRange, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32d2: lea    rdi,[rbx+0x108]
    0x2df32d9: call   1eb4a60 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::Desert, eastl::allocator>, GameCore::Map::Terrain::Manager>::~FAutoVariable()@plt>
    0x2df32de: lea    rdi,[rbx+0xb0]
    0x2df32e5: call   1ecc910 <GameCore::Map::Terrain::CoastalLowlandDataModel::~CoastalLowlandDataModel()@plt>
    0x2df32ea: lea    rdi,[rbx+0x18]
    0x2df32ee: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2df32f3: mov    rdi,rbx
    0x2df32f6: pop    rbx
    0x2df32f7: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2df3300: push   rbx
    0x2df3301: mov    rbx,rdi
    0x2df3304: call   1eeaa20 <GameCore::Map::Terrain::Manager::~Manager()@plt>
    0x2df3309: mov    rdi,rbx
    0x2df330c: pop    rbx
    0x2df330d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2df3290);
}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Territory {

// XP2 pending 0x2d1e290
void Container::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2d1e290: push   r15
    0x2d1e292: push   r14
    0x2d1e294: push   r12
    0x2d1e296: push   rbx
    0x2d1e297: sub    rsp,0x38
    0x2d1e29b: mov    rbx,rsi
    0x2d1e29e: mov    r14,rdi
    0x2d1e2a1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1e2a6: mov    r15,rax
    0x2d1e2a9: mov    r12,rsp
    0x2d1e2ac: mov    rdi,r12
    0x2d1e2af: mov    rsi,rbx
    0x2d1e2b2: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2d1e2b7: mov    rdi,r15
    0x2d1e2ba: mov    rsi,r14
    0x2d1e2bd: mov    rdx,r12
    0x2d1e2c0: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d1e2c5: mov    rcx,QWORD PTR [rip+0xde7e7c]        # 3b06148 <GameCore::Map::Territory::Container::ms_uiComponentIndex-0xfa450>
    0x2d1e2cc: mov    DWORD PTR [rcx],eax
    0x2d1e2ce: mov    rdi,rsp
    0x2d1e2d1: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1e2d6: add    rsp,0x38
    0x2d1e2da: pop    rbx
    0x2d1e2db: pop    r12
    0x2d1e2dd: pop    r14
    0x2d1e2df: pop    r15
    0x2d1e2e1: ret
    0x2d1e2e2: mov    rbx,rax
    0x2d1e2e5: mov    rdi,rsp
    0x2d1e2e8: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1e2ed: mov    rdi,rbx
    0x2d1e2f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d1e290);
}

// XP2 pending 0x2d1e300
GameCore::Map::Territory::Container * Container::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2d1e300: push   rbp
    0x2d1e301: push   r14
    0x2d1e303: push   rbx
    0x2d1e304: mov    rbp,rdi
    0x2d1e307: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d1e30c: mov    r14d,eax
    0x2d1e30f: lea    rdx,[rip+0x26624a]        # 2f84560 <typeinfo name for GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1}+0x90>
    0x2d1e316: mov    edi,0x80
    0x2d1e31b: mov    ecx,0x15
    0x2d1e320: mov    r8d,0x33
    0x2d1e326: xor    r9d,r9d
    0x2d1e329: mov    esi,r14d
    0x2d1e32c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d1e331: mov    rbx,rax
    0x2d1e334: mov    rdi,rbx
    0x2d1e337: mov    rsi,rbp
    0x2d1e33a: call   1f4eb00 <GameCore::Map::Territory::Container::Container(GameCore::Map::IInstance*)@plt>
    0x2d1e33f: mov    rax,rbx
    0x2d1e342: pop    rbx
    0x2d1e343: pop    r14
    0x2d1e345: pop    rbp
    0x2d1e346: ret
    0x2d1e347: mov    rbp,rax
    0x2d1e34a: lea    rdx,[rip+0x26620f]        # 2f84560 <typeinfo name for GameCore::Message::Slot<GameCore::Map::Territory::Builder, void, GameCore::Configuration::MapSourceTypes>(GameCore::Map::Territory::Builder*, void (GameCore::Map::Territory::Builder::*)(GameCore::Configuration::MapSourceTypes))::{lambda(GameCore::Configuration::MapSourceTypes)#1}+0x90>
    0x2d1e351: mov    ecx,0x15
    0x2d1e356: mov    r8d,0x33
    0x2d1e35c: xor    r9d,r9d
    0x2d1e35f: mov    rdi,rbx
    0x2d1e362: mov    esi,r14d
    0x2d1e365: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d1e36a: mov    rdi,rbp
    0x2d1e36d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d1e300);
}

// XP2 pending 0x2d1e3e0
// XP2 pending 0x2d1e410
void Container::Destruct() {
    /* XP2 assembly
    0x2d1e3e0: push   rbx
    0x2d1e3e1: mov    rbx,rdi
    0x2d1e3e4: mov    rax,QWORD PTR [rip+0xdf6975]        # 3b14d60 <vtable for GameCore::Map::Territory::Container+0x20fd0>
    0x2d1e3eb: add    rax,0x10
    0x2d1e3ef: mov    QWORD PTR [rbx],rax
    0x2d1e3f2: lea    rdi,[rbx+0x60]
    0x2d1e3f6: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d1e3fb: lea    rdi,[rbx+0x18]
    0x2d1e3ff: call   1faf9c0 <RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2d1e404: mov    rdi,rbx
    0x2d1e407: pop    rbx
    0x2d1e408: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2d1e410: push   rbx
    0x2d1e411: mov    rbx,rdi
    0x2d1e414: call   1eb3a80 <GameCore::Map::Territory::Container::~Container()@plt>
    0x2d1e419: mov    rdi,rbx
    0x2d1e41c: pop    rbx
    0x2d1e41d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d1e3e0);
}

// XP2 pending 0x2d1e9d0
bool Container::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2d1e9d0: push   r14
    0x2d1e9d2: push   rbx
    0x2d1e9d3: push   rax
    0x2d1e9d4: mov    rbx,rsi
    0x2d1e9d7: mov    r14,rdi
    0x2d1e9da: lea    rsi,[rsp+0x4]
    0x2d1e9df: mov    rdi,rbx
    0x2d1e9e2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d1e9e7: lea    rsi,[r14+0x18]
    0x2d1e9eb: mov    rdi,rbx
    0x2d1e9ee: call   1ec8590 <Serialization::IStream& Serialization::operator>><GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>&)@plt>
    0x2d1e9f3: lea    rsi,[r14+0x60]
    0x2d1e9f7: mov    rdi,rbx
    0x2d1e9fa: call   1e804e0 <Serialization::IStream& Serialization::operator>><unsigned int>(Serialization::IStream&, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x2d1e9ff: mov    al,0x1
    0x2d1ea01: add    rsp,0x8
    0x2d1ea05: pop    rbx
    0x2d1ea06: pop    r14
    0x2d1ea08: ret
    */
    ::xp2::unimplemented(0x2d1e9d0);
}

// XP2 pending 0x2d1ea10
bool Container::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d1ea10: push   r14
    0x2d1ea12: push   rbx
    0x2d1ea13: push   rax
    0x2d1ea14: mov    rbx,rsi
    0x2d1ea17: mov    r14,rdi
    0x2d1ea1a: lea    rsi,[rip+0x265b9f]        # 2f845c0 <GameCore::Map::Territory::CurrentVersion>
    0x2d1ea21: mov    rdi,rbx
    0x2d1ea24: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d1ea29: lea    rsi,[r14+0x18]
    0x2d1ea2d: mov    rdi,rbx
    0x2d1ea30: call   1f323d0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u> const&)@plt>
    0x2d1ea35: lea    rsi,[r14+0x60]
    0x2d1ea39: mov    rdi,rbx
    0x2d1ea3c: call   1f24170 <Serialization::OStream& Serialization::operator<< <unsigned int>(Serialization::OStream&, eastl::vector<unsigned int, eastl::allocator> const&)@plt>
    0x2d1ea41: mov    al,0x1
    0x2d1ea43: add    rsp,0x8
    0x2d1ea47: pop    rbx
    0x2d1ea48: pop    r14
    0x2d1ea4a: ret
    */
    ::xp2::unimplemented(0x2d1ea10);
}

} // namespace GameCore::Map::Territory
