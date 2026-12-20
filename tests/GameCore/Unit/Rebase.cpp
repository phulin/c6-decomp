#include "GameCore/Unit/Rebase.hpp"
#include "Simulation/Movement/Reporter.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using Key = GameCore::Player::ComponentID;
using Locations = Rebase::Locations;
using namespace Simulation::SkipTurn;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Other {
    Simulation::Movement::Unit moves;
    Combat::MeleeUnit health;
    Operations ops;
    TurnUnit unit{moves, health, ops};

    Other(int owner, unsigned id, PlotCoord location) {
        health.owner = owner;
        health.id = id;
        moves.combat = 1;
        unit.location = ops.location = location;
    }
};

struct Fixture : Simulation::Movement::Reporter, Effects {
    static constexpr int start = 34;
    inline static const Key aircraft{PlayerTypes(2), 17, Key::UNIT}, base{PlayerTypes(2), start, Key::IMPROVEMENT};
    Simulation::Map::LiveCityMap map{16, 8, false, false};
    GameCore::ObjectPairing::Manager pairs;
    ImprovementCapture capture{2, true, map, pairs};
    Simulation::Movement::Player player;
    MoveServices world{player, *this};
    Simulation::Movement::Unit& moves = player.units[17];
    GameCore::Formation::Instance& formation = player.formations[7];
    Operations ops;
    Combat::MeleeUnit health;
    TurnUnit plane{moves, health, ops};
    Context ctx{};
    GameCore::Pathfinder::ResultNodeArray cache;
    FormationState group{formation, map.GetPlotXY(start), [this](auto id) {
        return id == aircraft.GetID() ? &manager : nullptr;
    }};
    GameCore::Unit::Operations::Manager manager{moves, ops, &cache, ctx, *this, &group, &world};
    GameCore::Map::UnitContainer occupants;
    std::map<int, std::uint8_t> counts;
    Rebase rules{capture, occupants, counts, {{plane, &manager}}};
    std::map<int, UnitEndPlot> end_plots;
    std::vector<std::string> trace;
    std::vector<Simulation::Movement::Event> reports;
    int hidden = -1, kills = 0, notices = 0, expected_origin = start;

    Fixture() {
        health.owner = ctx.owner = 2;
        health.id = ctx.unit_id = 17;
        ctx.map = &map;
        ctx.visible_to_owner = [&](const auto& plot) { return plot.index != hidden; };
        plane.location = ops.location = group.location;
        moves.owner = 2;
        moves.formation = 7;
        moves.activity = awake;
        moves.base_moves = 2;
        moves.remaining_q8 = formation.remaining_q8 = 128;
        moves.layer = 1;
        moves.domain = formation.domain = 1;
        formation.members = {17};
        occupants.AddUnit({PlayerTypes(2), 17, ComponentID::UNIT}, plane.location, moves.layer, map);
        rules.end_plot = [&](int index) {
            return &end_plots.try_emplace(index, UnitEndPlot{index}).first->second;
        };
        plane.plot = rules.end_plot(start);
        rules.BindCapture();
        rules.BindChildren(world);
        rules.BindAirPlacement(world);
        capture.at_war = [](int other) { return other == 3; };
        capture.notify = [&](int owner, unsigned type, PlotCoord where) {
            check(owner == 2 && type == 0xf9daff70 && where == map.GetPlotXY(expected_origin),
                  "forced notification at original base");
            ++notices;
            trace.emplace_back("notice");
        };
        capture.kill = [&](TurnUnit& unit, bool delayed, int killer) {
            check(delayed && killer == -1 && &unit == &plane, "stranded child death");
            ++kills;
            unit.health.delayed_death = true;
            trace.emplace_back("kill");
        };
        pairs.AddChild(base, aircraft);
        pairs.report = [&](unsigned type, Key, Key) {
            trace.emplace_back(type == pairs.removed ? "unpair" : "pair");
        };
        world.validate = [](const auto&, auto, auto, auto*, int, auto) { return 1; };
        world.edge = [](auto from, auto to) {
            GameCore::Rules::Movement::Instance step{{1,2,2,2}, {16,8,false,false}, {}, {}, {}, false,false,false,{}};
            step.from.location = from;
            step.to.location = to;
            step.to.terrain_cost = 1;
            return step;
        };
        world.in_zoc = [](auto) { return false; };
        auto& effects = world.ordinary;
        effects.report_move = [&](auto& actor, PlotCoord) {
            const auto to = plane.location;
            const auto& residents = occupants.GetUnits(to, moves.layer);
            check(to == actor.operations.location && group.location == to &&
                  plane.plot->index == map.GetPlotIndex(to) &&
                  std::ranges::find(residents, ComponentID{PlayerTypes(2), 17, ComponentID::UNIT}) != residents.end(),
                  "all positions and the layer grid updated before reporting");
            trace.emplace_back("report");
        };
        effects.update_sight = [&](auto&, auto) { trace.emplace_back("sight"); };
        effects.improvement_moved = [&](auto&, auto) { trace.emplace_back("improvement"); };
        effects.fortification_grants = [&](auto) {
            check(ops.fortify_turns == 0, "clear fortification before grants");
            return std::vector{3, 0, 2};
        };
        effects.aftermath = [&](auto&, auto, auto) { trace.emplace_back("after"); };
    }

