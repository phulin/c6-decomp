#pragma once

#include "XP2/Types.hpp"

#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

#include <any>
#include <deque>
#include <sstream>

namespace Simulation::Deals { struct Context; }
namespace GameCore::Messages { struct DiplomacyDeal; }
namespace GameCore::Game { class VictoryManager; }
namespace Simulation::UnitOperations { struct Cache; }
namespace GameCore::Cache::Unit { struct Manager; }
namespace Simulation::UnitCommands { struct Codec; }
namespace Simulation::CityOperations { struct Cache; struct Codec; }
namespace Simulation::CityCommandRequests { struct World; }

namespace Simulation::Messages {

using Id = std::int32_t;
using Hash = std::uint32_t;

struct PauseState {
    bool paused = false;
    std::function<void(Hash, bool)> changed{};
    bool IsPaused() const;
    void SetPaused(bool);
};

}

namespace GameCore::Messages {

struct GamePaused {
    static constexpr Simulation::Messages::Hash type = 0x49b42291;
    bool paused;

    GamePaused();
    explicit GamePaused(bool);
    static std::string_view GetInstanceName();
    static std::unique_ptr<GamePaused> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(Simulation::Messages::PauseState&) const;

public:
    // XP2 declaration 0x2d23190
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d231c0
    void Destruct();
};

struct PlayerRetire {
    static constexpr Simulation::Messages::Hash type = 0xf0580a78;
    Simulation::Messages::Id player;

    PlayerRetire();
    explicit PlayerRetire(Simulation::Messages::Id);
    void Init(Simulation::Messages::Id);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerRetire> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Game::VictoryManager&) const;

public:
    // XP2 declaration 0x2d27080
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d270b0
    void Destruct();
};

struct GameUpdate {
    static constexpr Simulation::Messages::Hash type = 0x5851cc3b;
    Simulation::Messages::Id player = -1;
    Simulation::Messages::Hash count = 0;
    bool force = false;

    GameUpdate();
    GameUpdate(Simulation::Messages::Id, bool, Simulation::Messages::Hash);
    void Init(Simulation::Messages::Id, bool, Simulation::Messages::Hash);
    static std::string_view GetInstanceName();
    static std::unique_ptr<GameUpdate> CreateMessage();
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Phase::Processor&, Simulation::TurnEffects&, const std::function<void(Simulation::Messages::Hash)>& notify) const;

public:
    // XP2 declaration 0x2d23730
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d23770
    void Destruct();
};

} // namespace GameCore::Messages

namespace Simulation::Messages {

struct Session {
    GameCore::Phase::Processor& turns;
    TurnEffects& effects;
    std::function<void(Id)> slot_changed{};
    std::function<void(Hash, Id)> notify{}, event{};
    std::function<void(Id, bool)> connection{};
};

}

namespace GameCore::Messages {

struct PlayerSwap {
    static constexpr Simulation::Messages::Hash type = 0x05498ea9;
    Simulation::Messages::Id player = -1;
    Simulation::Messages::Id other = -1;

    void Execute(Simulation::Messages::Session&) const;
    PlayerSwap();
    PlayerSwap(Simulation::Messages::Id, Simulation::Messages::Id);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerSwap> CreateMessage();
    bool GetUnreadiesTurn() const;

public:
    // XP2 declaration 0x2d279e0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d27a10
    void Destruct();
};

struct PlayerSnapshotStatus {
    static constexpr Simulation::Messages::Hash type = 0xe7bf0d7f;
    Simulation::Messages::Id player = -1;
    bool active = false;
    Simulation::Messages::Id snapshot = -1;
    bool flag = false;

    void Execute(Simulation::Messages::Session&) const;
    PlayerSnapshotStatus();
    PlayerSnapshotStatus(Simulation::Messages::Id, bool, Simulation::Messages::Id, bool);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerSnapshotStatus> CreateMessage();
    bool GetUnreadiesTurn() const;

public:
    // XP2 declaration 0x2d27680
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d27700
    void Destruct();
};

struct PlayerConnectionChange {
    static constexpr Simulation::Messages::Hash type = 0xcf97acd9;
    Simulation::Messages::Id player = -1;
    bool connected = false;
    bool flag = false;

