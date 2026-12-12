#include "c6/movement.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <stdexcept>

namespace c6::movement {
namespace {

using std::int32_t;
using std::uint32_t;

constexpr int32_t q8(int32_t whole) {
    return static_cast<int32_t>(static_cast<uint32_t>(whole) << 8);
}

int32_t add(int32_t a, int32_t b) {
    return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b));
}

int32_t subtract(int32_t a, int32_t b) {
    return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
}

// XP2 converts the two parts separately, then masks the fraction to one byte.
// Invalid CVTTSS2SI results contribute zero after the shift and mask.
int32_t route_q8(float value) {
    if (!(value >= -0x1p31f && value < 0x1p31f)) {
        return 0;
    }
    const float whole = std::floor(value);
    const float fraction = (value - whole) * 256.0f;
    return q8(static_cast<int32_t>(whole)) | (static_cast<int32_t>(fraction) & 255);
}

bool usable(const Plot& plot) {
    return plot.route && !plot.route->pillaged;
}

bool requires_embark(const Plot& plot) {
    return plot.water && !(plot.has_city_attributes && plot.city_domain_valid);
}

template <class Query>
int32_t formation_moves(const Formation& formation, const Units& units, int32_t initial,
                        Query query) {
    int32_t minimum = initial;
    int32_t escort = 0;
    for (const auto id : formation.members) {
        const auto found = units.find(id);
        if (found == units.end()) {
            continue;
        }
        const auto& unit = found->second;
        const auto value = query(unit);
        minimum = std::min(minimum, value);
        if (unit.escort_mobility) {
            escort = std::max(escort, value);
        }
    }
    return std::max(minimum, escort);
}

template <class Predicate>
bool ignores(const Formation& formation, const Units& units, Predicate predicate) {
    bool all = true;
    for (const auto id : formation.members) {
        const auto found = units.find(id);
        if (found == units.end()) {
            continue;
        }
        if (!predicate(found->second)) {
            all = false;
        } else if (found->second.escort_mobility) {
            return true;
        }
    }
    return all;
}

void require_members(const Formation& formation, const Units& units) {
    for (const auto id : formation.members) {
        if (!units.contains(id)) {
            throw std::invalid_argument("Formation attribute update requires all members");
        }
    }
}

}  // namespace

bool Grid::IsAdjacentPlotCoord(PlotCoord first, PlotCoord second) const {
    for (int32_t direction = 0; direction < 6; ++direction) {
        if (Map::GetAdjacentPlotCoord(first, direction, width, height, wrap_x, wrap_y) == second) {
            return true;
        }
    }
    return false;
}

int32_t Plot::GetMovementCost(int32_t city_cost) const {
    if (city) {
        return city_cost;
    }
    if (!terrain_cost) {
        return std::numeric_limits<int32_t>::max();
    }
    return add(add(*terrain_cost, feature_change.value_or(0)), improvement_change.value_or(0));
}

void Values::ChangeRegularCost(int32_t delta_q8) {
    regular_q8 = add(regular_q8, delta_q8);
}

void Values::ChangeToPlotExitCost(int32_t delta_q8) {
    to_plot_exit_q8 = add(to_plot_exit_q8, delta_q8);
}

void Values::UpdateHardMinimumCost(int32_t cost_q8) {
    hard_minimum_q8 = std::max(hard_minimum_q8, cost_q8);
}

void Values::UpdateSoftMaximumCost(int32_t cost_q8) {
    soft_maximum_q8 = std::min(soft_maximum_q8, cost_q8);
}

int32_t Values::GetFinalCost() const {
    const auto cost = std::max(std::min(regular_q8, soft_maximum_q8), hard_minimum_q8);
    return cost > 0 ? cost : q8(1);
}

int32_t Values::GetToPlotExitCost() const {
    return to_plot_exit_q8;
}

bool Step::IsRiverCrossing() const {
    return !from.water && !to.water && !from.city && !to.city && river_in_direction;
}

bool Step::IsBridgeBetweenPlots() const {
    return IsRiverCrossing() && usable(from) && from.route->bridged
        && usable(to) && to.route->bridged;
}

void Step::ToPlotCity(Values& values) const {
    if (to.city) {
        values.UpdateSoftMaximumCost(q8(parameters.city_cost));
    }
}

void Step::ToPlotTerrain(Values& values) const {
    if (to.terrain_cost) {
        values.ChangeRegularCost(q8(ignore.terrain ? 1 : *to.terrain_cost));
    }
}

void Step::ToPlotFeature(Values& values) const {
    if (to.feature_change && !ignore.feature) {
        values.ChangeRegularCost(q8(*to.feature_change));
    }
}

void Step::ToPlotImprovement(Values& values) const {
    if (to.improvement_change) {
        values.ChangeRegularCost(q8(*to.improvement_change));
    }
}

void Step::AlongRoute(Values& values) const {
    if (!usable(to) || !usable(from) || (IsRiverCrossing() && !IsBridgeBetweenPlots())
        || !from.route->cost || !to.route->cost) {
        return;
    }
    const float source = *from.route->cost;
    const float destination = *to.route->cost;
    values.UpdateSoftMaximumCost(route_q8(destination > source ? destination : source));
}

void Step::CrossingRiver(Values& values) const {
    if (IsRiverCrossing() && !ignore.rivers) {
        values.ChangeRegularCost(q8(parameters.river_cost));
    }
}