    RebaseMember& air() { return rules.units.front(); }

    CapturePlot& improvement(int plot, int slots = 1) {
        capture.definitions[7] = {true, true, slots};
        capture.improvement_plots.push_back(plot);
        auto& site = capture.plots[plot];
        site.type = 7;
        site.improvement_owner = 2;
        return site;
    }

    Key district(int plot, int slots = 1) {
        Key key{PlayerTypes(2), static_cast<unsigned>(plot), Key::DISTRICT};
        capture.districts.push_back({key, plot, slots});
        return key;
    }

    Locations locations() {
        Locations out;
        const bool found = rules.GetReBaseLocations(&air(), map.GetPlot(start), out);
        check(found == !out.empty(), "location result follows accumulated vector");
        return out;
    }

    void Send(Simulation::Movement::Event event) override {
        reports.push_back(event);
        trace.emplace_back("points");
    }
    void Send(int, Simulation::Movement::Id, Event event) override {
        trace.emplace_back(event.type == EventType::activity ? "activity" : "complete");
    }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
};

void slots() {
    CaptureDistrict district{{PlayerTypes(2), 1, ComponentID::DISTRICT}, 0, INT32_MAX};
    check(!district.IsMarkedForDelete() && district.GetAirSlots() == INT32_MAX, "district defaults");
    district.marked_for_delete = true;
    district.extra_air_slots = 1;
    check(district.IsMarkedForDelete() && district.GetAirSlots() == INT32_MIN,
          "district slot addition wraps");
    check(CaptureDefinition{false, true, -2}.GetAirSlots() == -2, "signed improvement slots");
    Fixture f;
    auto& member = f.air();
    GameCore::Unit::Instance carrier{};
    member.carrier = &carrier;
    carrier.air_slot_modifier = 3;
    check(member.GetComponentID() == f.aircraft && !member.GetAirSlots(), "missing definition");
    member.definition_air_slots = 2;
    check(member.GetAirSlots() == 5, "unit definition and extra slots");
    carrier.air_slot_modifier = INT32_MAX;
    check(member.GetAirSlots() == INT32_MIN + 1, "unit slot overflow");
}

void inspect() {
    Fixture f;
    Other enemy{3, 91, f.map.GetPlotXY(36)};
    auto& site = f.improvement(36);
    site.layer_zero = {&enemy.unit};
    Locations out;
    const auto visit = [&](int index = 36) {
        f.rules.InspectImprovement(f.air(), *f.map.GetPlot(f.start), 2, *f.map.GetPlot(index), out);
    };
    visit();
    check(out == Locations{36}, "occupied candidate still passes when type index is unoccupied");
    f.capture.improvement_plots.push_back(7);
    f.capture.plots[7].layer_zero = {&enemy.unit};
    visit();
    f.capture.plots[7].layer_zero.clear();
    f.hidden = 36;
    visit();
    f.hidden = -1;
    f.improvement(37);
    visit(37);
    site.pillaged = true;
    visit();
    site.pillaged = false;
    site.improvement_owner = 1;
    visit();
    site.improvement_owner = 2;
    f.capture.definitions[7].air_slots = 0;
    visit();
    f.capture.definitions[7].air_slots = 1;
    const auto key = site.GetImprovementID(36);
    f.pairs.AddChild(key, {PlayerTypes(2), 9, ComponentID::UNIT});
    visit();
    check(out == Locations{36}, "type occupation, visibility, distance, damage, owner and slots");
    f.pairs.MoveChild(key, f.aircraft);
    visit();
    f.plane.location = f.map.GetPlotXY(36);
    visit();
    check(out == Locations{36,36}, "current parent bypasses capacity only");
    f.moves.activity = intercept;
    visit();
    check(out == Locations{36,36,36}, "interception permits current location");
}

