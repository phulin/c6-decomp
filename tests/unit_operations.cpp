#include "c6/unit_operations.hpp"
#include "c6/rest_repair.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

using namespace c6::unit_operations;
using namespace c6::skip_turn;
using c6::PlotCoord;

constexpr Hash sleep_hash = 0xfd89387a;
constexpr Hash custom = 0x80543210;

void check(bool condition, const char* what) {
    if (!condition) throw std::runtime_error(what);
}

void definitions() {
    check(IsIndex(0) && IsIndex(0x7ff) && !IsIndex(0x800) && !IsIndex(UINT32_MAX),
          "unsigned index threshold");
    const Definitions rows({{sleep_hash}, {skip_hash, true}, {move_to_hash}, {6}});
    check(rows.size() == 4 && rows.At(1)->GetTypeHash() == skip_hash &&
          rows.At(3)->GetCollectionIndex() == 3 && !rows.At(4) && !rows.At(UINT32_MAX) &&
          rows.At(1)->IsHoldCycling() && !rows.At(0)->IsHoldCycling(), "collection order");
    check(rows.Find(0) == rows.At(0) && rows.Find(sleep_hash) == rows.At(0) &&
          rows.Find(skip_hash) == rows.At(1) && !rows.Find(4) && rows.Find(6) == rows.At(3) &&
          rows.FindIndex(6) == 3 && rows.FindIndex(2) == 2 && rows.FindIndex(custom) == UINT32_MAX,
          "definition search uses count before type hash");
    Disabled disabled{rows, {false, false}};
    check(disabled.IsValidIndex(1) && !disabled.IsValidIndex(2) &&
          !disabled.IsValidIndex(UINT32_MAX), "disabled list size");
    disabled.SetOperationDisabled(Id(sleep_hash), true);
    disabled.SetOperationDisabled(1, true);
    disabled.SetOperationDisabled(2, true);
    disabled.SetOperationDisabled(-1, true);
    check(disabled.IsOperationDisabled(0) && disabled.IsOperationDisabled(skip_hash) &&
          !disabled.IsOperationDisabled(move_to_hash) && !disabled.IsOperationDisabled(-1) &&
          disabled.values.size() == 2, "operation disabled by index or hash");
    disabled.SetOperationDisabled(0, false);
    check(!disabled.IsOperationDisabled(Id(sleep_hash)), "reenabled by index");
}

struct Tracked : BaseHandler {
    std::vector<int>& deaths;
    int marker;
    Tracked(Hash hash, std::vector<int>& deaths, int marker)
        : BaseHandler(hash), deaths(deaths), marker(marker) {}
    ~Tracked() override { deaths.push_back(marker); }
};

void registration() {
    const Definitions rows({{custom}, {skip_hash}, {sleep_hash}});
    std::vector<int> deaths;
    Registry registry(rows);
    const auto& view = std::as_const(registry);
    check(!registry.Register(nullptr) && !registry.Register(std::make_unique<Tracked>(123, deaths, 1))
          && deaths == std::vector{1} && !registry.SlotCount(), "missing definition transfers ownership");
    auto first = std::make_unique<Tracked>(sleep_hash, deaths, 2);
    first->Register(9);
    check(first->GetType() == 9, "manual type assignment");
    check(registry.Register(std::move(first)) && registry.SlotCount() == 3 &&
          registry.GetHandler(2)->GetType() == 2 && !registry.GetHandler(1), "growth and assignment");
    registry.Reset();
    registry.Initialize();
    check(registry.SlotCount() == 3 && registry.GetHandlerFromHash(sleep_hash) == view.GetHandler(2)
          && deaths.size() == 1, "reset and same-size resize preserve registrations");
    check(registry.Register(std::make_unique<Tracked>(sleep_hash, deaths, 3)) &&
          deaths == std::vector{1, 2}, "superseded handler destroyed");
    auto* live = registry.GetHandler(2);
    check(live && registry.GetHandler(Id(sleep_hash)) == live && view.GetHandler(Id(sleep_hash)) == live &&
          view.GetHandlerFromHash(sleep_hash) == live && view.GetHandlerIDFromHash(sleep_hash) == 2 &&
          registry.GetHandlerIDFromHash(0) == -1 && !view.GetHandlerFromHash(42) &&
          !registry.GetHandlerFromHash(42) && !view.GetHandler(0) && !view.GetHandler(-1),
          "mutable and const lookup by signed bits and by ID");
    check(view.GetHandlerHash(2) == sleep_hash && view.GetHandlerHash(3) == 0 &&
          view.GetHandlerHash(0x7ff) == 0 && view.GetHandlerHash(0x800) == 0x800 &&
          view.GetHandlerHash(-1) == UINT32_MAX, "reverse lookup and passthrough");
    bool rejected = false;
    try { (void)view.GetHandlerHash(0); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "null slot cannot supply a hash");
    check(registry.Register(std::make_unique<Tracked>(custom, deaths, 4)) &&
          SkipTurn::Register(registry) && !MoveTo::Register(registry), "registration by class");
    registry.Uninitialize();
    check(deaths == std::vector{1, 2, 4, 3} && registry.SlotCount() == 0 &&
          !registry.GetHandlerFromHash(custom) && !view.GetHandlerFromHash(skip_hash),
          "ordered teardown and map clear");
    registry.Initialize();
    check(registry.SlotCount() == 3 && !registry.GetHandler(2), "empty slots after teardown");
}

