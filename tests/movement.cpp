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
    p.units[3].embarked = true;
    p.UpdateAttributes(7, r);
    Check(g.domain == 0 && g.embarked && g.includes_ranged && !g.can_capture && g.has_moved,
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
    g.SetHasMoved(p.units, false);
    Check(!p.units.at(4).needs_attention && !g.has_moved, "equal flag clears attention");
    p.SetHasMovedIntoZOC(7, true, r);
    p.SetHasMovedIntoZOC(7, true, r);
    Check(g.moved_into_zoc && r.events.size() == 2, "equal ZOC still reported");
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
