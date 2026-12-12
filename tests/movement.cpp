#include "c6/movement.hpp"

#include <bit>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

using namespace c6::movement;
using Limits = std::numeric_limits<std::int32_t>;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

Step PlainStep() {
    Step step{{1, 2, 2, 2}, {44, 26, true, false}, {}, {}, {}, true, false, false,
              {2, 768, 512}};
    step.from.location = {0, 3};
    step.to.location = {43, 3};
    step.to.terrain_cost = 1;
    return step;
}

PathSearch PlainSearch() {
    PathSearch search{{44, 26, true, false}, {0, 3}, {43, 3}, 0, 5, 2, -1,
                      true, false, false, true, false, 1, 512, 2, 4, 4, {}};
    auto& q = search.queries;
    q.visible = q.revealed = [](auto) { return true; };
    q.water = q.mountain = q.impassable = [](auto) { return false; };
    q.placement = [](auto, auto flags) { Check(flags == 1, "cache placement"); return 1; };
    q.friendly_count = [](auto p) { return p.x == 0 ? 1u : 0u; };
    q.occupants = [](auto) { return PathOccupants{-1, {}, false, false}; };
    q.feature = [](auto) { return std::nullopt; };
    q.edge = [](auto from, auto to) {
        auto step = PlainStep();
        step.from.location = from;
        step.to.location = to;
        return step;
    };
    q.slowed_by_zoc = q.renewal_zoc = [](auto, auto) { return false; };
    q.plot_owner = [](auto) { return -1; };
    return search;
}

void CheckFormationPlacement() {
    Formation group{};
    Units units;
    const auto& first = units[7];
    const auto& second = units[3];
    const c6::PlotCoord target{8, 9};
    Check(group.IsValidLocation(units, target, 0, nullptr, 0, {}, {}) == 1, "empty formation");
    group.members = {9, 10};
    Check(group.IsValidLocation(units, target, 0, nullptr, 0, {}, {}) == 1, "all members missing");

    group.members = {9, 7, 7, 10, 3, 7};
    for (const auto status : {0, 2, Limits::min(), 1}) {
        c6::PlotCoord result{0, 0};
        std::vector<const Unit*> visits;
        PlacementFilter filter = [used = false](auto, auto, auto) mutable {
            if (used) return false;
            used = true;
            return true;
        };
        UnitPlacement validate = [&](const Unit& unit, const c6::PlotCoord& location,
                auto options, auto* out, auto range, PlacementFilter copy) {
            Check(&location == &target && options == 0x80000030u && out == &result && range == -4,
                "placement arguments");
            Check(copy(nullptr, &unit, nullptr), "each visit receives a fresh filter");
            visits.push_back(&unit);
            ++out->x;
            return &unit == &second ? status : 1;
        };
        Check(group.IsValidLocation(units, target, 0x80000030u, &result, -4, filter, validate)
            == status, "propagate exact placement status");
        std::vector<const Unit*> expected{&first, &first, &second};
        if (status == 1) expected.push_back(&first);
        Check(visits == expected && result.x == (status == 1 ? 4 : 3),
            "ordered duplicates, early exit and retained writes");
    }

    c6::PlotCoord written{};
    bool threw = false;
    try {
        (void)group.IsValidLocation(units, target, 0, &written, 0, {},
            [&](const Unit& unit, auto, auto, auto* out, auto, auto) {
                ++out->y;
                if (&unit == &second) {
                    throw std::runtime_error("placement unavailable");
                }
                return 1;
            });
    } catch (const std::runtime_error&) {
        threw = true;
    }
    Check(threw && written.y == 3, "placement exceptions propagate without rollback");

    auto search = PlainSearch();
    search.flags = 0x2010;
    search.queries.placement = [&](auto location, auto options) {
        return group.IsValidLocation(units, location, options, nullptr, Limits::max(), {},
            [&](const Unit& unit, auto p, auto bits, auto* out, auto range, PlacementFilter filter) {
                Check(p == target && bits == 129 && !out && range == Limits::max() && !filter,
                    "destination placement arguments");
                return &unit == &second ? 2 : 1;
            });
    };
    Check(!search.PathDestValid(target, true), "later member rejects destination");
}

void CheckPathDestination() {
    auto s = PlainSearch();
    Check(s.PathDest({43, 3}) && !s.PathDest({43, 4}) && !s.PathDest({-1, 3}), "exact target");
    Check(s.PathHeuristic({0, 3}, {42, 3}, -1) == 2000
        && s.PathHeuristic({0, 3}, {42, 3}, 511) == 2
        && s.PathHeuristic({0, 3}, {42, 3}, 256001) == 2000
        && s.PathHeuristic({0, 3}, {42, 3}, 255) == 0, "wrapped distance and Q8 scale");
    Check(MoveOptionsToPlacementValidateOptions(0x4) == 8
        && MoveOptionsToPlacementValidateOptions(0x10) == 1
        && MoveOptionsToPlacementValidateOptions(0x20) == 2
        && MoveOptionsToPlacementValidateOptions(0x2000) == 128
        && MoveOptionsToPlacementValidateOptions(~0u) == 139, "placement bits");
    s.queries.placement = {};
    Check(s.PathDestValid({3, 4}, false), "absent formation");
    s.flags = 0x6034;
    s.queries.visible = [](auto) { return false; };
    Check(s.PathDestValid({3, 4}, true), "hidden target bypass");
    s.queries.visible = [](auto) { return true; };
    s.queries.placement = [](auto p, auto bits) { return p.x == 3 && bits == 139 ? 1 : 2; };
    Check(s.PathDestValid({3, 4}, true) && !s.PathDestValid({2, 4}, true), "placement exact one");
}

