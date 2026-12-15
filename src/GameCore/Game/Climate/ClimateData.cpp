#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace Simulation::Weather {

bool PillagesImprovement(GameCore::RandomEventTypes event, GameCore::ImprovementTypes improvement) {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return false;
    const auto* row = GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned>(event));
    if (!row) return false;
    for (const auto* link : row->GetPillagedImprovementCollection()) {
        const auto* type = GameCore::Definitions::GetImprovementDefinitions().Find(link->GetImprovementType());
        if (type && type->GetCollectionIndex() == static_cast<unsigned>(improvement)) return true;
    }
    return false;
}

namespace {

using namespace Simulation::RandomEvents::Detail;
using Simulation::RandomEvents::Definition;
using Plots = std::vector<Id>;

Id add(Id a, Id b) { return static_cast<Id>(static_cast<Hash>(a) + b); }
Id subtract(Id a, Id b) { return static_cast<Id>(static_cast<Hash>(a) - b); }
Id multiply(Id a, Id b) { return static_cast<Id>(static_cast<Hash>(a) * b); }

bool contains(const Plots& entries, Id i) {
    return std::ranges::find(entries, i) != entries.end();
}

template<class T>
bool in_range(const std::vector<T>& rows, Id i) {
    return i >= 0 && i < std::ssize(rows);
}

template<class ID>
ID next_id(const std::vector<ID>& ids, ID id, ID missing) {
    auto it = std::ranges::find(ids, id);
    return it != ids.end() && ++it != ids.end() ? *it : missing;
}

template<class Site>
Id count_sites(const std::vector<Site>& sites, Id type, Id severity) {
    return static_cast<Id>(std::ranges::count_if(sites, [&](const Site& site) {
        return site.type == type && site.severity == severity;
    }));
}

template<class ID, class Lookup>
Id count_active(const std::vector<ID>& ids, Id type, Id severity, Lookup lookup) {
    return static_cast<Id>(std::ranges::count_if(ids, [&](const ID& id) {
        const auto* site = lookup(id);
        return site && site->type == type && site->severity == severity;
    }));
}

template<class ID>
void erase_first(std::vector<ID>& ids, ID id) {
    const auto it = std::ranges::find(ids, id);
    if (it != ids.end()) ids.erase(it);
}

template<class T>
Id previous_distance(const GameCore::Map::IInstance& map, const std::vector<T>& sites, Id plot) {
    Id best = std::numeric_limits<Id>::max();
    for (const auto& site : sites) {
        const auto last = site.GetTurnEndPlot();
        if (last >= 0) best = std::min(best, map.GetPlotDistance(plot, last));
    }
    return best;
}

template<class Score>
Id choose_start(const GameCore::Map::IInstance& map, Score score, GameCore::Random& gameplay) {
    Plots eligible;
    for (Id plot = 0; plot < static_cast<Id>(map.GetPlotCount()); ++plot) {
        if (score(plot) > 0) eligible.push_back(plot);
    }
    // WeightedVector<int,1>::ChooseAtRandom uses size, ignoring the stored weights.
    return eligible.empty() ? -1 : eligible[gameplay.Get(static_cast<std::uint16_t>(eligible.size()))];
}

bool matches(const Plots& joins, Id type) {
    return joins.empty() || (type >= 0 && contains(joins, type));
}

} // namespace

}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2973f90
Simulation::Weather::Id Storm::GetTurnEndPlot() const {
    return endpoints.empty() ? -1 : endpoints.back();
}

// Linux XP2 RVA 0x2974040
Simulation::Weather::Id Drought::GetTurnEndPlot() const {
    return plots.empty() ? -1 : plots.back();
}

// Linux XP2 RVA 0x2969400
const Storm* ClimateData::GetStormByID(GameCore::StormID id) const {
    return id.GetID() < storms.size() ? &storms[id.GetID()] : nullptr;
}

// Linux XP2 RVA 0x29699b0
const Storm* ClimateData::GetStormByIndex(Simulation::Weather::Id index) const {
    return Simulation::Weather::in_range(storms, index) ? &storms[index] : nullptr;
}

// Linux XP2 RVA 0x2969f70
const Drought* ClimateData::GetDroughtByID(Simulation::Weather::Id id) const {
    return static_cast<Simulation::Weather::Hash>(id) < droughts.size() ? &droughts[id] : nullptr;
}

// Linux XP2 RVA 0x296a380
const Drought* ClimateData::GetDroughtByIndex(Simulation::Weather::Id index) const {
    return Simulation::Weather::in_range(droughts, index) ? &droughts[index] : nullptr;
}

// Linux XP2 RVA 0x296a7c0
const OneOff* ClimateData::GetOneOffByID(Simulation::Weather::Id id) const {
    return static_cast<Simulation::Weather::Hash>(id) < one_offs.size() ? &one_offs[id] : nullptr;
}

// Linux XP2 RVA 0x296a780
const OneOff* ClimateData::GetOneOffByIndex(Simulation::Weather::Id index) const {
    return Simulation::Weather::in_range(one_offs, index) ? &one_offs[index] : nullptr;
}

// Linux XP2 RVA 0x29699f0
const Storm* ClimateData::GetActiveStormByIndex(Simulation::Weather::Id index) const {
    return Simulation::Weather::in_range(active_storms, index) ? GetStormByID(active_storms[index]) : nullptr;
}

// Linux XP2 RVA 0x29698e0
Simulation::Weather::Id ClimateData::GetNumStorms() const {
    return static_cast<Simulation::Weather::Id>(storms.size());
}

// Linux XP2 RVA 0x2969880
Simulation::Weather::Id ClimateData::GetNumStorms(Simulation::Weather::Id type, Simulation::Weather::Id severity) const {
    return Simulation::Weather::count_sites(storms, type, severity);
}

// Linux XP2 RVA 0x29699a0
Simulation::Weather::Id ClimateData::GetNumActiveStorms() const {
    return static_cast<Simulation::Weather::Id>(active_storms.size());
}

// Linux XP2 RVA 0x29698f0
Simulation::Weather::Id ClimateData::GetNumActiveStorms(Simulation::Weather::Id type, Simulation::Weather::Id severity) const {
    return Simulation::Weather::count_active(active_storms, type, severity, [this](GameCore::StormID id) { return GetStormByID(id); });
}

// Linux XP2 RVA 0x2969210
GameCore::StormID ClimateData::GetFirstActiveStorm() const {
    return HaveActiveStorm() ? active_storms.front() : GameCore::StormID{};
}

// Linux XP2 RVA 0x2969260
GameCore::StormID ClimateData::GetNextActiveStorm(GameCore::StormID id) const {
    return Simulation::Weather::next_id(active_storms, id, GameCore::StormID{});
}

// Linux XP2 RVA 0x296a3c0
const Drought* ClimateData::GetActiveDroughtByIndex(Simulation::Weather::Id index) const {
    return Simulation::Weather::in_range(active_droughts, index) ? GetDroughtByID(active_droughts[index]) : nullptr;
}

// Linux XP2 RVA 0x296a2b0
Simulation::Weather::Id ClimateData::GetNumDroughts() const {
    return static_cast<Simulation::Weather::Id>(droughts.size());
}

// Linux XP2 RVA 0x296a250
Simulation::Weather::Id ClimateData::GetNumDroughts(Simulation::Weather::Id type, Simulation::Weather::Id severity) const {
    return Simulation::Weather::count_sites(droughts, type, severity);
}

// Linux XP2 RVA 0x296a370
Simulation::Weather::Id ClimateData::GetNumActiveDroughts() const {
    return static_cast<Simulation::Weather::Id>(active_droughts.size());
}

// Linux XP2 RVA 0x296a2c0
Simulation::Weather::Id ClimateData::GetNumActiveDroughts(Simulation::Weather::Id type, Simulation::Weather::Id severity) const {
    return Simulation::Weather::count_active(active_droughts, type, severity, [this](Simulation::Weather::Id id) { return GetDroughtByID(id); });
}

// Linux XP2 RVA 0x2969d70
Simulation::Weather::Id ClimateData::GetFirstActiveDrought() const {
    return HaveActiveDrought() ? active_droughts.front() : -1;
}

// Linux XP2 RVA 0x2969dc0
Simulation::Weather::Id ClimateData::GetNextActiveDrought(Simulation::Weather::Id id) const {
    return Simulation::Weather::next_id(active_droughts, id, -1);
}

// Linux XP2 RVA 0x296a4f0
bool ClimateData::IsDroughtActive(Simulation::Weather::Id id) const {
    const auto* site = GetDroughtByID(id);
    return site && site->IsActive();
}

// Linux XP2 RVA 0x29691f0
bool ClimateData::HaveActiveStorm() const {
    return !active_storms.empty();
}

// Linux XP2 RVA 0x2969d50
bool ClimateData::HaveActiveDrought() const {
    return !active_droughts.empty();
}

// Linux XP2 RVA 0x2969fc0
unsigned int ClimateData::GetDroughtPlots(const Drought& site, PlotIndexVector& plots) const {
    plots.clear();
    if (!site.plots.empty()) plots.assign(site.plots.data(), site.plots.data() + site.plots.size());
    return static_cast<unsigned int>(plots.size());
}

// Linux XP2 RVA 0x296a4a0
unsigned int ClimateData::GetDroughtPlots(GameCore::DroughtID id, PlotIndexVector& plots) const {
    if (const auto* site = GetDroughtByID(static_cast<int>(id.GetID()))) return GetDroughtPlots(*site, plots);
    plots.clear();
    return 0;
}

