#include "c6/movement_operations.hpp"
#include "c6/fortify.hpp"
#include "c6/plot_yield.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

using namespace c6::movement_operations;
using c6::PlotCoord;
namespace mv = c6::movement;
namespace registry = c6::unit_operations;

void check(bool condition, const char* what) {
    if (!condition) throw std::runtime_error(what);
}

constexpr PlotCoord home{2, 3}, away{3, 3};
constexpr Hash first = 10, second = 0x80000002, escort = 12, guard = 13;

struct Fixture : ops::Effects, mv::Reporter {
    registry::Definitions rows{{{0x324e52e7}, {0x7fa205d1}, {ops::skip_hash}, {0x59047564},
                                {0x1124b3d3}, {ops::move_to_hash}, {0x411ac6df}, {0xcbb2f941},
                                {0x9c0b44c6}}};
    Registry handlers{rows};
    c6::Map map{8, 8, false, false};
    mv::Player player;
    mv::Plot tiles[64]{};
    std::map<Id, std::vector<const mv::Unit*>> stacks;
    std::map<Hash, ops::Manager*> actors;
    std::vector<Hash> moved, emptied, completed;
    std::vector<mv::Event> movement;
    std::vector<std::pair<Hash, Hash>> searches;
    std::vector<std::pair<Id, Hash>> lookups;
    std::vector<const mv::Unit*> edits;
    std::function<void(Id, Hash, const ops::Event&)> on_send;
    int pending = 0, blocking = 0;

    struct Group {
        mv::Formation& formation;
        ops::FormationState state;
        ops::PathCache path;
        mv::Placement rules;
        mv::TwoLayer finder{{8, 8, false, false}, {false, true}};
        ops::MoveServices services;

        Group(Fixture& f, Hash id, PlotCoord pos)
            : formation(f.player.formations[id]),
              state{formation, pos, [&f](Hash unit) { return f.actors.at(unit); }},
              rules{f.map, formation, f.player.units, 0, 0}, services{f.player, f} {
            formation.remaining_q8 = 512;
            formation.domain = 2;
            rules.definitions[1].formation_class_hash = rules.definitions[2].formation_class_hash = 99;
            rules.definitions[3].formation_class_hash = 12;
            rules.players[0].player = &f.player;
            rules.players[0].valid = true;
            rules.occupants = [&f](PlotCoord p, Id layer) -> mv::Occupants {
                check(layer == 0, "occupant layer");
                return f.stacks[f.map.GetPlotIndex(p)];
            };
            rules.plot = [&f](PlotCoord p) -> const mv::Plot& { return f.tiles[f.map.GetPlotIndex(p)]; };
            rules.delayed_death = [](const auto&) { return false; };
            rules.visible = [](auto, auto) { return true; };
            services.finder = &finder;
            services.BindPlacement(rules);
            services.edge = [this](auto from, auto to) {
                return mv::Step{{1, 2, 2, 2}, {8, 8, false, false}, rules.plot(from), rules.plot(to),
                                {}, false, false, false, {}};
            };
            services.slowed_by_zoc = [](auto, auto, auto) { return false; };
            services.in_zoc = [](auto) { return false; };
            services.children = [](auto&) { return std::vector<ops::Child>{}; };
            auto& q = finder.path.queries;
            q.is_automated = [this, &f](Hash unit) {
                f.searches.emplace_back(unit, finder.path.flags);
                return false;
            };
            q.revealed = [](auto) { return true; };
            q.canyon = [](auto) { return false; };
            q.hills = [](auto) { return false; };
            q.adjacent_nonrevealed = [](auto) { return 0; };
            q.feature = [](auto) { return std::nullopt; };
            q.edge = services.edge;
            q.renewal_zoc = q.slowed_by_zoc = [](auto, auto) { return false; };
            q.portal_exits = [](auto) { return std::span<const PlotCoord>{}; };
            auto& place = services.ordinary;
            place.remove = [&f](auto& actor, auto p) {
                auto& stack = f.stacks[f.map.GetPlotIndex(p)];
                check(std::erase(stack, &actor.unit) == 1, "remove current occupant");
            };
            place.add = [&f](auto& actor, auto p) {
                f.stacks[f.map.GetPlotIndex(p)].push_back(&actor.unit);
                f.moved.push_back(actor.context.unit_id);
            };
            place.report_move = place.update_sight = place.improvement_moved = [](auto&, auto) {};
            place.fortification_grants = [](auto) { return std::vector<Id>{}; };
            place.aftermath = [](auto&, auto, auto) {};
        }
    } left{*this, 0, home}, right{*this, 1, away};

    struct Actor {
        ops::Context context;
        ops::Operations orders;
        ops::Manager manager;

        Actor(Fixture& f, Hash id, Hash group, Id type, Group& g)
            : context{0, id, 0, -1, 17, -1, -1, true, true, true, false, false, true, true, 1, 1},
              manager{f.player.units[id], orders, &g.path, context, f, &g.state, &g.services} {
            f.actors[id] = &manager;
            context.map = &f.map;
            context.visible_to_owner = [](auto&) { return true; };
            orders.location = g.state.location;
            auto& unit = manager.unit;
            unit.formation = group;
            unit.owner = context.owner;
            unit.activity = ops::awake;
            unit.domain = 2;
            unit.type = type;
            unit.base_moves = 2;
            unit.remaining_q8 = 512;
            g.formation.members.push_back(id);
            f.stacks[f.map.GetPlotIndex(orders.location)].push_back(&unit);
        }
    } a{*this, first, 0, 1, left}, b{*this, second, 1, 2, right};

    World world{
        [&](Id owner, Hash id) -> ops::Manager* {
            lookups.emplace_back(owner, id);
            return actors.contains(id) && actors.at(id)->context.owner == owner ? actors.at(id) : nullptr;
        },
        [&](const ops::Manager& actor) -> const mv::Placement& {
            return actor.formation == &left.state ? left.rules : right.rules;
        },
        [&](const mv::Unit& unit) -> ops::Manager* {
            edits.push_back(&unit);
            for (auto [id, manager] : actors) if (&manager->unit == &unit) return manager;
            return nullptr;
        },
        1};

    Exploration exploration{};