    void Execute(Simulation::Messages::Session&) const;
    void TriggerAIUpdate(Simulation::Messages::Session&) const;
    PlayerConnectionChange();
    PlayerConnectionChange(Simulation::Messages::Id, bool, bool);
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerConnectionChange> CreateMessage();
    bool GetUnreadiesTurn() const;

public:
    // XP2 declaration 0x2d26b60
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d26ba0
    void Destruct();
};

struct BaseMessage {
    Simulation::Messages::Hash hash;
    std::string_view name;
    BaseMessage(Simulation::Messages::Hash, std::string_view);
    Simulation::Messages::Hash GetHash() const;
    // Allow the host to register an opaque type and supply its own receiver.
    auto CreateMessage() const { return std::make_unique<BaseMessage>(*this); }

public:
    // XP2 declaration 0x203bd50
    // XP2 declaration 0x2d21450
    void Destruct();
    // XP2 declaration 0x2d20f20
    void DebugPrint(char * szAddendum, size_t lenAddendum) const;
};

struct MessageEntry {
    Simulation::Messages::Id sender = -1;
    Simulation::Messages::Hash extra = 0;
    std::string bytes;
    MessageEntry();
    MessageEntry(const MessageEntry&);
    MessageEntry& operator=(const MessageEntry&) = default;

public:
    // XP2 declaration 0x2d25470
    void Destruct();
};

} // namespace GameCore::Messages

namespace Simulation::Messages {

void WriteRecordQueueEntry(std::ostream&, const GameCore::Messages::MessageEntry&);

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
    MessageStream::PutInBuffer(out, stream, message);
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
    GameCore::Messages::DiplomacyDeal& DealMessage(Deals::Context&);

    template<class T, class Stream, class Action>
    void BindMessage(Hash type, Stream codec, Action execute) {
        auto& message = GetMessage<T>(type);
        Bind(type, {
            [&message, codec](std::istream& in) { MessageStream::SetFromBuffer(in, codec, message); },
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

    void BindTurns(GameCore::Phase::Processor&, TurnEffects&, std::function<bool()> paused = {});
    void BindUnitOperations(const UnitOperations::Cache&, std::function<bool(Id)> valid_owner);
    void BindUnitCommands(const UnitCommands::Codec&, const GameCore::Cache::Unit::Manager&);
    void BindCityOperations(const CityOperations::Codec&, const CityOperations::Cache&);
    void BindCityCommands(const CityCommandRequests::World&);
    void BindPlayerOperations(std::function<const PlayerOperations::Manager*(Id)>);
    const PlayerOperations::Manager* FindPlayerOperations(Id owner) const {
        return Hash(owner) < 64 && playerOperations ? playerOperations(owner) : nullptr;
    }
    void BindSession(Session&);
    void BindPause(PauseState&);
    void BindRetirement(GameCore::Game::VictoryManager&);
    void Bind(Hash, Receiver);
    std::size_t Registered() const { return handlers.size(); }

private:
    static Hash MessageHash(const GameCore::Messages::BaseMessage& message) { return message.GetHash(); }
    template<class T>
    static Hash MessageHash(const T& message) { return message.type; }

    struct Slot {
        std::any instance;
        Receiver receiver;
    };
    std::shared_ptr<Deals::Context> empty_deals;
    std::function<const PlayerOperations::Manager*(Id)> playerOperations;
    std::map<Hash, Slot> handlers;
    std::deque<GameCore::Messages::MessageEntry> pending, recorded;
    bool executing = false, recording = false, playback = false;
    bool header_written = false, can_play = false;
};

namespace Action {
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
    PlayerOperations::Parameters parameters{};
};
}

Hash GetNumberOrHash(const PlayerOperations::Value*);

[[nodiscard]] bool IsWorldBuilderActive(const GameCore::Configuration::Game::Instance*) noexcept;

}

namespace GameCore::Exports {

// Host entry points. Network transport and local notifications are supplied.
struct Context {
    Simulation::Messages::Manager& manager;
    GameCore::Phase::Processor& turns;
    Simulation::TurnEffects& effects;
    std::function<void(std::string_view)> broadcast{}, local{};
    bool world_builder = false;
    std::function<void(const Simulation::Messages::Action::Notice&)> notify{};

