#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "Serialization/MapStream.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"

#include <algorithm>
#include <sstream>

namespace {
namespace wire = Simulation::MessageStream;
using Serialization::IStream;
using Serialization::OStream;
using Simulation::Map::Hash;

template<class T>
T take(IStream& stream) {
    T value;
    wire::Read(stream.bytes, value);
    return value;
}

void version(IStream& stream, int expected) {
    if (take<int>(stream) != expected) throw std::runtime_error("unsupported map component version");
}

void write_type(OStream& out, std::span<const Hash> catalog, int type) {
    wire::Write(out.bytes, unsigned(type) < catalog.size() ? catalog[type] : UINT32_MAX);
}

int read_type(IStream& in, std::span<const Hash> catalog) {
    const auto hash = take<Hash>(in);
    if (hash < catalog.size()) return int(hash);
    const auto it = std::ranges::find(catalog, hash);
    return it == catalog.end() ? -1 : int(it - catalog.begin());
}

void write_rows(OStream& out, const auto& rows) {
    if (rows.size() > UINT32_MAX) throw std::length_error("map component vector");
    wire::Write(out.bytes, Hash(rows.size()));
    for (const auto& row : rows) {
        if constexpr (requires { wire::Write(out.bytes, row); }) wire::Write(out.bytes, row);
        else if constexpr (std::is_same_v<std::decay_t<decltype(row)>, FixedPointT<8>>)
            Serialization::Write(out.bytes, row);
        else out << row;
    }
}

void read_rows(IStream& in, auto& rows) {
    rows.clear();
    for (auto n = take<Hash>(in); n; --n) {
        rows.emplace_back();
        auto& row = rows.back();
        if constexpr (requires { wire::Read(in.bytes, row); }) wire::Read(in.bytes, row);
        else if constexpr (std::is_same_v<std::decay_t<decltype(row)>, FixedPointT<8>>)
            Serialization::Read(in.bytes, row);
        else in >> row;
    }
}

std::vector<Hash> yield_hashes(const GameCore::AI::ValueManager& defs) {
    std::vector<Hash> result;
    for (const auto& row : defs.yields) result.push_back(row.hash);
    return result;
}
} // namespace

template<class Parent, unsigned Version, unsigned NameSize>
class CoreComponentContainerWriter;

template<>
class CoreComponentContainerWriter<GameCore::Map::IInstance, 1, 256> {
    const Simulation::Components::Map* registry;
public:
    // Linux XP2 RVA 0x2a45ee0
    explicit CoreComponentContainerWriter(const GameCore::Map::IInstance* owner)
        : registry(static_cast<const Simulation::Components::Map*>(owner)) {}
    bool WriteComponents(Serialization::OStream&) const;
};

template<class Parent, unsigned Version, unsigned NameSize>
class CoreComponentContainerReader;

template<>
class CoreComponentContainerReader<GameCore::Map::IInstance, 1, 256> {
    Simulation::Components::Map* registry;
public:
    // Linux XP2 RVA 0x2a45d20
    explicit CoreComponentContainerReader(GameCore::Map::IInstance* owner)
        : registry(static_cast<Simulation::Components::Map*>(owner)) {}
    bool ReadComponents(Serialization::IStream&);
};

using MapWriter = CoreComponentContainerWriter<GameCore::Map::IInstance, 1, 256>;
using MapReader = CoreComponentContainerReader<GameCore::Map::IInstance, 1, 256>;

// Linux XP2 RVA 0x2a44660
bool Simulation::Components::Map::WriteComponents(Serialization::OStream& out) const {
    return MapWriter(this).WriteComponents(out);
}

// Linux XP2 RVA 0x2a44630
bool Simulation::Components::Map::ReadComponents(Serialization::IStream& in) {
    return MapReader(this).ReadComponents(in);
}

bool Simulation::Map::Stream::WriteComponents(Serialization::OStream& out) const {
    out.map = this;
    const auto* registry = map.game.components ? map.game.components->map.get() : nullptr;
    return registry ? registry->WriteComponents(out) : MapWriter(nullptr).WriteComponents(out);
}

