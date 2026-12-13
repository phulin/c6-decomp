#include "c6/messages.hpp"
#include "c6/unit_commands.hpp"

#include "c6/formation_commands.hpp"
#include "c6/starting_grants.hpp"
#include "c6/unit_lifetime.hpp"

#include <array>
#include <sstream>

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::unit_commands;
namespace ops = c6::skip_turn;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Probe : BaseHandler {
    using BaseHandler::BaseHandler;
    std::function<void()> destroyed{};
    std::vector<int> calls{};
    bool accept = false;
    ~Probe() override { if (destroyed) destroyed(); }
    bool CanStart(const Actor&, const Command& cmd, bool preview, Values* out) override {
        check(cmd.runtime_id == runtime_id, "wrong handler");
        calls.push_back(preview ? 1 : 2);
        if (out) {
            check(out->scalars.empty(), "fresh results");
            out->scalars[hash] = cmd.flags;
        }
        return accept;
    }
    bool GetResults(const Actor&, const Command&, bool preview, Values* out) override {
        calls.push_back(preview ? 3 : 4);
        if (out) out->scalars[hash] = 9;
        return true;
    }
    void Start(Actor&, const Command&) override { calls.push_back(5); }
};

void registration() {
    Command cmd;
    Request request;
    check(cmd.runtime_id == -1 && !cmd.parameters && !cmd.flags &&
          request.runtime_id == -1 && !request.from_user, "empty command and request");
    Manager m;
    const Manager& registry = m;
    check(!m.GetHandler(0) && !registry.GetHandler(-1) && !m.GetHandlerFromHash(42) &&
        !registry.GetHandlerFromHash(42) && m.GetHandlerIDFromHash(42) == -1, "empty lookups");
    std::vector<int> removals;
    auto p = std::make_unique<Probe>(42);
    p->Register(99);
    check(p->runtime_id == 99 && p->GetHash() == 42, "handler state");
    p->destroyed = [&] { removals.push_back(1); };
    m.Register(std::move(p));
    auto second = std::make_unique<Probe>(0xffffffff);
    second->destroyed = [&] { removals.push_back(2); };
    m.Register(std::move(second));
    auto third = std::make_unique<Probe>(42);
    third->destroyed = [&] { removals.push_back(3); };
    const auto* current = third.get();
    m.Register(std::move(third));
    check(removals == std::vector{1} && current->runtime_id == 0 &&
        registry.GetHandlerFromHash(42) == current && registry.GetHandler(0) == current &&
        m.GetHandler(1) == m.GetHandlerFromHash(UINT32_MAX) && m.GetHandlerIDFromHash(UINT32_MAX) == 1 &&
        !m.GetHandler(-2) && !registry.GetHandler(2), "stable slot on replacement");
    m.UnregisterCommands();
    check(removals == std::vector{1, 3, 2} && !m.GetHandler(0) &&
        !m.GetHandlerFromHash(42), "ordered release and both indexes cleared");
    std::vector<Hash> expansion;
    m.factory = [&](Hash h, bool xp2) -> std::unique_ptr<BaseHandler> {
        if (xp2) {
            expansion.push_back(h);
            return std::make_unique<Probe>(h);
        }
        return nullptr;
    };
    m.RegisterCommands();
    check(expansion == std::vector<Hash>{0xdc60e164, 0xb8e60f7f, 0xad2ecad4, 0x5ea751e8} &&
        dynamic_cast<Probe*>(m.GetHandler(9)) && dynamic_cast<Probe*>(m.GetHandler(6)) &&
        dynamic_cast<Probe*>(m.GetHandler(10)) && dynamic_cast<Probe*>(m.GetHandler(39)) &&
        !dynamic_cast<Probe*>(m.GetHandler(15)), "expansion replacement order");
    m.RegisterXP2Upgrade();
    check(expansion.back() == upgrade && dynamic_cast<Probe*>(m.GetHandler(15)) &&
        m.GetHandlerIDFromHash(upgrade) == 15, "late upgrade replacement");
    m.Register(std::make_unique<Probe>(42));
    m.Initialize();
    constexpr Hash expected[]{
        0x0bf458e5, 0x1fc9af6d, 0x73cd1698, 0xc9903c80, 0xfcfe4c4d,
        0x165502d8, 0xb8e60f7f, 0x1d13421d, 0xae2337d1, 0xdc60e164,
        0xad2ecad4, 0x666d2d87, 0x0f423544, 0xb4edd43f, 0x2a50a9d8,
        0xd34b69c0, 0x9ff82652, 0x4d75cf01, 0xfd1bd244, 0x19d6e65c,
        0xa46efbb1, 0xa3acd12f, 0xbd267d77, 0xe6a84cbe, 0xcc3352ac,
        0x55fbb654, 0x5fb835b2, 0x9b988476, 0x5ea3895f, 0x2b5d4664,
        0xdfda903b, 0x25eb8706, 0xad4cd51e, 0xa366b090, 0xba044881,
        0xb3ec17d3, 0xd854f833, 0x940a6c81, 0xb45e3413, 0x5ea751e8};
    for (int i = 0; i < 40; ++i) {
        const auto* h = m.GetHandler(i);
        check(h && h->GetHash() == expected[i] && h->runtime_id == i &&
            registry.GetHandlerFromHash(expected[i]) == h, "XP2 runtime slot");
    }
    check(!registry.GetHandler(40) && !m.GetHandlerFromHash(42) &&
        !dynamic_cast<Probe*>(m.GetHandler(15)), "reinitialize");
    m.Uninitialize();
    check(!m.GetHandler(0) && m.GetHandlerIDFromHash(promote) == -1, "uninitialize");
}

