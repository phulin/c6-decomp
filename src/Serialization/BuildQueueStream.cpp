#include "GameCore/City/BuildQueue.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "Serialization/BuildQueueStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Utilities.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {

using Kind = ProductionKind;
using Id = std::int32_t;
using Hash = std::uint32_t;
namespace wire = MessageStream;

constexpr Id queue_version = 16;
constexpr Id node_version = 2;

template<class T>
T read(std::istream& in) {
    T value;
    wire::Read(in, value);
    return value;
}

void select(GameCore::City::BuildQueueNode& node, Kind kind) {
    const auto valid = [](Kind k) { return k >= Kind::unit && k <= Kind::project; };
    if (valid(node.item.kind)) node.other_types[static_cast<unsigned>(node.item.kind)] = node.item.index;
    node.item = {kind, valid(kind) ? std::exchange(node.other_types[static_cast<unsigned>(kind)], -1) : -1};
}

} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x284c5d0
bool BuildQueue::Write(std::ostream& out, const BuildQueueNode& node, const Simulation::ProductionStream& types) const {
    Simulation::MessageStream::Write(out, Simulation::node_version);
    Simulation::MessageStream::Write(out, Simulation::CityBuildOperation::hash);
    Simulation::MessageStream::Write(out, node.item.kind);
    Simulation::MessageStream::Write(out, node.flags);
    switch (node.item.kind) {
    case Simulation::Kind::unit:
        Serialization::WriteIndexToHash(out, node.GetUnitType(), types.units);
        Simulation::CityOperations::Codec::WriteFormation(out, node.GetMilitaryFormationType());
        break;
    case Simulation::Kind::building: Serialization::WriteIndexToHash(out, node.GetBuildingType(), types.buildings); break;
    case Simulation::Kind::district: Serialization::WriteIndexToHash(out, node.GetDistrictType(), types.districts); break;
    case Simulation::Kind::project: Serialization::WriteIndexToHash(out, node.GetProjectType(), types.projects); break;
    }
    Simulation::MessageStream::Write(out, node.modifiers);
    const auto* plot = types.map.GetPlot(node.plot);
    Simulation::MessageStream::Write(out, node.raw_location.value_or(plot ? plot->location : Simulation::PlotCoord::Default()));
    return true;
}

// Linux XP2 RVA 0x284d070
bool BuildQueue::Read(std::istream& in, BuildQueueNode& node, const Simulation::ProductionStream& types) {
    const auto version = Simulation::read<Simulation::Id>(in);
    Simulation::read<Simulation::Hash>(in);
    Simulation::select(node, Simulation::read<Simulation::Kind>(in));
    Simulation::MessageStream::Read(in, node.flags);
    switch (node.item.kind) {
    case Simulation::Kind::unit:
        node.item.index = Serialization::ReadHashToIndex(in, types.units);
        if (version >= 2) node.formation = Simulation::CityOperations::Codec::ReadFormation(in);
        break;
    case Simulation::Kind::building: node.item.index = Serialization::ReadHashToIndex(in, types.buildings); break;
    case Simulation::Kind::district: node.item.index = Serialization::ReadHashToIndex(in, types.districts); break;
    case Simulation::Kind::project: node.item.index = Serialization::ReadHashToIndex(in, types.projects); break;
    }
    Simulation::MessageStream::Read(in, node.modifiers);
    node.raw_location = Simulation::read<Simulation::PlotCoord>(in);
    const auto* plot = node.raw_location->IsValid() ? types.map.GetPlot(*node.raw_location) : nullptr;
    node.plot = plot ? plot->index : -1;
    return true;
}

// Linux XP2 RVA 0x284d180
bool BuildQueueNode::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x284d190
bool BuildQueueNode::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x28217f0
bool BuildQueueNode::ReadParameters(const Data::TypedVariantMap& fields, const Simulation::ProductionStream& types) {
    const auto load = [&](Simulation::Hash field, Simulation::Kind kind, const Simulation::CityOperations::ProductionHashes& catalog) {
        const auto* entry = Utilities::FindVariant(fields, field);
        if (!entry) return;
        const auto value = static_cast<Simulation::Hash>(entry->AsInt());
        auto& slot = kind == item.kind ? item.index : other_types[static_cast<unsigned>(kind)];
        slot = value < catalog.rows.size() || Simulation::IsHash(value) ? Serialization::HashToIndex(value, catalog) : -1;
    };
    load(0x8ec26d13, Simulation::Kind::unit, types.units);
    load(0x5fae19ef, Simulation::Kind::district, types.districts);
    load(0xb5361112, Simulation::Kind::building, types.buildings);
    load(0xa803a54b, Simulation::Kind::project, types.projects);
    if (const auto* value = Utilities::FindVariant(fields, 0x7ec3eadf)) formation = value->AsInt();
    return true;
}

