#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/GameplayNotifications.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Simulation/Components/Map.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/River/Manager.hpp"

#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace Simulation {
namespace {
using MapTurn::Id;

bool matches(PlotCoord edge, Id a, Id b) {
    return (edge.x == a && edge.y == b) || (edge.x == b && edge.y == a);
}

bool erase_first(auto& values, Id value) {
    const auto it = std::ranges::find(values, value);
    if (it == values.end()) return false;
    values.erase(it);
    return true;
}

Id divide_q8(Id a, Id b) {
    if (!b) throw std::domain_error("zero flood divisor");
    return Id((std::int64_t{a} * 256) / b);
}

} // namespace

}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de9de0
Instance::Instance() = default;

// Linux XP2 RVA 0x2de9b90
Instance::~Instance() = default;

Instance::Instance(Simulation::PlotYield::Index type, std::vector<Simulation::PlotYield::Index> plains, std::vector<Simulation::PlotYield::Flood> floods,
             std::vector<Simulation::PlotCoord> edges)
    : type{type}, floodplains(plains.data(), plains.data() + plains.size()), edges(edges.data(), edges.data() + edges.size()),
      floods(floods.data(), floods.data() + floods.size()) {}

// Linux XP2 RVA 0x2a13660
const PlotIndexVector& Instance::GetFloodplains() const { return floodplains; }

// Linux XP2 RVA 0x2d724f0
const PlotIndexVector& Instance::GetPlots() const { return plots; }

// Linux XP2 RVA 0x2de9cf0
const PlotIndexPairVector& Instance::GetEdges() const { return edges; }

// Linux XP2 RVA 0x2d67000
Simulation::PlotYield::Hash Instance::GetDiscoveringCiv() const { return discovering_civ; }

// Linux XP2 RVA 0x2d67010
const String::Basic& Instance::GetCustomName() const { return custom_name; }

// Linux XP2 RVA 0x2d67020
void Instance::SetType(Simulation::PlotYield::Index value) { type = NamedRiverTypes{value}; }

// Linux XP2 RVA 0x2d67030
void Instance::SetDiscoveringCiv(Simulation::PlotYield::Hash value) { discovering_civ = value; }

// Linux XP2 RVA 0x2d67040
void Instance::SetCustomName(const String::Basic& value) { custom_name = value; }

// Linux XP2 RVA 0x2de9d90
const eastl::vector<FixedPointT<8>>& Instance::GetFloodPeriods() const { return periods_q8; }

// Linux XP2 RVA 0x2de9d30
bool Instance::IsPlotFloodable(Simulation::PlotYield::Index plot) const {
    return IsFloodable() && std::ranges::find(floodplains, plot) != floodplains.end();
}

// Linux XP2 RVA 0x2de40d0
void Instance::StoreRiverFloodingData(const Simulation::MapTurn::FloodSettings& settings) {
    const Simulation::PlotYield::Index turns = Simulation::PlotYield::Index(Simulation::PlotYield::Hash(settings.world.GetExpectedGameTurns()) << 8);
    for (const auto& row : settings.events.definitions) {
        if (row.effect_operator != Simulation::RandomEvents::floodplain) continue;
        const Simulation::PlotYield::Index severity = row.severity;
        while (severity >= std::ssize(periods_q8)) {
            periods_q8.push_back(-1);
            chances_q8.push_back(0);
        }
        const float frequency = settings.events.GetFrequency(settings.realism, row.type);
        if (!(frequency > 0)) continue;
        // FixedPointT<8> stores the floor and the low eight fractional bits separately.
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid flood frequency");
        const Simulation::PlotYield::Index raw = Simulation::PlotYield::Index((Simulation::PlotYield::Hash(whole) << 8) | Simulation::PlotYield::Hash((frequency - whole) * 256));
        periods_q8.at(severity).SetRaw(Simulation::divide_q8(turns, raw));
        chances_q8.at(severity).SetRaw(Simulation::divide_q8(100 * 256, periods_q8[severity].GetRaw()));
    }
}

// Linux XP2 RVA 0x2de4690
bool Instance::IsPlotInRiver(Simulation::PlotYield::Index plot, const Manager& manager) const {
    return manager.IsPlotInRiverID(GetID(), plot);
}

// Linux XP2 RVA 0x2de48d0
bool Instance::ValidatePlotInRiver(Simulation::PlotYield::Index plot) const {
    return std::ranges::find(plots, plot) != plots.end();
}

// Linux XP2 RVA 0x2de4760
bool Instance::IsEdgeInRiver(Simulation::PlotYield::Index a, Simulation::PlotYield::Index b, const Manager& manager) const {
    if (!IsPlotInRiver(a, manager) || !IsPlotInRiver(b, manager)) return false;
    for (auto edge : edges) if (Simulation::matches(edge, a, b)) return true;
    return false;
}

// Linux XP2 RVA 0x2de4730
bool Instance::IsEdgeInRiver(Simulation::PlotYield::Index plot, Direction direction, const Manager& manager) const {
    return IsEdgeInRiver(plot, manager.Rules().map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), manager);
}

