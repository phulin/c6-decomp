#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <iostream>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace Simulation;
using namespace Simulation::Messages;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

std::string words(std::initializer_list<Hash> fields) {
    std::string out;
    for (Hash field : fields)
        for (int shift = 0; shift < 32; shift += 8) out += static_cast<char>(field >> shift);
    return out;
}

void turn_bodies() {
    auto done = Simulation::Test::CreateMessage(GameCore::Messages::PlayerTurnComplete{});
    check(done->player == -1 && done->reason == 0xb6fa1284 && !done->GetUnreadiesTurn() &&
          std::string_view(GameCore::Messages::PlayerTurnComplete::GetInstanceName()) == "PlayerTurnComplete", "player completion defaults");
    GameCore::Messages::PlayerTurnComplete plain{8};
    check(plain.player == 8 && plain.reason == done->reason, "standard subtype");
    plain.Init(4, 0x720b6468);
    const GameCore::Messages::PlayerTurnComplete forced{4, 0x720b6468};
    check(Encode(plain) == Encode(forced) && Encode(plain) == words({0xd7c02786, 4, 0x720b6468}),
          "player and reason order");
    std::istringstream wire(Encode(plain));
    MessageStream::SetFromBuffer(wire, Codec{}, *done);
    check(done->player == 4 && done->reason == plain.reason, "forced request round trip");
    auto round = Simulation::Test::CreateMessage(GameCore::Messages::GameTurnComplete{});
    check(round->player == -1 && std::string_view(round->GetInstanceName()) == "GameTurnComplete", "game completion defaults");
    round->Init(2);
    check(Encode(*round) == words({0x1bdb4f5c, 2}), "game completion body");
    std::istringstream game(words({56}));
    round->SetFromBufferBody(game);
    check(round->player == 56, "read sender");
    auto unready = Simulation::Test::CreateMessage(GameCore::Messages::PlayerTurnUnready{});
    check(std::string_view(unready->GetInstanceName()) == "PlayerTurnUnready" && Encode(*unready) == words({0xe8a26b84, UINT32_MAX}),
          "unready defaults");
    std::istringstream player(words({5}));
    unready->SetFromBufferBody(player);
    check(unready->player == 5, "unready body");
    auto update = Simulation::Test::CreateMessage(GameCore::Messages::GameUpdate{});
    update->Init(7, true, 0);
    check(std::string_view(update->GetInstanceName()) == "GameUpdate" && !update->GetUnreadiesTurn() &&
          Encode(*update) == words({0x5851cc3b, 7, 1}) + char(1), "zero count raised by Init");
    std::istringstream data(Encode(GameCore::Messages::GameUpdate{3, false, 8}));
    MessageStream::SetFromBuffer(data, Codec{}, *update);
    check(update->count == 8 && !update->force && update->player == 3, "game update round trip");
    std::istringstream zero(words({0, 0}) + char(0));
    update->SetFromBufferBody(zero);
    check(!update->count, "stream read preserves raw count");
}

void session_messages() {
    auto verify = [](const auto& message, std::string_view name, std::string defaults, std::string bytes) {
        auto decoded = Simulation::Test::CreateMessage(message);
        check(message.GetInstanceName() == name && !message.GetUnreadiesTurn() &&
              Encode(*decoded) == defaults && Encode(message) == bytes, "session packet fields");
        std::istringstream input(bytes);
        MessageStream::SetFromBuffer(input, Codec{}, *decoded);
        check(Encode(*decoded) == bytes, "session packet round trip");
    };
    verify(GameCore::Messages::PlayerConnectionChange{3, true, false}, "PlayerConnectionChange",
           words({0xcf97acd9, UINT32_MAX}) + char(0) + char(0), words({0xcf97acd9, 3}) + char(1) + char(0));
    verify(GameCore::Messages::PlayerSwap{4, 2}, "PlayerSwap", words({0x05498ea9, UINT32_MAX, UINT32_MAX}),
           words({0x05498ea9, 4, 2}));
    verify(GameCore::Messages::PlayerSnapshotStatus{0, false, 3, true}, "PlayerSnapshotStatus",
           words({0xe7bf0d7f, UINT32_MAX, UINT32_MAX}) + char(0) + char(0),
           words({0xe7bf0d7f, 0, 3}) + char(0) + char(1));
}

