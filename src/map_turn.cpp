#include "c6/map_turn.hpp"

#include "c6/disaster_damage.hpp"
#include "c6/plot_yield.hpp"

#include <algorithm>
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

} // namespace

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
    return RiverDataModel{rivers, plot_river_ids}.GetRiverTypes(plot);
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
    return RiverDataModel{rivers}.GetRiver(type);
}

// Linux XP2 RVA 0x2a13560
Id RiverManager::GetNumFloods() const {
    return RiverDataModel{rivers}.GetNumFloods();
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
    return RiverDataModel{rivers}.GetFloodplainLocation(type, rules.map);
}

} // namespace map_turn
} // namespace c6
