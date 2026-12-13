#include "c6/messages.hpp"
#include "c6/city_command_requests.hpp"
#include "c6/civics_commands.hpp"
#include "c6/deal_messages.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/player_operation_requests.hpp"
#include "c6/unit_commands.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::messages;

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
    auto done = PlayerTurnComplete::CreateMessage();
    check(done->player == -1 && done->reason == 0xb6fa1284 && !done->GetUnreadiesTurn() &&
          PlayerTurnComplete::GetInstanceName() == "PlayerTurnComplete", "player completion defaults");
    PlayerTurnComplete plain{8};
    check(plain.player == 8 && plain.reason == done->reason, "standard subtype");
    plain.Init(4, 0x720b6468);
    const PlayerTurnComplete forced{4, 0x720b6468};
    check(Encode(plain) == Encode(forced) && Encode(plain) == words({0xd7c02786, 4, 0x720b6468}),
          "player and reason order");
    std::istringstream wire(Encode(plain));
    message_stream::SetFromBuffer(wire, Codec{}, *done);
    check(done->player == 4 && done->reason == plain.reason, "forced request round trip");
    auto round = GameTurnComplete::CreateMessage();
    check(round->player == -1 && round->GetInstanceName() == "GameTurnComplete", "game completion defaults");
    round->Init(2);
    check(Encode(*round) == words({0x1bdb4f5c, 2}), "game completion body");
    std::istringstream game(words({56}));
    round->SetFromBufferBody(game);
    check(round->player == 56, "read sender");
    auto unready = PlayerTurnUnready::CreateMessage();
    check(unready->GetInstanceName() == "PlayerTurnUnready" && Encode(*unready) == words({0xe8a26b84, UINT32_MAX}),
          "unready defaults");
    std::istringstream player(words({5}));
    unready->SetFromBufferBody(player);
    check(unready->player == 5, "unready body");
    auto update = GameUpdate::CreateMessage();
    update->Init(7, true, 0);
    check(update->GetInstanceName() == "GameUpdate" && !update->GetUnreadiesTurn() &&
          Encode(*update) == words({0x5851cc3b, 7, 1}) + char(1), "zero count raised by Init");
    std::istringstream data(Encode(GameUpdate{3, false, 8}));
    message_stream::SetFromBuffer(data, Codec{}, *update);
    check(update->count == 8 && !update->force && update->player == 3, "game update round trip");
    std::istringstream zero(words({0, 0}) + char(0));
    update->SetFromBufferBody(zero);
    check(!update->count, "stream read preserves raw count");
}