struct Veto : BaseHandler {
    Veto() : BaseHandler(custom) {}
    bool MakeRequestFromArguments(const Arguments&, Request& out) const override {
        out.flags = -8;
        return false;
    }
    Id GetTimeToComplete(const Manager& m) const override { return m.context.turn; }
};

struct Fixture : Effects {
    Definitions rows{{{custom, true}, {move_to_hash}, {skip_hash, true}, {sleep_hash, true}}};
    Registry registry{rows};
    Disabled disabled{rows, std::vector<bool>(rows.size())};
    Context context{0, 15794187, 0, -1, 591, -1, -1, true, true, true, false, false, true, true, 1, 1};
    c6::Map map{12, 10, true, false};
    c6::movement::Unit unit{};
    Operations orders{};
    PathCache path{};
    c6::movement::Formation group{};
    FormationState formation{group, {1, 2}, [&](auto) { return &manager; }};
    Manager manager{unit, orders, &path, context, *this, &formation};
    std::vector<Id> scripts;
    std::vector<Event> events;
    std::vector<UnitOperation> messages;
    int active_queries = 0, lookups = 0, pending = 0, blocking = 0;
    bool active = true;
    Cache cache{registry,
        [&](Id) { ++active_queries; return active; },
        [&](const UnitOperation& m) { messages.push_back(m); },
        [&](Id owner, Hash id) {
            ++lookups;
            return owner == context.owner && id == context.unit_id ? &manager : nullptr;
        }};
    Fixture() {
        registry.Initialize();
        registry.RegisterAvailable();
        registry.Register(std::make_unique<Veto>());
        registry.Bind(context);
        context.disabled_operations = &disabled;
        context.map = &map;
        context.adjacent_cost = [](const auto&) -> std::optional<Id> { return {}; };
        unit.formation = 16842764;
        unit.remaining_q8 = 256;
        unit.base_moves = 1;
        unit.domain = 2;
        unit.activity = awake;
        group.members = {context.unit_id};
        orders.location = formation.location;
    }
    std::optional<bool> CanStartOperation(Id owner, Id id, Id type) override {
        check(owner == context.owner && Hash(id) == context.unit_id, "script receiver");
        scripts.push_back(type);
        return {};
    }
    void Send(Id owner, Hash id, Event e) override {
        check(owner == context.owner && id == context.unit_id, "event receiver");
        events.push_back(e);
    }
    void ProcessPending() override { ++pending; }
    void UpdateEndTurnBlockingState(Id owner) override {
        check(owner == context.owner && pending == blocking + 1, "pending before blocking");
        ++blocking;
    }
};