void Step::CrossingPortal(Values& values) const {
    if (!grid.IsAdjacentPlotCoord(to.location, from.location) && portal_has_exit) {
        values.ChangeRegularCost(q8(parameters.portal_cost));
    }
}

void Step::CrossShore(Values& values) const {
    // Both district checks use source completion. The destination replaces the source.
    const bool free = from.district_complete
        && to.district_free_embark.value_or(from.district_free_embark.value_or(false));
    if (!free && !ignore.shores) {
        values.ChangeRegularCost(q8(parameters.embark_cost));
    }
    const auto base = q8(moves.base);
    if (base < moves.remaining_q8) {
        values.ChangeToPlotExitCost(subtract(moves.remaining_q8, base));
    }
}

void Step::Embarking(Values& values) const {
    if (can_embark && requires_embark(to) && !from.water) {
        CrossShore(values);
    }
}

void Step::Disembarking(Values& values) const {
    if (can_embark && requires_embark(from) && !to.water) {
        CrossShore(values);
    }
}

void Step::ApplyMovementRules(Values& values) const {
    ToPlotCity(values);
    ToPlotTerrain(values);
    ToPlotFeature(values);
    ToPlotImprovement(values);
    AlongRoute(values);
    CrossingRiver(values);
    CrossingPortal(values);
    Embarking(values);
    Disembarking(values);
}

