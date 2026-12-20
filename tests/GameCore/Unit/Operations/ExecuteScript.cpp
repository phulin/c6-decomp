#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

// XP2 test 0x2d9d130 ExecuteScript::GetOperationType

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/Operations/ExecuteScript.hpp"
#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Messages/OrderRoundtrip.hpp"

#include <stdexcept>
#include <sstream>
#include "Serialization/Stream.hpp"

namespace {
namespace ops = Simulation::SkipTurn;
namespace cmd = Simulation::UnitCommands;
namespace po = Simulation::PlayerOperations;
namespace lua = GameCore::Lua;
namespace api = GameCore::Interfaces;
using GameCore::Utilities::MakeHash;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct PlayerScript : GameCore::Player::Operations::ExecuteScript {
    using ExecuteScript::ExecuteScript;
    using ExecuteScript::TryScriptCallback;
};

struct OperationScript : GameCore::Unit::Operations::ExecuteScript {
    using ExecuteScript::ExecuteScript;
    using ExecuteScript::TryScriptCallback;
};

struct Host : lua::Host, api::IEngineUtility1, api::IScriptSystem1, api::IScriptSystemArgs1 {
    void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override { throw std::logic_error("unexpected cache event"); }
    void BeginEventBlock(unsigned) override { throw std::logic_error("unexpected block"); }
    void EndEventBlock(unsigned) override { throw std::logic_error("unexpected block"); }
    lua_State* CreateLuaThread(const char*, bool) override { throw std::logic_error("unexpected create"); }
    void FreeLuaThread(lua_State*) override { throw std::logic_error("unexpected free"); }
    void ExposeStateToTuner(lua_State*) override { throw std::logic_error("unexpected expose"); }
    bool LoadFile(lua_State*, const wchar_t*) override { throw std::logic_error("unexpected load"); }
    bool FileExists(const wchar_t*, bool) override { throw std::logic_error("unexpected lookup"); }
    unsigned int GetGameplayScriptCount() override { return 0; }
    const wchar_t* GetGameplayScript(unsigned int) override { throw std::logic_error("unexpected path"); }
    int queries = 0;
    api::IScriptSystem1& GetScriptSystem() override { return *this; }
    api::IEngineUtility1& GetEngineUtility() override { ++queries; return *this; }
    bool held = true, live = false, called = true, returned = false;
    std::vector<int> numbers;
    const po::Parameters* player_map = nullptr;
    const lua::Parameters* unit_map = nullptr;
    std::vector<std::string> calls;
    std::string trace;
    std::function<void()> during;