void session_messages() {
    auto verify = [](const auto& message, std::string_view name, std::string defaults, std::string bytes) {
        auto decoded = message.CreateMessage();
        check(message.GetInstanceName() == name && !message.GetUnreadiesTurn() &&
              Encode(*decoded) == defaults && Encode(message) == bytes, "session packet fields");
        std::istringstream input(bytes);
        message_stream::SetFromBuffer(input, Codec{}, *decoded);
        check(Encode(*decoded) == bytes, "session packet round trip");
    };
    verify(PlayerConnectionChange{3, true, false}, "PlayerConnectionChange",
           words({0xcf97acd9, UINT32_MAX}) + char(0) + char(0), words({0xcf97acd9, 3}) + char(1) + char(0));
    verify(PlayerSwap{4, 2}, "PlayerSwap", words({0x05498ea9, UINT32_MAX, UINT32_MAX}),
           words({0x05498ea9, 4, 2}));
    verify(PlayerSnapshotStatus{0, false, 3, true}, "PlayerSnapshotStatus",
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
    auto unpause = GamePaused::CreateMessage();
    check(!unpause->paused && !unpause->GetUnreadiesTurn() && unpause->GetInstanceName() == "GamePaused",
          "pause defaults");
    const auto bytes = Encode(GamePaused{true});
    check(bytes == words({0x49b42291}) + char(1), "one pause byte");
    GamePaused decoded;
    std::istringstream in(bytes);
    message_stream::SetFromBuffer(in, Codec{}, decoded);
    decoded.Execute(state);
    manager.QueueMessage(0, bytes);
    manager.QueueMessage(0, Encode(*unpause));
    manager.ProcessMessages();
    check(changes == std::vector<bool>{true, false} && !state.IsPaused(), "suppress redundant pause");
}

void registration() {
    struct Prototype {
        Hash type;
        std::vector<Hash>* released = nullptr;
        ~Prototype() { if (released) released->push_back(type); }
        std::unique_ptr<Prototype> CreateMessage(int& calls, std::vector<Hash>& log) const {
            ++calls;
            return std::make_unique<Prototype>(type + 1, &log);
        }
    };
    deals::Context deals;
    std::vector<Hash> released;
    Manager manager;
    int calls = 0;
    manager.RegisterMessage(Prototype{42}, calls, released);
    auto& first = manager.GetMessage<Prototype>(43);
    manager.RegisterMessage(Prototype{43}, calls, released);
    check(calls == 1 && first.type == 43 && &first == &manager.GetMessage<Prototype>(43) &&
          manager.Registered() == 1, "duplicate check uses prototype, insertion uses created hash");

    auto city = city_command_requests::Message::CreateMessage();
    check(city->type == 0x346b0a13 && city->target.owner == -1 && city->target.id == UINT32_MAX,
          "city command factory creates a fresh target");

    manager.RegisterMessage(Prototype{UINT32_MAX - 1}, calls, released);
    manager.RegisterMessage(Prototype{0}, calls, released);
    manager.Initialize();
    check(released == std::vector<Hash>{1, 43, UINT32_MAX}, "release instances in unsigned hash order");
    check(manager.Registered() == 19 &&
          manager.GetMessage<PlayerRetire>(0xf0580a78).player == -1 &&
          manager.GetMessage<PlayerTurnComplete>(0xd7c02786).reason == 0xb6fa1284 &&
          manager.GetMessage<GameTurnComplete>(0x1bdb4f5c).player == -1 &&
          manager.GetMessage<PlayerTurnUnready>(0xe8a26b84).player == -1 &&
          manager.GetMessage<skip_turn::UnitOperation>(0x8c0f3f36).owner == -1 &&
          manager.GetMessage<unit_commands::UnitCommand>(0x493830af).owner == -1 &&
          manager.GetMessage<city_operations::Message>(0x7ce9adc2).owner == -1 &&
          manager.GetMessage<city_command_requests::Message>(0x346b0a13).target == city->target &&
          manager.GetMessage<player_operations::Message>(0xc45de12f).owner == -1 &&
          manager.GetMessage<civics_commands::Message>(0xe57882af).player == -1 &&
          manager.GetMessage<DiplomacyStatement>(0xa4172391).from == -1 &&
          manager.GetMessage<DiplomacySession>(0x08a6cf5f).actor == -1 &&
          manager.GetMessage<DiplomacyAction>(0xa797ad1c).from == -1 &&
          manager.GetMessage<deal_messages::DiplomacyDeal>(0xf06250e4).from == -1 &&
          manager.GetMessage<PlayerConnectionChange>(0xcf97acd9).player == -1 &&
          manager.GetMessage<PlayerSwap>(0x05498ea9).other == -1 &&
          manager.GetMessage<PlayerSnapshotStatus>(0xe7bf0d7f).snapshot == -1 &&
          manager.GetMessage<GameUpdate>(0x5851cc3b).player == -1 &&
          !manager.GetMessage<GamePaused>(0x49b42291).paused, "all XP2 factories run during initialization");
    auto& deal = manager.DealMessage(deals);
    check(&deal.proposal.context == &deals && &manager.DealMessage(deals) == &deal,
          "bind the deal world once");

    auto& pause = manager.GetMessage<GamePaused>(GamePaused::type);
    manager.QueueMessage(1, Encode(GamePaused{true}));
    bool unbound = false;
    try { manager.ProcessMessages(); } catch (const std::logic_error&) { unbound = true; }
    check(unbound && manager.HasPendingMessages() && !pause.paused, "unbound receiver retains packet");
    PauseState first_state, second_state;
    manager.BindPause(first_state);
    manager.ProcessMessages();
    check(first_state.paused && pause.paused, "delivery updates registered object");
    manager.BindPause(second_state);
    manager.QueueMessage(1, Encode(GamePaused{false}));
    manager.ProcessMessages();
    check(&manager.GetMessage<GamePaused>(GamePaused::type) == &pause && !pause.paused && first_state.paused,
          "rebinding replaces only the receiver");

    pause.paused = true;
    manager.Initialize();
    check(!manager.GetMessage<GamePaused>(GamePaused::type).paused, "reinitialize replaces instances");
}

void delivery() {
    Manager manager;
    manager.Initialize();
    check(manager.Registered() == 19 && !manager.HasPendingMessages() && !manager.IsExecutingMessage(),
          "stock XP2 registrations");
    const BaseMessage prototype{123, "test"};
    manager.RegisterMessage(prototype);
    check(manager.Registered() == 20 && prototype.GetHash() == 123 && prototype.name == "test",
          "custom registration");
    Hash value = 0;
    std::vector<Hash> events;
    manager.Bind(123, {[&](std::istream& in) {
        Hash type;
        message_stream::Read(in, type);
        message_stream::Read(in, value);
        check(type == 123 && !manager.IsExecutingMessage(), "rewind before deserialization");
    }, [&] {
        check(manager.IsExecutingMessage() && manager.HasPendingMessages(), "execution bracket");
        events.push_back(value);
        if (value == 1) manager.QueueMessage(42, words({123, 3}));
    }});
    manager.RegisterMessage(prototype);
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
    check(!manager.Registered() && !manager.HasPendingMessages(), "release handlers and packets");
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
    void BroadcastGameTurnComplete(GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

void action_requests() {
    Manager manager;
    Processor turns;
    turns.local_player = 5;
    Effects effects;
    Context context{manager, turns, effects};
    std::vector<action::Notice> notices;
    context.notify = [&](const action::Notice& notice) {
        check(notice.recipient == 5, "local notification recipient");
        notices.push_back(notice);
    };
    context.world_builder = true;
    context.RequestAction(action::host_changed, 3);
    context.world_builder = false;
    context.RequestAction(action::host_changed, -1);
    check(notices.empty(), "host change requires explicit player outside World Builder");
    context.RequestAction(action::host_changed, 3);
    context.RequestAction(action::host_migration, -1);
    context.RequestAction(action::mod_status, 1, {{0xd04fb732, 3u}, {0x9789ca06, 9u}});
    context.RequestAction(action::mod_status, 4);
    check(notices.size() == 4 && notices[0].type == 0x48f3b58c && notices[0].player == 3 &&
          notices[1].type == 0xb6299d35 && notices[1].parameters.empty() &&
          notices[2].type == 0x22b21ce1 && notices[2].player == 1 && notices[2].downloaded == 3 &&
          notices[2].total == 9 && notices[2].parameters.empty() &&
          !notices[3].downloaded && !notices[3].total, "host and mod notifications");

    using Cloud = action::Notice::Cloud;
    using Bytes = std::vector<std::uint8_t>;
    notices.clear();
    context.RequestAction(action::cloud_status, 0,
                          {{0xcfcadc3e, std::string{"A"}}, {0xf4eda5cb, 42u}, {0x6065b5cf, 1u}});
    context.RequestAction(action::cloud_status, 3, {{action::cloud_kind, 2u}});
    context.RequestAction(action::cloud_status, 2, {{action::cloud_kind, 9u}, {action::cloud_name, 7u}});
    context.RequestAction(action::cloud_status, -1);
    context.RequestAction(action::cloud_unseen_complete, 4,
                          {{action::cloud_name, Bytes{'A', 0, 'B'}}, {action::cloud_id, 42u}});
    const player_operations::Parameters supplied{{0xb7e81d78, 42u, {}, true}, {0xca3a1440, std::string{"A"}}};
    const player_operations::Parameters defaults{{0xb7e81d78, UINT32_MAX, {}, true}, {0xca3a1440, std::string{}}};
    check(notices.size() == 5 && notices[0].type == 0xd3e96b9d && notices[0].cloud == Cloud::your_turn &&
          notices[0].parameters == supplied && notices[1].cloud == Cloud::game_ready &&
          notices[1].parameters == defaults && notices[2].cloud == Cloud::none &&
          notices[2].parameters == defaults && notices[3].cloud == Cloud::none &&
          notices[3].parameters == defaults && notices[4].type == 0xf089a5f9 &&
          notices[4].player == 4 && notices[4].parameters == supplied &&
          !manager.HasPendingMessages(), "cloud notices preserve signed ID, name and key order");

    player_operations::Value reason = Bytes{'N', 'O', 'N', 'E', 0, 'x'};
    check(GetNumberOrHash(&reason) == 0xb6fa1284, "character bytes stop at first NUL");
    reason = player_operations::Array{7};
    check(!GetNumberOrHash(&reason), "integer array converts to zero");
    std::vector<std::string> sent;
    context.broadcast = [&](std::string_view bytes) { sent.emplace_back(bytes); };
    context.RequestAction(action::swap, -1, {{action::other_player, reason}});
    context.RequestAction(action::pause, 2, {{action::paused, std::string{"true"}}});
    context.RequestAction(action::end_turn, -1, {{action::subtype, reason}});
    check(sent == std::vector{Encode(PlayerSwap{5, 0}), Encode(GamePaused{false}),
                              Encode(PlayerTurnComplete{5, 0})}, "present array vs absent scalar");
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
    MessageEntry entry;
    entry.sender = 1;
    entry.extra = 58;
    entry.bytes = "abc";
    MessageEntry copy(entry);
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
        delivery();
        action_requests();
        records();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Exports::Context
// XP2 test 0x2c7c760
void test_0x2c7c760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c760";
}
// XP2 test 0x2c7c7c0
void test_0x2c7c7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c7c0";
}
// XP2 test 0x2c7c880
void test_0x2c7c880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c880";
}
// XP2 test 0x2c7c8d0
void test_0x2c7c8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c8d0";
}
// XP2 test 0x2c7c960
void test_0x2c7c960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c960";
}
// XP2 test 0x2c7c9a0
void test_0x2c7c9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c9a0";
}
// XP2 test 0x2c7c7a0
void test_0x2c7c7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c7a0";
}
// XP2 test 0x2c7c9b0
void test_0x2c7c9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c9b0";
}
// XP2 test 0x2c7c9d0
void test_0x2c7c9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c9d0";
}
// XP2 test 0x2c7c9e0
void test_0x2c7c9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c9e0";
}
// XP2 test 0x2c7e3d0
void test_0x2c7e3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e3d0";
}
// XP2 test 0x2c7e3f0
void test_0x2c7e3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e3f0";
}
// XP2 test 0x2c7e410
void test_0x2c7e410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e410";
}
// XP2 test 0x2c7e430
void test_0x2c7e430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e430";
}
// XP2 test 0x2c7e450
void test_0x2c7e450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e450";
}
// XP2 test 0x2c7c810
void test_0x2c7c810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c810";
}
// XP2 test 0x2c7c820
void test_0x2c7c820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c820";
}
// XP2 test 0x2c7c830
void test_0x2c7c830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c830";
}
// XP2 test 0x2c7ca70
void test_0x2c7ca70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ca70";
}
// XP2 test 0x2c7ca80
void test_0x2c7ca80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ca80";
}
// XP2 test 0x2c7cab0
void test_0x2c7cab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cab0";
}
// XP2 test 0x2c7cae0
void test_0x2c7cae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cae0";
}
// XP2 test 0x2c7cb40
void test_0x2c7cb40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cb40";
}
// XP2 test 0x2c7cb90
void test_0x2c7cb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cb90";
}
// XP2 test 0x2c7cbd0
void test_0x2c7cbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cbd0";
}
// XP2 test 0x2c7cc40
void test_0x2c7cc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cc40";
}
// XP2 test 0x2c7cc80
void test_0x2c7cc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cc80";
}
// XP2 test 0x2c7cd00
void test_0x2c7cd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cd00";
}
// XP2 test 0x2c7cd50
void test_0x2c7cd50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cd50";
}
// XP2 test 0x2c7cdc0
void test_0x2c7cdc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cdc0";
}
// XP2 test 0x2c7ce10
void test_0x2c7ce10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ce10";
}
// XP2 test 0x2c7ce50
void test_0x2c7ce50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ce50";
}
// XP2 test 0x2c7ced0
void test_0x2c7ced0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ced0";
}
// XP2 test 0x2c7ce90
void test_0x2c7ce90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ce90";
}
// XP2 test 0x2c7cf10
void test_0x2c7cf10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cf10";
}
// XP2 test 0x2c7cf50
void test_0x2c7cf50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cf50";
}
// XP2 test 0x2c7cf90
void test_0x2c7cf90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cf90";
}
// XP2 test 0x2c7cfd0
void test_0x2c7cfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7cfd0";
}
// XP2 test 0x2c7d030
void test_0x2c7d030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d030";
}
// XP2 test 0x2c7d080
void test_0x2c7d080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d080";
}
// XP2 test 0x2c7d090
void test_0x2c7d090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d090";
}
// XP2 test 0x2c7d0b0
void test_0x2c7d0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d0b0";
}
// XP2 test 0x2c7d1c0
void test_0x2c7d1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d1c0";
}
// XP2 test 0x2c7d0d0
void test_0x2c7d0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d0d0";
}
// XP2 test 0x2c7d120
void test_0x2c7d120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d120";
}
// XP2 test 0x2c7d170
void test_0x2c7d170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d170";
}
// XP2 test 0x2c7d220
void test_0x2c7d220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d220";
}
// XP2 test 0x2c7d230
void test_0x2c7d230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d230";
}
// XP2 test 0x2c7d240
void test_0x2c7d240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d240";
}
// XP2 test 0x2c7d2b0
void test_0x2c7d2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d2b0";
}
// XP2 test 0x2c7d2e0
void test_0x2c7d2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d2e0";
}
// XP2 test 0x2c7d290
void test_0x2c7d290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d290";
}
// XP2 test 0x2c7d2f0
void test_0x2c7d2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d2f0";
}
// XP2 test 0x2c7d300
void test_0x2c7d300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d300";
}
// XP2 test 0x2c7d3d0
void test_0x2c7d3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d3d0";
}
// XP2 test 0x2c7d3e0
void test_0x2c7d3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d3e0";
}
// XP2 test 0x2c7d280
void test_0x2c7d280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d280";
}
// XP2 test 0x2c7d410
void test_0x2c7d410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d410";
}
// XP2 test 0x2c7d440
void test_0x2c7d440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7d440";
}
// XP2 test 0x2c7c9f0
void test_0x2c7c9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c9f0";
}
// XP2 test 0x2c7ca00
void test_0x2c7ca00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7ca00";
}
// XP2 test 0x2c7e480
void test_0x2c7e480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e480";
}
// XP2 test 0x2c7e4a0
void test_0x2c7e4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e4a0";
}
// XP2 test 0x2c7e4e0
void test_0x2c7e4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7e4e0";
}
// XP2 test 0x2c7c6b0
void test_0x2c7c6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c6b0";
}
// XP2 test 0x2c7c690
void test_0x2c7c690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c690";
}
// XP2 test 0x2c7c6d0
void test_0x2c7c6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c6d0";
}
// XP2 test 0x2c7c870
void test_0x2c7c870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c870";
}
// XP2 test 0x2c7c680
void test_0x2c7c680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c680";
}
// XP2 test 0x2c7c6a0
void test_0x2c7c6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GamePaused
// XP2 test 0x2d231c0
void test_0x2d231c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d231c0";
}
// XP2 test 0x2d23190
void test_0x2d23190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d23190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameUpdate
// XP2 test 0x2d23770
void test_0x2d23770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d23770";
}
// XP2 test 0x2d23730
void test_0x2d23730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d23730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::MessageEntry
// XP2 test 0x2d25470
void test_0x2d25470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d25470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerConnectionChange
// XP2 test 0x2d26ba0
void test_0x2d26ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d26ba0";
}
// XP2 test 0x2d26b60
void test_0x2d26b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d26b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerRetire
// XP2 test 0x2d270b0
void test_0x2d270b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d270b0";
}
// XP2 test 0x2d27080
void test_0x2d27080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d27080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSnapshotStatus
// XP2 test 0x2d27700
void test_0x2d27700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d27700";
}
// XP2 test 0x2d27680
void test_0x2d27680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d27680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSwap
// XP2 test 0x2d27a10
void test_0x2d27a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d27a10";
}
// XP2 test 0x2d279e0
void test_0x2d279e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d279e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Manager
// XP2 test 0x2d5dfc0
void test_0x2d5dfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5dfc0";
}
// XP2 test 0x290d890
void test_0x290d890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d890";
}
// XP2 test 0x2d5e0e0
void test_0x2d5e0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e0e0";
}
// XP2 test 0x2d5e170
void test_0x2d5e170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e170";
}
// XP2 test 0x2d5e1f0
void test_0x2d5e1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e1f0";
}
// XP2 test 0x2d5e180
void test_0x2d5e180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e180";
}
// XP2 test 0x2d5ea40
void test_0x2d5ea40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5ea40";
}
// XP2 test 0x2d5ea50
void test_0x2d5ea50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5ea50";
}
// XP2 test 0x2d5e200
void test_0x2d5e200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e200";
}
// XP2 test 0x2d5e210
void test_0x2d5e210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e210";
}
// XP2 test 0x2d5e220
void test_0x2d5e220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e220";
}
// XP2 test 0x2d5e230
void test_0x2d5e230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e230";
}
// XP2 test 0x2d5e240
void test_0x2d5e240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e240";
}
// XP2 test 0x2d5e160
void test_0x2d5e160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e160";
}
// XP2 test 0x2d414b0
void test_0x2d414b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d414b0";
}
// XP2 test 0x2d41710
void test_0x2d41710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d41710";
}
// XP2 test 0x2d41970
void test_0x2d41970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d41970";
}
// XP2 test 0x2d41bd0
void test_0x2d41bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d41bd0";
}
// XP2 test 0x2d420a0
void test_0x2d420a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d420a0";
}
// XP2 test 0x2d41e30
void test_0x2d41e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d41e30";
}
// XP2 test 0x2d42090
void test_0x2d42090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d42090";
}
// XP2 test 0x2d5e270
void test_0x2d5e270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e270";
}
// XP2 test 0x2d5e2f0
void test_0x2d5e2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e2f0";
}
// XP2 test 0x2d5e9f0
void test_0x2d5e9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e9f0";
}
// XP2 test 0x2d5e350
void test_0x2d5e350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e350";
}
// XP2 test 0x2d5e4f0
void test_0x2d5e4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e4f0";
}
// XP2 test 0x2d5e5a0
void test_0x2d5e5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e5a0";
}
// XP2 test 0x2d5e5e0
void test_0x2d5e5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e5e0";
}
// XP2 test 0x2d5e620
void test_0x2d5e620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e620";
}
// XP2 test 0x2d5e960
void test_0x2d5e960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e960";
}
// XP2 test 0x2d5e2d0
void test_0x2d5e2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e2d0";
}
// XP2 test 0x2d5ea20
void test_0x2d5ea20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5ea20";
}
// XP2 test 0x2d5ea60
void test_0x2d5ea60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5ea60";
}
// XP2 test 0x2d420b0
void test_0x2d420b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d420b0";
}
// XP2 test 0x2d5ea90
void test_0x2d5ea90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5ea90";
}
// XP2 test 0x2d5e6f0
void test_0x2d5e6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e6f0";
}
// XP2 test 0x2d5e4e0
void test_0x2d5e4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e4e0";
}
// XP2 test 0x2d5e440
void test_0x2d5e440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e440";
}
// XP2 test 0x2d5e730
void test_0x2d5e730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e730";
}
// XP2 test 0x2d5e670
void test_0x2d5e670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d5e670";
}
#endif // XP2 scaffold