bool Simulation::Map::Stream::ReadComponents(Serialization::IStream& in) const {
    in.map = this;
    auto* registry = map.game.components ? map.game.components->map.get() : nullptr;
    return registry ? registry->ReadComponents(in) : MapReader(nullptr).ReadComponents(in);
}

// Linux XP2 RVA 0x2a45ef0
bool MapWriter::WriteComponents(Serialization::OStream& out) const {
    wire::Write(out.bytes, 1u);
    wire::Write(out.bytes, registry ? registry->GetComponentCount() : 0u);
    if (!registry) return true;
    bool result = true;
    for (unsigned i = 0; i < registry->GetComponentCount(); ++i) {
        const auto* component = registry->GetComponentByIndex(i);
        if (!component) continue;
        const char* name = registry->GetComponentNameByIndex(i);
        if (!name) {
            wire::WriteString(out.bytes, "Unknown");
            wire::Write(out.bytes, 0u);
            continue;
        }
        wire::WriteString(out.bytes, name);
        std::ostringstream buffer;
        Serialization::OStream block{buffer, out.definitions, out.yields, out.map};
        result &= component->Write(block);
        const auto payload = buffer.view();
        if (payload.size() > UINT32_MAX) throw std::length_error("map component too large");
        wire::Write(out.bytes, Hash(payload.size()));
        if (!out.bytes.write(payload.data(), payload.size())) throw std::runtime_error("component write failed");
    }
    return result;
}

// Linux XP2 RVA 0x2a45d30
bool MapReader::ReadComponents(Serialization::IStream& in) {
    if (take<unsigned>(in) > 1) return true;
    bool result = true;
    for (auto count = take<Hash>(in); count; --count) {
        const auto length = take<Hash>(in);
        if (length >= 256) throw std::runtime_error("invalid map component name");
        std::string name(length, '\0');
        if (!in.bytes.read(name.data(), length)) throw std::runtime_error("short map component name");
        const auto size = take<Hash>(in);
        if (!registry) throw std::runtime_error("missing map component registry");
        auto* component = registry->EditComponentByName(name.c_str());
        if (!component) {
            if (in.bytes.ignore(size).gcount() != size) throw std::runtime_error("short unknown map component");
            continue;
        }
        // Give the component an exact bounded stream, including empty builders.
        std::string payload;
        char bytes[4096];
        for (unsigned left = size; left;) {
            const auto n = std::min(left, unsigned(sizeof bytes));
            if (!in.bytes.read(bytes, n)) throw std::runtime_error("short map component");
            payload.append(bytes, n);
            left -= n;
        }
        std::istringstream buffer(std::move(payload));
        Serialization::IStream block{buffer, in.definitions, in.yields, in.cities, in.map};
        result &= component->Read(block, size);
        if (buffer.peek() != EOF) throw std::runtime_error("trailing map component payload");
    }
    return result;
}

