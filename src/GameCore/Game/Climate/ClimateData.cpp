#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace c6::weather {
namespace {

using namespace random_events::detail;
using random_events::Definition;
using random_events::DamageByPlayer;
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
Id previous_distance(const Map& map, const std::vector<T>& sites, Id plot) {
    Id best = std::numeric_limits<Id>::max();
    for (const auto& site : sites) {
        const auto last = site.GetTurnEndPlot();
        if (last >= 0) best = std::min(best, map.GetPlotDistance(plot, last));
    }
    return best;
}

template<class Score>
Id choose_start(const Map& map, Score score, Random& gameplay) {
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

// Linux XP2 RVA 0x2973f90
Id Storm::GetTurnEndPlot() const {
    return endpoints.empty() ? -1 : endpoints.back();
}

// Linux XP2 RVA 0x2974040
Id Drought::GetTurnEndPlot() const {
    return plots.empty() ? -1 : plots.back();
}

// Linux XP2 RVA 0x2969400
const Storm* Manager::GetStormByID(GameCore::StormID id) const {
    return id.GetID() < storms.size() ? &storms[id.GetID()] : nullptr;
}

// Linux XP2 RVA 0x29699b0
const Storm* Manager::GetStormByIndex(Id index) const {
    return in_range(storms, index) ? &storms[index] : nullptr;
}

// Linux XP2 RVA 0x2969f70
const Drought* Manager::GetDroughtByID(Id id) const {
    return static_cast<Hash>(id) < droughts.size() ? &droughts[id] : nullptr;
}

// Linux XP2 RVA 0x296a380
const Drought* Manager::GetDroughtByIndex(Id index) const {
    return in_range(droughts, index) ? &droughts[index] : nullptr;
}

// Linux XP2 RVA 0x296a7c0
const OneOff* Manager::GetOneOffByID(Id id) const {
    return static_cast<Hash>(id) < one_offs.size() ? &one_offs[id] : nullptr;
}

// Linux XP2 RVA 0x296a780
const OneOff* Manager::GetOneOffByIndex(Id index) const {
    return in_range(one_offs, index) ? &one_offs[index] : nullptr;
}

// Linux XP2 RVA 0x29699f0
const Storm* Manager::GetActiveStormByIndex(Id index) const {
    return in_range(active_storms, index) ? GetStormByID(active_storms[index]) : nullptr;
}

// Linux XP2 RVA 0x29698e0
Id Manager::GetNumStorms() const {
    return static_cast<Id>(storms.size());
}

// Linux XP2 RVA 0x2969880
Id Manager::GetNumStorms(Id type, Id severity) const {
    return count_sites(storms, type, severity);
}

// Linux XP2 RVA 0x29699a0
Id Manager::GetNumActiveStorms() const {
    return static_cast<Id>(active_storms.size());
}

// Linux XP2 RVA 0x29698f0
Id Manager::GetNumActiveStorms(Id type, Id severity) const {
    return count_active(active_storms, type, severity, [this](GameCore::StormID id) { return GetStormByID(id); });
}

// Linux XP2 RVA 0x2969210
GameCore::StormID Manager::GetFirstActiveStorm() const {
    return HaveActiveStorm() ? active_storms.front() : GameCore::StormID{};
}

// Linux XP2 RVA 0x2969260
GameCore::StormID Manager::GetNextActiveStorm(GameCore::StormID id) const {
    return next_id(active_storms, id, GameCore::StormID{});
}

// Linux XP2 RVA 0x296a3c0
const Drought* Manager::GetActiveDroughtByIndex(Id index) const {
    return in_range(active_droughts, index) ? GetDroughtByID(active_droughts[index]) : nullptr;
}

// Linux XP2 RVA 0x296a2b0
Id Manager::GetNumDroughts() const {
    return static_cast<Id>(droughts.size());
}

// Linux XP2 RVA 0x296a250
Id Manager::GetNumDroughts(Id type, Id severity) const {
    return count_sites(droughts, type, severity);
}

// Linux XP2 RVA 0x296a370
Id Manager::GetNumActiveDroughts() const {
    return static_cast<Id>(active_droughts.size());
}

// Linux XP2 RVA 0x296a2c0
Id Manager::GetNumActiveDroughts(Id type, Id severity) const {
    return count_active(active_droughts, type, severity, [this](Id id) { return GetDroughtByID(id); });
}

// Linux XP2 RVA 0x2969d70
Id Manager::GetFirstActiveDrought() const {
    return HaveActiveDrought() ? active_droughts.front() : -1;
}

// Linux XP2 RVA 0x2969dc0
Id Manager::GetNextActiveDrought(Id id) const {
    return next_id(active_droughts, id, -1);
}

// Linux XP2 RVA 0x296a4f0
bool Manager::IsDroughtActive(Id id) const {
    const auto* site = GetDroughtByID(id);
    return site && site->IsActive();
}

// Linux XP2 RVA 0x29691f0
bool Manager::HaveActiveStorm() const {
    return !active_storms.empty();
}

// Linux XP2 RVA 0x2969d50
bool Manager::HaveActiveDrought() const {
    return !active_droughts.empty();
}

// Linux XP2 RVA 0x2969450
Plots Manager::GetStormPlots(const Storm& site) const {
    Plots plots;
    if (!site.active || site.current_plot < 0) return plots;
    const auto& grid = map_rules(events).map;
    const auto center = grid.GetPlotXY(site.current_plot);
    plots.push_back(site.current_plot);
    const auto* row = find_event(events, site.type);
    if (!row) return plots;
    if (row->hexes == 19) {
        // The center is visited a second time in the axial scan.
        for (Id q = -2; q <= 2; ++q) {
            for (Id r = -2; r <= 2; ++r) {
                if (auto* p = grid.GetPlotFromDeltaWithRangeCheck(center, q, r, 2))
                    plots.push_back(p->index);
            }
        }
    } else if (row->hexes == 3 || row->hexes == 7) {
        for (Id dir = 0; dir < 6; dir += row->hexes == 3 ? 5 : 1) {
            if (auto* p = grid.GetAdjacentPlot(center, dir)) plots.push_back(p->index);
        }
    }
    return plots;
}

// Linux XP2 RVA 0x2969ad0
Id Manager::GetStormPlots(GameCore::StormID id, Plots& out) const {
    const auto* site = GetStormByID(id);
    if (site) out = GetStormPlots(*site);
    else out.clear();
    return static_cast<Id>(out.size());
}

// Linux XP2 RVA 0x2969fc0
Id Manager::GetDroughtPlots(const Drought& site, Plots& out) const {
    out.clear();
    out = site.plots;
    return static_cast<Id>(out.size());
}

// Linux XP2 RVA 0x296a4a0
Id Manager::GetDroughtPlots(Id id, Plots& out) const {
    if (const auto* site = GetDroughtByID(id)) return GetDroughtPlots(*site, out);
    out.clear();
    return 0;
}

// Linux XP2 RVA 0x296a860
Id Manager::GetOneOffPlots(const OneOff& site, Plots& out) const {
    out.clear();
    out = site.GetPlots();
    return static_cast<Id>(out.size());
}

// Linux XP2 RVA 0x296a810
Id Manager::GetOneOffPlots(Id id, Plots& out) const {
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

Match<Storm> storm_at(const Manager& weather, Id plot) {
    for (const auto& id : weather.active_storms) {
        const auto* site = weather.GetStormByID(id);
        if (site && contains(weather.GetStormPlots(*site), plot)) return {site, static_cast<Id>(id.GetID())};
    }
    return {};
}

Match<Drought> drought_at(const Manager& weather, Id plot) {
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

// Linux XP2 RVA 0x2969640
const Storm* Manager::GetActiveStormAtPlot(Id plot) const {
    return storm_at(*this, plot).site;
}

// Linux XP2 RVA 0x2969760
Id Manager::GetActiveStormIDAtPlot(Id plot) const {
    return storm_at(*this, plot).id;
}

// Linux XP2 RVA 0x29692e0
Id Manager::GetActiveStormTypeAtPlot(Id plot) const {
    const auto* site = storm_at(*this, plot).site;
    return site ? site->type : -1;
}

// Linux XP2 RVA 0x2969ff0
const Drought* Manager::GetActiveDroughtAtPlot(Id plot) const {
    return drought_at(*this, plot).site;
}

// Linux XP2 RVA 0x296a120
Id Manager::GetActiveDroughtIDAtPlot(Id plot) const {
    return drought_at(*this, plot).id;
}

// Linux XP2 RVA 0x2969e40
Id Manager::GetActiveDroughtTypeAtPlot(Id plot) const {
    const auto* site = drought_at(*this, plot).site;
    return site ? site->type : -1;
}

// Linux XP2 RVA 0x2969a50
Id Manager::GetPreviousStormDistanceFromPlot(Id plot) const {
    return previous_distance(map_rules(events).map, storms, plot);
}

// Linux XP2 RVA 0x296a420
Id Manager::GetPreviousDroughtDistanceFromPlot(Id plot) const {
    return previous_distance(map_rules(events).map, droughts, plot);
}

// Linux XP2 RVA 0x2969b20
bool Manager::IsStormRevealed(const Storm& site, Id player) const {
    for (Id plot : GetStormPlots(site)) {
        if (effects.revealed && effects.revealed(player, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x296a530
bool Manager::IsDroughtRevealed(const Drought& site, Id player) const {
    if (!site.active) return false;
    for (Id plot : site.plots) {
        if (effects.revealed && effects.revealed(player, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2969cb0
bool Manager::HasHexSufferedStorm(Id plot) const {
    for (const auto& site : storms) {
        if (contains(site.affected, plot)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x296aad0
void Manager::SetStormInactive(GameCore::StormID id) {
    if (auto* site = events.climate.EditStormByID(id)) site->active = false;
    erase_first(active_storms, id);
}

// Linux XP2 RVA 0x296acb0
void Manager::SetDroughtInactive(Id id) {
    if (auto* site = events.climate.EditDroughtByID(id)) {
        site->active = false;
        if (site->yield_index)
            map_rules(events).climate.droughts.at(*site->yield_index).value().active = false;
    }
    erase_first(active_droughts, id);
}

// Linux XP2 RVA 0x296add0
void Manager::SetOneOffInactive(Id id) {
    if (events.climate.EditOneOffByID(id)) erase_first(active_one_offs, id);
}

// Linux XP2 RVA 0x296d790
bool Manager::IsTerrainValid(Id type, Id terrain) const {
    const auto* row = find_event(events, type);
    return row && matches(row->terrains, terrain);
}

// Linux XP2 RVA 0x29718f0
bool Manager::IsFeatureValid(Id type, Id feature) const {
    const auto* row = find_event(events, type);
    return row && matches(row->features, feature);
}

// Linux XP2 RVA 0x296ece0
bool Manager::IsValidDroughtTile(Id type, Id plot) const {
    const auto& tile = map_rules(events).plots.at(plot);
    return tile.feature == -1 && !tile.river && !coastal_land.contains(plot) &&
           IsTerrainValid(type, tile.terrain) && !climate::StormModel{*this}.HasHexSufferedStorm(plot);
}

// Linux XP2 RVA 0x296f7c0
bool Manager::IsValidOneOffTile(Id type, Id plot) const {
    const auto* row = find_event(events, type);
    if (!row) return false;
    const auto& map = map_rules(events);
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
void InnerDisk::operator()(const Map::Plot* tile) const {
    const bool accepted = valid(tile->index);
    eligible.push_back(accepted);
    if (accepted) plots.push_back(tile->index);
}

// Linux XP2 RVA 0x2973370
void OuterRing::operator()(const Map::Plot* tile) const {
    eligible.push_back(valid(tile->index));
    plots.push_back(tile->index);
}

// Linux XP2 RVA 0x29713c0
bool Manager::FindRequiredTilesAroundPlot(Id plot, Hash count, const std::function<bool(Id)>& valid,
                                          Plots& out) const {
    out.clear();
    if (!valid(plot) || !count) return false;
    if (count == 1) {
        out.push_back(plot);
        return true;
    }
    const auto& grid = map_rules(events).map;
    const auto [x, y] = grid.GetPlotXY(plot);
    const auto radius = static_cast<Hash>(std::floor(std::sqrt(12.0f * count - 3.0f) / 6.0f + 0.5f));
    const auto inner = 3u * radius * (radius - 1) + 1;
    std::vector<bool> eligible;
    grid.IterateNeighbors(x, y, radius - 1, InnerDisk{eligible, out, valid});
    if (eligible.size() != inner || out.size() != inner) {
        out.clear();
        return false;
    }
    if (count == inner) return true;

    const auto need = count - inner;
    Plots ring, run, prefix;
    eligible.clear();
    grid.IterateRingClockwise(x, y, radius, OuterRing{eligible, ring, valid});
    if (ring.size() == 6u * radius) {
        for (std::size_t i = 0; i < ring.size(); ++i) {
            const Id index = ring[i];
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
Id Manager::ScoreStormPlot(Id type, Id plot, Id count, Id spacing) const {
    Plots found;
    if (!FindRequiredTilesAroundPlot(plot, count, StormCandidate{*this, type}, found)) return 0;
    const auto base = add(spacing, 1);
    if (base <= 0) return base;
    const auto distance = climate::StormModel{*this}.GetPreviousStormDistanceFromPlot(plot);
    return add(std::min(spacing, distance), 1);
}

// Linux XP2 RVA 0x2972030
Id Manager::ScoreDroughtPlot(Id type, Id plot, Id count, Id spacing) const {
    Plots found;
    if (!FindRequiredTilesAroundPlot(plot, count, DroughtCandidate{*this, type}, found)) return 0;
    const auto base = add(spacing, 1);
    if (base <= 0) return base;
    const auto distance = climate::DroughtModel{*this}.GetPreviousDroughtDistanceFromPlot(plot);
    return add(std::min(spacing, distance), 1);
}

// Linux XP2 RVA 0x2972170
Id Manager::ScoreOneOffPlot(Id type, Id plot, Id count) const {
    Plots found;
    return FindRequiredTilesAroundPlot(plot, count, OneOffCandidate{*this, type}, found);
}

// Linux XP2 RVA 0x296f010
Plots Manager::ComputeDroughtPlots(const Drought& site) const {
    Plots found;
    const auto* row = find_event(events, site.type);
    if (row && map_rules(events).map.GetPlot(site.GetCurrentPlot())) {
        FindRequiredTilesAroundPlot(site.GetCurrentPlot(), row->hexes,
                                    DroughtFootprint{*this, site}, found);
    }
    return found;
}

// Linux XP2 RVA 0x296f9c0
Plots Manager::ComputeOneOffPlots(const OneOff& site, Id plot) const {
    Plots found;
    const auto& grid = map_rules(events).map;
    const auto* row = find_event(events, site.type);
    if (!row) return found;
    if (row->global) {
        found.resize(grid.GetPlotCount());
        std::iota(found.begin(), found.end(), 0);
    } else if (grid.GetPlot(plot)) {
        FindRequiredTilesAroundPlot(plot, row->hexes, OneOffFootprint{*this, site}, found);
    }
    return found;
}

// Linux XP2 RVA 0x296d840
Id Manager::ChooseStormStartPlot(Id type, Random& gameplay) const {
    const auto* row = find_event(events, type);
    if (!row) return -1;
    const auto count = row->hexes >= 19 ? 2 : Id(row->hexes > 2);
    return choose_start(map_rules(events).map, [&](Id p) {
        return ScoreStormPlot(type, p, count, row->spacing);
    }, gameplay);
}

// Linux XP2 RVA 0x296ed60
Id Manager::ChooseDroughtStartPlot(Id type, Random& gameplay) const {
    const auto* row = find_event(events, type);
    if (!row) return -1;
    return choose_start(map_rules(events).map, [&](Id p) {
        return ScoreDroughtPlot(type, p, row->hexes, row->spacing);
    }, gameplay);
}

// Linux XP2 RVA 0x296f860
Id Manager::ChooseOneOffStartPlot(Id type, Random& gameplay) const {
    const auto* row = find_event(events, type);
    if (!row) return -1;
    if (row->global) return 0;
    return choose_start(map_rules(events).map, [&](Id p) {
        return ScoreOneOffPlot(type, p, row->hexes);
    }, gameplay);
}

// Linux XP2 RVA 0x2a44760
Id Manager::GetPlotLatitude(Id plot) const {
    const auto& grid = map_rules(events).map;
    const auto point = grid.GetPlotXY(plot);
    const auto width = grid.GetPlotIndex(0, 1);
    const Id size = vertical_wrap_only ? width : static_cast<Id>(grid.GetPlotCount()) / width;
    const auto percent = multiply(vertical_wrap_only ? point.x : point.y, 100) / size;
    return add(bottom_latitude, multiply(subtract(top_latitude, bottom_latitude), percent) / 100);
}

// Linux XP2 RVA 0x296d9a0
Id Manager::GetStormDirection(Id plot, Random& gameplay) const {
    const Id latitude = GetPlotLatitude(plot);
    world::EventChoices choices;
    for (const auto& wind : winds) {
        if (latitude >= wind.minimum_latitude && latitude <= wind.maximum_latitude)
            choices.weights.push_back({wind.direction, wind.weight});
    }
    return choices.weights.empty() ? -1 : choices.ChooseByWeight(gameplay);
}

// Linux XP2 RVA 0x29710f0
Id Manager::GetNextStormPlot(Id type, Id plot, Id& movement, Random& gameplay) const {
    const auto& map = map_rules(events);
    const Id latitude = GetPlotLatitude(plot);
    world::EventChoices choices;
    for (const auto& wind : winds) {
        if (latitude < wind.minimum_latitude || latitude > wind.maximum_latitude) continue;
        const auto* p = map.map.GetAdjacentPlot(map.map.GetPlotXY(plot), wind.direction);
        if (p) choices.weights.push_back({p->index, wind.weight});
    }
    if (choices.weights.empty()) return -1;
    const auto next = choices.ChooseByWeight(gameplay);
    const Id cost = IsTerrainValid(type, map.plots.at(next).terrain) ? 1 : 2;
    if (movement < cost) return -1;
    movement -= cost;
    return next;
}

namespace {

const plot_yield::CityState* closest(const plot_yield::Rules& map, const Plots& players, Id plot) {
    Id best = std::numeric_limits<Id>::max();
    const plot_yield::CityState* chosen = nullptr;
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

// Linux XP2 RVA 0x2971a50
Id Manager::GetStormNearestPlayer(Id plot) const {
    const auto& map = map_rules(events);
    const Id owner = map.plots.at(plot).owner;
    if (owner != -1 && (contains(alive_majors, owner) || contains(events.climate.ever_alive_majors, owner)))
        return owner;
    if (auto* city = closest(map, alive_majors, plot)) return city->key.owner;
    Id best = std::numeric_limits<Id>::max(), chosen = -1;
    for (Id player : alive_majors) {
        const auto it = starts.find(player);
        if (it == starts.end()) continue;
        const Id distance = map.map.GetPlotDistance(plot, it->second);
        if (distance < best) {
            best = distance;
            chosen = player;
        }
    }
    return chosen;
}

// Linux XP2 RVA 0x296daf0
std::string Manager::GetStormName(Id plot, Random& gameplay) const {
    const Id player = GetStormNearestPlayer(plot);
    if (player == -1) return {};
    if (!effects.citizen_name) throw std::logic_error("missing citizen name manager");
    return effects.citizen_name(player, gameplay);
}

// Linux XP2 RVA 0x296eea0
std::string Manager::GetDroughtName(Id plot) const {
    const auto* city = closest(map_rules(events), events.alive_players, plot);
    const auto& names = city ? city_names : continent_names;
    const auto it = names.find(city ? city->center : plot);
    return it == names.end() ? std::string{} : it->second;
}

// Linux XP2 RVA 0x296fae0
std::string Manager::GetOneOffName(Id plot) const {
    return GetDroughtName(plot);
}

namespace {

bool in_window(Id elapsed, const auto& rule) {
    return (!rule.min_turn || elapsed >= *rule.min_turn) &&
           (!rule.max_turn || elapsed <= *rule.max_turn);
}

void damage_tile(random_events::Manager& events, const Definition& row, Id plot, Id elapsed,
                 Id scale, DamageByPlayer& damage, Random& gameplay) {
    for (const auto& rule : row.damage) {
        if (!in_window(elapsed, rule)) continue;
        Id chance = rule.percentage;
        if (row.effect_operator != random_events::drought) {
            if (row.effect_operator == random_events::storm) chance = multiply(chance, scale) / 100;
            if (rule.coastal_lowland_percentage && events.climate.GetCoastalLowlandType(plot) != -1)
                chance = *rule.coastal_lowland_percentage;
        }
        roll_damage(events, rule.index, chance, plot, damage, gameplay);
    }
}

} // namespace

// Linux XP2 RVA 0x296db70
void Manager::ApplyStormEffects(Storm& site, Id scale, Id turn, Damage& total,
                                Id& fertility, Random& gameplay) {
    const auto* row = find_event(events, site.type);
    if (!row) return;
    const auto& map = map_rules(events);
    DamageByPlayer damage;
    for (Id plot : climate::StormModel{*this}.GetStormPlots(site)) {
        if (contains(site.affected, plot)) continue;
        damage_tile(events, *row, plot, subtract(turn, site.start_turn), scale, damage, gameplay);
        const auto& tile = map.plots.at(plot);
        if (!tile.IsWater(map.defs) && !tile.impassable) {
            if (!events.climate.HaltStormFertility()) {
                for (const auto& rule : row->yields) {
                    if (rule.yield == -1 || gameplay.Get(100) >= multiply(rule.percentage, scale) / 100)
                        continue;
                    events.AddPlotYield(plot, rule.yield, rule.amount);
                    fertility = add(fertility, 1);
                    damage.AdjustFertility(tile.owner, 1);
                }
            } else if (events.climate.GetFertilityRemovalChance() > 0) {
                fertility = subtract(fertility, events.DropAllYields(plot,
                    events.climate.GetFertilityRemovalChance(), gameplay));
            }
        }
        site.affected.push_back(plot);
    }
    finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296f0e0
void Manager::ApplyDroughtEffects(const Drought& site, Id turn, Damage& total,
                                  Id& fertility, Random& gameplay) {
    const auto* row = find_event(events, site.type);
    if (!row) return;
    DamageByPlayer damage;
    for (Id plot : site.plots) {
        damage_tile(events, *row, plot, subtract(turn, site.start_turn), 100, damage, gameplay);
        if (events.climate.GetFertilityRemovalChance() > 0)
            fertility = subtract(fertility, events.DropAllYields(plot,
                events.climate.GetFertilityRemovalChance(), gameplay));
    }
    finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296faf0
void Manager::ApplyOneOffEffects(const OneOff& site, Id turn, Damage& total,
                                 Id& fertility, Random& gameplay) {
    const auto* row = find_event(events, site.type);
    if (!row || site.GetPlots().empty()) return;
    auto& map = map_rules(events);
    DamageByPlayer damage;
    const Id elapsed = subtract(turn, site.start_turn);
    for (Id plot : site.GetPlots()) {
        auto& tile = map.plots.at(plot);
        if (!tile.IsWater(map.defs) && !tile.impassable) {
            for (const auto& rule : row->yields) {
                if ((rule.turn && *rule.turn != elapsed) || rule.yield == -1) continue;
                // Unlike the storm roll, the one-off yield accepts equality.
                if (gameplay.Get(100) > rule.percentage) continue;
                if (rule.replace_feature) {
                    if (rule.feature == -1 || (tile.feature != -1 &&
                        (!in_range(map.defs.features, tile.feature) ||
                         nonreplaceable_features.contains(tile.feature)))) continue;
                    tile.feature = static_cast<std::int16_t>(rule.feature);
                    if (events.effects.feature_changed) events.effects.feature_changed(plot, rule.feature);
                }
                events.AddPlotYield(plot, rule.yield, rule.amount);
                fertility = add(fertility, 1);
            }
        }
        damage_tile(events, *row, plot, elapsed, 100, damage, gameplay);
        for (Id improvement : row->improvements) {
            if (improvement == -1) continue;
            tile.improvement = static_cast<std::int16_t>(improvement);
            if (effects.improvement_changed) effects.improvement_changed(plot, improvement);
            fertility = add(fertility, 1);
            break;
        }
    }
    finish_damage(events, site.type, damage, total);
}

// Linux XP2 RVA 0x296e330
void Manager::SendNotification(const Storm& site, Id turn, Damage damage, Id fertility) const {
    const auto* row = find_event(events, site.type);
    const Id plot = site.GetTurnEndPlot();
    if (!row || plot < 0) return;
    const auto elapsed = subtract(turn, site.start_turn);
    const Hash hash = elapsed == 0 ? 0xe90d955a :
                      add(elapsed, 1) < row->duration ? 0x64ef5109 : 0x2e409db0;
    const Notice notice{hash, site.type, plot, damage, fertility, site.name, site.direction,
                        subtract(row->duration, add(elapsed, 1))};
    for (Id player : alive_majors) {
        if (climate::StormModel{*this}.IsStormRevealed(site, player) && effects.notify)
            effects.notify(player, notice);
    }
}

// Linux XP2 RVA 0x296f3c0
void Manager::SendNotification(const Drought& site, Id turn, Damage damage, Id fertility) const {
    const Id plot = site.GetTurnEndPlot();
    if (plot < 0 || !find_event(events, site.type)) return;
    const Notice notice{0xaaebfd2a, site.type, plot, damage, fertility, site.name, -1,
                        subtract(site.GetEndTurn(), turn)};
    for (Id player : alive_majors) {
        if (climate::DroughtModel{*this}.IsDroughtRevealed(site, player) && effects.notify)
            effects.notify(player, notice);
    }
}

// Linux XP2 RVA 0x2970410
void Manager::SendNotification(const OneOff& site, Id turn, Damage damage, Id fertility) {
    if (site.plots.empty() || site.plots.front() < 0 || !find_event(events, site.type)) return;
    const auto& grid = map_rules(events).map;
    const Id plot = site.plots.front();
    const auto elapsed = subtract(turn, site.start_turn);
    for (Id i = 0; i < std::ssize(notices); ++i) {
        const auto& rule = notices[i];
        if (rule.event != site.type || !in_window(elapsed, rule)) continue;
        Pending* target = nullptr;
        for (auto& entry : pending) {
            if (entry.rule == i && grid.GetPlot(plot) && grid.GetPlot(entry.plot) &&
                grid.GetPlotDistance(plot, entry.plot) <= rule.compilation_radius.value_or(0))
                target = &entry; // The last match wins.
        }
        if (!target) target = &pending.emplace_back(Pending{plot, i});
        accumulate(target->damage, damage);
        target->fertility = add(target->fertility, fertility);
    }
}

// Linux XP2 RVA 0x29724d0
void Manager::SendNotifications(Id) {
    for (const auto& entry : pending) {
        if (!in_range(notices, entry.rule)) continue;
        const auto& rule = notices[entry.rule];
        const auto* plot = map_rules(events).map.GetPlot(entry.plot);
        const auto* row = find_event(events, rule.event);
        const bool global = row && row->global;
        const Notice notice{rule.notification, rule.event, global ? -1 : entry.plot,
                            entry.damage, entry.fertility, GetOneOffName(entry.plot)};
        for (Id player : alive_majors) {
            if (!global && (!effects.revealed || !effects.revealed(player, entry.plot) || !plot))
                continue;
            if (effects.notify) effects.notify(player, notice);
        }
    }
    pending.clear();
}

namespace {

void report(const Manager& manager, Hash hash, Id id, Id type, Id plot, std::span<const Id> path = {}) {
    if (manager.effects.report) manager.effects.report(hash, id, type, plot, path);
}

void update_history(HistoricalEvent& record, Id plot, Id direction, const Damage& total, Id fertility) {
    record.current_plot = plot;
    record.direction = direction;
    accumulate(record.damage, total);
    record.fertility_added = add(record.fertility_added, fertility);
}

} // namespace

// Linux XP2 RVA 0x296c600
void Manager::TriggerEvent(const PossibleEvent& event, HistoricalEvent& record, Random& gameplay) {
    const auto* row = find_event(events, event.type);
    if (!row) return;
    if (row->effect_operator == climate::sea_level) {
        if (!events.climate.TriggerEvent(event)) throw std::logic_error("missing sea level definition");
        return;
    }
    const auto& map = map_rules(events);
    const Id turn = record.start_turn;
    Id plot = event.plot;
    const bool supplied = map.map.GetPlot(plot) != nullptr;
    Id id, direction = -1, fertility = 0;
    Damage total;
    std::string name;
    switch (row->effect_operator) {
    case random_events::storm: {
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
        id = static_cast<Id>(storms.size());
        // The initial effects mutate the temporary after XP2 copies it into storage.
        storms.push_back(site);
        active_storms.emplace_back(id);
        ApplyStormEffects(site, 100, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
        break;
    }
    case random_events::drought: {
        if (!supplied || !IsValidDroughtTile(event.type, plot))
            plot = ChooseDroughtStartPlot(event.type, gameplay);
        if (plot < 0) return;
        Drought site;
        site.type = event.type;
        site.severity = event.severity;
        site.start_turn = turn;
        site.end_turn = add(turn, AdjustWholeForGameSpeed(events.economic, row->duration));
        site.start_plot = site.current_plot = plot;
        site.name = name = GetDroughtName(plot);
        site.plots = ComputeDroughtPlots(site);
        auto& view = map_rules(events).climate.droughts;
        site.yield_index = view.size();
        id = static_cast<Id>(droughts.size());
        droughts.push_back(site);
        active_droughts.push_back(id);
        view.push_back(plot_yield::Drought{event.type, true, site.plots});
        ApplyDroughtEffects(site, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
        break;
    }
    case random_events::fire: case random_events::meteor_shower: case random_events::comet_strike:
    case random_events::solar_flare: case random_events::one_off: {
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
        id = static_cast<Id>(one_offs.size());
        one_offs.push_back(site);
        if (!generating) {
            report(*this, 0xec289c5b, id, event.type, plot);
            report(*this, 0xd109a8fc, id, event.type, plot);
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
    update_history(record, plot, direction, total, fertility);
    record.name = std::move(name);
    if (!generating) {
        const auto first = row->effect_operator == random_events::storm ? 0x13b135e4u :
                           row->effect_operator == random_events::drought ? 0x07f2abd3u : 0xd548fc58u;
        report(*this, first, id, event.type, plot);
        report(*this, 0xe869c8ff, id, event.type, plot);
    }
}

// Linux XP2 RVA 0x2971c10
void Manager::CheckForEndingDroughts(Id turn) {
    const auto ids = active_droughts;
    for (Id id : ids) {
        const auto* current = events.climate.EditDroughtByID(id);
        if (!current) continue;
        const auto& site = *current;
        if (site.GetEndTurn() > turn) continue;
        const auto plot = site.GetTurnEndPlot();
        if (plot < 0 || !find_event(events, site.type)) continue;
        const Notice notice{0x14d54449, site.type, plot, {}, 0, site.name};
        for (Id player : alive_majors) {
            if (climate::DroughtModel{*this}.IsDroughtRevealed(site, player) && effects.notify)
                effects.notify(player, notice);
        }
        SetDroughtInactive(id);
        if (!generating) report(*this, 0xa5168c8e, id, site.type, plot);
    }
}

// Linux XP2 RVA 0x2970a50
void Manager::MoveActiveStorms(Id turn, Random& gameplay) {
    const auto ids = events.climate.EditValues().active_storms;
    for (const auto& id : ids) {
        auto* current = events.climate.EditStormByID(id);
        if (!current) continue;
        auto& site = *current;
        const auto* row = find_event(events, site.type);
        if (!row) continue;
        Id movement = row->movement, fertility = 0;
        const bool last = subtract(add(turn, 1), site.start_turn) >= row->duration;
        Damage total;
        Plots path;
        for (;;) {
            const Id next = GetNextStormPlot(site.type, site.current_plot, movement, gameplay);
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
                update_history(*record, site.current_plot, site.direction, total, fertility);
                break;
            }
        }
        report(*this, 0x21e62149, static_cast<Id>(id.GetID()), site.type, site.current_plot, path);
        if (last) {
            SetStormInactive(id);
            report(*this, 0xfee911d7, static_cast<Id>(id.GetID()), site.type, site.current_plot);
        }
    }
}

// Linux XP2 RVA 0x2972300
void Manager::DoActiveOneOffs(Id turn, Random& gameplay) {
    const auto ids = active_one_offs;
    for (Id id : ids) {
        const auto* current = events.climate.EditOneOffByID(id);
        if (!current) continue;
        const auto site = *current;
        const auto* row = find_event(events, site.GetType());
        if (!row) continue;
        if (turn >= add(site.start_turn, row->duration)) {
            SetOneOffInactive(id);
            continue;
        }
        Damage total;
        Id fertility = 0;
        ApplyOneOffEffects(site, turn, total, fertility, gameplay);
        SendNotification(site, turn, total, fertility);
    }
}

// Linux XP2 RVA 0x29722a0
void Manager::ContinueEvents(Id turn, Random& gameplay) {
    if (climate::DroughtModel{*this}.HaveActiveDrought()) CheckForEndingDroughts(turn);
    if (climate::StormModel{*this}.HaveActiveStorm()) MoveActiveStorms(turn, gameplay);
    DoActiveOneOffs(turn, gameplay);
}

} // namespace c6::weather

namespace c6::climate {

// Linux XP2 RVA 0x2cb74f0
const weather::OneOff* OneOffModel::GetOneOffByID(Int id) const {
    return values.GetOneOffByID(id);
}

// Linux XP2 RVA 0x2cb7520
Int OneOffModel::GetOneOffPlots(const weather::OneOff& site, std::vector<Int>& out) const {
    return values.GetOneOffPlots(site, out);
}

// Linux XP2 RVA 0x213d1c0
StormModel Manager::GetStormModel() const {
    if (!weather) throw std::logic_error("storm queries require weather state");
    return {*weather};
}

// Linux XP2 RVA 0x21d5d20
DroughtModel Manager::GetDroughtModel() const {
    if (!weather) throw std::logic_error("drought queries require weather state");
    return {*weather};
}

// Linux XP2 RVA 0x21d5d50
bool DroughtModel::IsDroughtRelatedImprovement(Int type, Int improvement,
                                               const builder::World& rules) const {
    return rules.IsDroughtRelatedImprovement(type, improvement);
}

} // namespace c6::climate

namespace c6::weather {

namespace {
bool any_revealed(const Effects& effects, Id player, const Plots& plots) {
    if (!plots.empty() && !effects.revealed)
        throw std::logic_error("weather visibility requires a player visibility binding");
    for (const auto plot : plots)
        if (effects.revealed(player, plot)) return true;
    return false;
}
} // namespace

// Linux XP2 RVA 0x2969be0
bool Manager::IsStormRevealed(Id id, Id player) const {
    Plots plots;
    GetStormPlots(id, plots);
    return any_revealed(effects, player, plots);
}

// Linux XP2 RVA 0x296a5f0
bool Manager::IsDroughtRevealed(Id id, Id player) const {
    if (!IsDroughtActive(id)) return false;
    Plots plots;
    GetDroughtPlots(id, plots);
    return any_revealed(effects, player, plots);
}

// Linux XP2 RVA 0x296a8a0
bool Manager::IsOneOffRevealed(Id id, Id player) const {
    const auto* site = GetOneOffByID(id);
    return site && IsOneOffRevealed(*site, player);
}

// Linux XP2 RVA 0x296a8f0
bool Manager::IsOneOffRevealed(const OneOff& site, Id player) const {
    Plots plots;
    GetOneOffPlots(site, plots);
    return any_revealed(effects, player, plots);
}

} // namespace c6::weather

namespace c6::weather {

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

} // namespace c6::weather

namespace c6::climate {

// XP2 pending 0x2730d10
void DroughtModel::Construct() {
    /* XP2 assembly
    0x2730d10: mov    rax,QWORD PTR [rsi]
    0x2730d13: mov    QWORD PTR [rdi],rax
    0x2730d16: ret
    */
    ::xp2::unimplemented(0x2730d10);
}

// XP2 pending 0x2730da0
void DroughtModel::Destruct() {
    /* XP2 assembly
    0x2730da0: ret
    */
    ::xp2::unimplemented(0x2730da0);
}

// Linux XP2 RVA 0x2c87d80
Int DroughtModel::GetNumDroughts(Int type, Int severity) const {
    return values.GetNumDroughts(type, severity);
}

// Linux XP2 RVA 0x2c87da0
Int DroughtModel::GetNumDroughts() const {
    return values.GetNumDroughts();
}

// Linux XP2 RVA 0x2c87db0
Int DroughtModel::GetNumActiveDroughts(Int type, Int severity) const {
    return values.GetNumActiveDroughts(type, severity);
}

// Linux XP2 RVA 0x2c87dc0
Int DroughtModel::GetNumActiveDroughts() const {
    return values.GetNumActiveDroughts();
}

// XP2 pending 0x2c87dd0
unsigned int DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2c87dd0: push   r15
    0x2c87dd2: push   r14
    0x2c87dd4: push   rbx
    0x2c87dd5: sub    rsp,0x10
    0x2c87dd9: mov    r14,rdx
    0x2c87ddc: mov    rbx,rdi
    0x2c87ddf: mov    rax,QWORD PTR [rbx]
    0x2c87de2: add    rbx,QWORD PTR [rax-0x18]
    0x2c87de6: lea    r15,[rsp+0x8]
    0x2c87deb: mov    rdi,r15
    0x2c87dee: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x2c87df3: mov    rdi,rbx
    0x2c87df6: mov    rsi,r15
    0x2c87df9: mov    rdx,r14
    0x2c87dfc: call   1f4b740 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::DroughtID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c87e01: add    rsp,0x10
    0x2c87e05: pop    rbx
    0x2c87e06: pop    r14
    0x2c87e08: pop    r15
    0x2c87e0a: ret
    */
    ::xp2::unimplemented(0x2c87dd0);
}

// Linux XP2 RVA 0x2cb7490
const weather::Drought* DroughtModel::GetActiveDroughtByIndex(Int index) const {
    return values.GetActiveDroughtByIndex(index);
}

// Linux XP2 RVA 0x2cb74a0
Int DroughtModel::GetDroughtPlots(const weather::Drought& site, std::vector<Int>& out) const {
    return values.GetDroughtPlots(site, out);
}

// Linux XP2 RVA 0x2cb74b0
const weather::Drought* DroughtModel::GetActiveDroughtAtPlot(Int plot) const {
    return values.GetActiveDroughtAtPlot(plot);
}

// Linux XP2 RVA 0x2cb74c0
Int DroughtModel::GetActiveDroughtIDAtPlot(Int plot) const {
    return values.GetActiveDroughtIDAtPlot(plot);
}

} // namespace c6::climate

namespace c6::weather {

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

} // namespace c6::weather

namespace c6::weather {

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

} // namespace c6::weather

namespace c6::climate {

// XP2 pending 0x2730d00
void StormModel::Construct() {
    /* XP2 assembly
    0x2730d00: mov    rax,QWORD PTR [rsi]
    0x2730d03: mov    QWORD PTR [rdi],rax
    0x2730d06: ret
    */
    ::xp2::unimplemented(0x2730d00);
}

// XP2 pending 0x2730db0
void StormModel::Destruct() {
    /* XP2 assembly
    0x2730db0: ret
    */
    ::xp2::unimplemented(0x2730db0);
}

// XP2 pending 0x2c87c70
int StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87c70: mov    rax,QWORD PTR [rdi]
    0x2c87c73: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c77: jmp    1ef0740 <GameCore::Game::Climate::ClimateData::GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    ::xp2::unimplemented(0x2c87c70);
}

// Linux XP2 RVA 0x2c87c90
Int StormModel::GetNumStorms() const {
    return values.GetNumStorms();
}

// XP2 pending 0x2c87ca0
int StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87ca0: mov    rax,QWORD PTR [rdi]
    0x2c87ca3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87ca7: jmp    1e1b400 <GameCore::Game::Climate::ClimateData::GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    ::xp2::unimplemented(0x2c87ca0);
}

// Linux XP2 RVA 0x2c87cb0
Int StormModel::GetNumActiveStorms() const {
    return values.GetNumActiveStorms();
}

// Linux XP2 RVA 0x2c87cc0
Int StormModel::GetActiveStormTypeAtPlot(Int plot) const {
    return values.GetActiveStormTypeAtPlot(plot);
}

// Linux XP2 RVA 0x2c87cd0
Int StormModel::GetActiveStormIDAtPlot(Int plot) const {
    return values.GetActiveStormIDAtPlot(plot);
}

// XP2 pending 0x2c87cf0
GameCore::StormID StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    /* XP2 assembly
    0x2c87cf0: push   r15
    0x2c87cf2: push   r14
    0x2c87cf4: push   rbx
    0x2c87cf5: sub    rsp,0x10
    0x2c87cf9: mov    rbx,rsi
    0x2c87cfc: mov    r14,rdi
    0x2c87cff: mov    rax,QWORD PTR [rbx]
    0x2c87d02: add    rbx,QWORD PTR [rax-0x18]
    0x2c87d06: lea    r15,[rsp+0x8]
    0x2c87d0b: mov    rdi,r15
    0x2c87d0e: mov    rsi,rdx
    0x2c87d11: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c87d16: mov    rdi,r14
    0x2c87d19: mov    rsi,rbx
    0x2c87d1c: mov    rdx,r15
    0x2c87d1f: call   1f8a920 <GameCore::Game::Climate::ClimateData::GetNextActiveStorm(GameCore::StormID) const@plt>
    0x2c87d24: mov    rax,r14
    0x2c87d27: add    rsp,0x10
    0x2c87d2b: pop    rbx
    0x2c87d2c: pop    r14
    0x2c87d2e: pop    r15
    0x2c87d30: ret
    */
    ::xp2::unimplemented(0x2c87cf0);
}

// Linux XP2 RVA 0x2c87d40
bool StormModel::IsStormRevealed(Int id, Int player) const {
    return values.IsStormRevealed(id, player);
}

// Linux XP2 RVA 0x2cb7480
const weather::Storm* StormModel::GetActiveStormByIndex(Int index) const {
    return values.GetActiveStormByIndex(index);
}

// Linux XP2 RVA 0x2cb74e0
const weather::Storm* StormModel::GetStormByIndex(Int index) const {
    return values.GetStormByIndex(index);
}

} // namespace c6::climate
