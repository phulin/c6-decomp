#include "c6/deploy_operations.hpp"

#include "c6/fortify.hpp"
#include "construction_fixture.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::deploy_operations;
namespace init = initialization;
namespace uo = unit_operations;
namespace tp = teleport_operations;
using Locations = Rebase::Locations;
constexpr Hash deploy = 0x14153aa4;
constexpr PlotCoord home{6,6}, near{7,6}, far{8,6}, beyond{9,6};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture, ops::Effects {
    init::GrantPlayer& player = grants.State(0);
    movement::Player& roster = player.movement;
    ops::MoveServices moves{roster, *this};
    ObjectPairing pairs;
    ImprovementCapture capture{0, true, map, pairs};
    Rebase bases{capture, grants.occupants, grants.layer_zero_counts};
    std::vector<NotificationTarget> keys = std::vector<NotificationTarget>(map.GetPlotCount());
    TrainingDistricts districts{map, keys};
    tp::World transport{world, districts};
    uo::Results results;
    diplomacy::PlayerDiplomacy owner{}, ally{};
    diplomacy::DiplomaticRelations relations{3};
    World state{transport, relations};
    Deploy handler{state};
    uo::Definitions defs{{{deploy}, {0xc124d677}}};
    Registry registry{defs};
    std::map<Id, UnitEndPlot> end_plots;
    std::vector<ops::Event> events;
    std::vector<Hash> flags;
    std::vector<std::string> trace;
    Id hidden = -1, status = 1;
    bool placement_failed = false;

    init::StartingUnit& make_plane() {
        gameplay.Initialize(13);
        grants.types.resize(2);
        auto& type = grants.types[0];
        type.hash = 100;
        type.domain = type.layer = 1;
        type.promotion_class = "PROMOTION_CLASS_AIR_FIGHTER";
        type.formation_class = 0x31b700cb;
        type.combat = 65;
        type.base_moves = 2;
        grants.types[1].hash = 101;
        grants.types[1].formation_class = 0x9ad485f8;
        grants.plot = [](auto&, auto&) { return init::PlacementPlot{}; };
        return *grants.InitUnit(0, 0, home);
    }

    init::StartingUnit& plane = make_plane();
    movement::Unit& unit = roster.units.at(plane.id);
    TurnUnit live{unit, plane.health, plane.operations};
    ops::Context ctx{0,plane.id,0,-1,1,-1,-1,true,true,true,false,false,true,true,0,1};
    ops::PathCache cache;
    ops::FormationState group{roster.formations.at(*unit.formation), home, [&](Hash id) {
        return id == plane.id ? &actor : nullptr;
    }};
    ops::Manager actor{unit, plane.operations, &cache, ctx, *this, &group, &moves};
    const NotificationTarget child{0,1,plane.id}, district{0,3,0x30009};

    Fixture() {
        owner.player = 0;
        ally.player = 1;
        relations.players[0] = &owner;
        relations.players[1] = &ally;
        ctx.map = &map;
        ctx.visible_to_owner = [&](const auto& plot) { return plot.index != hidden; };
        ctx.visible_to_any_human = [](auto) { return false; };
        unit.activity = ops::awake;
        live.location = plane.operations.location;
        bases.units.push_back({live, &actor});
        bases.end_plot = [&](Id index) { return &end_plots.try_emplace(index, UnitEndPlot{index}).first->second; };
        live.plot = bases.end_plot(p->index);
        bases.roster = &player;
        bases.BindAirPlacement(moves);
        bases.BindChildren(moves);
        keys[p->index] = district;
        capture.districts.push_back({district, p->index, 1});
        districts.players[0] = capture.districts;
        pairs.AddChild(district, child);
        transport.bases = [&](Id id) -> Rebase& {
            check(id == 0, "owner roster");
            return bases;
        };
        registry.Initialize();
        registry.RegisterAvailable({.teleport = &transport, .deploy = &state});
        registry.Bind(ctx);
        moves.validate = [&](auto&, auto, Hash options, auto* alternate, auto, auto) {
            flags.push_back(options);
            return alternate && placement_failed ? 0 : status;
        };
        moves.edge = [](auto from, auto to) {
            movement::Step edge{{1,2,2,2}, {16,12,true,false}, {}, {}, {}, false,false,false,{}};
            edge.from.location = from;
            edge.to.location = to;
            edge.to.terrain_cost = 1;
            return edge;
        };
        moves.in_zoc = [](auto) { return false; };
        moves.ordinary.report_move = [&](auto& manager, auto) {
            const auto to = manager.operations.location;
            check(player.movement.formations.at(*unit.formation).GetLocation() == to && plane.layer == unit.layer &&
                  group.location == to && live.location == to && live.plot->index == map.GetPlotIndex(to)
                  && grants.occupants.IsUnitAt({0,plane.id}, to.x, to.y, 1), "placement before report");
            trace.push_back("move");
        };
        moves.ordinary.update_sight = [&](auto&, auto) { trace.push_back("sight"); };
        moves.ordinary.improvement_moved = [&](auto&, auto) { trace.push_back("entry"); };
        moves.ordinary.fortification_grants = [](auto) { return std::vector<Id>{}; };
        moves.ordinary.aftermath = [](auto&, auto, auto) {};
        trace.clear();
    }

    ops::Request request(PlotCoord target) {
        ops::Request out;
        check(Deploy::MakeRequest(registry, target, out), "make deploy order");
        return out;
    }
    bool allowed(PlotCoord target) { return handler.CanDeployInPlot(actor, map.GetPlot(target)); }
    void Send(Id, Hash, ops::Event event) override {
        events.push_back(event);
        if (event.type == ops::EventType::started) trace.push_back("start");
        if (event.type == ops::EventType::activity && unit.activity == ops::intercept)
            trace.push_back("intercept");
        if (event.type == ops::EventType::movement_completed) trace.push_back("complete");
    }
    void Send(movement::Event event) override {
        if (event.type == movement::EventType::unit_exhausted) trace.push_back("exhaust");
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
};

void registration() {
    Fixture f;
    // linux-operation-registry/native-1.json with synthetic unrelated rows.
    std::vector<uo::Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({0x10000000 + i});
    rows[6].hash = deploy;
    const uo::Definitions defs(std::move(rows));
    Registry registry(defs);
    registry.Initialize();
    ops::Request req;
    req.runtime_id = 93;
    req.directive = 12;
    req.flags = 7;
    req.append = req.from_user = true;
    check(!Deploy::MakeRequest(registry, home, req) && req.runtime_id == 93 && !req.parameters,
          "missing handler preserves output");
    const auto handler = Deploy::Create(f.state);
    check(Deploy::GetOperationHash() == deploy && handler->GetHash() == deploy &&
          f.handler.GetHash() == deploy && Deploy::Register(registry, f.state), "factory and registration");
    ops::Context ctx{};
    registry.Bind(ctx);
    const auto* installed = dynamic_cast<const Deploy*>(registry.GetHandler(6));
    check(installed && registry.SlotCount() == 63 && Deploy::GetOperationType(ctx) == 6 &&
          installed->GetType() == 6 && installed->GetHash() == deploy &&
          registry.GetHandlerFromHash(deploy) == installed, "archive slot 6 and reverse lookup");
    auto params = installed->MakeParameters();
    check(dynamic_cast<SingleLocation*>(params.get()) && params->target == init::invalid &&
          !installed->EditParameters(nullptr) && !installed->GetParameters(nullptr), "parameter shape");
    installed->EditParameters(params.get())->target = far;
    check(installed->GetParameters(params.get())->AsLocation() == far, "same parameter storage");
    req.parameters = params;
    check(Deploy::MakeRequest(registry, near, req) && req.runtime_id == 6 && req.parameters != params &&
          req.parameters->target == near && req.flags == 7 && req.directive == 12 &&
          req.from_user && req.append, "request replaces ID and payload only");
}

void deployment_terrain() {
    Fixture f;
    const auto target = f.map.GetPlotIndex(far);
    auto& tile = f.yields.plots.at(target);
    check(!f.handler.CanDeployInPlot(f.actor, nullptr) && f.allowed(home) && f.allowed(far),
          "self allowed and unowned plot at base range");
    tile.impassable = true;
    check(!f.allowed(far), "impassable");
    tile.impassable = false;
    tile.owner = 1;
    check(!f.allowed(far), "neutral owner");
    f.relations.SetIsAllied(0, 1, 0, 3);
    check(f.allowed(far), "allied territory");
    tile.feature = 2;
    check(f.allowed(far), "no feature definition");
    auto& feature = f.state.features[2];
    const auto& rows = feature.GetUnitMovements();
    check(!rows.GetCount() && !rows.At(0) && f.allowed(far), "empty movement collection");
    feature.movements.rows = {{true,false}, {false,true}};
    check(rows.GetCount() == 2 && !rows.At(2) && IsAllowPassthrough(*rows.At(0)) &&
          !IsAllowDestination(*rows.At(0)) && !IsAllowPassthrough(*rows.At(1)) &&
          IsAllowDestination(*rows.At(1)) && !f.allowed(far), "destination forbidden");
    feature.movements.rows[0] = {false,true};
    check(!f.allowed(far), "passthrough forbidden");
    feature.movements.rows[0] = {true,true};
    check(f.allowed(far), "only first rule controls deployment");
}

void parents_and_stacking() {
    Fixture f;
    const auto* district = &f.capture.districts[0];
    check(FindSlot(f.capture.districts, 9) == district && !FindSlot(f.capture.districts, UINT32_MAX) &&
          FindDistrict(f.capture, 0xff0009) == district && !FindDistrict(f.capture, 8),
          "district lookup by low word");
    f.pairs.RemoveChild(f.district, f.child);
    check(!f.allowed(near), "missing parent");
    f.pairs.AddChild({0,3,10}, f.child);
    check(!f.allowed(near), "missing district");
    f.pairs.MoveChild({0,3,9}, f.child);
    f.capture.districts[0].pillaged = true;
    check(f.allowed(far) && !f.allowed(beyond), "base range with no district damage gate");
    f.pairs.MoveChild({0,1,37}, f.child);
    check(!f.allowed(near), "missing carrier");
    auto& carrier = *f.grants.InitUnit(0, 1, beyond);
    f.pairs.MoveChild({0,1,carrier.id}, f.child);
    check(f.allowed(near) && !f.allowed(home), "carrier location");
    f.pairs.MoveChild({0,0x46,999}, f.child);
    check(!f.allowed(near), "off-map improvement");
    f.pairs.MoveChild({0,0x46,Hash(f.map.GetPlotIndex(near))}, f.child);
    check(f.allowed(beyond) && !f.actor.CanStart(f.request(beyond), near),
          "base range and current range independently enforced");
    check(f.state.GetUnit({0,carrier.id ^ 0x10000}) == &carrier && !f.state.GetUnit({-1,carrier.id}) &&
          !f.state.GetUnit({99,carrier.id}) && !f.state.GetUnit({0,UINT32_MAX}), "live roster lookup");
    f.grants.occupants.AddUnit({0,carrier.id}, beyond, 1, f.map);
    check(f.allowed(beyond), "different class in same layer");
    f.grants.types[1].formation_class = f.grants.types[0].formation_class;
    check(!f.allowed(beyond), "matching class blocks");
    f.grants.types[1].formation_class = 0x9ad485f8;
    auto& foreign = *f.grants.InitUnit(1, 1, beyond);
    check(f.allowed(beyond), "other layers ignored");
    f.grants.occupants.AddUnit({1,foreign.id}, beyond, 1, f.map);
    check(!f.allowed(beyond), "foreign occupant blocks regardless of class");
}

void admission() {
    Fixture f;
    auto& type = f.grants.types[0];
    auto req = f.request(far);
    uo::Results* out = nullptr;
    const auto can = [&](bool visible) { return f.handler.CanStart(f.actor, req, beyond, visible, out); };
    f.unit.domain = 2;
    check(!can(true) && !can(false), "non-air");
    f.unit.domain = 1;
    type.promotion_class.clear();
    check(!GetPromotionClass(type) && !can(true), "absent promotion");
    type.promotion_class = "PROMOTION_CLASS_AIR_BOMBER";
    check(GetPromotionClass(type) == type.promotion_class && !can(true) && !can(false), "bomber");
    type.promotion_class = "OTHER";
    f.unit.remaining_q8 = 0;
    f.hidden = f.map.GetPlotIndex(far);
    check(can(true) && !can(false), "visibility-only skips target even with zero remaining");
    f.hidden = -1;
    check(can(false), "maximum moves, actual origin and non-bomber");
    f.unit.modifiers.extra_moves = -1;
    check(!can(false), "resolved radius");
    f.unit.modifiers.extra_moves = 0;
    Locations found{999};
    const auto inspect = [&](PlotCoord coord) {
        f.handler.Inspect(f.actor, home, 1, *f.map.GetPlot(coord), found);
    };
    f.hidden = f.map.GetPlotIndex(near);
    inspect(near);
    inspect(far);
    f.hidden = -1;
    f.plot.impassable = true;
    inspect(home);
    inspect(near);
    check(found == Locations{999,103}, "candidate visibility, range, plot and append");
    f.plot.impassable = false;
    req.parameters.reset();
    check(!can(false), "no output for no destination");
    out = &f.results;
    f.results.arrays[tp::targets] = {89};
    f.results.arrays[4] = {42};
    f.ctx.visible_to_owner = [](const auto&) { return false; };
    check(!can(false) && f.results.arrays.at(tp::targets) == Locations{89}, "empty output leaves map alone");
    f.ctx.visible_to_owner = [](const auto& plot) { return plot.location.y == 6; };
    check(can(false) && f.results.arrays.at(tp::targets) == Locations{102,101,103,100,104} &&
          f.results.arrays.at(4) == Locations{42}, "center and ordered visible ring plots");
    check(!f.actor.CanStart(req) && f.actor.CanStart(req, {}, false, out),
          "registered handler collects only with caller output");
    req = f.request(init::invalid);
    f.unit.base_moves = 0;
    check(can(false) && f.results.arrays.at(tp::targets) == Locations{102}, "invalid target and zero radius");
    req = f.request(near);
    check(!can(false) && f.results.arrays.at(tp::targets) == Locations{102}, "explicit leaves map alone");
}

void start() {
    Fixture f;
    const auto seed = f.gameplay.GetSeed(), calls = f.gameplay.GetCallCount();
    auto req = f.request(far);
    req.parameters->modifiers = 0x2034;
    ops::StartData data;
    data.action = true;
    f.handler.Start(nullptr, ops::Node{}, data);
    check(data.remove && data.action && f.trace.empty(), "null actor only writes remove");
    data.remove = false;
    f.cache.path.push_back({0,0,0,1,1});
    f.plane.layer = -1; // Placement restores the layer from map membership.
    f.handler.Start(&f.actor, ops::Node(req), data);
    check(data.remove && data.action && f.unit.activity == ops::intercept &&
          f.events.front() == ops::Event{ops::EventType::started, deploy, 0} &&
          f.trace == std::vector<std::string>{"start","intercept","move","sight","entry","complete","exhaust"},
          "report, intercept, move, complete and finish");
    check(f.flags == std::vector<Hash>{1,0x8b} && f.cache.path.empty() && f.live.location == far &&
          f.pairs.GetParent(f.child) == f.district && !f.unit.remaining_q8 &&
          !f.group.formation.remaining_q8 && !f.grants.occupants.GetUnits(home,1).size() &&
          f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
          "modifiers, pairing, movement, membership and no RNG");
    for (int mode = 0; mode < 3; ++mode) {
        Fixture other;
        other.status = mode == 1 ? 0 : 1;
        other.placement_failed = mode == 2;
        ops::StartData outcome;
        other.handler.Start(&other.actor, ops::Node(other.request(mode ? near : home)), outcome);
        check(outcome.remove && !outcome.action && other.live.location == home &&
              other.unit.activity == ops::intercept && !other.unit.remaining_q8 &&
              other.trace == std::vector<std::string>{"start","intercept","exhaust"},
              "same plot, failed validation and failed placement all spend moves");
    }
}

void queue_and_return() {
    Fixture f;
    const auto calls = f.gameplay.GetCallCount();
    auto req = f.request(beyond);
    check(f.actor.Execute(req) == ops::Result::rejected_removed && f.actor.GetQueue().empty() &&
          f.live.location == home && f.unit.remaining_q8 == 512 && f.trace.empty(), "rejected order");
    check(f.registry.MakeRequest(deploy, {{uo::key::x,8},{uo::key::y,6}}, req) &&
          f.actor.Execute(req) == ops::Result::started && f.actor.GetQueue().empty() &&
          f.live.location == far && fortify::IsWaiting(f.unit), "dispatch through manager");
    movement::Placement rules{f.map, f.group.formation, f.roster.units, 0, 1};
    std::vector<const movement::Unit*> stack;
    rules.occupants = [&](PlotCoord loc, Id layer) -> movement::Occupants {
        stack.clear();
        for (const auto key : f.grants.occupants.GetUnits(loc, layer))
            stack.push_back(&f.roster.units.at(key.id));
        return stack;
    };
    rules.delayed_death = [&](const auto&) { return f.live.IsDelayedDeath(); };
    Patrol patrol{rules, {}};
    movement::Unit incoming;
    incoming.layer = 1;
    check(patrol.GetBestInterceptor(near, nullptr, -1, 1, &incoming, 0) == &f.unit,
          "deployment makes the adjacent aircraft eligible to intercept");
    f.roster.RestoreFormationMovement(*f.unit.formation, f);
    check(!f.unit.eligible_to_heal && !f.actor.IsReadyToMove() && f.unit.remaining_q8 == 512,
          "patrol retained after restoration");
    f.unit.can_heal_after_action = true;
    f.roster.RestoreUnitMovement(f.plane.id, f);
    check(f.unit.eligible_to_heal, "patrol healing exception");
    check(tp::ReBase::MakeRequest(f.registry, home, req) && f.actor.CanStart(req) &&
          f.actor.Execute(req) == ops::Result::started && f.actor.GetQueue().empty() &&
          f.live.location == home && f.unit.activity == fortify::heal && !f.unit.remaining_q8 &&
          f.pairs.GetParent(f.child) == f.district && f.gameplay.GetCallCount() == calls,
          "return to full parent through ReBase");
    check(!patrol.GetBestInterceptor(near, nullptr, -1, 1, &incoming, 0),
          "return removes patrol eligibility");
}

void patrol() {
    Fixture f;
    movement::Unit weaker = f.unit, stronger = f.unit, attacker = f.unit;
    weaker.activity = stronger.activity = ops::intercept;
    weaker.combat = 49;
    stronger.combat = 50;
    attacker.owner = 1;
    movement::Placement placement{f.map, f.group.formation, f.roster.units, 0, 1};
    std::map<Id, std::vector<const movement::Unit*>> stacks;
    std::vector<Id> visits;
    Id expected_layer = 1;
    placement.occupants = [&](PlotCoord location, Id layer) -> movement::Occupants {
        check(layer == expected_layer, "attacker layer or default zero");
        const auto index = f.map.GetPlotIndex(location);
        visits.push_back(index);
        return stacks[index];
    };
    auto& player = placement.players[1];
    player.player = &f.roster;
    player.alive = player.visibility = true;
    placement.relations = f.relations;
    placement.definitions[0] = {};
    const movement::Unit* dead = nullptr;
    placement.delayed_death = [&](auto& unit) { return &unit == dead; };
    placement.location = [](auto&) { return home; };
    bool visible = true;
    placement.visible = [&](Id viewer, PlotCoord) { return viewer == 1 && visible; };
    Id bonus = 256;
    std::vector<const movement::Unit*> scores;
    Patrol rules{placement, [&](const auto& unit, const auto& other) {
        check(&other == &attacker, "opponent for air defense");
        scores.push_back(&unit);
        return &unit == &weaker ? bonus : 0;
    }};
    check(rules.IsBetterInterceptorThan(nullptr, nullptr, &attacker) &&
          !rules.IsBetterInterceptorThan(nullptr, &weaker, &attacker) &&
          !rules.IsBetterInterceptorThan(&stronger, &weaker, nullptr) && scores.empty(),
          "null best, candidate or attacker");
    check(!rules.IsBetterInterceptorThan(&weaker, &stronger, &attacker) &&
          scores == std::vector<const movement::Unit*>{&weaker,&stronger},
          "candidate first, fixed point tie retains incumbent");
    ++bonus;
    check(rules.IsBetterInterceptorThan(&weaker, &stronger, &attacker), "one Q8 unit wins");
    bonus = INT32_MAX;
    check(!rules.IsBetterInterceptorThan(&weaker, &stronger, &attacker), "signed wrap");
    bonus = 0;
    const auto best = [&](Hash flags = 0, const movement::Unit* excluded = nullptr, Id owner = -1) {
        visits.clear();
        return rules.GetBestInterceptor(home, excluded, owner, 1, &attacker, flags);
    };
    const Id center = f.p->index, first = f.neighbor(0)->index, last = f.neighbor(5)->index;
    stacks[center] = {nullptr, &weaker};
    stacks[first] = {&stronger};
    check(best() == &weaker && visits == std::vector{center}, "center before stronger neighbor");
    stacks[center].push_back(&stronger);
    scores.clear();
    check(best(0,&stronger) == &weaker && scores.size() == 2, "excluded still compared");
    stacks[center].clear();
    stacks[first] = {&weaker};
    stacks[last] = {&stronger};
    check(best() == &stronger && visits.size() == 7 && visits.front() == center &&
          visits[1] == first && visits.back() == last, "all adjacent locations in direction order");
    check(!best(1), "peace");
    placement.relations.war_types[f.relations.index(0,1)] = 0;
    check(best(1) == &stronger && !best(1,nullptr,2), "war and requested owner");
    visible = false;
    check(!best(0x40) && best(0x100) == &stronger, "visibility only for flag 0x40");
    player.visibility = false;
    check(best(0x40) == &stronger, "null visibility service");
    dead = &stronger;
    weaker.remaining_q8 = 0;
    check(best() == &weaker && !best(4), "delayed death and movement gate");
    weaker.combat = 0;
    check(!best() && best(8) == &weaker, "allow noncombat");
    weaker.domain = 2;
    check(!best(8), "requires air");
    weaker.domain = 1;
    weaker.activity = ops::awake;
    check(!best(8), "requires patrol");
    weaker.activity = ops::intercept;
    weaker.owner = 1;
    check(!best(8), "exclude attacker owner");
    weaker.owner = 0;
    stacks[first] = {&weaker, &stronger};
    dead = nullptr;
    expected_layer = 0;
    check(rules.GetBestInterceptor(home, nullptr, -1, -1, nullptr, 0x49) == &weaker,
          "without attacker, compare zero strengths and skip war and visibility without owner");
}

} // namespace