void locations() {
    Fixture f;
    Locations out{99};
    check(!f.rules.GetReBaseLocations(nullptr, f.map.GetPlot(34), out) &&
          !f.rules.GetReBaseLocations(&f.air(), nullptr, out) &&
          f.rules.GetReBaseLocations(&f.air(), f.map.GetPlot(34), out) && out == Locations{99},
          "null rejection and append semantics");
    Other carrier{2, 18, f.map.GetPlotXY(36)}, other{2, 19, f.map.GetPlotXY(35)};
    carrier.health.delayed_death = true;
    f.rules.units.push_back({carrier.unit, nullptr, 1});
    f.rules.units.push_back({other.unit, nullptr, 1});
    f.district(38);
    f.district(36);
    f.district(39);
    f.district(35);
    f.capture.districts.back().marked_for_delete = true;
    f.district(33);
    f.capture.districts.back().city_delayed_death = true;
    f.district(32);
    f.capture.districts.back().complete = false;
    f.district(37);
    f.capture.districts.back().pillaged = true;
    f.district(34);
    f.improvement(37);
    f.improvement(35);
    f.hidden = 36;
    check(f.locations() == Locations{38,36,36,35,35,37},
          "twice max moves, district and unit order, duplicates then visible map rings");
    Other enemy{3, 91, f.map.GetPlotXY(34)};
    f.capture.plots[34].layer_zero = {&enemy.unit};
    check(f.locations() == Locations{36,35,35,37}, "origin occupation disqualifies every district");
    f.pairs.AddChild({PlayerTypes(2), 18, ComponentID::UNIT}, {PlayerTypes(2), 99, ComponentID::UNIT});
    f.pairs.MoveChild({PlayerTypes(2), 19, ComponentID::UNIT}, f.aircraft);
    f.rules.units.back().definition_air_slots = 0;
    check(f.locations() == Locations{35,35,37}, "full carrier skipped except current parent");
    f.moves.base_moves = 0;
    f.capture.plots[34].layer_zero.clear();
    f.moves.activity = intercept;
    check(f.locations() == Locations{34}, "range zero permits same-site intercept district");
}

void try_rebase() {
    Fixture f;
    const auto* from = f.map.GetPlot(f.start);
    check(!f.rules.TryReBase(nullptr, from, true) && !f.rules.TryReBase(&f.air(), nullptr, true) &&
          !f.rules.TryReBase(&f.air(), from, true), "missing unit, origin or candidate");
    const auto destination = f.district(38);
    f.district(35);
    f.health.delayed_death = true;
    check(!f.rules.TryReBase(&f.air(), from, true) && f.trace.empty(), "delayed death before search");
    f.health.delayed_death = false;
    f.formation.moved_into_zoc = true;
    f.formation.has_moved = true;
    f.ops.fortify_turns = 5;
    f.cache.path.push_back({1,1,1,1,1});
    check(f.rules.TryReBase(&f.air(), from, true) && f.pairs.GetParent(f.aircraft) == destination &&
          f.plane.location == f.map.GetPlotXY(38) && f.moves.activity == Fortify::heal,
          "first candidate wins and activates healing");
    check(f.trace.at(0) == "unpair" && f.trace.at(1) == "pair" && f.trace.at(2) == "activity" &&
          f.trace.at(3) == "points" && f.trace.back() == "notice" && f.notices == 1 &&
          f.reports.front() == Simulation::Movement::Event{Simulation::Movement::EventType::unit_moves,17,640},
          "pair then set activity, add full maximum, notify last");
    check(!f.moves.remaining_q8 && !f.formation.remaining_q8 && f.formation.has_moved &&
          !f.formation.moved_into_zoc && !f.ops.needs_movement_completion && f.cache.path.empty() &&
          f.ops.fortify_turns == 2 && f.occupants.GetUnits(f.plane.location, 1).size() == 1,
          "live formation, location, completion and exhaustion");
    Fixture no_retry;
    no_retry.district(35, 0);
    no_retry.pairs.MoveChild({PlayerTypes(2), 35, ComponentID::DISTRICT}, no_retry.aircraft);
    no_retry.district(36);
    check(!no_retry.rules.TryReBase(&no_retry.air(), no_retry.map.GetPlot(34), true) &&
          no_retry.moves.remaining_q8 == 128 && !no_retry.notices, "no retry after first failure");
}

