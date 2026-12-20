#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/UnitRules.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "SpyEffectFixture.hpp"

#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <array>
#include <sstream>

#include <algorithm>
#include <iostream>
#include <new>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::UnitCommands;
namespace ops = Simulation::SkipTurn;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Probe : GameCore::Unit::Commands::BaseHandler {
    using GameCore::Unit::Commands::BaseHandler::BaseHandler;
    std::function<void()> destroyed{};
    std::vector<int> calls{};
    bool accept = false;
    ~Probe() override { if (destroyed) destroyed(); }
    bool CanStart(const Actor&, const GameCore::Unit::Commands::Command& cmd, bool preview, Values* out) override {
        check(cmd.runtime_id == runtime_id, "wrong handler");
        calls.push_back(preview ? 1 : 2);
        if (out) {
            check(out->scalars.empty(), "fresh results");
            out->scalars[hash] = cmd.flags;
        }
        return accept;
    }
    bool GetResults(const Actor&, const GameCore::Unit::Commands::Command&, bool preview, Values* out) override {
        calls.push_back(preview ? 3 : 4);
        if (out) out->scalars[hash] = 9;
        return true;
    }
    void Start(Actor&, const GameCore::Unit::Commands::Command&) override { calls.push_back(5); }
};

void registration() {
    using Base = GameCore::Unit::Commands::Manager;
    using Expansion = GameCore::XP2::Unit::Commands::Manager;
    std::vector<Hash> destroyed;
    for (bool xp2 : {false, true}) {
        std::unique_ptr<Base> owned;
        if (xp2) owned = Expansion::CreateComponent();
        else owned = Base::CreateComponent();
        check(!owned->GetHandler(0) && !owned->parent && owned->active, "fresh command component");
        owned->Initialize();
        check(owned->GetHandlerIDFromHash(upgrade) == (xp2 ? 15 : -1),
              "virtual registration distinguishes base from XP2");
        for (Hash hash : {42u, 43u}) {
            auto probe = std::make_unique<Probe>(hash);
            probe->destroyed = [&, hash] { destroyed.push_back(hash); };
            owned->Register(std::move(probe));
        }
    }
    check(destroyed == std::vector<Hash>{42, 43, 42, 43}, "virtual destruction releases handlers in order");
    GameCore::Unit::Commands::Command cmd;
    GameCore::Unit::Commands::Request request;
    check(cmd.runtime_id == -1 && !cmd.parameters && !cmd.flags &&
          request.runtime_id == -1 && !request.from_user, "empty command and request");
    GameCore::XP2::Unit::Commands::Manager m;
    const GameCore::XP2::Unit::Commands::Manager& registry = m;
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
    m.Reset();
    check(registry.GetHandlerFromHash(42) == current && registry.GetHandlerIDFromHash(UINT32_MAX) == 1 &&
          removals == std::vector{1}, "reset preserves command handlers and IDs");
    m.UnregisterCommands();
    check(removals == std::vector{1, 3, 2} && !m.GetHandler(0) &&
        !m.GetHandlerFromHash(42), "ordered release and both indexes cleared");
    using GameCore::Unit::Commands::Wake;
    using GameCore::Unit::Commands::Cancel;
    using GameCore::Unit::Commands::Promote;
    check(Wake::Create()->GetHash() == wake && Cancel::Create()->GetHash() == cancel &&
          Promote::Create()->GetHash() == promote, "command factory hashes");
    Promote::Register(m);
    Cancel::Register(m);
    Wake::Register(m);
    Cancel::Register(m);
    check(dynamic_cast<Promote*>(m.GetHandler(0)) && dynamic_cast<Cancel*>(m.GetHandler(1)) &&
          dynamic_cast<Wake*>(m.GetHandler(2)) && !m.GetHandler(3) &&
          Cancel::MakeRequest(m).runtime_id == 1, "standalone registration and stable replacement");
    m.UnregisterCommands();
    std::vector<Hash> expansion;
    m.factory = [&](Hash h, bool xp2) -> std::unique_ptr<GameCore::Unit::Commands::BaseHandler> {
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

struct Fixture : ops::Effects, Simulation::Movement::Reporter, Combat::HealthEffects {
    GameCore::Unit::Instance unit{0, 21, 131073};
    Simulation::Movement::Player player{};
    Simulation::Movement::Unit& mover = player.units[unit.id];
    ops::Context context{0, unit.id, 0, -1, 1, 8, 10, true, true, true, false,
                         false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::FormationState group{player.formations[unit.id], {1, 2}, {}};
    ops::MoveServices moves{player, *this};
    GameCore::Unit::Operations::Manager operations{mover, unit.operations, &cache, context, *this, &group, &moves};
    Actor actor{operations, unit};
    GameCore::XP2::Unit::Commands::Manager manager;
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
    void Send(int owner, Simulation::Movement::Id id, ops::Event event) override {
        check(owner == unit.owner && id == unit.id, "command actor");
        events.push_back(event);
        order.push_back(static_cast<Hash>(event.type));
    }
    void Send(Simulation::Movement::Event event) override { order.push_back(static_cast<Hash>(event.type)); }
    std::optional<bool> CanStartOperation(int, int, int) override { throw std::logic_error("script"); }
    void ProcessPending() override { throw std::logic_error("process pending"); }
    int blocking_updates = 0;
    void UpdateEndTurnBlockingState(int player) override {
        check(player == unit.owner, "update owner's blocking state");
        ++blocking_updates;
    }
    void Kill(Combat::MeleeUnit&, bool, int) override { throw std::logic_error("kill"); }
    void DamageChanged(const Combat::MeleeUnit&, int, int, int) override { order.push_back(1); }
    void ClearOperations(Combat::MeleeUnit&) override { operations.Clear(); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void UnitHealed(const Combat::MeleeUnit&, int, int) override { throw std::logic_error("heal"); }

    Probe& add(Hash h) {
        auto p = std::make_unique<Probe>(h);
        auto& result = *p;
        manager.Register(std::move(p));
        return result;
    }
};

struct Locked : GameCore::Unit::Operations::BaseHandler {
    Locked() : GameCore::Unit::Operations::BaseHandler(77) {}
    bool CanBeInterrupted() const override { return false; }
    bool CanStart(const GameCore::Unit::Operations::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override {
        return false;
    }
};

void command_messages() {
    Fixture f;
    auto& probe = f.add(42);
    const auto id = f.unit.id;
    bool present = true, cached = false, live = false;
    std::vector<GameCore::Messages::UnitCommand> sent;
    std::string calls;
    GameCore::Cache::Unit::Manager cache{f.manager,
        [&](Int owner, Simulation::Movement::Id unit) -> Actor* {
            calls += 'f';
            return owner == 0 && present && unit == id ? &f.actor : nullptr;
        },
        [&](Int) { calls += 'c'; return cached; },
        [&](Int) { calls += 'l'; return live; },
        [&](const GameCore::Messages::UnitCommand& msg) { calls += 'b'; sent.push_back(msg); },
        [&](bool acquire) { calls += acquire ? '+' : '-'; }};
    GameCore::Exports::UnitCommands api{cache};
    auto message = Simulation::Test::CreateMessage(GameCore::Messages::UnitCommand{});
    check(message->GetUnreadiesTurn() && message->type == 0x493830af &&
          std::string_view(message->name) == GameCore::Messages::UnitCommand::GetInstanceName() && std::string_view(message->name) == "UnitCommand" &&
          message->owner == -1 && message->unit == UINT32_MAX, "empty unit command");
    message->Execute(cache);
    GameCore::Unit::Commands::Request request;
    check(f.manager.MakeRequest(promote, {{{0xc8b78a39, 7}, {0xc65a8ea6, 3}}}, request),
          "promotion message arguments");
    request.from_user = true;
    message->Init(0, id, request);
    check(message->request.parameters == request.parameters && message->request.flags == 3 &&
          message->request.from_user && message->unit == id, "request retains shared parameters and source");
    GameCore::Unit::Commands::Command copy, moved;
    copy = request;
    moved = std::move(copy);
    GameCore::Unit::Commands::Request transferred;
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
    GameCore::Unit::Commands::Request r;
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
    GameCore::Phase::Processor turns;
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
    m.Start(a, GameCore::Unit::Commands::Request{});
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
    Simulation::Map::LiveCityMap map{5, 5, false, false};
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
    GameCore::Unit::Commands::Wake w;
    GameCore::Unit::Commands::Cancel c;
    auto r = GameCore::Unit::Commands::Cancel::MakeRequest(f.manager);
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
    GameCore::XP2::Unit::Commands::Manager manager;
    check(GameCore::Unit::Commands::PriorityTarget::MakeRequest(manager).runtime_id == -1, "missing priority registration");
    GameCore::Unit::Commands::PriorityTarget handler(nullptr);
    check(handler.GetHash() == 0x940a6c81 && GameCore::Unit::Commands::PriorityTarget::Create(nullptr)->GetHash() == priority_target,
          "priority constructor and factory");
    GameCore::Unit::Commands::PriorityTarget::Register(manager);
    check(dynamic_cast<GameCore::Unit::Commands::PriorityTarget*>(manager.GetHandler(0)), "direct priority registration");
    manager.Initialize();
    auto request = GameCore::Unit::Commands::PriorityTarget::MakeRequest(manager);
    check(request.runtime_id == 37 && !GameCore::Unit::Commands::PriorityTarget::GetParameters(request.parameters) &&
          dynamic_cast<GameCore::Unit::Commands::PriorityTarget*>(manager.GetHandler(37)), "typed priority request only sets slot");
    request.parameters = handler.MakeParameters();
    auto* params = GameCore::Unit::Commands::PriorityTarget::GetParameters(request.parameters);
    check(params && params == request.parameters.get() && !params->target.IsValid() && !params->modifiers,
          "fresh priority location");
    check(manager.MakeRequest(priority_target, {{{0x97b20a17, 16}}}, request) &&
          GameCore::Unit::Commands::PriorityTarget::GetParameters(request.parameters)->modifiers == 16,
          "priority location factory works without combat bindings");
}

void requests() {
    GameCore::XP2::Unit::Commands::Manager m;
    m.Initialize();
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::Promote p;
    GameCore::Unit::Commands::Promote::ClassParameters params;
    check(!params.modifiers && !params.promotion && params.Read({}), "zero initialized");
    Values v{{{0xc65a8ea6,-7}, {0x97b20a17,13}, {0xc8b78a39,8}}};
    check(params.Read(v) && params.promotion == 8 && params.Read({}) && params.promotion == 8,
          "only read the present promotion");
    check(p.GetHash() == promote && GameCore::Unit::Commands::Promote::GetCommandType(m) == 13 &&
          dynamic_cast<GameCore::Unit::Commands::Promote::ClassParameters*>(p.MakeParameters().get()), "promote identity");
    r.from_user = true;
    check(p.MakeRequest(v, r) && r.runtime_id == -1 && r.flags == -7 &&
          r.parameters->modifiers == 13 && r.from_user, "base request leaves ID and request flag");
    auto old = r.parameters;
    check(!m.MakeRequest(0, {}, r) && r.runtime_id == -1 && r.parameters == old &&
          !m.MakeParameters(r) && r.parameters == old, "missing hash preserves parameters");
    r.runtime_id = 99;
    check(!m.MakeParameters(r) && r.parameters == old, "missing index");
    check(m.MakeRequest(promote, v, r) && r.runtime_id == 13 && old != r.parameters &&
          dynamic_cast<GameCore::Unit::Commands::Promote::ClassParameters&>(*r.parameters).promotion == 8,
          "manager delegates to parameter reader");
    check(m.MakeParameters(r) && !r.parameters->modifiers && r.flags == -7,
          "parameter allocation resets modifiers only");
    check(GameCore::Unit::Commands::Promote::MakeRequests(m, -1, r) && r.runtime_id == 13 && r.flags == -7 &&
          dynamic_cast<GameCore::Unit::Commands::Promote::ClassParameters&>(*r.parameters).promotion == -1,
          "direct request stores sentinel");
    check(m.MakeRequest(wake, {}, r) && !r.parameters && r.flags == -7 &&
          m.MakeParameters(r) && !r.parameters, "missing flags and no parameter object");
}

struct PromotionFixture : Fixture {
    GameCore::Random rng;
    PromotionUnitType types[22]{};
    PromotionType defs[10]{};
    PlayerPromotions player_xp{rng, 5, types, defs};
    TurnUnit view{mover, unit.health, unit.operations};
    UnitStartActor start{view, operations};
    GameCore::Unit::Experience xp{unit, unit.health, player_xp, start.can_promote, start.notify_needed};
    Promotions state{xp, *this, 50};
    GameCore::Reporting::Notification::PromoteUnit notice{};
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
    GameCore::Unit::Commands::Promote p;
    GameCore::Unit::Commands::Request r;
    Values results;
    auto& a = f.actor;
    check(!p.CanStart(a, r, false, nullptr) && !p.GetResults(a, r, true, nullptr),
          "without output map a choice is required");
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, -1, r);
    check(!p.CanStart(a, r, true, nullptr) && !p.GetResults(a, r, false, nullptr) &&
        p.CanStart(a, r, true, &results) && results.arrays.at(0x315247e7) == std::vector{7,9},
        "result map ignores requested promotion and preserves collection order");
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 8, r);
    check(!p.CanStart(a, r, false, nullptr), "missing prerequisite");
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 7, r);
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

struct UnitRulesFixture : PromotionFixture {
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> units;
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> commands;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Game::Signals signals;
    UnitRules rules{units, commands, parameters, signals};

    UnitRulesFixture() {
        unit.type = 0;
        manager.worlds.unit_rules = &rules;
        manager.Initialize();
    }

    GameCore::Definition::Unit& add_scout() {
        auto scout = std::make_unique<GameCore::Definition::Unit>();
        scout->SetUnitType("UNIT_SCOUT");
        scout->SetCollectionIndex(0);
        auto& row = *scout;
        units.push_back(std::move(scout));
        return row;
    }
};

void naming_commands() {
    namespace cmd = GameCore::Unit::Commands;
    UnitRulesFixture f;
    auto& manager = f.manager;
    auto& row = f.add_scout();
    Values args;
    args.strings[name_key] = {"Élan"};
    args.scalars[0x97b20a17] = -2;
    cmd::Request order;
    check(dynamic_cast<cmd::XP2::NameUnit*>(manager.GetHandler(10)) &&
          manager.MakeRequest(name_unit, args, order) && order.runtime_id == 10, "XP2 name replacement");
    auto& payload = dynamic_cast<cmd::NameUnit::ClassParameters&>(*order.parameters);
    check(payload.Read(::Data::TypedVariantMap{}) && payload.sName == "Élan", "absent key leaves name intact");
    Codec codec{manager};
    std::stringstream bytes;
    codec.WriteRequest(bytes, order);
    check(bytes.str() == words({10, 0, 1, 0xfffffffe, 5}) + "Élan", "name header and UTF8 byte count");
    cmd::Request decoded;
    codec.ReadRequest(bytes, decoded);
    check(decoded.parameters != order.parameters && decoded.parameters->modifiers == -2 &&
          dynamic_cast<cmd::NameUnit::ClassParameters&>(*decoded.parameters).sName == "Élan", "fresh name payload");
    std::istringstream empty(words({42, 7, 0}));
    check(payload.Read(empty) && payload.modifiers == 7 && payload.sName == "Élan", "stream version and empty read");
    f.xp.level = f.parameters.UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
    row.SetIsImmediatelyName(true);
    check(!manager.CanStart(f.actor, decoded), "missing command definition");
    auto command = std::make_unique<GameCore::Definition::UnitCommand>();
    command->m_CommandTypeHash = name_unit;
    f.commands.push_back(std::move(command));
    row.SetPromotionClass("PROMOTION_CLASS_SPY");
    check(manager.CanStart(f.actor, decoded), "XP2 immediate before class");
    cmd::NameUnit::Register(manager);
    check(!manager.CanStart(f.actor, decoded), "base class before immediate");
    row.SetPromotionClass("PROMOTION_CLASS_MONK");
    f.unit.citizen_name = 0;
    check(manager.CanStart(f.actor, decoded), "base immediate before existing name");
    cmd::XP2::NameUnit::Register(manager);
    check(!manager.CanStart(f.actor, decoded), "XP2 existing table name before immediate");
    f.unit.citizen_name = -1;
    row.SetIsImmediatelyName(false);
    check(!manager.CanStart(f.actor, decoded, true), "level must exceed threshold even in preview");
    ++f.xp.level;
    check(manager.CanStart(f.actor, decoded), "monk above threshold");
    row.SetPromotionClass("PROMOTION_CLASS_SPY");
    manager.Execute(f.actor, decoded);
    check(f.unit.veteran_name.empty() && f.events.empty(), "rejected class has no effects");
    row.SetPromotionClass(nullptr);
    check(manager.CanStart(f.actor, decoded), "missing class passes");
    f.xp.report = [&](Hash type, int index) {
        check(f.unit.veteran_name == "Élan" && index == -1, "text stored before veteran report");
        f.order.push_back(type);
    };
    auto listener = f.signals.unit_named.SubscribeHandle([&](auto* unit) {
        check(unit == &f.unit && unit->veteran_name == "Élan", "signal uses live unit");
        f.order.push_back(1);
    });
    manager.Execute(f.actor, decoded);
    manager.Execute(f.actor, decoded);
    check(f.order == std::vector<Hash>{0xa479f83f, 1, Hash(command_started)} &&
          f.events.front().subtype == name_unit, "report, signal, base start once");
}

void scout_command() {
    namespace cmd = GameCore::Unit::Commands;
    UnitRulesFixture f;
    auto& manager = f.manager;
    cmd::Request order;
    check(dynamic_cast<cmd::PetTheDog*>(manager.GetHandler(34)) &&
          manager.MakeRequest(pet_the_dog, {}, order) && order.runtime_id == 34 && !order.parameters,
          "parameter-free pet command");
    check(!manager.CanStart(f.actor, order), "no scout definition");
    f.add_scout();
    f.unit.type = 1;
    check(!manager.CanStart(f.actor, order), "different unit type");
    f.unit.type = 0;
    f.operations.formation = nullptr;
    check(!manager.CanStart(f.actor, order, true), "missing formation");
    f.operations.formation = &f.group;
    f.context.has_plot = false;
    check(!manager.CanStart(f.actor, order), "missing plot");
    f.context.has_plot = true;
    f.mover.remaining_q8 = 0;
    check(!manager.CanStart(f.actor, order), "no moves");
    f.mover.remaining_q8 = 512;
    f.context.friendly_count = 2;
    check(!manager.CanStart(f.actor, order, true), "overstacked even in preview");
    f.context.friendly_count = 1;
    check(manager.CanStart(f.actor, order), "limit equality and missing configuration");
    const std::string_view mods[]{"other", "0c0c1169-cc34-44a6-9db9-52ca4499a2cf"};
    f.rules.enabled_mods = std::span(mods);
    Values results;
    check(manager.CanStart(f.actor, order, true, &results) && results.strings.empty(), "preview skips cat check");
    check(!manager.CanStart(f.actor, order, false, &results) &&
          results.strings.at(0x87150719) == std::vector<std::string_view>{"LOC_UNITCOMMAND_PET_THE_CAT_DESCRIPTION"},
          "cat description and rejection");
    f.rules.enabled_mods = std::span(mods).first(1);
    manager.Execute(f.actor, order);
    check(f.events.empty(), "cat result cached without output");
    manager.Initialize();
    GameCore::Map::Player::Visibility::Instance sight;
    sight.Initialize(nullptr, 0, 4, 4, false, false);
    sight.SetGroupVisibilityCount(Visibility::combined, 9, 1);
    f.rules.local_visibility = &sight;
    f.rules.local_observer = 1000;
    manager.Execute(f.actor, order);
    check(f.events == std::vector<ops::Event>{{ops::EventType(0xb6b48d9c), 0, 1, 2},
          {ops::EventType(0x981a9186), 0xe8cb814e, 1}, {command_started, pet_the_dog}} &&
          f.mover.remaining_q8 == 512, "observer, visibility, local command and no movement cost");
    f.events.clear();
    f.rules.local_observer = 1;
    sight.SetGroupVisibilityCount(Visibility::combined, 9, 0);
    manager.Execute(f.actor, order);
    check(f.events == std::vector<ops::Event>{{command_started, pet_the_dog}}, "hidden scout");
}

void parameter_dispatch() {
    struct Payload final : Parameters {
        Hash value = 0;
        bool Read(const Values&) override { return true; }
        void WritePayload(std::ostream& out, const Codec&) const override {
            MessageStream::Write(out, value);
        }
        void ReadPayload(std::istream& in, const Codec&) override {
            MessageStream::Read(in, value);
        }
    };
    struct Handler final : Probe {
        using Probe::Probe;
        std::shared_ptr<Parameters> MakeParameters() const override { return std::make_shared<Payload>(); }
    };
    GameCore::XP2::Unit::Commands::Manager manager;
    manager.Register(std::make_unique<Handler>(0x5555));
    Codec codec{manager};
    GameCore::Unit::Commands::Request order;
    order.runtime_id = 0;
    order.flags = -7;
    order.from_user = true;
    auto payload = std::make_shared<Payload>();
    payload->value = 0xaa005566;
    order.parameters = payload;
    std::stringstream stream;
    check(&codec.WriteRequest(stream, order) == &stream &&
          stream.str() == words({0, 0xfffffff9, 0xaa005566}), "virtual payload write after header");
    GameCore::Unit::Commands::Request decoded;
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
    GameCore::Unit::Commands::Request empty;
    std::istringstream absent(words({UINT32_MAX, 5, 123}));
    codec.ReadRequest(absent, empty);
    check(absent.tellg() == 8 && !empty.parameters && empty.flags == 5, "empty request skips virtual read");
}

void streams() {
    Fixture f;
    const Hash battlecry = GameCore::Utilities::MakeHash("PROMOTION_BATTLECRY");
    const Hash rows[]{0x12345678, battlecry}, swapped[]{battlecry, 0x12345678};
    Codec codec{f.manager, rows}, reverse{f.manager, swapped};
    check(codec.HashToIndex(1) == 1 && codec.HashToIndex(battlecry) == 1 &&
          codec.HashToIndex(0x22222222) == -1 && codec.HashToIndex(UINT32_MAX) == -1 &&
          codec.IndexToHash(0) == rows[0] && codec.IndexToHash(Int(battlecry)) == battlecry &&
          codec.IndexToHash(-1) == UINT32_MAX && codec.IndexToHash(20) == UINT32_MAX,
          "promotion references accept indices and known hashes");
    GameCore::Unit::Commands::Request order;
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 1, order);
    order.flags = -2;
    order.from_user = true;
    order.parameters->modifiers = 4;
    GameCore::Messages::UnitCommand sent, received;
    sent.Init(3, 65537, order);
    std::stringstream bytes;
    codec.PutInBufferBody(bytes, sent);
    check(bytes.str() == words({0x10003, 65537, 13, 0xfffffffe, 1, 4, battlecry}), "promotion body");
    reverse.SetFromBufferBody(bytes, received);
    const auto& r = received.request;
    check(received.owner == 3 && received.component_type == 1 && received.unit == 65537 &&
          r.runtime_id == 13 && r.flags == -2 && !r.from_user && r.parameters->modifiers == 4 &&
          dynamic_cast<GameCore::Unit::Commands::Promote::ClassParameters&>(*r.parameters).promotion == 0,
          "receiver resolves promotion by hash");
    std::ostringstream relayed;
    reverse.PutInBufferBody(relayed, received);
    check(relayed.str() == bytes.str(), "promotion remapping preserves bytes");
    std::istringstream truncated(bytes.str().substr(0, 27));
    bool rejected = false;
    try { codec.SetFromBufferBody(truncated, received); }
    catch (const std::runtime_error&) { rejected = true; }
    check(rejected, "incomplete promotion word");

    GameCore::Unit::Commands::Request decoded;
    std::stringstream requests;
    check(GameCore::Unit::Commands::Upgrade::MakeRequests(f.manager, {19, 11}, order), "location request");
    order.parameters->modifiers = 7;
    codec.WriteRequest(requests, order);
    check(requests.str() == words({15, 0xfffffffe, 1, 19, 11, 7}), "location layout");
    codec.ReadRequest(requests, decoded);
    check(GameCore::Unit::Commands::Upgrade::EditParameters(decoded.parameters).target == PlotCoord{19, 11} &&
          decoded.parameters->modifiers == 7 && decoded.flags == -2, "location decode");

    struct Escort final : Probe {
        using Probe::Probe;
        std::shared_ptr<Parameters> MakeParameters() const override {
            return std::make_shared<GameCore::SharedParameters::SingleUnit>();
        }
    };
    f.manager.Register(std::make_unique<Escort>(FormationCommands::enter));
    order.runtime_id = 3;
    check(f.manager.MakeParameters(order), "escort factory");
    auto& escort = dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*order.parameters);
    escort.target = {GameCore::PlayerTypes(-1), 0x80010002, GameCore::Player::ComponentID::UNIT};
    escort.modifiers = -1;
    std::stringstream units;
    codec.WriteRequest(units, order);
    check(units.str() == words({3, 0xfffffffe, 1, 0x1ffff, 0x80010002, UINT32_MAX}), "unit layout");
    codec.ReadRequest(units, decoded);
    check(dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*decoded.parameters).target == escort.target &&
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
    GameCore::Unit::Commands::Request r;
    auto& xp = f.xp;
    check(GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 7, r) && f.manager.CanStart(f.actor, r) &&
          xp.GetLevel() == 1 && xp.GetExperiencePoints() == 15 && xp.GetExperienceForNextLevel() == 15 &&
          xp.CanPromote() && f.start.notify_needed && xp.at_threshold && !xp.HasPromotion(7) &&
          f.unit.health.damage == 25 && f.mover.CanMove(), "before Battlecry");

    // Additional synthetic subscriber and notification checks.
    const auto component = UnitLifetime::GetComponentID(f.unit);
    const GameCore::Player::ComponentID other{GameCore::PlayerTypes(0), 3, GameCore::Player::ComponentID::UNIT};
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
    promotions[7] = GameCore::Utilities::MakeHash("PROMOTION_BATTLECRY");
    Codec codec{f.manager, promotions};
    GameCore::Messages::UnitCommand sent, received;
    sent.Init(f.unit.owner, f.unit.id, r);
    std::stringstream stream;
    codec.PutInBufferBody(stream, sent);
    codec.SetFromBufferBody(stream, received);
    GameCore::Cache::Unit::Manager cache{f.manager, [&](Int owner, Simulation::Movement::Id id) {
        return owner == f.unit.owner && id == f.unit.id ? &f.actor : nullptr;
    }, {}, {}, {}};
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    delivery.BindUnitCommands(codec, cache);
    delivery.QueueMessage(f.unit.owner, Simulation::Messages::Encode(received, codec));
    delivery.ProcessMessages();
    check(f.blocking_updates == 1, "decoded promotion dispatched once");
    check(!f.manager.CanStart(f.actor, r) && xp.GetLevel() == 2 && xp.GetExperiencePoints() == 15 &&
          xp.GetExperienceForNextLevel() == 45 && !xp.CanPromote() && !f.start.notify_needed &&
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
    s.find_notification = [](int) -> GameCore::Reporting::Notification::PromoteUnit* { throw std::logic_error("AI notification"); };
    xp.ChangePromoteNoFinishMoves(-1);
    check(!s.GetPromoteNoFinishMoves(), "default increment reaches zero");
    xp.promoted = [&](int) {
        xp.ChangePromoteNoFinishMoves(1);
        f.context.player_human = false;
    };
    f.rng.seed = 9;
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 7, r);
    GameCore::Unit::Commands::Promote p;
    p.Start(f.actor, r);
    check(signal == 7 && xp.level == 2 && xp.points == 45 && xp.can_promote && xp.notify_needed &&
          !xp.at_threshold && f.unit.stored_promotions == 0 && f.unit.health.damage == 25 &&
          s.GetPromoteNoFinishMoves() && f.mover.CanMove(), "stored level and post-promotion ability");
    check(f.player_xp.selections.front().count == 1 && f.rng.calls == 2 &&
          f.player_xp.proposed == std::vector<ProposedPromotion>{{9,10},{9,f.unit.id}},
          "clear proposals, draw again with new counts");
    xp.ChangePromoteNoFinishMoves(-1);
    check(xp.no_finish_moves == 2, "negative delta still increments");
    xp.Reset();
    check(!s.GetPromoteNoFinishMoves(), "experience reset reaches command modifier");
}

