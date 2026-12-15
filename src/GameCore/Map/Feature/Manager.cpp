#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Game/WorldTurn.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace GameCore::Map::Feature {

Manager::Manager(const GameCore::Map::Improvement::Yields& parent) : rules(parent) {}

} // namespace GameCore::Map::Feature

namespace Simulation {

// Linux XP2 RVA 0x2dd2c00
MapTurn::VolcanoManager::VolcanoManager(GameCore::Map::Terrain::Builder& builder, World::RandomEvents& state,
                                        Simulation::RandomEvents::Manager& disasters, const GameCore::Map::River::Manager& water)
    : GameCore::Map::Feature::Manager(builder.world.build.yields), terrain(builder), world(state),
      events(disasters), rivers(water), parent(&rules.map) {}

namespace {

using MapTurn::Id;
using MapTurn::Report;

constexpr PlotCoord invalid_plot{-9999, -9999};

Id end_turn(Id start, Id duration) {
    return static_cast<Id>(static_cast<std::uint32_t>(start) + duration);
}

void report(const MapTurn::Reports& reports, const GameCore::Map::Improvement::Yields& rules,
            Report::Type type, Id plot, bool active, std::optional<bool> prevented = {}) {
    if (!reports.send) return;
    const auto location = rules.map.GetPlotXY(plot);
    const auto revealed = reports.revealed_state(rules.local_observer, plot);
    reports.send({type, location, active, revealed, prevented});
}

void report_eruption(const GameCore::Map::Feature::Manager& manager, const GameCore::Map::Feature::Volcano& volcano,
                     bool active) {
    report(manager.reports, manager.rules, Report::Type::eruption, volcano.plot, active);
    for (const auto plot : volcano.affected_plots) {
        report(manager.reports, manager.rules, Report::Type::eruption, plot, active);
    }
}

bool is_erupting(const std::vector<World::Eruption>& eruptions, Id turn,
                 Id* severity, Id* remaining) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    const auto end = end_turn(last.start, last.duration);
    if (end <= turn) return false;
    if (severity) *severity = last.severity;
    if (remaining) *remaining = static_cast<Id>(static_cast<std::uint32_t>(end) - turn);
    return true;
}

bool ends_now(const std::vector<World::Eruption>& eruptions, Id turn) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    return end_turn(last.start, last.duration) == turn;
}

Id count_eruptions(const std::vector<World::Eruption>& eruptions, Id severity) {
    return static_cast<Id>(std::ranges::count_if(eruptions, [severity](const World::Eruption& e) {
        return severity < 0 || severity == e.severity;
    }));
}

Id divide_q8(Id a, Id b) {
    if (!b) throw std::domain_error("zero eruption period divisor");
    return Id((std::int64_t{a} * 256) / b);
}

} // namespace

}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2b10
void Manager::RegisterComponent(Simulation::Components::Map& map, const char* name,
                                       Simulation::Components::MapFactory factory) {
    map.feature_index = map.RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2dd2a50
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    const auto* slot = game.map->GetComponentByIndex(game.map->feature_index);
    const auto* binding = dynamic_cast<const Simulation::Components::FeatureComponent*>(slot);
    return binding ? &binding->manager : nullptr;
}

// Linux XP2 RVA 0x2dd2ab0
Manager* Manager::Edit(Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    auto* slot = game.map->EditComponentByIndex(game.map->feature_index);
    auto* binding = dynamic_cast<Simulation::Components::FeatureComponent*>(slot);
    return binding ? &binding->manager : nullptr;
}

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace MapTurn {

// Linux XP2 RVA 0x2dd86a0
void StoreVolcanoPlot::operator()(const GameCore::Map::IInstance::Plot* plot) const {
    plots.push_back(plot->index);
}

// Linux XP2 RVA 0x2dd86d0
bool NamedVolcano::operator()(const GameCore::Map::Feature::Volcano& row) const {
    return row.type == type;
}

} // namespace MapTurn

}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9a40
bool Volcano::IsNaturalWonder() const { return false; }

// Linux XP2 RVA 0x2dd9a80
bool NaturalWonderVolcano::IsNaturalWonder() const { return true; }

// Linux XP2 RVA 0x2dd9610
const std::vector<Simulation::World::Id>& Volcano::GetEruptionPeriods() const { return periods_q8; }