void rebase_unit() {
    Fixture f;
    const auto from = f.plane.location, to = f.map.GetPlotXY(37);
    check(!f.rules.ReBaseUnit(f.air(), from, {-9999,0}, true) &&
          !f.rules.ReBaseUnit(f.air(), from, to, true) && f.trace.empty(), "rejections are inert");
    const auto district = f.district(37);
    auto& site = f.improvement(37);
    Other carrier{2, 28, to}, second{2, 29, to}, foreign{1, 28, to};
    f.rules.units.push_back({carrier.unit, nullptr, 1});
    f.rules.units.push_back({second.unit, nullptr, 1});
    site.layer_zero = {nullptr, &foreign.unit, &second.unit, &carrier.unit};
    f.occupants.AddUnit({PlayerTypes(2), 28, ComponentID::UNIT}, to, 1, f.map);
    f.occupants.AddUnit({PlayerTypes(2), 77, ComponentID::UNIT}, to, 0, f.map);
    f.occupants.AddUnit({PlayerTypes(1), 28, ComponentID::UNIT}, to, 0, f.map);
    f.occupants.AddUnit({PlayerTypes(2), 29, ComponentID::UNIT}, to, 0, f.map);
    f.occupants.AddUnit({PlayerTypes(2), 28, ComponentID::UNIT}, to, 0, f.map);
    const auto& ground = f.occupants.GetUnits(to);
    check(ground.size() == 4 && ground[0].GetID() == 77 && ground[2].GetID() == 29,
          "default plot container lookup selects layer zero in map order");
    f.world.validate = [](const auto&, auto, auto, auto*, int, auto) { return 0; };
    check(f.rules.ReBaseUnit(f.air(), from, to, false) && f.pairs.GetParent(f.aircraft) == district &&
          f.plane.location == from && !f.moves.remaining_q8 && !f.notices,
          "district before carrier, MoveTo rejection retains pairing and costs moves");
    f.trace.clear();
    check(f.rules.ReBaseUnit(f.air(), from, to, true) && f.trace.front() == "points" &&
          f.notices == 1, "existing full parent succeeds without repairing");
    f.capture.districts[0].pillaged = true;
    check(f.rules.ReBaseUnit(f.air(), from, to, false) &&
          f.pairs.GetParent(f.aircraft) == Key{PlayerTypes(2), 29, Key::UNIT}, "use ground order for carriers");
    f.rules.units.back().definition_air_slots = 0;
    check(f.rules.ReBaseUnit(f.air(), from, to, false) &&
          f.pairs.GetParent(f.aircraft) == Key{PlayerTypes(2), 29, Key::UNIT}, "carrier parent before positive slot test");
    f.pairs.MoveChild(f.base, f.aircraft);
    f.pairs.AddChild({PlayerTypes(2), 28, ComponentID::UNIT}, {PlayerTypes(2), 3, ComponentID::UNIT});
    site.pillaged = true;
    check(f.rules.ReBaseUnit(f.air(), from, to, false) &&
          f.pairs.GetParent(f.aircraft) == site.GetImprovementID(37),
          "direct placement skips improvement pillage check");
    site.improvement_owner = 1;
    check(!f.rules.ReBaseUnit(f.air(), from, to, true) && f.notices == 1, "foreign improvement");
}

