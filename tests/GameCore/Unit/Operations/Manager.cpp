#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Simulation/Movement/Unit.hpp"
#include "GameCore/Formation/State.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "Serialization/MessageStream.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

using namespace Simulation::UnitOperations;
using namespace Simulation::SkipTurn;
using Simulation::PlotCoord;

constexpr Hash sleep_hash = 0xfd89387a;
constexpr Hash custom = 0x80543210;

void check(bool condition, const char* what) {
    if (!condition) throw std::runtime_error(what);
}

void definitions() {
    GameCore::Definition::District district;
    GameCore::Definition::UnitOperation item{0xa5500042};
    item.operation_type = "UNITOPERATION_SPY";
    item.target_district = &district;
    item.base_probability = 81;
    item.level_change = 19;
    item.enemy_change = -17;
    item.enemy_level_change = -3;
    check(item.GetTypeName() == item.operation_type.c_str() && item.GetOperationType() == item.GetTypeName() &&
          item.GetTargetDistrictReference() == &district && item.GetOperationTypeHash() == item.hash &&
          item.GetBaseProbability() == 81 && item.GetLevelProbChange() == 19 &&
          item.GetEnemyProbChange() == -17 && item.GetEnemyLevelProbChange() == -3 &&
          Definitions({item}).GetCount() == 1 && !Definitions({}).GetCount(), "operation fields");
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

struct Tracked : GameCore::Unit::Operations::BaseHandler {
    std::vector<int>& deaths;
    int marker;
    Tracked(Hash hash, std::vector<int>& deaths, int marker)
        : GameCore::Unit::Operations::BaseHandler(hash), deaths(deaths), marker(marker) {}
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
    check(registry.SlotCount() == 3 && registry.GetHandlerFromHash(sleep_hash) == view.GetHandler(2)
          && deaths.size() == 1, "reset preserves registrations");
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
          GameCore::Unit::Operations::SkipTurn::Register(registry) && !GameCore::Unit::Operations::MoveTo::Register(registry), "registration by class");
    registry.Uninitialize();
    check(deaths == std::vector{1, 2, 4, 3} && registry.SlotCount() == 0 &&
          !registry.GetHandlerFromHash(custom) && !view.GetHandlerFromHash(skip_hash),
          "ordered teardown and map clear");
    registry.Initialize();
    check(registry.SlotCount() == 3 && !registry.GetHandler(2), "empty slots after teardown");
    registry.Register(std::make_unique<Tracked>(custom, deaths, 5));
    registry.Initialize();
    check(registry.SlotCount() == 3 && !view.GetHandler(0) && view.GetHandlerIDFromHash(custom) == -1 &&
          deaths == std::vector{1, 2, 4, 3, 5}, "initialize releases handlers before sizing slots");
    {
        auto owned = Registry::CreateComponent(rows);
        check(!owned->parent && owned->active && !owned->SlotCount(), "fresh operation component");
        owned->Initialize();
        owned->Register(std::make_unique<Tracked>(custom, deaths, 6));
        std::unique_ptr<GameCore::Game::Component::IInstance> component = std::move(owned);
    }
    check(deaths == std::vector{1, 2, 4, 3, 5, 6}, "game component destruction releases handlers");
}

void xp2_registration() {
    constexpr Hash remove = 0xd1fde2e6, pillage = 0x4885d724, script = 0xa590ba46;
    const Definitions rows({{pillage}, {remove}, {script}, {custom}});
    std::vector<int> deaths;
    Registry registry(rows);
    registry.Initialize();
    registry.RegisterAvailable();
    check(!registry.GetHandler(0) && !registry.GetHandler(1) && !registry.GetHandler(2),
          "standalone registration omits handlers without worlds");
    Worlds worlds{};
    worlds.factory = [&](Hash hash, bool replacement) -> std::unique_ptr<GameCore::Unit::Operations::BaseHandler> {
        if (hash == remove) return std::make_unique<Tracked>(hash, deaths, replacement ? 3 : 1);
        if (hash == pillage && !replacement) return std::make_unique<Tracked>(hash, deaths, 2);
        return nullptr;
    };
    registry.RegisterXP2(worlds);
    check(deaths == std::vector{1, 2} && dynamic_cast<Tracked&>(*registry.GetHandler(1)).marker == 3 &&
          registry.GetHandlerHash(0) == pillage && registry.GetHandlerHash(2) == script &&
          !registry.GetHandler(3), "both base handlers released, absent definitions stay empty");
    Request out{};
    check(!registry.MakeRequest(pillage, {}, out) && out.runtime_id == 0 &&
          !registry.MakeRequest(script, {}, out) && out.runtime_id == 2,
          "unbound handler retains definition ID and rejects requests");
    bool rejected = false;
    try { (void)registry.MakeParameters(0); } catch (const std::logic_error&) { rejected = true; }
    check(rejected, "unavailable operation has no parameter reader");
    registry.Uninitialize();
    check(deaths == std::vector{1, 2, 3}, "ordered replacement destruction");
    worlds.factory = [](Hash, bool) { return std::make_unique<GameCore::Unit::Operations::BaseHandler>(custom); };
    rejected = false;
    try { registry.RegisterXP2(worlds); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && !registry.GetHandlerFromHash(custom), "mismatched external handler rejected");
}

