#include "c6/map_turn.hpp"

#include "c6/disaster_damage.hpp"
#include "c6/plot_yield.hpp"
#include "c6/random_events.hpp"
#include "c6/terrain.hpp"
#include "c6/volcano.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6 {
namespace {

using map_turn::Id;
using map_turn::Report;

constexpr PlotCoord invalid_plot{-9999, -9999};

Id end_turn(Id start, Id duration) {
    return static_cast<Id>(static_cast<std::uint32_t>(start) + duration);
}

void report(const map_turn::Reports& reports, const plot_yield::Rules& rules,
            Report::Type type, Id plot, bool active, std::optional<bool> prevented = {}) {
    if (!reports.send) return;
    const auto location = rules.map.GetPlotXY(plot);
    const auto revealed = reports.revealed_state(rules.local_observer, plot);
    reports.send({type, location, active, revealed, prevented});
}

void report_eruption(const map_turn::FeatureManager& manager, const world::Volcano& volcano,
                     bool active) {
    report(manager.reports, manager.rules, Report::Type::eruption, volcano.plot, active);
    for (const auto plot : volcano.affected_plots) {
        report(manager.reports, manager.rules, Report::Type::eruption, plot, active);
    }
}

bool is_erupting(const std::vector<world::Eruption>& eruptions, Id turn,
                 Id* severity, Id* remaining) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    const auto end = end_turn(last.start, last.duration);
    if (end <= turn) return false;
    if (severity) *severity = last.severity;
    if (remaining) *remaining = static_cast<Id>(static_cast<std::uint32_t>(end) - turn);
    return true;
}

bool ends_now(const std::vector<world::Eruption>& eruptions, Id turn) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    return end_turn(last.start, last.duration) == turn;
}

Id count_eruptions(const std::vector<world::Eruption>& eruptions, Id severity) {
    return static_cast<Id>(std::ranges::count_if(eruptions, [severity](const world::Eruption& e) {
        return severity < 0 || severity == e.severity;
    }));
}

Id divide_q8(Id a, Id b) {
    if (!b) throw std::domain_error("zero eruption period divisor");
    return Id((std::int64_t{a} * 256) / b);
}

} // namespace

namespace map_turn {

// Linux XP2 RVA 0x2dd86a0
void StoreVolcanoPlot::operator()(const Map::Plot* plot) const {
    plots.push_back(plot->index);
}

// Linux XP2 RVA 0x2dd86d0
bool NamedVolcano::operator()(const world::Volcano& row) const {
    return row.type == type;
}

} // namespace map_turn