void CheckPathCache() {
    auto s = PlainSearch();
    auto& q = s.queries;
    PathNode node{0, 3};
    q.friendly_count = [](auto) { return 0u; };
    q.mountain = q.impassable = q.water = [](auto) { return true; };
    q.occupants = [](auto) { return PathOccupants{7, 8, true, false}; };
    q.at_war = [](int owner, int other) { return owner == 5 && other == 7; };
    q.feature = [](auto) { return PathFeature{PathFeature::Movement{false, true}, 0}; };
    s.PathNodeInitializeCache(nullptr, node);
    const auto& c = node.cache;
    Check(c.initialized && c.visible && c.friendly == 65535 && c.full && c.mountain
        && !c.impassable && c.remembered_water && c.valid_location && c.valid_stop
        && c.enemy_city && !c.foreign_city && !c.enemy_district && c.foreign_district
        && c.enemy_unit && !c.enemy_obstructs && c.feature_blocks, "visible occupancy and feature");
    q.visible = {};
    s.PathNodeInitializeCache(nullptr, node);
    Check(c.visible, "initialized skips all queries");
    q.visible = [](auto) { return true; };
    PathNode target{43, 3};
    s.PathNodeInitializeCache(nullptr, target);
    Check(!target.cache.feature_blocks, "destination exception");
    q.feature = [](auto) { return PathFeature{{}, 2}; };
    s.automated = true;
    PathNode same_x{43, 5}, same_y{4, 3}, neither{4, 4};
    for (auto* n : {&same_x, &same_y, &neither}) {
        s.PathNodeInitializeCache(nullptr, *n);
    }
    Check(!same_x.cache.feature_blocks && !same_y.cache.feature_blocks
        && neither.cache.feature_blocks, "danger skips either shared axis");
    q.visible = q.revealed = q.water = [](auto) { return false; };
    q.occupants = {};
    q.feature = {};
    node.cache.initialized = false;
    s.PathNodeInitializeCache(&target, node);
    Check(!c.enemy_unit && !c.enemy_city && !c.foreign_district && !c.feature_blocks
        && !c.remembered_water, "hidden neighbor of revealed source");
    target.cache.revealed = node.cache.initialized = false;
    s.PathNodeInitializeCache(&target, node);
    Check(c.remembered_water, "inherit hidden water");
}

void CheckPathPreview() {
    auto s = PlainSearch();
    PathNode from{0, 3}, to{43, 3};
    s.CalculateMovementPoints(nullptr, from);
    Check(s.last == PathPreview{nullptr, &from, 0, 512, 0, 1}, "start preview");
    Check(s.PathAdd(nullptr, from, 0) && from.remaining_q8 == 512 && from.turn == 1, "add start");
    Check(s.PathAdd(&from, to, 5) && s.last.child == &from && !to.turn, "event five untouched");
    from.remaining_q8 = 0;
    from.cache.remembered_water = true;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 256, 768, 0, 2}, "hidden renewal");
    from.exit_q8 = 300;
    Check(s.PathAdd(&from, to, 1) && to.remaining_q8 == 768 && to.turn == 2, "identity memo hit");
    PathNode other = to;
    s.queries.renewal_zoc = [](auto, auto) { return true; };
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 300, 212, 0, 2}, "ZOC uses actual source");
    from.cache.revealed = true;
    from.remaining_q8 = 512;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 556, 0, 0, 2}, "exit added before overspend");
    s.flags = 0x100;
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 512, 0, 0, 1}, "starting cost clipped");
    from.remaining_q8 = 1024;
    from.exit_q8 = 0;
    s.queries.edge = [](auto, auto) { auto step = PlainStep(); step.from.water = true; return step; };
    Check(s.PathAdd(&from, to, 1) && to.remaining_q8 == 256 && to.exit_q8 == 512
        && to.turn == 1 && !to.parent, "shore exit copied without linking");
    from.remaining_q8 = -1;
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 512, 0, 0, 2}, "renewal overspend clipped");
    from.remaining_q8 = 1024;
    s.queries.slowed_by_zoc = [](auto, auto) { return true; };
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 1024, 0, 512, 1}, "exact exhaustion keeps exit");
    s.queries.slowed_by_zoc = {};
    s.flags = 0x800;
    s.CalculateMovementPoints(&from, other);
    Check(s.last.remaining_q8 == 256, "suppress ordinary ZOC query");
    from.cache.revealed = false;
    from.remaining_q8 = 0;
    from.turn = Limits::max();
    s.queries.renewal_zoc = [](auto, auto) { return false; };
    s.naval_base = -2;
    from.exit_q8 = -1;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 256, 0, 0, Limits::min()},
          "wrapped turn and nonpositive fallback");
}

