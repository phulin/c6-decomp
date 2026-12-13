#include "c6/messages.hpp"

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
        delivery();
        records();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
