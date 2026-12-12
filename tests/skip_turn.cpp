#include "c6/skip_turn.hpp"
#include "c6/fortify.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace c6::skip_turn;
using Type = EventType;
using c6::PlotCoord;

void Check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct Fixture : Effects {
    c6::movement::Unit unit;
    Operations ops;
    PathCache cache;
    Context ctx{3, UINT32_MAX - 1, 3, -1, 20, 17, 8, true, true, true, false,
                false, true, true, 1, 1};
    c6::Map map{10, 10, false, false};
    c6::movement::Formation formation;
    FormationState group{formation, {4, 5}, [this](auto id) {
        return id == ctx.unit_id ? &manager : nullptr;
    }};
    Manager manager{unit, ops, &cache, ctx, *this, &group};
    Request skip{{ctx.skip_id}};
    Request move = MoveTo::MakeRequest(ctx, 6, 5, 0x31);
    std::vector<std::int32_t> scripts;
    std::function<void(const Event&)> on_send;
    std::vector<Event> events;
    std::optional<bool> script;
    int script_calls = 0;
    int aftermath = 0;
    bool fail_start = false;

    Fixture() {
        unit.formation = 7;
        ops.location = group.location;
        formation.members.push_back(ctx.unit_id);
        formation.remaining_q8 = 512;
        ctx.map = &map;
        ctx.visible_to_owner = [](const auto&) { return true; };
        ctx.visible_to_any_human = [](PlotCoord) { return true; };
        unit.activity = awake;
        unit.base_moves = 2;
        unit.remaining_q8 = 512;
        cache.path.push_back({128, 3, 0, 4, 5});
        cache.location = {4, 5};
    }

    std::optional<bool> CanStartOperation(std::int32_t owner, std::int32_t id,
                                           std::int32_t operation_id) override {
        Check(owner == ctx.owner && id == static_cast<std::int32_t>(ctx.unit_id) &&
              (operation_id == ctx.skip_id || operation_id == ctx.move_to_id ||
               ctx.handlers.contains(operation_id)), "script arguments");
        scripts.push_back(operation_id);
        ++script_calls;
        return script;
    }

    void Send(std::int32_t owner, c6::movement::Id id, Event event) override {
        Check(owner == ctx.owner && id == ctx.unit_id && !aftermath, "report identity and phase");
        if (event.type == Type::deactivated || event.type == Type::started) {
            Check(!ops.queue.empty(), "handler reports before deletion");
        }
        if (event.type == Type::activity) {
            Check(event.first == static_cast<std::int32_t>(unit.activity), "write before report");
        } else if (event.type == Type::inserted) {
            Check(!ops.queue.empty() && ops.queue.back().runtime_id == event.first,
                  "insert before report");
        } else if (event.type == Type::movement_completed) {
            Check(!ops.needs_movement_completion && event.location == ops.location,
                  "movement completion clears flag before report");
        } else if (event.type == Type::emptied) {
            Check(ops.queue.empty() && !ops.timer && cache.path.empty() && cache.location == c6::PlotCoord{-9999, -9999},
                  "timer and cache cleared before empty report");
        } else if (event.type == Type::started && fail_start) {
            throw std::logic_error("subscriber failed");
        }
        events.push_back(event);
        if (on_send) {
            on_send(event);
        }
    }

    void ProcessPending() override {
        Check(!aftermath, "diplomacy follows manager");
        ++aftermath;
    }

    void UpdateEndTurnBlockingState(std::int32_t owner) override {
        Check(owner == ctx.owner && aftermath == 1, "blocking follows diplomacy");
        ++aftermath;
    }
};

void Legality() {
    Fixture f;
    f.unit.remaining_q8 = 0;
    f.ops.fortify_turns = -1;
    Check(f.manager.HandlerCanStart(), "zero movement, negative fortification and equal count");
    f.ops.fortify_turns = 1;
    Check(!f.manager.HandlerCanStart(), "fortified human");
    f.ops.fortify_turns = 0;
    for (auto activity : {hold, c6::skip_turn::sleep, intercept}) {
        f.unit.activity = activity;
        Check(!f.manager.CanStart(true), "visible query still applies activity rules");
    }
    f.unit.activity = awake;
    f.ctx.friendly_count = UINT32_MAX;
    Check(!f.manager.HandlerCanStart(), "unsigned friendly count");
    f.ctx.unit_human = false;
    f.ops.fortify_turns = 3;
    f.unit.activity = hold;
    Check(f.manager.HandlerCanStart(), "nonhuman skips human restrictions");
    f.unit.activity = intercept;
    Check(!f.manager.HandlerCanStart(), "intercept applies to all");
    f.unit.activity = awake;
    f.ops.espionage_operation = -2;
    Check(!f.manager.HandlerCanStart(), "only -1 is inactive espionage");
}