void CheckPathValid() {
    auto s = PlainSearch();
    PathNode root{0, 3}, child{43, 3};
    Check(s.PathValid(nullptr, root) && root.cache.initialized && s.last.turn == 1, "start valid");
    s.PathAdd(nullptr, root, 0);
    PathNode duplicate{0, 3};
    Check(!s.PathValid(&root, duplicate) && s.last.child == &duplicate, "reject after preview");
    s.queries.friendly_count = [](auto) { return 1u; };
    Check(!s.PathValid(&root, child) && s.abort && s.last.remaining_q8 == 256
        && !child.turn, "destination full aborts without adding");
    s.abort = false;
    child.cache.friendly = 0;
    child.cache.feature_blocks = true;
    Check(!s.PathValid(&root, child), "feature rejects");
    child.cache.feature_blocks = false;
    root.cache.friendly = 1;
    Check(s.PathValid(&root, child), "same turn skips parent occupancy");
    child.cache.enemy_unit = child.cache.enemy_obstructs = true;
    s.can_attack = true;
    s.flags = 0x10;
    Check(!s.PathValid(&root, child) && !s.abort, "enemy forces intermediate stop");
    root.cache.friendly = 0;
    root.cache.full = true;
    Check(!s.PathValid(&root, child), "wrapped adjacent obstructed attack from full node");
    root.cache.full = false;
    Check(s.PathValid(&root, child), "destination attack");
    s.destination = {41, 3};
    Check(!s.PathValid(&root, child), "cannot attack through target");
    s.destination.y = -9999;
    Check(s.PathValid(&root, child), "unset coordinate permits attack");
    child.cache.enemy_unit = child.cache.enemy_obstructs = false;
    s.destination = child.location();
    PathNode middle{1, 3, &root, 0, 1};
    middle.cache.visible = middle.cache.revealed = true;
    middle.cache.friendly = 1;
    child.parent = &root;
    Check(!s.PathValid(&middle, child) && !s.abort, "proposed parent takes priority");
    middle.cache.friendly = 0;
    root.turn = 0;
    root.cache.foreign_city = true;
    Check(!s.PathValid(&middle, child), "earlier turn foreign city");
    s.flags = 4;
    Check(s.PathValid(&middle, child), "option bypasses foreign city");
    s.flags = 0;
    root.cache.foreign_city = false;
    child.cache.mountain = true;
    s.human = false;
    Check(!s.PathValid(&middle, child), "automated mountain stop");
    s.human = true;
    Check(s.PathValid(&middle, child), "manual valid mountain stop");
    child.cache.mountain = false;
    child.cache.water = true;
    child.cache.valid_location = false;
    s.queries.can_embark = [](auto, auto) { return true; };
    Check(s.PathValid(&middle, child), "shore overrides placement");
    s.flags = 0x80;
    Check(!s.PathValid(&middle, child), "water stop flag");
    s.flags = 0x2000;
    child.cache.water = false;
    middle.cache.water = true;
    s.queries.can_disembark = [](auto, auto, bool option) { return option; };
    Check(s.PathValid(&middle, child), "disembark passes option");
    s.includes_land = false;
    s.includes_naval = true;
    Check(!s.PathValid(&middle, child), "naval placement");
    child.cache.valid_location = true;
    child.cache.friendly = 1;
    child.cache.enemy_district = true;
    s.can_attack = true;
    s.flags = 0x1000;
    Check(s.PathValid(&middle, child), "later turn permits occupied stop and district attack");
    s.flags = 0x1010;
    s.destination = {43, 4};
    Check(!s.PathValid(&middle, child), "explicit attack target takes priority");
    s.domain = 1;
    Check(s.PathValid(&middle, child), "air skips enemy check");
    s.domain = 2;
    s.destination = child.location();
    s.flags = 0x10;
    child.cache.enemy_city = true;
    Check(s.PathValid(&middle, child), "attacking enemy city bypasses friendly count");
    child.cache.impassable = true;
    child.cache.valid_stop = false;
    s.flags |= 4;
    Check(!s.PathValid(&middle, child), "invalid stop applies even with bypass flag");
}