void external_selection() {
    PromotionFixture f;
    auto& p = f.player_xp;
    f.types[21].random_choices = 1;
    p.selections = {{7, 0}, {8, 0}, {9, 0}};
    Test::PlayerAmountFixture live;
    Test::PromotionEffects binding{live.roster.grants, p, 21};
    auto grant = Test::SpyEffect<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>(
        live, {{"UnitType", "UNIT_SPY"}});
    check(grant->Apply(live.recipient, 1), "grant unlimited choices to the command's promotion pool");
    f.xp.SetLevelAndExperience(1, 15);
    check(p.proposed.size() == 3 && !f.rng.calls && !f.xp.HasPromotion(7),
          "unlimited choices wait for the order, including a gated candidate");
    GameCore::Unit::Commands::Request r;
    Values values;
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 8, r);
    check(!f.manager.CanStart(f.actor, r) && p.proposed.size() == 3 && f.xp.can_promote &&
          f.mover.CanMove() && !f.rng.calls, "unmet prerequisite leaves choices intact");
    GameCore::Unit::Commands::Promote handler;
    check(handler.GetResults(f.actor, r, false, &values) &&
          values.arrays.at(0x315247e7) == std::vector{7, 9}, "legal subset in collection order");
    GameCore::Unit::Commands::Promote::MakeRequests(f.manager, 9, r);
    check(f.manager.CanStart(f.actor, r), "externally supplied valid promotion");
    handler.Start(f.actor, r);
    check(f.xp.HasPromotion(9) && !f.xp.HasPromotion(7) && f.xp.level == 2 &&
          p.selections[2].count == 1 && p.proposed.empty() && !f.rng.calls,
          "only the requested offer was selected");
}