struct Fixture : ops::Effects, movement::Reporter, combat::HealthEffects {
    initialization::StartingUnit unit{0, 21, 131073};
    movement::Player player{};
    movement::Unit& mover = player.units[unit.id];
    ops::Context context{0, unit.id, 0, -1, 1, 8, 10, true, true, true, false,
                         false, true, true, 1, 1};
    ops::PathCache cache;
    ops::FormationState group{player.formations[unit.id], {1, 2}, {}};
    ops::MoveServices moves{player, *this};
    ops::Manager operations{mover, unit.operations, &cache, context, *this, &group, &moves};
    Actor actor{operations, unit};
    Manager manager;
    std::vector<ops::Event> events{};
    std::vector<Hash> order{};
    Fixture() {
        unit.operations.location = group.location;
        mover.remaining_q8 = group.formation.remaining_q8 = 512;
        mover.base_moves = 2;
        mover.formation = unit.id;
        mover.combat = 20;
        mover.activity = ops::awake;
        group.formation.members = {unit.id};
        manager.Initialize();
    }
    void Send(int owner, movement::Id id, ops::Event event) override {
        check(owner == unit.owner && id == unit.id, "command actor");
        events.push_back(event);
        order.push_back(static_cast<Hash>(event.type));
    }
    void Send(movement::Event event) override { order.push_back(static_cast<Hash>(event.type)); }
    std::optional<bool> CanStartOperation(int, int, int) override { throw std::logic_error("script"); }
    void ProcessPending() override { throw std::logic_error("process pending"); }
    int blocking_updates = 0;
    void UpdateEndTurnBlockingState(int player) override {
        check(player == unit.owner, "update owner's blocking state");
        ++blocking_updates;
    }
    void Kill(combat::MeleeUnit&, bool, int) override { throw std::logic_error("kill"); }
    void DamageChanged(const combat::MeleeUnit&, int, int, int) override { order.push_back(1); }
    void ClearOperations(combat::MeleeUnit&) override { operations.Clear(); }
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void UnitHealed(const combat::MeleeUnit&, int, int) override { throw std::logic_error("heal"); }

    Probe& add(Hash h) {
        auto p = std::make_unique<Probe>(h);
        auto& result = *p;
        manager.Register(std::move(p));
        return result;
    }
};

struct Locked : ops::BaseHandler {
    Locked() : BaseHandler(77) {}
    bool CanBeInterrupted() const override { return false; }
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override {
        return false;
    }
};

void command_messages() {
    Fixture f;
    auto& probe = f.add(42);
    const auto id = f.unit.id;
    bool present = true, cached = false, live = false;
    std::vector<UnitCommand> sent;
    std::string calls;
    Cache cache{f.manager,
        [&](Int owner, movement::Id unit) -> Actor* {
            calls += 'f';
            return owner == 0 && present && unit == id ? &f.actor : nullptr;
        },
        [&](Int) { calls += 'c'; return cached; },
        [&](Int) { calls += 'l'; return live; },
        [&](const UnitCommand& msg) { calls += 'b'; sent.push_back(msg); },
        [&](bool acquire) { calls += acquire ? '+' : '-'; }};
    UnitCommands api{cache};
    auto message = UnitCommand::CreateMessage();
    check(message->GetUnreadiesTurn() && message->type == 0x493830af &&
          message->name == UnitCommand::GetInstanceName() && message->name == "UnitCommand" &&
          message->owner == -1 && message->unit == UINT32_MAX, "empty unit command");
    message->Execute(cache);
    Request request;
    check(f.manager.MakeRequest(promote, {{{0xc8b78a39, 7}, {0xc65a8ea6, 3}}}, request),
          "promotion message arguments");
    request.from_user = true;
    message->Init(0, id, request);
    check(message->request.parameters == request.parameters && message->request.flags == 3 &&
          message->request.from_user && message->unit == id, "request retains shared parameters and source");
    Command copy, moved;
    copy = request;
    moved = std::move(copy);
    Request transferred;
    transferred = std::move(request);
    check(!copy.parameters && !request.parameters && moved.parameters == message->request.parameters &&
          transferred.parameters == moved.parameters && transferred.from_user &&
          transferred.runtime_id == moved.runtime_id && moved.flags == 3, "command and request assignment");
    Values out;
    check(!api.CanStart(-1, id, 42, {}, false, nullptr) &&
          !cache.GetCommandResults(64, id, 42, {}, false, nullptr), "outside player slots");
    api.Request(64, id, 42, {});
    cache.RequestCommandImmediate(-1, id, 42, {});
    check(calls.empty(), "invalid owner short circuits");
    check(!api.CanStart(0, id + 1, 42, {}, false, nullptr) &&
          !api.CanStart(0, id, 0, {}, false, nullptr) && calls == "+f-+f-", "balanced lock on lookup failure");
    calls.clear();
    probe.accept = true;
    check(api.CanStart(0, id, 42, {{{0xc65a8ea6, 17}}}, true, &out) && out.scalars.at(42) == 17 &&
          cache.GetCommandResults(0, id, 42, {}, false, &out) && out.scalars.at(42) == 9 &&
          calls == "+f-f" && probe.calls == std::vector{1, 4}, "separate queries and preview");
    probe.calls.clear();
    calls.clear();
    api.Request(0, id, 42, {});
    cache.RequestCommandImmediate(0, id, 42, {});
    check(sent.empty() && calls == "cl", "turn gates before resolution");
    live = true;
    cache.RequestCommandImmediate(0, id, 42, {});
    check(calls == "cllf" && probe.calls == std::vector{2, 5} && !f.blocking_updates, "immediate dispatch");
    calls.clear();
    probe.calls.clear();
    live = false;
    cached = true;
    present = false;
    api.Request(0, id, 42, {});
    check(sent.size() == 1 && calls == "cb", "broadcast precedes actor lookup");
    sent.front().Execute(cache);
    check(calls == "cbf" && probe.calls.empty() && !f.blocking_updates, "missing unit at delivery");
    present = true;
    probe.accept = false;
    sent.front().Execute(cache);
    check(probe.calls == std::vector{2} && !f.blocking_updates, "revalidate at delivery");
    probe.accept = true;
    sent.front().Execute(cache);
    check(probe.calls == std::vector{2, 2, 5} && f.blocking_updates == 1, "only accepted messages refresh blockers");
}

