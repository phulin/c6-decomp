#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/GameplayNotifications.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "Simulation/Components/Map.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"
#include "GameCore/Map/Instance.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2c00
Manager::Manager(GameCore::Map::IInstance* owner)
    : IInstance(owner), m_syncArchive(*this, "Feature::Manager") {
    m_syncArchive.Register("m_aPlotExtraYields", &yield_order);
    m_syncArchive.Register("m_aVolcanoes", nullptr);
    m_syncArchive.Register("m_aNaturalWonderVolcanoes", nullptr);
    m_syncArchive.Register("m_aVolcanoPlots", &plot_data);
    m_syncArchive.Register("m_aIcePlots", &m_aIcePlots);
}

Manager::Manager(const GameCore::Map::Improvement::Yields& rules)
    : Manager(nullptr) { supplied_rules = &rules; }

const GameCore::Map::Improvement::Yields& Manager::Rules() const {
    if (supplied_rules) return *supplied_rules;
    auto* registry = dynamic_cast<Simulation::Components::Map*>(parent);
    auto* world = registry ? registry->World() : nullptr;
    if (!world) throw std::logic_error("map component requires plot rules");
    return world->build.yields;
}

} // namespace GameCore::Map::Feature

namespace Simulation {

MapTurn::VolcanoManager::VolcanoManager(GameCore::Map::Terrain::Builder& builder, World::RandomEvents& state,
                                        Simulation::RandomEvents::Manager& disasters, const GameCore::Map::River::Manager& water)
    : GameCore::Map::Feature::Manager(builder.world.build.yields), terrain(builder), world(state),
      events(disasters), rivers(water), parent(&Rules().map) {}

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
    report(manager.reports, manager.Rules(), Report::Type::eruption, volcano.plot, active);
    for (const auto plot : volcano.affected_plots) {
        report(manager.reports, manager.Rules(), Report::Type::eruption, plot, active);
    }
}

bool is_erupting(const eastl::vector<World::Eruption>& eruptions, Id turn,
                 Id* severity, Id* remaining) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    const auto end = end_turn(last.m_iTurn, last.m_iDuration);
    if (end <= turn) return false;
    if (severity) *severity = int(last.m_eSeverity);
    if (remaining) *remaining = static_cast<Id>(static_cast<std::uint32_t>(end) - turn);
    return true;
}

bool ends_now(const eastl::vector<World::Eruption>& eruptions, Id turn) {
    if (eruptions.empty()) return false;
    const auto& last = eruptions.back();
    return end_turn(last.m_iTurn, last.m_iDuration) == turn;
}

Id count_eruptions(const eastl::vector<World::Eruption>& eruptions, Id severity) {
    return static_cast<Id>(std::ranges::count_if(eruptions, [severity](const World::Eruption& e) {
        return severity < 0 || severity == int(e.m_eSeverity);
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
    return dynamic_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2dd2ab0
Manager* Manager::Edit(Simulation::Components::Game& game) {
    if (!game.map) return nullptr;
    auto* slot = game.map->EditComponentByIndex(game.map->feature_index);
    return dynamic_cast<Manager*>(slot);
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
    return int(row.type) == type;
}

} // namespace MapTurn

}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9a40
bool Volcano::IsNaturalWonder() const { return false; }

// Linux XP2 RVA 0x2dd9a80
bool NaturalWonderVolcano::IsNaturalWonder() const { return true; }

// Linux XP2 RVA 0x2dd9610
const eastl::vector<FixedPointT<8>>& Volcano::GetEruptionPeriods() const { return periods_q8; }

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
            periods_q8.push_back(-1);
            chances_q8.push_back(0);
        }
        const float frequency = events.GetFrequency(setting, row.type);
        if (!(frequency > 0)) continue;
        const float whole = std::floor(frequency);
        if (whole >= 0x1p31f) throw std::domain_error("invalid eruption frequency");
        const auto raw = Simulation::World::Id((std::uint32_t(whole) << 8) | std::uint32_t((frequency - whole) * 256));
        periods_q8.at(severity).SetRaw(Simulation::divide_q8(turns, raw));
        chances_q8.at(severity).SetRaw(Simulation::divide_q8(100 * 256, periods_q8[severity].GetRaw()));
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
    return index < normal.size() ? int(normal[index].type) : -1;
}