const Simulation::Weather::Context& ClimateData::Weather() const {
    if (!weather) throw std::logic_error("climate query requires weather state");
    return *weather;
}

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {

// Linux XP2 RVA 0x2969450
Simulation::Weather::Plots Context::GetStormPlots(const Storm& site) const {
    Simulation::Weather::Plots plots;
    if (!site.active || site.current_plot < 0) return plots;
    const auto& grid = Simulation::RandomEvents::Detail::map_rules(events).map;
    const auto center = grid.GetPlotXY(site.current_plot);
    plots.push_back(site.current_plot);
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (!row) return plots;
    if (row->hexes == 19) {
        // The center is visited a second time in the axial scan.
        for (Simulation::Weather::Id q = -2; q <= 2; ++q) {
            for (Simulation::Weather::Id r = -2; r <= 2; ++r) {
                if (auto* p = grid.GetPlotFromDeltaWithRangeCheck(center, q, r, 2))
                    plots.push_back(p->index);
            }
        }
    } else if (row->hexes == 3 || row->hexes == 7) {
        for (Simulation::Weather::Id dir = 0; dir < 6; dir += row->hexes == 3 ? 5 : 1) {
            if (auto* p = grid.GetAdjacentPlot(center, dir)) plots.push_back(p->index);
        }
    }
    return plots;
}

// Linux XP2 RVA 0x2969ad0
Simulation::Weather::Id Context::GetStormPlots(GameCore::StormID id, Simulation::Weather::Plots& out) const {
    const auto* site = GetStormByID(id);
    if (site) out = GetStormPlots(*site);
    else out.clear();
    return static_cast<Simulation::Weather::Id>(out.size());
}

Id Context::GetDroughtPlots(const Drought& site, Plots& out) const {
    GameCore::Game::Climate::PlotIndexVector plots;
    const auto count = events.climate.GetValues().GetDroughtPlots(site, plots);
    out.assign(plots.begin(), plots.end());
    return static_cast<Id>(count);
}

Id Context::GetDroughtPlots(Id id, Plots& out) const {
    GameCore::Game::Climate::PlotIndexVector plots;
    const auto count = events.climate.GetValues().GetDroughtPlots(GameCore::DroughtID(id), plots);
    out.assign(plots.begin(), plots.end());
    return static_cast<Id>(count);
}

// Linux XP2 RVA 0x296a860
Simulation::Weather::Id Context::GetOneOffPlots(const OneOff& site, Simulation::Weather::Plots& out) const {
    out.clear();
    out = site.GetPlots();
    return static_cast<Simulation::Weather::Id>(out.size());
}

// Linux XP2 RVA 0x296a810
Simulation::Weather::Id Context::GetOneOffPlots(Simulation::Weather::Id id, Simulation::Weather::Plots& out) const {
    if (const auto* site = GetOneOffByID(id)) return GetOneOffPlots(*site, out);
    out.clear();
    return 0;
}

namespace {

template<class Site>
struct Match {
    const Site* site = nullptr;
    Id id = -1;
};

Match<GameCore::Game::Climate::Storm> storm_at(const Simulation::Weather::Context& weather, Id plot) {
    for (const auto& id : weather.active_storms) {
        const auto* site = weather.GetStormByID(id);
        if (site && contains(weather.GetStormPlots(*site), plot)) return {site, static_cast<Id>(id.GetID())};
    }
    return {};
}

Match<GameCore::Game::Climate::Drought> drought_at(const Simulation::Weather::Context& weather, Id plot) {
    Plots plots;
    for (Id id : weather.active_droughts) {
        const auto* site = weather.GetDroughtByID(id);
        if (!site || !site->IsActive()) continue;
        weather.GetDroughtPlots(*site, plots);
        if (contains(plots, plot)) return {site, id};
    }
    return {};
}

} // namespace

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x2969640
const Storm* Context::GetActiveStormAtPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::storm_at(*this, plot).site;
}

// Linux XP2 RVA 0x2969760
Simulation::Weather::Id Context::GetActiveStormIDAtPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::storm_at(*this, plot).id;
}

// Linux XP2 RVA 0x29692e0
Simulation::Weather::Id Context::GetActiveStormTypeAtPlot(Simulation::Weather::Id plot) const {
    const auto* site = Simulation::Weather::storm_at(*this, plot).site;
    return site ? site->type : -1;
}

// Linux XP2 RVA 0x2969ff0
const Drought* Context::GetActiveDroughtAtPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::drought_at(*this, plot).site;
}

// Linux XP2 RVA 0x296a120
Simulation::Weather::Id Context::GetActiveDroughtIDAtPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::drought_at(*this, plot).id;
}

// Linux XP2 RVA 0x2969e40
Simulation::Weather::Id Context::GetActiveDroughtTypeAtPlot(Simulation::Weather::Id plot) const {
    const auto* site = Simulation::Weather::drought_at(*this, plot).site;
    return site ? site->type : -1;
}

// Linux XP2 RVA 0x2969a50
Simulation::Weather::Id Context::GetPreviousStormDistanceFromPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::previous_distance(Simulation::RandomEvents::Detail::map_rules(events).map, storms, plot);
}

// Linux XP2 RVA 0x296a420
Simulation::Weather::Id Context::GetPreviousDroughtDistanceFromPlot(Simulation::Weather::Id plot) const {
    return Simulation::Weather::previous_distance(Simulation::RandomEvents::Detail::map_rules(events).map, droughts, plot);
}