void dispatch() {
    Fixture f;
    auto& m = f.manager;
    auto& a = f.actor;
    auto& p = f.add(42);
    Request r;
    r.runtime_id = p.runtime_id;
    r.flags = 7;
    Values v;
    check(!m.CanStart(a, r, false, &v) && v.scalars.at(42) == 7 &&
          m.GetResults(a, r, false, &v) && v.scalars.at(42) == 9, "distinct queries");
    m.Execute(a, r);
    m.Start(a, r);
    p.accept = true;
    m.Execute(a, r);
    check(p.calls == std::vector{2,4,2,5,2,5}, "direct start bypass, rejected and accepted execute");
    p.calls.clear();
    auto blocked = [&](bool preview = false) {
        check(!m.CanStart(a, r, preview, &v) && !m.GetResults(a, r, preview, &v) &&
              p.calls.empty() && v.scalars.at(42) == 9, "rejected before handler");
    };
    f.context.tactical_commands = false;
    blocked();
    f.context.tactical_commands = true;
    f.context.turn_active = false;
    f.context.automation_player = f.unit.owner;
    blocked();
    f.context.turn_active = true;
    f.context.paused = true;
    blocked();
    f.context.turn_active = f.context.tactical_commands = false;
    check(m.CanStart(a, r, true) && m.GetResults(a, r, true) && p.calls == std::vector{1,3},
          "preview bypasses all turn gates");
    p.calls.clear();
    f.unit.health.damage = 100;
    blocked(true);
    f.unit.health.damage = 0;
    f.unit.operations.delayed_death = true;
    blocked(true);
    f.unit.operations.delayed_death = false;
    Locked locked;
    f.context.handlers.emplace(r.runtime_id, &locked);
    f.unit.operations.queue.emplace_back(r.runtime_id, 1, ops::awake, -1);
    blocked(true); // Same index in different registries still asks to interrupt with -1.
    f.unit.operations.queue.clear();
    f.context.turn_active = f.context.tactical_commands = true;
    f.context.player_human = false;
    f.unit.operations.timer = 10;
    check(m.CanStart(a, r) && m.GetResults(a, r), "AI ignores pause, timer alone allowed");
    p.calls.clear();
    Processor turns;
    a.turns = &turns;
    turns.phase = 0;
    blocked();
    turns.players[0].active = true;
    turns.phases[0].segment->tactical = false;
    blocked();
    turns.phases[0].segment->tactical = true;
    turns.players[0].human = true;
    blocked();
    f.context.paused = false;
    check(m.CanStart(a, r), "live processor");
    m.Start(a, Request{});
    check(p.calls == std::vector{2}, "unknown start has no effect");
    bool failed = false;
    try { m.MakeRequest(0x73cd1698, {}, r); } catch (const std::logic_error&) { failed = true; }
    check(failed, "unbound registration is explicit");
}

void cycling() {
    Fixture f;
    auto& m = f.manager;
    check(!m.HoldCycling(f.actor), "missing definitions");
    auto& first = f.add(100);
    auto& next = f.add(101);
    auto& last = f.add(90);
    next.accept = last.accept = true;
    m.hold_cycling = {{upgrade, false}, {100, true}, {101, true}, {90, true}};
    Map map{5, 5, false, false};
    f.context.map = &map;
    f.context.adjacent_cost = [](const auto&) { return std::nullopt; };
    f.context.command_holds_cycling = [&] { return m.HoldCycling(f.actor); };
    check(!f.operations.CanCyclePast() && first.calls == std::vector{2} &&
        next.calls == std::vector{2} && last.calls.empty(), "registration order, stop on first success");
    f.context.turn_active = false;
    check(!m.HoldCycling(f.actor) && first.calls.size() == 1, "cycling uses normal turn gate");
    f.context.turn_active = true;
    next.accept = last.accept = false;
    check(!m.HoldCycling(f.actor) && last.calls == std::vector{2}, "all failed");
}

