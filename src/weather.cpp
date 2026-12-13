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
    if (!in_range(storms, id)) return;
    storms[id].active = false;
    erase_first(active_storms, id);
}

// Linux XP2 RVA 0x296acb0
void Manager::SetDroughtInactive(Id id) {
    if (!in_range(droughts, id)) return;
    auto& site = droughts[id];
    site.active = false;
    if (site.yield_index)
        map_rules(events).climate.droughts.at(*site.yield_index).value().active = false;
    erase_first(active_droughts, id);
}

// Linux XP2 RVA 0x296add0
void Manager::SetOneOffInactive(Id id) {
    if (in_range(one_offs, id)) erase_first(active_one_offs, id);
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
        direction = GetStormDirection(plot, gameplay);
        name = GetStormName(plot, gameplay);
        Storm site{event.type, turn, plot, plot, direction, event.severity, {plot}, {}, name};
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
        const auto end = add(turn, AdjustWholeForGameSpeed(events.economic, row->duration));
        name = GetDroughtName(plot);
        Drought site{event.type, turn, plot, end, plot, event.severity, {}, name};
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
        OneOff site{event.type, turn, plot, event.severity};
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
        if (!in_range(droughts, id)) continue;
        const auto& site = droughts[id];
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
        if (!in_range(storms, id)) continue;
        auto& site = storms[id];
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
        if (!in_range(one_offs, id)) continue;
        const auto site = one_offs[id];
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
// XP2 pending 0x2730df0
c6::weather::Manager::~Manager() {
    throw "TODO: reconstruct 0x2730df0";
}
// XP2 pending 0x2967940
c6::weather::Manager::Manager() {
    throw "TODO: reconstruct 0x2967940";
}
// XP2 pending 0x2968d10
GameCore::FixedPoint c6::weather::Manager::GetCurrentAverageTemperature() const {
    throw "TODO: reconstruct 0x2968d10";
}
// XP2 pending 0x2c87e50
int c6::weather::Manager::GetCumulativeDeforestationPoints() const {
    throw "TODO: reconstruct 0x2c87e50";
}
// XP2 pending 0x2c87e60
GameCore::DeforestationTypes c6::weather::Manager::GetDeforestationType() const {
    throw "TODO: reconstruct 0x2c87e60";
}
// XP2 pending 0x2c87e70
int c6::weather::Manager::GetNextIceLossTurns() const {
    throw "TODO: reconstruct 0x2c87e70";
}
// XP2 pending 0x2c87e80
int c6::weather::Manager::GetNextSeaLevelRiseTurns() const {
    throw "TODO: reconstruct 0x2c87e80";
}
// XP2 pending 0x2969be0
bool c6::weather::Manager::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2969be0";
}
// XP2 pending 0x296a5f0
bool c6::weather::Manager::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x296a5f0";
}
// XP2 pending 0x296a8a0
bool c6::weather::Manager::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x296a8a0";
}
// XP2 pending 0x296a8f0
bool c6::weather::Manager::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x296a8f0";
}
// XP2 pending 0x2967d70
c6::weather::Manager::Manager(FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2967d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Drought
// XP2 pending 0x27334a0
c6::weather::Drought::~Drought() {
    throw "TODO: reconstruct 0x27334a0";
}
// XP2 pending 0x2975140
AutoVariableString c6::weather::Drought::toString() const {
    throw "TODO: reconstruct 0x2975140";
}
// XP2 pending 0x27338f0
c6::weather::Drought::Drought() {
    throw "TODO: reconstruct 0x27338f0";
}
// XP2 pending 0x273b950
c6::weather::Drought::Drought(const GameCore::Game::Climate::Drought &) {
    throw "TODO: reconstruct 0x273b950";
}
// XP2 pending 0x2733880
c6::weather::Drought::Drought(GameCore::Game::Climate::Drought &&) {
    throw "TODO: reconstruct 0x2733880";
}
// XP2 pending 0x2730720
GameCore::Game::Climate::Drought & c6::weather::Drought::operator=(const GameCore::Game::Climate::Drought & rhs) {
    throw "TODO: reconstruct 0x2730720";
}
// XP2 pending 0x2730790
GameCore::Game::Climate::Drought & c6::weather::Drought::operator=(GameCore::Game::Climate::Drought && rhs) {
    throw "TODO: reconstruct 0x2730790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::DroughtModel
// XP2 pending 0x2730da0
c6::climate::DroughtModel::~DroughtModel() {
    throw "TODO: reconstruct 0x2730da0";
}
// XP2 pending 0x2c87d80
int c6::climate::DroughtModel::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    throw "TODO: reconstruct 0x2c87d80";
}
// XP2 pending 0x2c87da0
int c6::climate::DroughtModel::GetNumDroughts() const {
    throw "TODO: reconstruct 0x2c87da0";
}
// XP2 pending 0x2c87db0
int c6::climate::DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    throw "TODO: reconstruct 0x2c87db0";
}
// XP2 pending 0x2c87dc0
int c6::climate::DroughtModel::GetNumActiveDroughts() const {
    throw "TODO: reconstruct 0x2c87dc0";
}
// XP2 pending 0x2cb7490
const GameCore::Game::Climate::Drought * c6::climate::DroughtModel::GetActiveDroughtByIndex(int iDroughtIndex) const {
    throw "TODO: reconstruct 0x2cb7490";
}
// XP2 pending 0x2cb74b0
const GameCore::Game::Climate::Drought * c6::climate::DroughtModel::GetActiveDroughtAtPlot(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2cb74b0";
}
// XP2 pending 0x2cb74c0
GameCore::DroughtID c6::climate::DroughtModel::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2cb74c0";
}
// XP2 pending 0x2c87dd0
uint c6::climate::DroughtModel::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    throw "TODO: reconstruct 0x2c87dd0";
}
// XP2 pending 0x2cb74a0
uint c6::climate::DroughtModel::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    throw "TODO: reconstruct 0x2cb74a0";
}
// XP2 pending 0x2730d10
c6::climate::DroughtModel::DroughtModel() {
    throw "TODO: reconstruct 0x2730d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOff
// XP2 pending 0x2731e90
c6::weather::OneOff::~OneOff() {
    throw "TODO: reconstruct 0x2731e90";
}
// XP2 pending 0x29751d0
AutoVariableString c6::weather::OneOff::toString() const {
    throw "TODO: reconstruct 0x29751d0";
}
// XP2 pending 0x27322c0
c6::weather::OneOff::OneOff() {
    throw "TODO: reconstruct 0x27322c0";
}
// XP2 pending 0x273bf50
c6::weather::OneOff::OneOff(const GameCore::Game::Climate::OneOff &) {
    throw "TODO: reconstruct 0x273bf50";
}
// XP2 pending 0x2732250
c6::weather::OneOff::OneOff(GameCore::Game::Climate::OneOff &&) {
    throw "TODO: reconstruct 0x2732250";
}
// XP2 pending 0x2730a40
GameCore::Game::Climate::OneOff & c6::weather::OneOff::operator=(const GameCore::Game::Climate::OneOff & rhs) {
    throw "TODO: reconstruct 0x2730a40";
}
// XP2 pending 0x2732430
GameCore::Game::Climate::OneOff & c6::weather::OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
    throw "TODO: reconstruct 0x2732430";
}
// XP2 pending 0x2974680
const char * c6::weather::OneOff::GetName() const {
    throw "TODO: reconstruct 0x2974680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Storm
// XP2 pending 0x2734ab0
c6::weather::Storm::~Storm() {
    throw "TODO: reconstruct 0x2734ab0";
}
// XP2 pending 0x29750b0
AutoVariableString c6::weather::Storm::toString() const {
    throw "TODO: reconstruct 0x29750b0";
}
// XP2 pending 0x2734f20
c6::weather::Storm::Storm() {
    throw "TODO: reconstruct 0x2734f20";
}
// XP2 pending 0x273b300
c6::weather::Storm::Storm(const GameCore::Game::Climate::Storm &) {
    throw "TODO: reconstruct 0x273b300";
}
// XP2 pending 0x2734e80
c6::weather::Storm::Storm(GameCore::Game::Climate::Storm &&) {
    throw "TODO: reconstruct 0x2734e80";
}
// XP2 pending 0x2730510
GameCore::Game::Climate::Storm & c6::weather::Storm::operator=(const GameCore::Game::Climate::Storm & rhs) {
    throw "TODO: reconstruct 0x2730510";
}
// XP2 pending 0x2730580
GameCore::Game::Climate::Storm & c6::weather::Storm::operator=(GameCore::Game::Climate::Storm && rhs) {
    throw "TODO: reconstruct 0x2730580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::StormModel
// XP2 pending 0x2730db0
c6::climate::StormModel::~StormModel() {
    throw "TODO: reconstruct 0x2730db0";
}
// XP2 pending 0x2c87c70
int c6::climate::StormModel::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    throw "TODO: reconstruct 0x2c87c70";
}
// XP2 pending 0x2c87c90
int c6::climate::StormModel::GetNumStorms() const {
    throw "TODO: reconstruct 0x2c87c90";
}
// XP2 pending 0x2c87ca0
int c6::climate::StormModel::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    throw "TODO: reconstruct 0x2c87ca0";
}
// XP2 pending 0x2c87cb0
int c6::climate::StormModel::GetNumActiveStorms() const {
    throw "TODO: reconstruct 0x2c87cb0";
}
// XP2 pending 0x2cb74e0
const GameCore::Game::Climate::Storm * c6::climate::StormModel::GetStormByIndex(int iStormIndex) const {
    throw "TODO: reconstruct 0x2cb74e0";
}
// XP2 pending 0x2cb7480
const GameCore::Game::Climate::Storm * c6::climate::StormModel::GetActiveStormByIndex(int iStormIndex) const {
    throw "TODO: reconstruct 0x2cb7480";
}
// XP2 pending 0x2c87cc0
GameCore::RandomEventTypes c6::climate::StormModel::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2c87cc0";
}
// XP2 pending 0x2c87cd0
GameCore::StormID c6::climate::StormModel::GetActiveStormIDAtPlot(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2c87cd0";
}
// XP2 pending 0x2c87cf0
GameCore::StormID c6::climate::StormModel::GetNextActiveStorm(const GameCore::StormID kID) const {
    throw "TODO: reconstruct 0x2c87cf0";
}
// XP2 pending 0x2c87d40
bool c6::climate::StormModel::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c87d40";
}
// XP2 pending 0x2730d00
c6::climate::StormModel::StormModel() {
    throw "TODO: reconstruct 0x2730d00";
}
#endif // XP2 scaffold