namespace world {

// Linux XP2 RVA 0x2dd9a40
bool Volcano::IsNaturalWonder() const { return false; }

// Linux XP2 RVA 0x2dd9a80
bool NaturalWonderVolcano::IsNaturalWonder() const { return true; }

// Linux XP2 RVA 0x2dd9610
const std::vector<Id>& Volcano::GetEruptionPeriods() const { return periods_q8; }

// Linux XP2 RVA 0x2dd1e90
void Volcano::StoreVolcanoData(const Map& map, const RandomEvents& game,
                               const random_events::Manager& events) {
    if (plot == -1) return;
    const auto* center = map.GetPlot(plot);
    if (!center) throw std::out_of_range("volcano plot");
    map.IterateNeighbors(center, 1, map_turn::StoreVolcanoPlot{affected_plots});
    const Id turns = Id(std::uint32_t(game.GetExpectedGameTurns()) << 8);
    const Id setting = game.configured_realism;
    for (const auto& row : events.definitions) {
        if (row.effect_operator != random_events::volcano) continue;
        const Id severity = row.severity;
        while (severity >= std::ssize(periods_q8)) {
            periods_q8.push_back(-256);
            chances_q8.push_back(0);
        }
        const float frequency = events.GetFrequency(setting, row.type);
        if (!(frequency > 0)) continue;
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid eruption frequency");
        const auto raw = Id((std::uint32_t(whole) << 8) | std::uint32_t((frequency - whole) * 256));
        periods_q8.at(severity) = divide_q8(turns, raw);
        chances_q8.at(severity) = divide_q8(100 * 256, periods_q8[severity]);
    }
}

// Linux XP2 RVA 0x2dd5d50
const Volcano* Volcanoes::GetVolcano(Id type) const {
    const auto it = std::ranges::find_if(normal, map_turn::NamedVolcano{type});
    return it == normal.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dd5e00
Id Volcanoes::GetVolcanoTypeAtIndex(std::uint32_t index) const {
    return index < normal.size() ? normal[index].type : -1;
}

// Linux XP2 RVA 0x2dd5f60
std::vector<Id> Volcanoes::GetVolcanosEffecting(Id plot) const {
    std::vector<Id> result;
    for (const auto& volcano : normal) {
        const auto& plots = volcano.GetAffectedPlots();
        if (std::ranges::find(plots, plot) != plots.end()) result.push_back(volcano.type);
    }
    return result;
}

// Linux XP2 RVA 0x2dd6a70
Id Volcanoes::GetVolcanicPeriod(Id plot, Id minimum_severity) const {
    if (minimum_severity < 0) throw std::out_of_range("negative eruption severity");
    Id chance = 0;
    for (Id type : GetVolcanosEffecting(plot)) {
        // Even unnamed sites repeat the first matching type's period vector.
        const auto& periods = GetVolcano(type)->GetEruptionPeriods();
        for (Id i = minimum_severity; i < std::ssize(periods); ++i)
            chance = Id(std::uint32_t(chance) + divide_q8(100 * 256, periods[i]));
    }
    return chance > 0 ? divide_q8(100 * 256, chance) : -256;
}

// Linux XP2 RVA 0x2dd9b50
std::uint32_t Volcanoes::GetNumVolcanoes() const { return normal.size(); }

// Linux XP2 RVA 0x2dd9b60
std::uint32_t Volcanoes::GetNumNaturalWonderVolcanoes() const { return wonders.size(); }

// Linux XP2 RVA 0x2dd6510
std::uint32_t Volcanoes::GetTotalVolcanoes() const {
    return std::uint32_t(GetNumNormalVolcanoes(false)) + GetNumNaturalWonderVolcanoes();
}

} // namespace world

namespace map_turn {

// Linux XP2 RVA 0x2dd2ea0
void VolcanoManager::Initialize(const Map* map) {
    parent = map;
    Reset();
}

// Linux XP2 RVA 0x2dd2eb0
void VolcanoManager::Uninitialize() {}

// Linux XP2 RVA 0x2dd2ec0
void VolcanoManager::Reset() {
    auto& rules = terrain.world.build.yields;
    rules.features.fallback.assign(rules.defs.yields.size(), 0);
    rules.features.changes.clear();
    plot_data.assign(rules.map.GetPlotCount(), {});
    world.volcanoes.normal.clear();
    world.volcanoes.wonders.clear();
    events.climate.ice.clear();
    terrain.volcano_by_plot.clear();
    terrain.volcanoes = &world.volcanoes;
    terrain.store_volcano_data = [&map = rules.map, &game = world, &manager = events](world::Volcano& site) {
        site.StoreVolcanoData(map, game, manager);
    };
}

// Linux XP2 RVA 0x2dd32b0
void VolcanoManager::RebuildVolcanoMap() {
    auto& lookup = terrain.volcano_by_plot;
    lookup.clear();
    const auto& sites = world.volcanoes;
    for (std::uint32_t i = 0; i < sites.GetNumVolcanoes(); ++i)
        lookup[sites.normal[i].plot] = {false, i};
    for (std::uint32_t i = 0; i < sites.GetNumNaturalWonderVolcanoes(); ++i)
        for (Id plot : sites.wonders[i].plots) lookup[plot] = {true, i};
}

namespace {

template<class Predicate>
bool at_volcano(const terrain::Builder::VolcanoAt& site, Predicate check) {
    if (const auto* normal = std::get_if<const world::Volcano*>(&site)) return check(**normal);
    if (const auto* wonder = std::get_if<const world::NaturalWonderVolcano*>(&site)) return check(**wonder);
    return false;
}

template<class Predicate>
bool adjacent_volcano(const terrain::Builder& terrain, Id plot, const RiverManager* rivers,
                      Predicate check) {
    const auto& rules = terrain.world.build.yields;
    const auto* p = rules.map.GetPlot(plot);
    if (!p || rules.plots.at(plot).impassable || (rivers && rivers->CanBeFlooded(plot))) return false;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* other = rules.map.GetAdjacentPlot(p->location, direction);
        if (other && terrain.IsVolcano(other->index) && check(other->index)) return true;
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x2dd5e50
Id VolcanoManager::GetVolcanoType(Id plot) const {
    const auto site = terrain.GetVolcanoAt(plot);
    if (at_volcano(site, [](const auto& v) { return v.IsNaturalWonder(); })) return -1;
    const auto* normal = std::get_if<const world::Volcano*>(&site);
    return normal ? (*normal)->type : -1;
}

// Linux XP2 RVA 0x2dd6680
bool VolcanoManager::CanSufferEruption(Id plot) const {
    return adjacent_volcano(terrain, plot, &rivers, [](Id) { return true; });
}

// Linux XP2 RVA 0x2dd6760
bool VolcanoManager::IsActive(Id plot) const {
    return at_volcano(terrain.GetVolcanoAt(plot), [](const auto& v) { return v.IsActive(); });
}

// Linux XP2 RVA 0x2dd6790
bool VolcanoManager::IsErupting(Id plot, Id turn, Id* severity, Id* remaining) const {
    return at_volcano(terrain.GetVolcanoAt(plot), [&](const auto& v) {
        return v.IsErupting(turn, severity, remaining);
    });
}

// Linux XP2 RVA 0x2dd67e0
bool VolcanoManager::IsAffectedByEruption(Id plot, Id turn, Id* severity, Id* remaining) const {
    const auto site = terrain.GetVolcanoAt(plot);
    if (!std::holds_alternative<std::monostate>(site))
        return at_volcano(site, [&](const auto& v) { return v.IsErupting(turn, severity, remaining); });
    return adjacent_volcano(terrain, plot, &rivers, [&](Id other) {
        return IsErupting(other, turn, severity, remaining);
    });
}

// Linux XP2 RVA 0x2dd69a0
bool VolcanoManager::IsTileEruptionSusceptible(Id plot) const {
    return adjacent_volcano(terrain, plot, nullptr, [&](Id other) { return IsActive(other); });
}

} // namespace map_turn

namespace world {

// Linux XP2 RVA 0x2a13670
const std::vector<Id>& Volcano::GetAffectedPlots() const {
    return affected_plots;
}

// Linux XP2 RVA 0x2dd2150
Id Volcano::GetEruptions(Id severity) const {
    return count_eruptions(eruptions, severity);
}

// Linux XP2 RVA 0x2dd21a0
void Volcano::SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager) {
    eruptions.push_back(eruption);
    if (!manager.generating) report_eruption(manager, *this, true);
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(Id turn, const map_turn::FeatureManager& manager) {
    if (ends_now(eruptions, turn)) report_eruption(manager, *this, false);
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(Id turn, Id* severity, Id* remaining) const {
    return is_erupting(eruptions, turn, severity, remaining);
}

// Linux XP2 RVA 0x2dd26e0
Id NaturalWonderVolcano::GetEruptions(Id severity) const {
    return count_eruptions(eruptions, severity);
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Eruption& eruption,
                                      const map_turn::FeatureManager& manager) {
    eruptions.push_back(eruption);
    if (!manager.generating && !plots.empty()) {
        report(manager.reports, manager.rules, Report::Type::eruption, plots.front(), true);
    }
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(Id turn, const map_turn::FeatureManager& manager) {
    if (ends_now(eruptions, turn) && !plots.empty()) {
        report(manager.reports, manager.rules, Report::Type::eruption, plots.front(), false);
    }
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(Id turn, Id* severity, Id* remaining) const {
    return is_erupting(eruptions, turn, severity, remaining);
}

// Linux XP2 RVA 0x2dd5c30
void Volcanoes::MarkErupted(Id type, Id severity, Id turn, const map_turn::FeatureManager& manager) {
    for (auto& volcano : normal) {
        if (volcano.type == type) {
            volcano.SetErupting({turn, GetDefaultEruptionDuration(severity), severity}, manager);
        }
    }
}

// Linux XP2 RVA 0x2dd6300
PlotCoord Volcanoes::GetVolcanoLocation(Id type, const Map& map) const {
    for (const auto& volcano : normal) {
        if (volcano.type == type) return map.GetPlotXY(volcano.plot);
    }
    return invalid_plot;
}

// Linux XP2 RVA 0x2dd65d0
Id Volcanoes::GetNumEruptions() const {
    std::uint32_t count = 0;
    for (const auto& volcano : normal) count += volcano.eruptions.size();
    for (const auto& volcano : wonders) count += volcano.eruptions.size();
    return static_cast<Id>(count);
}

// Linux XP2 RVA 0x2dd6c90
Id Volcanoes::GetDefaultEruptionDuration(Id severity) {
    return severity == 2 ? 3 : severity == 1 ? 2 : 1;
}

// Linux XP2 RVA 0x2dd7f90
const std::vector<Id>& Volcanoes::GetNaturalWonderVolcanoLocation(Id feature) const {
    for (const auto& volcano : wonders) {
        if (volcano.feature == feature && !volcano.plots.empty()) return volcano.plots;
    }
    static const std::vector<Id> empty;
    return empty;
}

// Linux XP2 RVA 0x2dd8060
void Volcanoes::MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
                                         const map_turn::FeatureManager& manager) {
    for (auto& volcano : wonders) {
        if (volcano.feature == feature) {
            volcano.SetErupting({turn, GetDefaultEruptionDuration(severity), severity}, manager);
        }
    }
}

// Linux XP2 RVA 0x2dd8110
Id Volcanoes::GetNumNaturalWondersEruptions() const {
    std::uint32_t count = 0;
    for (const auto& volcano : wonders) count += volcano.eruptions.size();
    return static_cast<Id>(count);
}

} // namespace world

namespace map_turn {

// Linux XP2 RVA 0x2dd33f0
void FeatureManager::CalculateSusceptibleTiles(const world::Volcanoes& volcanoes) {
    susceptible.clear();
    for (const auto& volcano : volcanoes.normal) {
        if (!volcano.IsActive()) continue;
        const auto& plots = volcano.GetAffectedPlots();
        susceptible.insert(susceptible.end(), plots.begin(), plots.end());
    }
    for (const auto& volcano : volcanoes.wonders) {
        if (!volcano.IsActive()) continue;
        const auto plots = GetAffectedNaturalWonderPlots(volcano.feature, volcanoes);
        susceptible.insert(susceptible.end(), plots.begin(), plots.end());
    }
}

// Linux XP2 RVA 0x2dd3610
void FeatureManager::DoTurn(Id turn, world::Volcanoes& volcanoes) {
    UpdateVolcanoes(turn, volcanoes);
    CalculateSusceptibleTiles(volcanoes);
}

// Linux XP2 RVA 0x2dd3630
void FeatureManager::UpdateVolcanoes(Id turn, world::Volcanoes& volcanoes) const {
    for (auto& volcano : volcanoes.normal) volcano.DoTurn(turn, *this);
    for (auto& volcano : volcanoes.wonders) volcano.DoTurn(turn, *this);
}

// Linux XP2 RVA 0x2dd68f0
void FeatureManager::GetEruptionSusceptibleTiles(Id player, std::vector<Id>& out,
        const std::function<bool(Id, Id)>& is_revealed) const {
    out.clear();
    for (const auto plot : susceptible) {
        if (is_revealed(player, plot) && !rules.plots.at(plot).impassable) out.push_back(plot);
    }
}

// Linux XP2 RVA 0x2dd6cb0
std::vector<Id> FeatureManager::GetAffectedNaturalWonderPlots(
        Id feature, const world::Volcanoes& volcanoes) const {
    std::vector<Id> affected;
    const auto& plots = volcanoes.GetNaturalWonderVolcanoLocation(feature);
    for (Id i = 0; i < static_cast<Id>(plots.size()); ++i) {
        const auto center = rules.map.GetPlotXY(plots[i]);
        // XP2 passes the outer plot ordinal as the direction on all six iterations.
        for (int repeat = 0; repeat < 6; ++repeat) {
            const auto* neighbor = rules.map.GetAdjacentPlot(center, i);
            if (!neighbor) continue;
            const auto& plot = rules.plots.at(neighbor->index);
            if (!plot.impassable && plot.feature != -1) affected.push_back(neighbor->index);
        }
    }
    return affected;
}

} // namespace map_turn

namespace plot_yield {

// Linux XP2 RVA 0x2d61470
Index River::GetID() const { return id; }

// Linux XP2 RVA 0x2d66ff0
Index River::GetType() const { return type; }

// Linux XP2 RVA 0x2de4290
void River::SetFlooded(const Flood& flood, const map_turn::RiverManager& manager) {
    const auto prevented = flood.prevented;
    floods.push_back(flood);
    if (manager.generating) return;
    for (const auto plot : floodplains) {
        report(manager.reports, manager.rules, Report::Type::flood, plot, true, prevented);
    }
}

// Linux XP2 RVA 0x2de4450
bool River::IsFlooded(Index turn, Flood* out) const {
    if (floods.empty()) return false;
    const auto& last = floods.back();
    if (end_turn(last.start, last.duration) <= turn) return false;
    if (out) *out = last;
    return true;
}

// Linux XP2 RVA 0x2de44b0
void River::DoTurn(Index turn, const map_turn::RiverManager& manager) {
    if (floods.empty()) return;
    const auto& last = floods.back();
    if (end_turn(last.start, last.duration) != turn) return;
    for (const auto plot : floodplains) {
        report(manager.reports, manager.rules, Report::Type::flood, plot, false);
    }
}

// Linux XP2 RVA 0x2de4640
bool River::IsPlotInFloodplain(Index plot) const {
    return std::ranges::find(floodplains, plot) != floodplains.end();
}

// Linux XP2 RVA 0x2de9d00
bool River::IsFloodable() const {
    return type != -1 && !floodplains.empty();
}

// Linux XP2 RVA 0x2de9d20
Index River::GetNumFloods() const {
    return static_cast<Index>(floods.size());
}

} // namespace plot_yield

namespace map_turn {

// Linux XP2 RVA 0x2de4f50
const plot_yield::River* RiverDataModel::GetRiver(Id type) const {
    for (const auto* river : rivers) {
        if (river->type == type) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5020
const plot_yield::River* RiverDataModel::GetRiverByID(Id id) const {
    for (const auto* river : rivers) {
        if (river->GetID() == id) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de50e0
std::vector<Id> RiverDataModel::GetRiverTypes(Id plot) const {
    std::vector<Id> types;
    if (plot >= 0 && plot < std::ssize(plot_river_ids)) {
        for (const Id id : plot_river_ids[plot]) {
            if (const auto* river = GetRiverByID(id)) types.push_back(river->GetType());
        }
    }
    return types;
}

// Linux XP2 RVA 0x2de5930
PlotCoord RiverDataModel::GetFloodplainLocation(Id type, const Map& map) const {
    for (const auto* river : rivers) {
        if (river->type == type && !river->floodplains.empty()) {
            return map.GetPlot(river->floodplains.front())->location;
        }
    }
    return invalid_plot;
}

// Linux XP2 RVA 0x2de5b00
Id RiverDataModel::GetNumFloods() const {
    std::uint32_t count = 0;
    for (const auto* river : rivers) count += river->GetNumFloods();
    return static_cast<Id>(count);
}

// Linux XP2 RVA 0x2de5b50
const plot_yield::River* RiverDataModel::GetRiverInstanceForFloodplain(Id plot) const {
    for (const auto* river : rivers) {
        if (river->IsPlotInFloodplain(plot)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5c50
bool RiverDataModel::IsFlooded(Id plot, Id turn, plot_yield::Flood* out) const {
    const auto* river = GetRiverInstanceForFloodplain(plot);
    return river && river->IsFlooded(turn, out);
}

// Linux XP2 RVA 0x21d5990
std::vector<Id> RiverManager::GetRiverTypes(Id plot) const {
    return GetRiverModel().GetRiverTypes(plot);
}

// Linux XP2 RVA 0x2de95e0
void RiverManager::DamageAllStructures(Id type, disaster_damage::Manager& damage) const {
    const auto* river = GetRiver(type);
    if (!river) throw std::invalid_argument("missing river for structure damage");
    for (const Id plot : river->floodplains) {
        const auto& tile = rules.plots.at(plot);
        if (tile.GetDistrictType() != -1) damage.PillageDistrict(plot);
        if (tile.GetImprovementType() != -1) damage.PillageImprovement(plot);
    }
}

// Linux XP2 RVA 0x21d59e0
const plot_yield::River* RiverManager::GetRiver(Id type) const {
    return GetRiverModel().GetRiver(type);
}

// Linux XP2 RVA 0x2a13560
Id RiverManager::GetNumFloods() const {
    return GetRiverModel().GetNumFloods();
}

// Linux XP2 RVA 0x2de67b0
void RiverManager::DoTurn(Id turn) {
    UpdateFloods(turn);
}

// Linux XP2 RVA 0x2de67c0
void RiverManager::UpdateFloods(Id turn) {
    for (auto* river : rivers) river->DoTurn(turn, *this);
}

// Linux XP2 RVA 0x2de92a0
void RiverManager::MarkFlooded(Id type, Id severity, Id turn, bool prevented) {
    for (auto* river : rivers) {
        if (river->type == type) river->SetFlooded({turn, 1, severity, prevented}, *this);
    }
}

// Linux XP2 RVA 0x2de9780
Id RiverManager::GetDefaultFloodDuration(Id) {
    return 1;
}

// Linux XP2 RVA 0x2dea170
PlotCoord RiverManager::GetFloodplainLocation(Id type) const {
    return GetRiverModel().GetFloodplainLocation(type, rules.map);
}

} // namespace map_turn
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Manager
// XP2 pending 0x2dd9aa0
GameCore::Map::Feature::Manager::~Manager() {
    throw "TODO: reconstruct 0x2dd9aa0";
}
// XP2 pending 0x2dd9b30
GameCore::Map::Feature::Manager::~Manager() {
    throw "TODO: reconstruct 0x2dd9b30";
}
// XP2 pending 0x2dd2a50
const GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Get() {
    throw "TODO: reconstruct 0x2dd2a50";
}
// XP2 pending 0x2dd2a70
const GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dd2a70";
}
// XP2 pending 0x2dd2a90
const GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Get(const GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2dd2a90";
}
// XP2 pending 0x2dd2ab0
GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Edit() {
    throw "TODO: reconstruct 0x2dd2ab0";
}
// XP2 pending 0x2dd2ad0
GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dd2ad0";
}
// XP2 pending 0x2dd2af0
GameCore::Map::Feature::Manager & GameCore::Map::Feature::Manager::Edit(GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2dd2af0";
}
// XP2 pending 0x2dd2b10
void GameCore::Map::Feature::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2dd2b10";
}
// XP2 pending 0x2dd2b80
GameCore::Map::Feature::Manager * GameCore::Map::Feature::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dd2b80";
}
// XP2 pending 0x2dd2c00
GameCore::Map::Feature::Manager::Manager(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2dd2c00";
}
// XP2 pending 0x2dd91a0
const GameCore::XP2::Map::Instance & GameCore::Map::Feature::Manager::GetParent() const {
    throw "TODO: reconstruct 0x2dd91a0";
}
// XP2 pending 0x2dd2fd0
bool GameCore::Map::Feature::Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    throw "TODO: reconstruct 0x2dd2fd0";
}
// XP2 pending 0x2dd35a0
bool GameCore::Map::Feature::Manager::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2dd35a0";
}
// XP2 pending 0x2dd54e0
void GameCore::Map::Feature::Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    throw "TODO: reconstruct 0x2dd54e0";
}
// XP2 pending 0x2dd6060
Localization::String GameCore::Map::Feature::Manager::GetVolcanoName(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2dd6060";
}
// XP2 pending 0x2dd61b0
Localization::String GameCore::Map::Feature::Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    throw "TODO: reconstruct 0x2dd61b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::NaturalWonderVolcano
// XP2 pending 0x2dd9760
c6::world::NaturalWonderVolcano::NaturalWonderVolcano() {
    throw "TODO: reconstruct 0x2dd9760";
}
// XP2 pending 0x2dd9810
c6::world::NaturalWonderVolcano::~NaturalWonderVolcano() {
    throw "TODO: reconstruct 0x2dd9810";
}
// XP2 pending 0x2dd9a60
c6::world::NaturalWonderVolcano::~NaturalWonderVolcano() {
    throw "TODO: reconstruct 0x2dd9a60";
}
// XP2 pending 0x2dde5f0
c6::world::NaturalWonderVolcano::NaturalWonderVolcano(GameCore::Map::Feature::NaturalWonderVolcano &&) {
    throw "TODO: reconstruct 0x2dde5f0";
}
// XP2 pending 0x2dde7a0
GameCore::Map::Feature::NaturalWonderVolcano & c6::world::NaturalWonderVolcano::operator=(GameCore::Map::Feature::NaturalWonderVolcano &&) {
    throw "TODO: reconstruct 0x2dde7a0";
}
// XP2 pending 0x2de22d0
GameCore::Map::Feature::NaturalWonderVolcano & c6::world::NaturalWonderVolcano::operator=(const GameCore::Map::Feature::NaturalWonderVolcano &) {
    throw "TODO: reconstruct 0x2de22d0";
}
// XP2 pending 0x2de2640
c6::world::NaturalWonderVolcano::NaturalWonderVolcano(const GameCore::Map::Feature::NaturalWonderVolcano &) {
    throw "TODO: reconstruct 0x2de2640";
}
// XP2 pending 0x2dd99d0
AutoVariableString c6::world::NaturalWonderVolcano::toString() const {
    throw "TODO: reconstruct 0x2dd99d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Volcano
// XP2 pending 0x2dd9250
c6::world::Volcano::Volcano() {
    throw "TODO: reconstruct 0x2dd9250";
}
// XP2 pending 0x2dd9430
c6::world::Volcano::~Volcano() {
    throw "TODO: reconstruct 0x2dd9430";
}
// XP2 pending 0x2dd9a20
c6::world::Volcano::~Volcano() {
    throw "TODO: reconstruct 0x2dd9a20";
}
// XP2 pending 0x2ddcd40
c6::world::Volcano::Volcano(GameCore::Map::Feature::Volcano &&) {
    throw "TODO: reconstruct 0x2ddcd40";
}
// XP2 pending 0x2ddd1c0
GameCore::Map::Feature::Volcano & c6::world::Volcano::operator=(GameCore::Map::Feature::Volcano &&) {
    throw "TODO: reconstruct 0x2ddd1c0";
}
// XP2 pending 0x2de2bf0
c6::world::Volcano::Volcano(const GameCore::Map::Feature::Volcano &) {
    throw "TODO: reconstruct 0x2de2bf0";
}
// XP2 pending 0x2de2e00
GameCore::Map::Feature::Volcano & c6::world::Volcano::operator=(const GameCore::Map::Feature::Volcano &) {
    throw "TODO: reconstruct 0x2de2e00";
}
// XP2 pending 0x2dd9940
AutoVariableString c6::world::Volcano::toString() const {
    throw "TODO: reconstruct 0x2dd9940";
}
#endif // XP2 scaffold