    Fixture() {
        for (Id i = 0; i < 64; ++i) {
            tiles[i].location = map.GetPlotXY(i);
            tiles[i].terrain_cost = 1;
        }
        handlers.Initialize();
        handlers.RegisterAvailable({.movement = &world, .exploration = &exploration});
        handlers.Bind(a.context);
        handlers.Bind(b.context);
    }

    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id owner, Hash id, ops::Event e) override {
        if (on_send) on_send(owner, id, e);
        if (e.type == ops::EventType::emptied) emptied.push_back(id);
        if (e.type == ops::EventType::movement_completed) completed.push_back(id);
    }
    void ProcessPending() override { ++pending; }
    void UpdateEndTurnBlockingState(Id owner) override { check(owner == 0, "blocking owner"); ++blocking; }
    void Send(mv::Event e) override { movement.push_back(e); }
};

void archived_registry() {
    // linux-operation-registry/native-1.json, seven observed definition positions.
    // The other slots have synthetic unregistered hashes.
    std::vector<registry::Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({0xbe000000u + i});
    rows[1].hash = 0x9c0b44c6;
    rows[8].hash = 0x324e52e7;
    rows[9].hash = 0x1124b3d3;
    rows[20].hash = 0x59047564;
    rows[35].hash = 0x411ac6df;
    rows[49].hash = 0x7fa205d1;
    rows[53].hash = 0xcbb2f941;
    registry::Definitions definitions(std::move(rows));
    Fixture f;
    Registry r(definitions);
    r.Initialize();
    r.RegisterAvailable({.movement = &f.world, .exploration = &f.exploration});
    check(RouteTo::Register(r) && WaitFor::Register(r, f.world), "register route and wait");
    check(r.SlotCount() == 63 && dynamic_cast<AutomateExplore*>(r.GetHandler(1)) &&
          dynamic_cast<Disembark*>(r.GetHandler(8)) &&
          dynamic_cast<Embark*>(r.GetHandler(9)) && dynamic_cast<MoveToUnit*>(r.GetHandler(20)) &&
          dynamic_cast<RouteTo*>(r.GetHandler(35)) && dynamic_cast<SwapUnits*>(r.GetHandler(49)) &&
          dynamic_cast<WaitFor*>(r.GetHandler(53)), "archived definition slots");
    for (const Hash slot : {1, 8, 9, 20, 35, 49, 53}) {
        const auto hash = definitions.At(slot)->hash;
        const auto* handler = r.GetHandlerFromHash(hash);
        check(handler == r.GetHandler(slot) && handler->GetType() == Id(slot) &&
              handler->GetHash() == hash && r.GetHandlerIDFromHash(hash) == Id(slot),
              "archived lookup and reverse lookup");
        const auto parameters = r.MakeParameters(slot);
        if (slot == 20 || slot == 53)
            check(dynamic_cast<UnitTarget*>(parameters.get()), "unit factory");
        else
            check(dynamic_cast<registry::SingleLocation*>(parameters.get()), "location factory");
    }
}

void registration() {
    Fixture f;
    Registry r(f.rows);
    ops::Context context{};
    r.Bind(context);
    check(Embark::GetOperationType(context) == -1 && Disembark::GetOperationType(context) == -1 &&
          SwapUnits::GetOperationType(context) == -1 && MoveToUnit::GetOperationType(context) == -1,
          "unregistered classes");
    check(RouteTo::GetOperationType(context) == -1 && WaitFor::GetOperationType(context) == -1,
          "unregistered route and wait");
    check(RouteTo::GetOperationHash() == 0x411ac6df && RouteTo{}.GetHash() == 0x411ac6df &&
          RouteTo::Create()->GetHash() == 0x411ac6df && RouteTo::Register(r) &&
          RouteTo::GetOperationType(context) == 6, "Route To registration");
    check(WaitFor::GetOperationHash() == 0xcbb2f941 && WaitFor{f.world}.GetHash() == 0xcbb2f941 &&
          WaitFor::Create(f.world)->GetHash() == 0xcbb2f941 && WaitFor::Register(r, f.world) &&
          WaitFor::GetOperationType(context) == 7, "Wait For registration");
    check(Embark::GetOperationHash() == 0x1124b3d3 && Embark{}.GetHash() == 0x1124b3d3 &&
          Embark::Create()->GetHash() == 0x1124b3d3 && Embark::Register(r), "Embark registration");
    check(Disembark::GetOperationHash() == 0x324e52e7 && Disembark{}.GetHash() == 0x324e52e7 &&
          Disembark::Create()->GetHash() == 0x324e52e7 && Disembark::Register(r), "Disembark registration");
    check(SwapUnits::GetOperationHash() == 0x7fa205d1 && SwapUnits{f.world}.GetHash() == 0x7fa205d1 &&
          SwapUnits::Create(f.world)->GetHash() == 0x7fa205d1 && SwapUnits::Register(r, f.world),
          "Swap Units registration");
    check(MoveToUnit::GetOperationHash() == 0x59047564 && MoveToUnit{f.world}.GetHash() == 0x59047564 &&
          MoveToUnit::Create(f.world)->GetHash() == 0x59047564 && MoveToUnit::Register(r, f.world),
          "Move To Unit registration");
    check(Embark::GetOperationType(context) == 4 && Disembark::GetOperationType(context) == 0 &&
          SwapUnits::GetOperationType(context) == 1 && MoveToUnit::GetOperationType(context) == 3,
          "slot IDs follow definitions");
    r.Uninitialize();
    r.RegisterAvailable();
    check(r.GetHandler(0) && r.GetHandler(4) && !r.GetHandler(1) && !r.GetHandler(3) &&
          f.handlers.GetHandler(1) && f.handlers.GetHandler(3), "world bindings");
    const auto absent = SwapUnits::MakeRequest(r, 1, 2, -1);
    check(absent.runtime_id == -1 && !absent.parameters && !absent.flags, "no swap handler");
    const auto request = SwapUnits::MakeRequest(f.handlers, -3, 7, -1);
    check(request.runtime_id == 1 && request.flags == -1 && request.parameters->GetModifiers() == -1 &&
          request.parameters->target == PlotCoord{-3, 7} && !request.append && !request.from_user,
          "swap request flag copies");
    auto args = SwapUnits{f.world}.MakeParameters();
    auto& loc = dynamic_cast<registry::SingleLocation&>(*args);
    check(!loc.AsLocation().IsValid(), "initial swap location");
    loc.SetAsLocation(-4, INT32_MAX);
    check(loc.AsLocation() == PlotCoord{-4, INT32_MAX}, "coordinate width");
}