namespace Serialization {

// Linux XP2 RVA 0x2dd1bc0
OStream& operator<<(OStream& out, const GameCore::Map::Feature::Ice& row) {
    wire::Write(out.bytes, 2);
    wire::Write(out.bytes, row.m_iPlotIndex);
    write_type(out, out.map->events, int(row.m_eIceLossEvent));
    return out;
}

// Linux XP2 RVA 0x2dd1c00
IStream& operator>>(IStream& in, GameCore::Map::Feature::Ice& row) {
    version(in, 2);
    wire::Read(in.bytes, row.m_iPlotIndex);
    row.m_eIceLossEvent = GameCore::RandomEventTypes{read_type(in, in.map->events)};
    return in;
}

// Linux XP2 RVA 0x2dd1c60
OStream& operator<<(OStream& out, const GameCore::Map::Feature::Eruption& row) {
    wire::Write(out.bytes, 7);
    wire::Write(out.bytes, row.m_iTurn);
    wire::Write(out.bytes, row.m_iDuration);
    wire::Write(out.bytes, row.m_eSeverity);
    return out;
}

// Linux XP2 RVA 0x2dd1cb0
IStream& operator>>(IStream& in, GameCore::Map::Feature::Eruption& row) {
    version(in, 7);
    wire::Read(in.bytes, row.m_iTurn);
    wire::Read(in.bytes, row.m_iDuration);
    wire::Read(in.bytes, row.m_eSeverity);
    return in;
}

// Linux XP2 RVA 0x2dd1d20
OStream& operator<<(OStream& out, const GameCore::Map::Feature::Volcano& site) {
    wire::Write(out.bytes, 5);
    write_type(out, out.map->volcanoes, int(site.type));
    wire::Write(out.bytes, site.plot);
    wire::Write(out.bytes, site.discovering_civ);
    wire::Write(out.bytes, site.active_since);
    wire::WriteString(out.bytes, std::string(site.custom_name.c_str(), site.custom_name.GetLength()));
    write_rows(out, site.eruptions);
    write_rows(out, site.affected_plots);
    write_rows(out, site.periods_q8);
    write_rows(out, site.chances_q8);
    return out;
}

// Linux XP2 RVA 0x2dd1dc0
IStream& operator>>(IStream& in, GameCore::Map::Feature::Volcano& site) {
    version(in, 5);
    site.type = GameCore::NamedVolcanoTypes{read_type(in, in.map->volcanoes)};
    wire::Read(in.bytes, site.plot);
    wire::Read(in.bytes, site.discovering_civ);
    wire::Read(in.bytes, site.active_since);
    std::string name;
    wire::ReadString(in.bytes, name);
    site.custom_name.Assign(name.data(), name.size());
    read_rows(in, site.eruptions);
    read_rows(in, site.affected_plots);
    read_rows(in, site.periods_q8);
    read_rows(in, site.chances_q8);
    return in;
}

// Linux XP2 RVA 0x2dd20b0
OStream& operator<<(OStream& out, const GameCore::Map::Feature::NaturalWonderVolcano& site) {
    wire::Write(out.bytes, 5);
    out.map->WriteFeature(out.bytes, int(site.feature));
    write_rows(out, site.plots);
    write_rows(out, site.eruptions);
    return out;
}

// Linux XP2 RVA 0x2dd2100
IStream& operator>>(IStream& in, GameCore::Map::Feature::NaturalWonderVolcano& site) {
    version(in, 5);
    site.feature = GameCore::FeatureTypes{in.map->ReadFeature(in.bytes)};
    read_rows(in, site.plots);
    read_rows(in, site.eruptions);
    return in;
}

// Linux XP2 RVA 0x2de3dd0
OStream& operator<<(OStream& out, const GameCore::Map::River::Flood& row) {
    wire::Write(out.bytes, 5);
    wire::Write(out.bytes, row.start);
    wire::Write(out.bytes, row.duration);
    wire::Write(out.bytes, row.severity);
    wire::Write(out.bytes, row.prevented);
    return out;
}

// Linux XP2 RVA 0x2de3e30
IStream& operator>>(IStream& in, GameCore::Map::River::Flood& row) {
    version(in, 5);
    wire::Read(in.bytes, row.start);
    wire::Read(in.bytes, row.duration);
    wire::Read(in.bytes, row.severity);
    wire::Read(in.bytes, row.prevented);
    return in;
}

// Linux XP2 RVA 0x2de3ec0
OStream& operator<<(OStream& out, const GameCore::Map::River::Instance& row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2de3f80
IStream& operator>>(IStream& in, GameCore::Map::River::Instance& row) {
    row.Read(in);
    return in;
}
} // namespace Serialization

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de3ee0
void Instance::Write(Serialization::OStream& out) const {
    wire::Write(out.bytes, 4);
    write_type(out, out.map->rivers, int(type));
    wire::Write(out.bytes, id);
    write_rows(out, plots);
    write_rows(out, floodplains);
    wire::Write(out.bytes, discovering_civ);
    wire::WriteString(out.bytes, std::string(custom_name.c_str(), custom_name.GetLength()));
    write_rows(out, floods);
    write_rows(out, edges);
    write_rows(out, periods_q8);
    write_rows(out, chances_q8);
}

// Linux XP2 RVA 0x2de3fa0
void Instance::Read(Serialization::IStream& in) {
    version(in, 4);
    type = NamedRiverTypes{read_type(in, in.map->rivers)};
    wire::Read(in.bytes, id);
    read_rows(in, plots);
    read_rows(in, floodplains);
    wire::Read(in.bytes, discovering_civ);
    std::string name;
    wire::ReadString(in.bytes, name);
    custom_name.Assign(name.data(), name.size());
    read_rows(in, floods);
    read_rows(in, edges);
    read_rows(in, periods_q8);
    read_rows(in, chances_q8);
}

// Linux XP2 RVA 0x2de66e0
bool Manager::Write(Serialization::OStream& out) const {
    const auto& model = GetRiverModel();
    wire::Write(out.bytes, 4);
    wire::Write(out.bytes, model.next_id);
    wire::Write(out.bytes, model.GetNumRivers());
    for (const auto* row : model.rivers) {
        if (!row) throw std::runtime_error("null river");
        out << *row;
    }
    PlotIDs::Serialize(out.bytes, model.plot_river_ids, {});
    PlotIDs::Serialize(out.bytes, model.floodplain_river_ids, {});
    return true;
}

// Linux XP2 RVA 0x2de6450
bool Manager::Read(Serialization::IStream& in, unsigned) {
    version(in, 4);
    auto& model = EditRiverModel();
    wire::Read(in.bytes, model.next_id);
    for (auto n = take<unsigned>(in); n; --n) {
        auto row = std::make_unique<Instance>();
        in >> *row;
        model.owned.push_back(std::move(row));
        model.rivers.push_back(model.owned.back().get());
    }
    PlotIDs::Deserialize(in.bytes, model.plot_river_ids, {});
    PlotIDs::Deserialize(in.bytes, model.floodplain_river_ids, {});
    if (!model.next_id) {
        int maximum = 0;
        for (auto* row : model.rivers) maximum = std::max(maximum, row->GetID());
        model.next_id = int(unsigned(maximum) + 1u);
    }
    return true;
}

} // namespace GameCore::Map::River

