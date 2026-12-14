#pragma once

#include "c6/message_stream/message_stream.hpp"
#include "c6/turn.hpp"
#include "c6/player_operations/player_operations.hpp"

#include <any>
#include <deque>
#include <sstream>

namespace c6::deals { struct Context; }
namespace c6::deal_messages { struct DiplomacyDeal; }
namespace c6::victory { class VictoryManager; }
namespace c6::unit_operations { struct Cache; }
namespace c6::unit_commands { struct Cache; struct Codec; }
namespace c6::city_operations { struct Cache; struct Codec; }
namespace c6::city_command_requests { struct World; }

namespace c6::messages {

using Id = std::int32_t;
using Hash = std::uint32_t;

struct PauseState {
    bool paused = false;
    std::function<void(Hash, bool)> changed{};
    bool IsPaused() const;
    void SetPaused(bool);
};

struct GamePaused {
    static constexpr Hash type = 0x49b42291;
    bool paused;

    GamePaused();
    explicit GamePaused(bool);
    static std::string_view GetInstanceName();
    static std::unique_ptr<GamePaused> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(PauseState&) const;

};

struct PlayerRetire {
    static constexpr Hash type = 0xf0580a78;
    Id player;

    PlayerRetire();
    explicit PlayerRetire(Id);
    void Init(Id);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerRetire> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(victory::VictoryManager&) const;

};

struct GameUpdate {
    static constexpr Hash type = 0x5851cc3b;
    Id player = -1;
    Hash count = 0;
    bool force = false;

    GameUpdate();
    GameUpdate(Id, bool, Hash);
    void Init(Id, bool, Hash);
    static std::string_view GetInstanceName();
    static std::unique_ptr<GameUpdate> CreateMessage();
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(Processor&, TurnEffects&, const std::function<void(Hash)>& notify) const;

};

struct Session {
    Processor& turns;
    TurnEffects& effects;
    std::function<void(Id)> slot_changed{};
    std::function<void(Hash, Id)> notify{}, event{};
    std::function<void(Id, bool)> connection{};
};

struct PlayerSwap {
    static constexpr Hash type = 0x05498ea9;
    Id player = -1;
    Id other = -1;

    void Execute(Session&) const;
    PlayerSwap();
    PlayerSwap(Id, Id);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerSwap> CreateMessage();
    bool GetUnreadiesTurn() const;

};

struct PlayerSnapshotStatus {
    static constexpr Hash type = 0xe7bf0d7f;
    Id player = -1;
    bool active = false;
    Id snapshot = -1;
    bool flag = false;

    void Execute(Session&) const;
    PlayerSnapshotStatus();
    PlayerSnapshotStatus(Id, bool, Id, bool);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerSnapshotStatus> CreateMessage();
    bool GetUnreadiesTurn() const;

};

struct PlayerConnectionChange {
    static constexpr Hash type = 0xcf97acd9;
    Id player = -1;
    bool connected = false;
    bool flag = false;

    void Execute(Session&) const;
    void TriggerAIUpdate(Session&) const;
    PlayerConnectionChange();
    PlayerConnectionChange(Id, bool, bool);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerConnectionChange> CreateMessage();
    bool GetUnreadiesTurn() const;

};

struct BaseMessage {
    Hash hash;
    std::string_view name;
    BaseMessage(Hash, std::string_view);
    Hash GetHash() const;
    // Allow the host to register an opaque type and supply its own receiver.
    auto CreateMessage() const { return std::make_unique<BaseMessage>(*this); }

};

struct MessageEntry {
    Id sender = -1;
    Hash extra = 0;
    std::string bytes;
    MessageEntry();
    MessageEntry(const MessageEntry&);
    MessageEntry& operator=(const MessageEntry&) = default;

};

void WriteRecordQueueEntry(std::ostream&, const MessageEntry&);

struct Codec {
    template<class Message>
    void PutInBufferBody(std::ostream& out, const Message& message) const {
        message.PutInBufferBody(out);
    }

    template<class Message>
    void SetFromBufferBody(std::istream& in, Message& message) const {
        message.SetFromBufferBody(in);
    }
};

template<class Message, class Stream = Codec>
std::string Encode(const Message& message, const Stream& stream = {}) {
    std::ostringstream out;
    message_stream::PutInBuffer(out, stream, message);
    return out.str();
}

// One manager per simulated game. Bind the receivers after initialization.
// The referenced processors, registries and gameplay state must outlive dispatch.
class Manager {
public:
    Manager() = default;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    struct Receiver {
        std::function<void(std::istream&)> read;
        std::function<void()> execute;
    };

    std::function<void(Hash)> signal{};
    std::function<void(Id)> recording_started{};
    std::function<void(std::string_view)> record_chunk{};

    void Initialize();
    void Uninitialize();
    template<class T, class... Args>
    // Linux XP2 RVA 0x2d23d60
    void RegisterMessage(const T& prototype, Args&... args) {
        if (handlers.contains(MessageHash(prototype))) return;
        std::shared_ptr<T> message = prototype.CreateMessage(args...);
        const Hash key = MessageHash(*message);
        handlers.insert_or_assign(key, Slot{std::move(message), {}});
    }

    // Borrow the registered instance until Uninitialize or a change of deal context.
    template<class T>
    T& GetMessage(Hash type) {
        return *std::any_cast<const std::shared_ptr<T>&>(handlers.at(type).instance);
    }
    deal_messages::DiplomacyDeal& DealMessage(deals::Context&);