// Linux XP2 RVA 0x2de4830
Simulation::PlotYield::Index Instance::GetRiverEdgeIndex(Simulation::PlotYield::Index a, Simulation::PlotYield::Index b, const Manager& manager) const {
    if (!IsPlotInRiver(a, manager) || !IsPlotInRiver(b, manager)) return -1;
    for (Simulation::PlotYield::Index i = 0; i < std::ssize(edges); ++i) if (Simulation::matches(edges[i], a, b)) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4800
Simulation::PlotYield::Index Instance::GetRiverEdgeIndex(Simulation::PlotYield::Index plot, Direction direction, const Manager& manager) const {
    return GetRiverEdgeIndex(plot, manager.Rules().map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), manager);
}

// Linux XP2 RVA 0x2de4b40
bool Instance::AddPlot(Simulation::PlotYield::Index plot) {
    if (std::ranges::find(plots, plot) != plots.end()) return false;
    plots.push_back(plot);
    return true;
}

// Linux XP2 RVA 0x2de4ba0
bool Instance::RemovePlot(Simulation::PlotYield::Index plot) { return Simulation::erase_first(plots, plot); }

// Linux XP2 RVA 0x2de4a10
void Instance::RebuildPlotList() {
    plots.clear();
    for (auto edge : edges) {
        AddPlot(edge.x);
        AddPlot(edge.y);
    }
}

// Linux XP2 RVA 0x2de4960
bool Instance::InsertEdge(Simulation::PlotYield::Index a, Simulation::PlotYield::Index b, Simulation::PlotYield::Index position, const Manager& manager) {
    if (IsEdgeInRiver(a, b, manager)) return false;
    if (position < 0) throw std::out_of_range("negative river edge position");
    edges.insert(edges.begin() + std::min(position, Simulation::PlotYield::Index(edges.size())), Simulation::PlotCoord{a, b});
    RebuildPlotList();
    return true;
}

// Linux XP2 RVA 0x2de4920
bool Instance::InsertEdge(Simulation::PlotYield::Index plot, Direction direction, Simulation::PlotYield::Index position, const Manager& manager) {
    return InsertEdge(plot, manager.Rules().map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), position, manager);
}

// Linux XP2 RVA 0x2de4a90
bool Instance::RemoveEdge(Simulation::PlotYield::Index a, Simulation::PlotYield::Index b) {
    const auto it = std::ranges::find_if(edges, [&](auto edge) { return Simulation::matches(edge, a, b); });
    if (it == edges.end()) return false;
    edges.erase(it);
    RebuildPlotList();
    return true;
}

// Linux XP2 RVA 0x2de4b10
bool Instance::RemoveEdge(Simulation::PlotYield::Index plot, Direction direction, const GameCore::Map::IInstance& map) {
    return RemoveEdge(plot, map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)));
}

} // namespace GameCore::Map::River

namespace Simulation::MapTurn {

} // namespace Simulation::MapTurn

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4d70
void RiverDataModel::ClearRivers() {
    owned.clear();
    rivers.clear();
}

// Linux XP2 RVA 0x2de4df0
void RiverDataModel::Initialize() {
    next_id = 1;
    ClearRivers();
    plot_river_ids.clear();
    floodplain_river_ids.clear();
}

// Linux XP2 RVA 0x2de4e50
std::uint32_t RiverDataModel::GetNumRivers() const { return std::uint32_t(rivers.size()); }

// Linux XP2 RVA 0x2de5ab0
Simulation::MapTurn::Id RiverDataModel::GetNumFloodableRivers() const {
    Simulation::MapTurn::Id total = 0;
    for (auto* river : rivers) total += river->IsFloodable();
    return total;
}

// Linux XP2 RVA 0x2de4e60
Simulation::MapTurn::Id RiverDataModel::GetRiverTypeAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i]->GetType() : -1;
}

// Linux XP2 RVA 0x2de4ea0
Simulation::MapTurn::Id RiverDataModel::GetRiverIDAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i]->GetID() : -1;
}

// Linux XP2 RVA 0x2de4ee0
Simulation::MapTurn::Id RiverDataModel::GetRiverIndexByID(Simulation::MapTurn::Id id) const {
    for (Simulation::MapTurn::Id i = 0; i < std::ssize(rivers); ++i) if (rivers[i]->GetID() == id) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4fc0
const Instance* RiverDataModel::GetRiverByIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i] : nullptr;
}

// Linux XP2 RVA 0x2de4ff0
Instance* RiverDataModel::EditRiverByIndex(std::uint32_t i) {
    return i < rivers.size() ? rivers[i] : nullptr;
}