int main() {
    try {
        registration();
        deployment_terrain();
        parents_and_stacking();
        admission();
        start();
        queue_and_return();
        patrol();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>
// XP2 test 0x227bcc0
void test_0x227bcc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227bcc0";
}
// XP2 test 0x227be00
void test_0x227be00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227be00";
}
// XP2 test 0x22934f0
void test_0x22934f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22934f0";
}
// XP2 test 0x2293260
void test_0x2293260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovement
// XP2 test 0x2234dc0
void test_0x2234dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2234dc0";
}
// XP2 test 0x227bfa0
void test_0x227bfa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227bfa0";
}
// XP2 test 0x227bfd0
void test_0x227bfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227bfd0";
}
// XP2 test 0x22932a0
void test_0x22932a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22932a0";
}
// XP2 test 0x2234e00
void test_0x2234e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2234e00";
}
// XP2 test 0x22cc240
void test_0x22cc240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22cc240";
}
// XP2 test 0x22cc770
void test_0x22cc770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22cc770";
}
// XP2 test 0x231c000
void test_0x231c000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c000";
}
// XP2 test 0x2234e10
void test_0x2234e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2234e10";
}
// XP2 test 0x2234e20
void test_0x2234e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2234e20";
}
// XP2 test 0x21f9570
void test_0x21f9570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f9570";
}
// XP2 test 0x231bfd0
void test_0x231bfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231bfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Deploy
// XP2 test 0x2d9c440
void test_0x2d9c440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9c440";
}
#endif // XP2 scaffold