void ManagerGates() {
    Fixture f;
    f.ops.timer = 1;
    Check(!f.manager.CanStart(true), "busy even for visibility");
    f.ops.timer = -1;
    f.ctx.tactical_commands = false;
    Check(!f.manager.CanStart(), "tactical phase");
    f.ctx.tactical_commands = true;
    f.ctx.turn_active = false;
    Check(!f.manager.CanStart(), "inactive owner");
    f.ctx.automation_player = f.ctx.owner;
    f.ctx.paused = true;
    Check(!f.manager.CanStart(), "paused human");
    f.ctx.disabled = true;
    Check(!f.manager.CanStart(true) && !f.script_calls, "disabled before script");
    f.ctx.disabled = false;
    Check(f.manager.CanStart(true), "visible bypass");
    f.ctx.player_human = false;
    Check(f.manager.CanStart(), "automation player, paused nonhuman");
    f.script = false;
    Check(!f.manager.CanStart(true), "script veto");
    f.script = true;
    f.ctx.has_plot = false;
    Check(!f.manager.CanStart() && f.script_calls == 4, "fallback plot after script");
    Check(f.manager.CanStart(false, true), "provided plot");
    Check(f.events.empty() && f.ops.queue.empty(), "query without insertion");
}

void Replacement() {
    Fixture f;
    f.unit.activity = operation;
    f.unit.remaining_q8 = 1;
    f.unit.attacks_remaining = 0;
    f.unit.eligible_to_heal = true;
    f.unit.needs_attention = true;
    f.ops.timer = 2;
    f.ops.queue.push_back({f.ctx.move_to_id, 19, hold, 4});
    Check(f.manager.Execute() == Result::started, "clear resets timer before activation");
    Check(f.events == std::vector<Event>{
        {Type::activity, 0, awake}, {Type::deactivated, 0, move_to_hash, 1}, {Type::emptied},
        {Type::inserted, 0, f.ctx.skip_id}, {Type::activity, 0, operation},
        {Type::started, skip_hash, 0}, {Type::activity, 0, hold},
        {Type::deactivated, 0, skip_hash, 0}, {Type::emptied}}, "ordered replacement events");
    Check(f.unit.activity == hold && f.ops.queue.empty() && f.ops.automation == -1 &&
          f.unit.remaining_q8 == 1 && !f.unit.attacks_remaining && f.unit.eligible_to_heal &&
          f.unit.needs_attention && !f.ops.fortify_turns && f.aftermath == 2,
          "hold without spending points or changing other unit state");
}

void ImmediateAndBusy() {
    Fixture f;
    f.unit.remaining_q8 = 0;
    f.ops.automation = 7;
    Check(f.manager.Execute() == Result::started && f.ops.automation == 7, "stationary activation");
    Check(f.events == std::vector<Event>{
        {Type::inserted, 0, f.ctx.skip_id}, {Type::activity, 0, hold},
        {Type::started, skip_hash, 0}, {Type::deactivated, 0, skip_hash, 0}, {Type::emptied}},
        "hold once, before start");
    Fixture busy;
    busy.ops.timer = 5;
    Check(busy.manager.Execute() == Result::busy && busy.ops.timer == 5 &&
          busy.ops.queue.size() == 1 && busy.cache.path.size() == 1 && !busy.script_calls &&
          busy.events.size() == 1 && busy.aftermath == 2, "busy leaves inserted node");
}

void FailedActivation() {
    Fixture f;
    f.script = false;
    Check(f.manager.Execute() == Result::rejected_removed && f.aftermath == 2 &&
          f.unit.activity == awake && f.ops.queue.empty(), "unmoved veto removes node");
    Check(f.events == std::vector<Event>{{Type::inserted, 0, f.ctx.skip_id},
        {Type::deactivated, 0, skip_hash, 1}, {Type::emptied}}, "ready on failed start");

    Fixture moved;
    moved.unit.remaining_q8--;
    moved.ctx.disabled = true;
    moved.ops.automation = 2;
    Check(moved.manager.Execute() == Result::rejected_retained && moved.aftermath == 2 &&
          moved.ops.queue.size() == 1 && moved.cache.path.size() == 1, "retain after moving");
    ++moved.ctx.turn;
    moved.aftermath = 0;
    Check(moved.manager.Activate() == Result::rejected_removed && moved.ops.queue.empty() &&
          moved.events.at(1).second == 0 && !moved.aftermath, "old rejection, automated unit");
}