void explore_registration() {
    Fixture f;
    Registry registry(f.rows);
    registry.Initialize();
    registry.RegisterAvailable();
    ops::Context context{};
    registry.Bind(context);
    check(AutomateExplore::GetOperationType(context) == -1, "explore needs external queries");
    check(AutomateExplore::GetOperationHash() == 0x9c0b44c6 &&
          AutomateExplore{f.exploration}.GetHash() == 0x9c0b44c6 &&
          AutomateExplore::Create(f.exploration)->GetHash() == 0x9c0b44c6 &&
          AutomateExplore::Register(registry, f.exploration) &&
          AutomateExplore::GetOperationType(context) == 8, "explore registration");
    const auto& handler = dynamic_cast<const AutomateExplore&>(*registry.GetHandler(8));
    auto params = handler.MakeParameters();
    auto* location = handler.EditParameters(params.get());
    check(location && !location->AsLocation().IsValid(), "explore location default");
    location->SetAsLocation(2, 3);
    check(handler.GetParameters(params.get()) == location && location->AsLocation() == home &&
          !handler.GetParameters(nullptr) && !handler.EditParameters(nullptr), "explore payload identity");
    ops::ProcessingData data{4, 1, away, true, false, true, false};
    const auto before = data;
    check(!handler.CheckComplete(f.a.manager, {}, data) && data == before, "explore leaves done set");
    data.done = false;
    check(!handler.CheckComplete(f.a.manager, {}, data) && !data.done, "explore never marks completion here");
}

void explore_admission() {
    Fixture f;
    auto& actor = f.a.manager;
    auto& unit = actor.unit;
    auto& world = f.exploration;
    AutomateExplore handler(world);
    ops::Request order;
    check(f.handlers.MakeRequest(handler.GetHash(), {}, order) && !order.parameters->target.IsValid(),
          "explore needs no argument coordinates");
    for (Id formation : {-1, 0, 1, 2, 3, 4}) {
        unit.formation_class = formation;
        for (Id domain : {-1, 0, 1, 2, 3, 4}) {
            unit.domain = domain;
            const bool eligible = (formation == 0 || formation == 3) && (domain == 0 || domain == 2);
            check(handler.CanStart(actor, order, {}, true) == eligible, "explore visibility class and domain");
            if (!eligible) check(!handler.CanStart(actor, order, home, false), "explore early rejection");
        }
    }
    unit.formation_class = 3;
    unit.domain = 0;
    f.a.context.player_human = false;
    check(!handler.CanStart(actor, order, {}, true), "owner human flag gates visibility");
    auto target = away;
    int queries = 0;
    world.find_exploration_point = [&](const auto& current, Hash flags, auto& points, bool initial) {
        check(&current == &actor && flags == 0x42 && initial && points.empty() && points.capacity() >= 2,
              "admission query starts fresh with whole move reserve");
        ++queries;
        points.push_back(home);
        return target;
    };
    check(!actor.CanStart(order) && queries == 1, "nonhuman admission still queries target");
    f.a.context.player_human = true;
    f.a.context.unit_human = false;
    f.a.context.disabled = true;
    check(!actor.CanStart(order) && queries == 1, "disabled before exploration query");
    f.a.context.disabled = false;
    f.left.formation.members.push_back(second);
    check(actor.CanStart(order) && queries == 2, "no results map skips formation and influence checks");

    using Report = registry::Results::Report;
    using Reason = Report::Reason;
    c6::plot_yield::Definitions definitions{};
    definitions.improvements.push_back({.hash = 11, .goody = true});
    c6::plot_yield::Rules plots(f.map, definitions);
    auto& destination = plots.plots.at(f.map.GetPlotIndex(away));
    destination.improvement = 0;
    registry::Results preview;
    world.plots = &plots;
    check(handler.CanStart(actor, order, home, true, &preview) && queries == 2 && preview.reports.empty(),
          "visibility never reports");
    const auto rejected = [&](Report failure) {
        auto& failures = preview.reports[0x87150719];
        const auto previous = failures.size();
        check(!actor.CanStart(order, home, false, &preview) && failures.size() == previous + 1 &&
              failures.back() == failure, "first applicable exploration rejection");
    };
    rejected({Reason::goody_hut, 0});
    destination.improvement = -1;
    rejected({Reason::formation});
    f.left.formation.members.pop_back();
    Id influence = 1;
    world.get_influence = [&](Id owner, PlotCoord p) {
        check(owner == 0 && p == home, "check danger at actor");
        return influence;
    };
    rejected({Reason::danger});
    influence = -1;
    bool promote = true;
    world.can_promote = [&](const auto&) { return promote; };
    rejected({Reason::promotion});
    promote = false;
    check(actor.CanStart(order, {}, false, &preview), "negative influence permits admission");
    target = {50, 50};
    check(actor.CanStart(order, {}, false, &preview), "coordinate validity alone, no plot required");
    target = PlotCoord::Default();
    check(!actor.CanStart(order, {}, false, &preview) && preview.reports.at(0x87150719).size() == 4,
          "invalid target has no diagnostic");
    promote = true;
    rejected({Reason::promotion});
    check(!actor.CanStart(order) && f.searches.empty() && f.movement.empty(), "no target or movement");
}