// Linux XP2 RVA 0x2de5080
Instance* RiverDataModel::EditRiverByID(Simulation::MapTurn::Id id) {
    for (auto* river : rivers) if (river->GetID() == id) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de51a0
const std::vector<Simulation::MapTurn::Id>& RiverDataModel::GetRiverIDs(Simulation::MapTurn::Id plot) const {
    static const std::vector<Simulation::MapTurn::Id> empty;
    return plot >= 0 && plot < std::ssize(plot_river_ids) ? plot_river_ids[plot] : empty;
}

// Linux XP2 RVA 0x2de5240
Simulation::MapTurn::Id RiverDataModel::GetRiverIDAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, const Manager& manager) const {
    for (Simulation::MapTurn::Id id : GetRiverIDs(plot)) {
        const auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2de52d0
const Instance* RiverDataModel::GetRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, const Manager& manager) const {
    for (Simulation::MapTurn::Id id : GetRiverIDs(plot)) {
        const auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5360
Instance* RiverDataModel::EditRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, const Manager& manager) {
    for (Simulation::MapTurn::Id id : GetRiverIDs(plot)) {
        auto* river = EditRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5830
const PlotIndexPairVector* RiverDataModel::GetRiverEdges(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetEdges().empty()) return &river->GetEdges();
    return nullptr;
}

// Linux XP2 RVA 0x2de58b0
const PlotIndexPairVector* RiverDataModel::GetRiverEdgesAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetEdges() : nullptr;
}

// Linux XP2 RVA 0x2de58f0
const PlotIndexVector* RiverDataModel::GetRiverPlotsAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetPlots() : nullptr;
}

// Linux XP2 RVA 0x2de59f0
const PlotIndexVector* RiverDataModel::GetFloodplainPlots(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetFloodplains().empty()) return &river->GetFloodplains();
    return nullptr;
}

// Linux XP2 RVA 0x2de5a70
const PlotIndexVector* RiverDataModel::GetFloodplainPlotsAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetFloodplains() : nullptr;
}

// Linux XP2 RVA 0x2de5f90
bool RiverDataModel::IsPlotFloodable(Simulation::MapTurn::Id plot) const {
    return plot >= 0 && plot < std::ssize(plot_river_ids) &&
           plot < std::ssize(floodplain_river_ids) && !floodplain_river_ids[plot].empty();
}

// Linux XP2 RVA 0x2de5fe0
Simulation::MapTurn::Id RiverDataModel::GetFloodPeriod(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id minimum_severity) const {
    Simulation::MapTurn::Id chance = 0;
    if (IsPlotFloodable(plot)) {
        for (Simulation::MapTurn::Id id : floodplain_river_ids[plot]) {
            const auto* river = GetRiverByID(id);
            if (!river || !river->IsPlotFloodable(plot)) continue;
            const auto& periods = river->GetFloodPeriods();
            for (Simulation::MapTurn::Id i = minimum_severity; i < std::ssize(periods); ++i) {
                chance = Simulation::MapTurn::Id(std::uint32_t(chance) + Simulation::divide_q8(100 * 256, periods.at(i).GetRaw()));
            }
        }
    }
    return chance > 0 ? Simulation::divide_q8(100 * 256, chance) : -256;
}

PlotIDs::PlotIDs(std::initializer_list<std::vector<int>> rows)
    : PlotIDs(std::vector<std::vector<int>>(rows)) {}

PlotIDs::PlotIDs(std::vector<std::vector<int>> rows) {
    Initialize(rows.size(), {});
    for (unsigned i = 0; i < rows.size(); ++i)
        if (!rows[i].empty()) (*this)[i] = std::move(rows[i]);
}

// Linux XP2 RVA 0x2de4c00
RiverDataModel::RiverDataModel() = default;

RiverDataModel::RiverDataModel(std::vector<Instance*> rows, PlotIDs ids)
    : RiverDataModel() {
    rivers = std::move(rows);
    plot_river_ids = std::move(ids);
}