namespace GameCore::Map::Feature {
namespace {
GameCore::Game::Climate::Manager* climate(const Manager& manager, const Simulation::Map::Stream& stream) {
    if (const auto* supplied = dynamic_cast<const Simulation::MapTurn::VolcanoManager*>(&manager))
        return &supplied->events.climate;
    auto* game = stream.map.game.components;
    return game ? GameCore::Game::Climate::Manager::Edit(*game) : nullptr;
}
} // namespace

// Linux XP2 RVA 0x2dd35a0
bool Manager::Write(Serialization::OStream& out) const {
    wire::Write(out.bytes, 7);
    const auto hashes = yield_hashes(out.definitions);
    const auto& live = out.map->map.build.yields.features;
    PlotYieldList fallback;
    fallback.values = live.fallback;
    SparsePlotData<PlotYieldList> extra;
    extra.Initialize(Rules().map.GetPlotCount(), fallback);
    for (int plot : yield_order) {
        const auto it = live.changes.find(plot);
        if (it != live.changes.end()) extra[plot].values = it->second;
    }
    for (const auto& [plot, values] : live.changes)
        if (!extra.IsAllocated(plot) && unsigned(plot) < extra.Size()) extra[plot].values = values;
    decltype(extra)::Serialize(out.bytes, extra, {hashes});
    const auto* sites = out.map->map.GetTerrainBuilder().volcanoes;
    if (!sites) throw std::logic_error("uninitialized map feature manager");
    write_rows(out, sites->normal);
    write_rows(out, sites->wonders);
    decltype(plot_data)::Serialize(out.bytes, plot_data, {});
    if (const auto* weather = climate(*this, *out.map)) {
        wire::Write(out.bytes, unsigned(weather->ice.size()));
        for (const auto& ice : weather->ice) {
            Ice row;
            row.m_iPlotIndex = ice.plot;
            row.m_eIceLossEvent = GameCore::RandomEventTypes{ice.event};
            out << row;
        }
    } else write_rows(out, m_aIcePlots);
    return true;
}

// Linux XP2 RVA 0x2dd2fd0
bool Manager::Read(Serialization::IStream& in, unsigned) {
    version(in, 7);
    const auto hashes = yield_hashes(in.definitions);
    auto& map = in.map->map;
    auto& live = map.build.yields.features;
    SparsePlotData<PlotYieldList> extra;
    decltype(extra)::Deserialize(in.bytes, extra, {hashes});
    yield_order = extra.AllocationOrder();
    live.fallback = std::move(extra[-1].values);
    live.changes.clear();
    for (int plot : yield_order) {
        if (plot < 0) throw std::runtime_error("unreferenced plot yield entry");
        live.changes.emplace(plot, std::move(extra[plot].values));
    }
    auto& terrain = map.GetTerrainBuilder();
    if (!terrain.volcanoes) throw std::logic_error("uninitialized map feature manager");
    auto& sites = *terrain.volcanoes;
    read_rows(in, sites.normal);
    read_rows(in, sites.wonders);
    decltype(plot_data)::Deserialize(in.bytes, plot_data, {});
    read_rows(in, m_aIcePlots);
    RebuildVolcanoMap(terrain, sites);
    auto* weather = climate(*this, *in.map);
    if (weather) weather->ice.clear();
    for (const auto& row : m_aIcePlots) {
        const auto plot = row.m_iPlotIndex;
        const auto event = int(row.m_eIceLossEvent);
        if (weather) weather->ice.push_back({plot, event});
        if (event != -1 && map.EditPlot(plot)) map.build.yields.plots.at(plot).SetFeatureAsVolatile(true);
    }
    if (weather) m_aIcePlots.clear();
    CalculateSusceptibleTiles(sites);
    return true;
}
} // namespace GameCore::Map::Feature