void HandlerContracts() {
    Fixture f;
    Node node;
    StartData start;
    ProcessingData data;
    Check(node.runtime_id == -1 && node.directive == -1 && !node.parameters && !node.flags &&
          node.push_turn == 0 && node.previous_activity == UINT32_MAX &&
          node.previous_automation == -1 && !start.action && !start.remove,
          "default operation and start state");
    Check(data.steps == 0 && data.eta == 0 && data.last_valid_location == PlotCoord{-9999, -9999} &&
          !data.done && !data.action && !data.teleported && !data.segment_done,
          "processing data defaults");
    const SkipTurn skip;
    Check(skip.hash == 0x2c681908, "Skip Turn initializes its registered hash");
    Check(skip.GetOperationHash() == 0x2c681908 && skip.CheckInsert(f.manager, f.skip) &&
          skip.CanBeInterrupted() && skip.CanStart(f.manager, f.skip, {}, false),
          "Skip Turn registration and inherited hooks");
    skip.BaseHandler::Start(f.manager, node, start);
    Check(!start.action && !start.remove && f.events.empty(), "inherited start is inert");
    Check(!skip.Update(f.manager, node, data) && !data.done &&
          !skip.CheckComplete(f.manager, node, data) && data.done &&
          !skip.TimerComplete(f.manager, node, data) && data.done &&
          skip.CalculateTimer(f.manager, node, -4, 9) == -4, "inherited continuation hooks");
    f.ops.queue.push_back({f.skip});
    start.action = true;
    skip.Start(f.manager, node, start);
    Check(start.action && start.remove && f.unit.activity == hold, "Skip preserves action");
    Check(!skip.Deactivate(f.manager, node) && f.events == std::vector<Event>{
        {Type::started, 0x2c681908, 0}, {Type::activity, 0, hold},
        {Type::deactivated, 0, 0x2c681908, 0}}, "Skip start and base deactivation events");
    f.cache.ClearPathCache();
    Check(f.cache.path.empty() && f.cache.location == PlotCoord{-9999, -9999}, "invalidate path");
}

void MessageDelivery() {
    Fixture f;
    UnitOperation message{f.ctx.owner, f.ctx.unit_id, f.skip, InsertMode::append};
    int lookups = 0;
    auto find = [&](auto owner, auto unit) -> Manager* {
        Check(owner == f.ctx.owner && unit == f.ctx.unit_id, "lookup component ID");
        return ++lookups == 1 ? nullptr : &f.manager;
    };
    Check(message.Execute([](auto) { return false; }, find) == Result::missing_actor &&
          !lookups && !f.aftermath, "invalid owner stops before unit lookup");
    auto valid = [&](auto owner) { return owner == f.ctx.owner; };
    Check(message.Execute(valid, find) == Result::missing_actor && lookups == 1 &&
          !f.aftermath && f.events.empty(), "missing unit leaves diplomacy and blockers alone");
    Check(message.Execute(valid, find) == Result::queued && lookups == 2 && f.aftermath == 2 &&
          f.events == std::vector<Event>{{Type::inserted, 0, f.ctx.skip_id}},
          "delivery forwards insertion mode and runs aftermath");
}

