#include "c6/rivers.hpp"

#include "c6/random_events.hpp"
#include "c6/terrain.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace c6 {
namespace {
using map_turn::Id;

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

namespace plot_yield {

// Linux XP2 RVA 0x2a13660
const std::vector<Index>& River::GetFloodplains() const { return floodplains; }

// Linux XP2 RVA 0x2d724f0
const std::vector<Index>& River::GetPlots() const { return plots; }

// Linux XP2 RVA 0x2de9cf0
const std::vector<PlotCoord>& River::GetEdges() const { return edges; }

// Linux XP2 RVA 0x2d67000
Hash River::GetDiscoveringCiv() const { return discovering_civ; }

// Linux XP2 RVA 0x2d67010
const std::string& River::GetCustomName() const { return custom_name; }

// Linux XP2 RVA 0x2d67020
void River::SetType(Index value) { type = value; }

// Linux XP2 RVA 0x2d67030
void River::SetDiscoveringCiv(Hash value) { discovering_civ = value; }

// Linux XP2 RVA 0x2d67040
void River::SetCustomName(const std::string& value) { custom_name = value; }

// Linux XP2 RVA 0x2de9d90
const std::vector<Index>& River::GetFloodPeriods() const { return periods_q8; }

// Linux XP2 RVA 0x2de9d30
bool River::IsPlotFloodable(Index plot) const {
    return IsFloodable() && std::ranges::find(floodplains, plot) != floodplains.end();
}

// Linux XP2 RVA 0x2de40d0
void River::StoreRiverFloodingData(const map_turn::FloodSettings& settings) {
    const Index turns = Index(Hash(settings.world.GetExpectedGameTurns()) << 8);
    for (const auto& row : settings.events.definitions) {
        if (row.effect_operator != random_events::floodplain) continue;
        const Index severity = row.severity;
        while (severity >= std::ssize(periods_q8)) {
            periods_q8.push_back(-256);
            chances_q8.push_back(0);
        }
        const float frequency = settings.events.GetFrequency(settings.realism, row.type);
        if (!(frequency > 0)) continue;
        // FixedPointT<8> stores the floor and the low eight fractional bits separately.
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid flood frequency");
        const Index raw = Index((Hash(whole) << 8) | Hash((frequency - whole) * 256));
        periods_q8.at(severity) = divide_q8(turns, raw);
        chances_q8.at(severity) = divide_q8(100 * 256, periods_q8[severity]);
    }
}

// Linux XP2 RVA 0x2de4690
bool River::IsPlotInRiver(Index plot, const Manager& manager) const {
    return manager.IsPlotInRiverID(GetID(), plot);
}

// Linux XP2 RVA 0x2de48d0
bool River::ValidatePlotInRiver(Index plot) const {
    return std::ranges::find(plots, plot) != plots.end();
}

// Linux XP2 RVA 0x2de4760
bool River::IsEdgeInRiver(Index a, Index b, const Manager& manager) const {
    if (!IsPlotInRiver(a, manager) || !IsPlotInRiver(b, manager)) return false;
    for (auto edge : edges) if (matches(edge, a, b)) return true;
    return false;
}

// Linux XP2 RVA 0x2de4730
bool River::IsEdgeInRiver(Index plot, Direction direction, const Manager& manager) const {
    return IsEdgeInRiver(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Index(direction)), manager);
}

// Linux XP2 RVA 0x2de4830
Index River::GetRiverEdgeIndex(Index a, Index b, const Manager& manager) const {
    if (!IsPlotInRiver(a, manager) || !IsPlotInRiver(b, manager)) return -1;
    for (Index i = 0; i < std::ssize(edges); ++i) if (matches(edges[i], a, b)) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4800
Index River::GetRiverEdgeIndex(Index plot, Direction direction, const Manager& manager) const {
    return GetRiverEdgeIndex(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Index(direction)), manager);
}

// Linux XP2 RVA 0x2de4b40
bool River::AddPlot(Index plot) {
    if (std::ranges::find(plots, plot) != plots.end()) return false;
    plots.push_back(plot);
    return true;
}

// Linux XP2 RVA 0x2de4ba0
bool River::RemovePlot(Index plot) { return erase_first(plots, plot); }

// Linux XP2 RVA 0x2de4a10
void River::RebuildPlotList() {
    plots.clear();
    for (auto edge : edges) {
        AddPlot(edge.x);
        AddPlot(edge.y);
    }
}

// Linux XP2 RVA 0x2de4960
bool River::InsertEdge(Index a, Index b, Index position, const Manager& manager) {
    if (IsEdgeInRiver(a, b, manager)) return false;
    if (position < 0) throw std::out_of_range("negative river edge position");
    edges.insert(edges.begin() + std::min(position, Index(edges.size())), PlotCoord{a, b});
    RebuildPlotList();
    return true;
}

// Linux XP2 RVA 0x2de4920
bool River::InsertEdge(Index plot, Direction direction, Index position, const Manager& manager) {
    return InsertEdge(plot, manager.rules.map.GetAdjacentPlotIndex(plot, Index(direction)), position, manager);
}

// Linux XP2 RVA 0x2de4a90
bool River::RemoveEdge(Index a, Index b) {
    const auto it = std::ranges::find_if(edges, [&](auto edge) { return matches(edge, a, b); });
    if (it == edges.end()) return false;
    edges.erase(it);
    RebuildPlotList();
    return true;
}

// Linux XP2 RVA 0x2de4b10
bool River::RemoveEdge(Index plot, Direction direction, const Map& map) {
    return RemoveEdge(plot, map.GetAdjacentPlotIndex(plot, Index(direction)));
}

} // namespace plot_yield

