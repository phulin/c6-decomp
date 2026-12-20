#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Unit/Operations/PreOperationState.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "DefinitionContext.hpp"
#include <bit>
#include <array>
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>

namespace {

using namespace Simulation::SkipTurn;
using Type = EventType;
using Simulation::PlotCoord;

void Check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct Fixture : Effects {
    Simulation::Movement::Player player;
    Simulation::Movement::Unit& unit = player.units[UINT32_MAX - 1];
    Operations ops;
    GameCore::Pathfinder::ResultNodeArray cache;
    Context ctx{3, UINT32_MAX - 1, 3, -1, 20, 17, 8, true, true, true, false,
                false, true, true, 1, 1};
    Simulation::Map::LiveCityMap map{10, 10, false, false};
    GameCore::Formation::Instance& formation = player.formations[7];
    FormationState group{formation, {4, 5}, [this](auto id) {
        return id == ctx.unit_id ? &manager : nullptr;
    }};
    GameCore::Unit::Operations::Manager manager{unit, ops, &cache, ctx, *this, &group};
    Request skip{{ctx.skip_id}};
    Request move = GameCore::Unit::Operations::MoveTo::MakeRequest(ctx, 6, 5, 0x31);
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

    void Send(std::int32_t owner, Simulation::Movement::Id id, Event event) override {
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
            Check(ops.queue.empty() && !ops.timer && cache.path.empty() && cache.location == Simulation::PlotCoord{-9999, -9999},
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
    for (auto activity : {hold, Simulation::SkipTurn::sleep, intercept}) {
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
    GameCore::Unit::Operations::Node node;
    StartData start;
    ProcessingData data;
    Check(node.runtime_id == -1 && node.directive == -1 && !node.parameters && !node.flags &&
          node.push_turn == 0 && node.previous_activity == UINT32_MAX &&
          node.previous_automation == -1 && !start.action && !start.remove,
          "default operation and start state");
    Check(data.steps == 0 && data.eta == 0 && data.last_valid_location == PlotCoord{-9999, -9999} &&
          !data.done && !data.action && !data.teleported && !data.segment_done,
          "processing data defaults");
    const GameCore::Unit::Operations::SkipTurn skip;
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
    GameCore::Messages::UnitOperation message{f.ctx.owner, f.ctx.unit_id, f.skip, InsertMode::append};
    int lookups = 0;
    auto find = [&](auto owner, auto unit) -> GameCore::Unit::Operations::Manager* {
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
    GameCore::Unit::Operations::Node n{f.skip, 12, hold, 9};
    m.GetPushNodeDefaults(n, false);
    Check(n == GameCore::Unit::Operations::Node{f.skip, 20, hold, 9}, "no actor only updates push turn");
    m.GetPushNodeDefaults(n);
    Check(n == GameCore::Unit::Operations::Node{f.skip, 20, awake, 4}, "current pre-operation state");
}

void QueueSlots() {
    Fixture f;
    auto& nodes = f.ops.queue;
    const auto& view = nodes;
    Check(NodeQueue::IsEmpty(view) && !NodeQueue::GetSize(view) && !NodeQueue::Front(nodes) && !NodeQueue::Front(view),
          "empty queue endpoints");
    GameCore::Unit::Operations::Node head{f.move, 42, Simulation::SkipTurn::sleep, 2}, other{f.skip, 18, awake, 5};
    NodeQueue::Remove(nodes, &head);
    NodeQueue::PushFront(nodes, head);
    Check(NodeQueue::Front(view) == &nodes[0] && NodeQueue::Front(nodes) == &nodes[0] &&
          nodes.front() == head && !NodeQueue::IsEmpty(view), "empty push copies payload");
    NodeQueue::PushBack(nodes, other);
    NodeQueue::PushBack(nodes, head);
    NodeQueue::PushBack(nodes, other);
    NodeQueue::PushFront(nodes, other);
    Check(NodeQueue::GetSize(view) == 5 && nodes == std::vector<GameCore::Unit::Operations::Node>{other, head, other, head, other},
          "front insertion shifts all nodes with their original shared parameters");
    NodeQueue::Remove(nodes, &head);
    NodeQueue::Remove(nodes, nullptr);
    Check(NodeQueue::GetSize(view) == 5, "equal values and null are not matching slots");
    NodeQueue::Remove(nodes, &nodes[3]);
    Check(nodes == std::vector<GameCore::Unit::Operations::Node>{other, head, other, other}, "remove by address among duplicates");
    NodeQueue::Remove(nodes, &nodes.back());
    NodeQueue::Remove(nodes, NodeQueue::Front(nodes));
    Check(nodes == std::vector<GameCore::Unit::Operations::Node>{head, other}, "remove endpoints");
}

void QueueEdits() {
    Fixture f;
    auto& m = f.manager;
    m.Clear();
    m.PopFront();
    Check(f.events.empty() && f.cache.path.size() == 1, "empty pop and clear");
    struct Shift : GameCore::Unit::Operations::BaseHandler {
        Shift() : GameCore::Unit::Operations::BaseHandler(0x10000) {}
        bool Deactivate(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&) const override {
            auto& queue = manager.GetQueue();
            queue.erase(queue.begin());
            return false;
        }
    } shift;
    Fixture shifted;
    shifted.ctx.handlers[31] = &shift;
    shifted.ops.queue = {{Operation{31}}, {shifted.skip}, {shifted.move}};
    shifted.manager.PopFront();
    Check(shifted.ops.queue == std::vector<GameCore::Unit::Operations::Node>{{shifted.move}} && !shifted.cache.path.empty(),
          "the shifted node occupies the same slot and is also removed");
    shifted.ops.queue.front().runtime_id = 31;
    shifted.manager.PopFront();
    Check(shifted.ops.queue.empty() && shifted.cache.path.empty() &&
          shifted.events == std::vector<Event>{{Type::emptied}}, "already empty after deactivation");
    Check(m.InsertAtEnd({f.move}, false) == Result::queued &&
          m.InsertAtEnd({f.skip}, true) == Result::queued && !f.script_calls,
          "only activate on request for the first node");
    f.unit.activity = operation;
    f.ops.timer = 4;
    m.DeleteNode(1);
    Check(f.ops.queue == std::vector<GameCore::Unit::Operations::Node>{{f.move}} && f.ops.timer == 4 &&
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

struct Supplied : GameCore::Unit::Operations::BaseHandler {
    Supplied() : GameCore::Unit::Operations::BaseHandler(0x80333333) {}
    bool veto = false;
    bool CanBeInterrupted() const override { return false; }
    bool CheckInsert(GameCore::Unit::Operations::Manager& m, Request& copy) const override {
        Check(m.operations.queue.empty(), "check insert sees earlier clear");
        copy.directive = 32;
        copy.from_user = true;
        return !veto;
    }
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Operation&, std::optional<PlotCoord>, bool) const override {
        return true;
    }
    void Start(GameCore::Unit::Operations::Manager& m, const GameCore::Unit::Operations::Node&, StartData& data) const override {
        m.operations.location = {8, 2};
        data.action = true;
    }
    bool Deactivate(GameCore::Unit::Operations::Manager& m, const GameCore::Unit::Operations::Node&) const override {
        m.DeleteNode(0);
        return true;
    }
};

void AddModes() {
    Fixture f;
    f.move.append = true;
    Check(f.manager.Add(f.move) == Result::queued && f.manager.Add(f.skip, InsertMode::prepend)
          == Result::queued && f.manager.Add(f.move, InsertMode::append) == Result::queued &&
          f.ops.queue == std::vector<GameCore::Unit::Operations::Node>{{f.move, 20, awake}, {f.skip, 20, awake},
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
          h.ops.queue == std::vector<GameCore::Unit::Operations::Node>{{h.skip, 20, awake, -1}} &&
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
    GameCore::Unit::Operations::MoveTo move;
    auto& m = f.manager;
    Request request = GameCore::Unit::Operations::MoveTo::MakeRequest(f.ctx, 6, 5, -1);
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
    f.unit.domain = 3;
    Check(!move.CanStart(m, request, here, false), "immobile domain");
    f.unit.domain = 2;
    f.unit.immobile = true;
    Check(!move.CanStart(m, request, here, true), "stored immobility in preview");
    f.unit.immobile = false;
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
    const GameCore::Unit::Operations::Node node{request};
    StartData start;
    Check(move.GetTargetPlot(m, node) == f.map.GetPlot(6, 5), "target from shared parameters");
    move.Start(m, node, start);
    Check(node.parameters->modifiers == -1, "visible target preserves modifiers");
    f.ctx.visible_to_owner = [](const auto&) { return false; };
    move.Start(m, node, start);
    Check(!start.action && !start.remove && request.parameters->modifiers == -17 &&
          node.flags == -1 && request.flags == -1, "hidden target changes only shared modifiers");
    ProcessingData data;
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
    const auto absent = GameCore::Unit::Operations::MoveTo::MakeRequest(f.ctx, 1, 2, 3);
    Check(absent.runtime_id == -1 && !absent.parameters && absent.flags == 0,
          "missing registration returns default request");
}

void Automation() {
    Fixture f, escort;
    auto& m = f.manager;
    Check(!f.unit.NeedsAttention() && !f.ops.HasPendingOperations() &&
          GameCore::Unit::Operations::Manager::IsFormationMemberReadyToMove(nullptr) && m.IsReadyToMove(), "initial readiness");
    f.formation.members.push_back(4);
    f.group.find = [&](auto id) { return id == 4 ? &escort.manager : &m; };
    escort.ops.timer = 2;
    Check(!m.IsReadyToMove(), "busy escort");
    escort.ops.timer = 0;
    escort.ops.delayed_death = true;
    Check(!GameCore::Unit::Operations::Manager::IsFormationMemberReadyToMove(&escort.manager), "delayed member");
    escort.ops.delayed_death = false;
    escort.ops.automation = 3;
    Check(!m.IsReadyToMove(), "automated member");
    escort.ops.automation = -1;
    escort.unit.remaining_q8 = 0;
    Check(!m.IsReadyToMove(), "member without moves");
    escort.unit.remaining_q8 = 256;
    escort.unit.activity = hold;
    Check(!m.IsReadyToMove(), "member on hold");
    escort.unit.activity = awake;
    f.group.find = [](auto) -> GameCore::Unit::Operations::Manager* { return nullptr; };
    Check(m.IsReadyToMove(), "missing members are skipped");
    f.formation.members.pop_back();
    int tested = 0;
    f.ctx.adjacent_cost = [&](const auto&) -> std::optional<int> {
        return ++tested == 2 ? std::optional{3} : std::nullopt;
    };
    Check(m.HasAdjacentMove() && tested == 2, "first move may exceed remaining moves");
    f.unit.remaining_q8 = 511;
    tested = 0;
    Check(!m.HasAdjacentMove() && tested == 6, "after moving use whole moves left");
    f.ctx.adjacent_cost = [](const auto&) { return 1; };
    Check(!m.CanCyclePast(), "affordable adjacent plot");
    f.ctx.adjacent_cost = [](const auto&) { return 2; };
    Check(m.CanCyclePast(), "all moves too expensive");
    f.ctx.command_holds_cycling = [] { return true; };
    f.ctx.operation_holds_cycling = []() -> bool { throw std::runtime_error("query order"); };
    Check(!m.CanCyclePast(), "command holds cycling before operation");
    f.ctx.command_holds_cycling = {};
    f.ctx.operation_holds_cycling = [] { return true; };
    Check(!m.CanCyclePast(), "operation holds cycling");
    f.unit.SetNeedsAttention(true);
    f.ctx.adjacent_cost = {};
    Check(f.unit.NeedsAttention() && !m.CanCyclePast(), "attention before adjacency query");
    f.ops.location = {-9999,-9999};
    Check(m.CanCyclePast(), "off map ignores attention");
    f.ops.location = f.group.location;
    f.ops.timer = 9;
    f.ops.delayed_death = true;
    f.ops.queue.emplace_back(f.skip);
    m.UpdateAutomation();
    Check(f.ops.HasPendingOperations() && !m.IsReadyToMove() && !f.ops.timer,
          "delayed death clears timer but does not activate");
    f.ops.delayed_death = false;
    StartData start;
    Check(GameCore::Unit::Operations::SkipTurn{}.CheckAutoStart(m, f.ops.queue.front(), start), "default auto-start");
    m.UpdateAutomation();
    Check(!f.ops.HasPendingOperations() && f.unit.activity == hold, "skip activates on automation");
    struct Reject final : Supplied {
        bool clear = false;
        bool CheckAutoStart(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, StartData& data) const override {
            data.remove = clear;
            return false;
        }
    } handler;
    f.ctx.handlers[72] = &handler;
    f.ops.queue.emplace_back(Operation{72});
    m.UpdateAutomation();
    Check(f.ops.queue.size() == 1, "keep on declined auto-start");
    handler.clear = true;
    m.UpdateAutomation();
    Check(!f.ops.HasPendingOperations(), "clear on declined auto-start with removal");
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
    std::vector<Simulation::Movement::Id> seen;
    f.group.find = [&](auto id) -> GameCore::Unit::Operations::Manager* {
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

// Isolate the manager loop from the real path and movement effects.
struct ScriptedMove : GameCore::Unit::Operations::MoveTo {
    explicit ScriptedMove(Fixture& f) {
        f.ctx.handlers.emplace(f.ctx.move_to_id, this);
        f.ctx.move_to_id = 99;
    }
    std::function<bool(Simulation::Movement::Unit&, const GameCore::Unit::Operations::Node&, ProcessingData&)> run;
    bool Update(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node& node, ProcessingData& data) const override {
        return run(manager.unit, node, data);
    }
};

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
    ScriptedMove f_move(f);
    f_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& state) {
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
    f_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& state) {
        state.action = true;
        return true;
    };
    f.ops.timer = 0;
    f.manager.Continue(data);
    Check(data.action && !data.done && !f.group.evaluating && f.events.empty() && !f.ops.timer,
          "true Update skips completion, timing and segment report");
    f_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData&) {
        f.manager.DeleteNode(0);
        return false;
    };
    f.manager.Continue(data);
    Check(!f.group.evaluating && f.ops.queue.empty() && f.events.empty(),
          "handler removed front during Update");

    Fixture limit;
    limit.ops.queue.push_back({limit.move});
    int iterations = 0;
    ScriptedMove limit_move(limit);
    limit_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& state) {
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
    ScriptedMove f_move(f);
    f_move.run = [&](auto&, const GameCore::Unit::Operations::Node& node, ProcessingData& data) {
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
    ScriptedMove hidden_move(hidden);
    hidden_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& data) {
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
    ScriptedMove h_move(h);
    h_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& data) {
        data.segment_done = true;
        return false;
    };
    Check(h.manager.Activate() == Result::continued && !h.script_calls && h.ops.queue.size() == 2 &&
          h.events.back().type == Type::segment_ended, "continuation bypasses CanStart");
    h_move.run = [&](auto&, const GameCore::Unit::Operations::Node&, ProcessingData& data) {
        h.ops.delayed_death = true;
        data.done = true;
        return false;
    };
    Check(h.manager.Activate() == Result::continued && h.ops.queue == std::vector<GameCore::Unit::Operations::Node>{{h.skip}} &&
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

namespace mv = Simulation::Movement;

struct Walk : Fixture, mv::Reporter {
    MoveServices world{player, *this};
    std::vector<mv::Event> reports;
    std::vector<std::string> stages;
    std::vector<PlotCoord> searches;
    GameCore::Pathfinder::TwoLayer finder{{10, 10, false, false}, {false, true}};
    std::uint32_t last_flags = 0;
    int terrain = 1;
    bool blocked = false;
    PlotCoord origin{4, 5};
    PlotCoord middle{5, 5};
    PlotCoord goal{6, 5};

    Walk() {
        move = GameCore::Unit::Operations::MoveTo::MakeRequest(ctx, goal.x, goal.y, 0);
        manager.moves = &world;
        formation.domain = unit.domain = 2;
        unit.needs_attention = true;
        cache.ClearPathCache();
        group.evaluating = true;
        world.validate = [](const auto&, auto, auto, auto*, auto range, auto filter) {
            Check(range == INT32_MAX && !filter, "unrestricted placement range and no filter");
            return 1;
        };
        world.friendly_count = [](auto&) { return 1u; };
        world.tutorial = [](auto&, auto) { return 0; };
        world.enemy_at = world.test_attack = [](auto&, auto) { return false; };
        world.edge = [this](auto from, auto to) {
            GameCore::Rules::Movement::Instance step{{1, 2, 2, 2}, {10, 10, false, false}, {}, {}, {},
                          false, false, false, {}};
            step.from.location = from;
            step.to.location = to;
            step.to.terrain_cost = terrain;
            return step;
        };
        world.slowed_by_zoc = [](auto, auto, auto) { return false; };
        world.water = [](auto) { return false; };
        world.in_zoc = [](auto) { return false; };
        world.children = [](auto&) { return std::vector<Child>{}; };
        world.finder = &finder;
        auto& q = finder.path.queries;
        q.is_automated = [this](auto id) {
            if (id == ctx.unit_id) {
                searches.push_back(finder.path.destination);
                last_flags = finder.path.flags;
                return ops.IsAutomated();
            }
            return false;
        };
        q.visible = q.revealed = [](auto) { return true; };
        q.mountain = q.impassable = q.water = q.canyon = [](auto) { return false; };
        q.placement = [this](auto p, auto opt) {
            return formation.IsValidLocation(player.units, p, opt, nullptr, INT32_MAX, {},
                                             world.validate);
        };
        q.friendly_count = [this](auto p) {
            return unsigned(p == group.location || (blocked && p == finder.path.destination));
        };
        q.occupants = [](auto) { return mv::PathOccupants{-1, {}, false, false}; };
        q.feature = [](auto) { return std::nullopt; };
        q.plot_owner = [](auto) { return -1; };
        q.edge = [this](auto from, auto to) { return world.edge(from, to); };
        q.renewal_zoc = q.slowed_by_zoc = [](auto, auto) { return false; };
        auto& effects = world.ordinary;
        effects.remove = [&](auto& m, auto from) {
            Check(m.operations.location == from, "remove before location write");
            stages.emplace_back("remove");
        };
        effects.add = [&](auto& m, auto to) {
            Check(m.operations.location == to && m.formation->location == to,
                  "unit and formation locations assigned before add");
            stages.emplace_back("add");
        };
        effects.report_move = [&](auto& m, auto) {
            Check(m.operations.needs_movement_completion, "mark movement before reporting");
            stages.emplace_back("report");
        };
        effects.update_sight = [&](auto& m, auto to) {
            Check(m.operations.location == to, "add sight at new location");
            stages.emplace_back("sight");
        };
        effects.improvement_moved = [&](auto&, auto) { stages.emplace_back("improvement"); };
        effects.fortification_grants = [](auto) { return std::vector<std::int32_t>{}; };
        effects.aftermath = [&](auto&, auto, auto) { stages.emplace_back("aftermath"); };
    }

    void Send(mv::Event event) override {
        reports.push_back(event);
        stages.emplace_back("points");
    }
};

void ResultNodes() {
    Walk w;
    GameCore::Pathfinder::WorkingNode a{-3, 4, nullptr, 512, 1}, b{2, 4, &a, 100, 1}, c{3, 4, &b, 0, 2};
    GameCore::Pathfinder::ResultNode result{100, 3, 4, 1, 1};
    result.Clear();
    Check(result.GetLocation() == PlotCoord{-1, -1} && !result.data1_q8 && !result.data2 &&
          !result.flags, "result reset uses signed short sentinels");
    GameCore::Pathfinder::ResultNode fresh;
    Check(fresh.GetLocation() == result.GetLocation() && !fresh.data1_q8 && !fresh.data2 &&
          !fresh.flags, "new path cache entries start cleared");
    result.SetFlag(4);
    Check(&(result = a) == &result && result.data1_q8 == 512 && !result.flags &&
          result.GetTurn() == 1 && result.GetTurns() == 1 &&
          result.GetLocation() == PlotCoord{-3, 4}, "signed working coordinates, reset flags");
    result.SetFlag(1);
    result.SetFlag(4);
    Check(result.GetFlag(6) && !result.GetFlag(2) && result.flags == 5, "mask union and any-bit test");
    auto& cache = w.cache;
    cache.CopyPath(&c);
    Check(&cache.GetPathNodeArray() == &cache.path && cache.GetPathLastNode() == &cache.path.front() &&
          cache.GetPathLastPlot(w.map) == w.map.GetPlot(3, 4), "reverse chain destination");
    Check(cache.path.size() == 3 && cache.path.front().data2 == 2 &&
          cache.GetTurnDest(1) == &cache.path[1] && cache.GetTurnDest(2) == &cache.path[0] &&
          !cache.GetTurnDest(3) && cache.GetPathFirstNode() == &cache.path[1] &&
          cache.GetPathFirstPlot(w.map) == w.map.GetPlot(2, 4), "reverse chain and turn boundaries");
    cache.CopyPath(&a);
    Check(cache.GetPathFirstNode() == &cache.path[0] && !cache.GetPathFirstPlot(w.map) &&
          cache.GetPathLastNode() == &cache.path[0] && !cache.GetPathLastPlot(w.map),
          "single node outside map");
    cache.CopyPath(nullptr);
    Check(!cache.GetPathFirstNode() && !cache.GetPathFirstPlot(w.map) && !cache.GetTurnDest(1) &&
          !cache.GetPathLastNode() && !cache.GetPathLastPlot(w.map) && cache.GetPathNodeArray().empty(),
          "null search clears path");
    w.group.formation.members = {100, w.ctx.unit_id, 101, w.ctx.unit_id};
    std::vector<GameCore::Unit::Operations::Manager*> units{nullptr};
    Check(w.group.GetUnits(units) == 2 && units == std::vector<GameCore::Unit::Operations::Manager*>{&w.manager, &w.manager} &&
          w.group.IsEvaluatingOperation(), "GetUnits skips nulls and retains duplicates");
    w.ops.SetLocation({-8, 1});
    Check(w.ops.location == PlotCoord{-8, 1}, "unit location assignment");
}

void SearchCache() {
    Walk w;
    MoveExecution m(w.manager);
    Check(m.GeneratePathTo(w.goal, 7, false).found && w.last_flags == 7 &&
          w.searches == std::vector{w.goal}, "forward raw path request");
    std::int32_t turns = 0;
    Check(m.GeneratePath(w.goal, 4, false, &turns) && w.last_flags == 0x104 &&
          w.cache.location == w.goal && w.cache.path.size() == 3 && turns == 1,
          "generate and copy path with first-step allowance");
    Check(m.UpdatePathCache(w.middle, 4) && w.searches.size() == 2,
          "cache hit ignores new target while evaluating");
    w.ctx.visible_to_owner = [](auto& p) { return p.location.x == 4; };
    m.AddPathMetaData();
    Check(w.cache.path[0].flags == 1 && w.cache.path[1].flags == 1 && !w.cache.path[2].flags,
          "hidden next step and hidden destination leave origin unmarked");
    w.cache.CopyPath(w.finder.last_node);
    w.ctx.visible_to_owner = [](auto& p) { return p.location.x != 6; };
    m.AddPathMetaData();
    Check(w.cache.path[0].flags == 1 && w.cache.path[1].flags == 2,
          "last visible intermediate before fog");
    w.ctx.visible_to_owner = [](auto&) { return true; };
    w.blocked = true;
    Check(!m.UpdatePathCache(w.middle, 0) && w.searches[2] == w.goal && w.searches[3] == w.middle &&
          w.cache.path.empty() && !m.UpdatePathCache(w.middle, 0) && w.searches.size() == 4,
          "revealed destination retry, alternate target, failed search memo");
    Check(!m.GeneratePath(w.middle, 0, false, &turns) && turns == INT32_MAX,
          "failed path sentinel");
    w.blocked = false;
    w.group.evaluating = false;
    w.formation.has_moved = true;
    w.formation.domain = 0;
    w.formation.members.push_back(9);
    w.player.units[9].domain = 0;
    Check(m.UpdatePathCache(w.goal, 0) && w.last_flags == 0x2000,
          "mixed naval group regenerates outside evaluation");
    w.group.evaluating = true;
    w.cache.path[1].SetFlag(1);
    w.cache.path[0].data2 = 2;
    Check(m.UpdatePathCache(w.goal, 0) && w.searches.back() == w.middle,
          "recheck hidden step to turn-one destination");
    Check(!m.TestMoveTo(w.origin, 0) && !m.TestMoveTo({100, 100}, 0) && !w.cache.path.empty(),
          "same or invalid target preserves cache");
    w.world.validate = [](const auto&, auto, auto flags, auto*, auto, auto) {
        return flags == 1 ? 1 : 0;
    };
    Check(!m.TestMoveTo(w.goal, 0) && w.cache.path.empty() && !w.cache.location.IsValid(),
          "visible invalid destination clears cache");
    w.unit.domain = 1;
    Check(m.TestMoveTo(w.goal, 0) == 1 && w.cache.path.empty(), "air uses option one without a path");
}

void PlacementAndChildren() {
    Walk combat;
    combat.ops.needs_movement_completion = true;
    combat.world.ordinary.report_move = [&](auto& member, auto from) {
        Check(!member.operations.needs_movement_completion && from == combat.origin &&
              member.operations.location == combat.middle && combat.events.size() == 1 &&
              combat.events.front().type == EventType::movement_completed,
              "direct placement completes movement before report");
        combat.stages.emplace_back("direct");
    };
    Check(MoveExecution(combat.manager).SetUnit(combat.manager, combat.middle, 1, 0) == 1 &&
          combat.stages == std::vector<std::string>{"remove", "add", "direct", "sight", "improvement", "aftermath"},
          "individual combat advance");

    Walk w;
    MoveExecution m(w.manager);
    w.world.validate = [&](const auto&, auto p, auto opt, auto* out, auto, auto) {
        Check(out && opt == 7 && p == w.goal, "requested validation and alternate output");
        *out = w.middle;
        return 2;
    };
    w.ops.fortify_turns = 10;
    w.world.ordinary.fortification_grants = [&](auto p) {
        Check(w.ops.fortify_turns == 0 && p == w.middle, "reset before grants");
        return std::vector{4, -1, 2};
    };
    Check(m.SetUnit(w.manager, w.goal, 3, 7) == 2 && w.ops.location == w.middle &&
          w.group.location == w.middle && w.ops.needs_movement_completion &&
          w.ops.fortify_turns == 2 && w.stages == std::vector<std::string>{
              "remove", "add", "report", "sight", "improvement", "aftermath"},
          "alternate plot, report and entry order");
    w.world.validate = [](const auto&, auto, auto, auto*, auto, auto) { return 0; };
    Check(m.SetUnit(w.manager, w.goal, 3, 0) == 0 && w.stages.size() == 6,
          "placement failure before removal");

    Fixture second;
    second.ctx.unit_id = 9;
    w.group.find = [&](auto id) -> GameCore::Unit::Operations::Manager* {
        return id == 9 ? &second.manager : id == w.ctx.unit_id ? &w.manager : nullptr;
    };
    w.formation.members = {77, w.ctx.unit_id, 9, w.ctx.unit_id};
    std::vector<mv::Id> visits;
    w.world.placement = [&](auto& member, auto p, auto options, auto validation) {
        Check(p == w.goal && options == 3 && validation == 8, "forward formation options");
        visits.push_back(member.context.unit_id);
        return &member == &second.manager ? 2 : 1;
    };
    Check(m.SetFormation(w.goal, 3, 8) == 2 && visits == std::vector<mv::Id>{w.ctx.unit_id, 9},
          "skip null, stop on second unit and keep first placement");
    w.formation.members = {w.ctx.unit_id};
    w.world.children = [](auto&) { return std::vector<Child>{{2, 9}, {1, 77}, {1, 9}}; };
    w.world.placement = [&](auto& member, auto p, auto options, auto validation) {
        Check(&member == &second.manager && p == w.goal && options == 10 && !validation,
              "unit child uses paired placement");
        member.operations.needs_movement_completion = true;
        return 0;
    };
    Check(m.MoveChildren(w.origin, w.goal, true) && second.events.size() == 1,
          "complete child despite placement return");
    second.unit.activity = intercept;
    second.unit.base_moves = 1;
    bool relocated = false;
    w.world.rebase_unit = [&](auto& child, auto from, auto to, bool flag) {
        Check(&child == &second.manager && from == w.origin && to == w.middle && flag,
              "out-of-range interceptor follows current parent");
        relocated = true;
    };
    Check(m.MoveChildren(w.origin, w.goal, false) && relocated, "relocate interceptor");
    relocated = false;
    Check(m.MoveChildren(w.origin, w.middle, false) && !relocated, "interceptor in range");
    w.group.location = {-9999, -9999};
    w.world.in_zoc = [](auto) { return true; };
    Check(!m.IsInZOC(), "missing formation plot");
    w.group.location = w.goal;
    Check(m.IsInZOC(), "current formation plot in ZOC");
}

void StepExecution() {
    Walk w;
    MoveExecution m(w.manager);
    w.world.in_zoc = [&](auto here) { return here == w.goal; };
    Check(m.MoveTo(w.goal, 0) == 1 && w.ops.location == w.middle && w.group.location == w.middle &&
          w.formation.has_moved && w.unit.remaining_q8 == 256 && w.formation.remaining_q8 == 256 &&
          !w.unit.needs_attention && w.cache.path.size() == 2 && w.ops.needs_movement_completion &&
          w.events.empty() && w.stages.back() == "points", "first step, equal cost remains");
    w.terrain = 2;
    Check(m.MoveTo(w.goal, 0) == -1 && w.unit.remaining_q8 == 256 && w.ops.location == w.middle &&
          !w.ops.needs_movement_completion && w.cache.path.size() == 2 && w.events.size() == 1,
          "cost recomputed, overspend after movement closes segment before placement");
    w.terrain = 1;
    Check(m.MoveTo(w.goal, 0) == 1 && w.ops.location == w.goal && !w.formation.remaining_q8 &&
          !w.unit.remaining_q8 && w.cache.path.empty() && w.searches.size() == 1 &&
          w.formation.HasMovedIntoZOC() && w.events.size() == 2 && w.reports.back() ==
          mv::Event{mv::EventType::formation_zoc, 7, 1}, "cached final step updates ZOC, clears cache");

    Walk fresh;
    fresh.terrain = 3;
    fresh.unit.can_attack = fresh.formation.can_attack = true;
    fresh.formation.can_capture = true;
    std::vector<GameCore::Unit::Operations::Manager*> empty;
    fresh.world.captures.occupants = [&](auto to) -> const auto& {
        Check(to == fresh.middle && fresh.group.location == to && fresh.reports.empty(),
              "capture after placement before payment");
        fresh.stages.emplace_back("capture");
        return empty;
    };
    fresh.world.slowed_by_zoc = {};
    Check(MoveExecution(fresh.manager).MoveTo(fresh.middle, 0) == 1 && !fresh.unit.remaining_q8 &&
          fresh.stages.at(6) == "capture", "first-step overspend and attacking cost");
    Walk fail;
    fail.world.validate = [](const auto&, auto, auto, auto* result, auto, auto) {
        return result ? 0 : 1;
    };
    Check(!MoveExecution(fail.manager).MoveTo(fail.goal, 0) && fail.cache.path.empty() &&
          !fail.formation.HasMoved() && fail.ops.location == fail.origin && fail.stages.empty(),
          "placement rejection clears path and skips payment");
    Walk slow;
    slow.world.slowed_by_zoc = [&](auto from, auto to, auto dest) {
        Check(from == slow.origin && to == slow.middle && dest == slow.goal, "ZOC edge and exception");
        return true;
    };
    Check(MoveExecution(slow.manager).MoveTo(slow.goal, 0) == 1 &&
          !slow.unit.remaining_q8 && !slow.ops.needs_movement_completion,
          "noncombat ZOC minimum consumes remaining moves");
}

void SplitFormation() {
    Walk w;
    Fixture naval;
    naval.ctx.unit_id = 9;
    naval.unit.domain = 0;
    w.formation.domain = 0;
    w.formation.members.push_back(9);
    w.player.units[9] = naval.unit;
    w.group.find = [&](auto id) { return id == 9 ? &naval.manager : &w.manager; };
    w.cache.path = {{256, 1, 0, 5, 5}, {512, 1, 0, 4, 5}};
    w.world.validate = [&](const auto& unit, auto, auto flags, auto*, auto, auto) {
        return int(unit.domain != 0 || flags == 0x81);
    };
    w.world.remove_unit = [&](auto& member) {
        Check(&member == &naval.manager, "split only naval member");
        w.formation.members.pop_back();
        w.stages.emplace_back("remove naval");
    };
    w.world.create_formation = [&](auto&) { w.stages.emplace_back("create naval"); };
    w.world.placement = [&](auto& actor, auto location, auto options, auto flags) {
        if (&actor == &naval.manager) {
            Check(location == w.origin && options == 1 && !flags, "re-place at origin");
            w.stages.emplace_back("place naval");
        } else {
            Check(location == w.middle && options == 3 && flags == 1, "move land unit");
            w.ops.location = w.group.location = location;
            w.stages.emplace_back("place land");
        }
        return 1;
    };
    Check(MoveExecution(w.manager).MoveTo(w.middle, 0x10) == 1 &&
          w.stages == std::vector<std::string>{"remove naval", "create naval", "place naval",
                                                "place land", "points"} &&
          w.unit.remaining_q8 == 256 && w.player.units.at(9).remaining_q8 == 512,
          "formation split before placement and charging remaining members");
}

void EntryCaptures() {
    Walk w;
    Fixture spy, doomed, saved, dead;
    Check(!w.group.GetCombatUnit() && !w.group.EditCombatUnit(), "civilian formation");
    w.unit.combat = 4;
    w.formation.can_capture = true;
    Check(w.group.GetCombatUnit() == &w.manager && w.group.EditCombatUnit() == &w.manager,
          "combat member lookup");
    auto live = std::make_unique<Simulation::Test::ConstructionFixture>();
    live->grants.types = {{.spy = true}};
    auto& owner = live->grants.State(7);
    auto& record = *owner.AddUnitSlot();
    record.type = 0;
    record.operations.location = w.middle;
    spy.ctx.owner = 7;
    spy.ctx.unit_id = record.id;
    GameCore::Unit::Operations::Manager agent{owner.movement.units.at(record.id), record.operations,
                                              nullptr, spy.ctx, spy};
    dead.ops.delayed_death = true;
    saved.ctx.owner = doomed.ctx.owner = 7;
    saved.ops.location = doomed.ops.location = w.middle;
    const std::vector<GameCore::Unit::Operations::Manager*> occupants{&doomed.manager, &dead.manager, &agent,
                                         &saved.manager, &w.manager, nullptr};
    auto& c = w.world.captures;
    c.occupants = [&](auto p) -> const auto& {
        Check(p == w.middle && w.group.location == p, "occupants on entered plot");
        return occupants;
    };
    c.at_war = [](auto first, auto second) { return first == 3 && second == 7; };
    std::vector<GameCore::Unit::Operations::Manager*> attempts;
    c.try_capture = [&](auto& other, auto& attacker, auto p) {
        Check(&attacker == &w.manager && p == w.middle, "capture arguments");
        attempts.push_back(&other);
        return int(&other == &saved.manager);
    };
    c.kill = [&](auto& other, bool delayed, int owner) {
        Check(&other == &doomed.manager && delayed && owner == w.ctx.owner, "uncaptured unit loss");
        other.operations.delayed_death = true;
    };
    bool notified = false, impact = false;
    c.notify = [&](auto& other, auto& attacker, auto type, auto p) {
        Check(other.operations.delayed_death && &attacker == &w.manager &&
              type == 0x3f11d594 && p == w.goal, "notify at final target after kill");
        notified = true;
    };
    doomed.unit.religious_strength = 1;
    doomed.unit.religion = 12;
    c.impact = [&](auto winner, auto loser, auto p, auto owner, bool flag) {
        Check(notified && winner == -1 && loser == 12 && p == w.middle && owner == w.ctx.owner &&
              flag && w.reports.empty(), "religious impact before charging at current formation plot");
        impact = true;
    };
    Check(MoveExecution(w.manager).MoveTo(w.goal, 0) == 1 && impact &&
          attempts == std::vector<GameCore::Unit::Operations::Manager*>{&saved.manager, &doomed.manager},
          "reverse capture traversal skips missing, combat, spy and delayed units");
}

void MoveUpdate() {
    Walk w;
    GameCore::Unit::Operations::MoveTo move;
    ProcessingData data;
    const GameCore::Unit::Operations::Node order{w.move, w.ctx.turn};
    Fixture peer;
    peer.unit.activity = hold;
    peer.ops.queue.push_back({peer.skip});
    w.formation.members.push_back(9);
    w.group.find = [&](auto id) { return id == 9 ? &peer.manager : &w.manager; };
    w.world.tutorial = [&](auto& actor, auto target) {
        Check(&actor == &w.manager && peer.ops.queue.empty() && peer.unit.activity == awake &&
              target == w.goal, "same-turn peers cleared before tutorial");
        return 1;
    };
    Check(move.Update(w.manager, order, data) && data == ProcessingData{} && w.searches.empty(),
          "tutorial interruption skips all remaining work");
    w.formation.members.pop_back();
    w.world.tutorial = [](auto&, auto) { return 0; };
    Check(!move.Update(w.manager, order, data) && data.action && !data.done &&
          data.last_valid_location == w.middle && data.eta == 1, "step records first ETA");
    data.steps = 1;
    data.eta = 99;
    data.action = false;
    w.formation.moved_into_zoc = true;
    Check(!move.Update(w.manager, GameCore::Unit::Operations::Node{w.move}, data) && data.segment_done && !data.done &&
          !data.action && data.eta == 99 && w.ops.location == w.middle,
          "older request and ZOC stop without changing ETA");

    Walk combat;
    combat.move.parameters->modifiers = 0x10;
    combat.world.test_attack = [&](auto&, auto p) { return p == combat.middle; };
    combat.world.attack = [&](auto& actor, auto p, bool& teleported) {
        Check(!teleported, "teleport output initialized");
        actor.operations.location = p;
        teleported = true;
    };
    combat.world.friendly_count = [](auto&) { return UINT32_MAX; };
    data = {};
    Check(!move.Update(combat.manager, GameCore::Unit::Operations::Node{combat.move}, data) && data.done && data.teleported &&
          !data.action && data.last_valid_location == combat.middle && combat.reports.empty(),
          "attack on visible first step permits teleported location even when overfull");
    Walk enemy;
    enemy.world.enemy_at = [](auto&, auto) { return true; };
    enemy.world.friendly_count = [](auto&) { return 2u; };
    bool restored = false;
    enemy.world.placement = [&](auto&, auto dest, auto options, auto validation) {
        restored = dest == enemy.middle && options == 1 && !validation;
        return 1;
    };
    data = {};
    data.last_valid_location = enemy.middle;
    Check(!move.Update(enemy.manager, GameCore::Unit::Operations::Node{enemy.move, enemy.ctx.turn}, data) && restored &&
          data.done && !data.action, "enemy stops move and invalid final placement restores prior plot");
    Walk automated;
    automated.ctx.automation_player = automated.ctx.owner;
    automated.world.test_target_attack = [](auto&, const auto&) { return true; };
    data = {};
    Check(!move.Update(automated.manager, GameCore::Unit::Operations::Node{automated.move, automated.ctx.turn}, data) &&
          data.segment_done && data.action && automated.ops.location == automated.middle,
          "automation sets segment flag but still attempts formation movement");
    Walk later;
    later.terrain = 3;
    later.formation.has_moved = true;
    data = {};
    Check(!move.Update(later.manager, GameCore::Unit::Operations::Node{later.move, later.ctx.turn}, data) &&
          data.segment_done && data.eta == -1 && !data.action && later.stages.empty(),
          "next step in later turn defers without placement");
}

struct LegalWalk : Walk {
    GameCore::Rules::Players::Shared::Instance rules{map, formation, player.units, ctx.owner, 2};
    mv::Player outsider;
    mv::Unit& other = outsider.units[8];
    mv::Unit& ally = player.units[9];
    std::array<mv::Plot, 100> tiles{};
    std::array<std::vector<const mv::Unit*>, 100> lists{};
    std::vector<PlotCoord> entered{};

    mv::Plot& Tile(PlotCoord pos) { return tiles.at(map.GetPlotIndex(pos)); }
    auto& List(PlotCoord pos) { return lists.at(map.GetPlotIndex(pos)); }

    LegalWalk() {
        for (int i = 0; i < 100; ++i) {
            tiles[i].location = map.GetPlotXY(i);
            tiles[i].terrain = 0;
        }
        unit.owner = unit.original_owner = ally.owner = ctx.owner;
        unit.layer = other.layer = ally.layer = 2;
        unit.type = other.type = ally.type = 0;
        other.owner = 0;
        rules.players[ctx.owner].player = &player;
        rules.players[0].player = &outsider;
        for (auto& [id, state] : rules.players) {
            state.valid = state.alive = state.visibility = true;
            state.blocked_entry = {false};
        }
        rules.relations = {4, std::vector<int>(6, -1), std::vector<int>(6, -1),
                           std::vector<bool>(6, false)};
        rules.definitions[0] = {"BUILDER", 10, 5};
        rules.plot = [&](auto pos) -> const mv::Plot& { return Tile(pos); };
        rules.occupants = [&](auto pos, auto layer) -> mv::Occupants {
            return layer == 2 ? mv::Occupants{List(pos)} : mv::Occupants{};
        };
        rules.location = [&](const auto& u) { return &u == &unit ? ops.location : goal; };
        rules.delayed_death = [](auto&) { return false; };
        rules.visible = [&](auto, auto pos) { return ctx.visible_to_owner(*map.GetPlot(pos)); };
        world.edge = [&](auto from, auto to) {
            GameCore::Rules::Movement::Instance step{{1, 2, 2, 1}, {10, 10, false, false}, Tile(from), Tile(to), {},
                          formation.can_embark, false, false, {}};
            step.to.terrain_cost = 1;
            return step;
        };
        List(origin).push_back(&unit);
        world.BindPlacement(rules);
        world.validate = [](const auto&, auto, auto, auto*, auto, auto) -> int {
            throw std::logic_error("bound placement must validate directly");
        };
        world.slowed_by_zoc = [](auto, auto, auto) -> bool {
            throw std::logic_error("bound placement must query ZOC directly");
        };
        world.in_zoc = [](auto) -> bool {
            throw std::logic_error("bound placement must query current ZOC directly");
        };
        world.water = [](auto) -> bool {
            throw std::logic_error("bound placement must query water directly");
        };
        world.best_defender = [](auto) -> bool {
            throw std::logic_error("bound placement must query defenders directly");
        };
        world.enemy_city = [](auto) -> bool {
            throw std::logic_error("bound placement must query enemy cities directly");
        };
        world.friendly_count = [](const auto&) -> std::uint32_t {
            throw std::logic_error("bound placement must count occupants directly");
        };
        world.formation_friendly_count = [](const auto&) -> std::uint32_t {
            throw std::logic_error("bound placement must count formation occupants directly");
        };
        world.enemy_at = [](const auto&, auto) -> bool {
            throw std::logic_error("bound placement must query enemy units directly");
        };
        world.ordinary.remove = [&](auto& actor, auto pos) {
            Check(std::erase(List(pos), &actor.unit) == 1, "remove existing map reference");
        };
        world.ordinary.add = [&](auto& actor, auto pos) {
            List(pos).push_back(&actor.unit);
            entered.push_back(pos);
        };
    }
};

void ShorePlacement() {
    LegalWalk w;
    w.unit.modifiers.embarked_base = 1;
    w.Tile(w.middle).water = true;
    w.rules.unlock_embarkation = true;
    w.ops.needs_movement_completion = true;
    auto& effects = w.world.ordinary;
    effects.visibility_state = [&](const GameCore::Unit::Operations::Manager&, PlotCoord p, bool) { return p == w.middle ? 2 : 0; };
    effects.embark_changed = [&](GameCore::Unit::Operations::Manager& m, bool embarked, bool placed) {
        Check(placed && m.unit.embarked == embarked && !m.operations.needs_movement_completion &&
              w.List(m.operations.location) == std::vector<const mv::Unit*>{&m.unit},
              "embarkation uses the live map and completed operation");
        w.stages.emplace_back(embarked ? "embark" : "disembark");
    };
    effects.report = [&](GameCore::Unit::Operations::Manager&, const Simulation::Initialization::PlacementReport& event) {
        if (event.event == 0xc1300ee7) {
            w.stages.emplace_back(event.visible ? "visible" : "hidden");
        } else {
            Check(event.event == 0xbe121408 && event.transition ==
                  (event.visible ? 0x0fbb4f61u : 0x23c8f020u), "transition payload");
        }
    };
    w.on_send = [&](const Event& e) {
        Check(e.type == Type::movement_completed, "only completion here");
        w.stages.emplace_back("complete");
    };
    MoveExecution move(w.manager);
    Check(move.SetUnit(w.manager, w.middle, 2, 0) == 1 && w.unit.embarked &&
          !w.ops.needs_movement_completion && w.stages == std::vector<std::string>{
              "complete","visible","embark","points","points","report","complete","sight","improvement","aftermath"}
          && w.unit.remaining_q8 == 256 && w.formation.remaining_q8 == 256,
          "arrival visibility precedes embark and the new move completes before sight");
    w.stages.clear();
    Check(move.SetUnit(w.manager, w.goal, 2, 0) == 1 && !w.unit.embarked &&
          !w.ops.needs_movement_completion && w.stages == std::vector<std::string>{
              "disembark","report","complete","hidden","sight","improvement","aftermath"},
          "departure visibility completes disembarkation only once");
}

void ControlledStep() {
    LegalWalk w;
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(w.map);
    auto& finder = *pool.finders.front();
    finder.path.queries = w.finder.path.queries;
    finder.path.queries.is_automated = [](auto) { return false; };
    w.world.finder = &finder;
    w.world.BindPlacement(w.rules);
    const auto adjacent = w.map.GetAdjacentPlot(w.middle, 0)->location;
    w.List(adjacent).push_back(&w.other);
    w.other.domain = 2;
    w.rules.relations.war_types[0] = 0;
    w.rules.dead = [](auto&) { return false; };
    w.rules.zoc = [&](const auto& unit) { return &unit == &w.other; };
    w.rules.location = [&](const auto& unit) { return &unit == &w.other ? adjacent : w.ops.location; };
    MoveExecution execution(w.manager);
    Check(!execution.IsInZOC() && execution.TestMoveTo(w.middle, 0) == 1 &&
          w.cache.GetPathFirstNode()->data1_q8 == 0 && w.unit.remaining_q8 == 512,
          "preview spends full budget on controlled step without moving");
    auto request = GameCore::Unit::Operations::MoveTo::MakeRequest(w.ctx, w.middle.x, w.middle.y, 0);
    Check(w.manager.Execute(request) == Result::continued && w.entered == std::vector{w.middle} &&
          !w.unit.remaining_q8 && !w.formation.remaining_q8 && w.formation.HasMovedIntoZOC() &&
          execution.IsInZOC() && w.reports.back() == mv::Event{mv::EventType::formation_zoc, 7, 1},
          "queued step pays live control cost and reports control at new location");
    w.other.embarked = true;
    Check(!execution.IsInZOC() && w.formation.HasMovedIntoZOC(),
          "new query sees changed controller without rewriting reported state");

    LegalWalk attack;
    attack.unit.can_attack = attack.formation.can_attack = true;
    attack.Tile(attack.middle).improvement = 5;
    attack.Tile(attack.middle).improvement_owner = 0;
    attack.rules.relations.war_types[0] = 0;
    attack.rules.improvements[5] = {1, 0};
    Check(MoveExecution(attack.manager).MoveTo(attack.middle, 0) == 1 &&
          attack.formation.HasMovedIntoZOC() && attack.unit.remaining_q8 == 256,
          "attack-capable mover bypasses cost minimum but still records improvement control");
}

void PreviewRoutes() {
    LegalWalk w;
    MoveExecution movement(w.manager);
    const MoveExecution& preview = movement;
    GameCore::Pathfinder::ResultNodeArray output;
    output.location = w.origin;
    w.cache.location = w.middle;
    w.cache.path.push_back({0, 4, 0, 2, 2});
    Check(preview.TestMoveTo(w.goal, 0) == 1 && w.cache.location == w.middle &&
          w.cache.path.front().data2 == 4 && w.searches.size() == 1,
          "turns-only preview preserves cached order");
    Check(preview.GetPathTurns(w.finder.last_node) == 1 && preview.GetPathTurns(nullptr) == INT32_MAX,
          "working node turns and null sentinel");
    Check(preview.TestMoveTo(output, w.goal, 0) == 1 && output.path.size() == 3 &&
          output.location == w.origin && w.last_flags == 0x100 && w.searches.size() == 2,
          "independent preview chain without cache coordinates");
    w.Tile(w.goal).impassable = true;
    Check(!preview.TestMoveTo(output, w.goal, 0) && !preview.TestMoveTo(&output, w.origin, 0)
          && !preview.TestMoveTo(&output, {-2, -2}, 0) && output.path.size() == 3 &&
          w.searches.size() == 2, "early rejection preserves supplied output");
    w.Tile(w.goal).impassable = false;
    w.unit.domain = 1;
    Check(preview.TestMoveTo(&output, w.middle, 0) == 1 && output.path.size() == 3 &&
          w.searches.size() == 2, "air preview only validates");
    w.unit.domain = 2;
    w.finder.execution = {true, true};
    int turns = 0;
    output.path.clear();
    Check(!preview.GeneratePath(&output, w.middle, 0, false, &turns) &&
          turns == INT32_MAX && output.path.size() == 3 && output.path.front().GetLocation() == w.goal,
          "failed host gate still copies previous path");
    w.finder.execution = {false, true};
    w.ctx.visible_to_owner = [&](const auto& p) { return p.location != w.goal; };
    Check(preview.GeneratePath(&output, w.goal, 0, false, &turns) && turns == 1 &&
          output.path.front().GetFlag(1) && !w.cache.path.front().flags, "preview metadata");
    w.cache.ClearPathCache();
    Check(!movement.TestMoveTo(nullptr, 0) && movement.TestMoveTo(w.map.GetPlot(w.middle), 0) == 1
          && w.cache.location == w.middle, "mutable plot overload populates operation cache");
}

void LegalRoutes() {
    LegalWalk w;
    w.List(w.origin).push_back(&w.ally);
    Check(!w.manager.HandlerCanStart(), "overstacked formation cannot skip");
    w.List(w.origin).pop_back();
    w.ctx.friendly_count = UINT32_MAX;
    Check(w.manager.HandlerCanStart(), "live occupancy replaces external Skip Turn count");
    w.List(w.middle).push_back(&w.ally);
    Check(w.manager.Execute(w.move) == Result::continued &&
          w.entered == std::vector{w.middle, w.goal} && w.List(w.middle).size() == 1 &&
          w.List(w.goal).front() == &w.unit && !w.unit.remaining_q8 && w.ops.queue.empty(),
          "cross occupied friendly tile, update occupancy and finish on empty tile");

    LegalWalk blocked;
    blocked.List(blocked.goal).push_back(&blocked.ally);
    Check(blocked.manager.Execute(blocked.move) == Result::continued && blocked.finder.path.abort &&
          blocked.ops.queue.empty() && blocked.stages.empty() && blocked.entered.empty() &&
          blocked.unit.remaining_q8 == 512 && blocked.formation.remaining_q8 == 512 &&
          blocked.List(blocked.origin).front() == &blocked.unit,
          "stacking rejects visible endpoint without displacement or expenditure");

    LegalWalk enemy;
    enemy.List(enemy.goal).push_back(&enemy.other);
    enemy.other.combat = 20;
    enemy.rules.relations.war_types[0] = 0;
    Check(enemy.manager.Execute(enemy.move) == Result::continued && enemy.searches.empty() &&
          enemy.entered.empty() && enemy.ops.location == enemy.origin && enemy.reports.empty(),
          "foreign defender prevents non-attack destination before search");

    LegalWalk detour;
    auto& gate = detour.Tile(detour.middle);
    gate.owner = 0;
    detour.rules.players.at(0).enforces_borders = true;
    MoveExecution m(detour.manager);
    Check(m.TestMoveTo(detour.goal, 0) == 2 && detour.cache.path.size() == 4 &&
          detour.cache.GetPathFirstNode()->GetLocation() != detour.middle,
          "closed foreign border forces three-step route");
    detour.cache.ClearPathCache();
    detour.rules.players.at(detour.ctx.owner).open_borders_from[0] = 1;
    Check(m.TestMoveTo(detour.goal, 0) == 1 && detour.cache.path.size() == 3 &&
          detour.cache.GetPathFirstNode()->GetLocation() == detour.middle,
          "open borders restores direct route");
    gate.impassable = true;
    Check(m.MoveTo(detour.goal, 0) == 0 && detour.cache.path.empty() && detour.reports.empty()
          && detour.unit.remaining_q8 == 512 && detour.entered.empty(),
          "changed intermediate fails placement on cached route before expenditure");

    LegalWalk shore;
    auto& water = shore.Tile(shore.goal);
    water.water = true;
    water.terrain_shallow = true;
    MoveExecution boat(shore.manager);
    Check(!boat.TestMoveTo(shore.goal, 0) && shore.searches.empty(),
          "unavailable embark blocks visible target");
    shore.player.embark_passes = {0};
    shore.unit.can_embark = shore.rules.CanEmbark(shore.unit);
    shore.player.UpdateAttributes(7, shore);
    Check(boat.TestMoveTo(shore.goal, 0) == 2 && shore.cache.path.size() == 3 &&
          shore.cache.GetPathFirstNode()->GetLocation() == shore.middle,
          "unit pass enables two-edge route, embark surcharge pushes arrival to turn two");
}

void AlternativeRoutes() {
    Walk w;
    // Two steps via (5,5) or (5,6). Entering (5,5) would use all movement.
    w.goal = {6, 6};
    w.move = GameCore::Unit::Operations::MoveTo::MakeRequest(w.ctx, w.goal.x, w.goal.y, 0);
    const auto previous_edge = w.world.edge;
    w.world.edge = [&](auto from, auto to) {
        auto edge = previous_edge(from, to);
        if (to == w.middle) {
            edge.to.terrain_cost = 2;
        }
        return edge;
    };
    std::vector<PlotCoord> entered;
    w.world.ordinary.report_move = [&](auto& actor, auto) {
        entered.push_back(actor.operations.location);
    };
    Check(w.manager.Execute(w.move) == Result::continued &&
          entered == std::vector<PlotCoord>{{5, 6}, w.goal} && w.ops.location == w.goal &&
          w.ops.queue.empty() && !w.unit.remaining_q8 && w.searches.size() == 1,
          "competing routes choose cheap first step and reuse computed suffix");

    Walk detour;
    detour.world.validate = [&](const auto&, auto p, auto, auto*, auto, auto) {
        return int(p != detour.middle);
    };
    MoveExecution m(detour.manager);
    Check(m.GeneratePath(detour.goal, 0) && detour.cache.path.size() == 4 &&
          detour.cache.path.front().data2 == 2 &&
          detour.cache.GetPathFirstNode()->GetLocation() != detour.middle,
          "invalid intermediate forces a three-edge detour into next turn");
    detour.finder.execution = {true, true};
    std::int32_t turns = 0;
    Check(!m.GeneratePath(detour.middle, 0, false, &turns) && turns == INT32_MAX &&
          detour.cache.location == detour.middle && detour.cache.path.size() == 4 &&
          detour.cache.path.front().GetLocation() == detour.goal,
          "host refusal still copies the prior working chain under the new cache coordinates");
}

void QueuedMovement() {
    Walk blocked;
    blocked.unit.immobile = true;
    Check(blocked.manager.Execute(blocked.move) == Result::rejected_removed &&
          blocked.ops.queue.empty() && blocked.searches.empty() && blocked.ops.location == blocked.origin &&
          blocked.unit.remaining_q8 == 512 && blocked.aftermath == 2,
          "immobility rejects before pathfinding and still processes message aftermath");
    Walk partial;
    partial.unit.immobile = true;
    partial.unit.remaining_q8 = partial.formation.remaining_q8 = 256;
    Check(partial.manager.Add(partial.move) == Result::rejected_retained &&
          partial.ops.queue.size() == 1 && partial.searches.empty(), "moved unit retains the blocked order");
    partial.unit.immobile = false;
    Check(partial.manager.Activate() == Result::continued && partial.ops.location == partial.middle &&
          partial.ops.queue.size() == 1 && !partial.unit.remaining_q8, "activation rechecks live mobility");

    Walk w;
    Check(w.manager.Execute(w.move) == Result::continued && w.ops.location == w.goal &&
          w.group.location == w.goal && !w.unit.remaining_q8 && !w.formation.remaining_q8 &&
          w.ops.queue.empty() && w.cache.path.empty() && !w.group.evaluating &&
          w.unit.activity == awake && !w.ops.timer && w.searches.size() == 1 &&
          w.events.at(2).type == Type::movement_completed && w.aftermath == 2,
          "two-step movement completes from queue with one search");
    Walk stopped;
    stopped.unit.remaining_q8 = stopped.formation.remaining_q8 = 256;
    Check(stopped.manager.Execute(stopped.move) == Result::continued &&
          stopped.ops.location == stopped.middle && stopped.ops.queue.size() == 1 &&
          stopped.cache.path.size() == 2 && stopped.unit.activity == operation &&
          stopped.events.back().type == Type::segment_ended,
          "exhaustion preserves queued operation for the next turn");
    Walk invalid;
    invalid.blocked = true;
    Check(invalid.manager.Execute(invalid.move) == Result::continued &&
          invalid.ops.queue.empty() && invalid.cache.path.empty() && invalid.unit.remaining_q8 == 512 &&
          invalid.ops.location == invalid.origin && invalid.stages.empty(),
          "PathValid rejection reaches queue completion without spending points");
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
        Check(false, "missing movement services were accepted");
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

void HandlerLifetimes() {
    // Virtual complete destruction leaves caller-owned storage reusable.
    using GameCore::Unit::Operations::MoveTo;
    using GameCore::Unit::Operations::SkipTurn;
    using GameCore::Unit::Operations::BaseHandler;
    alignas(MoveTo) alignas(SkipTurn) unsigned char storage[std::max(sizeof(MoveTo), sizeof(SkipTurn))];
    BaseHandler* handler = new (storage) MoveTo;
    Check(handler->GetHash() == MoveTo::GetOperationHash(), "first handler");
    handler->~BaseHandler();
    handler = new (storage) SkipTurn;
    Check(handler->GetHash() == SkipTurn::GetOperationHash(), "reuse after complete destruction");
    handler->~BaseHandler();

    std::unique_ptr<BaseHandler> owned = std::make_unique<MoveTo>();
    owned = std::make_unique<SkipTurn>();
    Check(owned->GetHash() == SkipTurn::GetOperationHash(), "replace through deleting slot");

    BaseHandler default_handler;
    Check(default_handler.GetHash() == 0 && default_handler.GetType() == -1, "default BaseHandler");

    using GameCore::Unit::Operations::Node;
    struct TestParams final : Parameters {
        bool Read(const Simulation::UnitOperations::Arguments&) override { return true; }
    };
    auto params = std::make_shared<TestParams>();
    Node node({4, 7, params, 0x12}, 9, awake, 3);
    Check(params.use_count() == 2, "Node holds shared parameters");
    {
        Node copied(node);
        Check(params.use_count() == 3 && copied == node, "Node copy construction");
        Node assigned;
        assigned = copied;
        Check(params.use_count() == 4 && assigned == node, "Node copy assignment");
        Node moved(std::move(copied));
        Check(params.use_count() == 4 && moved == node && !copied.parameters, "Node move construction");
        Node move_assigned;
        move_assigned = std::move(assigned);
        Check(params.use_count() == 4 && move_assigned == node && !assigned.parameters, "Node move assignment");
    }
    Check(params.use_count() == 2, "Node RAII teardown releases shared parameters");
}

}  // namespace

void queue_state() {
    namespace orders = GameCore::Unit::Operations;
    orders::PreOperationState state;
    Check(std::bit_cast<std::array<int, 2>>(state) == std::array{-1, -1}, "no previous activity or automation");
    orders::OperationQueue source, destination;
    Check(source.IsEmpty() && !destination.Front(), "initially empty operation queues");
    Fixture f;
    destination.PushBack(orders::Node(f.move));
    std::weak_ptr<Simulation::SkipTurn::Parameters> old = f.move.parameters;
    f.move.parameters.reset();
    for (int i = 0; i < 6; ++i) source.PushBack(orders::Node(f.skip, i));
    Check(&(destination = std::move(source)) == &destination && destination.GetSize() == 6 &&
          destination.Front()->push_turn == 0 && destination.GetAt(5)->push_turn == 5 && old.expired(),
          "move preserves queue order and releases replaced parameters");

    Simulation::Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::UnitOperationCollection&>(
        definitions.context.m_pkDefinitions->GetUnitOperationDefinitions());
    auto row = std::make_unique<GameCore::Definition::UnitOperation>();
    row->operation_type = "UNITOPERATION_SKIP_TURN";
    rows.push_back(std::move(row));
    Check(f.manager.GetHandlerName(GameCore::UnitOperationTypes(0)) == rows.At(0)->GetTypeName() &&
          !*f.manager.GetHandlerName(GameCore::UnitOperationTypes(1)), "live name and missing definition");
}

int main() {
    queue_state();
    try {
        HandlerLifetimes();
        Legality();
        ManagerGates();
        Replacement();
        ImmediateAndBusy();
        FailedActivation();
        HandlerContracts();
        MessageDelivery();
        StateChanges();
        QueueSlots();
        QueueEdits();
        AddModes();
        OtherHandlers();
        MoveHandler();
        Automation();
        Timers();
        FormationCompletion();
        Continuation();
        ActivationLoop();
        ResultNodes();
        SearchCache();
        PlacementAndChildren();
        StepExecution();
        SplitFormation();
        EntryCaptures();
        MoveUpdate();
        PreviewRoutes();
        ShorePlacement();
        ControlledStep();
        LegalRoutes();
        AlternativeRoutes();
        QueuedMovement();
        Limits();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

// XP2 test 0x2d28b30 UnitOperation::DebugPrintBody

// XP2 test 0x2d96840 BaseHandler::GetOperationConfirmationText
// XP2 test 0x2d96860 BaseHandler::GetOperationDetailText

// XP2 test 0x2da2d40 Manager::GetOperationConfirmationText
// XP2 test 0x2da2da0 Manager::GetOperationDetailText

// XP2 test 0x2da6a40 Node::toString