void pause_messages() {
    PauseState state;
    Manager manager;
    manager.Initialize();
    manager.BindPause(state);
    std::vector<bool> changes;
    state.changed = [&](Hash type, bool value) {
        check(type == 0x562fd140 && value == state.IsPaused(), "pause signal follows assignment");
        changes.push_back(value);
    };
    auto unpause = Simulation::Test::CreateMessage(GameCore::Messages::GamePaused{});
    check(!unpause->paused && !unpause->GetUnreadiesTurn() && std::string_view(unpause->GetInstanceName()) == "GamePaused",
          "pause defaults");
    const auto bytes = Encode(GameCore::Messages::GamePaused{true});
    check(bytes == words({0x49b42291}) + char(1), "one pause byte");
    GameCore::Messages::GamePaused decoded;
    std::istringstream in(bytes);
    MessageStream::SetFromBuffer(in, Codec{}, decoded);
    decoded.Execute(state);
    manager.QueueMessage(0, bytes);
    manager.QueueMessage(0, Encode(*unpause));
    manager.ProcessMessages();
    check(changes == std::vector<bool>{true, false} && !state.IsPaused(), "suppress redundant pause");
}

static_assert(std::is_abstract_v<GameCore::Messages::BaseMessage>);
static_assert(std::has_virtual_destructor_v<GameCore::Messages::BaseMessage>);

struct Prototype final : GameCore::Messages::BaseMessage {
    int& calls;
    std::vector<Hash>& released;
    bool instance;

    Prototype(Hash key, int& calls, std::vector<Hash>& released, bool instance = false)
        : BaseMessage(key, "test"), calls(calls), released(released), instance(instance) {}
    ~Prototype() override { if (instance) released.push_back(GetHash()); }
    BaseMessage* CreateMessage() override {
        ++calls;
        return new Prototype(GetHash() + 1, calls, released, true);
    }
    bool GetUnreadiesTurn() const override { return false; }
};