void CheckPathTerritory() {
    auto s = PlainSearch();
    PathNode parent{1, 3, nullptr, 512, 1}, child{43, 3};
    parent.cache.revealed = true;
    s.queries.plot_owner = [](auto p) { Check(p.x == 1, "owner of parent"); return 3; };
    s.queries.at_war = [](int a, int b) { return a == 3 && b == 5; };
    s.flags = 2;
    Check(!s.PathValid(&parent, child), "war restriction");
    s.flags = 1;
    s.queries.enforces_borders = [](int) { return true; };
    Check(s.PathValid(&parent, child), "war allows border crossing");
    s.queries.at_war = [](int, int) { return false; };
    s.queries.open_borders_from = [](int a, int b) { return a == 5 && b == 3; };
    Check(s.PathValid(&parent, child), "open borders direction");
    s.queries.open_borders_from = [](int, int) { return false; };
    Check(!s.PathValid(&parent, child), "closed border rejects");
    s.queries.enforces_borders = [](int) { return false; };
    Check(s.PathValid(&parent, child), "unenforced border");
    parent.cache.revealed = false;
    Check(!s.PathValid(&parent, child), "unknown parent fails border check");
    s.flags = 0;
    s.tribe = 0;
    s.queries.clans_active = [] { return true; };
    s.queries.bribe_turns = [](int t, int p) { return t == 0 && p == 3 ? 1 : 0; };
    Check(!s.PathValid(&parent, child), "active tribe bribe");
    s.tribe = -1;
    s.automated = true;
    s.queries.influence = [](auto) { return 1; };
    Check(!s.PathValid(&parent, child), "automation checks influence without explicit flag");
    s.automated = false;
    s.flags = 0x8008;
    child.cache.water = true;
    s.includes_land = false;
    int calls = 0;
    s.queries.influence = [&](auto p) { Check(p.x == 43, "child influence"); return ++calls - 1; };
    Check(!s.PathValid(&parent, child) && calls == 2, "two independent influence checks");
    parent.turn = 2;
    Check(s.PathValid(&parent, child) && calls == 2, "late turns skip influence");
}

void CheckValues() {
    Values v;
    Check(v == Values{0, 0x7fffff00, 0, 0}, "initial cost");
    Check(v.GetFinalCost() == 256, "nonpositive fallback");
    v.ChangeRegularCost(1500);
    v.UpdateSoftMaximumCost(80);
    v.UpdateSoftMaximumCost(90);
    v.ChangeToPlotExitCost(700);
    Check(v.GetFinalCost() == 80 && v.GetToPlotExitCost() == 700, "independent exit addition");
    v.UpdateHardMinimumCost(1000);
    v.UpdateHardMinimumCost(500);
    Check(v.GetFinalCost() == 1000, "minimum after maximum");
    v.ChangeRegularCost(Limits::max() - 1499);
    v.ChangeToPlotExitCost(Limits::max() - 699);
    Check(v.regular_q8 == Limits::min() && v.GetToPlotExitCost() == Limits::min(), "Q8 wrap");
}

void CheckPlotCosts() {
    Step s = PlainStep();
    Values v;
    s.to.terrain_cost = 2;
    s.to.feature_change = 1;
    s.to.improvement_change = -1;
    Check(s.to.GetMovementCost(9) == 2, "plot sums terrain and changes");
    s.ToPlotTerrain(v);
    Check(v.regular_q8 == 512, "hill cost from terrain");
    s.ToPlotFeature(v);
    Check(v.regular_q8 == 768, "feature stacks");
    s.ToPlotImprovement(v);
    Check(v.regular_q8 == 512, "negative improvement");
    s.to.city = true;
    s.ToPlotCity(v);
    Check(v.GetFinalCost() == 256 && s.to.GetMovementCost(9) == 9, "city cap vs plot cost");
    s.to.city = false;
    s.ignore.terrain = s.ignore.feature = true;
    v = {};
    s.ApplyMovementRules(v);
    Check(v.regular_q8 == 0 && v.GetFinalCost() == 256, "ignored terrain still costs one");
    s.to.terrain_cost.reset();
    v = {};
    s.ApplyMovementRules(v);
    Check(v.regular_q8 == -256 && s.to.GetMovementCost(1) == Limits::max(), "absent terrain");
    s.to.terrain_cost = Limits::max();
    s.to.improvement_change.reset();
    Check(s.to.GetMovementCost(1) == Limits::min(), "plot cost wraps");
}

void CheckRoutesAndRivers() {
    auto s = PlainStep();
    s.from.route = Route{false, true, 0.25f};
    s.to.route = Route{false, false, 0.7f};
    s.river_in_direction = true;
    Check(s.IsRiverCrossing() && !s.IsBridgeBetweenPlots(), "bridge needs both ends");
    Check(s.MovementCostNoZOC() == 768, "unbridged river breaks road");
    s.to.route->bridged = true;
    Values v;
    s.AlongRoute(v);
    s.CrossingRiver(v);
    Check(s.IsBridgeBetweenPlots() && v.regular_q8 == 512 && v.GetFinalCost() == 179,
          "bridge caps but retains river cost");
    s.from.route->pillaged = true;
    Check(!s.IsBridgeBetweenPlots() && s.MovementCostNoZOC() == 768, "pillaged bridge");
    s.ignore.rivers = true;
    Check(s.MovementCostNoZOC() == 256, "river ignore");
    s.from.city = true;
    Check(!s.IsRiverCrossing(), "city excludes crossing");
    s.from.city = false;
    s.to.water = true;
    Check(!s.IsRiverCrossing(), "water excludes crossing");
    s.to.water = false;
    s.river_in_direction = s.from.route->pillaged = false;
    s.to.route->cost.reset();
    Check(s.MovementCostNoZOC() == 256, "missing route definition");
    s.to.route->cost = std::numeric_limits<float>::quiet_NaN();
    Check(s.MovementCostNoZOC() == 64, "unordered comparison selects source");
    s.from.route->cost = s.to.route->cost;
    s.to.route->cost = 0.5f;
    v = {};
    s.AlongRoute(v);
    Check(v.soft_maximum_q8 == 0 && v.GetFinalCost() == 256, "NaN conversion");
    s.from.route->cost = -std::numeric_limits<float>::denorm_min();
    s.to.route->cost = -0.5f;
    v = {};
    s.AlongRoute(v);
    Check(v.soft_maximum_q8 == -256, "rounded fraction wraps to low byte");
}