struct Veto : GameCore::Unit::Operations::BaseHandler {
    Veto() : GameCore::Unit::Operations::BaseHandler(custom) {}
    bool MakeRequestFromArguments(const Arguments&, Request& out) const override {
        out.flags = -8;
        return false;
    }
    Id GetTimeToComplete(const GameCore::Unit::Operations::Manager& m) const override { return m.context.turn; }
};

struct Fixture : Effects {
    Definitions rows{{{custom, true}, {move_to_hash}, {skip_hash, true}, {sleep_hash, true}}};
    Registry registry{rows};
    Disabled disabled{rows, std::vector<bool>(rows.size())};
    Context context{0, 15794187, 0, -1, 591, -1, -1, true, true, true, false, false, true, true, 1, 1};
    GameCore::Map::IInstance map{12, 10, true, false};
    Simulation::Movement::Unit unit{};
    Operations orders{};
    GameCore::Pathfinder::ResultNodeArray path{};
    GameCore::Formation::Instance group{};
    FormationState formation{group, {1, 2}, [&](auto) { return &manager; }};
    GameCore::Unit::Operations::Manager manager{unit, orders, &path, context, *this, &formation};
    std::vector<Id> scripts;
    std::vector<Event> events;
    std::vector<GameCore::Messages::UnitOperation> messages;
    int active_queries = 0, lookups = 0, pending = 0, blocking = 0;
    bool active = true;
    Cache cache{registry,
        [&](Id) { ++active_queries; return active; },
        [&](const GameCore::Messages::UnitOperation& m) { messages.push_back(m); },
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
    check(GameCore::Unit::Operations::MoveTo::Create()->GetHash() == move_to_hash && GameCore::Unit::Operations::SkipTurn::Create()->GetHash() == skip_hash &&
          GameCore::Unit::Operations::MoveTo::GetOperationType(f.context) == 1 && GameCore::Unit::Operations::SkipTurn::GetOperationType(f.context) == 2 &&
          GameCore::Unit::Operations::Sleep::GetOperationType(f.context) == 3, "created and bound handlers");
    const auto skip = GameCore::Unit::Operations::SkipTurn::MakeRequest(f.context);
    check(skip == Operation{2} && !skip.append && !skip.from_user, "Skip Turn defaults");
    GameCore::Unit::Operations::BaseHandler base(custom);
    check(!base.MakeParameters() && !base.CanStart(f.manager, {}, {}, true) &&
          !base.GetTargetPlot(f.manager, {}) && base.GetTimeToComplete(f.manager) == 0 &&
          r.GetTimeToComplete(0, f.manager) == 591, "default handler and time override");
    GameCore::SharedParameters::SingleLocation location;
    check(location.Read({{Key::x, 9}, {Key::y, UINT32_MAX}}) &&
          location.target == PlotCoord{9, -1}, "signed coordinate bits");
    check(GameCore::SharedParameters::SingleLocation::Read({{7, 8}}, 7, 8, location.target) &&
          location.target == PlotCoord{-9999, -9999} &&
          GameCore::SharedParameters::SingleLocation::Read({{7, 8}, {8, 4}}, 7, 8, location.target) &&
          location.target == PlotCoord{8, 4}, "pair lookup with custom keys");
    const auto p = GameCore::Unit::Operations::MoveTo{}.MakeParameters();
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
    check(r.MakeRequest(move_to_hash, {{Key::modifiers, 0x80000000}, {Key::flags, UINT32_MAX},
          {Key::directive, 7}, {Key::x, 3}, {Key::y, 6}}, out) && out.runtime_id == 1 &&
          out.flags == -1 && out.directive == 7 && out.parameters->target == PlotCoord{3, 6} &&
          out.parameters->modifiers == INT32_MIN && out.append && out.from_user, "typed move request");
    const auto old = out.parameters;
    check(GameCore::Unit::Operations::MoveTo::MakeRequest(r, {8, 9}, out) && out.parameters != old &&
          out.parameters->target == PlotCoord{8, 9} && out.parameters->modifiers == 0 &&
          out.flags == -1 && out.directive == 7, "coordinate overload");
    const Definitions empty({});
    Registry absent(empty);
    const auto saved = out;
    check(!GameCore::Unit::Operations::MoveTo::MakeRequest(absent, {}, out) && out == saved, "missing coordinate handler");
    GameCore::Messages::UnitOperation message{};
    message.Init(3, 9, out, InsertMode::prepend);
    out.flags = 8;
    check(message.owner == 3 && message.unit == 9 && message.request.flags == -1 &&
          message.request.parameters == out.parameters && message.request.from_user &&
          message.request.append && message.mode == InsertMode::prepend && message.GetUnreadiesTurn(),
          "message copies request and shares parameters");
}

std::string words(std::initializer_list<Hash> fields) {
    std::string bytes;
    for (Hash word : fields)
        for (int i = 0; i < 32; i += 8) bytes += static_cast<char>(word >> i);
    return bytes;
}

void streams() {
    Fixture f;
    Codec codec{f.registry};
    auto message = Simulation::Test::CreateMessage(GameCore::Messages::UnitOperation{});
    check(message->type == 0x8c0f3f36 && std::string_view(message->name) == GameCore::Messages::UnitOperation::GetInstanceName() &&
          std::string_view(message->name) == "UnitOperation" && message->owner == -1 && !message->component_type &&
          message->unit == UINT32_MAX && message->request.runtime_id == -1, "operation constructor");
    auto move = GameCore::Unit::Operations::MoveTo::MakeRequest(f.context, 85, 58, 4104);
    move.append = move.from_user = true;
    move.directive = 3;
    move.parameters->modifiers = -5;
    message->Init(4, 15794187, move, InsertMode::prepend);
    std::stringstream bytes;
    Simulation::MessageStream::PutInBuffer(bytes, codec, *message);
    check(bytes.str() == words({0x8c0f3f36, 0x10004, 15794187, 1, 3, 4104,
                                1, 85, 58, 0xfffffffb, 3}), "Move To packet");
    GameCore::Messages::UnitOperation decoded;
    Simulation::MessageStream::SetFromBuffer(bytes, codec, decoded);
    const auto& order = decoded.request;
    check(decoded.owner == 4 && decoded.component_type == 1 && decoded.unit == 15794187 &&
          decoded.mode == InsertMode::prepend && order.runtime_id == 1 && order.directive == 3 &&
          order.flags == 4104 && !order.append && !order.from_user &&
          order.parameters != move.parameters && order.parameters->target == PlotCoord{85, 58} &&
          order.parameters->modifiers == -5, "decoded metadata and typed location");
    std::stringstream scalar;
    Codec::WriteType(scalar, -2);
    Codec::WriteDirective(scalar, -3);
    Codec::WriteMode(scalar, InsertMode::clear);
    check(Codec::ReadType(scalar) == -2 && Codec::ReadDirective(scalar) == -3 &&
          Codec::ReadMode(scalar) == InsertMode::clear, "raw request enums");
    std::stringstream bare;
    Codec::WriteRequest(bare, GameCore::Unit::Operations::SkipTurn::MakeRequest(f.context));
    codec.ReadRequest(bare, decoded.request);
    check(!order.parameters && order.runtime_id == 2 && order.directive == -1 &&
          bare.str() == words({2, UINT32_MAX, 0}), "bare request without sentinel");

    std::vector<GameCore::Unit::Operations::Node> queue{{move, 591, awake, -1}, {2, 592, operation, 4}};
    std::stringstream archive;
    codec.WriteQueue(archive, queue);
    check(archive.str() == words({1, 2, move_to_hash, 2, 3, 4104, 591, awake, UINT32_MAX,
          1, 85, 58, 0xfffffffb, skip_hash, 2, UINT32_MAX, 0, 592, operation, 4, 0}),
          "queue stores hashes and saved activity with null sentinel");
    const Definitions reversed({{skip_hash}, {move_to_hash}});
    Registry other{reversed};
    other.Initialize();
    other.RegisterAvailable();
    Codec receiver{other};
    std::vector<GameCore::Unit::Operations::Node> loaded{{9, 1, 2, 3}};
    receiver.ReadQueue(archive, loaded);
    check(loaded.size() == 3 && loaded.front().runtime_id == 9 && loaded[1].runtime_id == 1 &&
          loaded[1].directive == 3 && loaded[1].push_turn == 591 && loaded[1].previous_activity == awake &&
          loaded[1].parameters->modifiers == -5 && loaded[1].parameters->target == PlotCoord{85, 58} &&
          loaded[2] == GameCore::Unit::Operations::Node{0, 592, operation, 4}, "append in order and rebind the Skip Turn slot");
    std::stringstream body;
    const auto& skip = *other.GetHandler(0);
    GameCore::Unit::Operations::Node restored;
    check(skip.Write(body, loaded[2]) && skip.Read(body, restored) &&
          restored.previous_activity == operation && restored.previous_automation == 4 &&
          restored.push_turn == 592 && !restored.parameters, "current node");
    std::istringstream legacy(words({1, 7, 12, 31, 55}));
    check(skip.Read(legacy, restored) && restored.directive == 7 && restored.flags == 12 &&
          restored.previous_activity == UINT32_MAX && restored.previous_automation == -1 &&
          legacy.peek() == EOF, "legacy node omits saved state and consumes ignored marker");
    std::istringstream short_node(words({1, 1, move_to_hash, 2, 0}));
    bool failed = false;
    try { receiver.ReadQueue(short_node, loaded); }
    catch (const std::runtime_error&) { failed = true; }
    check(failed && loaded.size() == 3, "no partial node on short payload");
    std::stringstream missing;
    receiver.WriteQueue(missing, {{5, 1, 2, 3}});
    check(missing.str() == words({1, 1}), "missing handler omits the entry after writing count");
    std::istringstream unknown(words({1, 1, custom}));
    receiver.ReadQueue(unknown, loaded);
    check(loaded.size() == 3, "unknown hash adds no node");
}

void queue() {
    Fixture f;
    auto& m = f.manager;
    auto& q = m.GetQueue();
    check(&std::as_const(m).GetQueue() == &f.orders.queue && &q == &f.orders.queue &&
          !m.GetNodeData(-1) && !f.orders.GetAt(0) && m.GetTargetPlot() == f.map.GetPlot(1, 2),
          "empty queue fallback");
    q.emplace_back(GameCore::Unit::Operations::MoveTo::MakeRequest(f.context, 2, 3, 1));
    q.emplace_back(GameCore::Unit::Operations::MoveTo::MakeRequest(f.context, 4, 5, 2));
    q.emplace_back(GameCore::Unit::Operations::SkipTurn::MakeRequest(f.context));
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

struct Probe : PreviewHandler {
    using PreviewHandler::PreviewHandler;
    mutable std::weak_ptr<Parameters> last;
    std::function<bool(const Operation&, PlotCoord, bool, Results*)> inspect;
    std::shared_ptr<Parameters> MakeParameters() const override {
        auto params = std::make_shared<GameCore::SharedParameters::SingleLocation>();
        last = params;
        return params;
    }
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Operation& op, std::optional<PlotCoord> plot,
                  bool visible, Results* out) const override {
        return inspect(op, plot.value(), visible, out);
    }
};

void cache_preview() {
    Fixture f;
    const auto id = f.context.unit_id;
    const Arguments args{{Key::flags, 5}, {Key::x, 8}, {Key::y, 9}};
    Results results;
    results.scalars[10] = -1;
    auto& cache = f.cache;
    bool held = false;
    int locks = 0;
    Probe* live = nullptr;
    cache.game_core_lock = [&](bool acquire) {
        check(acquire != held && (!live || live->last.expired()), "lock surrounds request lifetime");
        held = acquire;
        if (held) ++locks;
    };
    cache.find = [&](Id owner, Hash key) -> GameCore::Unit::Operations::Manager* {
        check(held && owner == 0, "lookup after lock");
        return key == id ? &f.manager : nullptr;
    };
    check(!cache.CanStartOperation(64, id, custom, {}, args, false, &results) && !locks &&
          !cache.CanStartOperation(0, id + 1, custom, {}, args, false, &results) && locks == 1 && !held &&
          !cache.CanStartOperation(0, id, custom, {}, args, false, &results) && locks == 2 && !held &&
          results.scalars.at(10) == -1 && f.scripts.empty(), "cache rejection and release order");
    auto probe = std::make_unique<Probe>(custom);
    live = probe.get();
    probe->inspect = [&](const Operation& op, PlotCoord plot, bool visible, Results* out) {
        check(held && out == &results && out->scalars.at(10) == -1 && visible &&
              op.flags == 5 && op.parameters->target == PlotCoord{8, 9} && plot == PlotCoord{2, 4},
              "forward caller map, converted request, visibility and resolved plot");
        out->arrays[11] = {1, 4};
        return false;
    };
    f.registry.Register(std::move(probe));
    f.registry.Bind(f.context);
    check(!cache.CanStartOperation(0, id, custom, PlotCoord{14, 4}, args, true, &results) &&
          !held && locks == 3 && results.arrays.at(11) == std::vector<Hash>{1, 4} &&
          f.scripts == std::vector{0}, "failed handler retains output without an active turn query");
    live->inspect = [&](const Operation&, PlotCoord plot, bool visible, Results* out) {
        return held && !visible && !out && plot == f.orders.location;
    };
    check(cache.CanStartOperation(0, id, custom, PlotCoord{0, -1}, {}, false) && !held &&
          locks == 4 && !f.active_queries, "missing plot falls back and null results stay null");
    f.orders.timer = 1;
    check(!cache.CanStartOperation(0, id, custom, {}, {}, false, &results) && !held &&
          locks == 5 && f.scripts.size() == 2, "manager guards apply inside lock");
    f.orders.timer = 0;
    live->inspect = [](const Operation&, PlotCoord, bool, Results*) -> bool {
        throw std::invalid_argument("invalid preview input");
    };
    bool failed = false;
    try { (void)cache.CanStartOperation(0, id, custom, {}, args, false, &results); }
    catch (const std::invalid_argument&) { failed = true; }
    check(failed && live->last.expired() && locks == 6 && held,
          "exception destroys the request and skips the normal release callback");
}

void public_preview() {
    Fixture f;
    Results results;
    const GameCore::Exports::UnitOperations api{f.cache};
    auto probe = std::make_unique<Probe>(custom);
    probe->inspect = [&](const Operation& op, PlotCoord plot, bool visible, Results* out) {
        check(plot == f.orders.location && op.directive == 17 && visible, "current plot and arguments");
        if (out) {
            check(out == &results, "public receiver identity");
            out->scalars[42] = 9;
        }
        return out != nullptr;
    };
    f.registry.Register(std::move(probe));
    f.registry.Bind(f.context);
    const Arguments args{{Key::directive, 17}};
    f.context.turn_active = false;
    check(api.CanStart(0, f.context.unit_id, custom, args, true, &results) &&
          results.scalars.at(42) == 9 && !api.CanStart(0, f.context.unit_id, custom, args, true) &&
          !api.CanStart(0, f.context.unit_id, custom, args, false, &results) &&
          f.scripts == std::vector{0, 0}, "public preview preserves null results and visibility");
}

void cycling_results() {
    Fixture f;
    const Definitions rows{{{custom, true}, {custom + 1, true}, {move_to_hash},
                            {skip_hash, true}, {sleep_hash, true}}};
    Registry registry(rows);
    registry.Initialize();
    std::vector<Id> attempts;
    Id allow = 3;
    for (Id index : {4, 3, 2, 0}) {
        auto probe = std::make_unique<Probe>(rows.At(index)->hash);
        probe->inspect = [&, index](const Operation& op, PlotCoord plot, bool visible, Results* out) {
            check(op == Operation{index} && plot == f.orders.location && !visible &&
                  out && *out == Results{}, "fresh operation and output for every cycling check");
            attempts.push_back(index);
            out->arrays[21] = {42};
            return index == allow;
        };
        registry.Register(std::move(probe));
    }
    registry.Bind(f.context);
    check(registry.HoldCycling(f.manager) && attempts == std::vector{0, 3} && f.scripts == attempts,
          "skip gaps and nonholding slots and stop on success");
    allow = -1;
    attempts.clear();
    f.scripts.clear();
    check(!registry.HoldCycling(f.manager) && attempts == std::vector{0, 3, 4} && f.scripts == attempts,
          "all rejected with fresh results");
    f.context.turn_active = false;
    check(!registry.HoldCycling(f.manager) && attempts.size() == 3 && f.scripts == attempts,
          "cycling observes the full manager turn gate");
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
    const Arguments args{{Key::x, 1}, {Key::y, 2}};
    check(!cache.CanStartOperation(0, id, move_to_hash, {}, args, false) &&
          cache.CanStartOperation(0, id, move_to_hash, PlotCoord{3, 4}, args, false) &&
          !cache.CanStartOperation(0, id, move_to_hash, PlotCoord{3, -1}, args, false) &&
          cache.CanStartOperation(0, id, move_to_hash, {}, args, true), "cached plot and visibility");
    const GameCore::Exports::UnitOperations api{cache};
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
          f.unit.activity == Simulation::SkipTurn::sleep && f.blocking == 2, "real Sleep dispatch");
}