    // Local capture-driver checks. The native request and queue remain independent.
    [[nodiscard]] bool PlayerDecisionReady(Simulation::Messages::Id player) const;
    bool RequestEndTurnIfReady(Simulation::Messages::Id player);
    [[nodiscard]] bool IsWorldBuilderActive() const noexcept;
    void RequestAction(Simulation::Messages::Hash action, Simulation::Messages::Id player);
    void RequestAction(Simulation::Messages::Hash action, Simulation::Messages::Id player, const Simulation::PlayerOperations::Parameters&);

    void ReceiveMessage(Simulation::Messages::Id sender, std::istream&);
    void QueueMessage(Simulation::Messages::Id sender, std::string_view);
    void ProcessMessages();
    bool HasPendingMessages() const;
    bool SetMessageRecording(bool);
    bool IsMessageRecording() const;
    bool SetMessagePlayback(bool);
    bool IsMessagePlayback() const;
    bool HasMessagesToPlayback() const;
    bool LoadMessageRecorderState(std::istream&);
    bool Update(bool skip);

    template<class Message, class Stream = Simulation::Messages::Codec>
    // Linux XP2 RVA 0x2d23df0
    void BroadcastMessage(const Message& message, const Stream& stream = {}) {
        turns.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects,
            [this](GameCore::Messages::PlayerTurnUnready m) { BroadcastMessage(m); });
        broadcast(Simulation::Messages::Encode(message, stream));
    }