void StateChanges() {
    Fixture f;
    auto& m = f.manager;
    f.ops.SetNeedsMovementCompletion(true);
    Check(f.ops.GetNeedsMovementCompletion() && !f.ops.IsDelayedDeath(), "unit flags");
    f.ops.SetNeedsMovementCompletion(false);
    f.ops.delayed_death = true;
    Check(!f.ops.GetNeedsMovementCompletion() && f.ops.IsDelayedDeath(), "changed unit flags");
    f.ops.delayed_death = false;
    m.SetTimer(-3);
    m.SetActivityType(awake);
    m.Deactivate();
    Check(!f.ops.IsBusy() && !f.ops.IsAutomated() && m.IsReadyToSelect() &&
          f.ops.GetOperationTimer() == -3 && f.events.empty(), "empty deactivation, same activity");
    f.ctx.local_player = 4;
    Check(!m.IsReadyToSelect(), "nonlocal owner");
    f.ctx.local_player = f.ctx.owner;
    f.ops.queue = {{f.move}, {f.skip}};
    Check(!m.IsReadyToSelect(), "multiple queued operations");
    m.SetTimer(9);
    Check(f.ops.IsBusy(), "positive timer");
    m.SetActivityType(operation);
    m.Deactivate();
    Check(f.unit.activity == awake && !f.ops.timer && f.ops.queue.size() == 2 &&
          f.events == std::vector<Event>{{Type::activity, 0, operation}, {Type::activity, 0, awake}},
          "deactivation keeps the queue");
    f.unit.activity = hold;
    m.SetAutomateType(-1);
    Check(f.ops.queue.size() == 2 && f.unit.activity == hold, "unchanged automation");
    m.SetAutomateType(4);
    Check(f.ops.GetAutomateType() == 4 && f.ops.IsAutomated() && f.ops.queue.empty() && f.unit.activity == awake &&
          f.events.back() == Event{Type::activity, 0, awake}, "automation clears then wakes");
    Node n{f.skip, 12, hold, 9};
    m.GetPushNodeDefaults(n, false);
    Check(n == Node{f.skip, 20, hold, 9}, "no actor only updates push turn");
    m.GetPushNodeDefaults(n);
    Check(n == Node{f.skip, 20, awake, 4}, "current pre-operation state");
}

void QueueEdits() {
    Fixture f;
    auto& m = f.manager;
    m.Clear();
    m.PopFront();
    Check(f.events.empty() && f.cache.path.size() == 1, "empty pop and clear");
    Check(m.InsertAtEnd({f.move}, false) == Result::queued &&
          m.InsertAtEnd({f.skip}, true) == Result::queued && !f.script_calls,
          "only activate on request for the first node");
    f.unit.activity = operation;
    f.ops.timer = 4;
    m.DeleteNode(1);
    Check(f.ops.queue == std::vector<Node>{{f.move}} && f.ops.timer == 4 &&
          f.unit.activity == operation && f.events.size() == 2, "delete a nonfront node");
    m.DeleteNode(0);
    Check(f.ops.queue.empty() && !f.ops.timer && f.cache.path.empty() &&
          f.events.back() == Event{Type::activity, 0, awake}, "delete front without handler");

    Fixture h;
    h.ops.queue = {{h.move}, {h.skip}, {h.move}};
    h.ops.needs_movement_completion = true;
    h.manager.PopFront();
    Check(h.events == std::vector<Event>{
              {Type::movement_completed, 0, {}, {}, h.ops.location},
              {Type::deactivated, 0, move_to_hash, 0}} &&
          h.ops.queue.size() == 2 && h.cache.path.size() == 1, "pop completes before readiness");
    h.on_send = [&](const Event& event) {
        if (event.type == Type::emptied) {
            h.cache.location = {1, 2};
        }
    };
    h.manager.Clear();
    Check(h.ops.queue.empty() && h.events.size() == 5 &&
          h.events[2] == Event{Type::deactivated, 0, skip_hash, 0} &&
          h.events[3] == Event{Type::deactivated, 0, move_to_hash, 1} &&
          h.events[4] == Event{Type::emptied} && h.cache.location == PlotCoord{-9999, -9999},
          "clear drains each handler and clears cache again after empty report");

    Fixture added;
    added.on_send = [&](const Event& event) {
        if (event.type == Type::inserted) {
            added.ops.queue.push_back({added.move});
        }
    };
    Check(added.manager.InsertAtEnd({added.skip}, true) == Result::queued && !added.script_calls,
          "size checked after synchronous insertion subscriber");
    Fixture immediate;
    Check(immediate.manager.InsertAtEnd({immediate.skip}, true) == Result::started &&
          immediate.ops.queue.empty(), "insert with immediate activation");
}

struct Supplied : BaseHandler {
    Supplied() : BaseHandler(0x80333333) {}
    bool veto = false;
    bool CanBeInterrupted() const override { return false; }
    bool CheckInsert(Manager& m, Request& copy) const override {
        Check(m.operations.queue.empty(), "check insert sees earlier clear");
        copy.directive = 32;
        copy.from_user = true;
        return !veto;
    }
    bool CanStart(const Manager&, const Operation&, std::optional<PlotCoord>, bool) const override {
        return true;
    }
    void Start(Manager& m, const Node&, StartData& data) const override {
        m.operations.location = {8, 2};
        data.action = true;
    }
    bool Deactivate(Manager& m, const Node&) const override {
        m.DeleteNode(0);
        return true;
    }
};