void registration() {
    Deals::Context deals;
    std::vector<Hash> released;
    Manager manager;
    int calls = 0;
    manager.RegisterMessage(Prototype{42, calls, released});
    auto& first = manager.GetMessage<Prototype>(43);
    manager.RegisterMessage(Prototype{43, calls, released});
    check(calls == 1 && first.GetHash() == 43 && &first == &manager.GetMessage<Prototype>(43) &&
          manager.Registered() == 1, "duplicate check uses prototype, insertion uses created hash");

    auto city = Simulation::Test::CreateMessage(GameCore::Messages::CityCommand{});
    check(city->GetHash() == 0x346b0a13 && std::string_view(city->name) == "CityCommand" && city->target.IsInvalid(),
          "city command factory creates a fresh target");

    manager.RegisterMessage(Prototype{UINT32_MAX - 1, calls, released});
    manager.RegisterMessage(Prototype{0, calls, released});
    manager.Initialize();
    check(released == std::vector<Hash>{1, 43, UINT32_MAX}, "release instances in unsigned hash order");
    check(manager.Registered() == 19 &&
          manager.GetMessage<GameCore::Messages::PlayerRetire>(0xf0580a78).player == -1 &&
          manager.GetMessage<GameCore::Messages::PlayerTurnComplete>(0xd7c02786).reason == 0xb6fa1284 &&
          manager.GetMessage<GameCore::Messages::GameTurnComplete>(0x1bdb4f5c).player == -1 &&
          manager.GetMessage<GameCore::Messages::PlayerTurnUnready>(0xe8a26b84).player == -1 &&
          manager.GetMessage<GameCore::Messages::UnitOperation>(0x8c0f3f36).owner == -1 &&
          manager.GetMessage<GameCore::Messages::UnitCommand>(0x493830af).owner == -1 &&
          manager.GetMessage<GameCore::Messages::CityOperation>(0x7ce9adc2).owner == -1 &&
          manager.GetMessage<GameCore::Messages::CityCommand>(0x346b0a13).target == city->target &&
          manager.GetMessage<GameCore::Messages::PlayerOperation>(0xc45de12f).owner == -1 &&
          manager.GetMessage<GameCore::Messages::CivicsCommand>(0xe57882af).player == -1 &&
          manager.GetMessage<GameCore::Messages::DiplomacyStatement>(0xa4172391).from == -1 &&
          manager.GetMessage<GameCore::Messages::DiplomacySession>(0x08a6cf5f).actor == -1 &&
          manager.GetMessage<GameCore::Messages::DiplomacyAction>(0xa797ad1c).from == -1 &&
          manager.GetMessage<GameCore::Messages::DiplomacyDeal>(0xf06250e4).from == -1 &&
          manager.GetMessage<GameCore::Messages::PlayerConnectionChange>(0xcf97acd9).player == -1 &&
          manager.GetMessage<GameCore::Messages::PlayerSwap>(0x05498ea9).other == -1 &&
          manager.GetMessage<GameCore::Messages::PlayerSnapshotStatus>(0xe7bf0d7f).snapshot == -1 &&
          manager.GetMessage<GameCore::Messages::GameUpdate>(0x5851cc3b).player == -1 &&
          !manager.GetMessage<GameCore::Messages::GamePaused>(0x49b42291).paused, "all XP2 factories run during initialization");
    auto& deal = manager.DealMessage(deals);
    check(&deal.proposal.context == &deals && &manager.DealMessage(deals) == &deal,
          "bind the deal world once");

    auto& pause = manager.GetMessage<GameCore::Messages::GamePaused>(GameCore::Messages::GamePaused::type);
    manager.QueueMessage(1, Encode(GameCore::Messages::GamePaused{true}));
    bool unbound = false;
    try { manager.ProcessMessages(); } catch (const std::logic_error&) { unbound = true; }
    check(unbound && manager.HasPendingMessages() && !pause.paused, "unbound receiver retains packet");
    PauseState first_state, second_state;
    manager.BindPause(first_state);
    manager.ProcessMessages();
    check(first_state.paused && pause.paused, "delivery updates registered object");
    manager.BindPause(second_state);
    manager.QueueMessage(1, Encode(GameCore::Messages::GamePaused{false}));
    manager.ProcessMessages();
    check(&manager.GetMessage<GameCore::Messages::GamePaused>(GameCore::Messages::GamePaused::type) == &pause && !pause.paused && first_state.paused,
          "rebinding replaces only the receiver");

    pause.paused = true;
    manager.Initialize();
    check(!manager.GetMessage<GameCore::Messages::GamePaused>(GameCore::Messages::GamePaused::type).paused, "reinitialize replaces instances");
}

void payload_lifetimes() {
    namespace msg = GameCore::Messages;
    Manager manager;
    manager.Initialize();
    auto& city = manager.GetMessage<msg::CityCommand>(msg::CityCommand::type);
    auto& build = manager.GetMessage<msg::CityOperation>(msg::CityOperation::type);
    auto& command = manager.GetMessage<msg::UnitCommand>(msg::UnitCommand::type);
    auto& operation = manager.GetMessage<msg::UnitOperation>(msg::UnitOperation::type);
    city.request.parameters = CityCommandRequests::RangeAttack::MakeParameters();
    build.request.parameters = std::make_shared<BuildParameters>();
    command.request.parameters = std::make_shared<GameCore::Unit::Commands::Upgrade::Location>();
    operation.request.parameters = std::make_shared<GameCore::SharedParameters::SingleLocation>();
    std::weak_ptr city_data = city.request.parameters;
    std::weak_ptr build_data = build.request.parameters;
    std::weak_ptr command_data = command.request.parameters;
    std::weak_ptr operation_data = operation.request.parameters;
    check(!city_data.expired() && !build_data.expired() && !command_data.expired() && !operation_data.expired(),
          "registered requests own their parameters");

    msg::DiplomacySession session{7};
    session.parameters = {{8, false}};
    session.statement = {{7, 1}};
    bool delivered = false;
    manager.BindMessage<msg::DiplomacySession>(session.type, Codec{}, [&](const auto& received) {
        delivered = received.parameters == session.parameters && received.statement == session.statement;
    });
    manager.SetRecording(true, 3);
    manager.QueueMessage(0, Encode(session));
    manager.ProcessMessages();
    check(delivered, "both session maps survive dispatch");
    manager.QueueMessage(0, Encode(session));
    manager.Uninitialize();
    std::ostringstream last;
    check(city_data.expired() && build_data.expired() && command_data.expired() && operation_data.expired() &&
          !manager.Registered() && !manager.HasPendingMessages() && !manager.WriteLastRecordQueueEntry(last),
          "virtual deletion releases requests and clears both queues");
    manager.Initialize();
    const auto& fresh = manager.GetMessage<msg::DiplomacySession>(session.type);
    check(fresh.parameters.empty() && fresh.statement.empty(), "fresh session has no previous payload");
}