int32_t Step::MovementCostNoZOC() const {
    Values values;
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

int32_t Step::MovementCost(bool slowed_by_zoc, uint32_t flags) const {
    Values values;
    return MovementCost(values, 0, ZoneOfControl::query, slowed_by_zoc, flags);
}

int32_t Step::MovementCost(Values& values, int32_t exit_moves_q8, ZoneOfControl selector,
                           bool slowed_by_zoc, uint32_t flags) const {
    const bool slowed = (flags & (1u << 11)) == 0 && (selector == ZoneOfControl::slowed
        || (selector == ZoneOfControl::query && slowed_by_zoc));
    const auto penalty = moves.remaining_q8 > 0 ? moves.remaining_q8 : moves.maximum_q8;
    values.UpdateHardMinimumCost(slowed ? penalty : exit_moves_q8);
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

// Linux XP2 RVA 0x2c43140
int32_t Formation::IsValidLocation(const Units& owner_units, const PlotCoord& location,
        uint32_t options, PlotCoord* result, int32_t range, PlacementFilter filter,
        const UnitPlacement& validate) const {
    const auto count = static_cast<uint32_t>(members.size());
    for (uint32_t i = 0; i < count; ++i) {
        const auto found = owner_units.find(members[i]);
        if (found == owner_units.end()) {
            continue;
        }
        const auto status = validate(found->second, location, options, result, range, filter);
        if (status != 1) {
            return status;
        }
    }
    return 1;
}

// Linux XP2 RVA 0x29455b0
uint32_t MoveOptionsToPlacementValidateOptions(uint32_t flags) {
    return ((flags & 4u) << 1) | ((flags >> 4) & 3u) | ((flags >> 6) & 0x80u);
}

// Linux XP2 RVA 0x2946400
bool PathSearch::PathDest(PlotCoord location) const {
    return location == destination;
}

// Linux XP2 RVA 0x2946440
bool PathSearch::PathDestValid(PlotCoord location, bool has_formation) const {
    if (!has_formation || ((flags & 0x4000) && !queries.visible(location))) {
        return true;
    }
    return queries.placement(location, MoveOptionsToPlacementValidateOptions(flags)) == 1;
}

// Linux XP2 RVA 0x2948fc0
int32_t PathSearch::PathHeuristic(PlotCoord from, PlotCoord to, int32_t edge_q8) const {
    const auto distance = Map::GetPlotDistance(from, to, grid.width, grid.height,
                                               grid.wrap_x, grid.wrap_y);
    const auto factor = edge_q8 < 0 ? 1000 : std::min(edge_q8 / 256, 1000);
    return static_cast<int32_t>(static_cast<uint32_t>(distance) * static_cast<uint32_t>(factor));
}

// Linux XP2 RVA 0x2949230
void PathSearch::PathNodeInitializeCache(const PathNode* parent, PathNode& child) const {
    auto& c = child.cache;
    if (c.initialized) {
        return;
    }
    const auto to = child.location();
    c.initialized = true;
    c.visible = queries.visible(to);
    c.friendly = static_cast<std::uint16_t>(queries.friendly_count(to) - (to == origin));
    c.mountain = queries.mountain(to);
    c.impassable = queries.impassable(to) && !c.mountain;
    c.water = queries.water(to);
    c.valid_location = queries.placement(to, 1) == 1;
    c.valid_stop = c.valid_location;
    c.revealed = queries.revealed(to);
    c.full = c.friendly >= unit_limit;
    c.foreign_city = c.enemy_city = c.foreign_district = c.enemy_district = false;
    c.feature_blocks = false;
    if (c.visible) {
        const auto units = queries.occupants(to);
        if (units.city_owner != -1 && units.city_owner != owner) {
            c.enemy_city = queries.at_war(owner, units.city_owner);
            c.foreign_city = !c.enemy_city;
        }
        const auto district = units.defensible_district_owner;
        if (district && *district != owner) {
            c.enemy_district = queries.at_war(owner, *district);
            c.foreign_district = !c.enemy_district;
        }
        c.enemy_unit = units.enemy_unit;
        c.enemy_obstructs = units.enemy_obstructs;
        if (const auto feature = queries.feature(to)) {
            if (const auto rule = feature->first_movement) {
                c.feature_blocks = !rule->passthrough && !(rule->destination && PathDest(to));
            } else {
                // Danger is skipped when either axis matches.
                c.feature_blocks = feature->danger > 0 && to.x != destination.x
                    && to.y != destination.y && (!human || automated);
            }
        }
    } else {
        c.enemy_unit = c.enemy_obstructs = false;
    }
    c.remembered_water = (c.revealed || (parent && parent->cache.revealed))
        ? c.water : parent && parent->cache.remembered_water;
}

// Linux XP2 RVA 0x2945790
void PathSearch::CalculateMovementPoints(const PathNode* parent, const PathNode& child) {
    if (last.parent == parent && last.child == &child) {
        return;
    }
    if (!parent) {
        last = {nullptr, &child, 0, starting_q8, 0, 1};
        return;
    }
    const auto from = parent->location();
    const auto to = child.location();
    const bool revealed = parent->cache.revealed || child.cache.revealed;
    const bool water = revealed ? queries.water(to) : parent->cache.remembered_water;
    auto turn = parent->turn;
    auto available = parent->remaining_q8;
    auto selector = ZoneOfControl::query;
    bool slowed = false;
    if (available <= 0) {
        turn = add(turn, 1);
        slowed = queries.renewal_zoc(from, to);
        selector = slowed ? ZoneOfControl::slowed : ZoneOfControl::clear;
        const bool renew_naval = slowed ? queries.water(from) : water;
        available = q8(renew_naval ? naval_base : land_base);
    }
    int32_t cost = parent->exit_q8;
    int32_t exit = 0;
    if (revealed) {
        auto step = queries.edge(from, to);
        step.moves = {water ? naval_base : land_base, q8(maximum), available};
        if (selector == ZoneOfControl::query && !(flags & 0x800)) {
            slowed = queries.slowed_by_zoc(from, to);
        }
        Values values;
        cost = add(cost, step.MovementCost(values, 0, selector, slowed, flags));
        exit = values.GetToPlotExitCost();
    } else if (cost == 0) {
        cost = q8(1);
    }
    auto remaining = subtract(available, cost);
    if (remaining < 0) {
        remaining = exit = 0;
        if (parent->turn == turn && !(from == origin && (flags & 0x100))) {
            turn = add(turn, 1);
        } else if (available > 0) {
            cost = available;
        } else if (cost <= 0) {
            cost = q8(1);
        }
    }
    last = {parent, &child, cost, remaining, exit, turn};
}

// Linux XP2 RVA 0x2945c40
bool PathSearch::PathAdd(const PathNode* parent, PathNode& child, int32_t event) {
    if (event != 5) {
        CalculateMovementPoints(parent, child);
        child.remaining_q8 = last.remaining_q8;
        child.turn = last.turn;
        child.exit_q8 = last.exit_q8;
    }
    return true;
}

// Linux XP2 RVA 0x2946a80
bool PathSearch::PathValid(const PathNode* parent, PathNode& child) {
    PathNodeInitializeCache(parent, child);
    CalculateMovementPoints(parent, child);
    if (!parent) {
        return true;
    }
    const auto to = child.location();
    const auto& c = child.cache;
    if (to == origin || c.feature_blocks) {
        return false;
    }
    const auto from = parent->location();
    const auto territory = queries.plot_owner(from);
    const bool manual = human && !automated;
    const bool unrestricted = (flags & 4) != 0;

    // Start with the proposed edge. The child may still link to a different parent.
    int32_t next_turn = -1;
    bool obstruction = false;
    const PathNode* node = &child;
    auto turn = last.turn;
    bool first = true;
    while (node) {
        const bool destination_node = PathDest(node->location());
        const auto& stop = node->cache;
        if ((next_turn != -1 || destination_node) && (turn != next_turn || obstruction)) {
            if (stop.visible) {
                if (!(stop.enemy_city && can_attack) && stop.friendly >= unit_limit
                    && !unrestricted && (!(flags & 0x1000) || turn < 2)) {
                    if (destination_node) {
                        abort = true;
                    }
                    return false;
                }
                if ((stop.mountain || stop.impassable)
                    && (!stop.valid_stop || (!unrestricted && !manual))) {
                    return false;
                }
                if ((flags & 0x80) && stop.water) {
                    return false;
                }
            }
            if (!unrestricted && stop.foreign_city) {
                return false;
            }
        }
        obstruction = stop.enemy_city || (stop.enemy_unit && stop.enemy_obstructs);
        next_turn = turn;
        node = first ? parent : node->parent;
        first = false;
        if (node) {
            turn = node->turn;
        }
    }

    const auto& p = parent->cache;
    if (c.revealed && (includes_land || includes_naval)) {
        if (includes_land && c.water != p.water) {
            const bool allowed = c.water ? queries.can_embark(from, to)
                : queries.can_disembark(from, to, (flags & 0x2000) != 0);
            if (!allowed) {
                return false;
            }
        } else if (!c.valid_location) {
            return false;
        }
    }
    if (domain != 1) {
        const bool attack = can_attack && ((flags & 0x10)
            ? destination.x == -9999 || destination.y == -9999 || PathDest(to)
            : (flags & 0x1000) && last.turn > 1);
        if (!attack && (c.enemy_city || c.enemy_district || c.enemy_unit)) {
            return false;
        }
        if (can_attack && !unrestricted && c.enemy_unit && grid.IsAdjacentPlotCoord(origin, to)
            && c.enemy_obstructs && p.full) {
            return false;
        }
    }
    if (territory != -1) {
        if ((flags & 2) && queries.at_war(territory, owner)) {
            return false;
        }
        if (tribe >= 0 && queries.clans_active() && queries.bribe_turns(tribe, territory) > 0) {
            return false;
        }
    }
    if (((flags & 8) || automated) && parent->turn <= 1 && queries.influence(to) > 0) {
        return false;
    }
    if ((flags & 0x8000) && parent->turn <= 1 && c.water && queries.influence(to) > 0) {
        return false;
    }
    if (!(flags & 1) || from == origin) {
        return true;
    }
    return p.revealed && (territory == owner || territory == -1
        || !queries.enforces_borders(territory) || queries.at_war(territory, owner)
        || queries.open_borders_from(owner, territory));
}

// Linux XP2 RVA 0x294ae50
int32_t AddClamped(int32_t a, int32_t b, bool* overflow) {
    const auto sum = static_cast<std::int64_t>(a) + b;
    const auto result = std::clamp<std::int64_t>(sum, INT32_MIN, INT32_MAX);
    if (overflow && result != sum) {
        *overflow = true;
    }
    return static_cast<int32_t>(result);
}

// Partial. Visibility, layer, religion and destination-specific world queries
// are bound by the caller. IncludesUnitOfDomain requires a complete formation.
// Linux XP2 RVA 0x2947210
void PathSearch::PathInitialize(const PathFormation& input) {
    const auto& formation = *input.formation;
    owner = input.owner;
    includes_land = formation.IncludesUnitOfDomain(input.units, 2);
    includes_naval = formation.IncludesUnitOfDomain(input.units, 0);
    const bool air = formation.IncludesUnitOfDomain(input.units, 1);
    const bool hover = formation.IncludesUnitOfDomain(input.units, 4);
    ignores_zoc = formation.ignores_zoc;
    tribe = input.tribe;
    embarked = automated = can_attack = false;
    maximum = 0;
    unit_limit = input.unit_limit;
    human = input.human;
    base_moves.fill(INT32_MAX);
    for (const auto id : formation.members) {
        const auto found = input.units.find(id);
        if (found == input.units.end()) {
            continue;
        }
        const auto& unit = found->second;
        embarked |= unit.embarked;
        automated |= queries.is_automated(id);
        can_attack |= unit.can_attack;
        maximum = std::min(maximum, unit.GetMaxMoves());
        for (int32_t i = 0; i < 5; ++i) {
            base_moves[i] = std::min(base_moves[i], unit.GetBaseMoves(i));
        }
    }
    land_base = base_moves[2];
    naval_base = base_moves[0];
    if (includes_naval || embarked) {
        domain = 0;
    } else if (includes_land) {
        domain = 2;
    } else if (air) {
        domain = 1;
    } else if (hover) {
        domain = 4;
    }
    last = {};
    starting_q8 = formation.GetMovesRemaining();
}

// Linux XP2 RVA 0x2946520
int32_t PathSearch::PathCost(const PathNode& parent, const PathNode& child) {
    CalculateMovementPoints(&parent, child);
    const auto from = parent.location();
    const auto to = child.location();
    const bool water = queries.water(to);
    const bool explore = flags & 0x40;
    const bool automatic = !human || automated;
    const bool revealed = child.cache.revealed;
    auto score = static_cast<int32_t>(static_cast<uint32_t>(last.cost_q8) * 1000u);
    const auto charge = [&](int32_t points) { score = add(score, q8(points)); };
    if (last.remaining_q8 <= 0) {
        charge(4);
        if (revealed) {
            if (includes_land && !queries.water(from) && water && !queries.can_embark(from, to)) {
                charge(1000000);
            }
            if (includes_land && queries.water(from) && !water &&
                !queries.can_disembark(from, to, flags & 0x2000)) {
                charge(1000000);
            }
            if (explore && !queries.hills(to)) {
                charge(300);
            }
            // Repeat the full-width lookup. The node cache retains only 16 bits.
            if (unit_limit && !(flags & 4) && queries.friendly_count(to) >= unit_limit) {
                charge(1000000);
            }
            if (queries.mountain(to) && automatic) {
                charge(1000000);
            }
            if (queries.canyon(to) && automatic) {
                charge(1000000);
            }
            if (queries.plot_owner(to) != owner) {
                charge(3);
            }
        }
    }
    if (explore) {
        const auto count = queries.adjacent_nonrevealed(to);
        const auto unseen = !queries.revealed(to);
        charge(static_cast<int32_t>((7u - static_cast<uint32_t>(count) - unseen) * 10u));
    }
    if (revealed && includes_land && water && automatic) {
        charge(1000);
    }
    charge(revealed || explore ? 2 : 3);
    return score;
}

// Linux XP2 RVA 0x2947510
int32_t PathSearch::PathNodeExtraChildrenCount(const PathNode& node) const {
    return includes_naval ? 0 : static_cast<int32_t>(queries.portal_exits(node.location()).size());
}

// Linux XP2 RVA 0x2947550
bool PathSearch::PathNodeGetExtraChildren(const PathNode& node, int32_t index, PlotCoord& out) const {
    const auto exits = queries.portal_exits(node.location());
    if (index < 0 || static_cast<std::size_t>(index) >= exits.size()) {
        return false;
    }
    out = exits[index];
    return true;
}

// Linux XP2 RVA 0x2a52210
void PathNode::Clear() {
    parent = nullptr;
    total_q8 = known_q8 = exit_q8 = heuristic = remaining_q8 = turn = 0;
    status = Status::unseen;
    children.clear();
    cache.initialized = false;
}

// Linux XP2 RVA 0x2a51490
void PathNode::PushChild(const PathNode& child) {
    children.push_back(static_cast<std::uint16_t>((static_cast<uint32_t>(child.x) << 8)
                                                 | (child.y & 255)));
}

// Local storage for the normal and partial node grids. Keep addresses stable.
TwoLayer::TwoLayer(Grid grid, Execution host) : execution(host) {
    if (grid.width < 1 || grid.height < 1 || grid.width > 32768 || grid.height > 32768) {
        throw std::invalid_argument("Pathfinder dimensions must fit signed node coordinates");
    }
    path.grid = grid;
    path.origin = {-1, -1};
    normal_nodes.reserve(grid.width * grid.height);
    for (int32_t x = 0; x < grid.width; ++x) {
        for (int32_t y = 0; y < grid.height; ++y) {
            normal_nodes.push_back({static_cast<std::int16_t>(x), static_cast<std::int16_t>(y)});
        }
    }
    partial_nodes = normal_nodes;
}

// Linux XP2 RVA 0x2a521f0
bool TwoLayer::isValid(PlotCoord p) const {
    return p.x >= 0 && p.y >= 0 && p.x < path.grid.width && p.y < path.grid.height;
}

// Linux XP2 RVA 0x2a523f0
int32_t TwoLayer::xRange(int32_t x) const {
    const auto width = path.grid.width;
    return !path.grid.wrap_x ? x : x < 0 ? x % width + width : x % width;
}

// Linux XP2 RVA 0x2a523c0
int32_t TwoLayer::yRange(int32_t y) const {
    const auto height = path.grid.height;
    return !path.grid.wrap_y ? y : y < 0 ? y % height + height : y % height;
}

PathNode& TwoLayer::normal(PlotCoord p) {
    return normal_nodes.at(p.x * path.grid.height + p.y);
}

// Linux XP2 RVA 0x2a54180
PathNode& TwoLayer::GetPartialMoveNode(PlotCoord p) {
    return partial_nodes.at(p.x * path.grid.height + p.y);
}

// Linux XP2 RVA 0x29455e0
bool TwoLayer::PathNodeAdd(const PathNode& node, int32_t event) {
    const auto to = node.location();
    if (static_cast<uint32_t>(event) > 1 || node.remaining_q8 <= 0 || path.PathDest(to)) {
        return true;
    }
    if ((path.flags & 4) && !path.queries.mountain(to) && !path.queries.canyon(to)) {
        return true;
    }
    auto& partial = GetPartialMoveNode(to);
    partial.remaining_q8 = 0;
    partial.turn = node.turn;
    partial.heuristic = node.heuristic;
    const auto penalty = static_cast<int32_t>(static_cast<uint32_t>(node.remaining_q8) * 1000u);
    partial.known_q8 = AddClamped(node.known_q8, penalty);
    partial.total_q8 = node.total_q8;
    partial.exit_q8 = node.exit_q8;
    partial.parent = node.parent;
    partial.cache = node.cache;
    AddToOpen(partial);
    return true;
}

// Linux XP2 RVA 0x2a517c0
void TwoLayer::AddToOpen(PathNode& node) {
    node.status = PathNode::Status::open;
    auto pos = open.begin();
    const auto key = [](const PathNode& n) { return std::pair{n.total_q8, n.known_q8}; };
    if (!open.empty() && !(key(node) < key(*open.front()))) {
        const auto distance = [&](const PathNode& end) {
            return std::fabs(static_cast<float>(subtract(node.total_q8, end.total_q8)) / 256.0f);
        };
        if (key(node) > key(*open.back())) {
            pos = open.end();
        } else if (distance(*open.front()) > distance(*open.back())) {
            pos = open.end();
            while (pos != open.begin() && key(node) < key(**std::prev(pos))) {
                --pos;
            }
        } else {
            while (pos != open.end() && key(node) > key(**pos)) {
                ++pos;
            }
        }
    }
    const bool at_head = pos == open.begin();
    open.insert(pos, &node);
    PathNodeAdd(node, at_head ? 1 : 0);
}

// Linux XP2 RVA 0x2a514d0
void TwoLayer::UpdateOpenNode(PathNode& node) {
    auto current = std::find(open.begin(), open.end(), &node);
    if (current == open.end()) {
        throw std::logic_error("Missing open node");
    }
    auto pos = current;
    while (pos != open.begin() && node.total_q8 < (*std::prev(pos))->total_q8) {
        --pos;
    }
    open.splice(pos, open, current);
}

// Linux XP2 RVA 0x2a50de0
PathNode* TwoLayer::GetBest() {
    if (open.empty()) {
        return nullptr;
    }
    auto* node = open.front();
    open.pop_front();
    PathNodeAdd(*node, 2);
    node->status = PathNode::Status::closed;
    closed.push_back(node);
    PathNodeAdd(*node, 3);
    return node;
}

// Linux XP2 RVA 0x2a51bf0
void TwoLayer::Push(PathNode& node) {
    if (std::find(pending.begin(), pending.end(), &node) == pending.end()) {
        pending.push_back(&node);
    }
}

// Linux XP2 RVA 0x2a51c50
PathNode* TwoLayer::Pop() {
    if (pending.empty()) {
        return nullptr;
    }
    auto* result = pending.back();
    pending.pop_back();
    return result;
}

// Linux XP2 RVA 0x2a515b0
void TwoLayer::UpdateParents(PathNode& start) {
    for (auto* parent = &start; parent; parent = Pop()) {
        for (const auto packed : parent->children) {
            auto& child = normal({packed >> 8, packed & 255});
            const auto known = AddClamped(parent->known_q8, path.PathCost(*parent, child));
            if (known < child.known_q8 && parent->parent != &child) {
                child.known_q8 = known;
                child.total_q8 = AddClamped(known, q8(child.heuristic));
                child.parent = parent;
                if (child.status == PathNode::Status::open) {
                    UpdateOpenNode(child);
                }
                path.PathAdd(parent, child, 3);
                Push(child);
            }
        }
    }
}

// Linux XP2 RVA 0x2a51150
void TwoLayer::LinkChild(PathNode& parent, PathNode& child) {
    const auto known = AddClamped(parent.known_q8, path.PathCost(parent, child));
    path.PathAdd(&parent, child, 5);
    if (child.status != PathNode::Status::unseen) {
        parent.PushChild(child);
        if (known >= child.known_q8) {
            return;
        }
        child.parent = &parent;
        child.known_q8 = known;
        child.total_q8 = AddClamped(known, q8(child.heuristic));
        if (child.status == PathNode::Status::open) {
            UpdateOpenNode(child);
            path.PathAdd(&parent, child, 1);
        } else {
            path.PathAdd(&parent, child, 2);
            UpdateParents(child);
        }
        return;
    }
    child.parent = &parent;
    child.known_q8 = known;
    child.heuristic = heuristic
        ? (path.*heuristic)(child.location(), path.destination, subtract(known, parent.known_q8))
        : 0;
    child.total_q8 = AddClamped(known, q8(child.heuristic));
    path.PathAdd(&parent, child, 4);
    AddToOpen(child);
    parent.PushChild(child);
}

// Linux XP2 RVA 0x2a50eb0
void TwoLayer::CreateChildren(PathNode& parent) {
    const auto visit = [&](PlotCoord p) {
        if (isValid(p)) {
            auto& child = normal(p);
            if (path.PathValid(&parent, child)) {
                LinkChild(parent, child);
            }
        }
    };
    constexpr PlotCoord offsets[] = {{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    const auto q = parent.x - (parent.y >> 1);
    for (const auto delta : offsets) {
        // Range the axial row before converting back to offset coordinates.
        const auto y = yRange(parent.y + delta.y);
        visit({xRange(q + delta.x + (y >> 1)), y});
        if (path.abort) {
            return;
        }
    }
    const auto count = path.PathNodeExtraChildrenCount(parent);
    for (int32_t i = 0; i < count; ++i) {
        PlotCoord exit;
        if (!path.PathNodeGetExtraChildren(parent, i, exit)) {
            throw std::logic_error("Portal exits changed during path generation");
        }
        visit(exit);
        if (path.abort) {
            return;
        }
    }
}

// Linux XP2 RVA 0x2a50d70
int32_t TwoLayer::Step() {
    last_node = GetBest();
    if (last_node) {
        CreateChildren(*last_node);
        if (path.abort) {
            last_node = nullptr;
        }
    }
    return last_node ? static_cast<int32_t>(path.PathDest(last_node->location())) : -1;
}

// Partial. Formation callback configuration. PathUninitialize (0x2947500) is empty.
// Linux XP2 RVA 0x2a50940
bool TwoLayer::GenerateInstancePath(const PathFormation& input, PlotCoord from, PlotCoord to,
                                    uint32_t flags, bool reuse) {
    reuse = reuse && !force_reset && from == path.origin && flags == path.flags;
    path.destination = to;
    path.origin = from;
    path.flags = flags;
    path.PathInitialize(input);
    if (!isValid(from)) {
        return false;
    }
    if (!reuse) {
        for (auto* node : open) {
            node->Clear();
        }
        open.clear();
        for (auto* node : closed) {
            node->Clear();
        }
        closed.clear();
        for (auto& node : normal_nodes) {
            node.cache.initialized = false;
        }
        last_node = nullptr;
        pending.clear();
        force_reset = false;
        path.abort = false;
        auto& root = normal(from);
        root.Clear();
        root.heuristic = heuristic ? (path.*heuristic)(from, to, q8(-1)) : 0;
        root.total_q8 = AddClamped(root.known_q8, q8(root.heuristic));
        open.push_back(&root);
        PathNodeAdd(root, 1);
        (void)path.PathValid(nullptr, root);
        path.PathAdd(nullptr, root, 0);
    }
    if (!path.PathDestValid(to, true)) {
        return false;
    }
    if (isValid(to) && normal(to).status == PathNode::Status::closed) {
        last_node = &normal(to);
        return true;
    }
    int32_t result;
    do {
        result = Step();
    } while (result == 0);
    return result != -1;
}

// Linux XP2 RVA 0x2a545e0
void TwoLayer::SetData(const Formation* formation) {
    if (reset_on_data_change && data != formation) {
        force_reset = true;
    }
    data = formation;
}

// Linux XP2 RVA 0x2a54220
bool TwoLayer::GeneratePath(const PathFormation& input, PlotCoord from, PlotCoord to,
                            uint32_t flags, bool reuse) {
    if (!input.formation || (execution.app_thread && execution.core_executing)) {
        return false;
    }
    SetData(input.formation);
    return GenerateInstancePath(input, from, to, flags, reuse);
}

bool Unit::GetIgnoreTerrain(int32_t index) const {
    // XP2 bounds this read using the separate invalid-terrain vector.
    return index >= 0 && static_cast<std::size_t>(index) < invalid_terrain.size()
        && ignore_terrain.at(index);
}

bool Unit::GetIgnoreFeature(int32_t index) const {
    return index >= 0 && static_cast<std::size_t>(index) < ignore_feature.size()
        && ignore_feature[index];
}

int32_t Unit::GetBaseMoves(int32_t requested_domain) const {
    if (!base_moves) {
        return 0;
    }
    if ((requested_domain == 0 && can_embark)
        || (requested_domain == -1 && domain != 1 && embarked)) {
        return fight_while_embarked ? *base_moves
            : add(modifiers.embarked_base, modifiers.embarked_bonus);
    }
    return requested_domain == domain || requested_domain == -1 || domain == 4 || domain == 1
        ? *base_moves : 0;
}

int32_t Unit::GetMaxMoves() const {
    auto total = add(add(GetBaseMoves(), modifiers.extra_moves), modifiers.diplomatic_bonus);
    if (modifiers.plot_cost) {
        if (!embarked && *modifiers.plot_cost == 1) {
            total = add(total, modifiers.clear_terrain_bonus);
        }
        if (modifiers.territory == Territory::friendly) {
            total = add(total, modifiers.friendly_bonus);
        } else if (modifiers.territory == Territory::enemy) {
            total = add(total, modifiers.enemy_bonus);
        }
    }
    return total;
}

int32_t Unit::GetMovesRemaining() const {
    return remaining_q8;
}

bool Unit::CanMove() const {
    return GetMovesRemaining() > 0;
}

bool Unit::HasMoved() const {
    return GetMovesRemaining() < q8(GetMaxMoves());
}

int32_t Unit::GetMaxNumAttacks() const {
    return add(base_attacks == 0 ? 1 : base_attacks, bonus_attacks);
}

bool Unit::HasAttacked() const {
    return attacks_remaining < GetMaxNumAttacks();
}

bool Unit::MovementDisabledThisTurn() const {
    return HasAttacked() && move_after_attacking <= 0;
}

int32_t Unit::GetMovementMovesRemaining() const {
    return MovementDisabledThisTurn() ? 0 : remaining_q8;
}

// Linux XP2 RVA 0x293e9c0
void Unit::SetNeedsAttention(bool value) {
    needs_attention = value;
}

// Linux XP2 RVA 0x293cd80
bool Formation::IncludesUnitOfDomain(const Units& units, int32_t requested) const {
    for (const auto id : members) {
        if (units.at(id).domain == requested) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x294abb0
bool Formation::HasMoved() const {
    return has_moved;
}

// Linux XP2 RVA 0x26b0c10
bool Formation::HasMovedIntoZOC() const {
    return moved_into_zoc;
}

// Linux XP2 RVA 0x294aba0
bool Formation::CanAttack() const {
    return can_attack;
}

// Linux XP2 RVA 0x213d050
bool Formation::CanCapture() const {
    return can_capture;
}

// Linux XP2 RVA 0x293d130
int32_t Formation::GetBaseMoves(const Units& units, int32_t /*requested_domain*/) const {
    // XP2 always passes -1 to the member reduction, even for a water step.
    return formation_moves(*this, units, 9001, [](const Unit& unit) { return unit.GetBaseMoves(); });
}

int32_t Formation::GetMaxMoves(const Units& units) const {
    return formation_moves(*this, units, 9001, [](const Unit& unit) { return unit.GetMaxMoves(); });
}

int32_t Formation::GetMovesRemaining() const {
    return remaining_q8;
}

bool Formation::CanMove() const {
    return remaining_q8 > 0;
}

Ignores Formation::GetIgnores(const Units& units, int32_t terrain, int32_t feature) const {
    return {
        ignores(*this, units, [terrain](const Unit& unit) { return unit.GetIgnoreTerrain(terrain); }),
        ignores(*this, units, [feature](const Unit& unit) { return unit.GetIgnoreFeature(feature); }),
        ignores(*this, units, [](const Unit& unit) { return unit.ignore_rivers; }),
        ignores(*this, units, [](const Unit& unit) { return unit.ignore_shores; }),
    };
}

// Linux XP2 RVA 0x293d2c0
void Formation::SetHasMoved(Units& units, bool value) {
    has_moved = value;
    for (const auto id : members) {
        if (auto found = units.find(id); found != units.end()) {
            found->second.SetNeedsAttention(false);
        }
    }
}

int32_t Player::GetFormationMovesRemaining(Id id) const {
    const auto formation = units.at(id).formation;
    return formation && formations.contains(*formation)
        ? formations.at(*formation).GetMovesRemaining() : q8(-1);
}

int32_t Player::GetFormationMaxMoves(Id id) const {
    const auto formation = units.at(id).formation;
    return formation && formations.contains(*formation)
        ? formations.at(*formation).GetMaxMoves(units) : -1;
}

void Player::UpdateAttributes(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    group.embarked = false;
    group.can_embark = false;
    group.can_attack = false;
    group.includes_ranged = false;
    group.can_capture = false;
    group.ignores_zoc = false;
    group.domain = -1;
    // HasMoved is sticky until explicitly cleared.
    for (const auto member : group.members) {
        const auto& unit = units.at(member);
        group.embarked |= unit.embarked;
        group.can_embark |= unit.can_embark;
        group.can_attack |= unit.can_attack;
        group.ignores_zoc |= unit.ignores_zoc;
        group.includes_ranged |= unit.ranged_combat > unit.combat || unit.bombard_combat > unit.combat;
        group.has_moved |= unit.HasMoved();
        if (unit.can_capture) {
            group.can_capture |= *unit.can_capture;
        } else {
            group.can_capture = false;
        }
        if (unit.embarked) {
            group.domain = 0;
        } else if (group.domain == -1 || unit.domain < group.domain) {
            group.domain = unit.domain;
        }
    }
    const auto available = formation_moves(group, units, q8(9001),
        [](const Unit& unit) { return unit.GetMovementMovesRemaining(); });
    if (group.remaining_q8 != available) {
        group.remaining_q8 = available;
        for (const auto member : group.members) {
            reports.Send({EventType::unit_moves, member, group.remaining_q8});
        }
    }
}

bool Player::ChangeUnitMovesRemaining(Id id, int32_t delta_q8, Reporter& reports) {
    auto& unit = units.at(id);
    const auto updated = std::max(0, add(unit.remaining_q8, delta_q8));
    if (updated == unit.remaining_q8) {
        return false;
    }
    if (unit.formation && formations.contains(*unit.formation)) {
        require_members(formations.at(*unit.formation), units);
    }
    unit.remaining_q8 = updated;
    reports.Send({EventType::unit_moves, id, unit.remaining_q8});
    if (unit.remaining_q8 == 0) {
        reports.Send({EventType::unit_exhausted, id, std::nullopt});
    }
    if (unit.formation && formations.contains(*unit.formation)) {
        UpdateAttributes(*unit.formation, reports);
    }
    return true;
}

void Player::ChangeFormationMovesRemaining(Id id, int32_t delta_q8, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    const auto updated = std::max(0, add(group.remaining_q8, delta_q8));
    const bool changed = group.remaining_q8 != updated;
    group.remaining_q8 = updated;
    for (const auto member : group.members) {
        auto& unit = units.at(member);
        unit.eligible_to_heal = unit.can_heal_after_action;
        if (!ChangeUnitMovesRemaining(member, delta_q8, reports) && changed) {
            reports.Send({EventType::formation_moves, id, group.remaining_q8});
        }
    }
    UpdateAttributes(id, reports);
}

void Player::SetHasMovedIntoZOC(Id id, bool moved, Reporter& reports) {
    formations.at(id).moved_into_zoc = moved;
    reports.Send({EventType::formation_zoc, id, moved});
}

void Player::RestoreUnitMovement(Id id, Reporter& reports) {
    auto& unit = units.at(id);
    const auto maximum = q8(unit.GetMaxMoves());
    if (maximum != unit.remaining_q8) {
        ChangeUnitMovesRemaining(id, subtract(maximum, unit.remaining_q8), reports);
        reports.Send({EventType::unit_restored, id, maximum});
    }
    constexpr uint32_t barbarian = 0xd959ec24;
    unit.eligible_to_heal = civilization_level != barbarian
        && (unit.activity != 0x5ff1bbdf || unit.can_heal_after_action);
}

void Player::RestoreFormationMovement(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    for (const auto member : group.members) {
        RestoreUnitMovement(member, reports);
    }
    RestoreMovement(id, reports);
}

void Player::RestoreMovement(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    const auto maximum = group.GetMaxMoves(units);
    const bool changed = group.remaining_q8 != q8(maximum);
    if ((group.remaining_q8 >> 8) != maximum) {
        group.remaining_q8 = q8(maximum);
    }
    group.SetHasMoved(units, false);
    const bool was_in_zoc = group.moved_into_zoc;
    group.moved_into_zoc = false;
    UpdateAttributes(id, reports);
    if (changed) {
        reports.Send({EventType::formation_moves, id, group.remaining_q8});
    }
    if (was_in_zoc) {
        reports.Send({EventType::formation_zoc, id, group.moved_into_zoc});
    }
}

void Player::FinishUnitMoves(Id id, Reporter& reports) {
    auto& unit = units.at(id);
    const auto formation = unit.formation;
    if (unit.remaining_q8 == 0 || !formation || !formations.contains(*formation)) {
        return;
    }
    require_members(formations.at(*formation), units);
    unit.remaining_q8 = 0;
    unit.needs_attention = false;
    reports.Send({EventType::unit_moves, id, 0});
    reports.Send({EventType::unit_exhausted, id, std::nullopt});
    UpdateAttributes(*formation, reports);
}

void Player::FinishFormationMoves(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    group.remaining_q8 = 0;
    group.has_moved = true;
    for (const auto member : group.members) {
        FinishUnitMoves(member, reports);
    }
    UpdateAttributes(id, reports);
}

}  // namespace c6::movement
