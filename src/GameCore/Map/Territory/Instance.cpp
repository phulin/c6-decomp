#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Serialization/MapStream.hpp"
#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <stdexcept>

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
std::ostream& TerritoryStream::WriteClass(std::ostream& out, GameCore::TerrainClassTypes type) const {
    WriteIndexToHash(out, Hash(type));
    return out;
}

// Linux XP2 RVA 0x2d4f0e0
std::istream& TerritoryStream::ReadClass(std::istream& in, GameCore::TerrainClassTypes& type) const {
    Hash key;
    MessageStream::Read(in, key);
    type = GameCore::TerrainClassTypes(ClassHashToIndex(key));
    return in;
}

} // namespace Simulation::Terrain

namespace GameCore::Map::Territory {

namespace {
int add(int a, int b) { return int(unsigned(a) + unsigned(b)); }
}

unsigned Instance::FeatureCount() const {
    if (definitions) return definitions->features.size();
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        throw std::logic_error("territory requires feature definitions");
    return Definitions::GetFeatureDefinitions().GetCount();
}

unsigned Instance::FeatureIndex(FeatureTypes type) const {
    if (definitions) return Simulation::Terrain::TerritoryStream{*definitions, {}}.FeatureHashToIndex(unsigned(type));
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        throw std::logic_error("territory requires feature definitions");
    return unsigned(Types::GetIndex(type));
}

// Linux XP2 RVA 0x2d03e90
bool Instance::Write(Serialization::OStream& out) const {
    if (!out.map) throw std::logic_error("territory requires terrain class hashes");
    const Simulation::Terrain::TerritoryStream stream{out.definitions, out.map->terrain_classes};
    out << 2 << id;
    stream.WriteClass(out.bytes, primary);
    out << plots << coastal << coastal_rough << river_edges << natural_wonders << total_features;
    out << lake << sea << boundaries.east << boundaries.north << boundaries.south << boundaries.west;
    Simulation::MessageStream::Write(out.bytes, sum);
    stream.WriteFeatureCounts(out.bytes, {feature_counts.data(), feature_counts.size()});
    Serialization::Write(out.bytes, name);
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Instance::Read(Serialization::IStream& in) {
    if (!in.map) throw std::logic_error("territory requires terrain class hashes");
    const Simulation::Terrain::TerritoryStream stream{in.definitions, in.map->terrain_classes};
    definitions = &in.definitions;
    geometry = &in.map->map.grid;
    Reset();
    int version;
    in >> version;
    if (version != 2) throw std::runtime_error("unsupported territory version");
    in >> id;
    stream.ReadClass(in.bytes, primary);
    in >> plots >> coastal >> coastal_rough >> river_edges >> natural_wonders >> total_features;
    in >> lake >> sea >> boundaries.east >> boundaries.north >> boundaries.south >> boundaries.west;
    Simulation::MessageStream::Read(in.bytes, sum);
    stream.ReadFeatureCounts(in.bytes, {feature_counts.data(), feature_counts.size()});
    Serialization::Read(in.bytes, name);
    centroid = plots ? PlotCoord{sum.x / plots, sum.y / plots} : PlotCoord{-1, -1};
    return true;
}

// Linux XP2 RVA 0x2d04540
Boundaries::Boundaries() : north(-1), south(-1), east(-1), west(-1) {}

// Linux XP2 RVA 0x2d04130
Instance::Instance() = default;

// Linux XP2 RVA 0x2d1f470
Instance::Instance(const Instance&) = default;

// Linux XP2 RVA 0x2d04190
Instance::~Instance() = default;

// Linux XP2 RVA 0x2d041b0
void Instance::Initialize(std::uint32_t value, TerrainClassTypes type) {
    Reset();
    id = int(value);
    primary = type;
    sum = {0, 0};
    centroid = {-1, -1};
    feature_counts.assign(FeatureCount(), 0);
}

// Linux XP2 RVA 0x2d04210
void Instance::Reset() {
    primary = TerrainClassTypes{-1};
    plots = coastal = coastal_rough = river_edges = natural_wonders = total_features = 0;
    lake = sea = false;
    boundaries.north = boundaries.south = boundaries.east = boundaries.west = 0;
    name = {};
    feature_counts.clear();
    feature_counts.assign(FeatureCount(), 0);
}

// Linux XP2 RVA 0x2d04280
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d04290
void Instance::ChangeCentroid(const PlotCoord& delta) {
    sum += delta;
    if (plots > 0) centroid = {sum.x / plots, sum.y / plots};
}

// Linux XP2 RVA 0x2ccf780
const PlotCoord& Instance::GetCentroid() const { return centroid; }

// Linux XP2 RVA 0x2d042c0
void Instance::ChangePlotCount(int delta) {
    // XP2 branches on the flags of ADD itself, including signed overflow.
    const bool positive = std::int64_t(plots) + delta > 0;
    plots = add(plots, delta);
    centroid = positive ? PlotCoord{sum.x / plots, sum.y / plots} : PlotCoord{-1, -1};
}

// Linux XP2 RVA 0x2d042f0
void Instance::ChangeCoastalPlotCount(int delta) { coastal = add(coastal, delta); }

// Linux XP2 RVA 0x2d04300
void Instance::ChangeCoastalHillMountainCount(int delta) { coastal_rough = add(coastal_rough, delta); }

// Linux XP2 RVA 0x2ccf720
int Instance::GetRiverEdgeCount() const { return river_edges; }

// Linux XP2 RVA 0x2d04310
void Instance::ChangeRiverEdgeCount(int delta) { river_edges = add(river_edges, delta); }

// Linux XP2 RVA 0x2ccf730
int Instance::GetTotalNaturalWonders() const { return natural_wonders; }

// Linux XP2 RVA 0x2d04320
void Instance::ChangeNaturalWonderCount(int delta) { natural_wonders = add(natural_wonders, delta); }

// Linux XP2 RVA 0x2d04330
int Instance::GetFeatureCount(FeatureTypes feature) const {
    if (feature == FeatureTypes{-1}) return 0;
    const unsigned index = FeatureIndex(feature);
    return index < feature_counts.size() ? feature_counts[index] : 0;
}

// Linux XP2 RVA 0x2ccf760
int Instance::GetTotalFeatures() const { return total_features; }

// Linux XP2 RVA 0x2d04370
void Instance::ChangeFeatureCount(FeatureTypes feature, int delta) {
    if (feature == FeatureTypes{-1}) return;
    const unsigned index = FeatureIndex(feature);
    if (index >= feature_counts.size()) return;
    feature_counts[index] = add(feature_counts[index], delta);
    total_features = add(total_features, delta);
}

// Linux XP2 RVA 0x2d043c0
void Instance::SetIsLake(bool value) { lake = value; }

// Linux XP2 RVA 0x2d043e0
void Instance::SetIsSea(bool value) { sea = value; }

// Linux XP2 RVA 0x2ccf770
const Boundaries& Instance::GetBoundaries() const { return boundaries; }

// Linux XP2 RVA 0x2d04400
void Instance::SetBoundaries(const Boundaries& value) { boundaries = value; }

// Linux XP2 RVA 0x2d04410
void Instance::GetTopAndBottomLatitudes(int* top, int* bottom) const {
    const auto* world = geometry ? nullptr : Context::Globals::GetMap();
    if (!geometry && !world) throw std::logic_error("territory latitude requires map geometry");
    const auto& map = geometry ? *geometry : world->grid;
    const auto height = map.GetGridHeight();
    if (!height) throw std::logic_error("territory latitude requires a nonempty grid");
    const bool vertical = !map.IsWrapX() && map.IsWrapY();
    const int high = int(unsigned(vertical ? boundaries.east : boundaries.north) * 100u) / height;
    const int low = int(unsigned(vertical ? boundaries.west : boundaries.south) * 100u) / height;
    const int upper = map.GetTopLatitude();
    const int lower = map.GetBottomLatitude();
    const auto latitude = [&](int percent) {
        const int value = add(lower, int(unsigned(percent) * (unsigned(upper) - unsigned(lower))) / 100);
        return value < 0 ? int(0u - unsigned(value)) : value;
    };
    const int low_latitude = latitude(low);
    if (top) *top = latitude(high);
    if (bottom) *bottom = low_latitude;
}

// Linux XP2 RVA 0x2d044f0
int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d04510
int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(top, bottom);
}

// Linux XP2 RVA 0x2ccf6f0
int Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2ccf700
TerrainClassTypes Instance::GetPrimaryTerrainClass() const { return primary; }

// Linux XP2 RVA 0x2ccf710
int Instance::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2ccf740
bool Instance::IsLake() const { return lake; }

// Linux XP2 RVA 0x2ccf750
bool Instance::IsSea() const { return sea; }

// Linux XP2 RVA 0x2bf1f60
const Localization::String& Instance::GetName() const { return name; }

// Linux XP2 RVA 0x2d04530
void Instance::SetName(const Localization::String& value) { name = value; }

} // namespace GameCore::Map::Territory