void delivery() {
    std::vector<Hash> released;
    int calls = 0;
    Manager manager;
    manager.Initialize();
    check(manager.Registered() == 19 && !manager.HasPendingMessages() && !manager.IsExecutingMessage(),
          "stock XP2 registrations");
    Prototype prototype{122, calls, released};
    manager.RegisterMessage(prototype);
    check(manager.Registered() == 20 && prototype.GetHash() == 122 && std::string_view(prototype.name) == "test",
          "custom registration");
    Hash value = 0;
    std::vector<Hash> events;
    manager.Bind(123, {[&](std::istream& in) {
        Hash type;
        MessageStream::Read(in, type);
        MessageStream::Read(in, value);
        check(type == 123 && !manager.IsExecutingMessage(), "rewind before deserialization");
    }, [&] {
        check(manager.IsExecutingMessage() && manager.HasPendingMessages(), "execution bracket");
        events.push_back(value);
        if (value == 1) manager.QueueMessage(42, words({123, 3}));
    }});
    manager.RegisterMessage(Prototype{123, calls, released});
    manager.signal = [&](Hash signal) {
        check(!manager.IsExecutingMessage() && signal == 0x9ea4c222, "post-pop signal");
        events.push_back(manager.HasPendingMessages() ? 10 : 20);
    };
    manager.QueueMessage(3, {});
    check(!manager.HasPendingMessages(), "empty packet ignored");
    std::string payload = words({123, 1});
    manager.QueueMessage(3, payload);
    payload = words({123, 2});
    manager.QueueMessage(4, payload);
    manager.QueueMessage(-1, words({56789}));
    manager.ProcessMessages();
    check(events == std::vector<Hash>{1, 10, 2, 10, 10, 3, 20} && !manager.HasPendingMessages(),
          "owned bytes, FIFO, unknown hash and same-pass append");
    std::istringstream unknown(words({0xfedcba98}));
    manager.ReceiveMessage(0, unknown);
    check(unknown.tellg() == 0, "unknown message rewinds");
    manager.QueueMessage(1, words({123}));
    bool rejected = false;
    try { manager.ProcessMessages(); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected && manager.HasPendingMessages() && !manager.IsExecutingMessage(), "truncated delivery");
    manager.Uninitialize();
    check(!manager.Registered() && !manager.HasPendingMessages() && released == std::vector<Hash>{123},
          "release handlers and packets");
}

struct Effects final : TurnEffects {
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id, bool) override {}
    void DoTurn(Id) override {}
    void DoInactiveAITurn(Id) override {}
    void ReportTurn(TurnReport) override {}
    Id EndTurnBlockingState(Id, bool) override { return -1; }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override {}
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override {}
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