// Linux XP2 RVA 0x2de6290
void Manager::RegisterComponent(Simulation::Components::Map& map, const char* name,
                                     Simulation::Components::MapFactory factory) {
    map.river_index = map.RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2de46c0
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    const auto* slot = game.map->GetComponentByIndex(game.map->river_index);
    return dynamic_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2de6230
Manager* Manager::Edit(Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    auto* slot = game.map->EditComponentByIndex(game.map->river_index);
    return dynamic_cast<Manager*>(slot);
}

// Linux XP2 RVA 0x2de6380
Manager::Manager(GameCore::Map::IInstance* owner)
    : IInstance(owner), m_syncArchive(*this, "River::Manager") {
    m_syncArchive.Register("m_NextRiverID", &next_id);
    m_syncArchive.Register("m_aRiverPlots", &plot_river_ids);
    m_syncArchive.Register("m_aRiverFloodPlains", &floodplain_river_ids);
}

Manager::Manager(const GameCore::Map::Improvement::Yields& input, std::vector<Instance*> initial)
    : Manager(nullptr) {
    supplied_rules = &input;
    rivers = std::move(initial);
}

const GameCore::Map::Improvement::Yields& Manager::Rules() const {
    if (supplied_rules) return *supplied_rules;
    auto* registry = dynamic_cast<Simulation::Components::Map*>(parent);
    auto* world = registry ? registry->World() : nullptr;
    if (!world) throw std::logic_error("map component requires plot rules");
    return world->build.yields;
}

void Manager::Initialize() { Initialize(parent); }

// Linux XP2 RVA 0x2de6420
void Manager::Initialize(GameCore::Map::IInstance* map) { parent = map; }

// Linux XP2 RVA 0x2de6430
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2de9f60
const GameCore::Map::IInstance* Manager::GetParent() const {
    return parent || !supplied_rules ? parent : &supplied_rules->map;
}

const GameCore::Map::IInstance& Manager::Geometry() const {
    if (auto* registry = dynamic_cast<const Simulation::Components::Map*>(parent)) return registry->Geometry();
    return *GetParent();
}

// Linux XP2 RVA 0x2de6440
void Manager::Reset() { RiverDataModel::Initialize(); }

// Linux XP2 RVA 0x21d6940
const RiverDataModel& Manager::GetRiverModel() const { return *this; }

// Linux XP2 RVA 0x2d626c0
RiverDataModel& Manager::EditRiverModel() { return *this; }

// Linux XP2 RVA 0x2a13550
Simulation::MapTurn::Id Manager::GetNumFloodableRivers() const { return GetRiverModel().GetNumFloodableRivers(); }

// Linux XP2 RVA 0x2d66fc0
std::uint32_t Manager::GetNumRivers() const { return GetRiverModel().GetNumRivers(); }

// Linux XP2 RVA 0x2d66fd0
const Instance* Manager::GetRiverByIndex(std::uint32_t i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

// Linux XP2 RVA 0x2d724d0
Instance* Manager::EditRiverByID(Simulation::MapTurn::Id id) { return EditRiverModel().EditRiverByID(id); }

// Linux XP2 RVA 0x2d72880
const std::vector<Simulation::MapTurn::Id>& Manager::GetRiverIDs(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverIDs(plot);
}

// Linux XP2 RVA 0x2de46e0
bool Manager::IsPlotInRiverID(Simulation::MapTurn::Id id, Simulation::MapTurn::Id plot) const {
    const auto& ids = GetRiverIDs(plot);
    return std::ranges::find(ids, id) != ids.end();
}

// Linux XP2 RVA 0x2cce6b0
Simulation::MapTurn::Id Manager::GetRiverIDAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction) const {
    return GetRiverModel().GetRiverIDAtEdge(plot, direction, *this);
}

// Linux XP2 RVA 0x2d61500
const Instance* Manager::GetRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction) const {
    return GetRiverModel().GetRiverAtEdge(plot, direction, *this);
}

// Linux XP2 RVA 0x2de6830
void Manager::InitializeModel() {
    auto& model = EditRiverModel();
    if (model.plot_river_ids.empty()) {
        const auto count = supplied_rules ? supplied_rules->map.GetPlotCount() : Geometry().GetPlotCount();
        model.plot_river_ids.Initialize(count, {});
        model.floodplain_river_ids.Initialize(count, {});
    }
}

// Linux XP2 RVA 0x2de6920
Instance* Manager::AddRiver(Simulation::MapTurn::Id id) {
    InitializeModel();
    if (auto* existing = EditRiverByID(id)) return existing;
    if (next_id <= id) next_id = Simulation::MapTurn::Id(std::uint32_t(id) + 1);
    auto* river = owned.emplace_back(std::make_unique<Instance>()).get();
    rivers.push_back(river);
    river->id = id;
    return river;
}

// Linux XP2 RVA 0x2de68c0
Instance* Manager::AppendRiver() {
    InitializeModel();
    const Simulation::MapTurn::Id id = next_id;
    next_id = Simulation::MapTurn::Id(std::uint32_t(id) + 1);
    return AddRiver(id);
}

// Linux XP2 RVA 0x2de6a80
bool Manager::RemoveRiver(Simulation::MapTurn::Id id) {
    auto* river = EditRiverByID(id);
    if (!river) return false;
    for (Simulation::MapTurn::Id plot : river->GetPlots()) {
        if (plot >= 0 && plot < std::ssize(plot_river_ids)) Simulation::erase_first(plot_river_ids[plot], id);
    }
    // XP2 leaves the distinct floodplain index alone.
    rivers.erase(std::ranges::find(rivers, river));
    std::erase_if(owned, [river](const auto& entry) { return entry.get() == river; });
    return true;
}

// Linux XP2 RVA 0x2de6c50
void Manager::InsertRiverEdge(Simulation::MapTurn::Id a, Simulation::MapTurn::Id b, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position) {
    auto* river = EditRiverByID(id);
    if (!river || !river->InsertEdge(a, b, position, *this)) return;
    for (Simulation::MapTurn::Id plot : {a, b}) {
        if (plot < 0 || plot >= std::ssize(plot_river_ids)) continue;
        auto& ids = plot_river_ids[plot];
        if (std::ranges::find(ids, id) == ids.end()) ids.push_back(id);
    }
}

// Linux XP2 RVA 0x2de6e30
void Manager::InsertRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position) {
    InsertRiverEdge(plot, Rules().map.GetAdjacentPlotIndex(plot, Simulation::MapTurn::Id(direction)), id, position);
}

