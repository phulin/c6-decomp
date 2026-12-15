#include "GameCore/Utilities/WeightedVector.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/River/Manager.hpp"

#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/WorldTurn.hpp"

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

bool erase_first(std::vector<Id>& values, Id value) {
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

Instance::Instance(Simulation::PlotYield::Index type, std::vector<Simulation::PlotYield::Index> plains, std::vector<Simulation::PlotYield::Flood> floods,
             std::vector<Simulation::PlotCoord> edges)
    : type(type), floodplains(std::move(plains)), floods(std::move(floods)), edges(std::move(edges)) {}

// Linux XP2 RVA 0x2a13660
const std::vector<Simulation::PlotYield::Index>& Instance::GetFloodplains() const { return floodplains; }

// Linux XP2 RVA 0x2d724f0
const std::vector<Simulation::PlotYield::Index>& Instance::GetPlots() const { return plots; }

// Linux XP2 RVA 0x2de9cf0
const std::vector<Simulation::PlotCoord>& Instance::GetEdges() const { return edges; }

// Linux XP2 RVA 0x2d67000
Simulation::PlotYield::Hash Instance::GetDiscoveringCiv() const { return discovering_civ; }

// Linux XP2 RVA 0x2d67010
const std::string& Instance::GetCustomName() const { return custom_name; }

// Linux XP2 RVA 0x2d67020
void Instance::SetType(Simulation::PlotYield::Index value) { type = value; }

// Linux XP2 RVA 0x2d67030
void Instance::SetDiscoveringCiv(Simulation::PlotYield::Hash value) { discovering_civ = value; }

// Linux XP2 RVA 0x2d67040
void Instance::SetCustomName(const std::string& value) { custom_name = value; }

// Linux XP2 RVA 0x2de9d90
const std::vector<Simulation::PlotYield::Index>& Instance::GetFloodPeriods() const { return periods_q8; }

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
            periods_q8.push_back(-256);
            chances_q8.push_back(0);
        }
        const float frequency = settings.events.GetFrequency(settings.realism, row.type);
        if (!(frequency > 0)) continue;
        // FixedPointT<8> stores the floor and the low eight fractional bits separately.
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid flood frequency");
        const Simulation::PlotYield::Index raw = Simulation::PlotYield::Index((Simulation::PlotYield::Hash(whole) << 8) | Simulation::PlotYield::Hash((frequency - whole) * 256));
        periods_q8.at(severity) = Simulation::divide_q8(turns, raw);
        chances_q8.at(severity) = Simulation::divide_q8(100 * 256, periods_q8[severity]);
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
    return IsEdgeInRiver(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), manager);
}

// Linux XP2 RVA 0x2de4830
Simulation::PlotYield::Index Instance::GetRiverEdgeIndex(Simulation::PlotYield::Index a, Simulation::PlotYield::Index b, const Manager& manager) const {
    if (!IsPlotInRiver(a, manager) || !IsPlotInRiver(b, manager)) return -1;
    for (Simulation::PlotYield::Index i = 0; i < std::ssize(edges); ++i) if (Simulation::matches(edges[i], a, b)) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4800
Simulation::PlotYield::Index Instance::GetRiverEdgeIndex(Simulation::PlotYield::Index plot, Direction direction, const Manager& manager) const {
    return GetRiverEdgeIndex(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), manager);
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
    return InsertEdge(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Simulation::PlotYield::Index(direction)), position, manager);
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
const std::vector<Simulation::PlotCoord>* RiverDataModel::GetRiverEdges(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetEdges().empty()) return &river->GetEdges();
    return nullptr;
}

// Linux XP2 RVA 0x2de58b0
const std::vector<Simulation::PlotCoord>* RiverDataModel::GetRiverEdgesAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetEdges() : nullptr;
}

// Linux XP2 RVA 0x2de58f0
const std::vector<Simulation::MapTurn::Id>* RiverDataModel::GetRiverPlotsAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetPlots() : nullptr;
}

// Linux XP2 RVA 0x2de59f0
const std::vector<Simulation::MapTurn::Id>* RiverDataModel::GetFloodplainPlots(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetFloodplains().empty()) return &river->GetFloodplains();
    return nullptr;
}

// Linux XP2 RVA 0x2de5a70
const std::vector<Simulation::MapTurn::Id>* RiverDataModel::GetFloodplainPlotsAtIndex(std::uint32_t i) const {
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
                chance = Simulation::MapTurn::Id(std::uint32_t(chance) + Simulation::divide_q8(100 * 256, periods.at(i)));
            }
        }
    }
    return chance > 0 ? Simulation::divide_q8(100 * 256, chance) : -256;
}

// Linux XP2 RVA 0x2de4c00
RiverDataModel::RiverDataModel() = default;

RiverDataModel::RiverDataModel(std::vector<Instance*> rows, std::vector<std::vector<Simulation::MapTurn::Id>> ids)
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
    const auto* binding = dynamic_cast<const Simulation::Components::RiverComponent*>(slot);
    return binding ? &binding->manager : nullptr;
}

// Linux XP2 RVA 0x2de6230
Manager* Manager::Edit(Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    auto* slot = game.map->EditComponentByIndex(game.map->river_index);
    auto* binding = dynamic_cast<Simulation::Components::RiverComponent*>(slot);
    return binding ? &binding->manager : nullptr;
}

// Linux XP2 RVA 0x2de6380
Manager::Manager(const GameCore::Map::Improvement::Yields& input, std::vector<Instance*> initial)
    : RiverDataModel{std::move(initial)}, rules(input), parent(&input.map) {}

// Linux XP2 RVA 0x2de6420
void Manager::Initialize(const GameCore::Map::IInstance* map) { parent = map; }

// Linux XP2 RVA 0x2de6430
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2de9f60
const GameCore::Map::IInstance* Manager::GetParent() const { return parent; }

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
        const auto count = rules.map.GetPlotCount();
        model.plot_river_ids.assign(count, {});
        model.floodplain_river_ids.assign(count, {});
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
    InsertRiverEdge(plot, rules.map.GetAdjacentPlotIndex(plot, Simulation::MapTurn::Id(direction)), id, position);
}

// Linux XP2 RVA 0x2de6f40
void Manager::InsertRiverEdge(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position) {
    InsertRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id, position);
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
    AddRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id);
}

// Linux XP2 RVA 0x2de6ed0
void Manager::AddRiverEdge(Simulation::PlotCoord plot, Simulation::MapTurn::RiverDirection direction, Simulation::MapTurn::Id id) {
    AddRiverEdge(plot, GetParent()->GetAdjacentPlotLocation(plot, Simulation::MapTurn::Id(direction)), id);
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
    RemoveRiverEdge(plot, rules.map.GetAdjacentPlotIndex(plot, Simulation::MapTurn::Id(direction)), id);
}

// Linux XP2 RVA 0x2de7130
void Manager::RemoveRiverEdge(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::MapTurn::Id id) {
    RemoveRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id);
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
            river->type = ChooseRiverName(civ, gameplay);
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
        if (!river->GetCustomName().empty()) name = river->GetCustomName();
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
        auto name = river->GetCustomName();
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
    const auto& features = rules.defs.features;
    for (Simulation::MapTurn::Id i = 0; i < std::ssize(features); ++i) {
        if (std::ranges::find(floodplain_features, features[i].hash) == floodplain_features.end()) continue;
        const auto* tile = rules.map.GetPlot(plot);
        if (tile && (rules.plots.at(plot).feature == i || builder.CanHaveFeature(*tile, i))) return i;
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
            const auto* tile = rules.map.GetPlot(plot);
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
    if (!rules.map.GetPlot(plot)) return -1;
    const Simulation::MapTurn::Id feature = rules.plots.at(plot).feature;
    if (feature == -1) return -1;
    const auto hash = rules.defs.features.at(feature).hash;
    return std::ranges::find(floodplain_features, hash) == floodplain_features.end() ? -1 : feature;
}

