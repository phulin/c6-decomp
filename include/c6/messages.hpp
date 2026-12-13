#pragma once

#include "c6/message_stream.hpp"
#include "c6/turn.hpp"
#include "c6/player_operations.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Messages::GamePaused
public:
    // XP2 declaration 0x2d231c0
    virtual ~GamePaused();  // virtual slot 0
protected:
    // XP2 declaration 0x2d23190
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerRetire
public:
    // XP2 declaration 0x2d270b0
    virtual ~PlayerRetire();  // virtual slot 0
protected:
    // XP2 declaration 0x2d27080
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::GameUpdate
public:
    // XP2 declaration 0x2d23770
    virtual ~GameUpdate();  // virtual slot 0
protected:
    // XP2 declaration 0x2d23730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSwap
public:
    // XP2 declaration 0x2d27a10
    virtual ~PlayerSwap();  // virtual slot 0
protected:
    // XP2 declaration 0x2d279e0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSnapshotStatus
public:
    // XP2 declaration 0x2d27700
    virtual ~PlayerSnapshotStatus();  // virtual slot 0
protected:
    // XP2 declaration 0x2d27680
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerConnectionChange
public:
    // XP2 declaration 0x2d26ba0
    virtual ~PlayerConnectionChange();  // virtual slot 0
protected:
    // XP2 declaration 0x2d26b60
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Messages::MessageEntry
public:
    // XP2 declaration 0x2d25470
    ~MessageEntry();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Exports::Context