    api::IScriptSystemArgs1* CreateArgs() override {
        check(!live, "previous arguments still live");
        live = true;
        trace += 'C';
        numbers.clear();
        unit_map = nullptr;
        player_map = nullptr;
        return this;
    }
    void DestroyArgs(api::IScriptSystemArgs1* args) override {
        check(live && args == this, "destroy the same arguments once");
        trace += 'D';
        live = false;
    }
    void Push(int number) override { numbers.push_back(number); trace += 'I'; }
    void Push(const po::Parameters& map) override { player_map = &map; trace += 'P'; }
    void Push(const lua::Parameters& map) override { unit_map = &map; trace += 'U'; }
    bool HasGameCoreLock() override { trace += '?'; return held; }
    void ReleaseGameCoreLock() override { check(held, "release"); trace += '-'; held = false; }
    void GetGameCoreLock() override { check(!held, "reacquire"); trace += '+'; held = true; }
    bool CallHook(const char* name, api::IScriptSystemArgs1* args, bool& value) override {
        check(live && args == this && !value, "hook arguments and initial value");
        trace += 'H';
        calls.emplace_back(name);
        if (during) during();
        value = returned;
        return called;
    }
};

void utility() {
    Host host;
    struct Services : GameCore::Context::Globals {
        using Globals::ms_pkEngineUtility;
        using Globals::ms_pkScriptSystem;
    };
    check(!Services::GetEngineUtility() && !Services::GetScriptSystem(), "no host services");
    Services::ms_pkEngineUtility = &host;
    Services::ms_pkScriptSystem = &host;
    check(Services::GetEngineUtility() == &host && Services::GetScriptSystem() == &host,
          "borrow engine and script services");
    Services::ms_pkScriptSystem = nullptr;
    Services::ms_pkEngineUtility = nullptr;
    bool value = false;
    host.called = false;
    host.returned = true;
    check(!lua::Utility::CallHook(host, host, "ScenarioCommand_Study", host.CreateArgs(), value)
          && value && host.held && host.queries == 3 && host.trace == "C?-H+", "restore lock even when dispatch fails");
    host.DestroyArgs(&host);
    value = false;
    host.held = false;
    host.called = true;
    check(lua::Utility::CallHook(host, host, "ScenarioCommand_Study", host.CreateArgs(), value)
          && value && !host.held && host.queries == 4 && host.trace.ends_with("DC?H"), "no ownership change without lock");
    host.DestroyArgs(&host);
}

void player_order() {
    struct Reports : po::Effects {
        std::string trace;
        void ReportOperation(int id, unsigned operation) override {
            check(id == 5 && operation == unsigned(po::Operation::execute_script), "report script order");
            trace += 'R';
        }
        void UpdateEndTurnBlockingState(int id) override {
            check(id == 5, "update acting player");
            trace += 'B';
        }
    } effects;
    Host host;
    GameCore::Player::Operations::Manager registry;
    po::Factories factories;
    factories.BindScript(host);
    registry.Initialize(factories);
    po::Manager manager{registry, effects, 5, true, true, true, false};
    const po::Parameters input{{0x7ab4c6ad, std::string("OnPlayerCommandSetObjectState"), "OnStart"},
                               {77, po::Array{1, 0xffffffff}, "values", true}};
    GameCore::Player::Operations::Request request;
    request.mode = 19;
    check(manager.MakeRequest(po::Operation::execute_script, input, request) &&
          request.mode == 19 && request.parameters == input, "registered player script");
    auto received = Simulation::Test::RoundTripPlayerOrder(manager, request);
    request.parameters.clear();
    manager.player = 4;
    received->Execute(manager);
    check(host.calls.empty() && effects.trace.empty(), "wrong owner cannot execute the script");
    manager.player = 5;
    host.during = [&] {
        check(host.numbers == std::vector{5} && host.player_map && *host.player_map == input &&
              host.player_map != &received->request.parameters, "script receives owned decoded parameters");
        effects.trace += 'S';
    };
    received->Execute(manager);
    check(effects.trace == "SRB" && !host.live && host.held &&
          host.calls == std::vector<std::string>{"OnPlayerCommandSetObjectState"},
          "script hook completes before reporting and turn blocking");
}

void player() {
    Host host;
    PlayerScript script(host);
    GameCore::Player::Operations::Request request;
    po::Parameters input{{0x7ab4c6ad, std::string{}, "OnStart"}, {77, po::Array{1, 2}}};
    check(script.CanStart(true, &input) && script.CanStart(false, nullptr) &&
          !script.MakeRequest(5, input, nullptr), "player preview and null request");
    check(!script.TryScriptCallback("OnStart"), "absent player hook");
    script.parameters = input;
    check(!script.TryScriptCallback("OnStart") && host.trace.empty(), "empty name skips allocation");
    input[0x7ab4c6ad] = std::string("OnPlayerCommandSetObjectState");
    request.mode = 19;
    check(script.MakeRequest(5, input, &request) && request.type == po::Operation::execute_script &&
          request.mode == 19 && request.parameters == input, "copy player request and preserve mode");
    input.clear();
    script.Initialize(5, request);
    request.parameters.clear();
    check(script.TryScriptCallback("OnStart") && host.trace == "CIP?-H+D" &&
          host.numbers == std::vector{5} && host.player_map == &script.parameters &&
          std::get<po::Array>(host.player_map->at(77)) == po::Array{1, 2},
          "player success overrides false hook result and preserves typed data");
    host.called = false;
    check(!script.TryScriptCallback("OnStart"), "failed player dispatch");
    host.returned = true;
    check(script.TryScriptCallback("OnStart"), "failed dispatch preserves hook output");
    script.Start();
    check(host.calls.size() == 4 && host.calls.back() == "OnPlayerCommandSetObjectState" &&
          !host.live, "player start key");
}

struct Fixture : Host, ops::Effects {
    GameCore::Unit::Instance record{3, 2, 0xfffffffe};
    Simulation::Movement::Unit mover{};
    GameCore::Formation::Instance formation{};
    ops::FormationState group{formation, {2, 3}, {}};
    ops::Context context{record.owner, record.id, 1, -1, 10, 5, 6, true, true, true,
                         false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    GameCore::Unit::Operations::Manager manager{mover, record.operations, &cache, context, *this, &group};
    cmd::Actor actor{manager, record};
    std::vector<ops::Event> events;
    Fixture() {
        record.operations.location = {2, 3};
        mover.remaining_q8 = 256;
        mover.activity = ops::awake;
        mover.formation = 2;
    }
    void Send(int owner, Simulation::Movement::Id id, ops::Event event) override {
        check(owner == record.owner && id == record.id, "event component");
        trace += 'E';
        events.push_back(event);
    }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
};

void registered_streams() {
    using Command = GameCore::Unit::Commands::ExecuteScript;
    using Operation = GameCore::Unit::Operations::ExecuteScript;
    Fixture f;
    Simulation::Test::ConstructionFixture world;
    GameCore::XP2::Unit::Commands::Manager commands;
    GameCore::Unit::Commands::Request request;
    cmd::Values input;
    input.strings[0x7ab4c6ad] = {"Study"};
    input.arrays[8] = {2, -1};
    check(!commands.MakeRequest(0x4d75cf01, input, request), "missing script command");
    Command::Register(commands, f);
    check(commands.MakeRequest(0x4d75cf01, input, request), "script command registration");
    auto& command = dynamic_cast<Command::ClassParameters&>(*request.parameters);
    command.modifiers = 0x80000001u;
    std::stringstream bytes;
    Serialization::OStream out{bytes, world.defs, {}};
    Serialization::IStream in{bytes, world.defs, {}};
    check(command.Write(out) && bytes.str()[0] == 2 && bytes.str()[8] == 5, "command version and name length");
    Command::ClassParameters copy;
    check(copy.Read(in) && copy.sFunctionName == "Study" && copy.modifiers == command.modifiers &&
          copy.kParameters.values == command.kParameters.values, "command parameter stream");
    cmd::Codec codec{commands};
    std::stringstream packet;
    codec.WriteRequest(packet, request);
    GameCore::Unit::Commands::Request decoded;
    codec.ReadRequest(packet, decoded);
    request.parameters.reset();
    commands.Start(f.actor, decoded);
    check(f.calls == std::vector<std::string>{"Study"} &&
          std::get<po::Array>(f.unit_map->values.at(8)).back() == UINT32_MAX, "decoded command dispatch");

    Simulation::UnitOperations::Definitions empty({});
    Simulation::UnitOperations::Registry absent(empty);
    check(!Operation::Register(absent, f, world.game), "missing script operation definition");
    Simulation::UnitOperations::Definitions rows({{Operation::GetOperationHash()}});
    Simulation::UnitOperations::Registry registry(rows);
    check(Operation::Register(registry, f, world.game), "script operation registration");
    auto* handler = registry.GetHandler(0);
    auto payload = handler->MakeParameters();
    auto& operation = dynamic_cast<Operation::ClassParameters&>(*payload);
    operation.modifiers = -3;
    operation.kParameters = copy.kParameters;
    std::stringstream saved;
    Serialization::OStream writer{saved, world.defs, {}};
    Serialization::IStream reader{saved, world.defs, {}};
    check(operation.Write(writer) && saved.str()[0] == 1 && saved.str()[8] == 1, "operation map follows modifiers");
    GameCore::Unit::Operations::Node node;
    node.runtime_id = 0;
    node.parameters = registry.MakeParameters(0);
    auto& restored = dynamic_cast<Operation::ClassParameters&>(*node.parameters);
    check(restored.Read(reader) && restored.modifiers == -3 &&
          restored.kParameters.values == operation.kParameters.values, "operation parameter stream");
    f.context.registry = &registry;
    ops::StartData start;
    handler->Start(f.manager, node, start);
    check(f.calls == std::vector<std::string>{"Study", "Study"}, "decoded operation dispatch");
    std::istringstream truncated(saved.str().substr(0, 11));
    try {
        restored.ReadStream(truncated);
        check(false, "truncated map accepted");
    } catch (const std::runtime_error&) {
        check(!truncated, "short map read");
    }
}

void command() {
    using Script = GameCore::Unit::Commands::ExecuteScript;
    Fixture f;
    Script script(f);
    GameCore::Unit::Commands::Request request;
    check(!script.CanStart(nullptr, request, true, nullptr), "null command actor");
    script.Start(nullptr, request);
    f.manager.formation = nullptr;
    check(!script.CanStart(f.actor, request, false, nullptr), "command needs formation");
    f.manager.formation = &f.group;
    f.mover.activity = ops::sleep;
    f.mover.remaining_q8 = 0;
    check(script.CanStart(f.actor, request, true, nullptr), "command ignores activity and moves");
    request.parameters = script.MakeParameters();
    auto& p = dynamic_cast<Script::ClassParameters&>(*request.parameters);
    script.Start(f.actor, request);
    check(!p.modifiers && f.trace.empty(), "empty command name");
    lua::Parameters typed;
    typed.values[0x7ab4c6ad] = std::string("ScenarioCommand_Study");
    typed.values[0xd98081f5] = std::string("ScenarioCommand_Minister");
    typed.values[0x4e0f1ae7] = std::string("UNIT_SCOUT");
    check(p.Read(typed), "read command");
    typed.values.clear();
    script.Start(f.actor, request);
    check(f.calls.back() == "ScenarioCommand_Minister" && f.trace == "CIIU?-H+ED" &&
          f.numbers == std::vector{3, -2} && f.unit_map == &p.kParameters &&
          f.events == std::vector<ops::Event>{{cmd::command_started, 0x4d75cf01, 0,
                                               static_cast<int>(MakeHash("UNIT_SCOUT"))}},
          "PARAM_NAME takes precedence, report after relock before release");
    cmd::Values input;
    std::string name = "ScenarioCommand_Study";
    input.strings[0xd98081f5] = {""};
    input.strings[0x7ab4c6ad] = {name};
    input.scalars[0x4e0f1ae7] = -9;
    input.arrays[10] = {1, -1};
    check(script.MakeRequest(input, request), "command request adapter");
    name.clear();
    f.returned = true;
    script.Start(f.actor, request);
    check(f.calls.back() == "ScenarioCommand_Study" && f.events.back().first == 1 &&
          f.events.back().second == -9 &&
          std::get<po::Array>(f.unit_map->values.at(10)).back() == UINT32_MAX,
          "fallback owns name and retains signed argument bits");
    f.called = false;
    script.Start(f.actor, request);
    check(f.events.size() == 2 && !f.live, "failed dispatch suppresses command report");
    f.called = true;
    input.scalars.clear();
    input.strings[0x7ab4c6ad] = {"ScenarioCommand_Study"};
    script.MakeRequest(input, request);
    script.Start(f.actor, request);
    check(f.events.back().second == 0, "missing number defaults to zero");
}

void operation() {
    Fixture f;
    Simulation::Test::ConstructionFixture world;
    world.game.local_observer = 3;
    Simulation::UnitOperations::Definitions definitions({{0xa590ba46}});
    Simulation::UnitOperations::Registry registry(definitions);
    auto handler = std::make_unique<OperationScript>(f, world.game);
    auto& script = *handler;
    check(script.GetOperationHash() == 0xa590ba46 && registry.Register(std::move(handler)),
          "register one handler with its native hash");
    f.context.registry = &registry;
    GameCore::Unit::Operations::Node node;
    node.runtime_id = 0;
    check(!script.CanStart(nullptr, node, {}, false), "null operation actor");
    f.manager.formation = nullptr;
    check(!script.CanStart(f.manager, node, {}, true), "operation requires formation");
    f.manager.formation = &f.group;
    f.mover.activity = ops::sleep;
    check(!script.CanStart(f.manager, node, {}, true), "human must be awake");
    f.context.unit_human = false;
    check(script.CanStart(f.manager, node, {}, false), "AI bypasses activity");
    f.mover.remaining_q8 = 0;
    check(!script.CanStart(f.manager, node, {}, true), "AI still needs movement");
    f.mover.remaining_q8 = 256;
    f.context.unit_human = true;
    f.mover.activity = ops::awake;
    check(script.CanStart(f.manager, node, {}, false), "awake human");
    node.parameters = script.MakeParameters();
    auto* p = script.EditParameters(node.parameters.get());
    check(!p->modifiers && script.GetParameters(p) == p && !script.EditParameters(nullptr) &&
          !script.GetParameters(nullptr), "operation parameter views");
    check(!script.TryScriptCallback(f.manager, node, "OnStart"), "missing operation key");
    lua::Parameters input;
    input.values[0x7ab4c6ad] = std::string{};
    check(p->Read(input) && !script.TryScriptCallback(f.manager, node, "OnStart") &&
          f.trace.empty(), "empty operation hook");
    input.values[0x7ab4c6ad] = std::string("start");
    input.values[0x9fa25682] = std::string("update");
    input.values[0xfabe78af] = std::string("complete");
    input.values[0x4834943e] = 2u;
    check(p->Read(input), "read typed operation");
    input.values.clear();
    f.during = [&] { f.record.operations.location = {4, 5}; };
    check(!script.TryScriptCallback(f.manager, node, "OnStart") && f.trace == "CIIUHED" &&
          f.unit_map == &p->kParameters && f.numbers == std::vector{3, -2} &&
          f.events.front().location == Simulation::PlotCoord{4,5} &&
          static_cast<unsigned>(f.events.front().type) == 0xb6b48d9c,
          "direct hook preserves false and reports current location before releasing arguments");
    f.returned = true;
    f.called = false;
    check(script.TryScriptCallback(f.manager, node, "OnStart") && f.events.size() == 1,
          "dispatch status gates reporting separately from return value");
    f.called = true;
    world.game.local_observer = 1;
    ops::StartData start;
    start.remove = true;
    script.Start(f.manager, node, start);
    check(start.remove && f.calls.back() == "start" && f.events.size() == 1,
          "hidden owner suppresses report");
    ops::ProcessingData data;
    data.action = true;
    check(!script.Update(f.manager, node, data) && f.calls.back() == "update" && data.action,
          "update returns base result");
    data.done = true;
    check(!script.CheckComplete(f.manager, node, data) && !data.done && data.segment_done &&
          !script.TurnStartCheck(nullptr), "first segment and tick");
    check(!script.CheckComplete(f.manager, node, data) && !data.done, "one tick short");
    f.record.operations.queue.push_back(node);
    Simulation::TurnUnit turn{f.mover, f.record.health, f.record.operations};
    Simulation::UnitStart pass;
    pass.actors.emplace(f.record.id, Simulation::UnitStartActor{turn, f.manager});
    pass.TurnStartCheck(f.record.id);
    check(f.record.operations.queue.size() == 1, "registered handler tick retains front");
    f.mover.activity = ops::operation;
    world.game.local_observer = 1000;
    f.during = [&] { check(data.done && f.mover.activity == ops::operation, "done before hook"); };
    check(!script.CheckComplete(f.manager, node, data) && data.done && data.segment_done &&
          f.mover.activity == ops::awake && f.calls.back() == "complete" &&
          f.trace.ends_with("CIIUHEDE") && f.events.back().type == ops::EventType::activity,
          "completion preserves segment flag, reports and releases before waking");
    f.during = {};
    const auto count = f.calls.size();
    for (auto duration : {0u, UINT32_MAX, 1u}) {
        Simulation::UnitOperations::Arguments args;
        if (duration != 1) args.emplace(0x4834943e, duration);
        check(p->Read(args), "scalar operation input");
        script.Start(f.manager, node, start);
        script.TurnStartCheck(&f.manager);
        data = {};
        check(!script.CheckComplete(f.manager, node, data) && !data.done &&
              data.segment_done && f.calls.size() == count, "zero, negative or absent duration");
    }
}
} // namespace

int main() {
    utility();
    player();
    player_order();
    registered_streams();
    command();
    operation();
}