void action_requests() {
    Manager manager;
    GameCore::Phase::Processor turns;
    turns.local_player = 5;
    Effects effects;
    GameCore::Exports::Context context{manager, turns, effects};
    std::vector<Action::Notice> notices;
    context.notify = [&](const Action::Notice& notice) {
        check(notice.recipient == 5, "local notification recipient");
        notices.push_back(notice);
    };
    context.world_builder = true;
    context.RequestAction(Action::host_changed, 3);
    context.world_builder = false;
    context.RequestAction(Action::host_changed, -1);
    check(notices.empty(), "host change requires explicit player outside World Builder");
    context.RequestAction(Action::host_changed, 3);
    context.RequestAction(Action::host_migration, -1);
    context.RequestAction(Action::mod_status, 1, {{0xd04fb732, 3u}, {0x9789ca06, 9u}});
    context.RequestAction(Action::mod_status, 4);
    check(notices.size() == 4 && notices[0].type == 0x48f3b58c && notices[0].player == 3 &&
          notices[1].type == 0xb6299d35 && notices[1].parameters.empty() &&
          notices[2].type == 0x22b21ce1 && notices[2].player == 1 && notices[2].downloaded == 3 &&
          notices[2].total == 9 && notices[2].parameters.empty() &&
          !notices[3].downloaded && !notices[3].total, "host and mod notifications");

    using Cloud = Action::Notice::Cloud;
    using Bytes = std::vector<std::uint8_t>;
    notices.clear();
    context.RequestAction(Action::cloud_status, 0,
                          {{0xcfcadc3e, std::string{"A"}}, {0xf4eda5cb, 42u}, {0x6065b5cf, 1u}});
    context.RequestAction(Action::cloud_status, 3, {{Action::cloud_kind, 2u}});
    context.RequestAction(Action::cloud_status, 2, {{Action::cloud_kind, 9u}, {Action::cloud_name, 7u}});
    context.RequestAction(Action::cloud_status, -1);
    context.RequestAction(Action::cloud_unseen_complete, 4,
                          {{Action::cloud_name, Bytes{'A', 0, 'B'}}, {Action::cloud_id, 42u}});
    const PlayerOperations::Parameters supplied{{0xb7e81d78, 42u, {}, true}, {0xca3a1440, std::string{"A"}}};
    const PlayerOperations::Parameters defaults{{0xb7e81d78, UINT32_MAX, {}, true}, {0xca3a1440, std::string{}}};
    check(notices.size() == 5 && notices[0].type == 0xd3e96b9d && notices[0].cloud == Cloud::your_turn &&
          notices[0].parameters == supplied && notices[1].cloud == Cloud::game_ready &&
          notices[1].parameters == defaults && notices[2].cloud == Cloud::none &&
          notices[2].parameters == defaults && notices[3].cloud == Cloud::none &&
          notices[3].parameters == defaults && notices[4].type == 0xf089a5f9 &&
          notices[4].player == 4 && notices[4].parameters == supplied &&
          !manager.HasPendingMessages(), "cloud notices preserve signed ID, name and key order");

    PlayerOperations::Value reason = Bytes{'N', 'O', 'N', 'E', 0, 'x'};
    check(GetNumberOrHash(&reason) == 0xb6fa1284, "character bytes stop at first NUL");
    reason = PlayerOperations::Array{7};
    check(!GetNumberOrHash(&reason), "integer array converts to zero");
    std::vector<std::string> sent;
    context.broadcast = [&](std::string_view bytes) { sent.emplace_back(bytes); };
    context.RequestAction(Action::swap, -1, {{Action::other_player, reason}});
    context.RequestAction(Action::pause, 2, {{Action::paused, std::string{"true"}}});
    context.RequestAction(Action::end_turn, -1, {{Action::subtype, reason}});
    check(sent == std::vector{Encode(GameCore::Messages::PlayerSwap{5, 0}), Encode(GameCore::Messages::GamePaused{false}),
                              Encode(GameCore::Messages::PlayerTurnComplete{5, 0})}, "present array vs absent scalar");
}