// Selected actor in the archived Linux Skip Turn capture. Other definition
// hashes, placement facts and path contents are synthetic.
void archived_skip() {
    Fixture f;
    std::vector<GameCore::Definition::UnitOperation> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({custom + i});
    rows[19].hash = move_to_hash;
    rows[36].hash = skip_hash;
    const Definitions defs(std::move(rows));
    Registry registry(defs);
    registry.Initialize();
    check(GameCore::Unit::Operations::SkipTurn::Register(registry) && GameCore::Unit::Operations::MoveTo::Register(registry), "reversed registration order");
    registry.Bind(f.context);
    f.context.disabled_operations = nullptr;
    f.unit.activity = operation;
    f.path.location = {85, 58};
    f.path.path.resize(5);
    const auto old = GameCore::Unit::Operations::MoveTo::MakeRequest(f.context, 85, 58, 4104);
    check(old.runtime_id == 19 && old.flags == 4104 && old.parameters->modifiers == 4104,
          "loaded Move To identity");
    std::stringstream saved;
    Codec{registry}.WriteQueue(saved, {{old, 591, awake, -1}});
    check(saved.str().size() == 52, "one queued Move To");
    Codec{registry}.ReadQueue(saved, f.orders.queue);
    const Cache cache{registry, f.cache.turn_active, f.cache.broadcast, f.cache.find};
    RequestUnitOperation(cache, 0, f.context.unit_id, skip_hash, {});
    check(f.messages.size() == 1 && !f.lookups && f.events.empty() && f.orders.queue.size() == 1,
          "delivery deferred");
    const auto& message = f.messages.front();
    check(message.mode == InsertMode::use_request && message.request == Operation{36} &&
          !message.request.append && !message.request.from_user, "observed Skip Turn request");
    // core-component-execute-3.json, matching SHA-256 for Queue and Receive.
    Codec codec{registry};
    std::stringstream packet;
    Simulation::MessageStream::PutInBuffer(packet, codec, message);
    check(packet.str() == words({0x8c0f3f36, 65536, 15794187, 36, UINT32_MAX, 0, 0}),
          "archived Skip Turn packet");
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    delivery.BindUnitOperations(cache, [&](Id owner) {
        check(delivery.IsExecutingMessage(), "owner check inside receive");
        return owner == 0;
    });
    delivery.QueueMessage(0, packet.str());
    check(delivery.HasPendingMessages() && !f.lookups && f.events.empty(), "deferred message");
    delivery.ProcessMessages();
    check(!delivery.HasPendingMessages() &&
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
        xp2_registration();
        requests();
        streams();
        queue();
        cache_preview();
        public_preview();
        cycling_results();
        admission();
        archived_skip();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2275be0 UnitOperation::UnitOperation
// XP2 test 0x22816d0 UnitOperation::~UnitOperation
// XP2 test 0x2281770 UnitOperation::~UnitOperation

// XP2 test 0x2c94280 UnitOperations::operator delete
// XP2 test 0x2c94290 UnitOperations::operator new
// XP2 test 0x2c942a0 UnitOperations::UnitOperations
// XP2 test 0x2c942c0 UnitOperations::~UnitOperations
// XP2 test 0x2c942d0 UnitOperations::QueryInterface
// XP2 test 0x2c94330 UnitOperations::Destroy
// XP2 test 0x2c943a0 UnitOperations::IncrementReference
// XP2 test 0x2c943b0 UnitOperations::DecrementReference

// XP2 test 0x2d51df0 SingleLocation::toString
// XP2 test 0x2d52030 SingleLocation::~SingleLocation
// XP2 test 0x2d7e580 SingleLocation::SingleLocation