    template<class Message, class Stream = Simulation::Messages::Codec>
    // Linux XP2 RVA 0x2d24120
    void SendMessageToLocal(const Message& message, const Stream& stream = {}) {
        turns.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects,
            [this](GameCore::Messages::PlayerTurnUnready m) { SendMessageToLocal(m); });
        local(Simulation::Messages::Encode(message, stream));
    }

public:
    // XP2 declaration 0x2c7c680
    static void Delete(void * p);
    static void Free(void * p);
    // XP2 declaration 0x2c7c6a0
    static void* New(size_t bytes);
    static void * Allocate(size_t bytes);
    // XP2 declaration 0x2c7c6d0
    static void Construct();
    // XP2 declaration 0x2c7c760
    void Destruct();
    // XP2 declaration 0x2c7c7a0
    void Uninitialize();
    // XP2 declaration 0x2c7c7c0
    void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7c810
    ::Types::GUID GetDLLGUID();
    // XP2 declaration 0x2c7c820
    const char * GetDLLVersion();
    // XP2 declaration 0x2c7c830
    void GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const;
    // XP2 declaration 0x2c7c870
    void Destroy();
    // XP2 declaration 0x2c7c880
    static GameCore::Exports::Context * Create();
    // XP2 declaration 0x2c7c8d0
    static void Destroy(GameCore::Exports::Context * pkContext);
    // XP2 declaration 0x2c7c960
    static void DestroyAll();
    // XP2 declaration 0x2c7c9a0
    void Initialize();
    // XP2 declaration 0x2c7c9b0
    bool IsInitialied();
    // XP2 declaration 0x2c7c9d0
    bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7c9e0
    bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7c9f0
    void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x2c7ca00
    GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility();
    // XP2 declaration 0x2c7ca70
    int GetMaxPlayers() const;
    // XP2 declaration 0x2c7ca80
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2c7cab0
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2c7cae0
    GameCore::Interfaces::IGame1 * GetGame();
    // XP2 declaration 0x2c7cb40
    GameCore::Interfaces::IGameAsynch1 * GetGameAsynch();
    // XP2 declaration 0x2c7cb90
    const GameCore::Interfaces::IGame1 * GetCacheGame() const;
    // XP2 declaration 0x2c7cbd0
    GameCore::Interfaces::IMap1 * GetMap();
    // XP2 declaration 0x2c7cc40
    const GameCore::Interfaces::IMap1 * GetCacheMap() const;
    // XP2 declaration 0x2c7cc80
    GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c7cd00
    const GameCore::Interfaces::IPlayer1 * GetCachePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c7cd50
    GameCore::Interfaces::IPlayerVisibilityManager1 * GetPlayerVisibilityManager();
    // XP2 declaration 0x2c7cdc0
    const GameCore::Interfaces::IPlayerVisibilityManager1 * GetCachePlayerVisibilityManager() const;
    // XP2 declaration 0x2c7ce10
    GameCore::Interfaces::IUnitOperations1 * GetUnitOperations();
    // XP2 declaration 0x2c7ce50
    GameCore::Interfaces::IUnitCommands1 * GetUnitCommands();
    // XP2 declaration 0x2c7ce90
    GameCore::Interfaces::ICityCommands1 * GetCityCommands();
    // XP2 declaration 0x2c7ced0
    GameCore::Interfaces::ICityOperations1 * GetCityOperations();
    GameCore::Interfaces::ICalendar1 * GetCalendar();
    GameCore::Interfaces::IDefinitions1 * GetDefinitions();
    GameCore::Interfaces::IDiplomacyManager1 * GetDiplomacyManager();
    // XP2 declaration 0x2c7cfd0
    GameCore::Interfaces::IYieldManager1 * GetYieldManager();
    // XP2 declaration 0x2c7d030
    GameCore::Interfaces::IGameCapabilities1 * GetGameCapabilities();
    // XP2 declaration 0x2c7d080
    // DWARF: virtual void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);
    void SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig);
    // XP2 declaration 0x2c7d090
    // DWARF: virtual const Data::TypedVariantMap & GetConfiguration() const;
    const ::Data::TypedVariantMap & GetConfiguration() const;
    // XP2 declaration 0x2c7d0b0
    // DWARF: virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);
    bool InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);
    // XP2 declaration 0x2c7d0d0
    // DWARF: virtual bool ResolveScriptedValues(Data::TypedVariantMap * pkConfig);
    bool ResolveScriptedValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d120
    // DWARF: virtual bool ResolveRandomValues(Data::TypedVariantMap * pkConfig);
    bool ResolveRandomValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d170
    // DWARF: virtual bool ResolveDependentValues(Data::TypedVariantMap * pkConfig);
    bool ResolveDependentValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d1c0
    // DWARF: virtual bool SetCivilizationDefaults(Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer);
    bool SetCivilizationDefaults(::Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c7d220
    void InitializeSyncRandomSeed(int iSeed);
    // XP2 declaration 0x2c7d230
    GameCore::Serializer::Result Save(Serialization::OStream & saveStream);
    // XP2 declaration 0x2c7d240
    GameCore::Serializer::Result Load(Serialization::IStream & loadStream);
    // XP2 declaration 0x2c7d280
    bool EnableCacheUpdates(bool bState);
    // XP2 declaration 0x2c7d290
    // DWARF: virtual void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, Data::TypedVariantKeyedContainer * pkValues);
    void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, ::Data::TypedVariantKeyedContainer * pkValues);
    // XP2 declaration 0x2c7d2b0
    GameCore::Serializer::Result RestoreVisualState();
    // XP2 declaration 0x2c7d2e0
    GameCore::Serializer::Result InitializeVisualState();
    // XP2 declaration 0x2c7d2f0
    void StartupGame();
    // XP2 declaration 0x2c7d300
    void ShutdownGame();
    // XP2 declaration 0x2c7d3d0
    void UpdateCache(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2c7d3e0
    void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);
    // XP2 declaration 0x2c7d410
    void CachingEventPlaybackComplete();
    // XP2 declaration 0x2c7d440
    GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder();
    // XP2 declaration 0x2c7e3d0
    void InitializeTuner();
    // XP2 declaration 0x2c7e3f0
    bool IsTunerStateLoaded(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e410
    void LoadTunerState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e430
    void UnloadTunerState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e450
    void UnloadAllTunerStates(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e480
    void WriteHistoryLog();
    // XP2 declaration 0x2c7e4a0
    // DWARF: virtual void SetProfileParameter(uint uiParameter, const Data::TypedVariant & kValue);
    void SetProfileParameter(unsigned int uiParameter, const ::Data::TypedVariant & kValue);
    // XP2 declaration 0x2c7e4e0
    void SetProfileParameters(unsigned int uiParameter, const GameCore::Interfaces::VariantParameters & kParameters);
};

} // namespace GameCore::Exports