namespace Serialization {

// Linux XP2 RVA 0x2ded470
OStream& operator<<(OStream& out, const GameCore::Map::Terrain::CoastalLowland& row) {
    wire::Write(out.bytes, 9);
    write_type(out, out.map->lowlands, int(row.type));
    wire::Write(out.bytes, row.plot);
    out.map->WriteTerrain(out.bytes, int(row.original_terrain));
    const auto& rivers = row.original_rivers;
    for (auto flow : rivers.flow) wire::Write(out.bytes, flow);
    wire::Write(out.bytes, rivers.count);
    wire::Write(out.bytes, rivers.crossings);
    for (auto edge : rivers.edges) wire::Write(out.bytes, edge);
    wire::Write(out.bytes, row.flooded);
    wire::Write(out.bytes, row.submerged);
    wire::Write(out.bytes, row.protected_from_flooding);
    return out;
}

// Linux XP2 RVA 0x2ded590
IStream& operator>>(IStream& in, GameCore::Map::Terrain::CoastalLowland& row) {
    version(in, 9);
    row.type = GameCore::CoastalLowlandTypes{read_type(in, in.map->lowlands)};
    wire::Read(in.bytes, row.plot);
    row.original_terrain = GameCore::TerrainTypes{in.map->ReadTerrain(in.bytes)};
    auto& rivers = row.original_rivers;
    for (auto& flow : rivers.flow) wire::Read(in.bytes, flow);
    wire::Read(in.bytes, rivers.count);
    wire::Read(in.bytes, rivers.crossings);
    for (auto& edge : rivers.edges) wire::Read(in.bytes, edge);
    wire::Read(in.bytes, row.flooded);
    wire::Read(in.bytes, row.submerged);
    wire::Read(in.bytes, row.protected_from_flooding);
    return in;
}

namespace {
OStream& write_name(OStream& out, const auto& row) {
    wire::Write(out.bytes, row.m_uiDiscoveringCivHash);
    wire::Write(out.bytes, row.m_iTerritory);
    wire::WriteString(out.bytes, std::string(row.m_szCustomName.c_str(), row.m_szCustomName.GetLength()));
    return out;
}

IStream& read_name(IStream& in, auto& row) {
    wire::Read(in.bytes, row.m_uiDiscoveringCivHash);
    wire::Read(in.bytes, row.m_iTerritory);
    std::string name;
    wire::ReadString(in.bytes, name);
    row.m_szCustomName.Assign(name.data(), name.size());
    return in;
}
} // namespace

// Linux XP2 RVA 0x2ded7c0
OStream& operator<<(OStream& out, const GameCore::Map::Terrain::Desert& row) {
    wire::Write(out.bytes, 6);
    write_type(out, out.map->deserts, int(row.m_eDesert));
    return write_name(out, row);
}

// Linux XP2 RVA 0x2ded820
IStream& operator>>(IStream& in, GameCore::Map::Terrain::Desert& row) {
    version(in, 6);
    row.m_eDesert = GameCore::NamedDesertTypes{read_type(in, in.map->deserts)};
    return read_name(in, row);
}

// Linux XP2 RVA 0x2ded890
OStream& operator<<(OStream& out, const GameCore::Map::Terrain::MountainRange& row) {
    wire::Write(out.bytes, 6);
    write_type(out, out.map->mountains, int(row.m_eMountainRange));
    return write_name(out, row);
}

// Linux XP2 RVA 0x2ded8f0
IStream& operator>>(IStream& in, GameCore::Map::Terrain::MountainRange& row) {
    version(in, 6);
    row.m_eMountainRange = GameCore::NamedMountainTypes{read_type(in, in.map->mountains)};
    return read_name(in, row);
}

// Linux XP2 RVA 0x2ded960
OStream& operator<<(OStream& out, const GameCore::Map::Terrain::NamedTerritory& row) {
    wire::Write(out.bytes, 1);
    wire::Write(out.bytes, row.m_eNamedTerritory);
    return write_name(out, row);
}

// Linux XP2 RVA 0x2ded9c0
IStream& operator>>(IStream& in, GameCore::Map::Terrain::NamedTerritory& row) {
    version(in, 1);
    wire::Read(in.bytes, row.m_eNamedTerritory);
    return read_name(in, row);
}
} // namespace Serialization

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df02b0
bool Manager::Write(Serialization::OStream& out) const {
    wire::Write(out.bytes, 6);
    write_rows(out, m_kCoastalLowlandData.GetList());
    write_rows(out, Deserts());
    write_rows(out, MountainRanges());
    write_rows(out, NamedLakes());
    write_rows(out, NamedOceans());
    write_rows(out, NamedSeas());
    return true;
}