void AddModes() {
    Fixture f;
    f.move.append = true;
    Check(f.manager.Add(f.move) == Result::queued && f.manager.Add(f.skip, InsertMode::prepend)
          == Result::queued && f.manager.Add(f.move, InsertMode::append) == Result::queued &&
          f.ops.queue == std::vector<Node>{{f.move, 20, awake}, {f.skip, 20, awake},
                                           {f.move, 20, awake}} && !f.script_calls,
          "USE_REQUEST with append, PREPEND and APPEND all push back");
    f.skip.append = true;
    f.skip.from_user = true;
    Check(f.manager.Add(f.skip, InsertMode::clear) == Result::started && f.ops.queue.empty() &&
          f.events.back() == Event{Type::user_operation} &&
          f.events[f.events.size() - 2] == Event{Type::emptied}, "forced clear before user report");

    Fixture h;
    h.ctx.local_player = 88;
    h.ops.automation = 6;
    h.ops.queue.push_back({h.move});
    h.skip.from_user = true;
    Check(h.manager.Add(h.skip, InsertMode::append) == Result::queued &&
          h.ops.queue == std::vector<Node>{{h.skip, 20, awake, -1}} &&
          h.events == std::vector<Event>{{Type::deactivated, 0, move_to_hash, 0},
              {Type::emptied}, {Type::inserted, 0, h.ctx.skip_id}},
          "automation clear during append neither activates nor reports for a remote owner");

    Fixture missing;
    missing.unit.activity = hold;
    missing.ops.automation = 3;
    missing.ops.queue.push_back({missing.skip});
    Check(missing.manager.Execute({{55}, false, true}) == Result::missing_handler &&
          missing.ops.queue.empty() && missing.ops.automation == -1 && missing.aftermath == 2 &&
          missing.events.back() == Event{Type::activity, 0, awake},
          "missing handler after clear and automation reset still runs aftermath");
}

void OtherHandlers() {
    Fixture f;
    Supplied handler;
    f.ctx.handlers[44] = &handler;
    Request extra{{44}};
    handler.veto = true;
    f.ops.queue.push_back({f.skip});
    Check(f.manager.Add(extra) == Result::insertion_vetoed && f.ops.queue.empty() &&
          f.events.back().type == Type::emptied, "veto preserves clear, no insertion or user event");
    handler.veto = false;
    Check(f.manager.Add(extra, InsertMode::append) == Result::queued && !extra.from_user &&
          extra.directive == -1 && f.ops.queue.front().directive == 32 &&
          f.events.back().type == Type::user_operation, "CheckInsert edits the copy");
    Check(!f.manager.CanCurrentOperationBeInterrupted(f.ctx.skip_id) &&
          f.manager.CanCurrentOperationBeInterrupted(44) && !f.manager.CanStart(f.skip) &&
          f.scripts.empty(), "current handler veto before script, same ID bypass");
    f.ctx.visible_to_any_human = [](PlotCoord p) {
        Check(p == PlotCoord{4, 5}, "start visibility checks the original location");
        return true;
    };
    StartData data;
    f.manager.Start(data);
    Check(data.action && !data.remove && f.ops.timer == 1 && f.ops.location == PlotCoord{8, 2},
          "human action updates timer after handler");
    f.manager.PopFront();
    Check(f.ops.queue.empty() && f.events.back().type == Type::emptied,
          "handler-owned deletion does not delete twice");
    Check(f.manager.CanCurrentOperationBeInterrupted(44), "empty queue permits interruption");
    f.ops.queue.push_back({Operation{55}});
    Check(f.manager.CanCurrentOperationBeInterrupted(44), "missing current handler permits interruption");
}