void HandlerLifetimes() {
    // Virtual complete destruction leaves caller-owned storage reusable.
    using GameCore::Unit::Commands::Cancel;
    using GameCore::Unit::Commands::Wake;
    using GameCore::Unit::Commands::BaseHandler;
    alignas(Cancel) alignas(Wake) unsigned char storage[std::max(sizeof(Cancel), sizeof(Wake))];
    BaseHandler* handler = new (storage) Cancel;
    check(handler->GetHash() == cancel, "first handler");
    handler->~BaseHandler();
    handler = new (storage) Wake;
    check(handler->GetHash() == wake, "reuse after complete destruction");
    handler->~BaseHandler();

    std::unique_ptr<BaseHandler> owned = std::make_unique<Cancel>();
    owned = std::make_unique<Wake>();
    check(owned->GetHash() == wake, "replace through deleting slot");

    struct DefaultProbe final : BaseHandler {
        DefaultProbe() = default;
        bool CanStart(const Actor&, const GameCore::Unit::Commands::Command&, bool, Values*) override { return false; }
    };
    DefaultProbe default_probe;
    check(default_probe.GetHash() == 0 && default_probe.runtime_id == -1, "default BaseHandler");

    auto params = std::make_shared<GameCore::Unit::Commands::Promote::ClassParameters>();
    params->promotion = 5;
    {
        GameCore::Unit::Commands::Command cmd;
        cmd.runtime_id = 3;
        cmd.parameters = params;
        cmd.flags = 9;
        GameCore::Unit::Commands::Command cmd_copy(cmd);
        GameCore::Unit::Commands::Command cmd_moved(std::move(cmd_copy));
        GameCore::Unit::Commands::Command cmd_assigned;
        cmd_assigned = cmd_moved;
        check(params.use_count() == 4 && cmd_moved.runtime_id == 3 && cmd_moved.flags == 9
              && cmd_assigned.runtime_id == 3 && !cmd_copy.parameters, "Command copy/move constructors");

        GameCore::Unit::Commands::Request req;
        req.runtime_id = 4;
        req.parameters = params;
        req.flags = 7;
        req.from_user = true;
        GameCore::Unit::Commands::Request req_copy(req);
        GameCore::Unit::Commands::Request req_moved(std::move(req_copy));
        GameCore::Unit::Commands::Request req_assigned;
        req_assigned = std::move(req_moved);
        check(params.use_count() == 6 && req_assigned.runtime_id == 4 && req_assigned.flags == 7
              && req_assigned.from_user && !req_copy.parameters && !req_moved.parameters,
              "Request copy/move constructors");
    }
    check(params.use_count() == 1, "Command/Request RAII destruction releases parameters");

    std::unique_ptr<Simulation::UnitCommands::Parameters> base_params =
        std::make_unique<GameCore::Unit::Commands::Promote::ClassParameters>();
    base_params.reset();
    GameCore::XP2::Unit::Commands::Manager registry;
    GameCore::Cache::Unit::Manager cache{registry, nullptr, nullptr, nullptr, nullptr};
    GameCore::Exports::UnitCommands exports_api{cache};
    (void)exports_api;
}

} // namespace