// Linux XP2 RVA 0x2de6f40
void Manager::InsertRiverEdge(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position) {
    InsertRiverEdge(Geometry().GetPlotIndex(a), Geometry().GetPlotIndex(b), id, position);
}

// Linux XP2 RVA 0x2de6bf0
void Manager::AddRiverEdge(Simulation::MapTurn::Id a, Simulation::MapTurn::Id b, Simulation::MapTurn::Id id) {
    if (auto* river = EditRiverByID(id)) InsertRiverEdge(a, b, id, Simulation::MapTurn::Id(river->edges.size()));
}

// Linux XP2 RVA 0x2de6dd0
void Manager::AddRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, Simulation::MapTurn::Id id) {
    if (auto* river = EditRiverByID(id)) InsertRiverEdge(plot, direction, id, Simulation::MapTurn::Id(river->edges.size()));
}

// Linux XP2 RVA 0x2de6e70
void Manager::AddRiverEdge(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::MapTurn::Id id) {
    AddRiverEdge(Geometry().GetPlotIndex(a), Geometry().GetPlotIndex(b), id);
}

// Linux XP2 RVA 0x2de6ed0
void Manager::AddRiverEdge(Simulation::PlotCoord plot, Simulation::MapTurn::RiverDirection direction, Simulation::MapTurn::Id id) {
    AddRiverEdge(plot, Geometry().GetAdjacentPlotLocation(plot, Simulation::MapTurn::Id(direction)), id);
}

// Linux XP2 RVA 0x2de6fa0
void Manager::RemoveRiverEdge(Simulation::MapTurn::Id a, Simulation::MapTurn::Id b, Simulation::MapTurn::Id id) {
    auto* river = EditRiverModel().EditRiverByID(id);
    if (!river || !river->RemoveEdge(a, b)) return;
    for (Simulation::MapTurn::Id plot : {a, b}) {
        if (!river->ValidatePlotInRiver(plot) && plot >= 0 && plot < std::ssize(plot_river_ids))
            Simulation::erase_first(plot_river_ids[plot], id);
    }
}

// Linux XP2 RVA 0x2de7190
void Manager::RemoveRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction, Simulation::MapTurn::Id id) {
    RemoveRiverEdge(plot, Rules().map.GetAdjacentPlotIndex(plot, Simulation::MapTurn::Id(direction)), id);
}

// Linux XP2 RVA 0x2de7130
void Manager::RemoveRiverEdge(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::MapTurn::Id id) {
    RemoveRiverEdge(Geometry().GetPlotIndex(a), Geometry().GetPlotIndex(b), id);
}

// Linux XP2 RVA 0x2de6190
bool RiverDataModel::IsRiverInGame(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers) if (river->GetType() == type) return true;
    return false;
}

// Linux XP2 RVA 0x2dea260
bool Manager::IsRiverInGame(Simulation::MapTurn::Id type) const { return GetRiverModel().IsRiverInGame(type); }

} // namespace GameCore::Map::River

namespace Simulation::MapTurn {

// Linux XP2 RVA 0x2dea300
Id choose_river_at_random(std::span<const Id> choices, GameCore::Random& gameplay) {
    return GameCore::Utilities::WeightedVector<Id, 1>::ChooseAtRandom(choices, gameplay);
}

} // namespace Simulation::MapTurn

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de7260
Simulation::MapTurn::Id Manager::ChooseRiverName(std::uint32_t civ, GameCore::Random& gameplay) const {
    std::vector<Simulation::MapTurn::Id> choices;
    for (const auto& link : names.links) {
        if (link.civilization == civ && link.river && !IsRiverInGame(*link.river))
            choices.push_back(*link.river);
    }
    if (choices.empty()) {
        const auto& majors = names.ever_alive_major_civs;
        for (const auto& row : names.definitions) {
            if (IsRiverInGame(row.type)) continue;
            const bool reserved = std::ranges::any_of(row.civilizations, [&](auto other) {
                return other && *other != civ && std::ranges::find(majors, *other) != majors.end();
            });
            if (!reserved) choices.push_back(row.type);
        }
    }
    return choices.empty() ? -1 : Simulation::MapTurn::choose_river_at_random(choices, gameplay);
}

// Linux XP2 RVA 0x2de71d0
void Manager::DiscoverRiver(Simulation::MapTurn::Id plot, std::uint32_t civ, GameCore::Random& gameplay) {
    for (Simulation::MapTurn::Id id : GetRiverModel().GetRiverIDs(plot)) {
        auto* river = EditRiverByID(id);
        if (river && (!river->GetDiscoveringCiv() || river->GetType() == -1)) {
            river->discovering_civ = civ;
            river->SetType(ChooseRiverName(civ, gameplay));
        }
    }
}

} // namespace GameCore::Map::River