void MoveHandler() {
    Fixture f;
    MoveTo move;
    auto& m = f.manager;
    Request request = MoveTo::MakeRequest(f.ctx, 6, 5, -1);
    Check(move.hash == 0x580f2f68, "Move To initializes its registered hash");
    Check(move.GetOperationHash() == 0x580f2f68 && request.runtime_id == 8 &&
          request.parameters->target == PlotCoord{6, 5} && request.parameters->modifiers == -1 &&
          request.flags == -1 && request.directive == -1 && !request.from_user && !request.append,
          "Move To request copies flags into operation and parameters");
    const auto here = f.ops.location;
    const auto there = request.parameters->target;
    Check(!move.CanStart(m, request, {}, true) && move.CanStart(m, request, here, false) &&
          !move.CanStart(m, request, there, false) && move.CanStart(m, request, there, true) &&
          move.CanStart(m, Operation{8}, here, false), "Move To target and visibility query");
    f.ctx.immobile = true;
    Check(!move.CanStart(m, request, here, true), "immobile unit");
    f.ctx.immobile = false;
    f.unit.domain = 1;
    Check(!move.CanStart(m, request, here, true), "air domain");
    f.unit.domain = 2;
    f.ctx.spy = true;
    Check(!move.CanStart(m, request, here, true), "spy");
    f.ctx.spy = false;
    f.ctx.makes_trade_routes = true;
    Check(!move.CanStart(m, request, here, true), "trader");
    f.ctx.makes_trade_routes = false;
    f.ctx.move_disabled = true;
    Check(!m.CanStart(request) && f.scripts.empty(), "disabled Move To");
    f.ctx.move_disabled = false;
    Check(m.CanStart(request) && f.scripts == std::vector<std::int32_t>{8},
          "manager calls script with Move To ID");
    const Node node{request};
    StartData start;
    Check(move.GetTargetPlot(m, node) == f.map.GetPlot(6, 5), "target from shared parameters");
    move.Start(m, node, start);
    Check(node.parameters->modifiers == -1, "visible target preserves modifiers");
    f.ctx.visible_to_owner = [](const auto&) { return false; };
    move.Start(m, node, start);
    Check(!start.action && !start.remove && request.parameters->modifiers == -17 &&
          node.flags == -1 && request.flags == -1, "hidden target changes only shared modifiers");
    ProcessingData data;
    m.update_move = [&](auto& unit, const Node& front, ProcessingData& info) {
        Check(&unit == &f.unit && &front == &node && &info == &data, "live Move To arguments");
        return true;
    };
    Check(move.Update(m, node, data), "supplied Move To Update result");
    Check(!move.CheckComplete(m, node, data) && !data.done &&
          move.CalculateTimer(m, node, 6, 9) == 2, "in transit");
    f.ops.location = there;
    Check(!move.CheckComplete(m, node, data) && data.done && !move.TimerComplete(m, node, data) &&
          move.CalculateTimer(m, node, 6, 9) == 15 &&
          move.CalculateTimer(m, node, INT32_MAX, 1) == INT32_MIN, "arrival and timer wrap");
    request.parameters->target = {-9999, -9999};
    Check(!move.GetTargetPlot(m, node) && move.CalculateTimer(m, node, -1, 9) == -1,
          "missing target plot timer");
    f.ops.queue.push_back(node);
    f.ops.needs_movement_completion = true;
    Check(!move.Deactivate(m, node) && f.events.size() == 2 &&
          f.events.front().type == Type::movement_completed &&
          f.events.back() == Event{Type::deactivated, 0, 0x580f2f68, 1},
          "move deactivation completes movement then reports");
    f.ctx.move_to_id = -1;
    const auto absent = MoveTo::MakeRequest(f.ctx, 1, 2, 3);
    Check(absent.runtime_id == -1 && !absent.parameters && absent.flags == 0,
          "missing registration returns default request");
}

void Timers() {
    Fixture f;
    auto& m = f.manager;
    Check(!m.IsDoingPartialMove() && !m.ShouldShowMoves() && m.CalculateTimer(7) == 0,
          "stock manager and empty queue timer");
    f.ops.queue.push_back({f.move});
    Check(m.CalculateTimer(7) == 1, "timer in transit");
    f.ops.location = f.move.parameters->target;
    m.UpdateTimer(7);
    Check(f.ops.timer == 8, "human arrival includes steps");
    f.ops.automation = 0;
    Check(m.CalculateTimer(7) == 1 && m.CalculateTimer(-4) == -3, "automation caps only above one");
    f.ctx.unit_human = false;
    m.UpdateTimer(7);
    Check(f.ops.timer == 0, "nonhuman movement hidden");
}

void FormationCompletion() {
    Fixture f, other;
    f.group.SetEvaluatingOperation(true);
    Check(f.group.evaluating, "formation evaluation on");
    f.group.SetEvaluatingOperation(false);
    Check(!f.group.evaluating, "formation evaluation off");
    f.ops.needs_movement_completion = true;
    f.manager.CompleteMovement();
    f.manager.CompleteMovement();
    Check(f.events == std::vector<Event>{{Type::movement_completed, 0, {}, {}, f.ops.location}},
          "completion reports the actor's plot exactly once");
    f.ops.needs_movement_completion = other.ops.needs_movement_completion = true;
    other.ctx.unit_id = 9;
    f.formation.members = {9, 33, f.ctx.unit_id};
    std::vector<c6::movement::Id> seen;
    f.group.find = [&](auto id) -> Manager* {
        seen.push_back(id);
        if (id == f.ctx.unit_id) {
            Check(!other.ops.needs_movement_completion, "finish in member order");
            return &f.manager;
        }
        return id == 9 ? &other.manager : nullptr;
    };
    f.group.CompleteMovement();
    Check(seen == f.formation.members && f.events.size() == 2 && other.events.size() == 1,
          "formation completes valid members in order and skips missing members");
}