void explore_stops() {
    Fixture f;
    auto& actor = f.a.manager;
    auto& world = f.exploration;
    AutomateExplore handler(world);
    const auto stopped = [&] {
        ops::ProcessingData data{8, -2, away, false, true, true, true};
        auto expected = data;
        expected.done = true;
        check(!handler.Update(actor, {}, data) && data == expected && f.movement.empty(),
              "first exploration guard only writes done");
    };
    actor.operations.delayed_death = true;
    stopped();
    actor.operations.delayed_death = false;
    actor.unit.remaining_q8 = 0;
    stopped();
    actor.unit.remaining_q8 = 512;
    Id influence = -1;
    world.get_influence = [&](auto, auto) { return influence; };
    stopped();
    influence = 0;
    bool promote = true;
    world.can_promote = [&](const auto&) { return promote; };
    stopped();
    promote = false;
    f.left.formation.members.push_back(second);
    stopped();
    f.left.formation.members.pop_back();
    int queries = 0;
    auto target = PlotCoord::Default();
    world.find_exploration_point = [&](const auto&, Hash flags, auto& points, bool initial) {
        check(flags == 0x1042 && initial && points.empty(), "first update destination");
        ++queries;
        return target;
    };
    stopped();
    target = home;
    f.left.formation.moved_into_zoc = true;
    stopped();
    check(queries == 2 && actor.unit.remaining_q8 == 512, "ZOC tested after choosing a valid point");
    f.left.formation.moved_into_zoc = false;
    actor.unit.needs_attention = true;
    ops::ProcessingData data{7, 3, away, true, false, true, false};
    auto expected = data;
    expected.done = false;
    check(!handler.Update(actor, {}, data) && data == expected && queries == 3 &&
          !actor.unit.CanMove() && !actor.unit.needs_attention && !f.left.formation.CanMove() &&
          f.movement == std::vector<mv::Event>{{mv::EventType::unit_moves, first, 0},
              {mv::EventType::unit_exhausted, first, {}}, {mv::EventType::unit_moves, first, 0}} &&
          f.moved.empty(), "valid point without progress finishes moves and keeps operation");
}

void explore_retarget() {
    constexpr PlotCoord step{1, 3};
    for (const bool interrupted : {false, true}) {
        Fixture f;
        auto& actor = f.a.manager;
        auto& world = f.exploration;
        AutomateExplore handler(world);
        int queries = 0;
        std::vector<PlotCoord> seen;
        world.get_influence = [&](Id owner, PlotCoord p) {
            check(owner == 0, "owner influence");
            seen.push_back(p);
            return interrupted && p == step ? 1 : 0;
        };
        world.can_promote = [](const auto&) { return false; };
        world.find_exploration_point = [&](const auto& current, Hash flags, auto& points, bool initial) {
            check(flags == 0x1042 && initial == (queries == 0), "repeat query flag");
            ++queries;
            if (initial) {
                points.push_back(home);
                return step;
            }
            check(current.operations.location == step && points == std::vector{home},
                  "scratch coordinates persist across destinations");
            return PlotCoord::Default();
        };
        ops::ProcessingData data;
        data.done = true;
        check(!handler.Update(actor, {}, data) && !data.done && !data.action &&
              seen == std::vector{home, step} && f.moved == std::vector{first} &&
              actor.operations.location == step && actor.unit.remaining_q8 == (interrupted ? 256 : 0) &&
              queries == (interrupted ? 1 : 2), "danger preserves moves, missing later target spends them");
    }
}

void explore_order() {
    Fixture f;
    auto& actor = f.a.manager;
    actor.unit.formation_class = 0;
    constexpr PlotCoord end{0, 3};
    std::vector<Hash> flags_seen;
    auto& world = f.exploration;
    world.get_influence = [](auto, auto) { return 0; };
    world.can_promote = [](const auto&) { return false; };
    auto target = end;
    world.find_exploration_point = [&](const auto&, Hash flags, auto& points, bool initial) {
        check(initial && points.empty(), "separate scratch vectors for admission and each update");
        points.push_back(end);
        flags_seen.push_back(flags);
        return target;
    };
    ops::Request order;
    check(f.handlers.MakeRequest(AutomateExplore::GetOperationHash(),
          {{registry::key::x, 3}, {registry::key::y, 3}, {registry::key::modifiers, 4}}, order) &&
          order.parameters->target == away, "read location payload");
    order.from_user = true;
    check(actor.Execute(order) == ops::Result::continued && actor.operations.queue.size() == 1 &&
          actor.operations.queue.front().runtime_id == 8 && actor.unit.activity == ops::operation &&
          actor.operations.GetAutomateType() == -1 && actor.operations.timer == 0 &&
          f.pending == 1 && f.blocking == 1, "user order waits for next round");
    check(flags_seen == std::vector<Hash>{0x42, 0x1042} && f.moved == std::vector{first, first} &&
          f.left.state.location == end && actor.operations.location == end &&
          !actor.unit.CanMove() && !f.left.formation.CanMove() && !f.searches.empty() &&
          f.searches.front() == std::pair{first, 0x1142u}, "repeat MoveTo for one supplied destination");
    ++f.a.context.turn;
    f.player.RestoreFormationMovement(0, f);
    target = PlotCoord::Default();
    check(actor.Activate() == ops::Result::continued && flags_seen == std::vector<Hash>{0x42, 0x1042, 0x1042} &&
          actor.operations.queue.empty() && actor.unit.activity == ops::awake && actor.unit.remaining_q8 == 512 &&
          f.emptied == std::vector{first}, "new turn with no first point ends order without spending moves");
    check(actor.Execute(order) == ops::Result::rejected_removed && actor.operations.queue.empty() &&
          flags_seen.back() == 0x42 && f.moved.size() == 2 && actor.unit.remaining_q8 == 512,
          "new order rejects before update when out of targets");
}

template<class Shore>
void shore() {
    Fixture f;
    Shore handler;
    auto& actor = f.a.manager;
    actor.unit.embarked = std::is_same_v<Shore, Disembark>;
    actor.unit.modifiers.embarked_base = 2;
    const bool initial = actor.unit.embarked;
    ops::Request order;
    check(f.handlers.MakeRequest(handler.GetHash(), {{registry::key::x, 3}, {registry::key::y, 3}}, order)
          && handler.GetTargetPlot(actor, order) == f.map.GetPlot(away), "inherited location parameters");
    check(!handler.CanStart(actor, order, home, true) && !handler.CanStart(actor, {}, {}, false),
          "shore preview and execution rejected");
    ops::StartData data;
    handler.Start(actor, order, data);
    check(data.action && !data.remove && actor.unit.embarked == initial && f.a.orders.location == home,
          "shore start sets action alone");
    check(actor.Execute(order) == ops::Result::rejected_removed && actor.operations.queue.empty() &&
          !actor.operations.timer && actor.unit.embarked == initial && actor.unit.remaining_q8 == 512,
          "normal dispatch rejects before start");
    actor.unit.remaining_q8 = 255;
    check(actor.Execute(order) == ops::Result::rejected_retained && actor.operations.queue.size() == 1,
          "rejected order survives after moving");
}