void CheckPortalAndShore() {
    Step s = PlainStep();
    s.portal_has_exit = true;
    Values v;
    Check(s.grid.IsAdjacentPlotCoord(s.to.location, s.from.location), "cylinder seam");
    s.CrossingPortal(v);
    Check(v.regular_q8 == 0, "adjacent portal");
    s.grid.wrap_x = false;
    s.CrossingPortal(v);
    Check(v.regular_q8 == 512, "nonadjacent portal");
    s = PlainStep();
    s.moves.remaining_q8 = 599;
    s.to.water = true;
    s.to.city_domain_valid = true;
    s.from.district_free_embark = true;
    s.from.district_complete = true;
    s.to.district_free_embark = false;
    v = {};
    s.Embarking(v);
    Check(v.regular_q8 == 512 && v.GetToPlotExitCost() == 87, "destination overrides source");
    s.to.district_free_embark = true;
    s.Embarking(v);
    Check(v.regular_q8 == 512 && v.GetToPlotExitCost() == 174, "free embark retains exit cost");
    s.to.district_complete = true;
    s.from.district_complete = false;
    s.Embarking(v);
    Check(v.regular_q8 == 1024, "both districts test source completion");
    s.to.has_city_attributes = true;
    v = {};
    s.Embarking(v);
    Check(v == Values{}, "valid domain on water");
    s.to.city_domain_valid = false;
    s.ignore.shores = true;
    s.Embarking(v);
    Check(v == Values{0, 0x7fffff00, 0, 87}, "ignoring shore retains exit cost");
    s.ignore.shores = false;
    s.from.water = true;
    s.to.water = false;
    s.moves.remaining_q8 = 512;
    v = {};
    s.Disembarking(v);
    Check(v.regular_q8 == 512 && v.to_plot_exit_q8 == 0, "disembark at base");
    s.can_embark = false;
    s.Disembarking(v);
    Check(v.regular_q8 == 512, "both transitions require embark ability");
}

void CheckZoneOfControl() {
    auto s = PlainStep();
    Check(s.MovementCostNoZOC() == 256 && s.MovementCost(true) == 512, "query result");
    s.moves.remaining_q8 = -1;
    Check(s.MovementCost(true) == 768, "nonpositive remaining selects maximum");
    Values v;
    Check(s.MovementCost(v, 400, ZoneOfControl::slowed, false, 1u << 11) == 400,
          "ignore ZOC still applies exit minimum");
    v = {};
    Check(s.MovementCost(v, 350, ZoneOfControl::clear, true) == 350, "forced clear");
    v = {};
    Check(s.MovementCost(v, 900, ZoneOfControl::slowed, false) == 768, "forced slow");
    s.moves.remaining_q8 = 1;
    Check(s.MovementCost(true) == 256, "remaining is no upper bound");
}

struct Reports : Reporter {
    std::vector<Event> events;
    std::function<void(Event)> receiver;
    void Send(Event event) override {
        events.push_back(event);
        if (receiver) {
            receiver(event);
        }
    }
};

void CheckUnit() {
    Unit u;
    Check(u.GetBaseMoves() == 0 && !u.CanMove(), "missing definition");
    u.base_moves = 3;
    u.domain = 2;
    u.can_embark = true;
    u.modifiers = {2, 2, 1, 1, 2, 3, -1, std::nullopt, Territory::friendly};
    Check(u.GetBaseMoves(0) == 4 && u.GetBaseMoves(3) == 0 && u.GetMaxMoves() == 5,
          "domain and absent plot");
    u.modifiers.plot_cost = 1;
    Check(u.GetMaxMoves() == 10, "clear and friendly");
    u.embarked = true;
    u.modifiers.territory = Territory::enemy;
    Check(u.GetMaxMoves() == 5, "embarked uses bonus but skips clear");
    u.fight_while_embarked = true;
    Check(u.GetBaseMoves() == 3, "fights while embarked");
    u.fight_while_embarked = false;
    u.domain = 1;
    Check(u.GetBaseMoves() == 3 && u.GetBaseMoves(4) == 3, "domain one exception");
    u.remaining_q8 = 1024;
    Check(!u.HasMoved() && u.GetMovesRemaining() == 1024, "equal maximum");
    u.remaining_q8++;
    Check(!u.HasMoved(), "above maximum");
    u.remaining_q8 = 1;
    u.base_attacks = 0;
    u.bonus_attacks = 1;
    Check(u.GetMaxNumAttacks() == 2, "zero base attacks replaced before bonus");
    u.bonus_attacks = 0;
    u.attacks_remaining = 0;
    Check(u.HasMoved() && u.CanMove() && u.HasAttacked() && u.MovementDisabledThisTurn()
          && u.GetMovementMovesRemaining() == 0, "raw and usable movement after attack");
    u.move_after_attacking = 1;
    Check(u.GetMovementMovesRemaining() == 1, "positive move-after-attack count");
    u.attacks_remaining = 1;
    Check(!u.HasAttacked(), "attack equality");
    u.modifiers = {};
    u.modifiers.extra_moves = Limits::max();
    Check(u.GetMaxMoves() == Limits::min() + 2, "whole movement wraps");
}