void requests() {
    Fixture f;
    auto& r = f.registry;
    check(MoveTo::Create()->GetHash() == move_to_hash && SkipTurn::Create()->GetHash() == skip_hash &&
          MoveTo::GetOperationType(f.context) == 1 && SkipTurn::GetOperationType(f.context) == 2 &&
          c6::rest_repair::Sleep::GetOperationType(f.context) == 3, "created and bound handlers");
    const auto skip = SkipTurn::MakeRequest(f.context);
    check(skip == Operation{2} && !skip.append && !skip.from_user, "Skip Turn defaults");
    BaseHandler base(custom);
    check(!base.MakeParameters() && !base.CanStart(f.manager, {}, {}, true) &&
          !base.GetTargetPlot(f.manager, {}) && base.GetTimeToComplete(f.manager) == 0 &&
          r.GetTimeToComplete(0, f.manager) == 591, "default handler and time override");
    SingleLocation location;
    check(location.Read({{key::x, 9}, {key::y, UINT32_MAX}}) &&
          location.target == PlotCoord{9, -1}, "signed coordinate bits");
    check(SingleLocation::Read({{7, 8}}, 7, 8, location.target) &&
          location.target == PlotCoord{-9999, -9999} &&
          SingleLocation::Read({{7, 8}, {8, 4}}, 7, 8, location.target) &&
          location.target == PlotCoord{8, 4}, "pair lookup with custom keys");
    const auto p = MoveTo{}.MakeParameters();
    check(p->target == PlotCoord{-9999, -9999} && !p->modifiers &&
          r.MakeParameters(move_to_hash) && !r.MakeParameters(2) && !r.MakeParameters(9),
          "parameter allocation, default and missing handler");
    Request out{{87, 6, p, 3}, true, true};
    check(!r.MakeRequest(123, {}, out) && out.runtime_id == -1 && out.parameters == p &&
          out.flags == 3 && out.directive == 6, "missing registration writes only runtime ID");
    check(!r.MakeRequest(custom, {}, out) && out.runtime_id == 0 && out.flags == -8,
          "handler failure retained");
    check(base.MakeRequestFromArguments({}, out) && !out.parameters && out.runtime_id == 0 &&
          out.directive == 6 && out.flags == -8 && out.append && out.from_user, "absent optional keys");
    check(r.MakeRequest(move_to_hash, {{key::modifiers, 0x80000000}, {key::flags, UINT32_MAX},
          {key::directive, 7}, {key::x, 3}, {key::y, 6}}, out) && out.runtime_id == 1 &&
          out.flags == -1 && out.directive == 7 && out.parameters->target == PlotCoord{3, 6} &&
          out.parameters->modifiers == INT32_MIN && out.append && out.from_user, "typed move request");
    const auto old = out.parameters;
    check(MoveTo::MakeRequest(r, {8, 9}, out) && out.parameters != old &&
          out.parameters->target == PlotCoord{8, 9} && out.parameters->modifiers == 0 &&
          out.flags == -1 && out.directive == 7, "coordinate overload");
    const Definitions empty({});
    Registry absent(empty);
    const auto saved = out;
    check(!MoveTo::MakeRequest(absent, {}, out) && out == saved, "missing coordinate handler");
    UnitOperation message{};
    message.Init(3, 9, out, InsertMode::prepend);
    out.flags = 8;
    check(message.owner == 3 && message.unit == 9 && message.request.flags == -1 &&
          message.request.parameters == out.parameters && message.request.from_user &&
          message.request.append && message.mode == InsertMode::prepend && message.GetUnreadiesTurn(),
          "message copies request and shares parameters");
}

void queue() {
    Fixture f;
    auto& m = f.manager;
    auto& q = m.GetQueue();
    check(&std::as_const(m).GetQueue() == &f.orders.queue && &q == &f.orders.queue &&
          !m.GetNodeData(-1) && !f.orders.GetAt(0) && m.GetTargetPlot() == f.map.GetPlot(1, 2),
          "empty queue fallback");
    q.emplace_back(MoveTo::MakeRequest(f.context, 2, 3, 1));
    q.emplace_back(MoveTo::MakeRequest(f.context, 4, 5, 2));
    q.emplace_back(SkipTurn::MakeRequest(f.context));
    check(f.orders.GetAt(1) == &q[1] && m.GetNodeData(2) == &q[2] && !m.GetNodeData(3) &&
          m.GetTargetPlot() == f.map.GetPlot(4, 5), "last valid target");
    q[1].parameters->target.y = -1;
    check(m.GetTargetPlot() == f.map.GetPlot(2, 3), "skip unresolved targets");
    q.clear();
    check(f.registry.HoldCycling(m) && f.scripts == std::vector{0, 2}, "stop after first legal hold");
    f.scripts.clear();
    f.disabled.SetOperationDisabled(skip_hash, true);
    check(!m.CanCyclePast() && f.scripts == std::vector{0, 3}, "next legal hold after disabled gate");
    f.disabled.SetOperationDisabled(3, true);
    check(m.CanCyclePast(), "no hold available");
}