void records() {
    Manager sender;
    sender.Initialize();
    std::vector<Id> starts;
    std::string chunks;
    sender.recording_started = [&](Id turn) { starts.push_back(turn); };
    sender.record_chunk = [&](std::string_view bytes) { chunks.append(bytes); };
    sender.SetRecording(true, 25);
    sender.SetRecording(true, 26);
    sender.QueueMessage(3, words({1}));
    sender.QueueMessage(-1, words({2, 3}));
    check(sender.IsRecording() && starts == std::vector<Id>{25} && !sender.HasPlayback(), "record transition");
    const auto first = words({3, 0, 4, 1}), second = words({UINT32_MAX, 0, 8, 2, 3});
    std::ostringstream header, counted, last;
    check(Manager::WriteRecordQueueHeader(header) && header.str() == words({1, UINT32_MAX}) &&
          chunks == header.str() + first + second, "one streaming header");
    check(sender.WriteLastRecordQueueEntry(last) && last.str() == second &&
          sender.WriteRecordQueue(counted) && counted.str() == words({1, 2}) + first + second,
          "counted and incremental streams");
    GameCore::Messages::MessageEntry entry;
    entry.sender = 1;
    entry.extra = 58;
    entry.bytes = {'a', 'b', 'c'};
    GameCore::Messages::MessageEntry copy(entry);
    entry.bytes.clear();
    std::ostringstream standalone;
    WriteRecordQueueEntry(standalone, copy);
    check(standalone.str() == words({1, 58, 3}) + "abc", "retain second word and deep-copy data");
    sender.OnSaveComplete(false);
    sender.QueueMessage(3, words({1}));
    check(chunks == header.str() + first + second + first, "failed save retains header");
    chunks.clear();
    sender.OnSaveComplete(true);
    sender.QueueMessage(-1, words({2, 3}));
    check(chunks == header.str() + second, "new header on successful save");
    sender.ClearRecordingQueue();
    check(!sender.WriteLastRecordQueueEntry(last), "empty record guard");
    sender.SetRecording(false, 27);
    std::ostringstream cleared;
    check(!sender.IsRecording() && sender.WriteRecordQueue(cleared) && cleared.str() == words({1, 0}),
          "clear recorded entries separately");
    for (const auto& bytes : {counted.str(), header.str() + first + second}) {
        Manager receiver;
        receiver.Initialize();
        std::istringstream in(bytes);
        std::istringstream future(words({2}));
        check(!receiver.ReadRecordQueue(future) && receiver.ReadRecordQueue(in) && receiver.HasPlayback() &&
              !receiver.IsPlayback() && !receiver.HasPendingMessages(), "available for playback");
        int processed = 0;
        receiver.signal = [&](Hash) { ++processed; };
        check(receiver.SetPlayback(true) && !receiver.SetPlayback(true) && receiver.IsPlayback() &&
              !receiver.HasPlayback() && receiver.HasPendingMessages(), "transfer to pending once");
        receiver.ProcessMessages();
        check(processed == 2 && !receiver.HasPendingMessages(), "both loaded packets drained");
        std::istringstream appended(words({0, 1}) + first);
        check(receiver.ReadRecordQueue(appended) && receiver.HasPendingMessages(), "playback sees new records");
        receiver.QueueMessage(0, words({4}));
        check(!receiver.HasPlayback() && receiver.SetPlayback(false), "new live packet cancels eligibility");
        receiver.Initialize();
        check(!receiver.HasPendingMessages() && !receiver.IsRecording() && !receiver.IsPlayback(), "reset");
    }
    std::istringstream short_record(words({1, 1, 0, 0, 0xffffffff}));
    bool rejected = false;
    try { sender.ReadRecordQueue(short_record); } catch (const std::runtime_error&) { rejected = true; }
    check(rejected, "oversize truncated record");
}
} // namespace