Player Group() {
    Player p;
    p.formations[7].members = {4, 3};
    p.formations[7].remaining_q8 = 256;
    for (auto id : {4, 3}) {
        auto& u = p.units[id];
        u.formation = 7;
        u.base_moves = id - 2;
        u.remaining_q8 = (id - 2) * 256;
        u.needs_attention = true;
    }
    return p;
}

void CheckFormation() {
    Player p = Group();
    auto& g = p.formations.at(7);
    auto& u = p.units.at(4);
    Check(g.GetBaseMoves(p.units) == 1 && p.GetFormationMaxMoves(4) == 1
          && p.GetFormationMovesRemaining(4) == 256 && g.CanMove(), "slowest member");
    u.ignore_terrain = {true, true};
    u.invalid_terrain = {false};
    u.ignore_feature = {false, true};
    u.ignore_rivers = true;
    Check(u.GetIgnoreTerrain(0) && !u.GetIgnoreTerrain(1) && !u.GetIgnoreTerrain(-1)
          && u.GetIgnoreFeature(1) && !u.GetIgnoreFeature(2), "definition bounds");
    Check(g.GetIgnores(p.units, 0, 1) == Ignores{}, "ordinary member cannot confer ignores");
    u.escort_mobility = true;
    u.modifiers.extra_moves = 1;
    Check(g.GetIgnores(p.units, 0, 1) == Ignores{true, true, true, false}
          && g.GetMaxMoves(p.units) == 3 && g.GetBaseMoves(p.units) == 2, "escort override");
    Reports r;
    u.can_capture = true;
    u.domain = 2;
    u.ranged_combat = 1;
    u.can_attack = true;
    u.ignores_zoc = true;
    u.can_embark = true;
    u.modifiers.embarked_base = 12;
    Check(g.IncludesUnitOfDomain(p.units, 2) && !g.IncludesUnitOfDomain(p.units, 1)
          && g.GetBaseMoves(p.units, 0) == 2, "formation ignores the requested base domain");
    p.units[3].embarked = true;
    p.UpdateAttributes(7, r);
    Check(g.domain == 0 && g.embarked && g.includes_ranged && !g.CanCapture() && g.HasMoved()
          && g.CanAttack() && g.ignores_zoc && g.can_embark,
          "attribute refresh and missing capture definition");
    Check(g.GetMovesRemaining() == 512 && r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 512}, {EventType::unit_moves, 3, 512}},
        "escort availability reports group value in member order");
    u.formation.reset();
    Check(p.GetFormationMaxMoves(4) == -1 && p.GetFormationMovesRemaining(4) == -256,
          "absent formation sentinels");
    g.members = {88};
    Check(g.GetBaseMoves(p.units) == 9001 && g.GetIgnores(p.units, 0, 1)
          == Ignores{true, true, true, true}, "unresolved membership");
    try {
        p.ChangeFormationMovesRemaining(7, -1, r);
        throw std::runtime_error("malformed membership accepted");
    } catch (const std::invalid_argument&) {
        Check(g.remaining_q8 == 512 && r.events.size() == 2, "reject before expenditure");
    }
}

void CheckExpenditure() {
    Player p = Group();
    auto& g = p.formations.at(7);
    auto& u = p.units.at(4);
    Reports r;
    u.can_heal_after_action = true;
    p.units.at(3).eligible_to_heal = true;
    p.ChangeFormationMovesRemaining(7, -320, r);
    Check(u.remaining_q8 == 192 && u.eligible_to_heal && !p.units.at(3).eligible_to_heal
          && g.remaining_q8 == 0 && g.has_moved, "charge original delta and update healing");
    Check(r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 192}, {EventType::unit_moves, 4, 192},
        {EventType::unit_moves, 3, 192}, {EventType::unit_moves, 3, 0},
        {EventType::unit_exhausted, 3, std::nullopt},
        {EventType::unit_moves, 4, 0}, {EventType::unit_moves, 3, 0}},
        "unit reports interleaved with synchronization");
    r.events.clear();
    Check(!p.ChangeUnitMovesRemaining(3, -1, r) && r.events.empty(), "unchanged after clamp");
    g.members = {4, 4, 3};
    g.remaining_q8 = 1;
    p.ChangeFormationMovesRemaining(7, -1, r);
    Check(u.remaining_q8 == 190 && r.events.back() == Event{EventType::formation_moves, 7, 0},
          "repeated ids and unchanged-member report");
    u.remaining_q8 = Limits::max();
    u.formation.reset();
    Check(p.ChangeUnitMovesRemaining(4, 1, r) && u.remaining_q8 == 0, "wrap before clamp");
    r.events.clear();
    r.receiver = [&](Event event) {
        if (event.type == EventType::unit_moves) {
            u.remaining_q8 = 0;
        }
    };
    Check(p.ChangeUnitMovesRemaining(4, 400, r) && r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 400}, {EventType::unit_exhausted, 4, std::nullopt}},
        "reread after synchronous delivery");

    p.formations[9].members = {4};
    u.formation = 7;
    r.events.clear();
    r.receiver = [&](Event) { u.formation = 9; };
    Check(p.ChangeUnitMovesRemaining(4, 17, r) && p.formations.at(9).remaining_q8 == 17
          && g.remaining_q8 == 0, "synchronize the formation after callbacks");

    r.receiver = [](Event) { throw std::runtime_error("receiver failure"); };
    bool failed = false;
    try {
        p.ChangeUnitMovesRemaining(4, -17, r);
    } catch (const std::runtime_error&) {
        failed = true;
    }
    Check(failed && u.remaining_q8 == 0 && p.formations.at(9).remaining_q8 == 17,
          "failed receiver preserves the preceding write and interrupts synchronization");
}