void queue_commands() {
    Fixture f;
    auto& a = f.actor;
    Wake w;
    Cancel c;
    auto r = Cancel::MakeRequest(f.manager);
    check(r.runtime_id == 1 && !r.parameters && c.GetHash() == cancel && w.GetHash() == wake,
          "command identities");
    check(!w.MakeParameters() && !c.GetResults(a, r, false, nullptr), "base defaults");
    w.BaseHandler::Start(a, r);
    check(f.events == std::vector<ops::Event>{{command_started, wake}}, "base report");
    f.context.local_player = 2;
    c.BaseHandler::Start(a, r);
    check(f.events.size() == 1, "other owner");
    check(!c.CanStart(a, r, false, nullptr) && !w.CanStart(a, r, false, nullptr), "idle");
    f.unit.operations.queue.emplace_back(8, 1, ops::awake, -1);
    f.unit.operations.automation = 0;
    f.mover.activity = ops::hold;
    check(!c.CanStart(a, r, true, nullptr) && !w.CanStart(a, r, true, nullptr), "automated");
    f.unit.operations.automation = -1;
    f.unit.operations.timer = 1;
    check(c.CanStart(a, r, false, nullptr), "pending");
    c.Start(a, r);
    check(f.unit.operations.queue.empty() && !f.unit.operations.timer &&
          f.events.back().type == ops::EventType::emptied && f.mover.activity == ops::hold,
          "cancel clears without wake or remote report");
    f.context.local_player = 0;
    f.mover.activity = ops::intercept;
    check(!w.CanStart(a, r, false, nullptr), "intercept");
    f.mover.activity = ops::sleep;
    a.escaping_spy = true;
    check(!w.CanStart(a, r, false, nullptr), "escaping");
    a.escaping_spy = false;
    check(w.CanStart(a, r, false, nullptr), "sleeping");
    f.unit.operations.queue.emplace_back(8, 1, ops::sleep, -1);
    w.Start(a, r);
    check(f.unit.operations.queue.empty() && f.mover.activity == ops::awake &&
          f.events.back() == ops::Event{command_started, wake}, "clear before wake report");
    f.mover.activity = ops::hold;
    check(f.manager.MakeRequest(wake, {}, r), "wake request");
    f.manager.Execute(a, r);
    check(f.mover.activity == ops::awake && f.events.back().subtype == wake, "wake with empty queue");
}

void priority_requests() {
    Manager manager;
    check(PriorityTarget::MakeRequest(manager).runtime_id == -1, "missing priority registration");
    PriorityTarget handler(nullptr);
    check(handler.GetHash() == 0x940a6c81 && PriorityTarget::Create(nullptr)->GetHash() == priority_target,
          "priority constructor and factory");
    PriorityTarget::Register(manager);
    check(dynamic_cast<PriorityTarget*>(manager.GetHandler(0)), "direct priority registration");
    manager.Initialize();
    auto request = PriorityTarget::MakeRequest(manager);
    check(request.runtime_id == 37 && !PriorityTarget::GetParameters(request.parameters) &&
          dynamic_cast<PriorityTarget*>(manager.GetHandler(37)), "typed priority request only sets slot");
    request.parameters = handler.MakeParameters();
    auto* params = PriorityTarget::GetParameters(request.parameters);
    check(params && params == request.parameters.get() && !params->target.IsValid() && !params->modifiers,
          "fresh priority location");
    check(manager.MakeRequest(priority_target, {{{0x97b20a17, 16}}}, request) &&
          PriorityTarget::GetParameters(request.parameters)->modifiers == 16,
          "priority location factory works without combat bindings");
}

void requests() {
    Manager m;
    m.Initialize();
    Request r;
    Promote p;
    Promote::ClassParameters params;
    check(!params.modifiers && !params.promotion && params.Read({}), "zero initialized");
    Values v{{{0xc65a8ea6,-7}, {0x97b20a17,13}, {0xc8b78a39,8}}};
    check(params.Read(v) && params.promotion == 8 && params.Read({}) && params.promotion == 8,
          "only read the present promotion");
    check(p.GetHash() == promote && Promote::GetCommandType(m) == 13 &&
          dynamic_cast<Promote::ClassParameters*>(p.MakeParameters().get()), "promote identity");
    r.from_user = true;
    check(p.MakeRequest(v, r) && r.runtime_id == -1 && r.flags == -7 &&
          r.parameters->modifiers == 13 && r.from_user, "base request leaves ID and request flag");
    auto old = r.parameters;
    check(!m.MakeRequest(0, {}, r) && r.runtime_id == -1 && r.parameters == old &&
          !m.MakeParameters(r) && r.parameters == old, "missing hash preserves parameters");
    r.runtime_id = 99;
    check(!m.MakeParameters(r) && r.parameters == old, "missing index");
    check(m.MakeRequest(promote, v, r) && r.runtime_id == 13 && old != r.parameters &&
          dynamic_cast<Promote::ClassParameters&>(*r.parameters).promotion == 8,
          "manager delegates to parameter reader");
    check(m.MakeParameters(r) && !r.parameters->modifiers && r.flags == -7,
          "parameter allocation resets modifiers only");
    check(Promote::MakeRequests(m, -1, r) && r.runtime_id == 13 && r.flags == -7 &&
          dynamic_cast<Promote::ClassParameters&>(*r.parameters).promotion == -1,
          "direct request stores sentinel");
    check(m.MakeRequest(wake, {}, r) && !r.parameters && r.flags == -7 &&
          m.MakeParameters(r) && !r.parameters, "missing flags and no parameter object");
}

struct PromotionFixture : Fixture {
    Random rng;
    PromotionUnitType types[22]{};
    PromotionType defs[10]{};
    PlayerPromotions player_xp{rng, 5, types, defs};
    TurnUnit view{mover, unit.health, unit.operations};
    UnitStartActor start{view, operations};
    UnitExperience xp{unit, unit.health, player_xp, start.can_promote, start.notify_needed};
    Promotions state{xp, *this, 50};
    PromoteUnit notice{};
    PromotionFixture() {
        actor.promotions = &state;
        types[21] = {3, 0};
        defs[7] = {3};
        defs[8] = {3, {7}};
        defs[9] = {3};
        state.find_notification = [&](int owner) {
            check(owner == 0, "notification owner");
            return &notice;
        };
        unit.health.damage = 25;
        xp.SetLevelAndExperience(1, 15);
    }
};