// Linux XP2 RVA 0x2dd5f60
std::vector<Id> Volcanoes::GetVolcanosEffecting(Id plot) const {
    std::vector<Id> result;
    for (const auto& volcano : normal) {
        const auto& plots = volcano.GetAffectedPlots();
        if (std::ranges::find(plots, plot) != plots.end()) result.push_back(int(volcano.type));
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
            chance = Id(std::uint32_t(chance) + divide_q8(100 * 256, periods[i].GetRaw()));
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

void VolcanoManager::Initialize(const GameCore::Map::IInstance* map) {
    parent = map;
    Reset();
}

void VolcanoManager::Reset() {
    GameCore::Map::Feature::Manager::Reset();
    auto& rules = terrain.world.build.yields;
    rules.features.fallback.assign(rules.defs.yields.size(), 0);
    rules.features.changes.clear();
    world.volcanoes.normal.clear();
    world.volcanoes.wonders.clear();
    events.climate.ice.clear();
    terrain.volcano_by_plot.clear();
    terrain.volcanoes = &world.volcanoes;
    terrain.store_volcano_data = [&map = rules.map, &game = world, &manager = events](GameCore::Map::Feature::Volcano& site) {
        site.StoreVolcanoData(map, game, manager);
    };
}

void VolcanoManager::RebuildVolcanoMap() {
    GameCore::Map::Feature::Manager::RebuildVolcanoMap(terrain, world.volcanoes);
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
    return normal ? int((*normal)->type) : -1;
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
const PlotIndexVector& Volcano::GetAffectedPlots() const {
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
        Simulation::report(manager.reports, manager.Rules(), Simulation::MapTurn::Report::Type::eruption, plots.front(), true);
    }
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(Simulation::World::Id turn, const Manager& manager) {
    if (Simulation::ends_now(eruptions, turn) && !plots.empty()) {
        Simulation::report(manager.reports, manager.Rules(), Simulation::MapTurn::Report::Type::eruption, plots.front(), false);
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
        if (int(volcano.type) == type) {
            volcano.SetErupting({turn, GetDefaultEruptionDuration(severity), severity}, manager);
        }
    }
}

// Linux XP2 RVA 0x2dd6300
PlotCoord Volcanoes::GetVolcanoLocation(Id type, const GameCore::Map::IInstance& map) const {
    for (const auto& volcano : normal) {
        if (int(volcano.type) == type) return map.GetPlotXY(volcano.plot);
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
const GameCore::Map::Feature::PlotIndexVector& Volcanoes::GetNaturalWonderVolcanoLocation(Id feature) const {
    for (const auto& volcano : wonders) {
        if (int(volcano.feature) == feature && !volcano.plots.empty()) return volcano.plots;
    }
    static const GameCore::Map::Feature::PlotIndexVector empty;
    return empty;
}

// Linux XP2 RVA 0x2dd8060
void Volcanoes::MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
                                         const GameCore::Map::Feature::Manager& manager) {
    for (auto& volcano : wonders) {
        if (int(volcano.feature) == feature) {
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

void Manager::Initialize() { Initialize(parent); }

// Linux XP2 RVA 0x2dd2ea0
void Manager::Initialize(GameCore::Map::IInstance* owner) {
    parent = owner;
    Reset();
}

// Linux XP2 RVA 0x2dd2eb0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2dd2ec0
void Manager::Reset() {
    const auto& rules = Rules();
    const auto count = rules.map.GetPlotCount();
    yield_order.clear();
    plot_data.Clear();
    plot_data.Initialize(count, {});
    m_aIcePlots.clear();
    if (auto* registry = dynamic_cast<Simulation::Components::Map*>(parent)) {
        if (auto* world = registry->World()) {
            auto& terrain = world->GetTerrainBuilder();
            if (!terrain.volcanoes) {
                terrain.owned_volcanoes = std::make_shared<Simulation::World::Volcanoes>();
                terrain.volcanoes = terrain.owned_volcanoes.get();
            }
            auto& sites = *terrain.volcanoes;
            sites.normal.clear();
            sites.wonders.clear();
            terrain.volcano_by_plot.clear();
            auto& yields = world->build.yields.features;
            yields.fallback.assign(rules.defs.yields.size(), 0);
            yields.changes.clear();
            m_syncArchive.variables[0].value = &yields;
            m_syncArchive.variables[1].value = &sites.normal;
            m_syncArchive.variables[2].value = &sites.wonders;
        }
    }
    for (auto& field : m_syncArchive.variables) field.dirty = true;
}

// Linux XP2 RVA 0x2dd32b0
void Manager::RebuildVolcanoMap(GameCore::Map::Terrain::Builder& terrain, const Simulation::World::Volcanoes& sites) {
    auto& lookup = terrain.volcano_by_plot;
    lookup.clear();
    for (std::uint32_t i = 0; i < sites.GetNumVolcanoes(); ++i)
        lookup[sites.normal[i].plot] = {false, i};
    for (std::uint32_t i = 0; i < sites.GetNumNaturalWonderVolcanoes(); ++i)
        for (int plot : sites.wonders[i].plots) lookup[plot] = {true, i};
}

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
        const auto plots = GetAffectedNaturalWonderPlots(int(volcano.feature), volcanoes);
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
        if (is_revealed(player, plot) && !Rules().plots.at(plot).impassable) out.push_back(plot);
    }
}

// Linux XP2 RVA 0x2dd6cb0
std::vector<Simulation::MapTurn::Id> Manager::GetAffectedNaturalWonderPlots(
        Simulation::MapTurn::Id feature, const Simulation::World::Volcanoes& volcanoes) const {
    std::vector<Simulation::MapTurn::Id> affected;
    const auto& plots = volcanoes.GetNaturalWonderVolcanoLocation(feature);
    for (Simulation::MapTurn::Id i = 0; i < static_cast<Simulation::MapTurn::Id>(plots.size()); ++i) {
        const auto center = Rules().map.GetPlotXY(plots[i]);
        // XP2 passes the outer plot ordinal as the direction on all six iterations.
        for (int repeat = 0; repeat < 6; ++repeat) {
            const auto* neighbor = Rules().map.GetAdjacentPlot(center, i);
            if (!neighbor) continue;
            const auto& plot = Rules().plots.at(neighbor->index);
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
Simulation::PlotYield::Index Instance::GetType() const { return int(type); }

// Linux XP2 RVA 0x2de4290
void Instance::SetFlooded(const Simulation::PlotYield::Flood& flood, const Manager& manager) {
    const auto prevented = flood.prevented;
    floods.push_back(flood);
    if (manager.generating) return;
    for (const auto plot : floodplains) {
        Simulation::report(manager.reports, manager.Rules(), Simulation::MapTurn::Report::Type::flood, plot, true, prevented);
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
        Simulation::report(manager.reports, manager.Rules(), Simulation::MapTurn::Report::Type::flood, plot, false);
    }
}

// Linux XP2 RVA 0x2de4640
bool Instance::IsPlotInFloodplain(Simulation::PlotYield::Index plot) const {
    return std::ranges::find(floodplains, plot) != floodplains.end();
}

// Linux XP2 RVA 0x2de9d00
bool Instance::IsFloodable() const {
    return GetType() != -1 && !floodplains.empty();
}

// Linux XP2 RVA 0x2de9d20
Simulation::PlotYield::Index Instance::GetNumFloods() const {
    return static_cast<Simulation::PlotYield::Index>(floods.size());
}

// Linux XP2 RVA 0x2de4f50
const Instance* RiverDataModel::GetRiver(Simulation::MapTurn::Id type) const {
    for (const auto* river : rivers) {
        if (river->GetType() == type) return river;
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
        if (river->GetType() == type && !river->floodplains.empty()) {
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
        const auto& tile = Rules().plots.at(plot);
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
        if (river->GetType() == type) river->SetFlooded({turn, 1, severity, prevented}, *this);
    }
}

// Linux XP2 RVA 0x2de9780
Simulation::MapTurn::Id Manager::GetDefaultFloodDuration(Simulation::MapTurn::Id) {
    return 1;
}

// Linux XP2 RVA 0x2dea170
Simulation::PlotCoord Manager::GetFloodplainLocation(Simulation::MapTurn::Id type) const {
    return GetRiverModel().GetFloodplainLocation(type, Rules().map);
}

} // namespace GameCore::Map::River

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2a70
const Manager& Manager::Get(const Simulation::Components::Map* parent) {
    auto* slot = parent->GetComponentByIndex(parent->feature_index);
    return *static_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2dd2a90
const Manager& Manager::Get(const Simulation::Components::Map& parent) {
    auto* slot = parent.GetComponentByIndex(parent.feature_index);
    return *static_cast<const Manager*>(slot);
}

// Linux XP2 RVA 0x2dd2ad0
Manager& Manager::Edit(Simulation::Components::Map* parent) {
    auto* slot = parent->EditComponentByIndex(parent->feature_index);
    return *static_cast<Manager*>(slot);
}

// Linux XP2 RVA 0x2dd2af0
Manager& Manager::Edit(Simulation::Components::Map& parent) {
    auto* slot = parent.EditComponentByIndex(parent.feature_index);
    return *static_cast<Manager*>(slot);
}

// Linux XP2 RVA 0x2dd2b80
Manager* Manager::CreateComponent(GameCore::Map::IInstance* owner) {
    return new Manager(owner);
}

// Linux XP2 RVA 0x2dd54e0
void Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    auto* game = Reporting::Notification::ActiveGame();
    if (!game || !game->visibility || !Context::Globals::GetDefinitions()) return;
    const auto* event = Definitions::GetRandomEventDefinitions().Find(unsigned(eEvent));
    if (!event) return;
    const int severity = event->GetSeverity();
    constexpr unsigned types[]{0xab83acad, 0xdc849c3b, 0x458dcd81};
    if (unsigned(severity) >= std::size(types)) return;
    const auto* events = game->components ? Game::RandomEvents::Get(*game->components) : nullptr;
    const auto* map = game->GetMap();
    const auto* manager = dynamic_cast<const Simulation::MapTurn::VolcanoManager*>(this);
    const auto* sites = manager ? &manager->world.volcanoes : events ? &events->world.volcanoes :
        map ? map->GetTerrainBuilder().volcanoes : nullptr;
    const auto* site = sites ? sites->GetVolcano(int(eVolcano)) : nullptr;
    if (!site) return;
    const auto kLocation = sites->GetVolcanoLocation(int(eVolcano), Rules().map);
    const auto* row = Definitions::GetNamedVolcanoDefinitions().Find(unsigned(eVolcano));
    const auto name = !site->custom_name.IsEmpty() ? site->custom_name.c_str() : row ? row->GetName() : "";
    const auto key = "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV" + std::to_string(severity);
    const Simulation::SavedText message{key + "_MESSAGE", {}};
    const Simulation::SavedText summary{key + "_SUMMARY",
        {{Simulation::SavedText{name, {}}}, {iTilesDamaged}, {iPopLost}, {iUnitsLost}, {iFertilityAdded}}};
    for (int player : game->GetAliveMajors()) {
        if (game->visibility->GetVisibility(player).IsRevealed(kLocation))
            Reporting::Notification::Send(PlayerTypes(player), {types[severity]}, kLocation, message, summary);
    }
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

// Linux XP2 RVA 0x2dd91a0
const GameCore::XP2::Map::Instance& Manager::GetParent() const {
    return *static_cast<const GameCore::XP2::Map::Instance*>(parent);
}

// Linux XP2 RVA 0x2dd9aa0, 0x2dd9b30
Manager::~Manager() = default;

} // namespace GameCore::Map::Feature
