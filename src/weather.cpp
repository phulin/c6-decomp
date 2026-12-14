#include "c6/weather.hpp"

#include "c6/builder.hpp"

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

Id next_id(const Plots& ids, Id id) {
    auto it = std::ranges::find(ids, id);
    return it != ids.end() && ++it != ids.end() ? *it : -1;
}

template<class Site>
Id count_sites(const std::vector<Site>& sites, Id type, Id severity) {
    return static_cast<Id>(std::ranges::count_if(sites, [&](const Site& site) {
        return site.type == type && site.severity == severity;
    }));
}

template<class Lookup>
Id count_active(const Plots& ids, Id type, Id severity, Lookup lookup) {
    return static_cast<Id>(std::ranges::count_if(ids, [&](Id id) {
        const auto* site = lookup(id);
        return site && site->type == type && site->severity == severity;
    }));
}

void erase_first(Plots& ids, Id id) {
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
const Storm* Manager::GetStormByID(Id id) const {
    return static_cast<Hash>(id) < storms.size() ? &storms[id] : nullptr;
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
    return count_active(active_storms, type, severity, [this](Id id) { return GetStormByID(id); });
}

// Linux XP2 RVA 0x2969210
Id Manager::GetFirstActiveStorm() const {
    return HaveActiveStorm() ? active_storms.front() : -1;
}

// Linux XP2 RVA 0x2969260
Id Manager::GetNextActiveStorm(Id id) const {
    return next_id(active_storms, id);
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
    return next_id(active_droughts, id);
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
Id Manager::GetStormPlots(Id id, Plots& out) const {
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
    for (Id id : weather.active_storms) {
        const auto* site = weather.GetStormByID(id);
        if (site && contains(weather.GetStormPlots(*site), plot)) return {site, id};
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
void Manager::SetStormInactive(Id id) {
    auto* site = events.climate.EditStormByID(id);
    if (!site) return;
    site->active = false;
    erase_first(active_storms, id);
}

// Linux XP2 RVA 0x296acb0
void Manager::SetDroughtInactive(Id id) {
    auto* site = events.climate.EditDroughtByID(id);
    if (!site) return;
    site->active = false;
    if (site->yield_index)
        map_rules(events).climate.droughts.at(*site->yield_index).value().active = false;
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
        active_storms.push_back(id);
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
    const auto ids = active_storms;
    for (Id id : ids) {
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
        report(*this, 0x21e62149, id, site.type, site.current_plot, path);
        if (last) {
            SetStormInactive(id);
            report(*this, 0xfee911d7, id, site.type, site.current_plot);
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

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateData
// XP2 pending 0x2968d10
GameCore::FixedPoint c6::weather::Manager::GetCurrentAverageTemperature() const {
    /* XP2 assembly
    0x2968d10: push   r15
    0x2968d12: push   r14
    0x2968d14: push   r12
    0x2968d16: push   rbx
    0x2968d17: sub    rsp,0x18
    0x2968d1b: mov    r14,rsi
    0x2968d1e: mov    r12,rdi
    0x2968d21: lea    rdi,[rsp+0x8]
    0x2968d26: movss  xmm0,DWORD PTR [rip+0x5cd25a]        # 2f35f88 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x118>
    0x2968d2e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2968d33: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2968d38: mov    rdi,rax
    0x2968d3b: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2968d40: mov    rdi,rax
    0x2968d43: call   1f5b880 <GameCore::Configuration::Map::Instance::GetValues() const@plt>
    0x2968d48: mov    rbx,rax
    0x2968d4b: mov    rax,QWORD PTR [rbx]
    0x2968d4e: mov    rcx,QWORD PTR [rip+0x11b12eb]        # 3b1a040 <GameCore::Configuration::Map::Key_StartingTemperatureAverageValue-0xe9c74>
    0x2968d55: mov    esi,DWORD PTR [rcx]
    0x2968d57: mov    rdi,rbx
    0x2968d5a: call   QWORD PTR [rax+0x60]
    0x2968d5d: test   rax,rax
    0x2968d60: je     2968da8
    0x2968d62: mov    rdi,rax
    0x2968d65: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2968d6a: lea    rdi,[rsp+0x8]
    0x2968d6f: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2968d74: mov    rdi,r14
    0x2968d77: call   1f044a0 <GameCore::Game::Climate::ClimateData::GetTemperatureChange() const@plt>
    0x2968d7c: lea    rbx,[rsp+0x10]
    0x2968d81: mov    rdi,rbx
    0x2968d84: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2968d89: lea    rsi,[rsp+0x8]
    0x2968d8e: mov    rdi,r12
    0x2968d91: mov    rdx,rbx
    0x2968d94: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2968d99: mov    rax,r12
    0x2968d9c: add    rsp,0x18
    0x2968da0: pop    rbx
    0x2968da1: pop    r12
    0x2968da3: pop    r14
    0x2968da5: pop    r15
    0x2968da7: ret
    0x2968da8: mov    rax,QWORD PTR [rbx]
    0x2968dab: mov    rcx,QWORD PTR [rip+0x11a1f66]        # 3b0ad18 <GameCore::Configuration::Map::Key_MapTemperatureType-0xf8f98>
    0x2968db2: mov    esi,DWORD PTR [rcx]
    0x2968db4: mov    rdi,rbx
    0x2968db7: call   QWORD PTR [rax+0x60]
    0x2968dba: test   rax,rax
    0x2968dbd: je     2968d74
    0x2968dbf: mov    rdi,rax
    0x2968dc2: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2968dc7: mov    ebx,eax
    0x2968dc9: call   1ea4bc0 <GameCore::Definitions::GetMapTemperatureDefinitions()@plt>
    0x2968dce: mov    rdi,rax
    0x2968dd1: mov    esi,ebx
    0x2968dd3: call   1e3a140 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::Find(unsigned int) const@plt>
    0x2968dd8: mov    r15,rax
    0x2968ddb: test   r15,r15
    0x2968dde: je     2968d74
    0x2968de0: lea    rbx,[rsp+0x10]
    0x2968de5: mov    rdi,rbx
    0x2968de8: mov    rsi,r15
    0x2968deb: call   1f8bfc0 <GameCore::Definition::MapTemperature::GetAverageStartingTemperature() const@plt>
    0x2968df0: mov    rdi,rbx
    0x2968df3: call   1e84330 <GameCore::Optional<float>::IsValid() const@plt>
    0x2968df8: test   al,al
    0x2968dfa: je     2968d74
    0x2968e00: lea    rbx,[rsp+0x10]
    0x2968e05: mov    rdi,rbx
    0x2968e08: mov    rsi,r15
    0x2968e0b: call   1f8bfc0 <GameCore::Definition::MapTemperature::GetAverageStartingTemperature() const@plt>
    0x2968e10: mov    rdi,rbx
    0x2968e13: call   1f1b6c0 <GameCore::Optional<float>::Get()@plt>
    0x2968e18: movss  xmm0,DWORD PTR [rax]
    0x2968e1c: jmp    2968d6a
    */
    throw "TODO: reconstruct 0x2968d10";
}
// XP2 pending 0x2c87e50
int c6::weather::Manager::GetCumulativeDeforestationPoints() const {
    /* XP2 assembly
    0x2c87e50: mov    eax,DWORD PTR [rdi+0x130]
    0x2c87e56: ret
    */
    throw "TODO: reconstruct 0x2c87e50";
}
// XP2 pending 0x2c87e60
GameCore::DeforestationTypes c6::weather::Manager::GetDeforestationType() const {
    /* XP2 assembly
    0x2c87e60: mov    eax,DWORD PTR [rdi+0x160]
    0x2c87e66: ret
    */
    throw "TODO: reconstruct 0x2c87e60";
}
// XP2 pending 0x2c87e70
int c6::weather::Manager::GetNextIceLossTurns() const {
    /* XP2 assembly
    0x2c87e70: mov    eax,DWORD PTR [rdi+0x178]
    0x2c87e76: ret
    */
    throw "TODO: reconstruct 0x2c87e70";
}
// XP2 pending 0x2c87e80
int c6::weather::Manager::GetNextSeaLevelRiseTurns() const {
    /* XP2 assembly
    0x2c87e80: mov    eax,DWORD PTR [rdi+0x190]
    0x2c87e86: ret
    */
    throw "TODO: reconstruct 0x2c87e80";
}
// XP2 pending 0x2969be0
bool c6::weather::Manager::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2969be0: push   rbp
    0x2969be1: push   r15
    0x2969be3: push   r14
    0x2969be5: push   rbx
    0x2969be6: sub    rsp,0x28
    0x2969bea: mov    rbp,rsi
    0x2969bed: mov    rbx,rdi
    0x2969bf0: mov    edi,edx
    0x2969bf2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2969bf7: mov    r14,rax
    0x2969bfa: lea    rdi,[rsp+0x8]
    0x2969bff: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2969c04: mov    rdi,rsp
    0x2969c07: mov    rsi,rbp
    0x2969c0a: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2969c0f: mov    rsi,rsp
    0x2969c12: lea    rdx,[rsp+0x8]
    0x2969c17: mov    rdi,rbx
    0x2969c1a: call   1e1ec70 <GameCore::Game::Climate::ClimateData::GetStormPlots(GameCore::StormID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2969c1f: lea    rbp,[rsp+0x8]
    0x2969c24: mov    rdi,rbp
    0x2969c27: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2969c2c: mov    rbx,rax
    0x2969c2f: mov    rdi,rbp
    0x2969c32: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2969c37: mov    r15,rax
    0x2969c3a: cmp    rbx,r15
    0x2969c3d: je     2969c7a
    0x2969c3f: add    rbx,0x4
    0x2969c43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2969c50: mov    ebp,DWORD PTR [rbx-0x4]
    0x2969c53: mov    rdi,r14
    0x2969c56: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2969c5b: mov    rdi,rax
    0x2969c5e: mov    esi,ebp
    0x2969c60: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2969c65: mov    ebp,eax
    0x2969c67: cmp    r15,rbx
    0x2969c6a: sete   al
    0x2969c6d: or     al,bpl
    0x2969c70: add    rbx,0x4
    0x2969c74: test   al,al
    0x2969c76: je     2969c50
    0x2969c78: jmp    2969c7c
    0x2969c7a: xor    ebp,ebp
    0x2969c7c: lea    rdi,[rsp+0x8]
    0x2969c81: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2969c86: mov    eax,ebp
    0x2969c88: add    rsp,0x28
    0x2969c8c: pop    rbx
    0x2969c8d: pop    r14
    0x2969c8f: pop    r15
    0x2969c91: pop    rbp
    0x2969c92: ret
    0x2969c93: jmp    2969c95
    0x2969c95: mov    rbx,rax
    0x2969c98: lea    rdi,[rsp+0x8]
    0x2969c9d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2969ca2: mov    rdi,rbx
    0x2969ca5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2969be0";
}
// XP2 pending 0x296a5f0
bool c6::weather::Manager::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a5f0: push   rbp
    0x296a5f1: push   r15
    0x296a5f3: push   r14
    0x296a5f5: push   r12
    0x296a5f7: push   rbx
    0x296a5f8: sub    rsp,0x30
    0x296a5fc: mov    r14d,edx
    0x296a5ff: mov    rbx,rsi
    0x296a602: mov    r15,rdi
    0x296a605: lea    rbp,[rsp+0x28]
    0x296a60a: mov    rdi,rbp
    0x296a60d: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296a612: mov    rdi,r15
    0x296a615: mov    rsi,rbp
    0x296a618: call   1f0eb60 <GameCore::Game::Climate::ClimateData::IsDroughtActive(GameCore::DroughtID) const@plt>
    0x296a61d: test   al,al
    0x296a61f: je     296a6a5
    0x296a625: mov    edi,r14d
    0x296a628: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x296a62d: mov    r14,rax
    0x296a630: lea    r12,[rsp+0x8]
    0x296a635: mov    rdi,r12
    0x296a638: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x296a63d: mov    rbp,rsp
    0x296a640: mov    rdi,rbp
    0x296a643: mov    rsi,rbx
    0x296a646: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296a64b: mov    rdi,r15
    0x296a64e: mov    rsi,rbp
    0x296a651: mov    rdx,r12
    0x296a654: call   1f4b740 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::DroughtID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x296a659: lea    rbp,[rsp+0x8]
    0x296a65e: mov    rdi,rbp
    0x296a661: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x296a666: mov    rbx,rax
    0x296a669: mov    rdi,rbp
    0x296a66c: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x296a671: mov    r15,rax
    0x296a674: cmp    rbx,r15
    0x296a677: je     296a6a1
    0x296a679: nop    DWORD PTR [rax+0x0]
    0x296a680: mov    ebp,DWORD PTR [rbx]
    0x296a682: mov    rdi,r14
    0x296a685: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x296a68a: mov    rdi,rax
    0x296a68d: mov    esi,ebp
    0x296a68f: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x296a694: test   al,al
    0x296a696: jne    296a6a9
    0x296a698: add    rbx,0x4
    0x296a69c: cmp    r15,rbx
    0x296a69f: jne    296a680
    0x296a6a1: xor    ebx,ebx
    0x296a6a3: jmp    296a6ab
    0x296a6a5: xor    ebx,ebx
    0x296a6a7: jmp    296a6b5
    0x296a6a9: mov    bl,0x1
    0x296a6ab: lea    rdi,[rsp+0x8]
    0x296a6b0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a6b5: mov    eax,ebx
    0x296a6b7: add    rsp,0x30
    0x296a6bb: pop    rbx
    0x296a6bc: pop    r12
    0x296a6be: pop    r14
    0x296a6c0: pop    r15
    0x296a6c2: pop    rbp
    0x296a6c3: ret
    0x296a6c4: jmp    296a6c6
    0x296a6c6: mov    rbx,rax
    0x296a6c9: lea    rdi,[rsp+0x8]
    0x296a6ce: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a6d3: mov    rdi,rbx
    0x296a6d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x296a5f0";
}
// XP2 pending 0x296a8a0
bool c6::weather::Manager::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a8a0: push   rbp
    0x296a8a1: push   r14
    0x296a8a3: push   rbx
    0x296a8a4: sub    rsp,0x10
    0x296a8a8: mov    r14d,edx
    0x296a8ab: mov    rbx,rdi
    0x296a8ae: lea    rbp,[rsp+0x8]
    0x296a8b3: mov    rdi,rbp
    0x296a8b6: call   1ece510 <GameCore::OneOffID::OneOffID(GameCore::OneOffID const&)@plt>
    0x296a8bb: mov    rdi,rbx
    0x296a8be: mov    rsi,rbp
    0x296a8c1: call   1faa110 <GameCore::Game::Climate::ClimateData::GetOneOffByID(GameCore::OneOffID) const@plt>
    0x296a8c6: test   rax,rax
    0x296a8c9: je     296a8d8
    0x296a8cb: mov    rsi,rax
    0x296a8ce: mov    edx,r14d
    0x296a8d1: call   1ef35e0 <GameCore::Game::Climate::ClimateData::IsOneOffRevealed(GameCore::Game::Climate::OneOff const&, GameCore::PlayerTypes) const@plt>
    0x296a8d6: jmp    296a8da
    0x296a8d8: xor    eax,eax
    0x296a8da: add    rsp,0x10
    0x296a8de: pop    rbx
    0x296a8df: pop    r14
    0x296a8e1: pop    rbp
    0x296a8e2: ret
    */
    throw "TODO: reconstruct 0x296a8a0";
}
// XP2 pending 0x296a8f0
bool c6::weather::Manager::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x296a8f0: push   rbp
    0x296a8f1: push   r15
    0x296a8f3: push   r14
    0x296a8f5: push   rbx
    0x296a8f6: sub    rsp,0x28
    0x296a8fa: mov    rbx,rsi
    0x296a8fd: mov    edi,edx
    0x296a8ff: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x296a904: mov    r14,rax
    0x296a907: lea    rbp,[rsp+0x8]
    0x296a90c: mov    rdi,rbp
    0x296a90f: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x296a914: mov    rsi,rbx
    0x296a917: mov    rdx,rbp
    0x296a91a: call   1f0ef30 <GameCore::Game::Climate::ClimateData::GetOneOffPlots(GameCore::Game::Climate::OneOff const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x296a91f: lea    rbp,[rsp+0x8]
    0x296a924: mov    rdi,rbp
    0x296a927: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x296a92c: mov    rbx,rax
    0x296a92f: mov    rdi,rbp
    0x296a932: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x296a937: mov    r15,rax
    0x296a93a: cmp    rbx,r15
    0x296a93d: je     296a961
    0x296a93f: nop
    0x296a940: mov    ebp,DWORD PTR [rbx]
    0x296a942: mov    rdi,r14
    0x296a945: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x296a94a: mov    rdi,rax
    0x296a94d: mov    esi,ebp
    0x296a94f: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x296a954: test   al,al
    0x296a956: jne    296a965
    0x296a958: add    rbx,0x4
    0x296a95c: cmp    r15,rbx
    0x296a95f: jne    296a940
    0x296a961: xor    ebx,ebx
    0x296a963: jmp    296a967
    0x296a965: mov    bl,0x1
    0x296a967: lea    rdi,[rsp+0x8]
    0x296a96c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a971: mov    eax,ebx
    0x296a973: add    rsp,0x28
    0x296a977: pop    rbx
    0x296a978: pop    r14
    0x296a97a: pop    r15
    0x296a97c: pop    rbp
    0x296a97d: ret
    0x296a97e: jmp    296a980
    0x296a980: mov    rbx,rax
    0x296a983: lea    rdi,[rsp+0x8]
    0x296a988: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x296a98d: mov    rdi,rbx
    0x296a990: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x296a8f0";
}
// XP2 pending 0x2967d70
c6::weather::Manager::Manager(FAutoArchive & kParentArchive) {
    /* XP2 assembly
    0x2967d70: push   rbp
    0x2967d71: push   r15
    0x2967d73: push   r14
    0x2967d75: push   r13
    0x2967d77: push   r12
    0x2967d79: push   rbx
    0x2967d7a: sub    rsp,0xd8
    0x2967d81: mov    r15,rsi
    0x2967d84: mov    rbx,rdi
    0x2967d87: lea    rsi,[rip+0x5ceb4b]        # 2f368d9 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x99>
    0x2967d8e: lea    rbp,[rsp+0x10]
    0x2967d93: mov    rdi,rbp
    0x2967d96: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967d9b: mov    rdi,rbx
    0x2967d9e: mov    rsi,rbp
    0x2967da1: mov    rdx,r15
    0x2967da4: call   1eb9c50 <FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967da9: lea    rdi,[rsp+0x10]
    0x2967dae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967db3: lea    rsi,[rip+0x5ceb34]        # 2f368ee <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xae>
    0x2967dba: lea    rdi,[rsp+0x10]
    0x2967dbf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967dc4: lea    r14,[rbx+0x30]
    0x2967dc8: lea    rsi,[rsp+0x10]
    0x2967dcd: mov    rdi,r14
    0x2967dd0: mov    rdx,r15
    0x2967dd3: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967dd8: lea    rdi,[rsp+0x10]
    0x2967ddd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967de2: lea    rsi,[rip+0x5ceb17]        # 2f36900 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xc0>
    0x2967de9: lea    rdi,[rsp+0x10]
    0x2967dee: mov    QWORD PTR [rsp+0xd0],r14
    0x2967df6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967dfb: lea    r12,[rbx+0x60]
    0x2967dff: lea    rsi,[rsp+0x10]
    0x2967e04: mov    rdi,r12
    0x2967e07: mov    rdx,r15
    0x2967e0a: call   1e05d50 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e0f: lea    rdi,[rsp+0x10]
    0x2967e14: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e19: lea    rsi,[rip+0x5ceaf5]        # 2f36915 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xd5>
    0x2967e20: lea    rdi,[rsp+0x10]
    0x2967e25: mov    QWORD PTR [rsp+0xc8],r12
    0x2967e2d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967e32: lea    r13,[rbx+0x90]
    0x2967e39: lea    rsi,[rsp+0x10]
    0x2967e3e: mov    rdi,r13
    0x2967e41: mov    rdx,r15
    0x2967e44: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e49: lea    rdi,[rsp+0x10]
    0x2967e4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e53: lea    rsi,[rip+0x5ceae0]        # 2f3693a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0xfa>
    0x2967e5a: lea    rdi,[rsp+0x10]
    0x2967e5f: mov    QWORD PTR [rsp+0xc0],r13
    0x2967e67: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967e6c: lea    rbp,[rbx+0xa8]
    0x2967e73: lea    rsi,[rsp+0x10]
    0x2967e78: mov    rdi,rbp
    0x2967e7b: mov    rdx,r15
    0x2967e7e: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967e83: lea    rdi,[rsp+0x10]
    0x2967e88: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967e8d: lea    rsi,[rip+0x5ceac6]        # 2f3695a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x11a>
    0x2967e94: lea    rdi,[rsp+0x10]
    0x2967e99: mov    QWORD PTR [rsp+0xb8],rbp
    0x2967ea1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967ea6: lea    rdi,[rbx+0xc0]
    0x2967ead: lea    rsi,[rsp+0x10]
    0x2967eb2: mov    QWORD PTR [rsp+0xb0],rdi
    0x2967eba: mov    rdx,r15
    0x2967ebd: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967ec2: lea    rdi,[rsp+0x10]
    0x2967ec7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967ecc: lea    rsi,[rip+0x5cea97]        # 2f3696a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x12a>
    0x2967ed3: lea    rdi,[rsp+0x10]
    0x2967ed8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967edd: lea    rdi,[rbx+0xd8]
    0x2967ee4: lea    rsi,[rsp+0x10]
    0x2967ee9: mov    QWORD PTR [rsp+0xa8],rdi
    0x2967ef1: mov    rdx,r15
    0x2967ef4: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967ef9: lea    rdi,[rsp+0x10]
    0x2967efe: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f03: lea    rsi,[rip+0x5cea72]        # 2f3697c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x13c>
    0x2967f0a: lea    rdi,[rsp+0x10]
    0x2967f0f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f14: lea    rdi,[rbx+0xf0]
    0x2967f1b: lea    rsi,[rsp+0x10]
    0x2967f20: mov    QWORD PTR [rsp+0xa0],rdi
    0x2967f28: mov    rdx,r15
    0x2967f2b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f30: lea    rdi,[rsp+0x10]
    0x2967f35: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f3a: lea    rsi,[rip+0x5cea51]        # 2f36992 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x152>
    0x2967f41: lea    rdi,[rsp+0x10]
    0x2967f46: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f4b: lea    rdi,[rbx+0x108]
    0x2967f52: lea    rsi,[rsp+0x10]
    0x2967f57: mov    QWORD PTR [rsp+0x98],rdi
    0x2967f5f: mov    rdx,r15
    0x2967f62: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f67: lea    rdi,[rsp+0x10]
    0x2967f6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967f71: lea    rsi,[rip+0x5cea37]        # 2f369af <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x16f>
    0x2967f78: lea    rdi,[rsp+0x10]
    0x2967f7d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967f82: lea    rdi,[rbx+0x120]
    0x2967f89: lea    rsi,[rsp+0x10]
    0x2967f8e: mov    QWORD PTR [rsp+0x90],rdi
    0x2967f96: mov    rdx,r15
    0x2967f99: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967f9e: lea    rdi,[rsp+0x10]
    0x2967fa3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967fa8: lea    rsi,[rip+0x5cea21]        # 2f369d0 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x190>
    0x2967faf: lea    rdi,[rsp+0x10]
    0x2967fb4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967fb9: lea    rdi,[rbx+0x138]
    0x2967fc0: lea    rsi,[rsp+0x10]
    0x2967fc5: mov    QWORD PTR [rsp+0x88],rdi
    0x2967fcd: mov    rdx,r15
    0x2967fd0: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2967fd5: lea    rdi,[rsp+0x10]
    0x2967fda: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2967fdf: lea    rsi,[rip+0x5cea02]        # 2f369e8 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1a8>
    0x2967fe6: lea    rdi,[rsp+0x10]
    0x2967feb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2967ff0: lea    rdi,[rbx+0x150]
    0x2967ff7: lea    rsi,[rsp+0x10]
    0x2967ffc: mov    QWORD PTR [rsp+0x80],rdi
    0x2968004: mov    rdx,r15
    0x2968007: call   1e44f20 <FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x296800c: lea    rdi,[rsp+0x10]
    0x2968011: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968016: lea    rsi,[rip+0x5ce9e0]        # 2f369fd <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1bd>
    0x296801d: lea    rdi,[rsp+0x10]
    0x2968022: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2968027: lea    rdi,[rbx+0x168]
    0x296802e: lea    rsi,[rsp+0x10]
    0x2968033: mov    QWORD PTR [rsp+0x78],rdi
    0x2968038: mov    rdx,r15
    0x296803b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968040: lea    rdi,[rsp+0x10]
    0x2968045: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296804a: lea    rsi,[rip+0x5ce9c0]        # 2f36a11 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1d1>
    0x2968051: lea    rdi,[rsp+0x10]
    0x2968056: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296805b: lea    rdi,[rbx+0x180]
    0x2968062: lea    rsi,[rsp+0x10]
    0x2968067: mov    QWORD PTR [rsp+0x70],rdi
    0x296806c: mov    rdx,r15
    0x296806f: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968074: lea    rdi,[rsp+0x10]
    0x2968079: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296807e: lea    rsi,[rip+0x5ce9a5]        # 2f36a2a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1ea>
    0x2968085: lea    rdi,[rsp+0x10]
    0x296808a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296808f: lea    rdi,[rbx+0x198]
    0x2968096: lea    rsi,[rsp+0x10]
    0x296809b: mov    QWORD PTR [rsp+0x68],rdi
    0x29680a0: mov    rdx,r15
    0x29680a3: call   1e8ebe0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29680a8: lea    rdi,[rsp+0x10]
    0x29680ad: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29680b2: lea    rsi,[rip+0x5ce987]        # 2f36a40 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x200>
    0x29680b9: lea    rdi,[rsp+0x10]
    0x29680be: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29680c3: lea    rdi,[rbx+0x1b0]
    0x29680ca: lea    rsi,[rsp+0x10]
    0x29680cf: mov    QWORD PTR [rsp+0x60],rdi
    0x29680d4: mov    rdx,r15
    0x29680d7: call   1e8ebe0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29680dc: lea    rdi,[rsp+0x10]
    0x29680e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29680e6: lea    rsi,[rip+0x5ce969]        # 2f36a56 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x216>
    0x29680ed: lea    rdi,[rsp+0x10]
    0x29680f2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29680f7: lea    rdi,[rbx+0x1c8]
    0x29680fe: lea    rsi,[rsp+0x10]
    0x2968103: mov    QWORD PTR [rsp+0x58],rdi
    0x2968108: mov    rdx,r15
    0x296810b: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968110: lea    rdi,[rsp+0x10]
    0x2968115: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296811a: lea    rsi,[rip+0x5ce94f]        # 2f36a70 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x230>
    0x2968121: lea    rdi,[rsp+0x10]
    0x2968126: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296812b: lea    rdi,[rbx+0x1e0]
    0x2968132: lea    rsi,[rsp+0x10]
    0x2968137: mov    QWORD PTR [rsp+0x50],rdi
    0x296813c: mov    rdx,r15
    0x296813f: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968144: lea    rdi,[rsp+0x10]
    0x2968149: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296814e: lea    rsi,[rip+0x5ce933]        # 2f36a88 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x248>
    0x2968155: lea    rdi,[rsp+0x10]
    0x296815a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296815f: lea    rdi,[rbx+0x210]
    0x2968166: lea    rsi,[rsp+0x10]
    0x296816b: mov    QWORD PTR [rsp+0x48],rdi
    0x2968170: mov    rdx,r15
    0x2968173: call   1f09330 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968178: lea    rdi,[rsp+0x10]
    0x296817d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968182: lea    rsi,[rip+0x5ce917]        # 2f36aa0 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x260>
    0x2968189: lea    rdi,[rsp+0x10]
    0x296818e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2968193: lea    rdi,[rbx+0x240]
    0x296819a: lea    rsi,[rsp+0x10]
    0x296819f: mov    QWORD PTR [rsp+0x40],rdi
    0x29681a4: mov    rdx,r15
    0x29681a7: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29681ac: lea    rdi,[rsp+0x10]
    0x29681b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29681b6: lea    rsi,[rip+0x5ce900]        # 2f36abd <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x27d>
    0x29681bd: lea    rdi,[rsp+0x10]
    0x29681c2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29681c7: lea    rdi,[rbx+0x258]
    0x29681ce: lea    rsi,[rsp+0x10]
    0x29681d3: mov    QWORD PTR [rsp+0x38],rdi
    0x29681d8: mov    rdx,r15
    0x29681db: call   1f5e760 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x29681e0: lea    rdi,[rsp+0x10]
    0x29681e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29681ea: lea    rsi,[rip+0x5ce8eb]        # 2f36adc <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x29c>
    0x29681f1: lea    rdi,[rsp+0x10]
    0x29681f6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29681fb: lea    rdi,[rbx+0x270]
    0x2968202: lea    rsi,[rsp+0x10]
    0x2968207: mov    QWORD PTR [rsp+0x30],rdi
    0x296820c: mov    rdx,r15
    0x296820f: call   1e67cf0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968214: lea    rdi,[rsp+0x10]
    0x2968219: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296821e: lea    rbp,[rbx+0x2a0]
    0x2968225: mov    rdi,rbp
    0x2968228: call   1f08bf0 <eastl::vector<GameCore::StormID, eastl::allocator>::vector()@plt>
    0x296822d: lea    rsi,[rip+0x5ce8b2]        # 2f36ae6 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x2a6>
    0x2968234: lea    rdi,[rsp+0x10]
    0x2968239: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296823e: lea    r14,[rbx+0x2c0]
    0x2968245: lea    rsi,[rsp+0x10]
    0x296824a: mov    rdi,r14
    0x296824d: mov    rdx,r15
    0x2968250: call   1fa70f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968255: lea    rdi,[rsp+0x10]
    0x296825a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296825f: lea    r12,[rbx+0x2f0]
    0x2968266: mov    rdi,r12
    0x2968269: call   1f1a460 <eastl::vector<GameCore::DroughtID, eastl::allocator>::vector()@plt>
    0x296826e: lea    rsi,[rip+0x5ce87d]        # 2f36af2 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x2b2>
    0x2968275: lea    rdi,[rsp+0x10]
    0x296827a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x296827f: lea    r13,[rbx+0x310]
    0x2968286: lea    rsi,[rsp+0x10]
    0x296828b: mov    rdi,r13
    0x296828e: mov    rdx,r15
    0x2968291: call   1f6d720 <FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2968296: lea    rdi,[rsp+0x10]
    0x296829b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29682a0: lea    r15,[rbx+0x340]
    0x29682a7: mov    rdi,r15
    0x29682aa: call   1faeb40 <eastl::vector<GameCore::OneOffID, eastl::allocator>::vector()@plt>
    0x29682af: lea    rdi,[rbx+0x360]
    0x29682b6: call   1e40a00 <Types::Vector<GameCore::Game::Climate::NotificationData, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x29682bb: add    rsp,0xd8
    0x29682c2: pop    rbx
    0x29682c3: pop    r12
    0x29682c5: pop    r13
    0x29682c7: pop    r14
    0x29682c9: pop    r15
    0x29682cb: pop    rbp
    0x29682cc: ret
    0x29682cd: mov    QWORD PTR [rsp+0x8],rax
    0x29682d2: mov    rdi,r15
    0x29682d5: call   1fabb10 <eastl::vector<GameCore::OneOffID, eastl::allocator>::~vector()@plt>
    0x29682da: jmp    29682e1
    0x29682dc: mov    QWORD PTR [rsp+0x8],rax
    0x29682e1: mov    rdi,r13
    0x29682e4: call   1e82010 <FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29682e9: jmp    2968301
    0x29682eb: mov    QWORD PTR [rsp+0x8],rax
    0x29682f0: lea    rdi,[rsp+0x10]
    0x29682f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29682fa: jmp    2968301
    0x29682fc: mov    QWORD PTR [rsp+0x8],rax
    0x2968301: mov    rdi,r12
    0x2968304: call   1e51470 <eastl::vector<GameCore::DroughtID, eastl::allocator>::~vector()@plt>
    0x2968309: jmp    2968310
    0x296830b: mov    QWORD PTR [rsp+0x8],rax
    0x2968310: mov    rdi,r14
    0x2968313: call   1f7e310 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968318: mov    rdi,rbp
    0x296831b: call   1eb0010 <eastl::vector<GameCore::StormID, eastl::allocator>::~vector()@plt>
    0x2968320: mov    rdi,QWORD PTR [rsp+0x30]
    0x2968325: call   1f8a290 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296832a: mov    rdi,QWORD PTR [rsp+0x38]
    0x296832f: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968334: mov    rdi,QWORD PTR [rsp+0x40]
    0x2968339: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296833e: mov    rdi,QWORD PTR [rsp+0x48]
    0x2968343: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968348: mov    rdi,QWORD PTR [rsp+0x50]
    0x296834d: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968352: mov    rdi,QWORD PTR [rsp+0x58]
    0x2968357: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296835c: mov    rdi,QWORD PTR [rsp+0x60]
    0x2968361: call   1f673f0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968366: mov    rdi,QWORD PTR [rsp+0x68]
    0x296836b: call   1f673f0 <FAutoVariable<bool, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968370: mov    rdi,QWORD PTR [rsp+0x70]
    0x2968375: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296837a: mov    rdi,QWORD PTR [rsp+0x78]
    0x296837f: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968384: mov    rdi,QWORD PTR [rsp+0x80]
    0x296838c: call   1e10ee0 <FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968391: mov    rdi,QWORD PTR [rsp+0x88]
    0x2968399: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296839e: mov    rdi,QWORD PTR [rsp+0x90]
    0x29683a6: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683ab: mov    rdi,QWORD PTR [rsp+0x98]
    0x29683b3: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683b8: mov    rdi,QWORD PTR [rsp+0xa0]
    0x29683c0: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683c5: mov    rdi,QWORD PTR [rsp+0xa8]
    0x29683cd: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683d2: mov    rdi,QWORD PTR [rsp+0xb0]
    0x29683da: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683df: mov    rdi,QWORD PTR [rsp+0xb8]
    0x29683e7: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683ec: mov    rdi,QWORD PTR [rsp+0xc0]
    0x29683f4: call   1e83940 <FAutoVariable<int, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x29683f9: mov    rdi,QWORD PTR [rsp+0xc8]
    0x2968401: call   1fa5fd0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968406: mov    rdi,QWORD PTR [rsp+0xd0]
    0x296840e: call   1ef3250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x2968413: mov    rdi,rbx
    0x2968416: call   1eb8150 <FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>::~FAutoVariable()@plt>
    0x296841b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2968420: call   1f76d40 <_Unwind_Resume@plt>
    0x2968425: mov    QWORD PTR [rsp+0x8],rax
    0x296842a: lea    rdi,[rsp+0x10]
    0x296842f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968434: jmp    2968318
    0x2968439: mov    QWORD PTR [rsp+0x8],rax
    0x296843e: jmp    2968318
    0x2968443: mov    QWORD PTR [rsp+0x8],rax
    0x2968448: jmp    2968320
    0x296844d: mov    QWORD PTR [rsp+0x8],rax
    0x2968452: lea    rdi,[rsp+0x10]
    0x2968457: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296845c: jmp    296832a
    0x2968461: mov    QWORD PTR [rsp+0x8],rax
    0x2968466: jmp    296832a
    0x296846b: mov    QWORD PTR [rsp+0x8],rax
    0x2968470: lea    rdi,[rsp+0x10]
    0x2968475: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296847a: jmp    2968334
    0x296847f: mov    QWORD PTR [rsp+0x8],rax
    0x2968484: jmp    2968334
    0x2968489: mov    QWORD PTR [rsp+0x8],rax
    0x296848e: lea    rdi,[rsp+0x10]
    0x2968493: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968498: jmp    296833e
    0x296849d: mov    QWORD PTR [rsp+0x8],rax
    0x29684a2: jmp    296833e
    0x29684a7: mov    QWORD PTR [rsp+0x8],rax
    0x29684ac: lea    rdi,[rsp+0x10]
    0x29684b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684b6: jmp    2968348
    0x29684bb: mov    QWORD PTR [rsp+0x8],rax
    0x29684c0: jmp    2968348
    0x29684c5: mov    QWORD PTR [rsp+0x8],rax
    0x29684ca: lea    rdi,[rsp+0x10]
    0x29684cf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684d4: jmp    2968352
    0x29684d9: mov    QWORD PTR [rsp+0x8],rax
    0x29684de: jmp    2968352
    0x29684e3: mov    QWORD PTR [rsp+0x8],rax
    0x29684e8: lea    rdi,[rsp+0x10]
    0x29684ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29684f2: jmp    296835c
    0x29684f7: mov    QWORD PTR [rsp+0x8],rax
    0x29684fc: jmp    296835c
    0x2968501: mov    QWORD PTR [rsp+0x8],rax
    0x2968506: lea    rdi,[rsp+0x10]
    0x296850b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968510: jmp    2968366
    0x2968515: mov    QWORD PTR [rsp+0x8],rax
    0x296851a: jmp    2968366
    0x296851f: mov    QWORD PTR [rsp+0x8],rax
    0x2968524: lea    rdi,[rsp+0x10]
    0x2968529: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296852e: jmp    2968370
    0x2968533: mov    QWORD PTR [rsp+0x8],rax
    0x2968538: jmp    2968370
    0x296853d: mov    QWORD PTR [rsp+0x8],rax
    0x2968542: lea    rdi,[rsp+0x10]
    0x2968547: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296854c: jmp    296837a
    0x2968551: mov    QWORD PTR [rsp+0x8],rax
    0x2968556: jmp    296837a
    0x296855b: mov    QWORD PTR [rsp+0x8],rax
    0x2968560: lea    rdi,[rsp+0x10]
    0x2968565: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296856a: jmp    2968384
    0x296856f: mov    QWORD PTR [rsp+0x8],rax
    0x2968574: jmp    2968384
    0x2968579: mov    QWORD PTR [rsp+0x8],rax
    0x296857e: lea    rdi,[rsp+0x10]
    0x2968583: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968588: jmp    2968391
    0x296858d: mov    QWORD PTR [rsp+0x8],rax
    0x2968592: jmp    2968391
    0x2968597: mov    QWORD PTR [rsp+0x8],rax
    0x296859c: lea    rdi,[rsp+0x10]
    0x29685a1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685a6: jmp    296839e
    0x29685ab: mov    QWORD PTR [rsp+0x8],rax
    0x29685b0: jmp    296839e
    0x29685b5: mov    QWORD PTR [rsp+0x8],rax
    0x29685ba: lea    rdi,[rsp+0x10]
    0x29685bf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685c4: jmp    29683ab
    0x29685c9: mov    QWORD PTR [rsp+0x8],rax
    0x29685ce: jmp    29683ab
    0x29685d3: mov    QWORD PTR [rsp+0x8],rax
    0x29685d8: lea    rdi,[rsp+0x10]
    0x29685dd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29685e2: jmp    29683b8
    0x29685e7: mov    QWORD PTR [rsp+0x8],rax
    0x29685ec: jmp    29683b8
    0x29685f1: mov    QWORD PTR [rsp+0x8],rax
    0x29685f6: lea    rdi,[rsp+0x10]
    0x29685fb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968600: jmp    29683c5
    0x2968605: mov    QWORD PTR [rsp+0x8],rax
    0x296860a: jmp    29683c5
    0x296860f: mov    QWORD PTR [rsp+0x8],rax
    0x2968614: lea    rdi,[rsp+0x10]
    0x2968619: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296861e: jmp    29683d2
    0x2968623: mov    QWORD PTR [rsp+0x8],rax
    0x2968628: jmp    29683d2
    0x296862d: mov    QWORD PTR [rsp+0x8],rax
    0x2968632: lea    rdi,[rsp+0x10]
    0x2968637: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296863c: jmp    29683df
    0x2968641: mov    QWORD PTR [rsp+0x8],rax
    0x2968646: jmp    29683df
    0x296864b: mov    QWORD PTR [rsp+0x8],rax
    0x2968650: lea    rdi,[rsp+0x10]
    0x2968655: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x296865a: jmp    29683ec
    0x296865f: mov    QWORD PTR [rsp+0x8],rax
    0x2968664: jmp    29683ec
    0x2968669: mov    QWORD PTR [rsp+0x8],rax
    0x296866e: lea    rdi,[rsp+0x10]
    0x2968673: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968678: jmp    29683f9
    0x296867d: mov    QWORD PTR [rsp+0x8],rax
    0x2968682: jmp    29683f9
    0x2968687: mov    QWORD PTR [rsp+0x8],rax
    0x296868c: lea    rdi,[rsp+0x10]
    0x2968691: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2968696: jmp    2968406
    0x296869b: mov    QWORD PTR [rsp+0x8],rax
    0x29686a0: jmp    2968406
    0x29686a5: mov    QWORD PTR [rsp+0x8],rax
    0x29686aa: lea    rdi,[rsp+0x10]
    0x29686af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29686b4: jmp    2968413
    0x29686b9: mov    QWORD PTR [rsp+0x8],rax
    0x29686be: jmp    2968413
    0x29686c3: mov    QWORD PTR [rsp+0x8],rax
    0x29686c8: lea    rdi,[rsp+0x10]
    0x29686cd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29686d2: mov    rdi,QWORD PTR [rsp+0x8]
    0x29686d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2967d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Drought
// XP2 pending 0x27334a0
c6::weather::Drought::~Drought() {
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
    throw "TODO: reconstruct 0x27334a0";
}
// XP2 pending 0x2975140
AutoVariableString c6::weather::Drought::toString() const {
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
    throw "TODO: reconstruct 0x2975140";
}
// XP2 pending 0x2730720
GameCore::Game::Climate::Drought & c6::weather::Drought::operator=(const GameCore::Game::Climate::Drought & rhs) {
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
    throw "TODO: reconstruct 0x2730720";
}
// XP2 pending 0x2730790
GameCore::Game::Climate::Drought & c6::weather::Drought::operator=(GameCore::Game::Climate::Drought && rhs) {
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
    throw "TODO: reconstruct 0x2730790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::DroughtModel
// XP2 pending 0x2730da0
c6::climate::DroughtModel::~DroughtModel() {
    /* XP2 assembly
    0x2730da0: ret
    */
    throw "TODO: reconstruct 0x2730da0";
}
// XP2 pending 0x2c87d80
int c6::climate::DroughtModel::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87d80: mov    rax,QWORD PTR [rdi]
    0x2c87d83: add    rdi,QWORD PTR [rax-0x18]
    0x2c87d87: jmp    1f52570 <GameCore::Game::Climate::ClimateData::GetNumDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c87d80";
}
// XP2 pending 0x2c87da0
int c6::climate::DroughtModel::GetNumDroughts() const {
    /* XP2 assembly
    0x2c87da0: mov    rax,QWORD PTR [rdi]
    0x2c87da3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87da7: jmp    1face50 <GameCore::Game::Climate::ClimateData::GetNumDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c87da0";
}
// XP2 pending 0x2c87db0
int c6::climate::DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87db0: mov    rax,QWORD PTR [rdi]
    0x2c87db3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87db7: jmp    1e7b7d0 <GameCore::Game::Climate::ClimateData::GetNumActiveDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c87db0";
}
// XP2 pending 0x2c87dc0
int c6::climate::DroughtModel::GetNumActiveDroughts() const {
    /* XP2 assembly
    0x2c87dc0: mov    rax,QWORD PTR [rdi]
    0x2c87dc3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87dc7: jmp    1e2e7e0 <GameCore::Game::Climate::ClimateData::GetNumActiveDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c87dc0";
}
// XP2 pending 0x2cb7490
const GameCore::Game::Climate::Drought * c6::climate::DroughtModel::GetActiveDroughtByIndex(int iDroughtIndex) const {
    /* XP2 assembly
    0x2cb7490: mov    rax,QWORD PTR [rdi]
    0x2cb7493: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7497: jmp    1ebcea0 <GameCore::Game::Climate::ClimateData::GetActiveDroughtByIndex(int) const@plt>
    */
    throw "TODO: reconstruct 0x2cb7490";
}
// XP2 pending 0x2cb74b0
const GameCore::Game::Climate::Drought * c6::climate::DroughtModel::GetActiveDroughtAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2cb74b0: mov    rax,QWORD PTR [rdi]
    0x2cb74b3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74b7: jmp    1f00440 <GameCore::Game::Climate::ClimateData::GetActiveDroughtAtPlot(int) const@plt>
    */
    throw "TODO: reconstruct 0x2cb74b0";
}
// XP2 pending 0x2cb74c0
GameCore::DroughtID c6::climate::DroughtModel::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2cb74c0: push   rbx
    0x2cb74c1: mov    rbx,rdi
    0x2cb74c4: mov    rax,QWORD PTR [rsi]
    0x2cb74c7: add    rsi,QWORD PTR [rax-0x18]
    0x2cb74cb: call   1ef8db0 <GameCore::Game::Climate::ClimateData::GetActiveDroughtIDAtPlot(int) const@plt>
    0x2cb74d0: mov    rax,rbx
    0x2cb74d3: pop    rbx
    0x2cb74d4: ret
    */
    throw "TODO: reconstruct 0x2cb74c0";
}
// XP2 pending 0x2c87dd0
uint c6::climate::DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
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
    throw "TODO: reconstruct 0x2c87dd0";
}
// XP2 pending 0x2cb74a0
uint c6::climate::DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2cb74a0: mov    rax,QWORD PTR [rdi]
    0x2cb74a3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74a7: jmp    1f86030 <GameCore::Game::Climate::ClimateData::GetDroughtPlots(GameCore::Game::Climate::Drought const&, eastl::vector<int, eastl::allocator>&) const@plt>
    */
    throw "TODO: reconstruct 0x2cb74a0";
}
// XP2 pending 0x2730d10
c6::climate::DroughtModel::DroughtModel() {
    /* XP2 assembly
    0x2730d10: mov    rax,QWORD PTR [rsi]
    0x2730d13: mov    QWORD PTR [rdi],rax
    0x2730d16: ret
    */
    throw "TODO: reconstruct 0x2730d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOff
// XP2 pending 0x2731e90
c6::weather::OneOff::~OneOff() {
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
    throw "TODO: reconstruct 0x2731e90";
}
// XP2 pending 0x29751d0
AutoVariableString c6::weather::OneOff::toString() const {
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
    throw "TODO: reconstruct 0x29751d0";
}
// XP2 pending 0x2730a40
GameCore::Game::Climate::OneOff & c6::weather::OneOff::operator=(const GameCore::Game::Climate::OneOff & rhs) {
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
    throw "TODO: reconstruct 0x2730a40";
}
// XP2 pending 0x2732430
GameCore::Game::Climate::OneOff & c6::weather::OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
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
    throw "TODO: reconstruct 0x2732430";
}
// XP2 pending 0x2974680
const char * c6::weather::OneOff::GetName() const {
    /* XP2 assembly
    0x2974680: add    rdi,0x38
    0x2974684: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2974680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Storm
// XP2 pending 0x2734ab0
c6::weather::Storm::~Storm() {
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
    throw "TODO: reconstruct 0x2734ab0";
}
// XP2 pending 0x29750b0
AutoVariableString c6::weather::Storm::toString() const {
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
    throw "TODO: reconstruct 0x29750b0";
}
// XP2 pending 0x2730510
GameCore::Game::Climate::Storm & c6::weather::Storm::operator=(const GameCore::Game::Climate::Storm & rhs) {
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
    throw "TODO: reconstruct 0x2730510";
}
// XP2 pending 0x2730580
GameCore::Game::Climate::Storm & c6::weather::Storm::operator=(GameCore::Game::Climate::Storm && rhs) {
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
    throw "TODO: reconstruct 0x2730580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::StormModel
// XP2 pending 0x2730db0
c6::climate::StormModel::~StormModel() {
    /* XP2 assembly
    0x2730db0: ret
    */
    throw "TODO: reconstruct 0x2730db0";
}
// XP2 pending 0x2c87c70
int c6::climate::StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87c70: mov    rax,QWORD PTR [rdi]
    0x2c87c73: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c77: jmp    1ef0740 <GameCore::Game::Climate::ClimateData::GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c87c70";
}
// XP2 pending 0x2c87c90
int c6::climate::StormModel::GetNumStorms() const {
    /* XP2 assembly
    0x2c87c90: mov    rax,QWORD PTR [rdi]
    0x2c87c93: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c97: jmp    1f04950 <GameCore::Game::Climate::ClimateData::GetNumStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c87c90";
}
// XP2 pending 0x2c87ca0
int c6::climate::StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87ca0: mov    rax,QWORD PTR [rdi]
    0x2c87ca3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87ca7: jmp    1e1b400 <GameCore::Game::Climate::ClimateData::GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c87ca0";
}
// XP2 pending 0x2c87cb0
int c6::climate::StormModel::GetNumActiveStorms() const {
    /* XP2 assembly
    0x2c87cb0: mov    rax,QWORD PTR [rdi]
    0x2c87cb3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87cb7: jmp    1e75ed0 <GameCore::Game::Climate::ClimateData::GetNumActiveStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c87cb0";
}
// XP2 pending 0x2cb74e0
const GameCore::Game::Climate::Storm * c6::climate::StormModel::GetStormByIndex(int iStormIndex) const {
    /* XP2 assembly
    0x2cb74e0: mov    rax,QWORD PTR [rdi]
    0x2cb74e3: add    rdi,QWORD PTR [rax-0x18]
    0x2cb74e7: jmp    1e1db10 <GameCore::Game::Climate::ClimateData::GetStormByIndex(int) const@plt>
    */
    throw "TODO: reconstruct 0x2cb74e0";
}
// XP2 pending 0x2cb7480
const GameCore::Game::Climate::Storm * c6::climate::StormModel::GetActiveStormByIndex(int iStormIndex) const {
    /* XP2 assembly
    0x2cb7480: mov    rax,QWORD PTR [rdi]
    0x2cb7483: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7487: jmp    1fb2590 <GameCore::Game::Climate::ClimateData::GetActiveStormByIndex(int) const@plt>
    */
    throw "TODO: reconstruct 0x2cb7480";
}
// XP2 pending 0x2c87cc0
GameCore::RandomEventTypes c6::climate::StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87cc0: mov    rax,QWORD PTR [rdi]
    0x2c87cc3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87cc7: jmp    1ee0660 <GameCore::Game::Climate::ClimateData::GetActiveStormTypeAtPlot(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c87cc0";
}
// XP2 pending 0x2c87cd0
GameCore::StormID c6::climate::StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87cd0: push   rbx
    0x2c87cd1: mov    rbx,rdi
    0x2c87cd4: mov    rax,QWORD PTR [rsi]
    0x2c87cd7: add    rsi,QWORD PTR [rax-0x18]
    0x2c87cdb: call   1f25640 <GameCore::Game::Climate::ClimateData::GetActiveStormIDAtPlot(int) const@plt>
    0x2c87ce0: mov    rax,rbx
    0x2c87ce3: pop    rbx
    0x2c87ce4: ret
    */
    throw "TODO: reconstruct 0x2c87cd0";
}
// XP2 pending 0x2c87cf0
GameCore::StormID c6::climate::StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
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
    throw "TODO: reconstruct 0x2c87cf0";
}
// XP2 pending 0x2c87d40
bool c6::climate::StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c87d40: push   rbp
    0x2c87d41: push   r14
    0x2c87d43: push   rbx
    0x2c87d44: sub    rsp,0x10
    0x2c87d48: mov    ebp,edx
    0x2c87d4a: mov    rbx,rdi
    0x2c87d4d: mov    rax,QWORD PTR [rbx]
    0x2c87d50: add    rbx,QWORD PTR [rax-0x18]
    0x2c87d54: lea    r14,[rsp+0x8]
    0x2c87d59: mov    rdi,r14
    0x2c87d5c: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c87d61: mov    rdi,rbx
    0x2c87d64: mov    rsi,r14
    0x2c87d67: mov    edx,ebp
    0x2c87d69: call   1f373c0 <GameCore::Game::Climate::ClimateData::IsStormRevealed(GameCore::StormID, GameCore::PlayerTypes) const@plt>
    0x2c87d6e: add    rsp,0x10
    0x2c87d72: pop    rbx
    0x2c87d73: pop    r14
    0x2c87d75: pop    rbp
    0x2c87d76: ret
    */
    throw "TODO: reconstruct 0x2c87d40";
}
// XP2 pending 0x2730d00
c6::climate::StormModel::StormModel() {
    /* XP2 assembly
    0x2730d00: mov    rax,QWORD PTR [rsi]
    0x2730d03: mov    QWORD PTR [rdi],rax
    0x2730d06: ret
    */
    throw "TODO: reconstruct 0x2730d00";
}
#endif // XP2 scaffold