void promotion_queries() {
    PromotionFixture f;
    Promote p;
    Request r;
    Values results;
    auto& a = f.actor;
    check(!p.CanStart(a, r, false, nullptr) && !p.GetResults(a, r, true, nullptr),
          "without output map a choice is required");
    Promote::MakeRequests(f.manager, -1, r);
    check(!p.CanStart(a, r, true, nullptr) && !p.GetResults(a, r, false, nullptr) &&
        p.CanStart(a, r, true, &results) && results.arrays.at(0x315247e7) == std::vector{7,9},
        "result map ignores requested promotion and preserves collection order");
    Promote::MakeRequests(f.manager, 8, r);
    check(!p.CanStart(a, r, false, nullptr), "missing prerequisite");
    Promote::MakeRequests(f.manager, 7, r);
    check(p.CanStart(a, r, false, nullptr) && p.GetResults(a, r, false, nullptr), "available");
    f.unit.operations.queue.emplace_back(8, 1, ops::awake, -1);
    check(!p.CanStart(a, r, true, nullptr) && p.GetResults(a, r, false, nullptr), "pending queue");
    f.unit.operations.queue.clear();
    f.mover.remaining_q8 = 0;
    check(!p.CanStart(a, r, true, nullptr) && p.GetResults(a, r, true, nullptr), "no moves");
    f.mover.remaining_q8 = 512;
    f.start.can_promote = false;
    check(!p.CanStart(a, r, false, &results) && p.GetResults(a, r, false, &results), "no threshold");
    f.types[21].promotion_class = 999;
    check(!p.GetResults(a, r, false, &results) && results.arrays.at(0x315247e7).empty(), "empty list");
}

std::string words(std::initializer_list<Hash> values) {
    std::string out;
    for (const auto value : values)
        for (unsigned shift = 0; shift < 32; shift += 8)
            out += static_cast<char>(value >> shift);
    return out;
}

void parameter_dispatch() {
    struct Payload final : Parameters {
        Hash value = 0;
        bool Read(const Values&) override { return true; }
        void WritePayload(std::ostream& out, const Codec&) const override {
            message_stream::Write(out, value);
        }
        void ReadPayload(std::istream& in, const Codec&) override {
            message_stream::Read(in, value);
        }
    };
    struct Handler final : Probe {
        using Probe::Probe;
        std::shared_ptr<Parameters> MakeParameters() const override { return std::make_shared<Payload>(); }
    };
    Manager manager;
    manager.Register(std::make_unique<Handler>(0x5555));
    Codec codec{manager};
    Request order;
    order.runtime_id = 0;
    order.flags = -7;
    order.from_user = true;
    auto payload = std::make_shared<Payload>();
    payload->value = 0xaa005566;
    order.parameters = payload;
    std::stringstream stream;
    check(&codec.WriteRequest(stream, order) == &stream &&
          stream.str() == words({0, 0xfffffff9, 0xaa005566}), "virtual payload write after header");
    Request decoded;
    check(&codec.ReadRequest(stream, decoded) == &stream && decoded.runtime_id == 0 && decoded.flags == -7 &&
          !decoded.from_user && decoded.parameters != payload &&
          dynamic_cast<Payload&>(*decoded.parameters).value == payload->value, "registry creates typed reader");
    auto previous = decoded.parameters;
    decoded.from_user = true;
    std::istringstream unknown(words({99, 8, 0xeeee, 0x5555}));
    codec.ReadRequest(unknown, decoded);
    check(unknown.tellg() == 12 && decoded.parameters == previous && decoded.from_user &&
          decoded.runtime_id == 99 && decoded.flags == 8 &&
          dynamic_cast<Payload&>(*previous).value == 0xeeee, "missing handler still reads retained payload");
    Request empty;
    std::istringstream absent(words({UINT32_MAX, 5, 123}));
    codec.ReadRequest(absent, empty);
    check(absent.tellg() == 8 && !empty.parameters && empty.flags == 5, "empty request skips virtual read");
}