void Continuation() {
    Fixture f;
    ProcessingData data;
    f.unit.activity = operation;
    data.steps = 13;
    data.eta = 12;
    data.segment_done = data.teleported = data.action = data.done = true;
    f.manager.Continue(data);
    Check(!data.done && !data.action && data.segment_done && data.teleported && !data.steps &&
          data.eta == -1 && data.last_valid_location == f.group.location && f.cache.path.empty() &&
          !f.group.evaluating && f.unit.activity == awake, "empty continuation resets selected fields");
    f.ops.queue.push_back({f.move});
    f.ops.needs_movement_completion = true;
    f.events.clear();
    f.unit.remaining_q8 = 0;
    f.manager.update_move = [&](auto&, const Node&, ProcessingData& state) {
        Check(f.group.evaluating && state.segment_done, "formation can move despite stationary actor");
        state.action = true;
        return false;
    };
    f.manager.Continue(data);
    Check(!data.done && data.segment_done && data.action && f.ops.timer == 1 &&
          f.events == std::vector<Event>{{Type::movement_completed, 0, {}, {}, f.ops.location},
                                         {Type::segment_ended, 0, move_to_hash, 0}} &&
          !f.group.evaluating, "segment completion, visibility timer and reporting");

    f.events.clear();
    f.formation.remaining_q8 = 0;
    f.ops.location = f.move.parameters->target;
    data = {};
    f.manager.Continue(data);
    Check(data.done && !data.action && f.events.empty() && f.ops.queue.size() == 1,
          "without movement CheckComplete still runs, Continue leaves deletion to Activate");
    f.ops.location = {1, 2};
    f.unit.remaining_q8 = 1;
    f.manager.update_move = [&](auto&, const Node&, ProcessingData& state) {
        state.action = true;
        return true;
    };
    f.ops.timer = 0;
    f.manager.Continue(data);
    Check(data.action && !data.done && !f.group.evaluating && f.events.empty() && !f.ops.timer,
          "true Update skips completion, timing and segment report");
    f.manager.update_move = [&](auto&, const Node&, ProcessingData&) {
        f.manager.DeleteNode(0);
        return false;
    };
    f.manager.Continue(data);
    Check(!f.group.evaluating && f.ops.queue.empty() && f.events.empty(),
          "handler removed front during Update");

    Fixture limit;
    limit.ops.queue.push_back({limit.move});
    int iterations = 0;
    limit.manager.update_move = [&](auto&, const Node&, ProcessingData& state) {
        Check(state.steps == iterations++ && !state.action && !state.done && limit.group.evaluating,
              "per-step reset and step number");
        state.action = true;
        return false;
    };
    limit.manager.Continue(data);
    Check(iterations == 100 && data.steps == 100 && !data.action && !data.done &&
          !limit.group.evaluating && limit.events.empty() && !limit.ops.timer,
          "100 updates maximum, no movement completion on exhaustion");
}