// Linux XP2 RVA 0x2de7b70
bool Manager::FindFloodplain(const Instance& river, std::vector<Simulation::MapTurn::Id>& output) const {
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
    return GetRiverModel().HasWonderOnFloodplain(rules, building, type, false, player, owner);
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
const std::vector<Simulation::PlotYield::Index>& Instance::GetRiverFloodplains() const {
    return floodplains;
}

// Linux XP2 RVA 0x2d61460
Simulation::PlotYield::Index Instance::GetEdgeCount() const {
    return static_cast<Simulation::PlotYield::Index>(edges.size());
}

// Linux XP2 RVA 0x2d72510
std::vector<Simulation::PlotYield::Index>& Instance::EditPlots() {
    return plots;
}

// XP2 pending 0x2de3ee0
void Instance::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x2de3ee0: push   r14
    0x2de3ee2: push   rbx
    0x2de3ee3: push   rax
    0x2de3ee4: mov    rbx,rsi
    0x2de3ee7: mov    r14,rdi
    0x2de3eea: lea    rsi,[rip+0x1b8d43]        # 2f9cc34 <GameCore::Map::River::RiverInstance_CurrentVersion>
    0x2de3ef1: mov    rdi,rbx
    0x2de3ef4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2de3ef9: mov    rdi,rbx
    0x2de3efc: mov    rsi,r14
    0x2de3eff: call   1fa0a80 <Serialization::operator<<(Serialization::OStream&, GameCore::NamedRiverTypes const&)@plt>
    0x2de3f04: lea    rsi,[r14+0x4]
    0x2de3f08: mov    rdi,rbx
    0x2de3f0b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2de3f10: lea    rsi,[r14+0x8]
    0x2de3f14: mov    rdi,rbx
    0x2de3f17: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de3f1c: lea    rsi,[r14+0x28]
    0x2de3f20: mov    rdi,rbx
    0x2de3f23: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de3f28: lea    rsi,[r14+0x48]
    0x2de3f2c: mov    rdi,rbx
    0x2de3f2f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2de3f34: lea    rsi,[r14+0x50]
    0x2de3f38: mov    rdi,rbx
    0x2de3f3b: call   1efe430 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2de3f40: lea    rsi,[r14+0x78]
    0x2de3f44: mov    rdi,rbx
    0x2de3f47: call   1ea76e0 <Serialization::OStream& Serialization::operator<< <GameCore::Map::River::Flood>(Serialization::OStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator> const&)@plt>
    0x2de3f4c: lea    rsi,[r14+0x58]
    0x2de3f50: mov    rdi,rbx
    0x2de3f53: call   1f3aea0 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator> const&)@plt>
    0x2de3f58: lea    rsi,[r14+0x98]
    0x2de3f5f: mov    rdi,rbx
    0x2de3f62: call   1e59d30 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> >(Serialization::OStream&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de3f67: lea    rsi,[r14+0xb8]
    0x2de3f6e: mov    rdi,rbx
    0x2de3f71: add    rsp,0x8
    0x2de3f75: pop    rbx
    0x2de3f76: pop    r14
    0x2de3f78: jmp    1e59d30 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> >(Serialization::OStream&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    */
    ::xp2::unimplemented(0x2de3ee0);
}

// XP2 pending 0x2de3fa0
void Instance::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x2de3fa0: push   r14
    0x2de3fa2: push   rbx
    0x2de3fa3: sub    rsp,0x18
    0x2de3fa7: mov    r14,rsi
    0x2de3faa: mov    rbx,rdi
    0x2de3fad: lea    rsi,[rsp+0xc]
    0x2de3fb2: mov    rdi,r14
    0x2de3fb5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2de3fba: mov    rdi,r14
    0x2de3fbd: mov    rsi,rbx
    0x2de3fc0: call   1f89290 <Serialization::operator>>(Serialization::IStream&, GameCore::NamedRiverTypes&)@plt>
    0x2de3fc5: lea    rsi,[rbx+0x4]
    0x2de3fc9: mov    rdi,r14
    0x2de3fcc: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2de3fd1: lea    rsi,[rbx+0x8]
    0x2de3fd5: mov    rdi,r14
    0x2de3fd8: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2de3fdd: lea    rsi,[rbx+0x28]
    0x2de3fe1: mov    rdi,r14
    0x2de3fe4: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2de3fe9: lea    rsi,[rbx+0x48]
    0x2de3fed: mov    rdi,r14
    0x2de3ff0: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2de3ff5: lea    rsi,[rbx+0x50]
    0x2de3ff9: mov    rdi,r14
    0x2de3ffc: call   1ed01b0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)@plt>
    0x2de4001: lea    rsi,[rbx+0x78]
    0x2de4005: mov    rdi,r14
    0x2de4008: call   1e77400 <Serialization::IStream& Serialization::operator>><GameCore::Map::River::Flood>(Serialization::IStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator>&)@plt>
    0x2de400d: cmp    DWORD PTR [rsp+0xc],0x4
    0x2de4012: jl     2de4020
    0x2de4014: lea    rsi,[rbx+0x58]
    0x2de4018: mov    rdi,r14
    0x2de401b: call   1ed0bc0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator>&)@plt>
    0x2de4020: lea    rsi,[rbx+0x98]
    0x2de4027: mov    edx,DWORD PTR [rsp+0xc]
    0x2de402b: mov    DWORD PTR [rsp+0x14],0x2
    0x2de4033: lea    rcx,[rsp+0x14]
    0x2de4038: mov    rdi,r14
    0x2de403b: mov    r8,rsi
    0x2de403e: call   1fafcb0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<FixedPointT<8u>, eastl::allocator>, eastl::vector<FixedPointT<8u>, eastl::allocator>&>(Serialization::IStream&, eastl::vector<FixedPointT<8u>, eastl::allocator>&, int, int&&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2de4043: add    rbx,0xb8
    0x2de404a: mov    edx,DWORD PTR [rsp+0xc]
    0x2de404e: mov    DWORD PTR [rsp+0x10],0x2
    0x2de4056: lea    rcx,[rsp+0x10]
    0x2de405b: mov    rdi,r14
    0x2de405e: mov    rsi,rbx
    0x2de4061: mov    r8,rbx
    0x2de4064: call   1fafcb0 <Serialization::IStream& Serialization::ReadVersioned<eastl::vector<FixedPointT<8u>, eastl::allocator>, eastl::vector<FixedPointT<8u>, eastl::allocator>&>(Serialization::IStream&, eastl::vector<FixedPointT<8u>, eastl::allocator>&, int, int&&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2de4069: add    rsp,0x18
    0x2de406d: pop    rbx
    0x2de406e: pop    r14
    0x2de4070: ret
    */
    ::xp2::unimplemented(0x2de3fa0);
}

// XP2 pending 0x2de9b90
void Instance::Destruct() {
    /* XP2 assembly
    0x2de9b90: push   rbx
    0x2de9b91: mov    rbx,rdi
    0x2de9b94: lea    rdi,[rbx+0xb8]
    0x2de9b9b: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2de9ba0: lea    rdi,[rbx+0x98]
    0x2de9ba7: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2de9bac: lea    rdi,[rbx+0x78]
    0x2de9bb0: call   1f9b4d0 <eastl::vector<GameCore::Map::River::Flood, eastl::allocator>::~vector()@plt>
    0x2de9bb5: lea    rdi,[rbx+0x58]
    0x2de9bb9: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2de9bbe: lea    rdi,[rbx+0x50]
    0x2de9bc2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2de9bc7: lea    rdi,[rbx+0x28]
    0x2de9bcb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2de9bd0: add    rbx,0x8
    0x2de9bd4: mov    rdi,rbx
    0x2de9bd7: pop    rbx
    0x2de9bd8: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2de9b90);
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
    return static_cast<const Simulation::Components::RiverComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2de6210
const Manager& Manager::Get(const Simulation::Components::Map& parent) {
    auto* slot = parent.GetComponentByIndex(parent.river_index);
    return static_cast<const Simulation::Components::RiverComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2de6250
Manager& Manager::Edit(Simulation::Components::Map* parent) {
    auto* slot = parent->EditComponentByIndex(parent->river_index);
    return static_cast<Simulation::Components::RiverComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2de6270
Manager& Manager::Edit(Simulation::Components::Map& parent) {
    auto* slot = parent.EditComponentByIndex(parent.river_index);
    return static_cast<Simulation::Components::RiverComponent*>(slot)->manager;
}

// XP2 pending 0x2de6300
GameCore::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2de6300: push   rbp
    0x2de6301: push   r14
    0x2de6303: push   rbx
    0x2de6304: mov    rbp,rdi
    0x2de6307: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2de630c: mov    r14d,eax
    0x2de630f: lea    rdx,[rip+0x1b69c7]        # 2f9ccdd <typeinfo name for GameCore::Map::River::Manager+0x6d>
    0x2de6316: mov    edi,0x1b0
    0x2de631b: mov    ecx,0x423
    0x2de6320: mov    r8d,0x33
    0x2de6326: xor    r9d,r9d
    0x2de6329: mov    esi,r14d
    0x2de632c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2de6331: mov    rbx,rax
    0x2de6334: mov    rdi,rbx
    0x2de6337: mov    rsi,rbp
    0x2de633a: call   1e5ad00 <GameCore::Map::River::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2de633f: mov    rax,rbx
    0x2de6342: pop    rbx
    0x2de6343: pop    r14
    0x2de6345: pop    rbp
    0x2de6346: ret
    0x2de6347: mov    rbp,rax
    0x2de634a: lea    rdx,[rip+0x1b698c]        # 2f9ccdd <typeinfo name for GameCore::Map::River::Manager+0x6d>
    0x2de6351: mov    ecx,0x423
    0x2de6356: mov    r8d,0x33
    0x2de635c: xor    r9d,r9d
    0x2de635f: mov    rdi,rbx
    0x2de6362: mov    esi,r14d
    0x2de6365: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2de636a: mov    rdi,rbp
    0x2de636d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2de6300);
}

// XP2 pending 0x2de6450
bool Manager::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2de6450: push   rbp
    0x2de6451: push   r15
    0x2de6453: push   r14
    0x2de6455: push   r13
    0x2de6457: push   r12
    0x2de6459: push   rbx
    0x2de645a: sub    rsp,0x18
    0x2de645e: mov    r13,rsi
    0x2de6461: mov    r14,rdi
    0x2de6464: lea    rsi,[rsp+0x14]
    0x2de6469: mov    rdi,r13
    0x2de646c: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2de6471: cmp    DWORD PTR [rsp+0x14],0x4
    0x2de6476: jl     2de648e
    0x2de6478: mov    rdi,r14
    0x2de647b: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de6480: lea    rsi,[rax+0x28]
    0x2de6484: mov    rdi,r13
    0x2de6487: call   1e94340 <Serialization::IStream& operator>><int, GameCore::Map::River::RiverDataModel>(Serialization::IStream&, FAutoVariable<int, GameCore::Map::River::RiverDataModel>&)@plt>
    0x2de648c: jmp    2de64ac
    0x2de648e: mov    DWORD PTR [rsp+0x8],0x0
    0x2de6496: mov    rdi,r14
    0x2de6499: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de649e: lea    rdi,[rax+0x28]
    0x2de64a2: lea    rsi,[rsp+0x8]
    0x2de64a7: call   1e5c240 <FAutoVariable<int, GameCore::Map::River::RiverDataModel>::operator=(int&&)@plt>
    0x2de64ac: lea    rsi,[rsp+0x10]
    0x2de64b1: mov    rdi,r13
    0x2de64b4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2de64b9: mov    eax,DWORD PTR [rsp+0x10]
    0x2de64bd: lea    ecx,[rax-0x1]
    0x2de64c0: mov    DWORD PTR [rsp+0x10],ecx
    0x2de64c4: test   eax,eax
    0x2de64c6: je     2de6596
    0x2de64cc: lea    r15,[rip+0x1b680a]        # 2f9ccdd <typeinfo name for GameCore::Map::River::Manager+0x6d>
    0x2de64d3: lea    r12,[rsp+0x8]
    0x2de64d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2de64e0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2de64e5: mov    ebp,eax
    0x2de64e7: mov    edi,0xd8
    0x2de64ec: mov    ecx,0x454
    0x2de64f1: mov    r8d,0x33
    0x2de64f7: xor    r9d,r9d
    0x2de64fa: mov    esi,ebp
    0x2de64fc: mov    rdx,r15
    0x2de64ff: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2de6504: mov    rbx,rax
    0x2de6507: xorps  xmm0,xmm0
    0x2de650a: movups XMMWORD PTR [rbx+0xc0],xmm0
    0x2de6511: movups XMMWORD PTR [rbx+0xb0],xmm0
    0x2de6518: movups XMMWORD PTR [rbx+0xa0],xmm0
    0x2de651f: movups XMMWORD PTR [rbx+0x90],xmm0
    0x2de6526: movups XMMWORD PTR [rbx+0x80],xmm0
    0x2de652d: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2de6531: movups XMMWORD PTR [rbx+0x60],xmm0
    0x2de6535: movups XMMWORD PTR [rbx+0x50],xmm0
    0x2de6539: movups XMMWORD PTR [rbx+0x40],xmm0
    0x2de653d: movups XMMWORD PTR [rbx+0x30],xmm0
    0x2de6541: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2de6545: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2de6549: movups XMMWORD PTR [rbx],xmm0
    0x2de654c: mov    QWORD PTR [rbx+0xd0],0x0
    0x2de6557: mov    rdi,rbx
    0x2de655a: call   1eff110 <GameCore::Map::River::Instance::Instance()@plt>
    0x2de655f: mov    QWORD PTR [rsp+0x8],rbx
    0x2de6564: mov    rdi,r13
    0x2de6567: mov    rsi,rbx
    0x2de656a: call   1fb1140 <Serialization::operator>>(Serialization::IStream&, GameCore::Map::River::Instance&)@plt>
    0x2de656f: mov    rdi,r14
    0x2de6572: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de6577: lea    rdi,[rax+0x8]
    0x2de657b: mov    rsi,r12
    0x2de657e: call   1e760f0 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::push_back(GameCore::Map::River::Instance* const&)@plt>
    0x2de6583: mov    eax,DWORD PTR [rsp+0x10]
    0x2de6587: lea    ecx,[rax-0x1]
    0x2de658a: mov    DWORD PTR [rsp+0x10],ecx
    0x2de658e: test   eax,eax
    0x2de6590: jne    2de64e0
    0x2de6596: mov    rdi,r14
    0x2de6599: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de659e: lea    rbx,[rax+0x40]
    0x2de65a2: mov    ebp,DWORD PTR [rsp+0x14]
    0x2de65a6: mov    DWORD PTR [rsp+0x8],0x3
    0x2de65ae: mov    rdi,r14
    0x2de65b1: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de65b6: lea    r8,[rax+0x40]
    0x2de65ba: lea    rcx,[rsp+0x8]
    0x2de65bf: mov    rdi,r13
    0x2de65c2: mov    rsi,rbx
    0x2de65c5: mov    edx,ebp
    0x2de65c7: call   1e455d0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&)@plt>
    0x2de65cc: mov    rdi,r14
    0x2de65cf: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de65d4: lea    rbx,[rax+0xa0]
    0x2de65db: mov    ebp,DWORD PTR [rsp+0x14]
    0x2de65df: mov    DWORD PTR [rsp+0x8],0x3
    0x2de65e7: mov    rdi,r14
    0x2de65ea: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de65ef: lea    r8,[rax+0xa0]
    0x2de65f6: lea    rcx,[rsp+0x8]
    0x2de65fb: mov    rdi,r13
    0x2de65fe: mov    rsi,rbx
    0x2de6601: mov    edx,ebp
    0x2de6603: call   1e455d0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>&)@plt>
    0x2de6608: mov    rdi,r14
    0x2de660b: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de6610: lea    rdi,[rax+0x28]
    0x2de6614: mov    DWORD PTR [rsp+0x8],0x0
    0x2de661c: lea    rsi,[rsp+0x8]
    0x2de6621: call   1e53ff0 <FAutoVariable<int, GameCore::Map::River::RiverDataModel>::operator==(int const&) const@plt>
    0x2de6626: test   al,al
    0x2de6628: je     2de66a3
    0x2de662a: mov    rdi,r14
    0x2de662d: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de6632: mov    rbp,rax
    0x2de6635: add    rbp,0x8
    0x2de6639: mov    rdi,rbp
    0x2de663c: call   1f329b0 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::begin()@plt>
    0x2de6641: mov    rbx,rax
    0x2de6644: mov    rdi,rbp
    0x2de6647: call   1e94ba0 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::end()@plt>
    0x2de664c: mov    r15,rax
    0x2de664f: xor    r12d,r12d
    0x2de6652: cmp    rbx,r15
    0x2de6655: je     2de6684
    0x2de6657: nop    WORD PTR [rax+rax*1+0x0]
    0x2de6660: mov    rbp,QWORD PTR [rbx]
    0x2de6663: mov    rdi,rbp
    0x2de6666: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2de666b: cmp    eax,r12d
    0x2de666e: jle    2de667b
    0x2de6670: mov    rdi,rbp
    0x2de6673: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2de6678: mov    r12d,eax
    0x2de667b: add    rbx,0x8
    0x2de667f: cmp    r15,rbx
    0x2de6682: jne    2de6660
    0x2de6684: add    r12d,0x1
    0x2de6688: mov    DWORD PTR [rsp+0x8],r12d
    0x2de668d: mov    rdi,r14
    0x2de6690: call   1e9f840 <GameCore::Map::River::Manager::EditRiverModel()@plt>
    0x2de6695: lea    rdi,[rax+0x28]
    0x2de6699: lea    rsi,[rsp+0x8]
    0x2de669e: call   1e5c240 <FAutoVariable<int, GameCore::Map::River::RiverDataModel>::operator=(int&&)@plt>
    0x2de66a3: mov    al,0x1
    0x2de66a5: add    rsp,0x18
    0x2de66a9: pop    rbx
    0x2de66aa: pop    r12
    0x2de66ac: pop    r13
    0x2de66ae: pop    r14
    0x2de66b0: pop    r15
    0x2de66b2: pop    rbp
    0x2de66b3: ret
    0x2de66b4: mov    r14,rax
    0x2de66b7: lea    rdx,[rip+0x1b661f]        # 2f9ccdd <typeinfo name for GameCore::Map::River::Manager+0x6d>
    0x2de66be: mov    ecx,0x454
    0x2de66c3: mov    r8d,0x33
    0x2de66c9: xor    r9d,r9d
    0x2de66cc: mov    rdi,rbx
    0x2de66cf: mov    esi,ebp
    0x2de66d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2de66d6: mov    rdi,r14
    0x2de66d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2de6450);
}

// XP2 pending 0x2de66e0
bool Manager::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2de66e0: push   r15
    0x2de66e2: push   r14
    0x2de66e4: push   r12
    0x2de66e6: push   rbx
    0x2de66e7: push   rax
    0x2de66e8: mov    r15,rsi
    0x2de66eb: mov    r14,rdi
    0x2de66ee: lea    rsi,[rip+0x1b6543]        # 2f9cc38 <GameCore::Map::River::RiverManager_CurrentVersion>
    0x2de66f5: mov    rdi,r15
    0x2de66f8: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2de66fd: mov    rdi,r14
    0x2de6700: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2de6705: lea    rsi,[rax+0x28]
    0x2de6709: mov    rdi,r15
    0x2de670c: call   1ec68e0 <Serialization::OStream& operator<< <int, GameCore::Map::River::RiverDataModel>(Serialization::OStream&, FAutoVariable<int, GameCore::Map::River::RiverDataModel> const&)@plt>
    0x2de6711: mov    rdi,r14
    0x2de6714: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2de6719: lea    rdi,[rax+0x8]
    0x2de671d: call   1e1eec0 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::size() const@plt>
    0x2de6722: mov    DWORD PTR [rsp+0x4],eax
    0x2de6726: lea    rsi,[rsp+0x4]
    0x2de672b: mov    rdi,r15
    0x2de672e: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2de6733: mov    rdi,r14
    0x2de6736: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2de673b: mov    r12,rax
    0x2de673e: add    r12,0x8
    0x2de6742: mov    rdi,r12
    0x2de6745: call   1f427f0 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::begin() const@plt>
    0x2de674a: mov    rbx,rax
    0x2de674d: mov    rdi,r12
    0x2de6750: call   1f42b30 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::end() const@plt>
    0x2de6755: mov    r12,rax
    0x2de6758: cmp    rbx,r12
    0x2de675b: je     2de6774
    0x2de675d: nop    DWORD PTR [rax]
    0x2de6760: mov    rsi,QWORD PTR [rbx]
    0x2de6763: mov    rdi,r15
    0x2de6766: call   1eb35e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Map::River::Instance const&)@plt>
    0x2de676b: add    rbx,0x8
    0x2de676f: cmp    r12,rbx
    0x2de6772: jne    2de6760
    0x2de6774: mov    rdi,r14
    0x2de6777: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2de677c: lea    rsi,[rax+0x40]
    0x2de6780: mov    rdi,r15
    0x2de6783: call   1eab430 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> const&)@plt>
    0x2de6788: mov    rdi,r14
    0x2de678b: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2de6790: lea    rsi,[rax+0xa0]
    0x2de6797: mov    rdi,r15
    0x2de679a: call   1eab430 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> const&)@plt>
    0x2de679f: mov    al,0x1
    0x2de67a1: add    rsp,0x8
    0x2de67a5: pop    rbx
    0x2de67a6: pop    r12
    0x2de67a8: pop    r14
    0x2de67aa: pop    r15
    0x2de67ac: ret
    */
    ::xp2::unimplemented(0x2de66e0);
}

// XP2 pending 0x2de8600
void Manager::SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    /* XP2 assembly
    0x2de8600: push   rbp
    0x2de8601: push   r15
    0x2de8603: push   r14
    0x2de8605: push   r13
    0x2de8607: push   r12
    0x2de8609: push   rbx
    0x2de860a: sub    rsp,0x458
    0x2de8611: mov    ebp,r9d
    0x2de8614: mov    r14d,r8d
    0x2de8617: mov    DWORD PTR [rsp+0x1c],ecx
    0x2de861b: mov    ebx,edx
    0x2de861d: mov    r12d,esi
    0x2de8620: mov    r13,rdi
    0x2de8623: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2de8628: mov    rdi,rax
    0x2de862b: mov    esi,ebx
    0x2de862d: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x2de8632: mov    r15,rax
    0x2de8635: mov    rdi,r13
    0x2de8638: mov    esi,r12d
    0x2de863b: call   1ea19a0 <GameCore::Map::River::Manager::GetRiver(GameCore::NamedRiverTypes) const@plt>
    0x2de8640: mov    rbx,rax
    0x2de8643: lea    rdi,[rsp+0x10]
    0x2de8648: mov    rsi,r13
    0x2de864b: mov    edx,r12d
    0x2de864e: call   1e684f0 <GameCore::Map::River::Manager::GetFloodplainLocation(GameCore::NamedRiverTypes) const@plt>
    0x2de8653: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2de8658: mov    rdi,rax
    0x2de865b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2de8660: test   r15,r15
    0x2de8663: je     2de9032
    0x2de8669: test   rbx,rbx
    0x2de866c: je     2de9032
    0x2de8672: mov    DWORD PTR [rsp+0x18],eax
    0x2de8676: lea    rdi,[rsp+0x158]
    0x2de867e: call   1eeb740 <Localization::String::String()@plt>
    0x2de8683: lea    rdi,[rsp+0xb0]
    0x2de868b: call   1eeb740 <Localization::String::String()@plt>
    0x2de8690: cmp    BYTE PTR [rsp+0x1c],0x0
    0x2de8695: mov    QWORD PTR [rsp+0xa0],rbp
    0x2de869d: mov    QWORD PTR [rsp+0xa8],r14
    0x2de86a5: je     2de8860
    0x2de86ab: call   1e19c00 <GameCore::Map::River::Manager::GetFloodPreventionDistrict() const@plt>
    0x2de86b0: mov    ebp,eax
    0x2de86b2: call   1ea2c30 <GameCore::Map::River::Manager::GetFloodPreventionBuilding() const@plt>
    0x2de86b7: mov    ebx,eax
    0x2de86b9: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2de86c1: cmp    ebp,0xffffffff
    0x2de86c4: je     2de8a00
    0x2de86ca: lea    r9,[rsp+0x8]
    0x2de86cf: mov    ecx,0x1
    0x2de86d4: mov    r8d,0xffffffff
    0x2de86da: mov    rdi,r13
    0x2de86dd: mov    esi,ebp
    0x2de86df: mov    edx,r12d
    0x2de86e2: call   1e390e0 <GameCore::Map::River::Manager::HasDistrictOnFloodplain(GameCore::DistrictTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    0x2de86e7: test   al,al
    0x2de86e9: je     2de8a00
    0x2de86ef: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2de86f4: mov    rdi,rax
    0x2de86f7: mov    esi,ebp
    0x2de86f9: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2de86fe: mov    r14,rax
    0x2de8701: lea    rsi,[rip+0x1b4635]        # 2f9cd3d <typeinfo name for GameCore::Map::River::Manager+0xcd>
    0x2de8708: lea    rdi,[rsp+0x20]
    0x2de870d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8712: lea    rdi,[rsp+0x158]
    0x2de871a: lea    rsi,[rsp+0x20]
    0x2de871f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8724: lea    rdi,[rsp+0x20]
    0x2de8729: call   1e2f960 <Localization::String::~String()@plt>
    0x2de872e: lea    rsi,[rip+0x1b4637]        # 2f9cd6c <typeinfo name for GameCore::Map::River::Manager+0xfc>
    0x2de8735: lea    rdi,[rsp+0x20]
    0x2de873a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de873f: lea    rdi,[rsp+0xb0]
    0x2de8747: lea    rsi,[rsp+0x20]
    0x2de874c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8751: lea    rdi,[rsp+0x20]
    0x2de8756: call   1e2f960 <Localization::String::~String()@plt>
    0x2de875b: lea    rdi,[rsp+0x3d8]
    0x2de8763: mov    rsi,r13
    0x2de8766: mov    edx,r12d
    0x2de8769: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de876e: lea    rdi,[rsp+0xb0]
    0x2de8776: lea    rsi,[rsp+0x3d8]
    0x2de877e: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2de8783: lea    rdi,[rsp+0x3d8]
    0x2de878b: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8790: mov    rdi,r14
    0x2de8793: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2de8798: lea    rdi,[rsp+0xb0]
    0x2de87a0: mov    rsi,rax
    0x2de87a3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2de87a8: lea    rdi,[rsp+0xb0]
    0x2de87b0: mov    esi,DWORD PTR [rsp+0x498]
    0x2de87b7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de87bc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2de87c1: mov    rdi,rax
    0x2de87c4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2de87c9: mov    rbx,rax
    0x2de87cc: mov    rdi,rbx
    0x2de87cf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2de87d4: mov    rbp,rax
    0x2de87d7: mov    rdi,rbx
    0x2de87da: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2de87df: mov    rbx,rax
    0x2de87e2: cmp    rbp,rbx
    0x2de87e5: je     2de8eb9
    0x2de87eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2de87f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de87f4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de87f9: mov    rdi,r13
    0x2de87fc: mov    esi,r12d
    0x2de87ff: mov    edx,eax
    0x2de8801: call   1fa85e0 <GameCore::Map::River::Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes, GameCore::PlayerTypes) const@plt>
    0x2de8806: test   al,al
    0x2de8808: je     2de8852
    0x2de880a: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de880e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8813: mov    r14d,eax
    0x2de8816: mov    esi,0x2dbbe750
    0x2de881b: lea    rdi,[rsp+0x150]
    0x2de8823: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2de8828: mov    rdx,QWORD PTR [rsp+0x150]
    0x2de8830: lea    rdi,[rsp+0x20]
    0x2de8835: mov    esi,r14d
    0x2de8838: lea    rcx,[rsp+0x10]
    0x2de883d: lea    r8,[rsp+0x158]
    0x2de8845: lea    r9,[rsp+0xb0]
    0x2de884d: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2de8852: add    rbp,0x8
    0x2de8856: cmp    rbx,rbp
    0x2de8859: jne    2de87f0
    0x2de885b: jmp    2de8eb9
    0x2de8860: mov    rdi,r15
    0x2de8863: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2de8868: test   eax,eax
    0x2de886a: je     2de8ba0
    0x2de8870: mov    rdi,r15
    0x2de8873: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2de8878: cmp    eax,0x1
    0x2de887b: jne    2de8d20
    0x2de8881: lea    rsi,[rip+0x1b4569]        # 2f9cdf1 <typeinfo name for GameCore::Map::River::Manager+0x181>
    0x2de8888: lea    rdi,[rsp+0x20]
    0x2de888d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8892: lea    rdi,[rsp+0x158]
    0x2de889a: lea    rsi,[rsp+0x20]
    0x2de889f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de88a4: lea    rdi,[rsp+0x20]
    0x2de88a9: call   1e2f960 <Localization::String::~String()@plt>
    0x2de88ae: lea    rsi,[rip+0x1b4567]        # 2f9ce1c <typeinfo name for GameCore::Map::River::Manager+0x1ac>
    0x2de88b5: lea    rdi,[rsp+0x20]
    0x2de88ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de88bf: lea    rdi,[rsp+0xb0]
    0x2de88c7: lea    rsi,[rsp+0x20]
    0x2de88cc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de88d1: lea    rdi,[rsp+0x20]
    0x2de88d6: call   1e2f960 <Localization::String::~String()@plt>
    0x2de88db: lea    rdi,[rsp+0x258]
    0x2de88e3: mov    rsi,r13
    0x2de88e6: mov    edx,r12d
    0x2de88e9: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de88ee: lea    rdi,[rsp+0xb0]
    0x2de88f6: lea    rsi,[rsp+0x258]
    0x2de88fe: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2de8903: lea    rdi,[rsp+0x258]
    0x2de890b: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8910: lea    rdi,[rsp+0xb0]
    0x2de8918: mov    esi,r14d
    0x2de891b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8920: lea    rdi,[rsp+0xb0]
    0x2de8928: mov    esi,ebp
    0x2de892a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de892f: lea    rdi,[rsp+0xb0]
    0x2de8937: mov    esi,DWORD PTR [rsp+0x490]
    0x2de893e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8943: lea    rdi,[rsp+0xb0]
    0x2de894b: mov    esi,DWORD PTR [rsp+0x498]
    0x2de8952: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8957: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2de895c: mov    rdi,rax
    0x2de895f: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2de8964: mov    rbx,rax
    0x2de8967: mov    rdi,rbx
    0x2de896a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2de896f: mov    rbp,rax
    0x2de8972: mov    rdi,rbx
    0x2de8975: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2de897a: mov    rbx,rax
    0x2de897d: cmp    rbp,rbx
    0x2de8980: je     2de8eb9
    0x2de8986: cs nop WORD PTR [rax+rax*1+0x0]
    0x2de8990: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8994: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8999: mov    rdi,r13
    0x2de899c: mov    esi,r12d
    0x2de899f: mov    edx,eax
    0x2de89a1: call   1fa85e0 <GameCore::Map::River::Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes, GameCore::PlayerTypes) const@plt>
    0x2de89a6: test   al,al
    0x2de89a8: je     2de89f2
    0x2de89aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de89ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de89b3: mov    r14d,eax
    0x2de89b6: mov    esi,0x5257bcaf
    0x2de89bb: lea    rdi,[rsp+0x138]
    0x2de89c3: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2de89c8: mov    rdx,QWORD PTR [rsp+0x138]
    0x2de89d0: lea    rdi,[rsp+0x20]
    0x2de89d5: mov    esi,r14d
    0x2de89d8: lea    rcx,[rsp+0x10]
    0x2de89dd: lea    r8,[rsp+0x158]
    0x2de89e5: lea    r9,[rsp+0xb0]
    0x2de89ed: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2de89f2: add    rbp,0x8
    0x2de89f6: cmp    rbx,rbp
    0x2de89f9: jne    2de8990
    0x2de89fb: jmp    2de8eb9
    0x2de8a00: cmp    ebx,0xffffffff
    0x2de8a03: je     2de8eb9
    0x2de8a09: lea    r9,[rsp+0x8]
    0x2de8a0e: mov    ecx,0x1
    0x2de8a13: mov    r8d,0xffffffff
    0x2de8a19: mov    rdi,r13
    0x2de8a1c: mov    esi,ebx
    0x2de8a1e: mov    edx,r12d
    0x2de8a21: call   1f19820 <GameCore::Map::River::Manager::HasWonderOnFloodplain(GameCore::BuildingTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes&) const@plt>
    0x2de8a26: test   al,al
    0x2de8a28: je     2de8eb9
    0x2de8a2e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2de8a33: mov    rdi,rax
    0x2de8a36: mov    esi,ebx
    0x2de8a38: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2de8a3d: mov    r14,rax
    0x2de8a40: lea    rsi,[rip+0x1b42f6]        # 2f9cd3d <typeinfo name for GameCore::Map::River::Manager+0xcd>
    0x2de8a47: lea    rdi,[rsp+0x20]
    0x2de8a4c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8a51: lea    rdi,[rsp+0x158]
    0x2de8a59: lea    rsi,[rsp+0x20]
    0x2de8a5e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8a63: lea    rdi,[rsp+0x20]
    0x2de8a68: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8a6d: lea    rsi,[rip+0x1b42f8]        # 2f9cd6c <typeinfo name for GameCore::Map::River::Manager+0xfc>
    0x2de8a74: lea    rdi,[rsp+0x20]
    0x2de8a79: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8a7e: lea    rdi,[rsp+0xb0]
    0x2de8a86: lea    rsi,[rsp+0x20]
    0x2de8a8b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8a90: lea    rdi,[rsp+0x20]
    0x2de8a95: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8a9a: lea    rdi,[rsp+0x358]
    0x2de8aa2: mov    rsi,r13
    0x2de8aa5: mov    edx,r12d
    0x2de8aa8: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de8aad: lea    rdi,[rsp+0xb0]
    0x2de8ab5: lea    rsi,[rsp+0x358]
    0x2de8abd: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2de8ac2: lea    rdi,[rsp+0x358]
    0x2de8aca: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8acf: mov    rdi,r14
    0x2de8ad2: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2de8ad7: lea    rdi,[rsp+0xb0]
    0x2de8adf: mov    rsi,rax
    0x2de8ae2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2de8ae7: lea    rdi,[rsp+0xb0]
    0x2de8aef: mov    esi,DWORD PTR [rsp+0x498]
    0x2de8af6: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8afb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2de8b00: mov    rdi,rax
    0x2de8b03: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2de8b08: mov    rbx,rax
    0x2de8b0b: mov    rdi,rbx
    0x2de8b0e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2de8b13: mov    rbp,rax
    0x2de8b16: mov    rdi,rbx
    0x2de8b19: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2de8b1e: mov    rbx,rax
    0x2de8b21: cmp    rbp,rbx
    0x2de8b24: je     2de8eb9
    0x2de8b2a: nop    WORD PTR [rax+rax*1+0x0]
    0x2de8b30: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8b34: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8b39: mov    rdi,r13
    0x2de8b3c: mov    esi,r12d
    0x2de8b3f: mov    edx,eax
    0x2de8b41: call   1fa85e0 <GameCore::Map::River::Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes, GameCore::PlayerTypes) const@plt>
    0x2de8b46: test   al,al
    0x2de8b48: je     2de8b92
    0x2de8b4a: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8b4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8b53: mov    r14d,eax
    0x2de8b56: mov    esi,0x2dbbe750
    0x2de8b5b: lea    rdi,[rsp+0x148]
    0x2de8b63: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2de8b68: mov    rdx,QWORD PTR [rsp+0x148]
    0x2de8b70: lea    rdi,[rsp+0x20]
    0x2de8b75: mov    esi,r14d
    0x2de8b78: lea    rcx,[rsp+0x10]
    0x2de8b7d: lea    r8,[rsp+0x158]
    0x2de8b85: lea    r9,[rsp+0xb0]
    0x2de8b8d: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2de8b92: add    rbp,0x8
    0x2de8b96: cmp    rbx,rbp
    0x2de8b99: jne    2de8b30
    0x2de8b9b: jmp    2de8eb9
    0x2de8ba0: lea    rsi,[rip+0x1b41f4]        # 2f9cd9b <typeinfo name for GameCore::Map::River::Manager+0x12b>
    0x2de8ba7: lea    rdi,[rsp+0x20]
    0x2de8bac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8bb1: lea    rdi,[rsp+0x158]
    0x2de8bb9: lea    rsi,[rsp+0x20]
    0x2de8bbe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8bc3: lea    rdi,[rsp+0x20]
    0x2de8bc8: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8bcd: lea    rsi,[rip+0x1b41f2]        # 2f9cdc6 <typeinfo name for GameCore::Map::River::Manager+0x156>
    0x2de8bd4: lea    rdi,[rsp+0x20]
    0x2de8bd9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8bde: lea    rdi,[rsp+0xb0]
    0x2de8be6: lea    rsi,[rsp+0x20]
    0x2de8beb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8bf0: lea    rdi,[rsp+0x20]
    0x2de8bf5: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8bfa: lea    rdi,[rsp+0x2d8]
    0x2de8c02: mov    rsi,r13
    0x2de8c05: mov    edx,r12d
    0x2de8c08: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de8c0d: lea    rdi,[rsp+0xb0]
    0x2de8c15: lea    rsi,[rsp+0x2d8]
    0x2de8c1d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2de8c22: lea    rdi,[rsp+0x2d8]
    0x2de8c2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8c2f: lea    rdi,[rsp+0xb0]
    0x2de8c37: mov    esi,r14d
    0x2de8c3a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8c3f: lea    rdi,[rsp+0xb0]
    0x2de8c47: mov    esi,ebp
    0x2de8c49: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8c4e: lea    rdi,[rsp+0xb0]
    0x2de8c56: mov    esi,DWORD PTR [rsp+0x490]
    0x2de8c5d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8c62: lea    rdi,[rsp+0xb0]
    0x2de8c6a: mov    esi,DWORD PTR [rsp+0x498]
    0x2de8c71: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8c76: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2de8c7b: mov    rdi,rax
    0x2de8c7e: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2de8c83: mov    rbx,rax
    0x2de8c86: mov    rdi,rbx
    0x2de8c89: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2de8c8e: mov    rbp,rax
    0x2de8c91: mov    rdi,rbx
    0x2de8c94: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2de8c99: mov    rbx,rax
    0x2de8c9c: cmp    rbp,rbx
    0x2de8c9f: je     2de8eb9
    0x2de8ca5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2de8cb0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8cb4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8cb9: mov    rdi,r13
    0x2de8cbc: mov    esi,r12d
    0x2de8cbf: mov    edx,eax
    0x2de8cc1: call   1fa85e0 <GameCore::Map::River::Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes, GameCore::PlayerTypes) const@plt>
    0x2de8cc6: test   al,al
    0x2de8cc8: je     2de8d12
    0x2de8cca: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8cce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8cd3: mov    r14d,eax
    0x2de8cd6: mov    esi,0x25508c39
    0x2de8cdb: lea    rdi,[rsp+0x140]
    0x2de8ce3: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2de8ce8: mov    rdx,QWORD PTR [rsp+0x140]
    0x2de8cf0: lea    rdi,[rsp+0x20]
    0x2de8cf5: mov    esi,r14d
    0x2de8cf8: lea    rcx,[rsp+0x10]
    0x2de8cfd: lea    r8,[rsp+0x158]
    0x2de8d05: lea    r9,[rsp+0xb0]
    0x2de8d0d: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2de8d12: add    rbp,0x8
    0x2de8d16: cmp    rbx,rbp
    0x2de8d19: jne    2de8cb0
    0x2de8d1b: jmp    2de8eb9
    0x2de8d20: mov    rdi,r15
    0x2de8d23: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2de8d28: cmp    eax,0x2
    0x2de8d2b: jne    2de8eb9
    0x2de8d31: lea    rsi,[rip+0x1b410f]        # 2f9ce47 <typeinfo name for GameCore::Map::River::Manager+0x1d7>
    0x2de8d38: lea    rdi,[rsp+0x20]
    0x2de8d3d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8d42: lea    rdi,[rsp+0x158]
    0x2de8d4a: lea    rsi,[rsp+0x20]
    0x2de8d4f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8d54: mov    rbx,QWORD PTR [rsp+0xa8]
    0x2de8d5c: mov    rbp,QWORD PTR [rsp+0xa0]
    0x2de8d64: lea    rdi,[rsp+0x20]
    0x2de8d69: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8d6e: lea    rsi,[rip+0x1b40fd]        # 2f9ce72 <typeinfo name for GameCore::Map::River::Manager+0x202>
    0x2de8d75: lea    rdi,[rsp+0x20]
    0x2de8d7a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2de8d7f: lea    rdi,[rsp+0xb0]
    0x2de8d87: lea    rsi,[rsp+0x20]
    0x2de8d8c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2de8d91: lea    rdi,[rsp+0x20]
    0x2de8d96: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8d9b: lea    rdi,[rsp+0x1d8]
    0x2de8da3: mov    rsi,r13
    0x2de8da6: mov    edx,r12d
    0x2de8da9: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de8dae: lea    rdi,[rsp+0xb0]
    0x2de8db6: lea    rsi,[rsp+0x1d8]
    0x2de8dbe: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2de8dc3: lea    rdi,[rsp+0x1d8]
    0x2de8dcb: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8dd0: lea    rdi,[rsp+0xb0]
    0x2de8dd8: mov    esi,ebx
    0x2de8dda: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8ddf: lea    rdi,[rsp+0xb0]
    0x2de8de7: mov    esi,ebp
    0x2de8de9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8dee: lea    rdi,[rsp+0xb0]
    0x2de8df6: mov    esi,DWORD PTR [rsp+0x490]
    0x2de8dfd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8e02: lea    rdi,[rsp+0xb0]
    0x2de8e0a: mov    esi,DWORD PTR [rsp+0x498]
    0x2de8e11: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2de8e16: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2de8e1b: mov    rdi,rax
    0x2de8e1e: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2de8e23: mov    rbx,rax
    0x2de8e26: mov    rdi,rbx
    0x2de8e29: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2de8e2e: mov    rbp,rax
    0x2de8e31: mov    rdi,rbx
    0x2de8e34: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2de8e39: mov    r14,rax
    0x2de8e3c: cmp    rbp,r14
    0x2de8e3f: je     2de8eb9
    0x2de8e41: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2de8e50: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8e54: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8e59: mov    rdi,r13
    0x2de8e5c: mov    esi,r12d
    0x2de8e5f: mov    edx,eax
    0x2de8e61: call   1fa85e0 <GameCore::Map::River::Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes, GameCore::PlayerTypes) const@plt>
    0x2de8e66: test   al,al
    0x2de8e68: je     2de8eb0
    0x2de8e6a: mov    rdi,QWORD PTR [rbp+0x0]
    0x2de8e6e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2de8e73: mov    ebx,eax
    0x2de8e75: mov    esi,0xcb5eed15
    0x2de8e7a: lea    rdi,[rsp+0x130]
    0x2de8e82: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2de8e87: mov    rdx,QWORD PTR [rsp+0x130]
    0x2de8e8f: lea    rdi,[rsp+0x20]
    0x2de8e94: mov    esi,ebx
    0x2de8e96: lea    rcx,[rsp+0x10]
    0x2de8e9b: lea    r8,[rsp+0x158]
    0x2de8ea3: lea    r9,[rsp+0xb0]
    0x2de8eab: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2de8eb0: add    rbp,0x8
    0x2de8eb4: cmp    r14,rbp
    0x2de8eb7: jne    2de8e50
    0x2de8eb9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2de8ebe: mov    rcx,QWORD PTR [rax]
    0x2de8ec1: mov    esi,0x139cb572
    0x2de8ec6: mov    rdi,rax
    0x2de8ec9: call   QWORD PTR [rcx+0x48]
    0x2de8ecc: mov    r14,rax
    0x2de8ecf: test   r14,r14
    0x2de8ed2: je     2de9018
    0x2de8ed8: lea    rdi,[rsp+0x8]
    0x2de8edd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2de8ee2: lea    rdi,[rsp+0x8]
    0x2de8ee7: mov    esi,0x80
    0x2de8eec: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2de8ef1: mov    rdi,r15
    0x2de8ef4: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2de8ef9: mov    r15d,eax
    0x2de8efc: cmp    BYTE PTR [rsp+0x1c],0x0
    0x2de8f01: je     2de8f79
    0x2de8f03: lea    rdi,[rsp+0x20]
    0x2de8f08: mov    rsi,r13
    0x2de8f0b: mov    edx,r12d
    0x2de8f0e: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de8f13: lea    rdi,[rsp+0x20]
    0x2de8f18: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2de8f1d: mov    rbx,rax
    0x2de8f20: mov    r9d,DWORD PTR [rsp+0x10]
    0x2de8f25: mov    ebp,DWORD PTR [rsp+0x14]
    0x2de8f29: sub    rsp,0x8
    0x2de8f2d: lea    rsi,[rip+0x1b3f69]        # 2f9ce9d <typeinfo name for GameCore::Map::River::Manager+0x22d>
    0x2de8f34: lea    rdi,[rsp+0x10]
    0x2de8f39: xor    eax,eax
    0x2de8f3b: mov    edx,DWORD PTR [rsp+0x20]
    0x2de8f3f: mov    ecx,r15d
    0x2de8f42: mov    r8,rbx
    0x2de8f45: push   rbp
    0x2de8f46: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2de8f4b: add    rsp,0x10
    0x2de8f4f: lea    rdi,[rsp+0x20]
    0x2de8f54: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8f59: mov    rax,QWORD PTR [r14]
    0x2de8f5c: mov    rbx,QWORD PTR [rax+0x10]
    0x2de8f60: lea    rdi,[rsp+0x8]
    0x2de8f65: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2de8f6a: mov    rcx,rax
    0x2de8f6d: xor    eax,eax
    0x2de8f6f: mov    rdi,r14
    0x2de8f72: mov    rsi,rcx
    0x2de8f75: call   rbx
    0x2de8f77: jmp    2de8ff0
    0x2de8f79: lea    rdi,[rsp+0x20]
    0x2de8f7e: mov    rsi,r13
    0x2de8f81: mov    edx,r12d
    0x2de8f84: call   1e54870 <GameCore::Map::River::Manager::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2de8f89: lea    rdi,[rsp+0x20]
    0x2de8f8e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2de8f93: mov    rbx,rax
    0x2de8f96: mov    r9d,DWORD PTR [rsp+0x10]
    0x2de8f9b: mov    ebp,DWORD PTR [rsp+0x14]
    0x2de8f9f: sub    rsp,0x8
    0x2de8fa3: lea    rsi,[rip+0x1b3f32]        # 2f9cedc <typeinfo name for GameCore::Map::River::Manager+0x26c>
    0x2de8faa: lea    rdi,[rsp+0x10]
    0x2de8faf: mov    eax,0x0
    0x2de8fb4: mov    edx,DWORD PTR [rsp+0x20]
    0x2de8fb8: mov    ecx,r15d
    0x2de8fbb: mov    r8,rbx
    0x2de8fbe: mov    ebx,DWORD PTR [rsp+0x4a0]
    0x2de8fc5: push   rbx
    0x2de8fc6: mov    ebx,DWORD PTR [rsp+0x4a0]
    0x2de8fcd: push   rbx
    0x2de8fce: push   QWORD PTR [rsp+0xb8]
    0x2de8fd5: push   QWORD PTR [rsp+0xc8]
    0x2de8fdc: push   rbp
    0x2de8fdd: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2de8fe2: add    rsp,0x30
    0x2de8fe6: lea    rdi,[rsp+0x20]
    0x2de8feb: call   1e2f960 <Localization::String::~String()@plt>
    0x2de8ff0: mov    rax,QWORD PTR [r14]
    0x2de8ff3: mov    rbx,QWORD PTR [rax+0x10]
    0x2de8ff7: lea    rdi,[rsp+0x8]
    0x2de8ffc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2de9001: mov    rcx,rax
    0x2de9004: xor    eax,eax
    0x2de9006: mov    rdi,r14
    0x2de9009: mov    rsi,rcx
    0x2de900c: call   rbx
    0x2de900e: lea    rdi,[rsp+0x8]
    0x2de9013: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2de9018: lea    rdi,[rsp+0xb0]
    0x2de9020: call   1e2f960 <Localization::String::~String()@plt>
    0x2de9025: lea    rdi,[rsp+0x158]
    0x2de902d: call   1e2f960 <Localization::String::~String()@plt>
    0x2de9032: add    rsp,0x458
    0x2de9039: pop    rbx
    0x2de903a: pop    r12
    0x2de903c: pop    r13
    0x2de903e: pop    r14
    0x2de9040: pop    r15
    0x2de9042: pop    rbp
    0x2de9043: ret
    0x2de9044: jmp    2de916c
    0x2de9049: mov    rbx,rax
    0x2de904c: lea    rdi,[rsp+0x1d8]
    0x2de9054: call   1e2f960 <Localization::String::~String()@plt>
    0x2de9059: jmp    2de916f
    0x2de905e: mov    rbx,rax
    0x2de9061: jmp    2de911a
    0x2de9066: jmp    2de916c
    0x2de906b: mov    rbx,rax
    0x2de906e: jmp    2de911a
    0x2de9073: jmp    2de916c
    0x2de9078: jmp    2de916c
    0x2de907d: mov    rbx,rax
    0x2de9080: lea    rdi,[rsp+0x358]
    0x2de9088: call   1e2f960 <Localization::String::~String()@plt>
    0x2de908d: jmp    2de916f
    0x2de9092: mov    rbx,rax
    0x2de9095: jmp    2de911a
    0x2de909a: jmp    2de916c
    0x2de909f: mov    rbx,rax
    0x2de90a2: jmp    2de911a
    0x2de90a4: jmp    2de916c
    0x2de90a9: jmp    2de916c
    0x2de90ae: jmp    2de916c
    0x2de90b3: mov    rbx,rax
    0x2de90b6: lea    rdi,[rsp+0x3d8]
    0x2de90be: call   1e2f960 <Localization::String::~String()@plt>
    0x2de90c3: jmp    2de916f
    0x2de90c8: mov    rbx,rax
    0x2de90cb: lea    rdi,[rsp+0x258]
    0x2de90d3: call   1e2f960 <Localization::String::~String()@plt>
    0x2de90d8: jmp    2de916f
    0x2de90dd: mov    rbx,rax
    0x2de90e0: jmp    2de911a
    0x2de90e2: jmp    2de916c
    0x2de90e7: mov    rbx,rax
    0x2de90ea: jmp    2de911a
    0x2de90ec: jmp    2de916c
    0x2de90ee: mov    rbx,rax
    0x2de90f1: jmp    2de911a
    0x2de90f3: jmp    2de916c
    0x2de90f5: mov    rbx,rax
    0x2de90f8: jmp    2de911a
    0x2de90fa: jmp    2de916c
    0x2de90fc: jmp    2de916c
    0x2de90fe: mov    rbx,rax
    0x2de9101: lea    rdi,[rsp+0x2d8]
    0x2de9109: call   1e2f960 <Localization::String::~String()@plt>
    0x2de910e: jmp    2de916f
    0x2de9110: mov    rbx,rax
    0x2de9113: jmp    2de911a
    0x2de9115: jmp    2de916c
    0x2de9117: mov    rbx,rax
    0x2de911a: lea    rdi,[rsp+0x20]
    0x2de911f: call   1e2f960 <Localization::String::~String()@plt>
    0x2de9124: jmp    2de916f
    0x2de9126: jmp    2de916c
    0x2de9128: jmp    2de9153
    0x2de912a: jmp    2de9153
    0x2de912c: mov    rbx,rax
    0x2de912f: jmp    2de9134
    0x2de9131: mov    rbx,rax
    0x2de9134: lea    rdi,[rsp+0x20]
    0x2de9139: call   1e2f960 <Localization::String::~String()@plt>
    0x2de913e: jmp    2de9156
    0x2de9140: jmp    2de916c
    0x2de9142: jmp    2de916c
    0x2de9144: jmp    2de916c
    0x2de9146: jmp    2de916c
    0x2de9148: jmp    2de916c
    0x2de914a: jmp    2de916c
    0x2de914c: jmp    2de916c
    0x2de914e: mov    rbx,rax
    0x2de9151: jmp    2de917c
    0x2de9153: mov    rbx,rax
    0x2de9156: lea    rdi,[rsp+0x8]
    0x2de915b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2de9160: jmp    2de916f
    0x2de9162: jmp    2de916c
    0x2de9164: jmp    2de916c
    0x2de9166: jmp    2de916c
    0x2de9168: jmp    2de916c
    0x2de916a: jmp    2de916c
    0x2de916c: mov    rbx,rax
    0x2de916f: lea    rdi,[rsp+0xb0]
    0x2de9177: call   1e2f960 <Localization::String::~String()@plt>
    0x2de917c: lea    rdi,[rsp+0x158]
    0x2de9184: call   1e2f960 <Localization::String::~String()@plt>
    0x2de9189: mov    rdi,rbx
    0x2de918c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2de8600);
}

// XP2 pending 0x2dea460
// XP2 pending 0x2dea490
void Manager::Destruct() {
    /* XP2 assembly
    0x2dea460: push   rbx
    0x2dea461: mov    rbx,rdi
    0x2dea464: mov    rax,QWORD PTR [rip+0xd2d605]        # 3b17a70 <vtable for GameCore::Map::River::Manager+0x12728>
    0x2dea46b: add    rax,0x10
    0x2dea46f: mov    QWORD PTR [rbx],rax
    0x2dea472: lea    rdi,[rbx+0xb0]
    0x2dea479: call   1f48190 <GameCore::Map::River::RiverDataModel::~RiverDataModel()@plt>
    0x2dea47e: lea    rdi,[rbx+0x18]
    0x2dea482: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2dea487: mov    rdi,rbx
    0x2dea48a: pop    rbx
    0x2dea48b: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2dea490: push   rbx
    0x2dea491: mov    rbx,rdi
    0x2dea494: call   1e28370 <GameCore::Map::River::Manager::~Manager()@plt>
    0x2dea499: mov    rdi,rbx
    0x2dea49c: pop    rbx
    0x2dea49d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dea460);
}

// XP2 pending 0x2de4d20
// XP2 pending 0x2de4dd0
void RiverDataModel::Destruct() {
    /* XP2 assembly
    0x2de4d20: push   rbx
    0x2de4d21: mov    rbx,rdi
    0x2de4d24: mov    rax,QWORD PTR [rip+0xd2878d]        # 3b0d4b8 <vtable for GameCore::Map::River::RiverDataModel+0x8248>
    0x2de4d2b: add    rax,0x10
    0x2de4d2f: mov    QWORD PTR [rbx],rax
    0x2de4d32: call   1f8f000 <GameCore::Map::River::RiverDataModel::ClearRivers()@plt>
    0x2de4d37: lea    rdi,[rbx+0xa0]
    0x2de4d3e: call   1e15ce0 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d43: lea    rdi,[rbx+0x40]
    0x2de4d47: call   1e15ce0 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d4c: lea    rdi,[rbx+0x28]
    0x2de4d50: call   1e60d30 <FAutoVariable<int, GameCore::Map::River::RiverDataModel>::~FAutoVariable()@plt>
    0x2de4d55: lea    rdi,[rbx+0x8]
    0x2de4d59: call   1f29f70 <eastl::vector<GameCore::Map::River::Instance*, eastl::allocator>::~vector()@plt>
    0x2de4d5e: mov    rdi,rbx
    0x2de4d61: pop    rbx
    0x2de4d62: jmp    1f46860 <GameCore::Map::River::IRiverDataModel::~IRiverDataModel()@plt>
    */
    /* XP2 assembly
    0x2de4dd0: push   rbx
    0x2de4dd1: mov    rbx,rdi
    0x2de4dd4: call   1f48190 <GameCore::Map::River::RiverDataModel::~RiverDataModel()@plt>
    0x2de4dd9: mov    rdi,rbx
    0x2de4ddc: pop    rbx
    0x2de4ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2de4d20);
}

// Linux XP2 RVA 0x2a13640
const Instance* Manager::GetRiverInstanceForFloodplain(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(plot);
}

} // namespace GameCore::Map::River