void CheckFinishAndRestore() {
    auto p = Group();
    auto& g = p.formations.at(7);
    Reports r;
    auto& first = p.units.at(4);
    first.SetNeedsAttention(false);
    Check(!first.needs_attention, "attention off");
    first.SetNeedsAttention(true);
    Check(first.needs_attention && !g.HasMoved(), "attention on");
    g.SetHasMoved(p.units, true);
    Check(g.HasMoved() && !first.needs_attention, "movement clears attention");
    g.SetHasMoved(p.units, false);
    first.SetNeedsAttention(true);
    g.SetHasMoved(p.units, false);
    Check(!p.units.at(4).needs_attention && !g.has_moved, "equal flag clears attention");
    p.SetHasMovedIntoZOC(7, true, r);
    p.SetHasMovedIntoZOC(7, true, r);
    Check(g.HasMovedIntoZOC() && r.events.size() == 2, "equal ZOC still reported");
    g.remaining_q8 = 257;
    p.units.at(3).remaining_q8 = 257;
    r.events.clear();
    p.RestoreMovement(7, r);
    Check(!g.moved_into_zoc && g.remaining_q8 == 257 && r.events == std::vector<Event>{
        {EventType::formation_moves, 7, 257}, {EventType::formation_zoc, 7, 0}},
        "fraction retained when whole maximum matches");
    p.units.at(4).needs_attention = true;
    r.events.clear();
    p.FinishFormationMoves(7, r);
    Check(!g.CanMove() && g.has_moved && !p.units.at(4).needs_attention
          && !p.units.at(3).CanMove() && r.events.size() == 4, "finish all members");
    auto& u = p.units.at(4);
    u.remaining_q8 = 10;
    u.formation.reset();
    p.FinishUnitMoves(4, r);
    Check(u.remaining_q8 == 10 && r.events.size() == 4, "finish requires formation");
    u.formation = 7;
    r.events.clear();
    r.receiver = [&](Event event) {
        if (event.type == EventType::unit_moves) {
            u.remaining_q8 = 12;
        }
    };
    p.FinishUnitMoves(4, r);
    Check(u.remaining_q8 == 12 && r.events.back().type == EventType::unit_exhausted,
          "finish always sends second report");
}

void CheckManagerRestore() {
    Player p = Group();
    auto& u = p.units.at(4);
    Reports reports;
    u.remaining_q8 = 789;
    p.RestoreUnitMovement(4, reports);
    Check(u.eligible_to_heal && u.remaining_q8 == 512 && reports.events == std::vector<Event>{
        {EventType::unit_moves, 4, 512}, {EventType::unit_restored, 4, 512}},
        "restore removes surplus before reporting maximum");
    u.activity = 0x5ff1bbdf;
    p.RestoreUnitMovement(4, reports);
    Check(!u.eligible_to_heal && reports.events.size() == 2, "equal movement still sets healing");
    u.can_heal_after_action = true;
    p.RestoreUnitMovement(4, reports);
    Check(u.eligible_to_heal, "heal after action override");
    p.civilization_level = 0xd959ec24;
    p.FinishFormationMoves(7, reports);
    p.RestoreFormationMovement(7, reports);
    Check(!u.eligible_to_heal && !p.units.at(3).eligible_to_heal && u.remaining_q8 == 512
          && p.formations.at(7).remaining_q8 == 256 && !p.formations.at(7).has_moved,
          "restore members before group and suppress barbarian healing");
}

// Test-only stream used by movement.py. All expected outputs stay in the reader.
template <class T>
void ReadOptional(std::istream& in, std::optional<T>& field) {
    bool present;
    if (in >> present && present) {
        in >> field.emplace();
    }
}