void ActivationLoop() {
    Fixture f;
    Check(f.manager.Activate() == Result::empty, "empty activation");
    f.ops.queue = {{f.move}, {f.skip}};
    f.ops.timer = 1;
    Check(f.manager.Activate() == Result::busy && !f.script_calls, "busy activation");
    f.ops.timer = 0;
    f.manager.update_move = [&](auto&, const Node& node, ProcessingData& data) {
        Check(f.unit.activity == operation && node.parameters == f.move.parameters &&
              f.ops.queue.size() == 2 && f.cache.path.empty(), "start enters continuation");
        f.ops.location = node.parameters->target;
        f.ops.needs_movement_completion = true;
        data.action = true;
        return false;
    };
    Check(f.manager.Activate() == Result::started && f.unit.activity == hold &&
          f.ops.queue.empty() && f.scripts == std::vector<std::int32_t>{8, 17} &&
          f.events == std::vector<Event>{
              {Type::activity, 0, operation}, {Type::movement_completed, 0, {}, {}, PlotCoord{6, 5}},
              {Type::deactivated, 0, move_to_hash, 0}, {Type::activity, 0, awake},
              {Type::activity, 0, operation}, {Type::started, skip_hash, 0},
              {Type::activity, 0, hold}, {Type::deactivated, 0, skip_hash, 0}, {Type::emptied}},
          "completed continuation pops then activates next operation");

    Fixture hidden;
    hidden.ops.queue = {{hidden.move}};
    hidden.unit.activity = operation;
    hidden.ctx.visible_to_any_human = [](PlotCoord) { return false; };
    hidden.manager.update_move = [&](auto&, const Node&, ProcessingData& data) {
        data.action = true;
        hidden.formation.remaining_q8 = 0;
        return false;
    };
    Check(hidden.manager.Activate() == Result::continued && !hidden.ops.timer &&
          hidden.events == std::vector<Event>{{Type::segment_ended, 0, move_to_hash, 0}},
          "hidden movement exhaustion ends the segment without a timer");

    Fixture h;
    h.ops.queue = {{h.move}, {h.skip}};
    h.unit.activity = operation;
    h.manager.update_move = [&](auto&, const Node&, ProcessingData& data) {
        data.segment_done = true;
        return false;
    };
    Check(h.manager.Activate() == Result::continued && !h.script_calls && h.ops.queue.size() == 2 &&
          h.events.back().type == Type::segment_ended, "continuation bypasses CanStart");
    h.manager.update_move = [&](auto&, const Node&, ProcessingData& data) {
        h.ops.delayed_death = true;
        data.done = true;
        return false;
    };
    Check(h.manager.Activate() == Result::continued && h.ops.queue == std::vector<Node>{{h.skip}} &&
          !h.script_calls, "delayed death stops after deletion");

    Fixture stationary;
    stationary.unit.remaining_q8 = 0;
    stationary.ctx.visible_to_owner = [](const auto&) { return false; };
    Check(stationary.manager.Execute(stationary.move) == Result::started &&
          stationary.unit.activity == hold && stationary.ops.queue.size() == 1 &&
          stationary.move.parameters->modifiers == 0x21 && stationary.ops.queue.front().flags == 0x31 &&
          stationary.aftermath == 2, "stationary Move To remains queued with shared parameters");

    Fixture rejection;
    rejection.ctx.move_disabled = true;
    rejection.ops.queue = {{rejection.move}, {rejection.skip}};
    Check(rejection.manager.Activate() == Result::started && rejection.ops.queue.empty() &&
          rejection.events.front() == Event{Type::deactivated, 0, move_to_hash, 0} &&
          rejection.scripts == std::vector<std::int32_t>{17}, "rejected move advances to Skip Turn");
}

void Limits() {
    for (int scenario = 0; scenario < 3; ++scenario) {
        Fixture f;
        f.unit.activity = operation;
        f.ops.queue.push_back({f.skip});
        if (scenario == 0) {
            f.ops.queue.push_back({Operation{99}});
        } else if (scenario == 1) {
            f.ctx.move_to_id = f.ctx.skip_id;
        } else {
            f.manager.cache = nullptr;
        }
        const auto queue = f.ops.queue;
        try {
            f.manager.Execute();
            Check(false, "unsupported input accepted");
        } catch (const std::invalid_argument&) {
            Check(f.events.empty() && f.unit.activity == operation && f.ops.queue == queue &&
                  f.cache.path.size() == 1 && !f.aftermath, "reject before changes");
        }
    }
    Fixture move;
    move.ops.queue.push_back({move.move});
    try {
        move.manager.Activate();
        Check(false, "missing Move To update was accepted");
    } catch (const std::invalid_argument&) {
        Check(move.ops.queue.size() == 1 && move.unit.activity == operation &&
              move.cache.path.empty() && move.group.evaluating,
              "unavailable movement stops at Update without simulating a result");
    }
    Fixture f;
    f.fail_start = true;
    try {
        f.manager.Execute();
        Check(false, "callback failure ignored");
    } catch (const std::logic_error&) {
        Check(f.unit.activity == operation && f.ops.queue.size() == 1 && !f.aftermath,
              "no rollback or further execution after callback failure");
    }
}

}  // namespace

int main() {
    try {
        Legality();
        ManagerGates();
        Replacement();
        ImmediateAndBusy();
        FailedActivation();
        HandlerContracts();
        MessageDelivery();
        StateChanges();
        QueueEdits();
        AddModes();
        OtherHandlers();
        MoveHandler();
        Timers();
        FormationCompletion();
        Continuation();
        ActivationLoop();
        Limits();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