namespace map_turn {
using plot_yield::River;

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
Id RiverDataModel::GetNumFloodableRivers() const {
    Id total = 0;
    for (auto* river : rivers) total += river->IsFloodable();
    return total;
}

// Linux XP2 RVA 0x2de4e60
Id RiverDataModel::GetRiverTypeAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i]->GetType() : -1;
}

// Linux XP2 RVA 0x2de4ea0
Id RiverDataModel::GetRiverIDAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i]->GetID() : -1;
}

// Linux XP2 RVA 0x2de4ee0
Id RiverDataModel::GetRiverIndexByID(Id id) const {
    for (Id i = 0; i < std::ssize(rivers); ++i) if (rivers[i]->GetID() == id) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4fc0
const River* RiverDataModel::GetRiverByIndex(std::uint32_t i) const {
    return i < rivers.size() ? rivers[i] : nullptr;
}

// Linux XP2 RVA 0x2de4ff0
River* RiverDataModel::EditRiverByIndex(std::uint32_t i) {
    return i < rivers.size() ? rivers[i] : nullptr;
}

// Linux XP2 RVA 0x2de5080
River* RiverDataModel::EditRiverByID(Id id) {
    for (auto* river : rivers) if (river->GetID() == id) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de51a0
const std::vector<Id>& RiverDataModel::GetRiverIDs(Id plot) const {
    static const std::vector<Id> empty;
    return plot >= 0 && plot < std::ssize(plot_river_ids) ? plot_river_ids[plot] : empty;
}

// Linux XP2 RVA 0x2de5240
Id RiverDataModel::GetRiverIDAtEdge(Id plot, RiverDirection direction, const RiverManager& manager) const {
    for (Id id : GetRiverIDs(plot)) {
        const auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2de52d0
const River* RiverDataModel::GetRiverAtEdge(Id plot, RiverDirection direction, const RiverManager& manager) const {
    for (Id id : GetRiverIDs(plot)) {
        const auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5360
River* RiverDataModel::EditRiverAtEdge(Id plot, RiverDirection direction, const RiverManager& manager) {
    for (Id id : GetRiverIDs(plot)) {
        auto* river = EditRiverByID(id);
        if (river && river->IsEdgeInRiver(plot, direction, manager)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5830
const std::vector<PlotCoord>* RiverDataModel::GetRiverEdges(Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetEdges().empty()) return &river->GetEdges();
    return nullptr;
}

// Linux XP2 RVA 0x2de58b0
const std::vector<PlotCoord>* RiverDataModel::GetRiverEdgesAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetEdges() : nullptr;
}

// Linux XP2 RVA 0x2de58f0
const std::vector<Id>* RiverDataModel::GetRiverPlotsAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetPlots() : nullptr;
}

// Linux XP2 RVA 0x2de59f0
const std::vector<Id>* RiverDataModel::GetFloodplainPlots(Id type) const {
    for (const auto* river : rivers)
        if (river->GetType() == type && !river->GetFloodplains().empty()) return &river->GetFloodplains();
    return nullptr;
}

// Linux XP2 RVA 0x2de5a70
const std::vector<Id>* RiverDataModel::GetFloodplainPlotsAtIndex(std::uint32_t i) const {
    return i < rivers.size() ? &rivers[i]->GetFloodplains() : nullptr;
}

// Linux XP2 RVA 0x2de5f90
bool RiverDataModel::IsPlotFloodable(Id plot) const {
    return plot >= 0 && plot < std::ssize(plot_river_ids) &&
           plot < std::ssize(floodplain_river_ids) && !floodplain_river_ids[plot].empty();
}

// Linux XP2 RVA 0x2de5fe0
Id RiverDataModel::GetFloodPeriod(Id plot, Id minimum_severity) const {
    Id chance = 0;
    if (IsPlotFloodable(plot)) {
        for (Id id : floodplain_river_ids[plot]) {
            const auto* river = GetRiverByID(id);
            if (!river || !river->IsPlotFloodable(plot)) continue;
            const auto& periods = river->GetFloodPeriods();
            for (Id i = minimum_severity; i < std::ssize(periods); ++i) {
                chance = Id(std::uint32_t(chance) + divide_q8(100 * 256, periods.at(i)));
            }
        }
    }
    return chance > 0 ? divide_q8(100 * 256, chance) : -256;
}

// Host binding for either an empty model or a borrowed roster.
RiverManager::RiverManager(const plot_yield::Rules& input, std::vector<River*> initial)
    : RiverDataModel{std::move(initial)}, rules(input), parent(&input.map) {}

// Linux XP2 RVA 0x2de6420
void RiverManager::Initialize(const Map* map) { parent = map; }

// Linux XP2 RVA 0x2de6430
void RiverManager::Uninitialize() {}

// Linux XP2 RVA 0x2de9f60
const Map* RiverManager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2de6440
void RiverManager::Reset() { RiverDataModel::Initialize(); }

// Linux XP2 RVA 0x21d6940
const RiverDataModel& RiverManager::GetRiverModel() const { return *this; }

// Linux XP2 RVA 0x2d626c0
RiverDataModel& RiverManager::EditRiverModel() { return *this; }

// Linux XP2 RVA 0x2a13550
Id RiverManager::GetNumFloodableRivers() const { return GetRiverModel().GetNumFloodableRivers(); }

// Linux XP2 RVA 0x2d66fc0
std::uint32_t RiverManager::GetNumRivers() const { return GetRiverModel().GetNumRivers(); }

// Linux XP2 RVA 0x2d66fd0
const River* RiverManager::GetRiverByIndex(std::uint32_t i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

// Linux XP2 RVA 0x2d724d0
River* RiverManager::EditRiverByID(Id id) { return EditRiverModel().EditRiverByID(id); }

// Linux XP2 RVA 0x2d72880
const std::vector<Id>& RiverManager::GetRiverIDs(Id plot) const {
    return GetRiverModel().GetRiverIDs(plot);
}

// Linux XP2 RVA 0x2de46e0
bool RiverManager::IsPlotInRiverID(Id id, Id plot) const {
    const auto& ids = GetRiverIDs(plot);
    return std::ranges::find(ids, id) != ids.end();
}

// Linux XP2 RVA 0x2cce6b0
Id RiverManager::GetRiverIDAtEdge(Id plot, RiverDirection direction) const {
    return GetRiverModel().GetRiverIDAtEdge(plot, direction, *this);
}

// Linux XP2 RVA 0x2d61500
const River* RiverManager::GetRiverAtEdge(Id plot, RiverDirection direction) const {
    return GetRiverModel().GetRiverAtEdge(plot, direction, *this);
}

// Linux XP2 RVA 0x2de6830
void RiverManager::InitializeModel() {
    auto& model = EditRiverModel();
    if (model.plot_river_ids.empty()) {
        const auto count = rules.map.GetPlotCount();
        model.plot_river_ids.assign(count, {});
        model.floodplain_river_ids.assign(count, {});
    }
}

// Linux XP2 RVA 0x2de6920
River* RiverManager::AddRiver(Id id) {
    InitializeModel();
    if (auto* existing = EditRiverByID(id)) return existing;
    if (next_id <= id) next_id = Id(std::uint32_t(id) + 1);
    auto* river = owned.emplace_back(std::make_unique<River>()).get();
    rivers.push_back(river);
    river->id = id;
    return river;
}

// Linux XP2 RVA 0x2de68c0
River* RiverManager::AppendRiver() {
    InitializeModel();
    const Id id = next_id;
    next_id = Id(std::uint32_t(id) + 1);
    return AddRiver(id);
}

// Linux XP2 RVA 0x2de6a80
bool RiverManager::RemoveRiver(Id id) {
    auto* river = EditRiverByID(id);
    if (!river) return false;
    for (Id plot : river->GetPlots()) {
        if (plot >= 0 && plot < std::ssize(plot_river_ids)) erase_first(plot_river_ids[plot], id);
    }
    // XP2 leaves the distinct floodplain index alone.
    rivers.erase(std::ranges::find(rivers, river));
    std::erase_if(owned, [river](const auto& entry) { return entry.get() == river; });
    return true;
}

// Linux XP2 RVA 0x2de6c50
void RiverManager::InsertRiverEdge(Id a, Id b, Id id, Id position) {
    auto* river = EditRiverByID(id);
    if (!river || !river->InsertEdge(a, b, position, *this)) return;
    for (Id plot : {a, b}) {
        if (plot < 0 || plot >= std::ssize(plot_river_ids)) continue;
        auto& ids = plot_river_ids[plot];
        if (std::ranges::find(ids, id) == ids.end()) ids.push_back(id);
    }
}

// Linux XP2 RVA 0x2de6e30
void RiverManager::InsertRiverEdge(Id plot, RiverDirection direction, Id id, Id position) {
    InsertRiverEdge(plot, rules.map.GetAdjacentPlotIndex(plot, Id(direction)), id, position);
}

// Linux XP2 RVA 0x2de6f40
void RiverManager::InsertRiverEdge(PlotCoord a, PlotCoord b, Id id, Id position) {
    InsertRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id, position);
}

// Linux XP2 RVA 0x2de6bf0
void RiverManager::AddRiverEdge(Id a, Id b, Id id) {
    if (auto* river = EditRiverByID(id)) InsertRiverEdge(a, b, id, Id(river->edges.size()));
}

// Linux XP2 RVA 0x2de6dd0
void RiverManager::AddRiverEdge(Id plot, RiverDirection direction, Id id) {
    if (auto* river = EditRiverByID(id)) InsertRiverEdge(plot, direction, id, Id(river->edges.size()));
}

// Linux XP2 RVA 0x2de6e70
void RiverManager::AddRiverEdge(PlotCoord a, PlotCoord b, Id id) {
    AddRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id);
}

// Linux XP2 RVA 0x2de6ed0
void RiverManager::AddRiverEdge(PlotCoord plot, RiverDirection direction, Id id) {
    AddRiverEdge(plot, GetParent()->GetAdjacentPlotLocation(plot, Id(direction)), id);
}

// Linux XP2 RVA 0x2de6fa0
void RiverManager::RemoveRiverEdge(Id a, Id b, Id id) {
    auto* river = EditRiverModel().EditRiverByID(id);
    if (!river || !river->RemoveEdge(a, b)) return;
    for (Id plot : {a, b}) {
        if (!river->ValidatePlotInRiver(plot) && plot >= 0 && plot < std::ssize(plot_river_ids))
            erase_first(plot_river_ids[plot], id);
    }
}

// Linux XP2 RVA 0x2de7190
void RiverManager::RemoveRiverEdge(Id plot, RiverDirection direction, Id id) {
    RemoveRiverEdge(plot, rules.map.GetAdjacentPlotIndex(plot, Id(direction)), id);
}

// Linux XP2 RVA 0x2de7130
void RiverManager::RemoveRiverEdge(PlotCoord a, PlotCoord b, Id id) {
    RemoveRiverEdge(GetParent()->GetPlotIndex(a), GetParent()->GetPlotIndex(b), id);
}

// Linux XP2 RVA 0x2de6190
bool RiverDataModel::IsRiverInGame(Id type) const {
    for (const auto* river : rivers) if (river->GetType() == type) return true;
    return false;
}

// Linux XP2 RVA 0x2dea260
bool RiverManager::IsRiverInGame(Id type) const { return GetRiverModel().IsRiverInGame(type); }

// Linux XP2 RVA 0x2dea300
Id choose_river_at_random(std::span<const Id> choices, Random& gameplay) {
    return choices[gameplay.Get(std::uint16_t(choices.size()))];
}

// Linux XP2 RVA 0x2de7260
Id RiverManager::ChooseRiverName(std::uint32_t civ, Random& gameplay) const {
    std::vector<Id> choices;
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
    return choices.empty() ? -1 : choose_river_at_random(choices, gameplay);
}

// Linux XP2 RVA 0x2de71d0
void RiverManager::DiscoverRiver(Id plot, std::uint32_t civ, Random& gameplay) {
    for (Id id : GetRiverModel().GetRiverIDs(plot)) {
        auto* river = EditRiverByID(id);
        if (river && (!river->GetDiscoveringCiv() || river->GetType() == -1)) {
            river->discovering_civ = civ;
            river->type = ChooseRiverName(civ, gameplay);
        }
    }
}

namespace {
const RiverNames::Definition* definition(Id type, const RiverNames& names) {
    const auto it = std::ranges::find(names.definitions, type, &RiverNames::Definition::type);
    return it == names.definitions.end() ? nullptr : &*it;
}
} // namespace

// Linux XP2 RVA 0x2de5700
std::string RiverDataModel::GetRiverName(Id type, const RiverNames& names) const {
    std::string name;
    for (const auto* river : rivers) {
        if (river->GetType() != type) continue;
        if (!river->GetCustomName().empty()) name = river->GetCustomName();
        else if (const auto* row = definition(type, names)) name = row->name;
    }
    return name;
}

// Linux XP2 RVA 0x2dea0a0
std::string RiverManager::GetRiverName(Id type) const {
    return GetRiverModel().GetRiverName(type, names);
}

// Linux XP2 RVA 0x2de53f0
std::string RiverDataModel::GetRiverNameString(Id plot, const RiverNames& names,
        const std::function<std::string(const std::string&, const std::string&)>& combine) const {
    if (plot < 0 || plot >= std::ssize(plot_river_ids)) return {};
    if (const Id type = GetRiverForFloodplain(plot); type != -1) {
        const auto* row = definition(type, names);
        if (!row) throw std::invalid_argument("missing floodplain river definition");
        return row->name;
    }
    std::string result;
    bool first = true;
    for (Id id : plot_river_ids[plot]) {
        const auto* river = GetRiverByID(id);
        if (!river || river->GetType() == -1) continue;
        auto name = river->GetCustomName();
        if (name.empty()) {
            if (const auto* row = definition(river->GetType(), names)) name = row->name;
        }
        result = first ? name : combine(result, name);
        first = false;
    }
    return result;
}

// Linux XP2 RVA 0x2de7960
Id RiverManager::GetValidFloodplain(Id plot, const terrain::Builder& builder) const {
    const auto& features = rules.defs.features;
    for (Id i = 0; i < std::ssize(features); ++i) {
        if (std::ranges::find(floodplain_features, features[i].hash) == floodplain_features.end()) continue;
        const auto* tile = rules.map.GetPlot(plot);
        if (tile && (rules.plots.at(plot).feature == i || builder.CanHaveFeature(*tile, i))) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x2de7750
std::vector<Id> RiverManager::GenerateOneFloodplain(const River& river, bool reverse,
        Id minimum, Id maximum, const terrain::Builder& builder) const {
    auto plots = river.plots;
    if (reverse) std::ranges::reverse(plots);
    std::vector<Id> result;
    for (Id plot : plots) {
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

namespace {
void index_floodplain(RiverDataModel& model, const River& river, Id plot) {
    if (plot >= 0 && plot < std::ssize(model.floodplain_river_ids))
        model.floodplain_river_ids[plot].push_back(river.GetID());
}
} // namespace

// Linux XP2 RVA 0x2de7540
void RiverManager::GenerateFloodplains(bool reverse, Id minimum, Id maximum, std::vector<Id>* output,
        terrain::Builder& builder, const FloodSettings& settings) {
    if (output) output->clear();
    for (auto* river : EditRiverModel().rivers) {
        for (Id plot : GenerateOneFloodplain(*river, reverse, minimum, maximum, builder)) {
            const auto* tile = rules.map.GetPlot(plot);
            const Id feature = GetValidFloodplain(plot, builder);
            if (tile) builder.SetFeatureType(*tile, feature, -1);
            river->floodplains.push_back(plot);
            index_floodplain(*this, *river, plot);
            if (output) output->push_back(plot);
        }
        river->StoreRiverFloodingData(settings);
    }
}

// Linux XP2 RVA 0x2de9720
Id RiverManager::HasFloodplainFeature(Id plot) const {
    if (!rules.map.GetPlot(plot)) return -1;
    const Id feature = rules.plots.at(plot).feature;
    if (feature == -1) return -1;
    const auto hash = rules.defs.features.at(feature).hash;
    return std::ranges::find(floodplain_features, hash) == floodplain_features.end() ? -1 : feature;
}

// Linux XP2 RVA 0x2de7b70
bool RiverManager::FindFloodplain(const River& river, std::vector<Id>& output) const {
    output.clear();
    Id gaps = 0;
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
void RiverManager::RestoreFloodplains(const FloodSettings& settings) {
    for (auto* river : EditRiverModel().rivers) {
        if (FindFloodplain(*river, river->floodplains)) {
            if (river->floodplains.size() > 32) river->floodplains.resize(32);
            for (Id plot : river->floodplains) index_floodplain(*this, *river, plot);
        }
        river->StoreRiverFloodingData(settings);
    }
}

// Linux XP2 RVA 0x2de9790
void RiverManager::OnPostWorldBuilderMapLoad(const FloodSettings& settings) {
    RestoreFloodplains(settings);
}

// Linux XP2 RVA 0x2de91a0
Id RiverManager::GetFloodPreventionDistrict() const {
    for (auto row : districts) if (row.prevents_floods && row.type != -1) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2de9220
Id RiverManager::GetFloodPreventionBuilding() const {
    for (auto row : buildings) if (row.prevents_floods && row.type != -1) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2de5da0
bool RiverDataModel::HasWonderOnFloodplain(const plot_yield::Rules& rules, Id building, Id type,
        bool, Id player, Id& owner) const {
    const auto* river = GetRiver(type);
    if (!river) return false;
    if (!river->IsFloodable()) return true;
    for (Id index : river->GetFloodplains()) {
        const auto& plot = rules.plots.at(index);
        if (plot.wonder != building || (player != -1 && player != plot.owner)) continue;
        if (!plot.district || plot.district->pillaged || !rules.IsWonderComplete(plot)) continue;
        owner = plot.district->owner.value_or(plot.owner);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dea1a0
bool RiverManager::HasWonderOnFloodplain(Id building, Id type, bool, Id player, Id& owner) const {
    return GetRiverModel().HasWonderOnFloodplain(rules, building, type, false, player, owner);
}

// Linux XP2 RVA 0x2de9690
bool RiverManager::IsFloodplainRevealed(Id type, Id player,
        const std::function<bool(Id, Id)>& is_revealed) const {
    const auto* river = GetRiver(type);
    if (!river) return false;
    for (Id index : river->floodplains) if (is_revealed(player, index)) return true;
    return false;
}

// Linux XP2 RVA 0x2dea1e0
bool RiverManager::AvoidsRandomEvent(Id plot, Id event,
        const std::function<bool(Id, Id)>& model_avoids) const {
    return model_avoids(plot, event);
}

} // namespace map_turn
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Map::River::Instance
// XP2 pending 0x2de9b90
c6::plot_yield::River::~River() {
    throw "TODO: reconstruct 0x2de9b90";
}
// XP2 pending 0x2de9de0
c6::plot_yield::River::River() {
    throw "TODO: reconstruct 0x2de9de0";
}
// XP2 pending 0x2d72510
GameCore::Map::River::PlotIndexVector & c6::plot_yield::River::EditPlots() {
    throw "TODO: reconstruct 0x2d72510";
}
// XP2 pending 0x21d5a00
const GameCore::Map::River::PlotIndexVector & c6::plot_yield::River::GetRiverFloodplains() const {
    throw "TODO: reconstruct 0x21d5a00";
}
// XP2 pending 0x2d61460
int c6::plot_yield::River::GetEdgeCount() const {
    throw "TODO: reconstruct 0x2d61460";
}
// XP2 pending 0x2de3fa0
void c6::plot_yield::River::Read(Serialization::IStream & kLoadFrom) {
    throw "TODO: reconstruct 0x2de3fa0";
}
// XP2 pending 0x2de3ee0
void c6::plot_yield::River::Write(Serialization::OStream & kSaveTo) const {
    throw "TODO: reconstruct 0x2de3ee0";
}
// XP2 pending 0x2dea3e0
AutoVariableString c6::plot_yield::River::toString() const {
    throw "TODO: reconstruct 0x2dea3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::River::Manager
// XP2 pending 0x2dea460
c6::map_turn::RiverManager::~RiverManager() {
    throw "TODO: reconstruct 0x2dea460";
}
// XP2 pending 0x2dea490
c6::map_turn::RiverManager::~RiverManager() {
    throw "TODO: reconstruct 0x2dea490";
}
// XP2 pending 0x2de46c0
const GameCore::Map::River::Manager & c6::map_turn::RiverManager::Get() {
    throw "TODO: reconstruct 0x2de46c0";
}
// XP2 pending 0x2de61f0
const GameCore::Map::River::Manager & c6::map_turn::RiverManager::Get(const GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2de61f0";
}
// XP2 pending 0x2de6210
const GameCore::Map::River::Manager & c6::map_turn::RiverManager::Get(const GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2de6210";
}
// XP2 pending 0x2de6230
GameCore::Map::River::Manager & c6::map_turn::RiverManager::Edit() {
    throw "TODO: reconstruct 0x2de6230";
}
// XP2 pending 0x2de6250
GameCore::Map::River::Manager & c6::map_turn::RiverManager::Edit(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2de6250";
}
// XP2 pending 0x2de6270
GameCore::Map::River::Manager & c6::map_turn::RiverManager::Edit(GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2de6270";
}
// XP2 pending 0x2de6290
void c6::map_turn::RiverManager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2de6290";
}
// XP2 pending 0x2de6300
GameCore::Map::River::Manager * c6::map_turn::RiverManager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2de6300";
}
// XP2 pending 0x2de6380
c6::map_turn::RiverManager::RiverManager(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2de6380";
}
// XP2 pending 0x2de6450
bool c6::map_turn::RiverManager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    throw "TODO: reconstruct 0x2de6450";
}
// XP2 pending 0x2de66e0
bool c6::map_turn::RiverManager::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2de66e0";
}
// XP2 pending 0x2de8600
void c6::map_turn::RiverManager::SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    throw "TODO: reconstruct 0x2de8600";
}
// XP2 pending 0x2d61440
GameCore::Map::River::Instance * c6::map_turn::RiverManager::EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) {
    throw "TODO: reconstruct 0x2d61440";
}
// XP2 pending 0x29efc10
bool c6::map_turn::RiverManager::CanBeFlooded(int iPlotIndex) const {
    throw "TODO: reconstruct 0x29efc10";
}
// XP2 pending 0x21d5730
bool c6::map_turn::RiverManager::IsPlotFloodable(int plotIndex) const {
    throw "TODO: reconstruct 0x21d5730";
}
// XP2 pending 0x21d5750
GameCore::FixedPoint c6::map_turn::RiverManager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    throw "TODO: reconstruct 0x21d5750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::River::RiverDataModel
// XP2 pending 0x2de4c00
c6::map_turn::RiverDataModel::RiverDataModel(FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2de4c00";
}
// XP2 pending 0x2de4d20
c6::map_turn::RiverDataModel::~RiverDataModel() {
    throw "TODO: reconstruct 0x2de4d20";
}
// XP2 pending 0x2de4dd0
c6::map_turn::RiverDataModel::~RiverDataModel() {
    throw "TODO: reconstruct 0x2de4dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>
// XP2 pending 0x2dea210
GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedVector() {
    throw "TODO: reconstruct 0x2dea210";
}
// XP2 pending 0x2dea350
GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::~WeightedVector() {
    throw "TODO: reconstruct 0x2dea350";
}
// XP2 pending 0x2dea280
unsigned int GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::push_back(const GameCore::NamedRiverTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x2dea280";
}
// XP2 pending 0x2dea2c0
int GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::size() const {
    throw "TODO: reconstruct 0x2dea2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement
// XP2 pending 0x2ded0a0
GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x2ded0a0";
}
// XP2 pending 0x2ded220
GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2ded220";
}
#endif // XP2 scaffold