// Linux XP2 RVA 0x2dd1e90
void Volcano::StoreVolcanoData(const GameCore::Map::IInstance& map, const Simulation::World::RandomEvents& game,
                               const Simulation::RandomEvents::Manager& events) {
    if (plot == -1) return;
    const auto* center = map.GetPlot(plot);
    if (!center) throw std::out_of_range("volcano plot");
    map.IterateNeighbors(center, 1, Simulation::MapTurn::StoreVolcanoPlot{affected_plots});
    const Simulation::World::Id turns = Simulation::World::Id(std::uint32_t(game.GetExpectedGameTurns()) << 8);
    const Simulation::World::Id setting = game.configured_realism;
    for (const auto& row : events.definitions) {
        if (row.effect_operator != Simulation::RandomEvents::volcano) continue;
        const Simulation::World::Id severity = row.severity;
        while (severity >= std::ssize(periods_q8)) {
            periods_q8.push_back(-256);
            chances_q8.push_back(0);
        }
        const float frequency = events.GetFrequency(setting, row.type);
        if (!(frequency > 0)) continue;
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid eruption frequency");
        const auto raw = Simulation::World::Id((std::uint32_t(whole) << 8) | std::uint32_t((frequency - whole) * 256));
        periods_q8.at(severity) = Simulation::divide_q8(turns, raw);
        chances_q8.at(severity) = Simulation::divide_q8(100 * 256, periods_q8[severity]);
    }
}

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace World {

// Linux XP2 RVA 0x2dd5d50
const GameCore::Map::Feature::Volcano* Volcanoes::GetVolcano(Id type) const {
    const auto it = std::ranges::find_if(normal, MapTurn::NamedVolcano{type});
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

} // namespace World

namespace MapTurn {

// Linux XP2 RVA 0x2dd2ea0
void VolcanoManager::Initialize(const GameCore::Map::IInstance* map) {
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
    terrain.store_volcano_data = [&map = rules.map, &game = world, &manager = events](GameCore::Map::Feature::Volcano& site) {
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
bool at_volcano(const GameCore::Map::Terrain::Builder::VolcanoAt& site, Predicate check) {
    if (const auto* normal = std::get_if<const GameCore::Map::Feature::Volcano*>(&site)) return check(**normal);
    if (const auto* wonder = std::get_if<const GameCore::Map::Feature::NaturalWonderVolcano*>(&site)) return check(**wonder);
    return false;
}

template<class Predicate>
bool adjacent_volcano(const GameCore::Map::Terrain::Builder& terrain, Id plot, const GameCore::Map::River::Manager* rivers,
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
    const auto* normal = std::get_if<const GameCore::Map::Feature::Volcano*>(&site);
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

} // namespace MapTurn

}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2a13670
const std::vector<Simulation::World::Id>& Volcano::GetAffectedPlots() const {
    return affected_plots;
}

// Linux XP2 RVA 0x2dd2150
Simulation::World::Id Volcano::GetEruptions(Simulation::World::Id severity) const {
    return Simulation::count_eruptions(eruptions, severity);
}

// Linux XP2 RVA 0x2dd21a0
void Volcano::SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager) {
    eruptions.push_back(eruption);
    if (!manager.generating) Simulation::report_eruption(manager, *this, true);
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(Simulation::World::Id turn, const Manager& manager) {
    if (Simulation::ends_now(eruptions, turn)) Simulation::report_eruption(manager, *this, false);
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity, Simulation::World::Id* remaining) const {
    return Simulation::is_erupting(eruptions, turn, severity, remaining);
}

// Linux XP2 RVA 0x2dd26e0
Simulation::World::Id NaturalWonderVolcano::GetEruptions(Simulation::World::Id severity) const {
    return Simulation::count_eruptions(eruptions, severity);
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Simulation::World::Eruption& eruption,
                                      const Manager& manager) {
    eruptions.push_back(eruption);
    if (!manager.generating && !plots.empty()) {
        Simulation::report(manager.reports, manager.rules, Simulation::MapTurn::Report::Type::eruption, plots.front(), true);
    }
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(Simulation::World::Id turn, const Manager& manager) {
    if (Simulation::ends_now(eruptions, turn) && !plots.empty()) {
        Simulation::report(manager.reports, manager.rules, Simulation::MapTurn::Report::Type::eruption, plots.front(), false);
    }
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity, Simulation::World::Id* remaining) const {
    return Simulation::is_erupting(eruptions, turn, severity, remaining);
}

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace World {

// Linux XP2 RVA 0x2dd5c30
void Volcanoes::MarkErupted(Id type, Id severity, Id turn, const GameCore::Map::Feature::Manager& manager) {
    for (auto& volcano : normal) {
        if (volcano.type == type) {
            volcano.SetErupting({turn, GetDefaultEruptionDuration(severity), severity}, manager);
        }
    }
}

// Linux XP2 RVA 0x2dd6300
PlotCoord Volcanoes::GetVolcanoLocation(Id type, const GameCore::Map::IInstance& map) const {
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
                                         const GameCore::Map::Feature::Manager& manager) {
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

} // namespace World

}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd33f0
void Manager::CalculateSusceptibleTiles(const Simulation::World::Volcanoes& volcanoes) {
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
void Manager::DoTurn(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes) {
    UpdateVolcanoes(turn, volcanoes);
    CalculateSusceptibleTiles(volcanoes);
}

// Linux XP2 RVA 0x2dd3630
void Manager::UpdateVolcanoes(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes) const {
    for (auto& volcano : volcanoes.normal) volcano.DoTurn(turn, *this);
    for (auto& volcano : volcanoes.wonders) volcano.DoTurn(turn, *this);
}

// Linux XP2 RVA 0x2dd68f0
void Manager::GetEruptionSusceptibleTiles(Simulation::MapTurn::Id player, std::vector<Simulation::MapTurn::Id>& out,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& is_revealed) const {
    out.clear();
    for (const auto plot : susceptible) {
        if (is_revealed(player, plot) && !rules.plots.at(plot).impassable) out.push_back(plot);
    }
}

// Linux XP2 RVA 0x2dd6cb0
std::vector<Simulation::MapTurn::Id> Manager::GetAffectedNaturalWonderPlots(
        Simulation::MapTurn::Id feature, const Simulation::World::Volcanoes& volcanoes) const {
    std::vector<Simulation::MapTurn::Id> affected;
    const auto& plots = volcanoes.GetNaturalWonderVolcanoLocation(feature);
    for (Simulation::MapTurn::Id i = 0; i < static_cast<Simulation::MapTurn::Id>(plots.size()); ++i) {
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

} // namespace GameCore::Map::Feature

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2d61470
Simulation::PlotYield::Index Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2d66ff0
Simulation::PlotYield::Index Instance::GetType() const { return type; }

// Linux XP2 RVA 0x2de4290
void Instance::SetFlooded(const Simulation::PlotYield::Flood& flood, const Manager& manager) {
    const auto prevented = flood.prevented;
    floods.push_back(flood);
    if (manager.generating) return;
    for (const auto plot : floodplains) {
        Simulation::report(manager.reports, manager.rules, Simulation::MapTurn::Report::Type::flood, plot, true, prevented);
    }
}

// Linux XP2 RVA 0x2de4450
bool Instance::IsFlooded(Simulation::PlotYield::Index turn, Simulation::PlotYield::Flood* out) const {
    if (floods.empty()) return false;
    const auto& last = floods.back();
    if (Simulation::end_turn(last.start, last.duration) <= turn) return false;
    if (out) *out = last;
    return true;
}

// Linux XP2 RVA 0x2de44b0
void Instance::DoTurn(Simulation::PlotYield::Index turn, const Manager& manager) {
    if (floods.empty()) return;
    const auto& last = floods.back();
    if (Simulation::end_turn(last.start, last.duration) != turn) return;
    for (const auto plot : floodplains) {
        Simulation::report(manager.reports, manager.rules, Simulation::MapTurn::Report::Type::flood, plot, false);
    }
}

// Linux XP2 RVA 0x2de4640
bool Instance::IsPlotInFloodplain(Simulation::PlotYield::Index plot) const {
    return std::ranges::find(floodplains, plot) != floodplains.end();
}

// Linux XP2 RVA 0x2de9d00
bool Instance::IsFloodable() const {
    return type != -1 && !floodplains.empty();
}

// Linux XP2 RVA 0x2de9d20
Simulation::PlotYield::Index Instance::GetNumFloods() const {
    return static_cast<Simulation::PlotYield::Index>(floods.size());
}

// Linux XP2 RVA 0x2de4f50
const Instance* RiverDataModel::GetRiver(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers) {
        if (river->type == type) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5020
const Instance* RiverDataModel::GetRiverByID(Simulation::MapTurn::Id id) const {
    for (const auto* river : rivers) {
        if (river->GetID() == id) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de50e0
std::vector<Simulation::MapTurn::Id> RiverDataModel::GetRiverTypes(Simulation::MapTurn::Id plot) const {
    std::vector<Simulation::MapTurn::Id> types;
    if (plot >= 0 && plot < std::ssize(plot_river_ids)) {
        for (const Simulation::MapTurn::Id id : plot_river_ids[plot]) {
            if (const auto* river = GetRiverByID(id)) types.push_back(river->GetType());
        }
    }
    return types;
}

// Linux XP2 RVA 0x2de5930
Simulation::PlotCoord RiverDataModel::GetFloodplainLocation(Simulation::MapTurn::Id type, const GameCore::Map::IInstance& map) const {
    for (const auto* river : rivers) {
        if (river->type == type && !river->floodplains.empty()) {
            return map.GetPlot(river->floodplains.front())->location;
        }
    }
    return Simulation::invalid_plot;
}

// Linux XP2 RVA 0x2de5b00
Simulation::MapTurn::Id RiverDataModel::GetNumFloods() const {
    std::uint32_t count = 0;
    for (const auto* river : rivers) count += river->GetNumFloods();
    return static_cast<Simulation::MapTurn::Id>(count);
}

// Linux XP2 RVA 0x2de5b50
const Instance* RiverDataModel::GetRiverInstanceForFloodplain(Simulation::MapTurn::Id plot) const {
    for (const auto* river : rivers) {
        if (river->IsPlotInFloodplain(plot)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5c50
bool RiverDataModel::IsFlooded(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id turn, Simulation::PlotYield::Flood* out) const {
    const auto* river = GetRiverInstanceForFloodplain(plot);
    return river && river->IsFlooded(turn, out);
}

// Linux XP2 RVA 0x21d5990
std::vector<Simulation::MapTurn::Id> Manager::GetRiverTypes(Simulation::MapTurn::Id plot) const {
    return GetRiverModel().GetRiverTypes(plot);
}

// Linux XP2 RVA 0x2de95e0
void Manager::DamageAllStructures(Simulation::MapTurn::Id type, GameCore::Game::RandomEvents& damage) const {
    const auto* river = GetRiver(type);
    if (!river) throw std::invalid_argument("missing river for structure damage");
    for (const Simulation::MapTurn::Id plot : river->floodplains) {
        const auto& tile = rules.plots.at(plot);
        if (tile.GetDistrictType() != -1) damage.PillageDistrict(plot);
        if (tile.GetImprovementType() != -1) damage.PillageImprovement(plot);
    }
}

// Linux XP2 RVA 0x21d59e0
const Instance* Manager::GetRiver(Simulation::MapTurn::Id type) const {
    return GetRiverModel().GetRiver(type);
}

// Linux XP2 RVA 0x2a13560
Simulation::MapTurn::Id Manager::GetNumFloods() const {
    return GetRiverModel().GetNumFloods();
}

// Linux XP2 RVA 0x2de67b0
void Manager::DoTurn(Simulation::MapTurn::Id turn) {
    UpdateFloods(turn);
}

// Linux XP2 RVA 0x2de67c0
void Manager::UpdateFloods(Simulation::MapTurn::Id turn) {
    for (auto* river : rivers) river->DoTurn(turn, *this);
}

// Linux XP2 RVA 0x2de92a0
void Manager::MarkFlooded(Simulation::MapTurn::Id type, Simulation::MapTurn::Id severity, Simulation::MapTurn::Id turn, bool prevented) {
    for (auto* river : rivers) {
        if (river->type == type) river->SetFlooded({turn, 1, severity, prevented}, *this);
    }
}

// Linux XP2 RVA 0x2de9780
Simulation::MapTurn::Id Manager::GetDefaultFloodDuration(Simulation::MapTurn::Id) {
    return 1;
}

// Linux XP2 RVA 0x2dea170
Simulation::PlotCoord Manager::GetFloodplainLocation(Simulation::MapTurn::Id type) const {
    return GetRiverModel().GetFloodplainLocation(type, rules.map);
}

} // namespace GameCore::Map::River

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2a70
const Manager& Manager::Get(const Simulation::Components::Map* parent) {
    auto* slot = parent->GetComponentByIndex(parent->feature_index);
    return static_cast<const Simulation::Components::FeatureComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2dd2a90
const Manager& Manager::Get(const Simulation::Components::Map& parent) {
    auto* slot = parent.GetComponentByIndex(parent.feature_index);
    return static_cast<const Simulation::Components::FeatureComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2dd2ad0
Manager& Manager::Edit(Simulation::Components::Map* parent) {
    auto* slot = parent->EditComponentByIndex(parent->feature_index);
    return static_cast<Simulation::Components::FeatureComponent*>(slot)->manager;
}

// Linux XP2 RVA 0x2dd2af0
Manager& Manager::Edit(Simulation::Components::Map& parent) {
    auto* slot = parent.EditComponentByIndex(parent.feature_index);
    return static_cast<Simulation::Components::FeatureComponent*>(slot)->manager;
}

// XP2 pending 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dd2b80: push   rbp
    0x2dd2b81: push   r14
    0x2dd2b83: push   rbx
    0x2dd2b84: mov    rbp,rdi
    0x2dd2b87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dd2b8c: mov    r14d,eax
    0x2dd2b8f: lea    rdx,[rip+0x1c97f3]        # 2f9c389 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x39>
    0x2dd2b96: mov    edi,0x258
    0x2dd2b9b: mov    ecx,0x1c9
    0x2dd2ba0: mov    r8d,0x33
    0x2dd2ba6: xor    r9d,r9d
    0x2dd2ba9: mov    esi,r14d
    0x2dd2bac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dd2bb1: mov    rbx,rax
    0x2dd2bb4: mov    rdi,rbx
    0x2dd2bb7: mov    rsi,rbp
    0x2dd2bba: call   1f3d150 <GameCore::Map::Feature::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2dd2bbf: mov    rax,rbx
    0x2dd2bc2: pop    rbx
    0x2dd2bc3: pop    r14
    0x2dd2bc5: pop    rbp
    0x2dd2bc6: ret
    0x2dd2bc7: mov    rbp,rax
    0x2dd2bca: lea    rdx,[rip+0x1c97b8]        # 2f9c389 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x39>
    0x2dd2bd1: mov    ecx,0x1c9
    0x2dd2bd6: mov    r8d,0x33
    0x2dd2bdc: xor    r9d,r9d
    0x2dd2bdf: mov    rdi,rbx
    0x2dd2be2: mov    esi,r14d
    0x2dd2be5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dd2bea: mov    rdi,rbp
    0x2dd2bed: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd2b80);
}

// XP2 pending 0x2dd2fd0
bool Manager::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2dd2fd0: push   rbp
    0x2dd2fd1: push   r15
    0x2dd2fd3: push   r14
    0x2dd2fd5: push   r13
    0x2dd2fd7: push   r12
    0x2dd2fd9: push   rbx
    0x2dd2fda: sub    rsp,0x88
    0x2dd2fe1: mov    r12,rsi
    0x2dd2fe4: mov    r14,rdi
    0x2dd2fe7: lea    rsi,[rsp+0xc]
    0x2dd2fec: mov    rdi,r12
    0x2dd2fef: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2dd2ff4: cmp    DWORD PTR [rsp+0xc],0x3
    0x2dd2ff9: jg     2dd313d
    0x2dd2fff: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2dd3004: mov    rdi,rax
    0x2dd3007: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2dd300c: mov    r15d,eax
    0x2dd300f: lea    rbp,[rsp+0x10]
    0x2dd3014: mov    rdi,rbp
    0x2dd3017: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x2dd301c: mov    DWORD PTR [rsp+0x48],0x0
    0x2dd3024: lea    rsi,[rsp+0x48]
    0x2dd3029: mov    rdi,rbp
    0x2dd302c: call   1e74050 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Initialize(int const&)@plt>
    0x2dd3031: lea    rbx,[r14+0xb8]
    0x2dd3038: mov    rdi,rbx
    0x2dd303b: call   1f59440 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd3040: lea    rdx,[rsp+0x10]
    0x2dd3045: mov    rdi,rax
    0x2dd3048: mov    esi,r15d
    0x2dd304b: call   1eab660 <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::Initialize(int, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2dd3050: lea    rdi,[rsp+0x48]
    0x2dd3055: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2dd305a: lea    rdi,[r14+0x178]
    0x2dd3061: call   1f5a460 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd3066: lea    rdx,[rsp+0x48]
    0x2dd306b: mov    rdi,rax
    0x2dd306e: mov    esi,r15d
    0x2dd3071: call   1ec5140 <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Initialize(int, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2dd3076: lea    rdi,[rsp+0x68]
    0x2dd307b: call   1eeb6b0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::vector()@plt>
    0x2dd3080: mov    QWORD PTR [rsp+0x30],r14
    0x2dd3085: lea    rsi,[rsp+0x68]
    0x2dd308a: mov    rdi,r12
    0x2dd308d: call   1eec500 <Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::FeatureYields>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>&)@plt>
    0x2dd3092: lea    rbp,[rsp+0x68]
    0x2dd3097: mov    rdi,rbp
    0x2dd309a: call   1effcf0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::begin()@plt>
    0x2dd309f: mov    r14,rax
    0x2dd30a2: mov    rdi,rbp
    0x2dd30a5: call   1e586d0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::end()@plt>
    0x2dd30aa: mov    QWORD PTR [rsp+0x40],rax
    0x2dd30af: cmp    r14,rax
    0x2dd30b2: je     2dd311a
    0x2dd30b4: mov    QWORD PTR [rsp+0x38],rbx
    0x2dd30b9: mov    rdi,rbx
    0x2dd30bc: call   1f59440 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd30c1: mov    esi,DWORD PTR [r14]
    0x2dd30c4: mov    rdi,rax
    0x2dd30c7: call   1f1f860 <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator[](int)@plt>
    0x2dd30cc: mov    rbp,rax
    0x2dd30cf: lea    rbx,[r14+0x8]
    0x2dd30d3: mov    rdi,rbx
    0x2dd30d6: call   1f80d30 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::begin() const@plt>
    0x2dd30db: mov    r15,rax
    0x2dd30de: mov    rdi,rbx
    0x2dd30e1: call   1f8cbf0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::end() const@plt>
    0x2dd30e6: mov    r13,rax
    0x2dd30e9: cmp    r15,r13
    0x2dd30ec: je     2dd310a
    0x2dd30ee: xchg   ax,ax
    0x2dd30f0: mov    esi,DWORD PTR [r15]
    0x2dd30f3: mov    ebx,DWORD PTR [r15+0x4]
    0x2dd30f7: mov    rdi,rbp
    0x2dd30fa: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2dd30ff: add    DWORD PTR [rax],ebx
    0x2dd3101: add    r15,0x8
    0x2dd3105: cmp    r13,r15
    0x2dd3108: jne    2dd30f0
    0x2dd310a: add    r14,0x28
    0x2dd310e: cmp    r14,QWORD PTR [rsp+0x40]
    0x2dd3113: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd3118: jne    2dd30b9
    0x2dd311a: lea    rdi,[rsp+0x68]
    0x2dd311f: call   1ee69f0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::~vector()@plt>
    0x2dd3124: lea    rdi,[rsp+0x48]
    0x2dd3129: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd312e: lea    rdi,[rsp+0x10]
    0x2dd3133: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2dd3138: mov    r14,QWORD PTR [rsp+0x30]
    0x2dd313d: lea    rsi,[r14+0xb8]
    0x2dd3144: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd3148: mov    DWORD PTR [rsp+0x10],0x4
    0x2dd3150: lea    rcx,[rsp+0x10]
    0x2dd3155: mov    rdi,r12
    0x2dd3158: mov    r8,rsi
    0x2dd315b: call   1f91020 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd3160: lea    rsi,[r14+0x118]
    0x2dd3167: mov    rdi,r12
    0x2dd316a: call   1e66290 <Serialization::IStream& operator>><eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd316f: lea    rsi,[r14+0x148]
    0x2dd3176: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd317a: mov    DWORD PTR [rsp+0x10],0x2
    0x2dd3182: lea    rcx,[rsp+0x10]
    0x2dd3187: mov    rdi,r12
    0x2dd318a: mov    r8,rsi
    0x2dd318d: call   1eac870 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd3192: lea    rsi,[r14+0x178]
    0x2dd3199: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd319d: mov    DWORD PTR [rsp+0x10],0x5
    0x2dd31a5: lea    rcx,[rsp+0x10]
    0x2dd31aa: mov    rdi,r12
    0x2dd31ad: mov    r8,rsi
    0x2dd31b0: call   1f69cd0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd31b5: lea    rsi,[r14+0x1d8]
    0x2dd31bc: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd31c0: mov    DWORD PTR [rsp+0x10],0x6
    0x2dd31c8: lea    rcx,[rsp+0x10]
    0x2dd31cd: mov    rdi,r12
    0x2dd31d0: mov    r8,rsi
    0x2dd31d3: call   1f3c7b0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd31d8: mov    rdi,r14
    0x2dd31db: call   1e6fa30 <GameCore::Map::Feature::Manager::RebuildVolcanoMap()@plt>
    0x2dd31e0: cmp    DWORD PTR [rsp+0xc],0x6
    0x2dd31e5: jg     2dd3241
    0x2dd31e7: lea    rbp,[r14+0x1e8]
    0x2dd31ee: mov    rdi,rbp
    0x2dd31f1: call   1fa9300 <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>::begin() const@plt>
    0x2dd31f6: mov    rbx,rax
    0x2dd31f9: mov    rdi,rbp
    0x2dd31fc: call   1f6b070 <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>::end() const@plt>
    0x2dd3201: mov    rbp,rax
    0x2dd3204: cmp    rbx,rbp
    0x2dd3207: je     2dd3241
    0x2dd3209: nop    DWORD PTR [rax+0x0]
    0x2dd3210: cmp    DWORD PTR [rbx+0x4],0xffffffff
    0x2dd3214: je     2dd3238
    0x2dd3216: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2dd321b: mov    rcx,QWORD PTR [rax]
    0x2dd321e: mov    esi,DWORD PTR [rbx]
    0x2dd3220: mov    rdi,rax
    0x2dd3223: call   QWORD PTR [rcx+0x40]
    0x2dd3226: test   rax,rax
    0x2dd3229: je     2dd3238
    0x2dd322b: mov    esi,0x1
    0x2dd3230: mov    rdi,rax
    0x2dd3233: call   1ec58b0 <GameCore::Map::Plot::Instance::SetFeatureAsVolatile(bool)@plt>
    0x2dd3238: add    rbx,0x8
    0x2dd323c: cmp    rbp,rbx
    0x2dd323f: jne    2dd3210
    0x2dd3241: mov    rdi,r14
    0x2dd3244: call   1f36a70 <GameCore::Map::Feature::Manager::CalculateSusceptibleTiles()@plt>
    0x2dd3249: mov    al,0x1
    0x2dd324b: add    rsp,0x88
    0x2dd3252: pop    rbx
    0x2dd3253: pop    r12
    0x2dd3255: pop    r13
    0x2dd3257: pop    r14
    0x2dd3259: pop    r15
    0x2dd325b: pop    rbp
    0x2dd325c: ret
    0x2dd325d: jmp    2dd327a
    0x2dd325f: mov    rbx,rax
    0x2dd3262: jmp    2dd3287
    0x2dd3264: mov    rbx,rax
    0x2dd3267: jmp    2dd3291
    0x2dd3269: mov    rbx,rax
    0x2dd326c: jmp    2dd3291
    0x2dd326e: mov    rbx,rax
    0x2dd3271: jmp    2dd3287
    0x2dd3273: mov    rbx,rax
    0x2dd3276: jmp    2dd3291
    0x2dd3278: jmp    2dd327a
    0x2dd327a: mov    rbx,rax
    0x2dd327d: lea    rdi,[rsp+0x68]
    0x2dd3282: call   1ee69f0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::~vector()@plt>
    0x2dd3287: lea    rdi,[rsp+0x48]
    0x2dd328c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd3291: lea    rdi,[rsp+0x10]
    0x2dd3296: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2dd329b: mov    rdi,rbx
    0x2dd329e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd2fd0);
}

// XP2 pending 0x2dd35a0
bool Manager::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2dd35a0: push   r14
    0x2dd35a2: push   rbx
    0x2dd35a3: push   rax
    0x2dd35a4: mov    rbx,rsi
    0x2dd35a7: mov    r14,rdi
    0x2dd35aa: lea    rsi,[rip+0x1c8c97]        # 2f9c248 <GameCore::Map::Feature::Manager_CurrentVersion>
    0x2dd35b1: mov    rdi,rbx
    0x2dd35b4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2dd35b9: lea    rsi,[r14+0xb8]
    0x2dd35c0: mov    rdi,rbx
    0x2dd35c3: call   1eb5740 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35c8: lea    rsi,[r14+0x118]
    0x2dd35cf: mov    rdi,rbx
    0x2dd35d2: call   1f61d20 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35d7: lea    rsi,[r14+0x148]
    0x2dd35de: mov    rdi,rbx
    0x2dd35e1: call   1f01920 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35e6: lea    rsi,[r14+0x178]
    0x2dd35ed: mov    rdi,rbx
    0x2dd35f0: call   1ed58a0 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35f5: lea    rsi,[r14+0x1d8]
    0x2dd35fc: mov    rdi,rbx
    0x2dd35ff: call   1e4d380 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd3604: mov    al,0x1
    0x2dd3606: add    rsp,0x8
    0x2dd360a: pop    rbx
    0x2dd360b: pop    r14
    0x2dd360d: ret
    */
    ::xp2::unimplemented(0x2dd35a0);
}

// XP2 pending 0x2dd54e0
void Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    /* XP2 assembly
    0x2dd54e0: push   rbp
    0x2dd54e1: push   r15
    0x2dd54e3: push   r14
    0x2dd54e5: push   r13
    0x2dd54e7: push   r12
    0x2dd54e9: push   rbx
    0x2dd54ea: sub    rsp,0x358
    0x2dd54f1: mov    r12d,r9d
    0x2dd54f4: mov    QWORD PTR [rsp+0x10],r8
    0x2dd54f9: mov    QWORD PTR [rsp+0x18],rcx
    0x2dd54fe: mov    ebx,edx
    0x2dd5500: mov    r14d,esi
    0x2dd5503: mov    rbp,rdi
    0x2dd5506: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2dd550b: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2dd5510: mov    rdi,rax
    0x2dd5513: mov    esi,ebx
    0x2dd5515: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x2dd551a: mov    r15,rax
    0x2dd551d: mov    rdi,rbp
    0x2dd5520: mov    esi,r14d
    0x2dd5523: call   1e193f0 <GameCore::Map::Feature::Manager::GetVolcano(GameCore::NamedVolcanoTypes) const@plt>
    0x2dd5528: mov    rbx,rax
    0x2dd552b: mov    rax,QWORD PTR [rbp+0x0]
    0x2dd552f: lea    rdi,[rsp+0x8]
    0x2dd5534: mov    QWORD PTR [rsp+0x20],rbp
    0x2dd5539: mov    rsi,rbp
    0x2dd553c: mov    r13d,r14d
    0x2dd553f: mov    edx,r14d
    0x2dd5542: call   QWORD PTR [rax+0x90]
    0x2dd5548: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2dd554d: mov    rdi,rax
    0x2dd5550: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2dd5555: mov    QWORD PTR [rsp+0x38],r15
    0x2dd555a: test   r15,r15
    0x2dd555d: je     2dd5b53
    0x2dd5563: test   rbx,rbx
    0x2dd5566: je     2dd5b53
    0x2dd556c: mov    DWORD PTR [rsp+0x2c],eax
    0x2dd5570: lea    rdi,[rsp+0x158]
    0x2dd5578: call   1eeb740 <Localization::String::String()@plt>
    0x2dd557d: lea    rdi,[rsp+0xd8]
    0x2dd5585: call   1eeb740 <Localization::String::String()@plt>
    0x2dd558a: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd558f: mov    rdi,rbx
    0x2dd5592: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd5597: test   eax,eax
    0x2dd5599: mov    r15d,r13d
    0x2dd559c: mov    r14,r12
    0x2dd559f: mov    QWORD PTR [rsp+0x30],r14
    0x2dd55a4: je     2dd5744
    0x2dd55aa: mov    rdi,rbx
    0x2dd55ad: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd55b2: cmp    eax,0x1
    0x2dd55b5: jne    2dd58c6
    0x2dd55bb: lea    rsi,[rip+0x1c70c5]        # 2f9c687 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x337>
    0x2dd55c2: lea    rdi,[rsp+0x58]
    0x2dd55c7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd55cc: lea    rdi,[rsp+0x158]
    0x2dd55d4: lea    rsi,[rsp+0x58]
    0x2dd55d9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd55de: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd55e3: lea    rdi,[rsp+0x58]
    0x2dd55e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd55ed: lea    rsi,[rip+0x1c70c0]        # 2f9c6b4 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x364>
    0x2dd55f4: lea    rdi,[rsp+0x58]
    0x2dd55f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd55fe: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd5603: lea    rdi,[rsp+0xd8]
    0x2dd560b: lea    rsi,[rsp+0x58]
    0x2dd5610: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd5615: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd561a: lea    rdi,[rsp+0x58]
    0x2dd561f: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5624: mov    rax,QWORD PTR [r12]
    0x2dd5628: lea    rdi,[rsp+0x258]
    0x2dd5630: mov    rsi,r12
    0x2dd5633: mov    edx,r15d
    0x2dd5636: call   QWORD PTR [rax+0x88]
    0x2dd563c: lea    rdi,[rsp+0xd8]
    0x2dd5644: lea    rsi,[rsp+0x258]
    0x2dd564c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd5651: lea    rdi,[rsp+0x258]
    0x2dd5659: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd565e: lea    rdi,[rsp+0xd8]
    0x2dd5666: mov    esi,ebx
    0x2dd5668: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd566d: lea    rdi,[rsp+0xd8]
    0x2dd5675: mov    esi,ebp
    0x2dd5677: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd567c: lea    rdi,[rsp+0xd8]
    0x2dd5684: mov    esi,r14d
    0x2dd5687: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd568c: lea    rdi,[rsp+0xd8]
    0x2dd5694: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd569b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd56a0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd56a5: mov    rdi,rax
    0x2dd56a8: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd56ad: mov    rbx,rax
    0x2dd56b0: mov    rdi,rbx
    0x2dd56b3: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd56b8: mov    rbp,rax
    0x2dd56bb: mov    rdi,rbx
    0x2dd56be: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd56c3: mov    r13,rax
    0x2dd56c6: cmp    rbp,r13
    0x2dd56c9: je     2dd5a5f
    0x2dd56cf: lea    r14,[rsp+0x8]
    0x2dd56d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd56e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd56e4: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd56e9: mov    rdi,rax
    0x2dd56ec: mov    rsi,r14
    0x2dd56ef: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd56f4: test   al,al
    0x2dd56f6: je     2dd5736
    0x2dd56f8: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd56fc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5701: mov    ebx,eax
    0x2dd5703: mov    esi,0xdc849c3b
    0x2dd5708: lea    rdi,[rsp+0x48]
    0x2dd570d: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5712: mov    rdx,QWORD PTR [rsp+0x48]
    0x2dd5717: lea    rdi,[rsp+0x58]
    0x2dd571c: mov    esi,ebx
    0x2dd571e: mov    rcx,r14
    0x2dd5721: lea    r8,[rsp+0x158]
    0x2dd5729: lea    r9,[rsp+0xd8]
    0x2dd5731: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd5736: add    rbp,0x8
    0x2dd573a: cmp    r13,rbp
    0x2dd573d: jne    2dd56e0
    0x2dd573f: jmp    2dd5a5f
    0x2dd5744: lea    rsi,[rip+0x1c6ee2]        # 2f9c62d <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x2dd>
    0x2dd574b: lea    rdi,[rsp+0x58]
    0x2dd5750: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5755: lea    rdi,[rsp+0x158]
    0x2dd575d: lea    rsi,[rsp+0x58]
    0x2dd5762: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd5767: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd576c: lea    rdi,[rsp+0x58]
    0x2dd5771: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5776: lea    rsi,[rip+0x1c6edd]        # 2f9c65a <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x30a>
    0x2dd577d: lea    rdi,[rsp+0x58]
    0x2dd5782: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5787: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd578c: lea    rdi,[rsp+0xd8]
    0x2dd5794: lea    rsi,[rsp+0x58]
    0x2dd5799: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd579e: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd57a3: lea    rdi,[rsp+0x58]
    0x2dd57a8: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd57ad: mov    rax,QWORD PTR [r12]
    0x2dd57b1: lea    rdi,[rsp+0x2d8]
    0x2dd57b9: mov    rsi,r12
    0x2dd57bc: mov    edx,r15d
    0x2dd57bf: call   QWORD PTR [rax+0x88]
    0x2dd57c5: lea    rdi,[rsp+0xd8]
    0x2dd57cd: lea    rsi,[rsp+0x2d8]
    0x2dd57d5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd57da: lea    rdi,[rsp+0x2d8]
    0x2dd57e2: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd57e7: lea    rdi,[rsp+0xd8]
    0x2dd57ef: mov    esi,ebx
    0x2dd57f1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd57f6: lea    rdi,[rsp+0xd8]
    0x2dd57fe: mov    esi,ebp
    0x2dd5800: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5805: lea    rdi,[rsp+0xd8]
    0x2dd580d: mov    esi,r14d
    0x2dd5810: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5815: lea    rdi,[rsp+0xd8]
    0x2dd581d: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd5824: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5829: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd582e: mov    rdi,rax
    0x2dd5831: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd5836: mov    rbx,rax
    0x2dd5839: mov    rdi,rbx
    0x2dd583c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd5841: mov    rbp,rax
    0x2dd5844: mov    rdi,rbx
    0x2dd5847: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd584c: mov    rbx,rax
    0x2dd584f: cmp    rbp,rbx
    0x2dd5852: je     2dd5a5f
    0x2dd5858: lea    r14,[rsp+0x8]
    0x2dd585d: nop    DWORD PTR [rax]
    0x2dd5860: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5864: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd5869: mov    rdi,rax
    0x2dd586c: mov    rsi,r14
    0x2dd586f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd5874: test   al,al
    0x2dd5876: je     2dd58b8
    0x2dd5878: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd587c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5881: mov    r13d,eax
    0x2dd5884: mov    esi,0xab83acad
    0x2dd5889: lea    rdi,[rsp+0x50]
    0x2dd588e: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5893: mov    rdx,QWORD PTR [rsp+0x50]
    0x2dd5898: lea    rdi,[rsp+0x58]
    0x2dd589d: mov    esi,r13d
    0x2dd58a0: mov    rcx,r14
    0x2dd58a3: lea    r8,[rsp+0x158]
    0x2dd58ab: lea    r9,[rsp+0xd8]
    0x2dd58b3: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd58b8: add    rbp,0x8
    0x2dd58bc: cmp    rbx,rbp
    0x2dd58bf: jne    2dd5860
    0x2dd58c1: jmp    2dd5a5f
    0x2dd58c6: mov    rdi,rbx
    0x2dd58c9: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd58ce: cmp    eax,0x2
    0x2dd58d1: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd58d6: jne    2dd5a5f
    0x2dd58dc: lea    rsi,[rip+0x1c6dfe]        # 2f9c6e1 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x391>
    0x2dd58e3: lea    rdi,[rsp+0x58]
    0x2dd58e8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd58ed: lea    rdi,[rsp+0x158]
    0x2dd58f5: lea    rsi,[rsp+0x58]
    0x2dd58fa: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd58ff: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd5904: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd5909: mov    r14,QWORD PTR [rsp+0x30]
    0x2dd590e: lea    rdi,[rsp+0x58]
    0x2dd5913: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5918: lea    rsi,[rip+0x1c6def]        # 2f9c70e <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x3be>
    0x2dd591f: lea    rdi,[rsp+0x58]
    0x2dd5924: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5929: lea    rdi,[rsp+0xd8]
    0x2dd5931: lea    rsi,[rsp+0x58]
    0x2dd5936: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd593b: lea    rdi,[rsp+0x58]
    0x2dd5940: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5945: mov    rax,QWORD PTR [r12]
    0x2dd5949: lea    rdi,[rsp+0x1d8]
    0x2dd5951: mov    rsi,r12
    0x2dd5954: mov    edx,r15d
    0x2dd5957: call   QWORD PTR [rax+0x88]
    0x2dd595d: lea    rdi,[rsp+0xd8]
    0x2dd5965: lea    rsi,[rsp+0x1d8]
    0x2dd596d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd5972: lea    rdi,[rsp+0x1d8]
    0x2dd597a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd597f: lea    rdi,[rsp+0xd8]
    0x2dd5987: mov    esi,ebx
    0x2dd5989: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd598e: lea    rdi,[rsp+0xd8]
    0x2dd5996: mov    esi,ebp
    0x2dd5998: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd599d: lea    rdi,[rsp+0xd8]
    0x2dd59a5: mov    esi,r14d
    0x2dd59a8: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd59ad: lea    rdi,[rsp+0xd8]
    0x2dd59b5: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd59bc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd59c1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd59c6: mov    rdi,rax
    0x2dd59c9: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd59ce: mov    rbx,rax
    0x2dd59d1: mov    rdi,rbx
    0x2dd59d4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd59d9: mov    rbp,rax
    0x2dd59dc: mov    rdi,rbx
    0x2dd59df: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd59e4: mov    r14,rax
    0x2dd59e7: cmp    rbp,r14
    0x2dd59ea: je     2dd5a5f
    0x2dd59ec: lea    r13,[rsp+0x8]
    0x2dd59f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd5a00: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5a04: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd5a09: mov    rdi,rax
    0x2dd5a0c: mov    rsi,r13
    0x2dd5a0f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd5a14: test   al,al
    0x2dd5a16: je     2dd5a56
    0x2dd5a18: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5a1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5a21: mov    ebx,eax
    0x2dd5a23: mov    esi,0x458dcd81
    0x2dd5a28: lea    rdi,[rsp+0x40]
    0x2dd5a2d: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5a32: mov    rdx,QWORD PTR [rsp+0x40]
    0x2dd5a37: lea    rdi,[rsp+0x58]
    0x2dd5a3c: mov    esi,ebx
    0x2dd5a3e: mov    rcx,r13
    0x2dd5a41: lea    r8,[rsp+0x158]
    0x2dd5a49: lea    r9,[rsp+0xd8]
    0x2dd5a51: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd5a56: add    rbp,0x8
    0x2dd5a5a: cmp    r14,rbp
    0x2dd5a5d: jne    2dd5a00
    0x2dd5a5f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dd5a64: mov    rcx,QWORD PTR [rax]
    0x2dd5a67: mov    esi,0x139cb572
    0x2dd5a6c: mov    rdi,rax
    0x2dd5a6f: call   QWORD PTR [rcx+0x48]
    0x2dd5a72: mov    r14,rax
    0x2dd5a75: test   r14,r14
    0x2dd5a78: je     2dd5b39
    0x2dd5a7e: mov    rdi,rsp
    0x2dd5a81: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2dd5a86: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd5a8b: mov    rdi,rsp
    0x2dd5a8e: mov    esi,0x80
    0x2dd5a93: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2dd5a98: mov    rdi,rbx
    0x2dd5a9b: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd5aa0: mov    r13d,eax
    0x2dd5aa3: mov    rax,QWORD PTR [r12]
    0x2dd5aa7: lea    rdi,[rsp+0x58]
    0x2dd5aac: mov    rsi,r12
    0x2dd5aaf: mov    edx,r15d
    0x2dd5ab2: call   QWORD PTR [rax+0x88]
    0x2dd5ab8: lea    rdi,[rsp+0x58]
    0x2dd5abd: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2dd5ac2: mov    rbp,rax
    0x2dd5ac5: mov    r9d,DWORD PTR [rsp+0x8]
    0x2dd5aca: mov    ebx,DWORD PTR [rsp+0xc]
    0x2dd5ace: sub    rsp,0x8
    0x2dd5ad2: lea    rsi,[rip+0x1c6c62]        # 2f9c73b <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x3eb>
    0x2dd5ad9: lea    rdi,[rsp+0x8]
    0x2dd5ade: mov    eax,0x0
    0x2dd5ae3: mov    edx,DWORD PTR [rsp+0x34]
    0x2dd5ae7: mov    ecx,r13d
    0x2dd5aea: mov    r8,rbp
    0x2dd5aed: mov    ebp,DWORD PTR [rsp+0x398]
    0x2dd5af4: push   rbp
    0x2dd5af5: push   QWORD PTR [rsp+0x40]
    0x2dd5af9: push   QWORD PTR [rsp+0x28]
    0x2dd5afd: push   QWORD PTR [rsp+0x38]
    0x2dd5b01: push   rbx
    0x2dd5b02: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2dd5b07: add    rsp,0x30
    0x2dd5b0b: lea    rdi,[rsp+0x58]
    0x2dd5b10: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b15: mov    rax,QWORD PTR [r14]
    0x2dd5b18: mov    rbx,QWORD PTR [rax+0x10]
    0x2dd5b1c: mov    rdi,rsp
    0x2dd5b1f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd5b24: mov    rcx,rax
    0x2dd5b27: xor    eax,eax
    0x2dd5b29: mov    rdi,r14
    0x2dd5b2c: mov    rsi,rcx
    0x2dd5b2f: call   rbx
    0x2dd5b31: mov    rdi,rsp
    0x2dd5b34: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd5b39: lea    rdi,[rsp+0xd8]
    0x2dd5b41: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b46: lea    rdi,[rsp+0x158]
    0x2dd5b4e: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b53: add    rsp,0x358
    0x2dd5b5a: pop    rbx
    0x2dd5b5b: pop    r12
    0x2dd5b5d: pop    r13
    0x2dd5b5f: pop    r14
    0x2dd5b61: pop    r15
    0x2dd5b63: pop    rbp
    0x2dd5b64: ret
    0x2dd5b65: jmp    2dd5c0b
    0x2dd5b6a: mov    rbx,rax
    0x2dd5b6d: lea    rdi,[rsp+0x1d8]
    0x2dd5b75: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b7a: jmp    2dd5c0e
    0x2dd5b7f: mov    rbx,rax
    0x2dd5b82: jmp    2dd5bd4
    0x2dd5b84: jmp    2dd5c0b
    0x2dd5b89: mov    rbx,rax
    0x2dd5b8c: jmp    2dd5bd4
    0x2dd5b8e: jmp    2dd5c0b
    0x2dd5b90: jmp    2dd5c0b
    0x2dd5b92: mov    rbx,rax
    0x2dd5b95: lea    rdi,[rsp+0x258]
    0x2dd5b9d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5ba2: jmp    2dd5c0e
    0x2dd5ba4: mov    rbx,rax
    0x2dd5ba7: jmp    2dd5bd4
    0x2dd5ba9: jmp    2dd5c0b
    0x2dd5bab: mov    rbx,rax
    0x2dd5bae: jmp    2dd5bd4
    0x2dd5bb0: jmp    2dd5c0b
    0x2dd5bb2: jmp    2dd5bf8
    0x2dd5bb4: jmp    2dd5c0b
    0x2dd5bb6: jmp    2dd5c0b
    0x2dd5bb8: mov    rbx,rax
    0x2dd5bbb: lea    rdi,[rsp+0x2d8]
    0x2dd5bc3: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bc8: jmp    2dd5c0e
    0x2dd5bca: mov    rbx,rax
    0x2dd5bcd: jmp    2dd5bd4
    0x2dd5bcf: jmp    2dd5c0b
    0x2dd5bd1: mov    rbx,rax
    0x2dd5bd4: lea    rdi,[rsp+0x58]
    0x2dd5bd9: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bde: jmp    2dd5c0e
    0x2dd5be0: jmp    2dd5c0b
    0x2dd5be2: jmp    2dd5c0b
    0x2dd5be4: mov    rbx,rax
    0x2dd5be7: lea    rdi,[rsp+0x58]
    0x2dd5bec: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bf1: jmp    2dd5bfb
    0x2dd5bf3: mov    rbx,rax
    0x2dd5bf6: jmp    2dd5c1b
    0x2dd5bf8: mov    rbx,rax
    0x2dd5bfb: mov    rdi,rsp
    0x2dd5bfe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd5c03: jmp    2dd5c0e
    0x2dd5c05: jmp    2dd5c0b
    0x2dd5c07: jmp    2dd5c0b
    0x2dd5c09: jmp    2dd5c0b
    0x2dd5c0b: mov    rbx,rax
    0x2dd5c0e: lea    rdi,[rsp+0xd8]
    0x2dd5c16: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5c1b: lea    rdi,[rsp+0x158]
    0x2dd5c23: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5c28: mov    rdi,rbx
    0x2dd5c2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd54e0);
}

// XP2 pending 0x2dd6060
Localization::String Manager::GetVolcanoName(int iPlotIndex) const {
    /* XP2 assembly
    0x2dd6060: push   rbp
    0x2dd6061: push   r15
    0x2dd6063: push   r14
    0x2dd6065: push   rbx
    0x2dd6066: sub    rsp,0x88
    0x2dd606d: mov    ebp,edx
    0x2dd606f: mov    rbx,rsi
    0x2dd6072: mov    r14,rdi
    0x2dd6075: call   1eeb740 <Localization::String::String()@plt>
    0x2dd607a: mov    rax,QWORD PTR [rbx]
    0x2dd607d: mov    rdi,rbx
    0x2dd6080: mov    esi,ebp
    0x2dd6082: call   QWORD PTR [rax+0x98]
    0x2dd6088: mov    rbx,rax
    0x2dd608b: test   rbx,rbx
    0x2dd608e: je     2dd610d
    0x2dd6090: mov    rax,QWORD PTR [rbx]
    0x2dd6093: mov    rdi,rbx
    0x2dd6096: call   QWORD PTR [rax+0x10]
    0x2dd6099: test   al,al
    0x2dd609b: je     2dd60e0
    0x2dd609d: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2dd60a2: mov    esi,DWORD PTR [rbx+0x8]
    0x2dd60a5: mov    rdi,rax
    0x2dd60a8: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2dd60ad: test   rax,rax
    0x2dd60b0: je     2dd610d
    0x2dd60b2: mov    rdi,rax
    0x2dd60b5: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2dd60ba: lea    rdi,[rsp+0x8]
    0x2dd60bf: mov    rsi,rax
    0x2dd60c2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd60c7: lea    rsi,[rsp+0x8]
    0x2dd60cc: mov    rdi,r14
    0x2dd60cf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd60d4: lea    rdi,[rsp+0x8]
    0x2dd60d9: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd60de: jmp    2dd610d
    0x2dd60e0: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2dd60e4: je     2dd610d
    0x2dd60e6: mov    r15,rbx
    0x2dd60e9: add    r15,0x18
    0x2dd60ed: mov    rdi,r15
    0x2dd60f0: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2dd60f5: test   rax,rax
    0x2dd60f8: je     2dd611e
    0x2dd60fa: mov    rdi,r15
    0x2dd60fd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd6102: mov    rdi,r14
    0x2dd6105: mov    rsi,rax
    0x2dd6108: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2dd610d: mov    rax,r14
    0x2dd6110: add    rsp,0x88
    0x2dd6117: pop    rbx
    0x2dd6118: pop    r14
    0x2dd611a: pop    r15
    0x2dd611c: pop    rbp
    0x2dd611d: ret
    0x2dd611e: call   1efdeb0 <GameCore::Definitions::GetNamedVolcanoDefinitions()@plt>
    0x2dd6123: mov    esi,DWORD PTR [rbx+0x8]
    0x2dd6126: mov    rdi,rax
    0x2dd6129: call   1f56fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::Find(unsigned int) const@plt>
    0x2dd612e: test   rax,rax
    0x2dd6131: je     2dd610d
    0x2dd6133: mov    rdi,rax
    0x2dd6136: call   1e9dde0 <GameCore::Definition::NamedVolcano::GetName() const@plt>
    0x2dd613b: lea    rdi,[rsp+0x8]
    0x2dd6140: mov    rsi,rax
    0x2dd6143: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd6148: lea    rsi,[rsp+0x8]
    0x2dd614d: mov    rdi,r14
    0x2dd6150: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd6155: jmp    2dd60d4
    0x2dd615a: jmp    2dd6162
    0x2dd615c: jmp    2dd6177
    0x2dd615e: jmp    2dd6177
    0x2dd6160: jmp    2dd6177
    0x2dd6162: mov    rbx,rax
    0x2dd6165: lea    rdi,[rsp+0x8]
    0x2dd616a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd616f: jmp    2dd617a
    0x2dd6171: jmp    2dd6177
    0x2dd6173: jmp    2dd6177
    0x2dd6175: jmp    2dd6177
    0x2dd6177: mov    rbx,rax
    0x2dd617a: mov    rdi,r14
    0x2dd617d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd6182: mov    rdi,rbx
    0x2dd6185: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd6060);
}

// XP2 pending 0x2dd61b0
Localization::String Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2dd61b0: push   rbp
    0x2dd61b1: push   r15
    0x2dd61b3: push   r14
    0x2dd61b5: push   r13
    0x2dd61b7: push   r12
    0x2dd61b9: push   rbx
    0x2dd61ba: sub    rsp,0x88
    0x2dd61c1: mov    r15d,edx
    0x2dd61c4: mov    r13,rsi
    0x2dd61c7: mov    r14,rdi
    0x2dd61ca: call   1eeb740 <Localization::String::String()@plt>
    0x2dd61cf: cmp    r15d,0xffffffff
    0x2dd61d3: je     2dd6298
    0x2dd61d9: add    r13,0x128
    0x2dd61e0: mov    rdi,r13
    0x2dd61e3: call   1e15150 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::begin() const@plt>
    0x2dd61e8: mov    rbp,rax
    0x2dd61eb: mov    rdi,r13
    0x2dd61ee: call   1e3d1a0 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::end() const@plt>
    0x2dd61f3: cmp    rbp,rax
    0x2dd61f6: je     2dd6298
    0x2dd61fc: lea    r12,[rsp+0x8]
    0x2dd6201: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd6210: cmp    DWORD PTR [rbp+0x8],r15d
    0x2dd6214: jne    2dd6280
    0x2dd6216: lea    rbx,[rbp+0x18]
    0x2dd621a: mov    rdi,rbx
    0x2dd621d: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2dd6222: test   rax,rax
    0x2dd6225: je     2dd623c
    0x2dd6227: mov    rdi,rbx
    0x2dd622a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd622f: mov    rdi,r14
    0x2dd6232: mov    rsi,rax
    0x2dd6235: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2dd623a: jmp    2dd6280
    0x2dd623c: call   1efdeb0 <GameCore::Definitions::GetNamedVolcanoDefinitions()@plt>
    0x2dd6241: mov    esi,DWORD PTR [rbp+0x8]
    0x2dd6244: mov    rdi,rax
    0x2dd6247: call   1f56fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::Find(unsigned int) const@plt>
    0x2dd624c: mov    rdi,rax
    0x2dd624f: call   1e9dde0 <GameCore::Definition::NamedVolcano::GetName() const@plt>
    0x2dd6254: mov    rdi,r12
    0x2dd6257: mov    rsi,rax
    0x2dd625a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd625f: mov    rdi,r14
    0x2dd6262: mov    rsi,r12
    0x2dd6265: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd626a: mov    rdi,r12
    0x2dd626d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd6272: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd6280: add    rbp,0xa0
    0x2dd6287: mov    rdi,r13
    0x2dd628a: call   1e3d1a0 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::end() const@plt>
    0x2dd628f: cmp    rbp,rax
    0x2dd6292: jne    2dd6210
    0x2dd6298: mov    rax,r14
    0x2dd629b: add    rsp,0x88
    0x2dd62a2: pop    rbx
    0x2dd62a3: pop    r12
    0x2dd62a5: pop    r13
    0x2dd62a7: pop    r14
    0x2dd62a9: pop    r15
    0x2dd62ab: pop    rbp
    0x2dd62ac: ret
    0x2dd62ad: mov    rbx,rax
    0x2dd62b0: lea    rdi,[rsp+0x8]
    0x2dd62b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd62ba: jmp    2dd62c3
    0x2dd62bc: jmp    2dd62c0
    0x2dd62be: jmp    2dd62c0
    0x2dd62c0: mov    rbx,rax
    0x2dd62c3: mov    rdi,r14
    0x2dd62c6: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd62cb: mov    rdi,rbx
    0x2dd62ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd61b0);
}

// XP2 pending 0x2dd91a0
const GameCore::XP2::Map::Instance & Manager::GetParent() const {
    /* XP2 assembly
    0x2dd91a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2dd91a4: ret
    */
    ::xp2::unimplemented(0x2dd91a0);
}

// XP2 pending 0x2dd9aa0
// XP2 pending 0x2dd9b30
void Manager::Destruct() {
    /* XP2 assembly
    0x2dd9aa0: push   rbx
    0x2dd9aa1: mov    rbx,rdi
    0x2dd9aa4: mov    rax,QWORD PTR [rip+0xd35a75]        # 3b0f520 <vtable for GameCore::Map::Feature::Manager+0xaac0>
    0x2dd9aab: lea    rcx,[rax+0x10]
    0x2dd9aaf: mov    QWORD PTR [rbx],rcx
    0x2dd9ab2: add    rax,0x118
    0x2dd9ab8: mov    QWORD PTR [rbx+0x18],rax
    0x2dd9abc: lea    rdi,[rbx+0x240]
    0x2dd9ac3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2dd9ac8: lea    rdi,[rbx+0x210]
    0x2dd9acf: call   1eb7a90 <eastl::rbtree<int, eastl::pair<int const, unsigned int>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, unsigned int> >, true, true>::~rbtree()@plt>
    0x2dd9ad4: lea    rdi,[rbx+0x1d8]
    0x2dd9adb: call   1fb0c60 <FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9ae0: lea    rdi,[rbx+0x178]
    0x2dd9ae7: call   1f92660 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9aec: lea    rdi,[rbx+0x148]
    0x2dd9af3: call   1f54b40 <FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9af8: lea    rdi,[rbx+0x118]
    0x2dd9aff: call   1f35db0 <FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9b04: lea    rdi,[rbx+0xb8]
    0x2dd9b0b: call   1e39500 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9b10: lea    rdi,[rbx+0x20]
    0x2dd9b14: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2dd9b19: mov    rdi,rbx
    0x2dd9b1c: pop    rbx
    0x2dd9b1d: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2dd9b30: push   rbx
    0x2dd9b31: mov    rbx,rdi
    0x2dd9b34: call   1e34fa0 <GameCore::Map::Feature::Manager::~Manager()@plt>
    0x2dd9b39: mov    rdi,rbx
    0x2dd9b3c: pop    rbx
    0x2dd9b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dd9aa0);
}

// XP2 pending 0x2dd9810
// XP2 pending 0x2dd9a60
void NaturalWonderVolcano::Destruct() {
    /* XP2 assembly
    0x2dd9810: push   rbx
    0x2dd9811: mov    rbx,rdi
    0x2dd9814: mov    rax,QWORD PTR [rip+0xd313ed]        # 3b0ac08 <vtable for GameCore::Map::Feature::NaturalWonderVolcano+0x5f90>
    0x2dd981b: add    rax,0x10
    0x2dd981f: mov    QWORD PTR [rbx],rax
    0x2dd9822: lea    rdi,[rbx+0x30]
    0x2dd9826: call   1fa2e90 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::~vector()@plt>
    0x2dd982b: lea    rdi,[rbx+0x10]
    0x2dd982f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd9834: mov    rdi,rbx
    0x2dd9837: pop    rbx
    0x2dd9838: jmp    1eab700 <GameCore::Map::Feature::IVolcano::~IVolcano()@plt>
    */
    /* XP2 assembly
    0x2dd9a60: push   rbx
    0x2dd9a61: mov    rbx,rdi
    0x2dd9a64: call   1e80490 <GameCore::Map::Feature::NaturalWonderVolcano::~NaturalWonderVolcano()@plt>
    0x2dd9a69: mov    rdi,rbx
    0x2dd9a6c: pop    rbx
    0x2dd9a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dd9810);
}

// XP2 pending 0x2dd99d0
AutoVariableString NaturalWonderVolcano::toString() const {
    /* XP2 assembly
    0x2dd99d0: push   r14
    0x2dd99d2: push   rbx
    0x2dd99d3: push   rax
    0x2dd99d4: mov    r14,rsi
    0x2dd99d7: mov    rbx,rdi
    0x2dd99da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd99df: mov    esi,0x100
    0x2dd99e4: mov    rdi,rbx
    0x2dd99e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd99ec: mov    edx,DWORD PTR [r14+0x8]
    0x2dd99f0: lea    rsi,[rip+0x1c2ee0]        # 2f9c8d7 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x587>
    0x2dd99f7: xor    eax,eax
    0x2dd99f9: mov    rdi,rbx
    0x2dd99fc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd9a01: mov    rax,rbx
    0x2dd9a04: add    rsp,0x8
    0x2dd9a08: pop    rbx
    0x2dd9a09: pop    r14
    0x2dd9a0b: ret
    0x2dd9a0c: mov    r14,rax
    0x2dd9a0f: mov    rdi,rbx
    0x2dd9a12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd9a17: mov    rdi,r14
    0x2dd9a1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd99d0);
}

// XP2 pending 0x2dde7a0
GameCore::Map::Feature::NaturalWonderVolcano & NaturalWonderVolcano::Assign(GameCore::Map::Feature::NaturalWonderVolcano &&) {
    /* XP2 assembly
    0x2dde7a0: push   r14
    0x2dde7a2: push   rbx
    0x2dde7a3: push   rax
    0x2dde7a4: mov    rbx,rsi
    0x2dde7a7: mov    r14,rdi
    0x2dde7aa: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2dde7af: mov    eax,DWORD PTR [rbx+0x8]
    0x2dde7b2: mov    DWORD PTR [r14+0x8],eax
    0x2dde7b6: lea    rdi,[r14+0x10]
    0x2dde7ba: lea    rsi,[rbx+0x10]
    0x2dde7be: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2dde7c3: lea    rdi,[r14+0x30]
    0x2dde7c7: add    rbx,0x30
    0x2dde7cb: mov    rsi,rbx
    0x2dde7ce: call   1ec3490 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&&)@plt>
    0x2dde7d3: mov    rax,r14
    0x2dde7d6: add    rsp,0x8
    0x2dde7da: pop    rbx
    0x2dde7db: pop    r14
    0x2dde7dd: ret
    */
    ::xp2::unimplemented(0x2dde7a0);
}

// XP2 pending 0x2de22d0
GameCore::Map::Feature::NaturalWonderVolcano & NaturalWonderVolcano::Assign(const GameCore::Map::Feature::NaturalWonderVolcano &) {
    /* XP2 assembly
    0x2de22d0: push   r14
    0x2de22d2: push   rbx
    0x2de22d3: push   rax
    0x2de22d4: mov    rbx,rsi
    0x2de22d7: mov    r14,rdi
    0x2de22da: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2de22df: mov    eax,DWORD PTR [rbx+0x8]
    0x2de22e2: mov    DWORD PTR [r14+0x8],eax
    0x2de22e6: lea    rdi,[r14+0x10]
    0x2de22ea: lea    rsi,[rbx+0x10]
    0x2de22ee: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de22f3: lea    rdi,[r14+0x30]
    0x2de22f7: add    rbx,0x30
    0x2de22fb: mov    rsi,rbx
    0x2de22fe: call   1f00df0 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&)@plt>
    0x2de2303: mov    rax,r14
    0x2de2306: add    rsp,0x8
    0x2de230a: pop    rbx
    0x2de230b: pop    r14
    0x2de230d: ret
    */
    ::xp2::unimplemented(0x2de22d0);
}

// XP2 pending 0x2dd9430
// XP2 pending 0x2dd9a20
void Volcano::Destruct() {
    /* XP2 assembly
    0x2dd9430: push   rbx
    0x2dd9431: mov    rbx,rdi
    0x2dd9434: mov    rax,QWORD PTR [rip+0xd35dbd]        # 3b0f1f8 <vtable for GameCore::Map::Feature::Volcano+0xa5e0>
    0x2dd943b: add    rax,0x10
    0x2dd943f: mov    QWORD PTR [rbx],rax
    0x2dd9442: sub    rdi,0xffffffffffffff80
    0x2dd9446: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2dd944b: lea    rdi,[rbx+0x60]
    0x2dd944f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2dd9454: lea    rdi,[rbx+0x40]
    0x2dd9458: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd945d: lea    rdi,[rbx+0x20]
    0x2dd9461: call   1fa2e90 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::~vector()@plt>
    0x2dd9466: lea    rdi,[rbx+0x18]
    0x2dd946a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd946f: mov    rdi,rbx
    0x2dd9472: pop    rbx
    0x2dd9473: jmp    1eab700 <GameCore::Map::Feature::IVolcano::~IVolcano()@plt>
    */
    /* XP2 assembly
    0x2dd9a20: push   rbx
    0x2dd9a21: mov    rbx,rdi
    0x2dd9a24: call   1eee8b0 <GameCore::Map::Feature::Volcano::~Volcano()@plt>
    0x2dd9a29: mov    rdi,rbx
    0x2dd9a2c: pop    rbx
    0x2dd9a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dd9430);
}

// XP2 pending 0x2dd9940
AutoVariableString Volcano::toString() const {
    /* XP2 assembly
    0x2dd9940: push   rbp
    0x2dd9941: push   r15
    0x2dd9943: push   r14
    0x2dd9945: push   r13
    0x2dd9947: push   r12
    0x2dd9949: push   rbx
    0x2dd994a: push   rax
    0x2dd994b: mov    rbp,rsi
    0x2dd994e: mov    rbx,rdi
    0x2dd9951: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd9956: mov    esi,0x100
    0x2dd995b: mov    rdi,rbx
    0x2dd995e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd9963: mov    r14d,DWORD PTR [rbp+0x8]
    0x2dd9967: mov    r15d,DWORD PTR [rbp+0xc]
    0x2dd996b: mov    r12d,DWORD PTR [rbp+0x10]
    0x2dd996f: mov    r13d,DWORD PTR [rbp+0x14]
    0x2dd9973: add    rbp,0x18
    0x2dd9977: mov    rdi,rbp
    0x2dd997a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd997f: mov    QWORD PTR [rsp],rax
    0x2dd9983: lea    rsi,[rip+0x1c2eed]        # 2f9c877 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x527>
    0x2dd998a: xor    eax,eax
    0x2dd998c: mov    rdi,rbx
    0x2dd998f: mov    edx,r14d
    0x2dd9992: mov    ecx,r15d
    0x2dd9995: mov    r8d,r12d
    0x2dd9998: mov    r9d,r13d
    0x2dd999b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd99a0: mov    rax,rbx
    0x2dd99a3: add    rsp,0x8
    0x2dd99a7: pop    rbx
    0x2dd99a8: pop    r12
    0x2dd99aa: pop    r13
    0x2dd99ac: pop    r14
    0x2dd99ae: pop    r15
    0x2dd99b0: pop    rbp
    0x2dd99b1: ret
    0x2dd99b2: mov    rbp,rax
    0x2dd99b5: mov    rdi,rbx
    0x2dd99b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd99bd: mov    rdi,rbp
    0x2dd99c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd9940);
}

// XP2 pending 0x2ddd1c0
GameCore::Map::Feature::Volcano & Volcano::Assign(GameCore::Map::Feature::Volcano &&) {
    /* XP2 assembly
    0x2ddd1c0: push   r14
    0x2ddd1c2: push   rbx
    0x2ddd1c3: push   rax
    0x2ddd1c4: mov    rbx,rsi
    0x2ddd1c7: mov    r14,rdi
    0x2ddd1ca: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2ddd1cf: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2ddd1d3: movups XMMWORD PTR [r14+0x8],xmm0
    0x2ddd1d8: lea    rdi,[r14+0x18]
    0x2ddd1dc: lea    rsi,[rbx+0x18]
    0x2ddd1e0: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2ddd1e5: lea    rdi,[r14+0x20]
    0x2ddd1e9: lea    rsi,[rbx+0x20]
    0x2ddd1ed: call   1ec3490 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&&)@plt>
    0x2ddd1f2: lea    rdi,[r14+0x40]
    0x2ddd1f6: lea    rsi,[rbx+0x40]
    0x2ddd1fa: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2ddd1ff: lea    rdi,[r14+0x60]
    0x2ddd203: lea    rsi,[rbx+0x60]
    0x2ddd207: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2ddd20c: mov    rdi,r14
    0x2ddd20f: sub    rdi,0xffffffffffffff80
    0x2ddd213: sub    rbx,0xffffffffffffff80
    0x2ddd217: mov    rsi,rbx
    0x2ddd21a: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2ddd21f: mov    rax,r14
    0x2ddd222: add    rsp,0x8
    0x2ddd226: pop    rbx
    0x2ddd227: pop    r14
    0x2ddd229: ret
    */
    ::xp2::unimplemented(0x2ddd1c0);
}

// XP2 pending 0x2de2e00
GameCore::Map::Feature::Volcano & Volcano::Assign(const GameCore::Map::Feature::Volcano &) {
    /* XP2 assembly
    0x2de2e00: push   r14
    0x2de2e02: push   rbx
    0x2de2e03: push   rax
    0x2de2e04: mov    rbx,rsi
    0x2de2e07: mov    r14,rdi
    0x2de2e0a: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2de2e0f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2de2e13: movups XMMWORD PTR [r14+0x8],xmm0
    0x2de2e18: lea    rdi,[r14+0x18]
    0x2de2e1c: lea    rsi,[rbx+0x18]
    0x2de2e20: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2de2e25: lea    rdi,[r14+0x20]
    0x2de2e29: lea    rsi,[rbx+0x20]
    0x2de2e2d: call   1f00df0 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&)@plt>
    0x2de2e32: lea    rdi,[r14+0x40]
    0x2de2e36: lea    rsi,[rbx+0x40]
    0x2de2e3a: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de2e3f: lea    rdi,[r14+0x60]
    0x2de2e43: lea    rsi,[rbx+0x60]
    0x2de2e47: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de2e4c: mov    rdi,r14
    0x2de2e4f: sub    rdi,0xffffffffffffff80
    0x2de2e53: sub    rbx,0xffffffffffffff80
    0x2de2e57: mov    rsi,rbx
    0x2de2e5a: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x2de2e5f: mov    rax,r14
    0x2de2e62: add    rsp,0x8
    0x2de2e66: pop    rbx
    0x2de2e67: pop    r14
    0x2de2e69: ret
    */
    ::xp2::unimplemented(0x2de2e00);
}

Volcano::Volcano(Simulation::World::Id kind, Simulation::World::Id center, Simulation::World::Id active, std::vector<Simulation::World::Id> plots,
        std::vector<Simulation::World::Eruption> history, std::uint32_t civ,
        std::vector<Simulation::World::Id> periods, std::vector<Simulation::World::Id> chances)
    : type(kind), plot(center), active_since(active), affected_plots(std::move(plots)),
      eruptions(std::move(history)), discovering_civ(civ), periods_q8(std::move(periods)),
      chances_q8(std::move(chances)) {}

NaturalWonderVolcano::NaturalWonderVolcano(Simulation::World::Id kind, std::vector<Simulation::World::Id> tiles,
        std::vector<Simulation::World::Eruption> history)
    : feature(kind), plots(std::move(tiles)), eruptions(std::move(history)) {}

} // namespace GameCore::Map::Feature