void streams() {
    Fixture f;
    const Hash battlecry = initialization::MakeHash("PROMOTION_BATTLECRY");
    const Hash rows[]{0x12345678, battlecry}, swapped[]{battlecry, 0x12345678};
    Codec codec{f.manager, rows}, reverse{f.manager, swapped};
    check(codec.HashToIndex(1) == 1 && codec.HashToIndex(battlecry) == 1 &&
          codec.HashToIndex(0x22222222) == -1 && codec.HashToIndex(UINT32_MAX) == -1 &&
          codec.IndexToHash(0) == rows[0] && codec.IndexToHash(Int(battlecry)) == battlecry &&
          codec.IndexToHash(-1) == UINT32_MAX && codec.IndexToHash(20) == UINT32_MAX,
          "promotion references accept indices and known hashes");
    Request order;
    Promote::MakeRequests(f.manager, 1, order);
    order.flags = -2;
    order.from_user = true;
    order.parameters->modifiers = 4;
    UnitCommand sent, received;
    sent.Init(3, 65537, order);
    std::stringstream bytes;
    codec.PutInBufferBody(bytes, sent);
    check(bytes.str() == words({0x10003, 65537, 13, 0xfffffffe, 1, 4, battlecry}), "promotion body");
    reverse.SetFromBufferBody(bytes, received);
    const auto& r = received.request;
    check(received.owner == 3 && received.component_type == 1 && received.unit == 65537 &&
          r.runtime_id == 13 && r.flags == -2 && !r.from_user && r.parameters->modifiers == 4 &&
          dynamic_cast<Promote::ClassParameters&>(*r.parameters).promotion == 0,
          "receiver resolves promotion by hash");
    std::ostringstream relayed;
    reverse.PutInBufferBody(relayed, received);
    check(relayed.str() == bytes.str(), "promotion remapping preserves bytes");
    std::istringstream truncated(bytes.str().substr(0, 27));
    bool rejected = false;
    try { codec.SetFromBufferBody(truncated, received); }
    catch (const std::runtime_error&) { rejected = true; }
    check(rejected, "incomplete promotion word");

    Request decoded;
    std::stringstream requests;
    check(Upgrade::MakeRequests(f.manager, {19, 11}, order), "location request");
    order.parameters->modifiers = 7;
    codec.WriteRequest(requests, order);
    check(requests.str() == words({15, 0xfffffffe, 1, 19, 11, 7}), "location layout");
    codec.ReadRequest(requests, decoded);
    check(Upgrade::EditParameters(decoded.parameters).target == PlotCoord{19, 11} &&
          decoded.parameters->modifiers == 7 && decoded.flags == -2, "location decode");

    struct Escort final : Probe {
        using Probe::Probe;
        std::shared_ptr<Parameters> MakeParameters() const override {
            return std::make_shared<formation_commands::SingleUnit>();
        }
    };
    f.manager.Register(std::make_unique<Escort>(formation_commands::enter));
    order.runtime_id = 3;
    check(f.manager.MakeParameters(order), "escort factory");
    auto& escort = dynamic_cast<formation_commands::SingleUnit&>(*order.parameters);
    escort.target = {-1, 1, 0x80010002};
    escort.modifiers = -1;
    std::stringstream units;
    codec.WriteRequest(units, order);
    check(units.str() == words({3, 0xfffffffe, 1, 0x1ffff, 0x80010002, UINT32_MAX}), "unit layout");
    codec.ReadRequest(units, decoded);
    check(dynamic_cast<formation_commands::SingleUnit&>(*decoded.parameters).target == escort.target &&
          decoded.parameters->modifiers == -1, "signed owner and modifiers");
    std::stringstream empty;
    order.runtime_id = 1;
    check(f.manager.MakeParameters(order) && !order.parameters, "cancel has no payload");
    codec.WriteRequest(empty, order);
    codec.ReadRequest(empty, decoded);
    check(empty.str() == words({1, 0xfffffffe}) && !decoded.parameters &&
          decoded.runtime_id == 1 && decoded.flags == -2, "cancel clears prior payload");
}

void battlecry() {
    // linux-small-unit-promotion, phase 4 before-start and phase 5 duplicate probe.
    PromotionFixture f;
    f.context.local_player = 1;
    f.rng.seed = 0xb3d48262;
    f.rng.calls = 601;
    f.rng.resets = 0;
    f.rng.sync = 1;
    Request r;
    auto& xp = f.xp;
    check(Promote::MakeRequests(f.manager, 7, r) && f.manager.CanStart(f.actor, r) &&
          xp.GetLevel() == 1 && xp.GetExperiencePoints() == 15 && xp.GetExperienceForNextLevel() == 15 &&
          f.start.CanPromote() && f.start.notify_needed && xp.at_threshold && !xp.HasPromotion(7) &&
          f.unit.health.damage == 25 && f.mover.CanMove(), "before Battlecry");

    // Additional synthetic subscriber and notification checks.
    const auto component = unit_lifetime::GetComponentID(f.unit);
    const NotificationTarget other{0, 1, 3};
    f.notice.AddPromotableUnit(component);
    f.notice.AddPromotableUnit(other);
    f.notice.SetTarget(component);
    xp.report = [&](Hash h, int value) {
        check(value == (h == 0x661109d9 ? 7 : 2), "promotion and level values");
        f.order.push_back(h);
    };
    f.state.level_changed = [&](int level) {
        check(level == 2 && !xp.can_promote && !xp.notify_needed && xp.at_threshold &&
              f.notice.GetTarget() == other, "notice removed before level signal");
        f.order.push_back(2);
    };
    f.state.promotion_signal = [&](int promotion) {
        check(promotion == 7 && !xp.at_threshold && f.mover.CanMove(), "unlocked before finish");
        f.order.push_back(3);
    };
    std::array<Hash, 8> promotions{};
    promotions[7] = initialization::MakeHash("PROMOTION_BATTLECRY");
    Codec codec{f.manager, promotions};
    UnitCommand sent, received;
    sent.Init(f.unit.owner, f.unit.id, r);
    std::stringstream stream;
    codec.PutInBufferBody(stream, sent);
    codec.SetFromBufferBody(stream, received);
    Cache cache{f.manager, [&](Int owner, movement::Id id) {
        return owner == f.unit.owner && id == f.unit.id ? &f.actor : nullptr;
    }, {}, {}, {}};
    c6::messages::Manager delivery;
    delivery.Initialize();
    delivery.BindUnitCommands(codec, cache);
    delivery.QueueMessage(f.unit.owner, c6::messages::Encode(received, codec));
    delivery.ProcessMessages();
    check(f.blocking_updates == 1, "decoded promotion dispatched once");
    check(!f.manager.CanStart(f.actor, r) && xp.GetLevel() == 2 && xp.GetExperiencePoints() == 15 &&
          xp.GetExperienceForNextLevel() == 45 && !f.start.CanPromote() && !f.start.notify_needed &&
          !xp.at_threshold && xp.HasPromotion(7) && !f.unit.health.damage && !f.mover.CanMove(),
          "after Battlecry and duplicate probe");
    const auto order = f.order;
    f.manager.Execute(f.actor, r);
    check(f.order == order && f.events == std::vector<ops::Event>{{command_started, promote, 7}} &&
          order == std::vector<Hash>{0xfc7db95e, 0x661109d9, 1, 2, 0xa038d885, 3,
                                     0xc50d66d6, 0xe992f3cd, 0xc50d66d6},
          "command report even for remote player, XP and movement effects once");
    check(f.rng.seed == 0xb3d48262 && f.rng.calls == 601 && !f.rng.resets &&
        f.rng.sync == 1 && !f.rng.locks, "archived gameplay RNG unchanged");
}