public:
    // XP2 declaration 0x2c7c760
    ~Context();
    // XP2 declaration 0x2c7c7c0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7c880
    static GameCore::Exports::Context * Create();
    // XP2 declaration 0x2c7c8d0
    static void Destroy(GameCore::Exports::Context * pkContext);
    // XP2 declaration 0x2c7c960
    static void DestroyAll();
    // XP2 declaration 0x2c7c9a0
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2c7c7a0
    virtual void Uninitialize();  // virtual slot 6
    // XP2 declaration 0x2c7c9b0
    virtual bool IsInitialied();  // virtual slot 7
    // XP2 declaration 0x2c7c9d0
    virtual bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;  // virtual slot 10
    // XP2 declaration 0x2c7c9e0
    virtual bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;  // virtual slot 11
    // XP2 declaration 0x2c7e3d0
    virtual void InitializeTuner();  // virtual slot 56
    // XP2 declaration 0x2c7e3f0
    virtual bool IsTunerStateLoaded(const Types::IOPath * pszPath);  // virtual slot 57
    // XP2 declaration 0x2c7e410
    virtual void LoadTunerState(const Types::IOPath * pszPath);  // virtual slot 58
    // XP2 declaration 0x2c7e430
    virtual void UnloadTunerState(const Types::IOPath * pszPath);  // virtual slot 59
    // XP2 declaration 0x2c7e450
    virtual void UnloadAllTunerStates(const Types::IOPath * pszPath);  // virtual slot 60
    // XP2 declaration 0x2c7c810
    virtual Types::GUID GetDLLGUID();  // virtual slot 2
    // XP2 declaration 0x2c7c820
    virtual const char * GetDLLVersion();  // virtual slot 3
    // XP2 declaration 0x2c7c830
    virtual void GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const;  // virtual slot 4
    // XP2 declaration 0x2c7ca70
    virtual int GetMaxPlayers() const;  // virtual slot 14
    // XP2 declaration 0x2c7ca80
    virtual GameCore::PlayerTypes GetLocalPlayer() const;  // virtual slot 15
    // XP2 declaration 0x2c7cab0
    virtual GameCore::PlayerTypes GetLocalObserver() const;  // virtual slot 16
    // XP2 declaration 0x2c7cae0
    virtual GameCore::Interfaces::IGame1 * GetGame();  // virtual slot 18
    // XP2 declaration 0x2c7cb40
    virtual GameCore::Interfaces::IGameAsynch1 * GetGameAsynch();  // virtual slot 19
    // XP2 declaration 0x2c7cb90
    virtual const GameCore::Interfaces::IGame1 * GetCacheGame() const;  // virtual slot 20
    // XP2 declaration 0x2c7cbd0
    virtual GameCore::Interfaces::IMap1 * GetMap();  // virtual slot 21
    // XP2 declaration 0x2c7cc40
    virtual const GameCore::Interfaces::IMap1 * GetCacheMap() const;  // virtual slot 22
    // XP2 declaration 0x2c7cc80
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer);  // virtual slot 23
    // XP2 declaration 0x2c7cd00
    virtual const GameCore::Interfaces::IPlayer1 * GetCachePlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 24
    // XP2 declaration 0x2c7cd50
    virtual GameCore::Interfaces::IPlayerVisibilityManager1 * GetPlayerVisibilityManager();  // virtual slot 25
    // XP2 declaration 0x2c7cdc0
    virtual const GameCore::Interfaces::IPlayerVisibilityManager1 * GetCachePlayerVisibilityManager() const;  // virtual slot 26
    // XP2 declaration 0x2c7ce10
    virtual GameCore::Interfaces::IUnitOperations1 * GetUnitOperations();  // virtual slot 27
    // XP2 declaration 0x2c7ce50
    virtual GameCore::Interfaces::IUnitCommands1 * GetUnitCommands();  // virtual slot 28
    // XP2 declaration 0x2c7ced0
    virtual GameCore::Interfaces::ICityOperations1 * GetCityOperations();  // virtual slot 29
    // XP2 declaration 0x2c7ce90
    virtual GameCore::Interfaces::ICityCommands1 * GetCityCommands();  // virtual slot 30
    // XP2 declaration 0x2c7cf10
    virtual GameCore::Interfaces::ICalendar1 * GetCalendar();  // virtual slot 31
    // XP2 declaration 0x2c7cf50
    virtual GameCore::Interfaces::IDefinitions1 * GetDefinitions();  // virtual slot 32
    // XP2 declaration 0x2c7cf90
    virtual GameCore::Interfaces::IDiplomacyManager1 * GetDiplomacyManager();  // virtual slot 33
    // XP2 declaration 0x2c7cfd0
    virtual GameCore::Interfaces::IYieldManager1 * GetYieldManager();  // virtual slot 34
    // XP2 declaration 0x2c7d030
    virtual GameCore::Interfaces::IGameCapabilities1 * GetGameCapabilities();  // virtual slot 35
    // XP2 declaration 0x2c7d080
    virtual void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);  // virtual slot 36
    // XP2 declaration 0x2c7d090
    virtual const Data::TypedVariantMap & GetConfiguration() const;  // virtual slot 37
    // XP2 declaration 0x2c7d0b0
    virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);  // virtual slot 38
    // XP2 declaration 0x2c7d1c0
    virtual bool SetCivilizationDefaults(Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer);  // virtual slot 39
    // XP2 declaration 0x2c7d0d0
    virtual bool ResolveScriptedValues(Data::TypedVariantMap * pkConfig);  // virtual slot 40
    // XP2 declaration 0x2c7d120
    virtual bool ResolveRandomValues(Data::TypedVariantMap * pkConfig);  // virtual slot 41
    // XP2 declaration 0x2c7d170
    virtual bool ResolveDependentValues(Data::TypedVariantMap * pkConfig);  // virtual slot 42
    // XP2 declaration 0x2c7d220
    virtual void InitializeSyncRandomSeed(int iSeed);  // virtual slot 43
    // XP2 declaration 0x2c7d230
    virtual GameCore::Serializer::Result Save(Serialization::OStream & saveStream);  // virtual slot 45
    // XP2 declaration 0x2c7d240
    virtual GameCore::Serializer::Result Load(Serialization::IStream & loadStream);  // virtual slot 46
    // XP2 declaration 0x2c7d2b0
    virtual GameCore::Serializer::Result RestoreVisualState();  // virtual slot 47
    // XP2 declaration 0x2c7d2e0
    virtual GameCore::Serializer::Result InitializeVisualState();  // virtual slot 48
    // XP2 declaration 0x2c7d290
    virtual void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, Data::TypedVariantKeyedContainer * pkValues);  // virtual slot 49
    // XP2 declaration 0x2c7d2f0
    virtual void StartupGame();  // virtual slot 8
    // XP2 declaration 0x2c7d300
    virtual void ShutdownGame();  // virtual slot 9
    // XP2 declaration 0x2c7d3d0
    virtual void UpdateCache(const GameCore::Events::CacheEventData & kEvent);  // virtual slot 50
    // XP2 declaration 0x2c7d3e0
    virtual void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);  // virtual slot 52
    // XP2 declaration 0x2c7d280
    virtual bool EnableCacheUpdates(bool bState);  // virtual slot 51
    // XP2 declaration 0x2c7d410
    virtual void CachingEventPlaybackComplete();  // virtual slot 53
    // XP2 declaration 0x2c7d440
    virtual GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder();  // virtual slot 55
    // XP2 declaration 0x2c7c9f0
    virtual void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface);  // virtual slot 12
    // XP2 declaration 0x2c7ca00
    virtual GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility();  // virtual slot 13
    // XP2 declaration 0x2c7e480
    virtual void WriteHistoryLog();  // virtual slot 79
    // XP2 declaration 0x2c7e4a0
    virtual void SetProfileParameter(uint uiParameter, const Data::TypedVariant & kValue);  // virtual slot 61
    // XP2 declaration 0x2c7e4e0
    virtual void SetProfileParameters(uint uiParameter, const GameCore::Interfaces::VariantParameters & kParameters);  // virtual slot 62
    // XP2 declaration 0x2c7c6b0
    static void * Allocate(size_t bytes);
    // XP2 declaration 0x2c7c690
    static void Free(void * p);