void move_to_unit() {
    Fixture f;
    MoveToUnit handler(f.world);
    auto& actor = f.a.manager;
    auto& target = f.b.manager;
    check(!handler.CanStart(actor, {}, home, false) && !IsImmobile(target), "missing parameters");
    ops::Request order{{3, -1, handler.MakeParameters()}};
    constexpr Hash owner_key = 0xd6ee6f87, id_key = 0x438a2440;
    check(order.parameters->Read({{owner_key, 0}}) && !handler.CanStart(actor, order, home, true) &&
          f.lookups.empty(), "incomplete component ID skips lookup");
    check(f.handlers.MakeRequest(handler.GetHash(), {{owner_key, 0x10000}, {id_key, second}}, order),
          "unit request");
    std::stringstream packet;
    order.parameters->modifiers = 17;
    registry::Codec codec{f.handlers};
    codec.WriteRequest(packet, order);
    order.parameters.reset();
    codec.ReadRequest(packet, order);
    check(packet.str().size() == 28 && order.parameters->modifiers == 17, "single unit wire request");
    f.a.context.immobile = true;
    check(handler.CanStart(actor, order, home, false) && f.lookups.back() == std::pair{0, second} &&
          !handler.CanStart(actor, order, away, true), "target mobility, signed owner and preview plot");
    const auto invalid_read = [&](std::optional<PlotCoord> plot) {
        try { handler.CanStart(actor, order, plot, false); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    };
    check(invalid_read({}), "mobile target requires a comparison plot");
    registry::Results results;
    results.scalars[123] = -8;
    const auto saved = results;
    f.b.context.has_plot = false;
    check(actor.CanStart(order, {}, true, &results) && !actor.CanStart(order, away, false, &results) &&
          results == saved, "live target coordinates are independent of plot assignment and output");
    f.b.context.has_plot = true;
    target.unit.domain = 3;
    check(IsImmobile(target) && !handler.CanStart(actor, order, home, true) &&
          !handler.CanStart(actor, order, {}, false), "immobile domain precedes plot access");
    target.unit.domain = 2;
    f.b.context.immobile = true;
    check(IsImmobile(target) && !handler.CanStart(actor, order, home, false), "immobile flag");
    f.b.context.immobile = false;
    check(handler.GetTargetPlot(actor, order) == f.map.GetPlot(away) &&
          handler.CalculateTimer(actor, order, 5, 4) == 2 &&
          handler.CalculateTimer(actor, order, -1, 4) == -1, "remote target timer");
    f.b.context.has_plot = false;
    check(!handler.GetTargetPlot(actor, order), "live unit without a plot");
    f.b.context.has_plot = true;
    f.b.orders.location = home;
    check(handler.CalculateTimer(actor, order, 5, 3) == 8 &&
          handler.CalculateTimer(actor, order, INT32_MAX, 1) == INT32_MIN, "same plot timer");
    f.b.orders.location = away;
    ops::ProcessingData data{4, 7, home, false, false, true};
    auto before = data;
    check(!handler.Update(actor, order, data) && before == data && !ops::MoveTo::ChangeSelectionCycle(actor)
          && !handler.TimerComplete(actor, order, data) && before == data, "no step or cycle effect");
    before.done = true;
    check(!handler.CheckComplete(actor, order, data) && before == data, "present target completes at distance");
    check(actor.Execute(order) == ops::Result::continued && f.emptied == std::vector{first} &&
          actor.unit.remaining_q8 == 512 && f.a.orders.location == home && f.moved.empty() &&
          f.a.orders.queue.empty() && f.pending == 1 && f.blocking == 1, "queued completion without movement");
    f.actors.erase(second);
    check(invalid_read(home) && !handler.GetTargetPlot(actor, order) &&
          handler.CalculateTimer(actor, order, 5, 2) == 2, "stale target guard");
    data.done = false;
    bool rejected = false;
    try { handler.CheckComplete(actor, order, data); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && !data.done, "missing unit cannot produce a location comparison");
}

void move_to_unit_completion() {
    Fixture f;
    MoveToUnit handler(f.world);
    auto& actor = f.a.manager;
    auto parameters = std::make_shared<UnitTarget>();
    const ops::Node node{ops::Operation{3, -1, parameters}};
    ops::ProcessingData data{8, -1, away, false, true, true};
    const auto original = data;
    auto missing = [&] {
        try { handler.CheckComplete(actor, node, data); }
        catch (const std::invalid_argument&) { return data == original; }
        return false;
    };
    check(missing() && f.lookups.empty(), "invalid ID cannot reach a roster");
    parameters->unit.SetAsUnitID(0, second);
    f.b.context.immobile = true;
    f.b.context.has_plot = false;
    auto completed = original;
    completed.done = true;
    check(!handler.CheckComplete(actor, node, data) && data == completed && f.lookups.size() == 1,
          "live target completes without mobility or plot checks");
    f.b.orders.location = home;
    check(!handler.CheckComplete(actor, node, data) && data == completed && f.lookups.size() == 2,
          "same location and already complete still repeat lookup");
    data = original;
    f.actors.erase(second);
    check(missing() && f.lookups.size() == 3, "removed target cannot be reused");
    parameters->unit.SetAsUnitID(0, first);
    check(!handler.CheckComplete(actor, node, data) && data == completed &&
          f.lookups.back() == std::pair{0, first}, "completion rereads the shared unit ID");
}

void route_to() {
    Fixture f;
    RouteTo handler;
    auto& actor = f.a.manager;
    const auto params = handler.MakeParameters();
    auto* location = handler.EditParameters(params.get());
    check(location && !location->AsLocation().IsValid() && location == handler.GetParameters(params.get()) &&
          !handler.GetParameters(nullptr) && !handler.EditParameters(nullptr), "route location parameters");
    ops::Request order;
    check(f.handlers.MakeRequest(handler.GetHash(), {{registry::key::x, away.x}, {registry::key::y, away.y}},
                                    order) && order.runtime_id == 6, "route arguments");
    check(!handler.CanStart(actor, {}, {}, false) && !handler.CanStart(actor, order, home, true) &&
          !actor.CanStart(order), "route is disabled for execution and preview");
    check(handler.GetTargetPlot(actor, order) == f.map.GetPlot(away) &&
          handler.CalculateTimer(actor, order, 3, 8) == 2 &&
          handler.CalculateTimer(actor, order, -3, 8) == -3, "remote route timer");
    ops::ProcessingData data{4, 5, away, false, true, true, true};
    auto before = data;
    check(!handler.Update(actor, order, data) && before == data &&
          !handler.CheckComplete(actor, order, data) && before == data &&
          !handler.TimerComplete(actor, order, data) && before == data, "no route progress at distance");
    location = handler.EditParameters(order.parameters.get());
    location->SetAsLocation(home.x, home.y);
    check(!handler.CheckComplete(actor, order, data) && before == data &&
          handler.CalculateTimer(actor, order, 8, 2) == 10 &&
          handler.CalculateTimer(actor, order, INT32_MAX, 1) == INT32_MIN,
          "same plot affects timer but does not set done");
    location->SetAsLocation(-1, -1);
    check(!handler.GetTargetPlot(actor, order) && handler.CalculateTimer(actor, order, 8, 3) == 2,
          "unresolved target plot");
    location->SetAsLocation(away.x, away.y);
    std::vector<ops::Event> events;
    f.on_send = [&](Id owner, Hash id, const ops::Event& event) {
        check(owner == 0 && id == first, "route reports identify the actor");
        events.push_back(event);
    };
    ops::StartData start;
    actor.unit.remaining_q8 = 0;
    handler.Start(actor, order, start);
    check(events.empty() && !start.action && !start.remove, "no direct start reports when exhausted");
    actor.unit.remaining_q8 = 512;
    handler.Start(actor, order, start);
    check(events == std::vector<ops::Event>{{ops::EventType::started, 0x411ac6df, 0},
              {ops::EventType(0x4b28bc37)}} && !start.action && !start.remove &&
          actor.unit.remaining_q8 == 512 && f.a.orders.location == home && f.moved.empty(),
          "direct start only emits two ordered events");
    events.clear();
    check(actor.Execute(order) == ops::Result::rejected_removed && f.a.orders.queue.empty() &&
          events == std::vector<ops::Event>{{ops::EventType::inserted, 0, 6},
              {ops::EventType::deactivated, 0, 0x411ac6df, 1}, {ops::EventType::emptied}},
          "dispatch rejects Route To before start");
    actor.unit.remaining_q8 = 256;
    check(actor.Execute(order) == ops::Result::rejected_retained && f.a.orders.queue.size() == 1 &&
          actor.GetTargetPlot() == f.map.GetPlot(away), "same-turn rejected route retained after moving");
}

void wait_for() {
    Fixture f;
    WaitFor handler(f.world);
    auto& actor = f.a.manager;
    const auto params = handler.MakeParameters();
    auto* target = handler.EditParameters(params.get());
    check(target && target == handler.GetParameters(params.get()) && !target->unit.AsUnitID().IsValid() &&
          !handler.GetParameters(nullptr) && !handler.EditParameters(nullptr), "wait parameters");
    ops::Node node{ops::Operation{7, -1, params}};
    check(handler.CanStart(actor, {}, {}, false) && handler.CanStart(actor, node, home, true) &&
          f.lookups.empty(), "wait admission does not query the target");
    ops::ProcessingData data{4, 5, away, false, true, true, true};
    auto done = data;
    done.done = true;
    actor.SetTimer(9);
    check(!handler.CheckComplete(actor, node, data) && data == done && f.lookups.empty() &&
          actor.operations.timer == 9, "invalid component completes before player lookup");
    target->unit.SetAsUnitID(3, second);
    data.done = false;
    check(!handler.CheckComplete(actor, node, data) && data == done &&
          f.lookups.back() == std::pair{3, second} && actor.operations.timer == 9, "missing target");
    target->unit.SetAsUnitID(0, second);
    f.b.orders.timer = -1;
    data.done = false;
    check(!handler.CheckComplete(actor, node, data) && data == done && actor.operations.timer == 9,
          "nonpositive target timer leaves actor timer alone");
    f.b.orders.timer = 7;
    data.done = false;
    auto before = data;
    check(!handler.CheckComplete(actor, node, data) && data == before && actor.operations.timer == 1 &&
          f.b.orders.timer == 7 && f.lookups.back() == std::pair{0, second},
          "busy target overwrites waiting timer and leaves processing flags alone");
    data.done = true;
    check(!handler.CheckComplete(actor, node, data) && data == done, "busy branch preserves existing done");
    f.lookups.clear();
    actor.SetTimer(0);
    ops::Request request;
    check(f.handlers.MakeRequest(handler.GetHash(), {{0xd6ee6f87, 0}, {0x438a2440, second}}, request) &&
          actor.Execute(request) == ops::Result::continued && f.lookups.size() == 100 &&
          f.a.orders.timer == 1 && f.a.orders.queue.size() == 1 && actor.unit.activity == ops::operation,
          "movable formation reaches native continuation limit while target remains busy");
    check(actor.Activate() == ops::Result::busy && f.lookups.size() == 100, "busy actor cannot activate");
    f.b.orders.timer = 0;
    actor.UpdateAutomation();
    check(f.lookups.size() == 101 && !f.a.orders.timer && f.a.orders.queue.empty() &&
          actor.unit.activity == ops::awake && f.emptied == std::vector{first} && actor.unit.remaining_q8 == 512,
          "later activation releases the actor without movement");
}

void wait_insert() {
    Fixture f;
    auto& actor = f.a.manager;
    auto& target = f.b.manager;
    f.b.context.owner = 3;
    auto& orders = actor.operations;
    actor.unit.activity = ops::sleep;
    orders.automation = 8;
    orders.timer = 7;
    ops::Request route;
    check(f.handlers.MakeRequest(RouteTo::GetOperationHash(), {{registry::key::x, away.x},
          {registry::key::y, away.y}}, route), "make tail route");
    const ops::Node tail{route, 16, ops::awake, -1};
    orders.queue.push_back(tail);
    Registry empty(f.rows);
    empty.Initialize();
    empty.Bind(f.a.context);
    std::vector<ops::Event> events;
    f.on_send = [&](Id owner, Hash id, const ops::Event& event) {
        check(owner == 0 && id == first && orders.queue.size() == 2 && orders.queue[1] == tail &&
              orders.queue[0].runtime_id == 7, "report after insertion on waiting actor");
        events.push_back(event);
    };
    WaitFor::Insert(actor, target);
    check(orders.queue == std::vector{tail} && events.empty(), "no operation registered");
    f.handlers.Bind(f.a.context);
    WaitFor::Insert(actor, target);
    WaitFor handler(f.world);
    const auto& front = orders.queue.front();
    const auto* params = handler.GetParameters(front.parameters.get());
    check(events == std::vector<ops::Event>{{ops::EventType::inserted, 0, 7}} &&
          front.push_turn == 17 && front.previous_activity == ops::sleep && front.previous_automation == 8 &&
          front.directive == -1 && !front.flags && params && !params->modifiers &&
          params->unit.AsUnitID() == c6::NotificationTarget{3, 1, second}, "front metadata and component");
    check(actor.unit.activity == ops::sleep && orders.timer == 7 && orders.automation == 8 &&
          !f.pending && !f.blocking && f.lookups.empty(), "no immediate activation or clearing");
    registry::Codec codec{f.handlers};
    std::stringstream stream;
    codec.WriteQueue(stream, orders.queue);
    std::vector<ops::Node> saved;
    codec.ReadQueue(stream, saved);
    check(saved.size() == 2 && saved[0].runtime_id == 7 && saved[0].previous_automation == 8 &&
          saved[0].parameters != front.parameters &&
          handler.GetParameters(saved[0].parameters.get())->unit.AsUnitID() == params->unit.AsUnitID() &&
          saved[1].runtime_id == 6 && saved[1].parameters->target == away, "saved wait and route");
    Fixture idle;
    WaitFor::Insert(idle.a.manager, idle.b.manager);
    check(idle.a.orders.queue.size() == 1 && idle.a.manager.unit.activity == ops::awake &&
          idle.lookups.empty() && idle.a.manager.Activate() == ops::Result::continued &&
          idle.a.orders.queue.empty(), "empty insert waits for explicit activation");
}

void swap_candidates() {
    Fixture f;
    SwapUnits handler(f.world);
    auto& actor = f.a.manager;
    auto& other = f.b.manager;
    check(!HasMovedIntoZOC(actor) && AreSameFormationClass(f.left.rules, 1, 2) &&
          !AreSameFormationClass(f.left.rules, 1, 3) && !AreSameFormationClass(f.left.rules, 8, 8),
          "compare class hashes of two defined types");
    const auto choose = [&] { return handler.GetSwapUnit(&actor, away); };
    check(!handler.GetSwapUnit(nullptr, away) && !handler.GetSwapUnit(&actor, home) &&
          !handler.GetSwapUnit(&actor, {-1, 2}) && !handler.GetSwapUnit(&actor, {6, 4}) &&
          !handler.CanStart(actor, {}, away, true), "requires a movable actor and adjacent target");
    actor.unit.remaining_q8 = 0;
    check(!choose(), "actor exhausted");
    actor.unit.remaining_q8 = 512;
    f.left.formation.moved_into_zoc = true;
    check(HasMovedIntoZOC(actor) && !choose() && f.edits.empty(), "ZOC excludes actor before lookup");
    actor.formation = nullptr;
    check(!HasMovedIntoZOC(actor), "no formation");
    actor.formation = &f.left.state;
    f.left.formation.moved_into_zoc = false;
    f.b.context.owner = 1;
    check(!choose(), "another owner");
    f.b.context.owner = 0;
    other.unit.type = 3;
    check(!choose(), "another formation class");
    other.unit.type = 2;
    other.unit.remaining_q8 = 0;
    check(!choose(), "other exhausted");
    other.unit.remaining_q8 = 256;
    f.right.formation.moved_into_zoc = true;
    check(!choose(), "other pinned");
    f.right.formation.moved_into_zoc = false;
    auto& tile = f.tiles[f.map.GetPlotIndex(home)];
    tile.terrain_cost = 2;
    check(!choose() && f.searches.empty(), "other already moved and cannot cover the home tile");
    tile.terrain_cost = 1;
    other.unit.remaining_q8 = 255;
    check(!choose(), "fraction below the cost");
    other.unit.remaining_q8 = 256;
    check(choose() == &other && f.left.path.location == away && f.right.path.location == home &&
          f.searches == std::vector<std::pair<Hash, Hash>>{{first, 0x104}, {second, 0x104}},
          "both mutable paths populated at the exact cost boundary");
    tile.terrain_cost = 3;
    other.unit.remaining_q8 = 512;
    check(choose() == &other, "fresh candidate may overspend");
    tile.terrain_cost = 1;
    other.unit.remaining_q8 = 256;
    tile.impassable = true;
    check(!choose() && !f.left.path.path.empty() && f.right.path.path.empty(), "return path fails");
    tile.impassable = false;
    f.tiles[f.map.GetPlotIndex(away)].impassable = true;
    check(!choose() && f.left.path.path.empty(), "first path fails");
    f.left.path.location = home;
    f.left.path.path = {{1, 0, 0, 2, 3}};
    actor.unit.remaining_q8 = 300;
    f.edits.clear();
    check(!choose() && f.edits.empty() && f.left.path.path.size() == 1 && f.left.path.location == home,
          "already moved actor gets a read-only path check before occupancy scan");
    f.tiles[f.map.GetPlotIndex(away)].impassable = false;
    f.searches.clear();
    check(choose() == &other && f.searches.size() == 3 && f.left.path.location == away,
          "successful preview precedes both cached searches");
    auto& stack = f.stacks[f.map.GetPlotIndex(away)];
    mv::Unit stale;
    stale.owner = 0;
    stack.insert(stack.begin(), {nullptr, &stale});
    f.edits.clear();
    check(choose() == &other && f.edits == std::vector<const mv::Unit*>{&stale, &other.unit},
          "skip missing occupants in order");
    Fixture::Actor next(f, guard, 1, 2, f.right);
    f.edits.clear();
    check(choose() == &other && f.edits.back() == &other.unit, "first match wins");
    other.unit.type = 3;
    check(choose() == &next.manager, "scan past a different class");
}

void swap_execution() {
    Fixture f;
    Fixture::Actor ally(f, escort, 0, 3, f.left), unit(f, guard, 1, 3, f.right);
    for (auto* a : {&ally, &f.b, &unit}) {
        f.handlers.Bind(a->context);
        a->orders.queue.emplace_back(ops::Operation{2});
        a->orders.timer = 6;
        a->manager.unit.activity = ops::sleep;
    }
    auto& actor = f.a.manager;
    SwapUnits handler(f.world);
    ops::Request request;
    check(f.handlers.MakeRequest(handler.GetHash(), {{registry::key::x, away.x}, {registry::key::y, away.y},
              {registry::key::flags, 12}, {registry::key::modifiers, 0x800}}, request) &&
          request.runtime_id == 1 && request.flags == 12 && request.parameters->GetModifiers() == 0x800,
          "map input preserves distinct flags and modifiers");
    check(handler.CanStart(actor, request, away, true) && actor.CanStart(request) && f.emptied.empty() &&
          f.moved.empty(), "use requested coordinates even when preview plot differs");
    f.searches.clear();
    f.left.services.ordinary.report_move = [&](auto& m, auto) {
        check(f.emptied == std::vector{escort} && !f.b.orders.queue.empty() &&
              ally.manager.unit.activity == ops::awake && f.b.manager.unit.activity == ops::sleep &&
              !actor.operations.queue.empty(), "actor retained and only its escort cleared before first step");
        if (m.context.unit_id == escort) request.parameters->modifiers = 0;
    };
    f.right.services.ordinary.report_move = [&](auto&, auto) {
        check(f.emptied == std::vector{escort, second, guard} && actor.unit.remaining_q8 == 256,
              "second group cleared after first movement debit");
    };
    check(actor.Execute(request) == ops::Result::started && f.pending == 1 && f.blocking == 1,
          "dispatch swap through message and queue");
    check(f.moved == std::vector{first, escort, second, guard} && f.completed == f.moved &&
          f.emptied == std::vector{escort, second, guard, first}, "ordered placement and queue reports");
    check(f.left.state.location == away && f.right.state.location == home &&
          f.stacks[f.map.GetPlotIndex(away)] == std::vector<const mv::Unit*>{&actor.unit, &ally.manager.unit} &&
          f.stacks[f.map.GetPlotIndex(home)] == std::vector<const mv::Unit*>{&f.b.manager.unit, &unit.manager.unit},
          "two formations exchange occupied plots");
    for (const auto [id, member] : f.actors) {
        check(member->unit.activity == ops::awake && member->operations.queue.empty() &&
              !member->operations.timer && member->unit.remaining_q8 == 256 &&
              member->operations.location == member->formation->location, "all members awake with one move spent");
    }
    check(std::ranges::find(f.searches, std::pair{first, 0x904u}) != f.searches.end() &&
          f.searches.back() == std::pair{guard, 0x100u}, "force flag four only on first move and reread modifiers");
}

void swap_failures() {
    Fixture f;
    auto& actor = f.a.manager;
    SwapUnits handler(f.world);
    const ops::Node node = SwapUnits::MakeRequest(f.handlers, away.x, away.y, 0);
    ops::StartData data;
    f.right.formation.moved_into_zoc = true;
    handler.Start(actor, node, data);
    check(data.remove && !data.action && f.moved.empty() && f.searches.empty(), "recheck at start, always remove");
    f.right.formation.moved_into_zoc = false;
    int attempts = 0;
    f.left.services.placement = [&](auto&, auto p, auto options, auto validate) {
        ++attempts;
        check(p == away && options == 3 && validate == 8, "first placement validation flags");
        return 0;
    };
    f.right.services.placement = [&](auto&, auto p, auto options, auto validate) {
        ++attempts;
        check(p == home && options == 3 && validate == 0, "return placement flags");
        return 0;
    };
    // Allow the second path search into the still-occupied origin.
    f.b.context.plot_unit_limit = 2;
    f.b.orders.queue.emplace_back(ops::Operation{2});
    data.remove = false;
    handler.Start(actor, node, data);
    check(data.remove && !data.action && attempts == 2 && f.emptied == std::vector{second} &&
          actor.unit.remaining_q8 == 512 && f.b.manager.unit.remaining_q8 == 512,
          "failed first placement still clears the other queue and attempts return");
    f.left.services.placement = {};
    handler.Start(actor, node, data);
    check(attempts == 3 && f.moved == std::vector{first} && f.a.orders.location == away &&
          f.b.orders.location == away && actor.unit.remaining_q8 == 256 && f.b.manager.unit.remaining_q8 == 512,
          "failed return does not undo first placement or movement cost");
}

} // namespace