void stored_promotions() {
    PromotionFixture f;
    auto& s = f.state;
    auto& xp = f.xp;
    xp.no_finish_moves = -1;
    check(!s.GetPromoteNoFinishMoves(), "negative modifier");
    int signal = 0;
    s.promotion_signal = [&](int id) { signal = id; };
    xp.can_promote = false;
    s.Promote(f.actor, 7);
    check(signal == 0 && xp.at_threshold, "not ready returns without unlock");
    xp.can_promote = true;
    s.Promote(f.actor, -1);
    check(signal == -1 && !xp.at_threshold && xp.can_promote, "sentinel unlocks and signals");
    s.Promote(f.actor, 8);
    check(signal == 8 && xp.level == 1 && xp.notify_needed, "invalid choice still signals");
    f.types[21].random_choices = 1;
    f.player_xp.proposed = {{7, f.unit.id}, {9, 10}};
    f.player_xp.selections = {{7, 0}, {9, 0}};
    f.unit.stored_promotions = 1;
    f.mover.combat = 0;
    s.find_notification = [](int) -> PromoteUnit* { throw std::logic_error("AI notification"); };
    AdjustUnitPromoteNoFinishMoves effect;
    check(effect.Initialize({}) && !effect.enabled && effect.SupportsRemove() &&
          effect.Apply(xp) && !s.GetPromoteNoFinishMoves(), "default effect increments to zero");
    check(effect.Initialize(true) && effect.enabled, "resolved no-finish flag");
    xp.promoted = [&](int) {
        check(effect.Apply(xp), "apply during promotion");
        f.context.player_human = false;
    };
    f.rng.seed = 9;
    Request r;
    Promote::MakeRequests(f.manager, 7, r);
    Promote p;
    p.Start(f.actor, r);
    check(signal == 7 && xp.level == 2 && xp.points == 45 && xp.can_promote && xp.notify_needed &&
          !xp.at_threshold && f.unit.stored_promotions == 0 && f.unit.health.damage == 25 &&
          s.GetPromoteNoFinishMoves() && f.mover.CanMove(), "stored level and post-promotion ability");
    check(f.player_xp.selections.front().count == 1 && f.rng.calls == 2 &&
          f.player_xp.proposed == std::vector<ProposedPromotion>{{9,10},{9,f.unit.id}},
          "clear proposals, draw again with new counts");
    check(effect.Remove(xp) && xp.no_finish_moves == 2, "removal passes -1 but setter increments");
    xp.Reset();
    check(!s.GetPromoteNoFinishMoves(), "experience reset reaches command modifier");
}

void external_selection() {
    PromotionFixture f;
    auto& p = f.player_xp;
    f.types[21].random_choices = 1;
    p.selections = {{7, 0}, {8, 0}, {9, 0}};
    GrantUnitTypeUnlimitedPromotionChoices grant;
    grant.Initialize(21);
    grant.Apply(p);
    f.xp.SetLevelAndExperience(1, 15);
    check(p.proposed.size() == 3 && !f.rng.calls && !f.xp.HasPromotion(7),
          "unlimited choices wait for the order, including a gated candidate");
    Request r;
    Values values;
    Promote::MakeRequests(f.manager, 8, r);
    check(!f.manager.CanStart(f.actor, r) && p.proposed.size() == 3 && f.xp.can_promote &&
          f.mover.CanMove() && !f.rng.calls, "unmet prerequisite leaves choices intact");
    Promote handler;
    check(handler.GetResults(f.actor, r, false, &values) &&
          values.arrays.at(0x315247e7) == std::vector{7, 9}, "legal subset in collection order");
    Promote::MakeRequests(f.manager, 9, r);
    check(f.manager.CanStart(f.actor, r), "externally supplied valid promotion");
    handler.Start(f.actor, r);
    check(f.xp.HasPromotion(9) && !f.xp.HasPromotion(7) && f.xp.level == 2 &&
          p.selections[2].count == 1 && p.proposed.empty() && !f.rng.calls,
          "only the requested offer was selected");
}

} // namespace