// Linux XP2 RVA 0x2df0190
bool Manager::Read(Serialization::IStream& in, unsigned) {
    version(in, 6);
    read_rows(in, m_kCoastalLowlandData.EditList());
    read_rows(in, m_aDeserts.edit());
    read_rows(in, m_aMountainRanges.edit());
    read_rows(in, m_aNamedLakes.edit());
    read_rows(in, m_aNamedOceans.edit());
    read_rows(in, m_aNamedSeas.edit());
    return true;
}
} // namespace GameCore::Map::Terrain

namespace Serialization {

// Linux XP2 RVA 0x2dd1b00
IStream& operator>>(IStream& in, GameCore::Map::Feature::ExtraYield& row) {
    int version{}, ordinal{};
    in >> version >> ordinal;
    row.m_eYield = GameCore::YieldTypes(ordinal);
    in >> row.m_iAmount;
    if (!in.service && !in.bytes) throw std::runtime_error("short feature yield");
    return in;
}

// Linux XP2 RVA 0x2dd1b80
IStream& operator>>(IStream& in, GameCore::Map::Feature::FeatureYields& row) {
    int version{};
    in >> version >> row.m_iPlotIndex;
    auto& yields = row.m_aExtraYields;
    yields.clear();
    unsigned count{};
    in >> count;
    if ((!in.service && !in.bytes) || count > in.GetSizeLeft() / 12)
        throw std::runtime_error("short feature yield list");
    yields.reserve(count);
    for (unsigned i = 0; i < count; ++i) in >> yields.emplace_back();
    return in;
}

} // namespace Serialization