int main() {
    try {
        turn_bodies();
        session_messages();
        pause_messages();
        registration();
        payload_lifetimes();
        delivery();
        action_requests();
        records();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c7c680 Context::operator delete
// XP2 test 0x2c7c6a0 Context::operator new
// XP2 test 0x2c7c6d0 Context::Context
// XP2 test 0x2c7c760 Context::~Context
// XP2 test 0x2c7c7a0 Context::Uninitialize
// XP2 test 0x2c7c7c0 Context::QueryInterface
// XP2 test 0x2c7c810 Context::GetDLLGUID
// XP2 test 0x2c7c820 Context::GetDLLVersion
// XP2 test 0x2c7c830 Context::GetSerializationVersion
// XP2 test 0x2c7c870 Context::Destroy
// XP2 test 0x2c7c880 Context::Create
// XP2 test 0x2c7c8d0 Context::Destroy
// XP2 test 0x2c7c960 Context::DestroyAll
// XP2 test 0x2c7c9a0 Context::Initialize
// XP2 test 0x2c7c9b0 Context::IsInitialied
// XP2 test 0x2c7c9d0 Context::InitializeDatabase
// XP2 test 0x2c7c9e0 Context::ValidateDatabase
// XP2 test 0x2c7c9f0 Context::SetEngineInterface
// XP2 test 0x2c7ca00 Context::GetScriptSystemUtility
// XP2 test 0x2c7ca70 Context::GetMaxPlayers
// XP2 test 0x2c7ca80 Context::GetLocalPlayer
// XP2 test 0x2c7cab0 Context::GetLocalObserver
// XP2 test 0x2c7cae0 Context::GetGame
// XP2 test 0x2c7cb40 Context::GetGameAsynch
// XP2 test 0x2c7cb90 Context::GetCacheGame
// XP2 test 0x2c7cbd0 Context::GetMap
// XP2 test 0x2c7cc40 Context::GetCacheMap
// XP2 test 0x2c7cc80 Context::GetPlayer
// XP2 test 0x2c7cd00 Context::GetCachePlayer
// XP2 test 0x2c7cd50 Context::GetPlayerVisibilityManager
// XP2 test 0x2c7cdc0 Context::GetCachePlayerVisibilityManager
// XP2 test 0x2c7ce10 Context::GetUnitOperations
// XP2 test 0x2c7ce50 Context::GetUnitCommands
// XP2 test 0x2c7ce90 Context::GetCityCommands
// XP2 test 0x2c7ced0 Context::GetCityOperations
// XP2 test 0x2c7cfd0 Context::GetYieldManager
// XP2 test 0x2c7d030 Context::GetGameCapabilities
// XP2 test 0x2c7d080 Context::SetConfiguration
// XP2 test 0x2c7d090 Context::GetConfiguration
// XP2 test 0x2c7d0b0 Context::InitializeNewGame
// XP2 test 0x2c7d0d0 Context::ResolveScriptedValues
// XP2 test 0x2c7d120 Context::ResolveRandomValues
// XP2 test 0x2c7d170 Context::ResolveDependentValues
// XP2 test 0x2c7d1c0 Context::SetCivilizationDefaults
// XP2 test 0x2c7d220 Context::InitializeSyncRandomSeed
// XP2 test 0x2c7d230 Context::Save
// XP2 test 0x2c7d240 Context::Load
// XP2 test 0x2c7d280 Context::EnableCacheUpdates
// XP2 test 0x2c7d290 Context::OnSaveComplete
// XP2 test 0x2c7d2b0 Context::RestoreVisualState
// XP2 test 0x2c7d2e0 Context::InitializeVisualState
// XP2 test 0x2c7d2f0 Context::StartupGame
// XP2 test 0x2c7d300 Context::ShutdownGame
// XP2 test 0x2c7d3d0 Context::UpdateCache
// XP2 test 0x2c7d3e0 Context::UpdateCache
// XP2 test 0x2c7d410 Context::CachingEventPlaybackComplete
// XP2 test 0x2c7d440 Context::GetWorldBuilder
// XP2 test 0x2c7e3d0 Context::InitializeTuner
// XP2 test 0x2c7e3f0 Context::IsTunerStateLoaded
// XP2 test 0x2c7e410 Context::LoadTunerState
// XP2 test 0x2c7e430 Context::UnloadTunerState
// XP2 test 0x2c7e450 Context::UnloadAllTunerStates
// XP2 test 0x2c7e480 Context::WriteHistoryLog
// XP2 test 0x2c7e4a0 Context::SetProfileParameter
// XP2 test 0x2c7e4e0 Context::SetProfileParameters

// XP2 test 0x2d23190 GamePaused::DebugPrintBody

// XP2 test 0x2d23730 GameUpdate::DebugPrintBody

// XP2 test 0x2d26b60 PlayerConnectionChange::DebugPrintBody

// XP2 test 0x2d27080 PlayerRetire::DebugPrintBody

// XP2 test 0x2d27680 PlayerSnapshotStatus::DebugPrintBody

// XP2 test 0x2d279e0 PlayerSwap::DebugPrintBody