void placement() {
    Fixture f;
    auto& unit = f.air();
    const auto to = f.map.GetPlotXY(36);
    check(!f.rules.MoveUnit(unit, {-1,0}) && !f.rules.PlaceUnit(unit, {-9999,0}) &&
          f.trace.empty() && f.moves.remaining_q8 == 128, "invalid destinations preserve movement");
    const auto from = f.plane.location;
    f.occupants.RemoveUnit({PlayerTypes(2), 17, ComponentID::UNIT}, from, -1);
    f.occupants.AddUnit({PlayerTypes(2), 17, ComponentID::UNIT}, from, 0, f.map);
    f.capture.plots[f.start].layer_zero.push_back(&f.plane);
    f.counts[f.start] = 1;
    check(f.rules.SetAirUnit(unit, to, 0xa, 0) == 1 && f.ops.needs_movement_completion &&
          !f.counts[f.start] && f.counts[36] == 1 && f.moves.layer == 0 &&
          f.occupants.GetUnits(from).empty() && f.capture.plots[f.start].layer_zero.empty() &&
          f.capture.plots[36].layer_zero == std::vector{&f.plane} &&
          f.trace == std::vector<std::string>{"report","sight","improvement","after"},
          "air child placement before completion");
    f.trace.clear();
    f.world.ordinary.visibility_state = [&](const auto& actor, auto where, bool arriving) {
        check(actor.operations.location == where && f.plane.location == where,
              "visibility sees the correct live coordinates");
        return arriving ? 0 : 2;
    };
    f.world.ordinary.report = [&](auto& actor, const Initialization::PlacementReport& event) {
        if (event.event == 0xbe121408) {
            check(event.parent == f.base && event.was_visible && !event.visible &&
                  actor.operations.needs_movement_completion, "deferred aircraft includes paired parent");
            f.trace.emplace_back("move");
        } else {
            check(event.event == 0xc1300ee7 && !actor.operations.needs_movement_completion,
                  "visibility loss follows completion");
            f.trace.emplace_back("hidden");
        }
    };
    check(f.rules.SetAirUnit(unit, from, 0xe, 0) == 1 && !f.ops.needs_movement_completion &&
          f.trace == std::vector<std::string>{"move","report","complete","hidden","sight","improvement","after"},
          "aircraft option four retains the standard move event and visibility ordering");
    f.world.ordinary.visibility_state = {};
    f.world.ordinary.report = {};
    f.ops.needs_movement_completion = true;
    f.trace.clear();
    f.world.validate = [](const auto&, auto, auto flags, auto* alternate, auto range, auto filter) {
        check(flags == 0x50 && alternate && range == INT32_MAX && !filter, "place validation flags");
        *alternate = {5,2};
        return 2;
    };
    check(f.rules.PlaceUnit(unit, to) && f.plane.location == PlotCoord{5,2} &&
          !f.moves.remaining_q8 && !f.ops.needs_movement_completion && f.trace.front() == "complete",
          "nonzero alternate status succeeds and completes outstanding movement");
    f.moves.remaining_q8 = 256;
    f.world.validate = [](const auto&, auto, auto, auto*, int, auto) { return 0; };
    check(!f.rules.PlaceUnit(unit, to) && !f.moves.remaining_q8, "failed place still finishes moves");
    f.moves.remaining_q8 = 256;
    check(f.rules.MoveUnit(unit, to) && !f.moves.remaining_q8 && f.plane.location == PlotCoord{5,2},
          "valid plot returns true despite failed movement");
    f.moves.remaining_q8 = f.formation.remaining_q8 = 512;
    f.world.validate = [](const auto&, auto, auto, auto*, int, auto) { return 1; };
    check(f.rules.MoveUnit(unit, to) && !f.moves.remaining_q8 && f.plane.location == to,
          "direct move with live placement");
}

void carrier_move() {
    Fixture f;
    const auto from = f.plane.location;
    const auto to = f.map.GetPlotXY(38);
    auto& carrier_moves = f.player.units[55];
    carrier_moves.formation = 9;
    auto& formation = f.player.formations[9];
    formation.members = {55};
    Operations ops;
    ops.location = to;
    Combat::MeleeUnit health;
    health.owner = 2;
    health.id = 55;
    TurnUnit carrier{carrier_moves, health, ops};
    carrier.location = to;
    GameCore::Pathfinder::ResultNodeArray cache;
    Context context = f.ctx;
    context.unit_id = 55;
    FormationState group{formation, to, {}};
    GameCore::Unit::Operations::Manager manager{carrier_moves, ops, &cache, context, f, &group, &f.world};
    group.find = [&](Simulation::Movement::Id id) { return id == 55 ? &manager : &f.manager; };
    f.capture.plots[38].layer_zero = {&carrier};
    f.occupants.AddUnit({PlayerTypes(2), 55, ComponentID::UNIT}, to, 0, f.map);
    f.rules.units.push_back({carrier, &manager, 1});
    const auto key = f.rules.units.back().GetComponentID();
    f.pairs.MoveChild(key, f.aircraft);
    f.moves.activity = intercept;
    MoveExecution moving(manager);
    check(moving.MoveChildren(from, f.map.GetPlotXY(36), true) && f.plane.location == from &&
          f.moves.activity == intercept && !f.notices, "in-range interceptor stays on patrol");
    check(moving.MoveChildren(from, to, true) && f.plane.location == to &&
          f.moves.activity == Fortify::heal && f.pairs.GetParent(f.aircraft) == key &&
          f.notices == 1 && !f.kills, "interceptor rejoins moving parent despite a full deck");
}

void forced() {
    Fixture f;
    f.improvement(34).pillaged = true;
    const auto next = f.district(36);
    f.capture.ExecuteForcedUnitRebase();
    check(f.pairs.GetParent(f.aircraft) == next && f.plane.location == f.map.GetPlotXY(36) &&
          f.notices == 1 && !f.kills, "forced capture path moves aircraft");
    f.capture.districts[0].pillaged = true;
    f.expected_origin = 36;
    f.capture.ExecuteForcedUnitRebase();
    check(f.notices == 2 && f.kills == 1 && f.trace.back() == "kill" && f.plane.IsDelayedDeath(),
          "forced second loss has no available base");
}

} // namespace

int main() {
    try {
        slots();
        inspect();
        locations();
        try_rebase();
        rebase_unit();
        placement();
        carrier_move();
        forced();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