protected:
    // XP2 declaration 0x2c7c6d0
    Context();
    // XP2 declaration 0x2c7c870
    virtual void Destroy();  // virtual slot 1
public:
    // XP2 declaration 0x2c7c680
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c6a0
    static void * operator new(size_t bytes);
#endif // XP2 scaffold
};

} // namespace c6::messages

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::WorldBuilder::Manager
namespace GameCore::WorldBuilder {
class Manager {
public:
    // XP2 declaration 0x2d5dfc0
    Manager();
    // No separate body
    Manager(const GameCore::WorldBuilder::Manager &);
    // No separate body
    GameCore::WorldBuilder::Manager & operator=(const GameCore::WorldBuilder::Manager &);
    // XP2 declaration 0x290d890
    ~Manager();
    // XP2 declaration 0x2d5e0e0
    void Initialize();
    // XP2 declaration 0x2d5e170
    void Uninitialize();
    // XP2 declaration 0x2d5e1f0
    void StartupGame();
    // XP2 declaration 0x2d5e180
    void ShutdownGame();
    // XP2 declaration 0x2d5ea40
    bool IsUnserializing() const;
    // XP2 declaration 0x2d5ea50
    bool IsGenerating() const;
    // XP2 declaration 0x2d5e200
    bool IsMod() const;
    // XP2 declaration 0x2d5e210
    void SetMod(bool bState);
    // XP2 declaration 0x2d5e220
    bool IsAdvancedMode() const;
    // XP2 declaration 0x2d5e230
    void SetAdvancedMode(bool bNewValue);
    // XP2 declaration 0x2d5e240
    const Types::GUID & GetID() const;
    // XP2 declaration 0x2d5e160
    void SetID(Types::GUID & kID);
    // XP2 declaration 0x2d414b0
    GameCore::WorldBuilder::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x2d41710
    GameCore::WorldBuilder::Unit::Manager & GetUnitManager();
    // XP2 declaration 0x2d41970
    GameCore::WorldBuilder::City::Manager & GetCityManager();
    // XP2 declaration 0x2d41bd0
    GameCore::WorldBuilder::Map::Manager & GetMapManager();
    // XP2 declaration 0x2d420a0
    GameCore::WorldBuilder::Command::Manager & GetCommandManager();
    // XP2 declaration 0x2d41e30
    GameCore::WorldBuilder::Mod::Manager & GetModManager();
    // XP2 declaration 0x2d42090
    GameCore::WorldBuilder::Configuration::Manager & GetConfigurationManager();
    // XP2 declaration 0x2d5e270
    Database::IDatabaseConnection1 * CreateSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e2f0
    Database::IDatabaseConnection1 * OpenSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e9f0
    Database::IDatabaseConnection1 * GetSerializationDatabase();
    // XP2 declaration 0x2d5e350
    bool ReadFromSerializationDatabase();
    // XP2 declaration 0x2d5e4f0
    bool ReadGameStateFromSerializationDatabase();
    // XP2 declaration 0x2d5e5a0
    bool ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e5e0
    bool ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e620
    bool ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e960
    bool WriteToSerializationDatabase();
    // XP2 declaration 0x2d5e2d0
    void CloseSerializationDatabase();
    // XP2 declaration 0x2d5ea20
    void PreSave();
    // XP2 declaration 0x2d5ea60
    void SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d420b0
    void ClearVisibilityPreviewPlayer();
    // XP2 declaration 0x2d5ea90
    void OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed);
    // XP2 declaration 0x2d5e6f0
    static bool GetBoolean(const char * pszValue);
    // XP2 declaration 0x2d5e4e0
    static GameCore::WorldBuilder::Manager & GetInstance();
private:
    // XP2 declaration 0x2d5e440
    bool ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5e730
    bool WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5e670
    bool ApplyMetaDataAttribute(const char * pszName, const char * pszValue);
    bool m_bIsUnserializing;  // offset 0x0
    bool m_bIsGenerating;  // offset 0x1
    bool m_bIsMod;  // offset 0x2
    bool m_bIsAdvancedMode;  // offset 0x3
    Types::GUID m_ID;  // offset 0x4
    GameCore::PlayerTypes m_eVisibilityPreviewPlayer;  // offset 0x14
    GameCore::WorldBuilder::Player::Manager m_kPlayerManager;  // offset 0x18
    GameCore::WorldBuilder::Unit::Manager m_kUnitManager;  // offset 0x19
    GameCore::WorldBuilder::City::Manager m_kCityManager;  // offset 0x20
    GameCore::WorldBuilder::Map::Manager m_kMapManager;  // offset 0xf8
    GameCore::WorldBuilder::Mod::Manager m_kModManager;  // offset 0x188
    GameCore::WorldBuilder::Command::Manager m_kCommandManager;  // offset 0x220
    GameCore::WorldBuilder::Configuration::Manager m_kConfigurationManager;  // offset 0x258
};
}
#endif // XP2 scaffold