namespace Simulation::MapTurn {

namespace {
const RiverNames::Definition* definition(Id type, const RiverNames& names) {
    const auto it = std::ranges::find(names.definitions, type, &RiverNames::Definition::type);
    return it == names.definitions.end() ? nullptr : &*it;
}
} // namespace

} // namespace Simulation::MapTurn

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de5700
std::string RiverDataModel::GetRiverName(Simulation::MapTurn::Id type, const Simulation::MapTurn::RiverNames& names) const {
    std::string name;
    for (const auto* river : rivers) {
        if (river->GetType() != type) continue;
        if (!river->GetCustomName().IsEmpty()) name = river->GetCustomName().c_str();
        else if (const auto* row = Simulation::MapTurn::definition(type, names)) name = row->name;
    }
    return name;
}

// Linux XP2 RVA 0x2dea0a0
std::string Manager::GetRiverName(Simulation::MapTurn::Id type) const {
    return GetRiverModel().GetRiverName(type, names);
}

// Linux XP2 RVA 0x2de53f0
std::string RiverDataModel::GetRiverNameString(Simulation::MapTurn::Id plot, const Simulation::MapTurn::RiverNames& names,
        const std::function<std::string(const std::string&, const std::string&)>& combine) const {
    if (plot < 0 || plot >= std::ssize(plot_river_ids)) return {};
    if (const Simulation::MapTurn::Id type = GetRiverForFloodplain(plot); type != -1) {
        const auto* row = Simulation::MapTurn::definition(type, names);
        if (!row) throw std::invalid_argument("missing floodplain river definition");
        return row->name;
    }
    std::string result;
    bool first = true;
    for (Simulation::MapTurn::Id id : plot_river_ids[plot]) {
        const auto* river = GetRiverByID(id);
        if (!river || river->GetType() == -1) continue;
        std::string name = river->GetCustomName().c_str();
        if (name.empty()) {
            if (const auto* row = Simulation::MapTurn::definition(river->GetType(), names)) name = row->name;
        }
        result = first ? name : combine(result, name);
        first = false;
    }
    return result;
}