int main() {
    registration();
    priority_requests();
    command_messages();
    dispatch();
    cycling();
    queue_commands();
    requests();
    promotion_queries();
    parameter_dispatch();
    streams();
    battlecry();
    stored_promotions();
    external_selection();
    std::cout << "unit commands passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Manager
// XP2 test 0x2805fd0
void test_0x2805fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2805fd0";
}
// XP2 test 0x2806470
void test_0x2806470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2806470";
}
// XP2 test 0x2806730
void test_0x2806730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2806730";
}
// XP2 test 0x28068c0
void test_0x28068c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28068c0";
}
// XP2 test 0x28068d0
void test_0x28068d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28068d0";
}
// XP2 test 0x28069e0
void test_0x28069e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28069e0";
}
// XP2 test 0x2806ee0
void test_0x2806ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2806ee0";
}
// XP2 test 0x2807220
void test_0x2807220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807220";
}
// XP2 test 0x28073b0
void test_0x28073b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28073b0";
}
// XP2 test 0x2807680
void test_0x2807680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807680";
}
// XP2 test 0x2807700
void test_0x2807700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807700";
}
// XP2 test 0x2807760
void test_0x2807760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807760";
}
// XP2 test 0x28077d0
void test_0x28077d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28077d0";
}
// XP2 test 0x2807890
void test_0x2807890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807890";
}
// XP2 test 0x2807920
void test_0x2807920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::UnitCommands
// XP2 test 0x2c93e00
void test_0x2c93e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93e00";
}
// XP2 test 0x2c93e20
void test_0x2c93e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93e20";
}
// XP2 test 0x2c93e30
void test_0x2c93e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93e30";
}
// XP2 test 0x2c93e90
void test_0x2c93e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93e90";
}
// XP2 test 0x2c93f10
void test_0x2c93f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93f10";
}
// XP2 test 0x2c93f20
void test_0x2c93f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93f20";
}
// XP2 test 0x2c93de0
void test_0x2c93de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93de0";
}
// XP2 test 0x2c93df0
void test_0x2c93df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c93df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::UnitCommand
// XP2 test 0x2807a00
void test_0x2807a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807a00";
}
// XP2 test 0x2d287e0
void test_0x2d287e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d287e0";
}
// XP2 test 0x2d28770
void test_0x2d28770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d28770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::BaseHandler
// XP2 test 0x2d7d0c0
void test_0x2d7d0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7d0c0";
}
// XP2 test 0x2d7d1c0
void test_0x2d7d1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7d1c0";
}
// XP2 test 0x2d7e940
void test_0x2d7e940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7e940";
}
// XP2 test 0x2d7e880
void test_0x2d7e880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7e880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Cancel
// XP2 test 0x2d7f110
void test_0x2d7f110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7f110";
}
// XP2 test 0x2d7ef70
void test_0x2d7ef70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7ef70";
}
// XP2 test 0x2d7eff0
void test_0x2d7eff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7eff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Command
// XP2 test 0x20216d0
void test_0x20216d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20216d0";
}
// XP2 test 0x2140350
void test_0x2140350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2140350";
}
// XP2 test 0x21403f0
void test_0x21403f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21403f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Manager
// XP2 test 0x2d7bfb0
void test_0x2d7bfb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7bfb0";
}
// XP2 test 0x2d8b3c0
void test_0x2d8b3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b3c0";
}
// XP2 test 0x2d8b3e0
void test_0x2d8b3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b3e0";
}
// XP2 test 0x2d8b400
void test_0x2d8b400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b400";
}
// XP2 test 0x2d8b480
void test_0x2d8b480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b480";
}
// XP2 test 0x2d8b510
void test_0x2d8b510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b510";
}
// XP2 test 0x2d8b570
void test_0x2d8b570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b570";
}
// XP2 test 0x2d8b5d0
void test_0x2d8b5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b5d0";
}
// XP2 test 0x2d8b5e0
void test_0x2d8b5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PriorityTarget
// XP2 test 0x2d8f3e0
void test_0x2d8f3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote
// XP2 test 0x2d90230
void test_0x2d90230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90230";
}
// XP2 test 0x2d8f910
void test_0x2d8f910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8f910";
}
// XP2 test 0x2d8f990
void test_0x2d8f990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8f990";
}
// XP2 test 0x2d90170
void test_0x2d90170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90170";
}
// XP2 test 0x2d900c0
void test_0x2d900c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d900c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote::ClassParameters
// XP2 test 0x2d90210
void test_0x2d90210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Request
// XP2 test 0x2140310
void test_0x2140310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2140310";
}
// XP2 test 0x21403b0
void test_0x21403b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21403b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Upgrade
// XP2 test 0x2d92040
void test_0x2d92040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d92040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Wake
// XP2 test 0x2d921f0
void test_0x2d921f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d921f0";
}
// XP2 test 0x2d92060
void test_0x2d92060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d92060";
}
// XP2 test 0x2d920e0
void test_0x2d920e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d920e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::Upgrade
// XP2 test 0x2d94a70
void test_0x2d94a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d94a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Unit::Commands::Manager
// XP2 test 0x2d7c030
void test_0x2d7c030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7c030";
}
// XP2 test 0x2d7be40
void test_0x2d7be40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7be40";
}
// XP2 test 0x2d7beb0
void test_0x2d7beb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7beb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPromoteNoFinishMoves
// XP2 test 0x2433570
void test_0x2433570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433570";
}
// XP2 test 0x24c5f50
void test_0x24c5f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c5f50";
}
// XP2 test 0x235a840
void test_0x235a840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a840";
}
// XP2 test 0x235a850
void test_0x235a850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235a850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::DisperseClan
// XP2 test 0x2d80110
void test_0x2d80110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d80110";
}
// XP2 test 0x2d80040
void test_0x2d80040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d80040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::RaidClan
// XP2 test 0x2d90c90
void test_0x2d90c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90c90";
}
// XP2 test 0x2d90b00
void test_0x2d90b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90b00";
}
#endif // XP2 scaffold