void ReadPlot(std::istream& in, Plot& p) {
    in >> p.location.x >> p.location.y >> p.city >> p.water >> p.has_city_attributes
       >> p.city_domain_valid >> p.district_complete;
    ReadOptional(in, p.district_free_embark);
    ReadOptional(in, p.terrain_cost);
    ReadOptional(in, p.feature_change);
    ReadOptional(in, p.improvement_change);
    bool present;
    if (in >> present && present) {
        auto& route = p.route.emplace();
        std::uint32_t bits;
        in >> route.pillaged >> route.bridged >> bits;
        route.cost = std::bit_cast<float>(bits);
    }
}

void PrintValues(const Values& v) {
    std::cout << ' ' << v.hard_minimum_q8 << ' ' << v.soft_maximum_q8 << ' ' << v.regular_q8
              << ' ' << v.to_plot_exit_q8;
}

void ReplayRestore(std::istream& in) {
    in.exceptions(std::ios::failbit | std::ios::badbit);
    Player p;
    Id member, group;
    std::int32_t resolved_max;
    in >> member >> group >> p.civilization_level >> resolved_max;
    auto& unit = p.units[member];
    auto& formation = p.formations[group];
    unit.formation = group;
    formation.members = {member};
    // Preserve the observed GetMaxMoves answer for this one restoration.
    // The capture does not include the full definition or diplomatic modifiers.
    unit.base_moves = resolved_max;
    in >> unit.activity >> unit.remaining_q8 >> unit.eligible_to_heal >> unit.can_heal_after_action
       >> unit.attacks_remaining >> unit.bonus_attacks >> unit.move_after_attacking
       >> unit.needs_attention >> formation.remaining_q8 >> formation.has_moved
       >> formation.moved_into_zoc;
    Reports reports;
    p.RestoreUnitMovement(member, reports);
    std::cout << unit.remaining_q8 << ' ' << unit.eligible_to_heal << ' ' << unit.attacks_remaining
              << ' ' << unit.needs_attention << ' ' << formation.remaining_q8 << ' '
              << formation.has_moved << ' ' << formation.moved_into_zoc << '\n';
}

void Replay(std::istream& in) {
    in.exceptions(std::ios::failbit | std::ios::badbit);
    Step s{};
    auto& p = s.parameters;
    in >> p.city_cost >> p.river_cost >> p.portal_cost >> p.embark_cost
       >> s.grid.width >> s.grid.height >> s.grid.wrap_x >> s.grid.wrap_y;
    ReadPlot(in, s.from);
    ReadPlot(in, s.to);
    std::int32_t terrain, feature, count;
    in >> terrain >> feature >> count;
    Formation group;
    Units units;
    for (int i = 0; i < count; ++i) {
        Id id;
        in >> id;
        group.members.push_back(id);
        auto& u = units[id];
        in >> u.escort_mobility >> u.ignore_rivers >> u.ignore_shores;
        for (auto* flags : {&u.invalid_terrain, &u.ignore_terrain, &u.ignore_feature}) {
            std::string bits;
            in >> bits;
            for (char bit : bits) {
                flags->push_back(bit == '1');
            }
        }
    }
    bool slowed;
    std::int32_t exit;
    in >> s.can_embark >> s.river_in_direction >> s.portal_has_exit >> s.moves.base
       >> s.moves.maximum_q8 >> s.moves.remaining_q8 >> exit >> slowed;
    const auto f = group.GetIgnores(units, terrain, feature);
    s.ignore = f;
    std::cout << f.terrain << ' ' << f.feature << ' ' << f.rivers << ' ' << f.shores
              << ' ' << s.grid.IsAdjacentPlotCoord(s.to.location, s.from.location)
              << ' ' << s.IsBridgeBetweenPlots();
    Values v;
    PrintValues(v);
    for (const auto phase : {&Step::ToPlotCity, &Step::ToPlotTerrain, &Step::ToPlotFeature,
                             &Step::ToPlotImprovement, &Step::AlongRoute, &Step::CrossingRiver,
                             &Step::CrossingPortal, &Step::Embarking, &Step::Disembarking}) {
        (s.*phase)(v);
        PrintValues(v);
    }
    Values aware;
    std::cout << ' ' << v.GetFinalCost() << ' ' << s.MovementCostNoZOC()
              << ' ' << s.MovementCost(slowed)
              << ' ' << s.MovementCost(aware, exit, ZoneOfControl::query, slowed);
    PrintValues(aware);
    std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--restore") {
            ReplayRestore(std::cin);
            return 0;
        }
        if (argc == 2 && std::string_view(argv[1]) == "--capture") {
            for (std::string line; std::getline(std::cin, line);) {
                std::istringstream in(line);
                Replay(in);
            }
            return 0;
        }
        CheckFormationPlacement();
        CheckPathDestination();
        CheckPathCache();
        CheckPathPreview();
        CheckPathValid();
        CheckPathTerritory();
        CheckValues();
        CheckPlotCosts();
        CheckRoutesAndRivers();
        CheckPortalAndShore();
        CheckZoneOfControl();
        CheckUnit();
        CheckFormation();
        CheckExpenditure();
        CheckFinishAndRestore();
        CheckManagerRestore();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