// Linux XP2 RVA 0x2de7960
Simulation::MapTurn::Id Manager::GetValidFloodplain(Simulation::MapTurn::Id plot, const GameCore::Map::Terrain::Builder& builder) const {
    const auto& features = Rules().defs.features;
    for (Simulation::MapTurn::Id i = 0; i < std::ssize(features); ++i) {
        if (std::ranges::find(floodplain_features, features[i].hash) == floodplain_features.end()) continue;
        const auto* tile = Rules().map.GetPlot(plot);
        if (tile && (Rules().plots.at(plot).feature == i || builder.CanHaveFeature(*tile, i))) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x2de7750
std::vector<Simulation::MapTurn::Id> Manager::GenerateOneFloodplain(const Instance& river, bool reverse,
        Simulation::MapTurn::Id minimum, Simulation::MapTurn::Id maximum, const GameCore::Map::Terrain::Builder& builder) const {
    auto plots = river.plots;
    if (reverse) std::ranges::reverse(plots);
    std::vector<Simulation::MapTurn::Id> result;
    for (Simulation::MapTurn::Id plot : plots) {
        if (GetValidFloodplain(plot, builder) != -1) {
            result.push_back(plot);
            if (std::ssize(result) >= maximum) return result;
        } else {
            if (std::ssize(result) >= minimum) return result;
            result.clear();
        }
    }
    if (std::ssize(result) < minimum) result.clear();
    return result;
}

} // namespace GameCore::Map::River

namespace Simulation::MapTurn {

namespace {
void index_floodplain(GameCore::Map::River::RiverDataModel& model, const GameCore::Map::River::Instance& river, Id plot) {
    if (plot >= 0 && plot < std::ssize(model.floodplain_river_ids))
        model.floodplain_river_ids[plot].push_back(river.GetID());
}
} // namespace

} // namespace Simulation::MapTurn

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de7540
void Manager::GenerateFloodplains(bool reverse, Simulation::MapTurn::Id minimum, Simulation::MapTurn::Id maximum, std::vector<Simulation::MapTurn::Id>* output,
        GameCore::Map::Terrain::Builder& builder, const Simulation::MapTurn::FloodSettings& settings) {
    if (output) output->clear();
    for (auto* river : EditRiverModel().rivers) {
        for (Simulation::MapTurn::Id plot : GenerateOneFloodplain(*river, reverse, minimum, maximum, builder)) {
            const auto* tile = Rules().map.GetPlot(plot);
            const Simulation::MapTurn::Id feature = GetValidFloodplain(plot, builder);
            if (tile) builder.SetFeatureType(*tile, feature, -1);
            river->floodplains.push_back(plot);
            Simulation::MapTurn::index_floodplain(*this, *river, plot);
            if (output) output->push_back(plot);
        }
        river->StoreRiverFloodingData(settings);
    }
}

// Linux XP2 RVA 0x2de9720
Simulation::MapTurn::Id Manager::HasFloodplainFeature(Simulation::MapTurn::Id plot) const {
    if (!Rules().map.GetPlot(plot)) return -1;
    const Simulation::MapTurn::Id feature = Rules().plots.at(plot).feature;
    if (feature == -1) return -1;
    const auto hash = Rules().defs.features.at(feature).hash;
    return std::ranges::find(floodplain_features, hash) == floodplain_features.end() ? -1 : feature;
}

// Linux XP2 RVA 0x2de7b70
bool Manager::FindFloodplain(const Instance& river, PlotIndexVector& output) const {
    output.clear();
    Simulation::MapTurn::Id gaps = 0;
    for (auto it = river.plots.rbegin(); it != river.plots.rend(); ++it) {
        if (HasFloodplainFeature(*it) != -1) {
            output.push_back(*it);
            gaps = 0;
        } else if (++gaps > 1) {
            if (output.size() > 2) break;
            output.clear();
        }
    }
    return !output.empty();
}

// Linux XP2 RVA 0x2de7a40
void Manager::RestoreFloodplains(const Simulation::MapTurn::FloodSettings& settings) {
    for (auto* river : EditRiverModel().rivers) {
        if (FindFloodplain(*river, river->floodplains)) {
            if (river->floodplains.size() > 32) river->floodplains.resize(32);
            for (Simulation::MapTurn::Id plot : river->floodplains) Simulation::MapTurn::index_floodplain(*this, *river, plot);
        }
        river->StoreRiverFloodingData(settings);
    }
}

// Linux XP2 RVA 0x2de9790
void Manager::OnPostWorldBuilderMapLoad(const Simulation::MapTurn::FloodSettings& settings) {
    RestoreFloodplains(settings);
}

// Linux XP2 RVA 0x2de91a0
Simulation::MapTurn::Id Manager::GetFloodPreventionDistrict() const {
    for (auto row : districts) if (row.prevents_floods && row.type != -1) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2de9220
Simulation::MapTurn::Id Manager::GetFloodPreventionBuilding() const {
    for (auto row : buildings) if (row.prevents_floods && row.type != -1) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2de5da0
bool RiverDataModel::HasWonderOnFloodplain(const GameCore::Map::Improvement::Yields& rules, Simulation::MapTurn::Id building, Simulation::MapTurn::Id type,
        bool, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const {
    const auto* river = GetRiver(type);
    if (!river) return false;
    if (!river->IsFloodable()) return true;
    for (Simulation::MapTurn::Id index : river->GetFloodplains()) {
        const auto& plot = rules.plots.at(index);
        if (plot.wonder != building || (player != -1 && player != plot.owner)) continue;
        if (!plot.district || plot.district->pillaged || !rules.IsWonderComplete(plot)) continue;
        owner = plot.district->owner.value_or(plot.owner);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dea1a0
bool Manager::HasWonderOnFloodplain(Simulation::MapTurn::Id building, Simulation::MapTurn::Id type, bool, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const {
    return GetRiverModel().HasWonderOnFloodplain(Rules(), building, type, false, player, owner);
}

// Linux XP2 RVA 0x2de9690
bool Manager::IsFloodplainRevealed(Simulation::MapTurn::Id type, Simulation::MapTurn::Id player,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& is_revealed) const {
    const auto* river = GetRiver(type);
    if (!river) return false;
    for (Simulation::MapTurn::Id index : river->floodplains) if (is_revealed(player, index)) return true;
    return false;
}

// Linux XP2 RVA 0x2dea1e0
bool Manager::AvoidsRandomEvent(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id event,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& model_avoids) const {
    return model_avoids(plot, event);
}

// Linux XP2 RVA 0x21d5a00
const PlotIndexVector& Instance::GetRiverFloodplains() const {
    return floodplains;
}

// Linux XP2 RVA 0x2d61460
Simulation::PlotYield::Index Instance::GetEdgeCount() const {
    return static_cast<Simulation::PlotYield::Index>(edges.size());
}

// Linux XP2 RVA 0x2d72510
PlotIndexVector& Instance::EditPlots() {
    return plots;
}

// XP2 pending 0x2dea3e0
AutoVariableString Instance::toString() const {
    /* XP2 assembly
    0x2dea3e0: push   rbp
    0x2dea3e1: push   r15
    0x2dea3e3: push   r14
    0x2dea3e5: push   r12
    0x2dea3e7: push   rbx
    0x2dea3e8: mov    rbp,rsi
    0x2dea3eb: mov    rbx,rdi
    0x2dea3ee: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dea3f3: mov    esi,0x100
    0x2dea3f8: mov    rdi,rbx
    0x2dea3fb: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dea400: mov    r14d,DWORD PTR [rbp+0x0]
    0x2dea404: mov    r15d,DWORD PTR [rbp+0x4]
    0x2dea408: mov    r12d,DWORD PTR [rbp+0x48]
    0x2dea40c: add    rbp,0x50
    0x2dea410: mov    rdi,rbp
    0x2dea413: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dea418: mov    rbp,rax
    0x2dea41b: lea    rsi,[rip+0x1b2b98]        # 2f9cfba <typeinfo name for GameCore::Map::River::Manager+0x34a>
    0x2dea422: xor    eax,eax
    0x2dea424: mov    rdi,rbx
    0x2dea427: mov    edx,r14d
    0x2dea42a: mov    ecx,r15d
    0x2dea42d: mov    r8d,r12d
    0x2dea430: mov    r9,rbp
    0x2dea433: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dea438: mov    rax,rbx
    0x2dea43b: pop    rbx
    0x2dea43c: pop    r12
    0x2dea43e: pop    r14
    0x2dea440: pop    r15
    0x2dea442: pop    rbp
    0x2dea443: ret
    0x2dea444: mov    rbp,rax
    0x2dea447: mov    rdi,rbx
    0x2dea44a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dea44f: mov    rdi,rbp
    0x2dea452: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dea3e0);
}

// Linux XP2 RVA 0x21d5730
bool Manager::IsPlotFloodable(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().IsPlotFloodable(plot);
}

// Linux XP2 RVA 0x21d5750
FixedPointT<8> Manager::GetFloodPeriod(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id minimum_severity) const {
    return FixedPointT<8>::FromRaw(GetRiverModel().GetFloodPeriod(plot, minimum_severity));
}

// Linux XP2 RVA 0x29efc10
bool Manager::CanBeFlooded(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().CanBeFlooded(plot);
}

// Linux XP2 RVA 0x2d61440
Instance* Manager::EditRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction) {
    return EditRiverModel().EditRiverAtEdge(plot, direction, *this);
}

// Linux XP2 RVA 0x2de61f0
const Manager& Manager::Get(const Simulation::Components::Map* parent) {
    auto* slot = parent->GetComponentByIndex(parent->river_index);
    return *static_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2de6210
const Manager& Manager::Get(const Simulation::Components::Map& parent) {
    auto* slot = parent.GetComponentByIndex(parent.river_index);
    return *static_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2de6250
Manager& Manager::Edit(Simulation::Components::Map* parent) {
    auto* slot = parent->EditComponentByIndex(parent->river_index);
    return *static_cast<Manager*>(slot);
}

// Linux XP2 RVA 0x2de6270
Manager& Manager::Edit(Simulation::Components::Map& parent) {
    auto* slot = parent.EditComponentByIndex(parent.river_index);
    return *static_cast<Manager*>(slot);
}

// Linux XP2 RVA 0x2de6300
Manager* Manager::CreateComponent(GameCore::Map::IInstance* owner) {
    return new Manager(owner);
}

// Linux XP2 RVA 0x2de8600
void Manager::SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    auto* game = Reporting::Notification::ActiveGame();
    if (!game || !game->visibility || !Context::Globals::GetDefinitions()) return;
    const auto* event = Definitions::GetRandomEventDefinitions().Find(unsigned(eEvent));
    const int river = int(eRiver);
    if (!event || !GetRiver(river)) return;
    const auto location = GetFloodplainLocation(river);
    unsigned type;
    std::string key;
    using Simulation::SavedText;
    SavedText summary{};
    if (bMitigated) {
        int owner = -1;
        const int district = GetFloodPreventionDistrict();
        const int building = GetFloodPreventionBuilding();
        const char* name = nullptr;
        if (district != -1 && HasDistrictOnFloodplain(district, river, true, -1, owner)) {
            if (const auto* row = Definitions::GetDistrictDefinitions().Find(district)) name = row->GetName();
        } else if (building != -1 && HasWonderOnFloodplain(building, river, true, -1, owner)) {
            if (const auto* row = Definitions::GetBuildingDefinitions().Find(building)) name = row->GetName();
        }
        if (!name) return;
        type = 0x2dbbe750;
        key = "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED";
        summary.arguments = {{SavedText{GetRiverName(river), {}}}, {SavedText{name, {}}}, {iFertilityAdded}};
    } else {
        constexpr unsigned types[]{0x25508c39, 0x5257bcaf, 0xcb5eed15};
        const int severity = event->GetSeverity();
        if (unsigned(severity) >= std::size(types)) return;
        type = types[severity];
        key = "LOC_NOTIFICATION_RIVER_FLOODS_SEV" + std::to_string(severity);
        summary.arguments = {{SavedText{GetRiverName(river), {}}}, {iTilesDamaged}, {iPopLost}, {iUnitsLost}, {iFertilityAdded}};
    }
    summary.key = key + "_SUMMARY";
    const SavedText message{key + "_MESSAGE", {}};
    for (int player : game->GetAliveMajors()) {
        if (IsFloodplainRevealed(river, player, [game](int id, int plot) {
                return game->visibility->GetVisibility(id).IsRevealed(unsigned(plot));
            }))
            Reporting::Notification::Send(PlayerTypes(player), {type}, location, message, summary);
    }
}

// Linux XP2 RVA 0x2dea460, 0x2dea490
Manager::~Manager() = default;

// Linux XP2 RVA 0x2de4d20, 0x2de4dd0
RiverDataModel::~RiverDataModel() {
    ClearRivers();
}

// Linux XP2 RVA 0x2a13640
const Instance* Manager::GetRiverInstanceForFloodplain(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(plot);
}

} // namespace GameCore::Map::River