// Linux XP2 RVA 0x2969b20
bool Context::IsStormRevealed(const Storm& site, Simulation::Weather::Id player) const {
    for (Simulation::Weather::Id plot : GetStormPlots(site)) {
        if (effects.revealed && effects.revealed(player, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x296a530
bool Context::IsDroughtRevealed(const Drought& site, Simulation::Weather::Id player) const {
    if (!site.active) return false;
    for (Simulation::Weather::Id plot : site.plots) {
        if (effects.revealed && effects.revealed(player, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2969cb0
bool Context::HasHexSufferedStorm(Simulation::Weather::Id plot) const {
    for (const auto& site : storms) {
        if (Simulation::Weather::contains(site.affected, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x296aad0
void Context::SetStormInactive(GameCore::StormID id) {
    if (auto* site = events.climate.m_kValues.EditStormByID(id)) site->active = false;
    Simulation::Weather::erase_first(active_storms, id);
}

// Linux XP2 RVA 0x296acb0
void Context::SetDroughtInactive(Simulation::Weather::Id id) {
    if (auto* site = events.climate.m_kValues.EditDroughtByID(id)) {
        site->active = false;
        if (site->yield_index)
            Simulation::RandomEvents::Detail::map_rules(events).climate.droughts.at(*site->yield_index).value().active = false;
    }
    Simulation::Weather::erase_first(active_droughts, id);
}

// Linux XP2 RVA 0x296add0
void Context::SetOneOffInactive(Simulation::Weather::Id id) {
    if (events.climate.m_kValues.EditOneOffByID(id)) Simulation::Weather::erase_first(active_one_offs, id);
}

// Linux XP2 RVA 0x296d790
bool Context::IsTerrainValid(Simulation::Weather::Id type, Simulation::Weather::Id terrain) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    return row && Simulation::Weather::matches(row->terrains, terrain);
}

// Linux XP2 RVA 0x29718f0
bool Context::IsFeatureValid(Simulation::Weather::Id type, Simulation::Weather::Id feature) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    return row && Simulation::Weather::matches(row->features, feature);
}

// Linux XP2 RVA 0x296ece0
bool Context::IsValidDroughtTile(Simulation::Weather::Id type, Simulation::Weather::Id plot) const {
    const auto& tile = Simulation::RandomEvents::Detail::map_rules(events).plots.at(plot);
    return tile.feature == -1 && !tile.river && !coastal_land.contains(plot) &&
           IsTerrainValid(type, tile.terrain) && !HasHexSufferedStorm(plot);
}

// Linux XP2 RVA 0x296f7c0
bool Context::IsValidOneOffTile(Simulation::Weather::Id type, Simulation::Weather::Id plot) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    if (!row) return false;
    const auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    const auto& tile = map.plots.at(plot);
    return (!row->avoid_territory || tile.owner == -1) &&
           (!row->target_cities || tile.IsCity(map.defs)) &&
           IsTerrainValid(type, tile.terrain) && IsFeatureValid(type, tile.feature) &&
           !tile.impassable;
}


// Linux XP2 RVA 0x2972da0
bool StormCandidate::operator()(Id plot) const {
    return weather.IsTerrainValid(type, map_rules(weather.events).plots.at(plot).terrain);
}

// Linux XP2 RVA 0x2972e90
bool DroughtCandidate::operator()(Id plot) const {
    return weather.IsValidDroughtTile(type, plot);
}

// Linux XP2 RVA 0x2972f80
bool DroughtFootprint::operator()(Id plot) const {
    return weather.IsValidDroughtTile(site.type, plot);
}

// Linux XP2 RVA 0x2973070
bool OneOffCandidate::operator()(Id plot) const {
    return weather.IsValidOneOffTile(type, plot);
}

// Linux XP2 RVA 0x2973160
bool OneOffFootprint::operator()(Id plot) const {
    return weather.IsValidOneOffTile(site.type, plot);
}

// Linux XP2 RVA 0x2973250
void InnerDisk::operator()(const GameCore::Map::IInstance::Plot* tile) const {
    const bool accepted = valid(tile->index);
    eligible.push_back(accepted);
    if (accepted) plots.push_back(tile->index);
}

// Linux XP2 RVA 0x2973370
void OuterRing::operator()(const GameCore::Map::IInstance::Plot* tile) const {
    eligible.push_back(valid(tile->index));
    plots.push_back(tile->index);
}

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x29713c0
bool Context::FindRequiredTilesAroundPlot(Simulation::Weather::Id plot, Simulation::Weather::Hash count, const std::function<bool(Simulation::Weather::Id)>& valid,
                                          Simulation::Weather::Plots& out) const {
    out.clear();
    if (!valid(plot) || !count) return false;
    if (count == 1) {
        out.push_back(plot);
        return true;
    }
    const auto& grid = Simulation::RandomEvents::Detail::map_rules(events).map;
    const auto [x, y] = grid.GetPlotXY(plot);
    const auto radius = static_cast<Simulation::Weather::Hash>(std::floor(std::sqrt(12.0f * count - 3.0f) / 6.0f + 0.5f));
    const auto inner = 3u * radius * (radius - 1) + 1;
    std::vector<bool> eligible;
    grid.IterateNeighbors(x, y, radius - 1, Simulation::Weather::InnerDisk{eligible, out, valid});
    if (eligible.size() != inner || out.size() != inner) {
        out.clear();
        return false;
    }
    if (count == inner) return true;

    const auto need = count - inner;
    Simulation::Weather::Plots ring, run, prefix;
    eligible.clear();
    grid.IterateRingClockwise(x, y, radius, Simulation::Weather::OuterRing{eligible, ring, valid});
    if (ring.size() == 6u * radius) {
        for (std::size_t i = 0; i < ring.size(); ++i) {
            const Simulation::Weather::Id index = ring[i];
            if (!eligible[i]) {
                run.clear();
            } else {
                if (run.size() == i) prefix.push_back(index);
                run.push_back(index);
                if (run.size() == need) break;
            }
        }
        if (run.size() == need) {
            out.insert(out.end(), run.begin(), run.end());
            return true;
        }
        // The wrap branch compares the entire result size with the remaining ring
        // count and appends at most one prefix tile (0x29717e4–0x297180c).
        if (run.size() + prefix.size() >= need && inner + run.size() < need && !prefix.empty()) {
            out.insert(out.end(), run.begin(), run.end());
            out.push_back(prefix.front());
            return true;
        }
    }
    out.clear();
    return false;
}

// Linux XP2 RVA 0x29712e0
Simulation::Weather::Id Context::ScoreStormPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count, Simulation::Weather::Id spacing) const {
    Simulation::Weather::Plots found;
    if (!FindRequiredTilesAroundPlot(plot, count, Simulation::Weather::StormCandidate{*this, type}, found)) return 0;
    const auto base = Simulation::Weather::add(spacing, 1);
    if (base <= 0) return base;
    const auto distance = GetPreviousStormDistanceFromPlot(plot);
    return Simulation::Weather::add(std::min(spacing, distance), 1);
}

// Linux XP2 RVA 0x2972030
Simulation::Weather::Id Context::ScoreDroughtPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count, Simulation::Weather::Id spacing) const {
    Simulation::Weather::Plots found;
    if (!FindRequiredTilesAroundPlot(plot, count, Simulation::Weather::DroughtCandidate{*this, type}, found)) return 0;
    const auto base = Simulation::Weather::add(spacing, 1);
    if (base <= 0) return base;
    const auto distance = GetPreviousDroughtDistanceFromPlot(plot);
    return Simulation::Weather::add(std::min(spacing, distance), 1);
}

// Linux XP2 RVA 0x2972170
Simulation::Weather::Id Context::ScoreOneOffPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count) const {
    Simulation::Weather::Plots found;
    return FindRequiredTilesAroundPlot(plot, count, Simulation::Weather::OneOffCandidate{*this, type}, found);
}

// Linux XP2 RVA 0x296f010
Simulation::Weather::Plots Context::ComputeDroughtPlots(const Drought& site) const {
    Simulation::Weather::Plots found;
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (row && Simulation::RandomEvents::Detail::map_rules(events).map.GetPlot(site.GetCurrentPlot())) {
        FindRequiredTilesAroundPlot(site.GetCurrentPlot(), row->hexes,
                                    Simulation::Weather::DroughtFootprint{*this, site}, found);
    }
    return found;
}

// Linux XP2 RVA 0x296f9c0
Simulation::Weather::Plots Context::ComputeOneOffPlots(const OneOff& site, Simulation::Weather::Id plot) const {
    Simulation::Weather::Plots found;
    const auto& grid = Simulation::RandomEvents::Detail::map_rules(events).map;
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (!row) return found;
    if (row->global) {
        found.resize(grid.GetPlotCount());
        std::iota(found.begin(), found.end(), 0);
    } else if (grid.GetPlot(plot)) {
        FindRequiredTilesAroundPlot(plot, row->hexes, Simulation::Weather::OneOffFootprint{*this, site}, found);
    }
    return found;
}

// Linux XP2 RVA 0x296d840
Simulation::Weather::Id Context::ChooseStormStartPlot(Simulation::Weather::Id type, GameCore::Random& gameplay) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    if (!row) return -1;
    const auto count = row->hexes >= 19 ? 2 : Simulation::Weather::Id(row->hexes > 2);
    return Simulation::Weather::choose_start(Simulation::RandomEvents::Detail::map_rules(events).map, [&](Simulation::Weather::Id p) {
        return ScoreStormPlot(type, p, count, row->spacing);
    }, gameplay);
}

// Linux XP2 RVA 0x296ed60
Simulation::Weather::Id Context::ChooseDroughtStartPlot(Simulation::Weather::Id type, GameCore::Random& gameplay) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    if (!row) return -1;
    return Simulation::Weather::choose_start(Simulation::RandomEvents::Detail::map_rules(events).map, [&](Simulation::Weather::Id p) {
        return ScoreDroughtPlot(type, p, row->hexes, row->spacing);
    }, gameplay);
}

// Linux XP2 RVA 0x296f860
Simulation::Weather::Id Context::ChooseOneOffStartPlot(Simulation::Weather::Id type, GameCore::Random& gameplay) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, type);
    if (!row) return -1;
    if (row->global) return 0;
    return Simulation::Weather::choose_start(Simulation::RandomEvents::Detail::map_rules(events).map, [&](Simulation::Weather::Id p) {
        return ScoreOneOffPlot(type, p, row->hexes);
    }, gameplay);
}

// Linux XP2 RVA 0x2a44760
Simulation::Weather::Id Context::GetPlotLatitude(Simulation::Weather::Id plot) const {
    const auto& grid = Simulation::RandomEvents::Detail::map_rules(events).map;
    const auto point = grid.GetPlotXY(plot);
    const auto width = grid.GetPlotIndex(0, 1);
    const Simulation::Weather::Id size = vertical_wrap_only ? width : static_cast<Simulation::Weather::Id>(grid.GetPlotCount()) / width;
    const auto percent = Simulation::Weather::multiply(vertical_wrap_only ? point.x : point.y, 100) / size;
    return Simulation::Weather::add(bottom_latitude, Simulation::Weather::multiply(Simulation::Weather::subtract(top_latitude, bottom_latitude), percent) / 100);
}

// Linux XP2 RVA 0x296d9a0
Simulation::Weather::Id Context::GetStormDirection(Simulation::Weather::Id plot, GameCore::Random& gameplay) const {
    const Simulation::Weather::Id latitude = GetPlotLatitude(plot);
    Simulation::World::EventChoices choices;
    for (const auto& wind : winds) {
        if (latitude >= wind.minimum_latitude && latitude <= wind.maximum_latitude)
            choices.weights.push_back({wind.direction, wind.weight});
    }
    return choices.weights.empty() ? -1 : choices.ChooseByWeight(gameplay);
}

// Linux XP2 RVA 0x29710f0
Simulation::Weather::Id Context::GetNextStormPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id& movement, GameCore::Random& gameplay) const {
    const auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    const Simulation::Weather::Id latitude = GetPlotLatitude(plot);
    Simulation::World::EventChoices choices;
    for (const auto& wind : winds) {
        if (latitude < wind.minimum_latitude || latitude > wind.maximum_latitude) continue;
        const auto* p = map.map.GetAdjacentPlot(map.map.GetPlotXY(plot), wind.direction);
        if (p) choices.weights.push_back({p->index, wind.weight});
    }
    if (choices.weights.empty()) return -1;
    const auto next = choices.ChooseByWeight(gameplay);
    const Simulation::Weather::Id cost = IsTerrainValid(type, map.plots.at(next).terrain) ? 1 : 2;
    if (movement < cost) return -1;
    movement -= cost;
    return next;
}


namespace {

const PlotYield::CityState* closest(const GameCore::Map::Improvement::Yields& map, const Plots& players, Id plot) {
    Id best = std::numeric_limits<Id>::max();
    const PlotYield::CityState* chosen = nullptr;
    for (Id player : players) {
        for (const auto& city : map.cities) {
            if (city.key.owner != player || city.center < 0) continue;
            const Id distance = map.map.GetPlotDistance(plot, city.center);
            if (distance < best) {
                best = distance;
                chosen = &city;
            }
        }
    }
    return chosen;
}

} // namespace

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x2971a50
Simulation::Weather::Id Context::GetStormNearestPlayer(Simulation::Weather::Id plot) const {
    const auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    const Simulation::Weather::Id owner = map.plots.at(plot).owner;
    if (owner != -1 && (Simulation::Weather::contains(alive_majors, owner) || Simulation::Weather::contains(events.climate.GetValues().ever_alive_majors, owner)))
        return owner;
    if (auto* city = Simulation::Weather::closest(map, alive_majors, plot)) return city->key.owner;
    Simulation::Weather::Id best = std::numeric_limits<Simulation::Weather::Id>::max(), chosen = -1;
    for (Simulation::Weather::Id player : alive_majors) {
        const auto it = starts.find(player);
        if (it == starts.end()) continue;
        const Simulation::Weather::Id distance = map.map.GetPlotDistance(plot, it->second);
        if (distance < best) {
            best = distance;
            chosen = player;
        }
    }
    return chosen;
}

// Linux XP2 RVA 0x296daf0
std::string Context::GetStormName(Simulation::Weather::Id plot, GameCore::Random& gameplay) const {
    const Simulation::Weather::Id player = GetStormNearestPlayer(plot);
    if (player == -1) return {};
    if (!effects.citizen_name) throw std::logic_error("missing citizen name manager");
    return effects.citizen_name(player, gameplay);
}

// Linux XP2 RVA 0x296eea0
std::string Context::GetDroughtName(Simulation::Weather::Id plot) const {
    const auto* city = Simulation::Weather::closest(Simulation::RandomEvents::Detail::map_rules(events), events.alive_players, plot);
    const auto& names = city ? city_names : continent_names;
    const auto it = names.find(city ? city->center : plot);
    return it == names.end() ? std::string{} : it->second;
}

// Linux XP2 RVA 0x296fae0
std::string Context::GetOneOffName(Simulation::Weather::Id plot) const {
    return GetDroughtName(plot);
}


namespace {

bool in_window(Id elapsed, const auto& rule) {
    return (!rule.min_turn || elapsed >= *rule.min_turn) &&
           (!rule.max_turn || elapsed <= *rule.max_turn);
}

void damage_tile(Simulation::RandomEvents::Manager& events, const Definition& row, Id plot, Id elapsed,
                 Id scale, GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& gameplay) {
    for (const auto& rule : row.damage) {
        if (!in_window(elapsed, rule)) continue;
        Id chance = rule.percentage;
        if (row.effect_operator != Simulation::RandomEvents::drought) {
            if (row.effect_operator == Simulation::RandomEvents::storm) chance = multiply(chance, scale) / 100;
            if (rule.coastal_lowland_percentage && int(events.climate.GetTerrain().GetCoastalLowlandType(plot)) != -1)
                chance = *rule.coastal_lowland_percentage;
        }
        roll_damage(events, rule.index, chance, plot, damage, gameplay);
    }
}

} // namespace

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x296db70
void Context::ApplyStormEffects(Storm& site, Simulation::Weather::Id scale, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage& total,
                                Simulation::Weather::Id& fertility, GameCore::Random& gameplay) {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (!row) return;
    const auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    GameCore::Game::PlayerRandomDamageArray damage;
    for (Simulation::Weather::Id plot : GetStormPlots(site)) {
        if (Simulation::Weather::contains(site.affected, plot)) continue;
        Simulation::Weather::damage_tile(events, *row, plot, Simulation::Weather::subtract(turn, site.start_turn), scale, damage, gameplay);
        const auto& tile = map.plots.at(plot);
        if (!tile.IsWater(map.defs) && !tile.impassable) {
            if (!events.climate.HaltStormFertility()) {
                for (const auto& rule : row->yields) {
                    if (rule.yield == -1 || gameplay.Get(100) >= Simulation::Weather::multiply(rule.percentage, scale) / 100)
                        continue;
                    events.AddPlotYield(plot, rule.yield, rule.amount);
                    fertility = Simulation::Weather::add(fertility, 1);
                    damage.AdjustFertility(tile.owner, 1);
                }
            } else if (events.climate.GetFertilityRemovalChance() > 0) {
                fertility = Simulation::Weather::subtract(fertility, events.DropAllYields(plot,
                    events.climate.GetFertilityRemovalChance(), gameplay));
            }
        }
        site.affected.push_back(plot);
    }
    Simulation::RandomEvents::Detail::finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296f0e0
void Context::ApplyDroughtEffects(const Drought& site, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage& total,
                                  Simulation::Weather::Id& fertility, GameCore::Random& gameplay) {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (!row) return;
    GameCore::Game::PlayerRandomDamageArray damage;
    for (Simulation::Weather::Id plot : site.plots) {
        Simulation::Weather::damage_tile(events, *row, plot, Simulation::Weather::subtract(turn, site.start_turn), 100, damage, gameplay);
        if (events.climate.GetFertilityRemovalChance() > 0)
            fertility = Simulation::Weather::subtract(fertility, events.DropAllYields(plot,
                events.climate.GetFertilityRemovalChance(), gameplay));
    }
    Simulation::RandomEvents::Detail::finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296faf0
void Context::ApplyOneOffEffects(const OneOff& site, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage& total,
                                 Simulation::Weather::Id& fertility, GameCore::Random& gameplay) {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    if (!row || site.GetPlots().empty()) return;
    auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    GameCore::Game::PlayerRandomDamageArray damage;
    const Simulation::Weather::Id elapsed = Simulation::Weather::subtract(turn, site.start_turn);
    for (Simulation::Weather::Id plot : site.GetPlots()) {
        auto& tile = map.plots.at(plot);
        if (!tile.IsWater(map.defs) && !tile.impassable) {
            for (const auto& rule : row->yields) {
                if ((rule.turn && *rule.turn != elapsed) || rule.yield == -1) continue;
                // Unlike the storm roll, the one-off yield accepts equality.
                if (gameplay.Get(100) > rule.percentage) continue;
                if (rule.replace_feature) {
                    if (rule.feature == -1 || (tile.feature != -1 &&
                        (!Simulation::Weather::in_range(map.defs.features, tile.feature) ||
                         nonreplaceable_features.contains(tile.feature)))) continue;
                    tile.feature = static_cast<std::int16_t>(rule.feature);
                    if (events.effects.feature_changed) events.effects.feature_changed(plot, rule.feature);
                }
                events.AddPlotYield(plot, rule.yield, rule.amount);
                fertility = Simulation::Weather::add(fertility, 1);
            }
        }
        Simulation::Weather::damage_tile(events, *row, plot, elapsed, 100, damage, gameplay);
        for (Simulation::Weather::Id improvement : row->improvements) {
            if (improvement == -1) continue;
            tile.improvement = static_cast<std::int16_t>(improvement);
            if (effects.improvement_changed) effects.improvement_changed(plot, improvement);
            fertility = Simulation::Weather::add(fertility, 1);
            break;
        }
    }
    Simulation::RandomEvents::Detail::finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296e330
void Context::SendNotification(const Storm& site, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage damage, Simulation::Weather::Id fertility) const {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
    const Simulation::Weather::Id plot = site.GetTurnEndPlot();
    if (!row || plot < 0) return;
    const auto elapsed = Simulation::Weather::subtract(turn, site.start_turn);
    const Simulation::Weather::Hash hash = elapsed == 0 ? 0xe90d955a :
                      Simulation::Weather::add(elapsed, 1) < row->duration ? 0x64ef5109 : 0x2e409db0;
    const Simulation::Weather::Notice notice{hash, site.type, plot, damage, fertility, site.name, site.direction,
                        Simulation::Weather::subtract(row->duration, Simulation::Weather::add(elapsed, 1))};
    for (Simulation::Weather::Id player : alive_majors) {
        if (IsStormRevealed(site, player) && effects.notify)
            effects.notify(player, notice);
    }
}

// Linux XP2 RVA 0x296f3c0
void Context::SendNotification(const Drought& site, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage damage, Simulation::Weather::Id fertility) const {
    const Simulation::Weather::Id plot = site.GetTurnEndPlot();
    if (plot < 0 || !Simulation::RandomEvents::Detail::find_event(events, site.type)) return;
    const Simulation::Weather::Notice notice{0xaaebfd2a, site.type, plot, damage, fertility, site.name, -1,
                        Simulation::Weather::subtract(site.GetEndTurn(), turn)};
    for (Simulation::Weather::Id player : alive_majors) {
        if (IsDroughtRevealed(site, player) && effects.notify)
            effects.notify(player, notice);
    }
}

// Linux XP2 RVA 0x2970410
void Context::SendNotification(const OneOff& site, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage damage, Simulation::Weather::Id fertility) {
    if (site.plots.empty() || site.plots.front() < 0 || !Simulation::RandomEvents::Detail::find_event(events, site.type)) return;
    const auto& grid = Simulation::RandomEvents::Detail::map_rules(events).map;
    const Simulation::Weather::Id plot = site.plots.front();
    const auto elapsed = Simulation::Weather::subtract(turn, site.start_turn);
    for (Simulation::Weather::Id i = 0; i < std::ssize(notices); ++i) {
        const auto& rule = notices[i];
        if (rule.event != site.type || !Simulation::Weather::in_window(elapsed, rule)) continue;
        Simulation::Weather::Pending* target = nullptr;
        for (auto& entry : pending) {
            if (entry.rule == i && grid.GetPlot(plot) && grid.GetPlot(entry.plot) &&
                grid.GetPlotDistance(plot, entry.plot) <= rule.compilation_radius.value_or(0))
                target = &entry; // The last match wins.
        }
        if (!target) target = &pending.emplace_back(Simulation::Weather::Pending{plot, i});
        Simulation::RandomEvents::Detail::accumulate(target->damage, damage);
        target->fertility = Simulation::Weather::add(target->fertility, fertility);
    }
}

// Linux XP2 RVA 0x29724d0
void Context::SendNotifications(Simulation::Weather::Id) {
    for (const auto& entry : pending) {
        if (!Simulation::Weather::in_range(notices, entry.rule)) continue;
        const auto& rule = notices[entry.rule];
        const auto* plot = Simulation::RandomEvents::Detail::map_rules(events).map.GetPlot(entry.plot);
        const auto* row = Simulation::RandomEvents::Detail::find_event(events, rule.event);
        const bool global = row && row->global;
        const Simulation::Weather::Notice notice{rule.notification, rule.event, global ? -1 : entry.plot,
                            entry.damage, entry.fertility, GetOneOffName(entry.plot)};
        for (Simulation::Weather::Id player : alive_majors) {
            if (!global && (!effects.revealed || !effects.revealed(player, entry.plot) || !plot))
                continue;
            if (effects.notify) effects.notify(player, notice);
        }
    }
    pending.clear();
}


namespace {

void report(const Simulation::Weather::Context& manager, Hash hash, Id id, Id type, Id plot, std::span<const Id> path = {}) {
    if (manager.effects.report) manager.effects.report(hash, id, type, plot, path);
}

void update_history(GameCore::Game::HistoricalEvent& record, Id plot, Id direction, const Damage& total, Id fertility) {
    record.current_plot = plot;
    record.direction = direction;
    accumulate(record.damage, total);
    record.fertility_added = add(record.fertility_added, fertility);
}

} // namespace

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x296c600
void Context::TriggerEvent(const Simulation::World::PossibleEvent& event, GameCore::Game::HistoricalEvent& record, GameCore::Random& gameplay) {
    const auto* row = Simulation::RandomEvents::Detail::find_event(events, event.type);
    if (!row) return;
    if (row->effect_operator == Simulation::Climate::sea_level) {
        if (!events.climate.TriggerEvent(event)) throw std::logic_error("missing sea level definition");
        return;
    }
    const auto& map = Simulation::RandomEvents::Detail::map_rules(events);
    const Simulation::Weather::Id turn = record.start_turn;
    Simulation::Weather::Id plot = event.plot;
    const bool supplied = map.map.GetPlot(plot) != nullptr;
    Simulation::Weather::Id id, direction = -1, fertility = 0;
    Simulation::RandomEvents::Damage total;
    std::string name;
    switch (row->effect_operator) {
    case Simulation::RandomEvents::storm: {
        if (!supplied || !IsTerrainValid(event, map.plots[plot].terrain))
            plot = ChooseStormStartPlot(event.type, gameplay);
        if (plot < 0) return;
        Storm site;
        site.type = event.type;
        site.severity = event.severity;
        site.start_turn = turn;
        site.start_plot = site.current_plot = plot;
        site.direction = direction = GetStormDirection(plot, gameplay);
        site.endpoints.push_back(plot);
        site.name = name = GetStormName(plot, gameplay);
        id = static_cast<Simulation::Weather::Id>(storms.size());
        // The initial effects mutate the temporary after XP2 copies it into storage.
        storms.push_back(site);
        active_storms.emplace_back(id);
        ApplyStormEffects(site, 100, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
        break;
    }
    case Simulation::RandomEvents::drought: {
        if (!supplied || !IsValidDroughtTile(event.type, plot))
            plot = ChooseDroughtStartPlot(event.type, gameplay);
        if (plot < 0) return;
        Drought site;
        site.type = event.type;
        site.severity = event.severity;
        site.start_turn = turn;
        site.end_turn = Simulation::Weather::add(turn, Simulation::AdjustWholeForGameSpeed(events.economic, row->duration));
        site.start_plot = site.current_plot = plot;
        site.name = name = GetDroughtName(plot);
        site.plots = ComputeDroughtPlots(site);
        auto& view = Simulation::RandomEvents::Detail::map_rules(events).climate.droughts;
        site.yield_index = view.size();
        id = static_cast<Simulation::Weather::Id>(droughts.size());
        droughts.push_back(site);
        active_droughts.push_back(id);
        view.push_back(Simulation::PlotYield::Drought{event.type, true, site.plots});
        ApplyDroughtEffects(site, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
        break;
    }
    case Simulation::RandomEvents::fire: case Simulation::RandomEvents::meteor_shower: case Simulation::RandomEvents::comet_strike:
    case Simulation::RandomEvents::solar_flare: case Simulation::RandomEvents::one_off: {
        if (!supplied || !IsValidOneOffTile(event.type, plot))
            plot = ChooseOneOffStartPlot(event.type, gameplay);
        if (plot < 0 && !row->global) return;
        OneOff site;
        site.type = event.type;
        site.severity = event.severity;
        site.start_turn = turn;
        site.start_plot = plot;
        site.plots = ComputeOneOffPlots(site, plot);
        site.name = name = GetOneOffName(plot);
        id = static_cast<Simulation::Weather::Id>(one_offs.size());
        one_offs.push_back(site);
        if (!generating) {
            Simulation::Weather::report(*this, 0xec289c5b, id, event.type, plot);
            Simulation::Weather::report(*this, 0xd109a8fc, id, event.type, plot);
        }
        ApplyOneOffEffects(site, turn, total, fertility, gameplay);
        if (row->duration > 1) active_one_offs.push_back(id);
        SendNotification(site, turn, total, fertility);
        break;
    }
    default:
        return;
    }
    record.start_plot = plot;
    Simulation::Weather::update_history(record, plot, direction, total, fertility);
    record.name = std::move(name);
    if (!generating) {
        const auto first = row->effect_operator == Simulation::RandomEvents::storm ? 0x13b135e4u :
                           row->effect_operator == Simulation::RandomEvents::drought ? 0x07f2abd3u : 0xd548fc58u;
        Simulation::Weather::report(*this, first, id, event.type, plot);
        Simulation::Weather::report(*this, 0xe869c8ff, id, event.type, plot);
    }
}

// Linux XP2 RVA 0x2971c10
void Context::CheckForEndingDroughts(Simulation::Weather::Id turn) {
    const auto ids = active_droughts;
    for (Simulation::Weather::Id id : ids) {
        const auto* current = events.climate.m_kValues.EditDroughtByID(id);
        if (!current) continue;
        const auto& site = *current;
        if (site.GetEndTurn() > turn) continue;
        const auto plot = site.GetTurnEndPlot();
        if (plot < 0 || !Simulation::RandomEvents::Detail::find_event(events, site.type)) continue;
        const Simulation::Weather::Notice notice{0x14d54449, site.type, plot, {}, 0, site.name};
        for (Simulation::Weather::Id player : alive_majors) {
            if (IsDroughtRevealed(site, player) && effects.notify)
                effects.notify(player, notice);
        }
        SetDroughtInactive(id);
        if (!generating) Simulation::Weather::report(*this, 0xa5168c8e, id, site.type, plot);
    }
}

// Linux XP2 RVA 0x2970a50
void Context::MoveActiveStorms(Simulation::Weather::Id turn, GameCore::Random& gameplay) {
    const auto ids = events.climate.m_kValues.EditValues().active_storms;
    for (const auto& id : ids) {
        auto* current = events.climate.m_kValues.EditStormByID(id);
        if (!current) continue;
        auto& site = *current;
        const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.type);
        if (!row) continue;
        Simulation::Weather::Id movement = row->movement, fertility = 0;
        const bool last = Simulation::Weather::subtract(Simulation::Weather::add(turn, 1), site.start_turn) >= row->duration;
        Simulation::RandomEvents::Damage total;
        Simulation::Weather::Plots path;
        for (;;) {
            const Simulation::Weather::Id next = GetNextStormPlot(site.type, site.current_plot, movement, gameplay);
            if (next == -1) break;
            site.current_plot = next;
            ApplyStormEffects(site, last ? 50 : 100, turn, total, fertility, gameplay);
            path.push_back(next);
        }
        site.endpoints.push_back(site.current_plot);
        site.direction = GetStormDirection(site.current_plot, gameplay);
        SendNotification(site, turn, total, fertility);
        for (auto* record : events.GetEventsForTurn(site.start_turn)) {
            if (record->type == site.type && record->start_plot == site.start_plot) {
                Simulation::Weather::update_history(*record, site.current_plot, site.direction, total, fertility);
                break;
            }
        }
        Simulation::Weather::report(*this, 0x21e62149, static_cast<Simulation::Weather::Id>(id.GetID()), site.type, site.current_plot, path);
        if (last) {
            SetStormInactive(id);
            Simulation::Weather::report(*this, 0xfee911d7, static_cast<Simulation::Weather::Id>(id.GetID()), site.type, site.current_plot);
        }
    }
}

// Linux XP2 RVA 0x2972300
void Context::DoActiveOneOffs(Simulation::Weather::Id turn, GameCore::Random& gameplay) {
    const auto ids = active_one_offs;
    for (Simulation::Weather::Id id : ids) {
        const auto* current = events.climate.m_kValues.EditOneOffByID(id);
        if (!current) continue;
        const auto site = *current;
        const auto* row = Simulation::RandomEvents::Detail::find_event(events, site.GetType());
        if (!row) continue;
        if (turn >= Simulation::Weather::add(site.start_turn, row->duration)) {
            SetOneOffInactive(id);
            continue;
        }
        Simulation::RandomEvents::Damage total;
        Simulation::Weather::Id fertility = 0;
        ApplyOneOffEffects(site, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
    }
}

// Linux XP2 RVA 0x29722a0
void Context::ContinueEvents(Simulation::Weather::Id turn, GameCore::Random& gameplay) {
    if (HaveActiveDrought()) CheckForEndingDroughts(turn);
    if (HaveActiveStorm()) MoveActiveStorms(turn, gameplay);
    DoActiveOneOffs(turn, gameplay);
}

} // namespace Simulation::Weather

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2cb74f0
const GameCore::Game::Climate::OneOff* OneOffModel::GetOneOffByID(int id) const {
    return ClimateData::GetOneOffByID(id);
}

// Linux XP2 RVA 0x2cb7520
int OneOffModel::GetOneOffPlots(const GameCore::Game::Climate::OneOff& site, std::vector<int>& out) const {
    return Weather().GetOneOffPlots(site, out);
}

}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974330
const Storm* StormModel::GetStormByID(GameCore::StormID id) const {
    return ClimateData::GetStormByID(id);
}

// Linux XP2 RVA 0x2974f10
bool StormModel::HaveActiveStorm() const {
    return ClimateData::HaveActiveStorm();
}

// Linux XP2 RVA 0x213d1e0
const Storm* StormModel::GetActiveStormAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveStormAtPlot(plot);
}

// Linux XP2 RVA 0x2a135e0
GameCore::StormID StormModel::GetFirstActiveStorm() const {
    return ClimateData::GetFirstActiveStorm();
}

// Linux XP2 RVA 0x2a13600
Simulation::Climate::Int StormModel::GetStormPlots(GameCore::StormID id, std::vector<Simulation::Climate::Int>& out) const {
    return Weather().GetStormPlots(id, out);
}

// Linux XP2 RVA 0x29749f0
std::vector<Simulation::Climate::Int> StormModel::GetStormPlots(const Storm& site) const {
    return Weather().GetStormPlots(site);
}

// Linux XP2 RVA 0x2974950
Simulation::Climate::Int StormModel::GetPreviousStormDistanceFromPlot(Simulation::Climate::Int plot) const {
    return Weather().GetPreviousStormDistanceFromPlot(plot);
}

// Linux XP2 RVA 0x2974b60
bool StormModel::IsStormRevealed(const Storm& site, Simulation::Climate::Int player) const {
    return Weather().IsStormRevealed(site, player);
}

// Linux XP2 RVA 0x2974c40
bool StormModel::HasHexSufferedStorm(Simulation::Climate::Int plot) const {
    return Weather().HasHexSufferedStorm(plot);
}

// Linux XP2 RVA 0x2974360
const Drought* DroughtModel::GetDroughtByID(Simulation::Climate::Int id) const {
    return ClimateData::GetDroughtByID(id);
}

// Linux XP2 RVA 0x2974f00
bool DroughtModel::HaveActiveDrought() const {
    return ClimateData::HaveActiveDrought();
}

// Linux XP2 RVA 0x21d5d40
Simulation::Climate::Int DroughtModel::GetActiveDroughtTypeAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveDroughtTypeAtPlot(plot);
}

// Linux XP2 RVA 0x2974c20
Simulation::Climate::Int DroughtModel::GetPreviousDroughtDistanceFromPlot(Simulation::Climate::Int plot) const {
    return Weather().GetPreviousDroughtDistanceFromPlot(plot);
}

// Linux XP2 RVA 0x2974c10
bool DroughtModel::IsDroughtRevealed(const Drought& site, Simulation::Climate::Int player) const {
    return Weather().IsDroughtRevealed(site, player);
}

// Linux XP2 RVA 0x213d1c0
const StormModel& Manager::GetStormModel() const {
    if (!weather) throw std::logic_error("storm queries require weather state");
    return m_kValues;
}

// Linux XP2 RVA 0x21d5d20
const DroughtModel& Manager::GetDroughtModel() const {
    if (!weather) throw std::logic_error("drought queries require weather state");
    return m_kValues;
}

// Linux XP2 RVA 0x296a6e0
bool ClimateData::IsDroughtRelatedImprovement(RandomEventTypes event, ImprovementTypes improvement) const {
    return Simulation::Weather::PillagesImprovement(event, improvement);
}

// Linux XP2 RVA 0x21d5d50
bool DroughtModel::IsDroughtRelatedImprovement(RandomEventTypes event, ImprovementTypes improvement) const {
    return ClimateData::IsDroughtRelatedImprovement(event, improvement);
}

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {

namespace {
bool any_revealed(const Effects& effects, Id player, const Plots& plots) {
    if (!plots.empty() && !effects.revealed)
        throw std::logic_error("weather visibility requires a player visibility binding");
    for (const auto plot : plots)
        if (effects.revealed(player, plot)) return true;
    return false;
}
} // namespace

}

namespace Simulation::Weather {

// Linux XP2 RVA 0x2969be0
bool Context::IsStormRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const {
    Simulation::Weather::Plots plots;
    GetStormPlots(id, plots);
    return Simulation::Weather::any_revealed(effects, player, plots);
}

// Linux XP2 RVA 0x296a5f0
bool Context::IsDroughtRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const {
    if (!IsDroughtActive(id)) return false;
    Simulation::Weather::Plots plots;
    GetDroughtPlots(id, plots);
    return Simulation::Weather::any_revealed(effects, player, plots);
}

// Linux XP2 RVA 0x296a8a0
bool Context::IsOneOffRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const {
    const auto* site = GetOneOffByID(id);
    return site && IsOneOffRevealed(*site, player);
}

// Linux XP2 RVA 0x296a8f0
bool Context::IsOneOffRevealed(const OneOff& site, Simulation::Weather::Id player) const {
    Simulation::Weather::Plots plots;
    GetOneOffPlots(site, plots);
    return Simulation::Weather::any_revealed(effects, player, plots);
}

} // namespace Simulation::Weather

namespace GameCore::Game::Climate {

// XP2 pending 0x2730720
GameCore::Game::Climate::Drought & Drought::Assign(const GameCore::Game::Climate::Drought & rhs) {
    /* XP2 assembly
    0x2730720: push   r14
    0x2730722: push   rbx
    0x2730723: push   rax
    0x2730724: mov    rbx,rsi
    0x2730727: mov    r14,rdi
    0x273072a: mov    eax,DWORD PTR [rbx]
    0x273072c: mov    DWORD PTR [r14],eax
    0x273072f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730732: mov    DWORD PTR [r14+0x4],eax
    0x2730736: mov    eax,DWORD PTR [rbx+0x8]
    0x2730739: mov    DWORD PTR [r14+0x8],eax
    0x273073d: mov    eax,DWORD PTR [rbx+0xc]
    0x2730740: mov    DWORD PTR [r14+0xc],eax
    0x2730744: mov    eax,DWORD PTR [rbx+0x10]
    0x2730747: mov    DWORD PTR [r14+0x10],eax
    0x273074b: lea    rsi,[rbx+0x18]
    0x273074f: lea    rdi,[r14+0x18]
    0x2730753: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730758: mov    al,BYTE PTR [rbx+0x38]
    0x273075b: mov    BYTE PTR [r14+0x38],al
    0x273075f: mov    eax,DWORD PTR [rbx+0x3c]
    0x2730762: mov    DWORD PTR [r14+0x3c],eax
    0x2730766: add    rbx,0x40
    0x273076a: lea    rdi,[r14+0x40]
    0x273076e: mov    rsi,rbx
    0x2730771: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730776: mov    rax,r14
    0x2730779: add    rsp,0x8
    0x273077d: pop    rbx
    0x273077e: pop    r14
    0x2730780: ret
    */
    ::xp2::unimplemented(0x2730720);
}

// XP2 pending 0x2730790
GameCore::Game::Climate::Drought & Drought::Assign(GameCore::Game::Climate::Drought && rhs) {
    /* XP2 assembly
    0x2730790: push   r14
    0x2730792: push   rbx
    0x2730793: push   rax
    0x2730794: mov    rbx,rsi
    0x2730797: mov    r14,rdi
    0x273079a: mov    eax,DWORD PTR [rbx]
    0x273079c: mov    DWORD PTR [r14],eax
    0x273079f: mov    eax,DWORD PTR [rbx+0x4]
    0x27307a2: mov    DWORD PTR [r14+0x4],eax
    0x27307a6: mov    eax,DWORD PTR [rbx+0x8]
    0x27307a9: mov    DWORD PTR [r14+0x8],eax
    0x27307ad: mov    eax,DWORD PTR [rbx+0xc]
    0x27307b0: mov    DWORD PTR [r14+0xc],eax
    0x27307b4: mov    eax,DWORD PTR [rbx+0x10]
    0x27307b7: mov    DWORD PTR [r14+0x10],eax
    0x27307bb: lea    rsi,[rbx+0x18]
    0x27307bf: lea    rdi,[r14+0x18]
    0x27307c3: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27307c8: mov    al,BYTE PTR [rbx+0x38]
    0x27307cb: mov    BYTE PTR [r14+0x38],al
    0x27307cf: mov    eax,DWORD PTR [rbx+0x3c]
    0x27307d2: mov    DWORD PTR [r14+0x3c],eax
    0x27307d6: add    rbx,0x40
    0x27307da: lea    rdi,[r14+0x40]
    0x27307de: mov    rsi,rbx
    0x27307e1: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27307e6: mov    rax,r14
    0x27307e9: add    rsp,0x8
    0x27307ed: pop    rbx
    0x27307ee: pop    r14
    0x27307f0: ret
    */
    ::xp2::unimplemented(0x2730790);
}

// XP2 pending 0x27334a0
void Drought::Destruct() {
    /* XP2 assembly
    0x27334a0: push   rbx
    0x27334a1: mov    rbx,rdi
    0x27334a4: lea    rdi,[rbx+0x40]
    0x27334a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27334ad: add    rbx,0x18
    0x27334b1: mov    rdi,rbx
    0x27334b4: pop    rbx
    0x27334b5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x27334a0);
}

// XP2 pending 0x2975140
AutoVariableString Drought::toString() const {
    /* XP2 assembly
    0x2975140: push   rbp
    0x2975141: push   r15
    0x2975143: push   r14
    0x2975145: push   r13
    0x2975147: push   r12
    0x2975149: push   rbx
    0x297514a: push   rax
    0x297514b: mov    rbx,rsi
    0x297514e: mov    r14,rdi
    0x2975151: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2975156: mov    esi,0x100
    0x297515b: mov    rdi,r14
    0x297515e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2975163: mov    r15d,DWORD PTR [rbx]
    0x2975166: mov    r12d,DWORD PTR [rbx+0x4]
    0x297516a: movzx  r13d,BYTE PTR [rbx+0x38]
    0x297516f: mov    ebp,DWORD PTR [rbx+0x3c]
    0x2975172: add    rbx,0x40
    0x2975176: mov    rdi,rbx
    0x2975179: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x297517e: mov    QWORD PTR [rsp],rax
    0x2975182: lea    rsi,[rip+0x5c1f3a]        # 2f370c3 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x883>
    0x2975189: xor    eax,eax
    0x297518b: mov    rdi,r14
    0x297518e: mov    edx,r15d
    0x2975191: mov    ecx,r12d
    0x2975194: mov    r8d,r13d
    0x2975197: mov    r9d,ebp
    0x297519a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297519f: mov    rax,r14
    0x29751a2: add    rsp,0x8
    0x29751a6: pop    rbx
    0x29751a7: pop    r12
    0x29751a9: pop    r13
    0x29751ab: pop    r14
    0x29751ad: pop    r15
    0x29751af: pop    rbp
    0x29751b0: ret
    0x29751b1: mov    rbx,rax
    0x29751b4: mov    rdi,r14
    0x29751b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29751bc: mov    rdi,rbx
    0x29751bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2975140);
}

// Linux XP2 RVA 0x2c87d80
Simulation::Climate::Int DroughtModel::GetNumDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const {
    return ClimateData::GetNumDroughts(type, severity);
}

// Linux XP2 RVA 0x2c87da0
Simulation::Climate::Int DroughtModel::GetNumDroughts() const {
    return ClimateData::GetNumDroughts();
}

// Linux XP2 RVA 0x2c87db0
Simulation::Climate::Int DroughtModel::GetNumActiveDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const {
    return ClimateData::GetNumActiveDroughts(type, severity);
}

// Linux XP2 RVA 0x2c87dc0
Simulation::Climate::Int DroughtModel::GetNumActiveDroughts() const {
    return ClimateData::GetNumActiveDroughts();
}

// Linux XP2 RVA 0x2c87dd0
unsigned int DroughtModel::GetDroughtPlots(const GameCore::DroughtID id, PlotIndexVector& plots) const {
    return ClimateData::GetDroughtPlots(id, plots);
}

// Linux XP2 RVA 0x2cb7490
const Drought* DroughtModel::GetActiveDroughtByIndex(Simulation::Climate::Int index) const {
    return ClimateData::GetActiveDroughtByIndex(index);
}

// Linux XP2 RVA 0x2cb74a0
Simulation::Climate::Int DroughtModel::GetDroughtPlots(const Drought& site, std::vector<Simulation::Climate::Int>& out) const {
    return Weather().GetDroughtPlots(site, out);
}

// Linux XP2 RVA 0x2cb74b0
const Drought* DroughtModel::GetActiveDroughtAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveDroughtAtPlot(plot);
}

// Linux XP2 RVA 0x2cb74c0
Simulation::Climate::Int DroughtModel::GetActiveDroughtIDAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveDroughtIDAtPlot(plot);
}

// XP2 pending 0x2730a40
GameCore::Game::Climate::OneOff & OneOff::Assign(const GameCore::Game::Climate::OneOff & rhs) {
    /* XP2 assembly
    0x2730a40: push   r14
    0x2730a42: push   rbx
    0x2730a43: push   rax
    0x2730a44: mov    rbx,rsi
    0x2730a47: mov    r14,rdi
    0x2730a4a: mov    eax,DWORD PTR [rbx]
    0x2730a4c: mov    DWORD PTR [r14],eax
    0x2730a4f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730a52: mov    DWORD PTR [r14+0x4],eax
    0x2730a56: mov    eax,DWORD PTR [rbx+0x8]
    0x2730a59: mov    DWORD PTR [r14+0x8],eax
    0x2730a5d: lea    rsi,[rbx+0x10]
    0x2730a61: lea    rdi,[r14+0x10]
    0x2730a65: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730a6a: mov    eax,DWORD PTR [rbx+0x30]
    0x2730a6d: mov    DWORD PTR [r14+0x30],eax
    0x2730a71: add    rbx,0x38
    0x2730a75: lea    rdi,[r14+0x38]
    0x2730a79: mov    rsi,rbx
    0x2730a7c: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730a81: mov    rax,r14
    0x2730a84: add    rsp,0x8
    0x2730a88: pop    rbx
    0x2730a89: pop    r14
    0x2730a8b: ret
    */
    ::xp2::unimplemented(0x2730a40);
}

// XP2 pending 0x2731e90
void OneOff::Destruct() {
    /* XP2 assembly
    0x2731e90: push   rbx
    0x2731e91: mov    rbx,rdi
    0x2731e94: lea    rdi,[rbx+0x38]
    0x2731e98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2731e9d: add    rbx,0x10
    0x2731ea1: mov    rdi,rbx
    0x2731ea4: pop    rbx
    0x2731ea5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2731e90);
}

// XP2 pending 0x2732430
GameCore::Game::Climate::OneOff & OneOff::Assign(GameCore::Game::Climate::OneOff && rhs) {
    /* XP2 assembly
    0x2732430: push   r14
    0x2732432: push   rbx
    0x2732433: push   rax
    0x2732434: mov    rbx,rsi
    0x2732437: mov    r14,rdi
    0x273243a: mov    eax,DWORD PTR [rbx]
    0x273243c: mov    DWORD PTR [r14],eax
    0x273243f: mov    eax,DWORD PTR [rbx+0x4]
    0x2732442: mov    DWORD PTR [r14+0x4],eax
    0x2732446: mov    eax,DWORD PTR [rbx+0x8]
    0x2732449: mov    DWORD PTR [r14+0x8],eax
    0x273244d: lea    rsi,[rbx+0x10]
    0x2732451: lea    rdi,[r14+0x10]
    0x2732455: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x273245a: mov    eax,DWORD PTR [rbx+0x30]
    0x273245d: mov    DWORD PTR [r14+0x30],eax
    0x2732461: add    rbx,0x38
    0x2732465: lea    rdi,[r14+0x38]
    0x2732469: mov    rsi,rbx
    0x273246c: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2732471: mov    rax,r14
    0x2732474: add    rsp,0x8
    0x2732478: pop    rbx
    0x2732479: pop    r14
    0x273247b: ret
    */
    ::xp2::unimplemented(0x2732430);
}

// XP2 pending 0x2974680
const char * OneOff::GetName() const {
    /* XP2 assembly
    0x2974680: add    rdi,0x38
    0x2974684: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2974680);
}

// XP2 pending 0x29751d0
AutoVariableString OneOff::toString() const {
    /* XP2 assembly
    0x29751d0: push   rbp
    0x29751d1: push   r15
    0x29751d3: push   r14
    0x29751d5: push   r12
    0x29751d7: push   rbx
    0x29751d8: mov    rbx,rsi
    0x29751db: mov    r14,rdi
    0x29751de: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29751e3: mov    esi,0x100
    0x29751e8: mov    rdi,r14
    0x29751eb: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29751f0: mov    r15d,DWORD PTR [rbx]
    0x29751f3: mov    r12d,DWORD PTR [rbx+0x4]
    0x29751f7: mov    ebp,DWORD PTR [rbx+0x30]
    0x29751fa: add    rbx,0x38
    0x29751fe: mov    rdi,rbx
    0x2975201: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2975206: mov    rbx,rax
    0x2975209: lea    rsi,[rip+0x5c1f01]        # 2f37111 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x8d1>
    0x2975210: xor    eax,eax
    0x2975212: mov    rdi,r14
    0x2975215: mov    edx,r15d
    0x2975218: mov    ecx,r12d
    0x297521b: mov    r8d,ebp
    0x297521e: mov    r9,rbx
    0x2975221: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2975226: mov    rax,r14
    0x2975229: pop    rbx
    0x297522a: pop    r12
    0x297522c: pop    r14
    0x297522e: pop    r15
    0x2975230: pop    rbp
    0x2975231: ret
    0x2975232: mov    rbx,rax
    0x2975235: mov    rdi,r14
    0x2975238: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297523d: mov    rdi,rbx
    0x2975240: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29751d0);
}

// XP2 pending 0x2730510
GameCore::Game::Climate::Storm & Storm::Assign(const GameCore::Game::Climate::Storm & rhs) {
    /* XP2 assembly
    0x2730510: push   r14
    0x2730512: push   rbx
    0x2730513: push   rax
    0x2730514: mov    rbx,rsi
    0x2730517: mov    r14,rdi
    0x273051a: mov    eax,DWORD PTR [rbx]
    0x273051c: mov    DWORD PTR [r14],eax
    0x273051f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730522: mov    DWORD PTR [r14+0x4],eax
    0x2730526: mov    eax,DWORD PTR [rbx+0x8]
    0x2730529: mov    DWORD PTR [r14+0x8],eax
    0x273052d: mov    eax,DWORD PTR [rbx+0xc]
    0x2730530: mov    DWORD PTR [r14+0xc],eax
    0x2730534: mov    eax,DWORD PTR [rbx+0x10]
    0x2730537: mov    DWORD PTR [r14+0x10],eax
    0x273053b: lea    rsi,[rbx+0x18]
    0x273053f: lea    rdi,[r14+0x18]
    0x2730543: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730548: lea    rsi,[rbx+0x38]
    0x273054c: lea    rdi,[r14+0x38]
    0x2730550: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730555: mov    al,BYTE PTR [rbx+0x58]
    0x2730558: mov    BYTE PTR [r14+0x58],al
    0x273055c: mov    eax,DWORD PTR [rbx+0x5c]
    0x273055f: mov    DWORD PTR [r14+0x5c],eax
    0x2730563: add    rbx,0x60
    0x2730567: lea    rdi,[r14+0x60]
    0x273056b: mov    rsi,rbx
    0x273056e: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730573: mov    rax,r14
    0x2730576: add    rsp,0x8
    0x273057a: pop    rbx
    0x273057b: pop    r14
    0x273057d: ret
    */
    ::xp2::unimplemented(0x2730510);
}

// XP2 pending 0x2730580
GameCore::Game::Climate::Storm & Storm::Assign(GameCore::Game::Climate::Storm && rhs) {
    /* XP2 assembly
    0x2730580: push   r14
    0x2730582: push   rbx
    0x2730583: push   rax
    0x2730584: mov    rbx,rsi
    0x2730587: mov    r14,rdi
    0x273058a: mov    eax,DWORD PTR [rbx]
    0x273058c: mov    DWORD PTR [r14],eax
    0x273058f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730592: mov    DWORD PTR [r14+0x4],eax
    0x2730596: mov    eax,DWORD PTR [rbx+0x8]
    0x2730599: mov    DWORD PTR [r14+0x8],eax
    0x273059d: mov    eax,DWORD PTR [rbx+0xc]
    0x27305a0: mov    DWORD PTR [r14+0xc],eax
    0x27305a4: mov    eax,DWORD PTR [rbx+0x10]
    0x27305a7: mov    DWORD PTR [r14+0x10],eax
    0x27305ab: lea    rsi,[rbx+0x18]
    0x27305af: lea    rdi,[r14+0x18]
    0x27305b3: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27305b8: lea    rsi,[rbx+0x38]
    0x27305bc: lea    rdi,[r14+0x38]
    0x27305c0: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27305c5: mov    al,BYTE PTR [rbx+0x58]
    0x27305c8: mov    BYTE PTR [r14+0x58],al
    0x27305cc: mov    eax,DWORD PTR [rbx+0x5c]
    0x27305cf: mov    DWORD PTR [r14+0x5c],eax
    0x27305d3: add    rbx,0x60
    0x27305d7: lea    rdi,[r14+0x60]
    0x27305db: mov    rsi,rbx
    0x27305de: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27305e3: mov    rax,r14
    0x27305e6: add    rsp,0x8
    0x27305ea: pop    rbx
    0x27305eb: pop    r14
    0x27305ed: ret
    */
    ::xp2::unimplemented(0x2730580);
}

// XP2 pending 0x2734ab0
void Storm::Destruct() {
    /* XP2 assembly
    0x2734ab0: push   rbx
    0x2734ab1: mov    rbx,rdi
    0x2734ab4: lea    rdi,[rbx+0x60]
    0x2734ab8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2734abd: lea    rdi,[rbx+0x38]
    0x2734ac1: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2734ac6: add    rbx,0x18
    0x2734aca: mov    rdi,rbx
    0x2734acd: pop    rbx
    0x2734ace: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2734ab0);
}

// XP2 pending 0x29750b0
AutoVariableString Storm::toString() const {
    /* XP2 assembly
    0x29750b0: push   rbp
    0x29750b1: push   r15
    0x29750b3: push   r14
    0x29750b5: push   r13
    0x29750b7: push   r12
    0x29750b9: push   rbx
    0x29750ba: push   rax
    0x29750bb: mov    rbx,rsi
    0x29750be: mov    r14,rdi
    0x29750c1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29750c6: mov    esi,0x100
    0x29750cb: mov    rdi,r14
    0x29750ce: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29750d3: mov    r15d,DWORD PTR [rbx]
    0x29750d6: mov    r12d,DWORD PTR [rbx+0x4]
    0x29750da: movzx  r13d,BYTE PTR [rbx+0x58]
    0x29750df: mov    ebp,DWORD PTR [rbx+0x5c]
    0x29750e2: add    rbx,0x60
    0x29750e6: mov    rdi,rbx
    0x29750e9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29750ee: mov    QWORD PTR [rsp],rax
    0x29750f2: lea    rsi,[rip+0x5c1f7e]        # 2f37077 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x837>
    0x29750f9: xor    eax,eax
    0x29750fb: mov    rdi,r14
    0x29750fe: mov    edx,r15d
    0x2975101: mov    ecx,r12d
    0x2975104: mov    r8d,r13d
    0x2975107: mov    r9d,ebp
    0x297510a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297510f: mov    rax,r14
    0x2975112: add    rsp,0x8
    0x2975116: pop    rbx
    0x2975117: pop    r12
    0x2975119: pop    r13
    0x297511b: pop    r14
    0x297511d: pop    r15
    0x297511f: pop    rbp
    0x2975120: ret
    0x2975121: mov    rbx,rax
    0x2975124: mov    rdi,r14
    0x2975127: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297512c: mov    rdi,rbx
    0x297512f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29750b0);
}

// Linux XP2 RVA 0x2c87c70
int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumStorms(int(eEvent), int(eSeverity));
}

// Linux XP2 RVA 0x2c87c90
Simulation::Climate::Int StormModel::GetNumStorms() const {
    return ClimateData::GetNumStorms();
}

// Linux XP2 RVA 0x2c87ca0
int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    return ClimateData::GetNumActiveStorms(int(eEvent), int(eSeverity));
}

// Linux XP2 RVA 0x2c87cb0
Simulation::Climate::Int StormModel::GetNumActiveStorms() const {
    return ClimateData::GetNumActiveStorms();
}

// Linux XP2 RVA 0x2c87cc0
Simulation::Climate::Int StormModel::GetActiveStormTypeAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveStormTypeAtPlot(plot);
}

// Linux XP2 RVA 0x2c87cd0
Simulation::Climate::Int StormModel::GetActiveStormIDAtPlot(Simulation::Climate::Int plot) const {
    return Weather().GetActiveStormIDAtPlot(plot);
}

// Linux XP2 RVA 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    return ClimateData::GetNextActiveStorm(kID);
}

// Linux XP2 RVA 0x2c87d40
bool StormModel::IsStormRevealed(Simulation::Climate::Int id, Simulation::Climate::Int player) const {
    return Weather().IsStormRevealed(id, player);
}

// Linux XP2 RVA 0x2cb7480
const Storm* StormModel::GetActiveStormByIndex(Simulation::Climate::Int index) const {
    return ClimateData::GetActiveStormByIndex(index);
}

// Linux XP2 RVA 0x2cb74e0
const Storm* StormModel::GetStormByIndex(Simulation::Climate::Int index) const {
    return ClimateData::GetStormByIndex(index);
}

Storm::Storm(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start,
        Simulation::Weather::Id current, Simulation::Weather::Id wind, Simulation::Weather::Id strength,
        std::vector<Simulation::Weather::Id> path, std::vector<Simulation::Weather::Id> hits, std::string label, bool live)
    : type(kind), start_turn(turn), start_plot(start), current_plot(current), direction(wind),
      severity(strength), endpoints(std::move(path)), affected(std::move(hits)),
      name(std::move(label)), active(live) {}

Drought::Drought(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start,
        Simulation::Weather::Id end, Simulation::Weather::Id current, Simulation::Weather::Id strength,
        std::vector<Simulation::Weather::Id> tiles, std::string label, bool live,
        std::optional<std::size_t> index)
    : type(kind), start_turn(turn), start_plot(start), end_turn(end), current_plot(current),
      severity(strength), plots(std::move(tiles)), name(std::move(label)), active(live),
      yield_index(index) {}

// Linux XP2 RVA 0x2974030
bool Drought::IsActive() const { return active; }

// Linux XP2 RVA 0x2974c30
Simulation::Weather::Id Drought::GetCurrentPlot() const { return current_plot; }

// Linux XP2 RVA 0x2974c50
Simulation::Weather::Id Drought::GetEndTurn() const { return end_turn; }

OneOff::OneOff(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start,
        Simulation::Weather::Id strength, std::vector<Simulation::Weather::Id> tiles, std::string label)
    : type(kind), start_turn(turn), start_plot(start), severity(strength),
      plots(std::move(tiles)), name(std::move(label)) {}

// Linux XP2 RVA 0x2974dc0
Simulation::Weather::Id OneOff::GetType() const { return type; }

// Linux XP2 RVA 0x29740e0
const std::vector<Simulation::Weather::Id>& OneOff::GetPlots() const { return plots; }

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {

const Storm* Context::GetStormByID(GameCore::StormID id) const { return events.climate.GetValues().GetStormByID(id); }

const Drought* Context::GetDroughtByID(Id id) const { return events.climate.GetValues().GetDroughtByID(id); }

const OneOff* Context::GetOneOffByID(Id id) const { return events.climate.GetValues().GetOneOffByID(id); }

const Storm* Context::GetStormByIndex(Id index) const { return events.climate.GetValues().GetStormByIndex(index); }

const Drought* Context::GetDroughtByIndex(Id index) const { return events.climate.GetValues().GetDroughtByIndex(index); }

const OneOff* Context::GetOneOffByIndex(Id index) const { return events.climate.GetValues().GetOneOffByIndex(index); }

const Storm* Context::GetActiveStormByIndex(Id index) const { return events.climate.GetValues().GetActiveStormByIndex(index); }

const Drought* Context::GetActiveDroughtByIndex(Id index) const { return events.climate.GetValues().GetActiveDroughtByIndex(index); }

Id Context::GetNumStorms() const { return events.climate.GetValues().GetNumStorms(); }

Id Context::GetNumStorms(Id type, Id severity) const { return events.climate.GetValues().GetNumStorms(type, severity); }

Id Context::GetNumDroughts() const { return events.climate.GetValues().GetNumDroughts(); }

Id Context::GetNumDroughts(Id type, Id severity) const { return events.climate.GetValues().GetNumDroughts(type, severity); }

Id Context::GetNumActiveStorms() const { return events.climate.GetValues().GetNumActiveStorms(); }

Id Context::GetNumActiveStorms(Id type, Id severity) const { return events.climate.GetValues().GetNumActiveStorms(type, severity); }

Id Context::GetNumActiveDroughts() const { return events.climate.GetValues().GetNumActiveDroughts(); }

Id Context::GetNumActiveDroughts(Id type, Id severity) const { return events.climate.GetValues().GetNumActiveDroughts(type, severity); }

GameCore::StormID Context::GetFirstActiveStorm() const { return events.climate.GetValues().GetFirstActiveStorm(); }

GameCore::StormID Context::GetNextActiveStorm(GameCore::StormID id) const { return events.climate.GetValues().GetNextActiveStorm(id); }

Id Context::GetFirstActiveDrought() const { return events.climate.GetValues().GetFirstActiveDrought(); }

Id Context::GetNextActiveDrought(Id id) const { return events.climate.GetValues().GetNextActiveDrought(id); }

bool Context::IsDroughtActive(Id id) const { return events.climate.GetValues().IsDroughtActive(id); }

bool Context::HaveActiveStorm() const { return events.climate.GetValues().HaveActiveStorm(); }

bool Context::HaveActiveDrought() const { return events.climate.GetValues().HaveActiveDrought(); }

// Linux XP2 RVA 0x29712d0
bool Context::IsTerrainValid(const Simulation::World::PossibleEvent& event, Simulation::Weather::Id terrain) const {
    return IsTerrainValid(event.type, terrain);
}

// Linux XP2 RVA 0x29718e0
bool Context::IsFeatureValid(Simulation::World::PossibleEvent& event, Simulation::Weather::Id feature) const {
    return IsFeatureValid(event.type, feature);
}

} // namespace Simulation::Weather