    template<class T, class Stream, class Action>
    void BindMessage(Hash type, Stream codec, Action execute) {
        auto& message = GetMessage<T>(type);
        Bind(type, {
            [&message, codec](std::istream& in) { message_stream::SetFromBuffer(in, codec, message); },
            [&message, execute] { execute(message); }
        });
    }

    void QueueMessage(Id sender, std::string_view bytes);
    void ReceiveMessage(Id sender, std::istream&);
    void ProcessMessages();
    bool HasPendingMessages() const;
    bool IsExecutingMessage() const;

    bool IsRecording() const;
    void SetRecording(bool, Id turn);
    void ClearRecordingQueue();
    bool IsPlayback() const;
    bool SetPlayback(bool);
    bool HasPlayback() const;
    static bool WriteRecordQueueHeader(std::ostream&);
    bool WriteLastRecordQueueEntry(std::ostream&) const;
    bool WriteRecordQueue(std::ostream&) const;
    bool ReadRecordQueue(std::istream&);
    void OnSaveComplete(bool success);

    void BindTurns(Processor&, TurnEffects&, std::function<bool()> paused = {});
    void BindUnitOperations(const unit_operations::Cache&, std::function<bool(Id)> valid_owner);
    void BindUnitCommands(const unit_commands::Codec&, const unit_commands::Cache&);
    void BindCityOperations(const city_operations::Codec&, const city_operations::Cache&);
    void BindCityCommands(const city_command_requests::World&);
    void BindPlayerOperations(std::function<const player_operations::Manager*(Id)>);
    void BindSession(Session&);
    void BindPause(PauseState&);
    void BindRetirement(victory::VictoryManager&);
    void Bind(Hash, Receiver);
    std::size_t Registered() const { return handlers.size(); }

private:
    static Hash MessageHash(const BaseMessage& message) { return message.GetHash(); }
    template<class T>
    static Hash MessageHash(const T& message) { return message.type; }

    struct Slot {
        std::any instance;
        Receiver receiver;
    };
    std::shared_ptr<deals::Context> empty_deals;
    std::map<Hash, Slot> handlers;
    std::deque<MessageEntry> pending, recorded;
    bool executing = false, recording = false, playback = false;
    bool header_written = false, can_play = false;
};

namespace action {
inline constexpr Hash end_turn = 0x2cc9a6b5, unready = 0xbdab643d, retire = 0xf14e497e,
    pause = 0x6f12c218, update = 0xb186b9fb, swap = 0xdd63e281,
    connect = 0x23cabda3, disconnect = 0x41e7a9a4,
    begin_snapshot = 0xc602a4da, end_snapshot = 0x79aba4fe,
    host_migration = 0x54a274f6, host_changed = 0x7d1b3c78, mod_status = 0x81d781ca,
    cloud_status = 0x1ec6a3bf, cloud_unseen_complete = 0xc382d863;
inline constexpr Hash subtype = 0x34bfb075, paused = 0x86c5b7d8,
    force = 0xc4af951d, count = 0xef0eacf9, other_player = 0xaad94993,
    disconnect_flag = 0xf1995fd1, snapshot_type = 0xcbc644a2, snapshot_flag = 0x4726fb97,
    downloaded = 0xd04fb732, total = 0x9789ca06, cloud_name = 0xcfcadc3e,
    cloud_kind = 0x6065b5cf, cloud_id = 0xf4eda5cb;

// Formatting inputs are separate from the ordered map passed to Notification::Send.
struct Notice {
    Hash type;
    Id recipient;
    Id player = -1;
    Id downloaded = 0, total = 0;
    enum class Cloud { none, your_turn, game_ready } cloud = Cloud::none;
    player_operations::Parameters parameters{};
};
}

Hash GetNumberOrHash(const player_operations::Value*);

[[nodiscard]] bool IsWorldBuilderActive(const initialization::Configuration*) noexcept;

// Host entry points. Network transport and local notifications are supplied.
struct Context {
    Manager& manager;
    Processor& turns;
    TurnEffects& effects;
    std::function<void(std::string_view)> broadcast{}, local{};
    bool world_builder = false;
    std::function<void(const action::Notice&)> notify{};

    // Local capture-driver checks. The native request and queue remain independent.
    [[nodiscard]] bool PlayerDecisionReady(Id player) const;
    bool RequestEndTurnIfReady(Id player);
    [[nodiscard]] bool IsWorldBuilderActive() const noexcept;
    void RequestAction(Hash action, Id player);
    void RequestAction(Hash action, Id player, const player_operations::Parameters&);

    void ReceiveMessage(Id sender, std::istream&);
    void QueueMessage(Id sender, std::string_view);
    void ProcessMessages();
    bool HasPendingMessages() const;
    bool SetMessageRecording(bool);
    bool IsMessageRecording() const;
    bool SetMessagePlayback(bool);
    bool IsMessagePlayback() const;
    bool HasMessagesToPlayback() const;
    bool LoadMessageRecorderState(std::istream&);
    bool Update(bool skip);

    template<class Message, class Stream = Codec>
    // Linux XP2 RVA 0x2d23df0
    void BroadcastMessage(const Message& message, const Stream& stream = {}) {
        turns.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects,
            [this](PlayerTurnUnready m) { BroadcastMessage(m); });
        broadcast(Encode(message, stream));
    }

    template<class Message, class Stream = Codec>
    // Linux XP2 RVA 0x2d24120
    void SendMessageToLocal(const Message& message, const Stream& stream = {}) {
        turns.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects,
            [this](PlayerTurnUnready m) { SendMessageToLocal(m); });
        local(Encode(message, stream));
    }

};

} // namespace c6::messages