void admission() {
    Fixture f;
    auto& cache = f.cache;
    const auto id = f.context.unit_id;
    check(!cache.CanStartOperation(-1, id, skip_hash, {}, {}, false) &&
          !cache.CanStartOperation(64, id, skip_hash, {}, {}, false) && f.lookups == 0 &&
          !cache.CanStartOperation(63, 99, skip_hash, {}, {}, false) && f.lookups == 1 &&
          !cache.CanStartOperation(0, id, custom, {}, {}, false) && f.scripts.empty(),
          "preview rejects before operation predicate");
    const Arguments args{{key::x, 1}, {key::y, 2}};
    check(!cache.CanStartOperation(0, id, move_to_hash, {}, args, false) &&
          cache.CanStartOperation(0, id, move_to_hash, PlotCoord{3, 4}, args, false) &&
          !cache.CanStartOperation(0, id, move_to_hash, PlotCoord{3, -1}, args, false) &&
          cache.CanStartOperation(0, id, move_to_hash, {}, args, true), "cached plot and visibility");
    const UnitOperations api{cache};
    check(!api.CanStart(0, id, move_to_hash, args, false) &&
          api.CanStart(0, id, move_to_hash, args, true), "public preview uses the current plot");
    cache.RequestOperation(-1, id, skip_hash, {});
    cache.RequestOperation(64, id, skip_hash, {});
    check(!f.active_queries, "invalid owner before turn query");
    f.active = false;
    cache.RequestOperation(0, id, skip_hash, {});
    f.active = true;
    cache.RequestOperation(0, id, 42, {});
    cache.RequestOperation(0, id, custom, {});
    check(f.active_queries == 3 && f.messages.empty(), "inactive and failed requests not broadcast");
    cache.RequestOperation(63, 99, skip_hash, {});
    check(f.messages.size() == 1 && f.messages.back().Execute([](Id) { return true; }, cache.find)
          == Result::missing_actor && !f.pending, "broadcast precedes actor lookup");
    f.disabled.SetOperationDisabled(2, true);
    cache.RequestOperation(0, id, skip_hash, {});
    check(f.messages.size() == 2 && f.messages.back().Execute([](Id) { return true; }, cache.find)
          == Result::rejected_removed && f.pending == 1 && f.blocking == 1 && f.orders.queue.empty() &&
          f.unit.activity == awake && f.unit.remaining_q8 == 256, "predicate rejection at delivery");
    api.Request(0, id, sleep_hash, {});
    check(f.messages.back().Execute([](Id) { return true; }, cache.find) == Result::started &&
          f.unit.activity == c6::skip_turn::sleep && f.blocking == 2, "real Sleep dispatch");
}

// Selected actor in the archived Linux Skip Turn capture. Other definition
// hashes, placement facts and path contents are synthetic.
void archived_skip() {
    Fixture f;
    std::vector<Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({custom + i});
    rows[19].hash = move_to_hash;
    rows[36].hash = skip_hash;
    const Definitions defs(std::move(rows));
    Registry registry(defs);
    registry.Initialize();
    check(SkipTurn::Register(registry) && MoveTo::Register(registry), "reversed registration order");
    registry.Bind(f.context);
    f.context.disabled_operations = nullptr;
    f.unit.activity = operation;
    f.path.location = {85, 58};
    f.path.path.resize(5);
    const auto old = MoveTo::MakeRequest(f.context, 85, 58, 4104);
    check(old.runtime_id == 19 && old.flags == 4104 && old.parameters->modifiers == 4104,
          "loaded Move To identity");
    f.orders.queue.emplace_back(old, 591, awake, -1);
    const Cache cache{registry, f.cache.turn_active, f.cache.broadcast, f.cache.find};
    RequestUnitOperation(cache, 0, f.context.unit_id, skip_hash, {});
    check(f.messages.size() == 1 && !f.lookups && f.events.empty() && f.orders.queue.size() == 1,
          "delivery deferred");
    const auto& message = f.messages.front();
    check(message.mode == InsertMode::use_request && message.request == Operation{36} &&
          !message.request.append && !message.request.from_user, "observed Skip Turn request");
    check(message.Execute([](Id owner) { return owner == 0; }, cache.find) == Result::started &&
          f.unit.activity == 75236491 && f.unit.formation == 16842764 && f.unit.remaining_q8 == 256 &&
          f.orders.automation == -1 && f.orders.timer == 0 && f.orders.queue.empty() &&
          f.path.path.empty() && f.path.location == PlotCoord{-9999, -9999} && f.blocking == 1,
          "archived final actor and path fields");
    using E = EventType;
    check(f.events == std::vector<Event>{
        {E::activity, 0, 1797587246}, {E::deactivated, 0, 1477390184, 1}, {E::emptied},
        {E::inserted, 0, 36}, {E::activity, 0, 1225574625}, {E::started, 0x2c681908, 0},
        {E::activity, 0, 75236491}, {E::deactivated, 0, 745019656, 0}, {E::emptied}},
        "archived nine unit reports in order");
}

} // namespace

int main() {
    try {
        definitions();
        registration();
        requests();
        queue();
        admission();
        archived_skip();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