// Linux XP2 RVA 0x284d1a0
bool BuildQueueNode::Read(const Data::TypedVariantMap& fields, const Simulation::ProductionStream& types) {
    ReadParameters(fields, types);
    if (const auto* value = Utilities::FindVariant(fields, 0x053af4ae))
        Simulation::select(*this, static_cast<Simulation::Kind>(value->bits));
    if (const auto* value = Utilities::FindVariant(fields, 0xc65a8ea6)) flags = value->AsInt();
    return true;
}

// Linux XP2 RVA 0x284d200
bool BuildQueueNode::Write(Data::TypedVariantMap&) const { return false; }

} // namespace GameCore::City

namespace Simulation {

namespace {

Id feature_index(std::span<const Hash> rows, Hash hash) {
    if (hash < rows.size()) return static_cast<Id>(hash);
    const auto it = std::ranges::find(rows, hash);
    return it == rows.end() ? -1 : static_cast<Id>(it - rows.begin());
}

} // namespace

// Linux XP2 RVA 0x284c120
std::ostream& ProductionStream::Write(std::ostream& out, const GameCore::City::BuildQueue::FeatureOverride& row) const {
    wire::Write(out, queue_version);
    Serialization::WriteIndexToHash(out, row.first, districts);
    const auto index = feature_index(features, static_cast<Hash>(row.second));
    return wire::Write(out, index == -1 ? UINT32_MAX : features[index]);
}

// Linux XP2 RVA 0x284c160
std::istream& ProductionStream::Read(std::istream& in, GameCore::City::BuildQueue::FeatureOverride& row) const {
    read<Id>(in);
    row.first = Serialization::ReadHashToIndex(in, districts);
    row.second = feature_index(features, read<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x284c1a0
std::ostream& ProductionStream::Write(std::ostream& out, const DistrictBuildingModifier& row) const {
    wire::Write(out, queue_version);
    Serialization::WriteIndexToHash(out, row.district, districts);
    return wire::Write(out, row.percent);
}

// Linux XP2 RVA 0x284c1e0
std::istream& ProductionStream::Read(std::istream& in, DistrictBuildingModifier& row) const {
    read<Id>(in);
    row.district = Serialization::ReadHashToIndex(in, districts);
    return wire::Read(in, row.percent);
}

namespace {

template<class Rows, class Project = std::identity>
void write_array(std::ostream& out, std::span<const Hash> hashes, const Rows& rows, Project project = {}) {
    if (hashes.size() != rows.size()) throw std::invalid_argument("production catalog size mismatch");
    wire::Write(out, static_cast<Hash>(hashes.size()));
    for (std::size_t i = 0; i < hashes.size(); ++i) {
        wire::Write(out, hashes[i]);
        wire::Write(out, std::invoke(project, rows[i]));
    }
}

template<class Catalog, class Rows, class Project = std::identity>
void read_array(std::istream& in, const Catalog& catalog, Rows& rows, Project project = {}) {
    using Value = std::remove_cvref_t<std::invoke_result_t<Project, typename Rows::value_type&>>;
    for (auto left = read<Hash>(in); left; --left) {
        const auto key = read<Hash>(in);
        Id index;
        if constexpr (std::is_same_v<Catalog, std::span<const Hash>>) index = feature_index(catalog, key);
        else index = Serialization::HashToIndex(key, catalog);
        const auto value = read<Value>(in);
        if (index < 0) continue;
        if constexpr (std::is_same_v<Project, std::identity>) rows[index] = value;
        else std::invoke(project, rows[index]) = value;
    }
}

} // namespace

// Linux XP2 RVA 0x284c220
std::ostream& ProductionStream::Write(std::ostream& out, const GameCore::City::BuildQueue& q) const {
    wire::Write(out, queue_version);
    wire::Write(out, q.GetSize());
    for (Hash i = 0; i < q.GetSize(); ++i) {
        wire::Write(out, CityBuildOperation::hash);
        q.Write(out, *q.GetAt(i), *this);
    }
    wire::Write(out, q.production_yield);
    wire::Write(out, q.wonder_q8);
    wire::Write(out, q.river_district_q8);
    wire::Write(out, q.river_wonder_q8);
    wire::Write(out, q.building_q8);
    wire::Write(out, q.non_wonder_q8);
    wire::Write(out, q.city_unit_q8);
    wire::Write(out, q.district_q8);
    wire::Write(out, q.adjacent_city_river_building_q8);
    wire::Write(out, q.adjacent_city_river_district_q8);
    write_array(out, features, q.district_feature_multipliers_q8);
    write_array(out, features, q.wonder_feature_multipliers_q8);
    write_array(out, buildings.rows, q.buildings_q8);
    write_array(out, buildings.rows, q.construction_plots);
    write_array(out, units.rows, q.units_q8);
    write_array(out, districts.rows, q.districts_q8);
    write_array(out, projects.rows, q.projects_q8);
    write_array(out, districts.rows, q.zoning_plots);
    write_array(out, buildings.rows, q.building_multipliers_q8);
    write_array(out, units.rows, q.unit_modifiers, &CityUnitModifier::production_q8);
    write_array(out, districts.rows, q.district_multipliers_q8);
    write_array(out, units.rows, q.unit_modifiers, &CityUnitModifier::extra_copies);
    write_array(out, features, q.valid_wonder_features);
    wire::Write(out, q.overflow_q8);
    wire::Write(out, q.salvage_q8);
    wire::Write(out, static_cast<Hash>(q.valid_district_features.size()));
    for (const auto& row : q.valid_district_features) Write(out, row);
    write_array(out, units.rows, q.unit_modifiers, &CityUnitModifier::formation_discount_q8);
    write_array(out, projects.rows, q.project_multipliers_q8);
    wire::Write(out, q.previous_type_hash);
    wire::Write(out, q.ignore_strategic_resources);
    wire::Write(out, q.strategic_resource_modifier_q8);
    wire::Write(out, static_cast<Hash>(q.district_building_modifiers.size()));
    for (const auto& row : q.district_building_modifiers) Write(out, row);
    return out;
}

// Linux XP2 RVA 0x284c6e0
std::istream& ProductionStream::Read(std::istream& in, GameCore::City::BuildQueue& q) const {
    q.Reset({buildings.rows.size(), units.rows.size(), districts.rows.size(), projects.rows.size(), features.size()});
    const auto version = read<Id>(in);
    for (auto left = read<Hash>(in); left; --left) {
        read<Hash>(in);
        GameCore::City::BuildQueueNode node;
        q.Read(in, node, *this);
        q.entries.push_back(node);
    }
    wire::Read(in, q.production_yield);
    q.wonder_q8 = version >= 2 ? read<Id>(in) : 0;
    wire::Read(in, q.river_district_q8);
    wire::Read(in, q.river_wonder_q8);
    if (version >= 10) {
        wire::Read(in, q.building_q8);
        if (version >= 15) wire::Read(in, q.non_wonder_q8);
        wire::Read(in, q.city_unit_q8);
        wire::Read(in, q.district_q8);
    }
    if (version >= 12) {
        wire::Read(in, q.adjacent_city_river_building_q8);
        wire::Read(in, q.adjacent_city_river_district_q8);
    }
    if (version >= 11) {
        read_array(in, features, q.district_feature_multipliers_q8);
        read_array(in, features, q.wonder_feature_multipliers_q8);
    }
    read_array(in, buildings, q.buildings_q8);
    read_array(in, buildings, q.construction_plots);
    read_array(in, units, q.units_q8);
    read_array(in, districts, q.districts_q8);
    read_array(in, projects, q.projects_q8);
    read_array(in, districts, q.zoning_plots);
    read_array(in, buildings, q.building_multipliers_q8);
    read_array(in, units, q.unit_modifiers, &CityUnitModifier::production_q8);
    if (version >= 6) read_array(in, districts, q.district_multipliers_q8);
    read_array(in, units, q.unit_modifiers, &CityUnitModifier::extra_copies);
    read_array(in, features, q.valid_wonder_features);
    wire::Read(in, q.overflow_q8);
    if (version >= 16) wire::Read(in, q.salvage_q8);
    for (auto left = read<Hash>(in); left; --left) Read(in, q.valid_district_features.emplace_back());
    if (version >= 4) read_array(in, units, q.unit_modifiers, &CityUnitModifier::formation_discount_q8);
    else read<Id>(in); // Discard the legacy scalar.
    if (version >= 7) read_array(in, projects, q.project_multipliers_q8);
    else if (version >= 5) std::ranges::fill(q.project_multipliers_q8, read<Id>(in));
    if (version >= 8) wire::Read(in, q.previous_type_hash);
    if (version >= 9) wire::Read(in, q.ignore_strategic_resources);
    if (version >= 13) wire::Read(in, q.strategic_resource_modifier_q8);
    if (version >= 14) {
        for (auto left = read<Hash>(in); left; --left) Read(in, q.district_building_modifiers.emplace_back());
    }
    return in;
}

namespace BuildQueue {

// Linux XP2 RVA 0x284dd50
void PushFront(GameCore::City::BuildQueue& q, const GameCore::City::Operations::Operation& operation) {
    q.OnRemoveFrontEntry();
    GameCore::City::BuildQueueNode node;
    q.CopyFromOperationNode(node, operation);
    auto& entries = q.GetQueue();
    entries.insert(entries.begin(), node);
    q.pending_front = true;
    q.DoNewFrontCheck();
}

// Linux XP2 RVA 0x285e1f0
void DoTurnDeactivate(GameCore::City::BuildQueue&) {}

// Linux XP2 RVA 0x284d8f0
GameCore::City::BuildQueue& MoveAssign(GameCore::City::BuildQueue& dst, GameCore::City::BuildQueue&& src) {
    if (&dst == &src) return dst;
    dst.production_yield = src.production_yield;
    dst.wonder_q8 = src.wonder_q8;
    dst.river_district_q8 = src.river_district_q8;
    dst.river_wonder_q8 = src.river_wonder_q8;
    dst.building_q8 = src.building_q8;
    dst.non_wonder_q8 = src.non_wonder_q8;
    dst.city_unit_q8 = src.city_unit_q8;
    dst.district_q8 = src.district_q8;
    dst.adjacent_city_river_building_q8 = src.adjacent_city_river_building_q8;
    dst.adjacent_city_river_district_q8 = src.adjacent_city_river_district_q8;
    dst.district_feature_multipliers_q8 = std::move(src.district_feature_multipliers_q8);
    dst.wonder_feature_multipliers_q8 = std::move(src.wonder_feature_multipliers_q8);
    dst.unit_modifiers = std::move(src.unit_modifiers);
    dst.overflow_q8 = src.overflow_q8;
    dst.salvage_q8 = src.salvage_q8;
    dst.buildings_q8 = std::move(src.buildings_q8);
    dst.construction_plots = std::move(src.construction_plots);
    dst.units_q8 = std::move(src.units_q8);
    dst.districts_q8 = std::move(src.districts_q8);
    dst.projects_q8 = std::move(src.projects_q8);
    dst.zoning_plots = std::move(src.zoning_plots);
    dst.building_multipliers_q8 = std::move(src.building_multipliers_q8);
    dst.district_multipliers_q8 = std::move(src.district_multipliers_q8);
    dst.project_multipliers_q8 = std::move(src.project_multipliers_q8);
    dst.valid_wonder_features = std::move(src.valid_wonder_features);
    dst.valid_district_features = std::move(src.valid_district_features);
    dst.previous_type_hash = src.previous_type_hash;
    dst.ignore_strategic_resources = src.ignore_strategic_resources;
    dst.strategic_resource_modifier_q8 = src.strategic_resource_modifier_q8;
    dst.district_building_modifiers = std::move(src.district_building_modifiers);
    // The native inline allocators compare by address. Distinct queues copy
    // the order list, leaving the source nodes in place (0x2860947).
    dst.entries = src.entries;
    return dst;
}

// Linux XP2 RVA 0x2854b30
Hash GetCurrentProductionTypeHash(const GameCore::City::BuildQueue& q, const ProductionStream& types) {
    const auto* node = q.Front();
    if (!node) return 0;
    const auto index = static_cast<Hash>(node->item.index);
    const auto at = [index](const auto& catalog) { return index < catalog.rows.size() ? catalog.rows[index] : 0u; };
    switch (node->item.kind) {
    case Kind::unit: return at(types.units);
    case Kind::building: return at(types.buildings);
    case Kind::district: return at(types.districts);
    case Kind::project: return at(types.projects);
    }
    return 0;
}

// Linux XP2 RVA 0x285df80
bool HasBeenPlaced(const GameCore::City::BuildQueue& q, Hash key, const ProductionStream& types) {
    const auto building = Serialization::HashToIndex(key, types.buildings);
    if (building != -1) return q.HasBuildingBeenPlaced(building);
    const auto district = Serialization::HashToIndex(key, types.districts);
    return district != -1 && q.HasDistrictBeenPlaced(district);
}

// Linux XP2 RVA 0x285e000
Id GetConstructionPlot(const GameCore::City::BuildQueue& q, Hash key, const ProductionStream& types) {
    if (!IsHash(key)) return q.GetConstructionPlot(static_cast<Id>(key));
    const auto building = Serialization::HashToIndex(key, types.buildings);
    if (building != -1) return q.GetConstructionPlot(building);
    const auto district = Serialization::HashToIndex(key, types.districts);
    return district != -1 ? q.GetZoningPlot(district) : -1;
}

} // namespace BuildQueue
} // namespace Simulation
