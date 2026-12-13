#include "c6/movement_operations.hpp"
#include "c6/fortify.hpp"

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
                                {0x1124b3d3}, {ops::move_to_hash}}};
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

    Fixture() {
        for (Id i = 0; i < 64; ++i) {
            tiles[i].location = map.GetPlotXY(i);
            tiles[i].terrain_cost = 1;
        }
        handlers.Initialize();
        handlers.RegisterAvailable({.movement = &world});
        handlers.Bind(a.context);
        handlers.Bind(b.context);
    }

    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash id, ops::Event e) override {
        if (e.type == ops::EventType::emptied) emptied.push_back(id);
        if (e.type == ops::EventType::movement_completed) completed.push_back(id);
    }
    void ProcessPending() override { ++pending; }
    void UpdateEndTurnBlockingState(Id owner) override { check(owner == 0, "blocking owner"); ++blocking; }
    void Send(mv::Event e) override { movement.push_back(e); }
};

void archived_registry() {
    // linux-operation-registry/native-1.json, four observed definition positions.
    // The other slots have synthetic unregistered hashes.
    std::vector<registry::Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({0xbe000000u + i});
    rows[8].hash = 0x324e52e7;
    rows[9].hash = 0x1124b3d3;
    rows[20].hash = 0x59047564;
    rows[49].hash = 0x7fa205d1;
    registry::Definitions definitions(std::move(rows));
    Fixture f;
    Registry r(definitions);
    r.Initialize();
    r.RegisterAvailable({.movement = &f.world});
    check(r.SlotCount() == 63 && dynamic_cast<Disembark*>(r.GetHandler(8)) &&
          dynamic_cast<Embark*>(r.GetHandler(9)) && dynamic_cast<MoveToUnit*>(r.GetHandler(20)) &&
          dynamic_cast<SwapUnits*>(r.GetHandler(49)), "archived definition slots");
    for (const Hash slot : {8, 9, 20, 49}) {
        const auto hash = definitions.At(slot)->hash;
        const auto* handler = r.GetHandlerFromHash(hash);
        check(handler == r.GetHandler(slot) && handler->GetType() == Id(slot) &&
              handler->GetHash() == hash && r.GetHandlerIDFromHash(hash) == Id(slot),
              "archived lookup and reverse lookup");
        const auto parameters = r.MakeParameters(slot);
        check(parameters && (dynamic_cast<registry::SingleLocation*>(parameters.get()) != nullptr)
              == (slot != 20), "three location factories, one unit factory");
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
    check(!handler.CanStart(actor, order, {}, false), "guard missing comparison plot");
    target.unit.domain = 3;
    check(IsImmobile(target) && !handler.CanStart(actor, order, home, true), "immobile domain");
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
    check(!handler.CanStart(actor, order, home, false) && !handler.GetTargetPlot(actor, order) &&
          handler.CalculateTimer(actor, order, 5, 2) == 2, "stale target guard");
    data.done = false;
    bool rejected = false;
    try { handler.CheckComplete(actor, order, data); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && !data.done, "missing unit cannot produce a location comparison");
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
        shore<Embark>();
        shore<Disembark>();
        move_to_unit();
        swap_candidates();
        swap_execution();
        swap_failures();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