int main() {
    try {
        archived_registry();
        registration();
        explore_registration();
        explore_admission();
        explore_stops();
        explore_retarget();
        explore_order();
        shore<Embark>();
        shore<Disembark>();
        move_to_unit();
        move_to_unit_completion();
        route_to();
        wait_for();
        wait_insert();
        swap_candidates();
        swap_execution();
        swap_failures();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::SharedParameters::Instance
// XP2 test 0x270c0c0
void test_0x270c0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x270c0c0";
}
// XP2 test 0x2861ac0
void test_0x2861ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2861ac0";
}
// XP2 test 0x2d51cd0
void test_0x2d51cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d51cd0";
}
// XP2 test 0x2d51fd0
void test_0x2d51fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d51fd0";
}
// XP2 test 0x21a3950
void test_0x21a3950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21a3950";
}
// XP2 test 0x28199e0
void test_0x28199e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28199e0";
}
// XP2 test 0x2d51fe0
void test_0x2d51fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d51fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::SharedParameters::Location0
// XP2 test 0x281ad30
void test_0x281ad30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281ad30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::AutomateExplore
// XP2 test 0x2d96450
void test_0x2d96450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d96450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Disembark
// XP2 test 0x2d9cb40
void test_0x2d9cb40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9cb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Embark
// XP2 test 0x2d9ccb0
void test_0x2d9ccb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MoveToUnit
// XP2 test 0x2da51a0
void test_0x2da51a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da51a0";
}
// XP2 test 0x2da51c0
void test_0x2da51c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da51c0";
}
// XP2 test 0x2da51d0
void test_0x2da51d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da51d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RouteTo
// XP2 test 0x2dab6c0
void test_0x2dab6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dab6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SwapUnits
// XP2 test 0x2db7e90
void test_0x2db7e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2db7e90";
}
// XP2 test 0x2db7eb0
void test_0x2db7eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2db7eb0";
}
// XP2 test 0x2db7ec0
void test_0x2db7ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2db7ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WaitFor
// XP2 test 0x2dba4a0
void test_0x2dba4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dba4a0";
}
#endif // XP2 scaffold