int main() {
    HandlerLifetimes();
    registration();
    priority_requests();
    command_messages();
    dispatch();
    cycling();
    queue_commands();
    requests();
    naming_commands();
    scout_command();
    promotion_queries();
    parameter_dispatch();
    streams();
    battlecry();
    stored_promotions();
    external_selection();
    std::cout << "unit commands passed\n";
}

// XP2 test 0x2805fd0 Manager::GetUnit
// XP2 test 0x2806470 Manager::GetCommandHelpText
// XP2 test 0x2806730 Manager::GetUnitAbilitySummaries
// XP2 test 0x28068c0 Manager::GetTypeName
// XP2 test 0x28068d0 Manager::GetQueuedDestination
// XP2 test 0x28069e0 Manager::GetMoveToPath
// XP2 test 0x2806ee0 Manager::GetReachableZonesOfControl
// XP2 test 0x2807220 Manager::GetReachableMovement
// XP2 test 0x28073b0 Manager::GetReachableTargets
// XP2 test 0x2807680 Manager::GetResultProbability
// XP2 test 0x2807700 Manager::GetTimeToComplete
// XP2 test 0x2807760 Manager::GetOperationConfirmationText
// XP2 test 0x28077d0 Manager::GetOperationDetailText
// XP2 test 0x2807890 Manager::GetTravelTime
// XP2 test 0x2807920 Manager::GetEstablishInCityTime

// XP2 test 0x2c93de0 UnitCommands::operator delete
// XP2 test 0x2c93df0 UnitCommands::operator new
// XP2 test 0x2c93e00 UnitCommands::UnitCommands
// XP2 test 0x2c93e30 UnitCommands::QueryInterface
// XP2 test 0x2c93e90 UnitCommands::Destroy
// XP2 test 0x2c93f10 UnitCommands::IncrementReference
// XP2 test 0x2c93f20 UnitCommands::DecrementReference

// XP2 test 0x2d28770 UnitCommand::DebugPrintBody

// XP2 test 0x2d7e880 BaseHandler::GetCommandHelpText

// XP2 test 0x2d80040 DisperseClan::GetCommandHelpText

// XP2 test 0x2d90b00 RaidClan::GetCommandHelpText
