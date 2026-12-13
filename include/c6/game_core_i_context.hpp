#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IContext1
namespace GameCore::Interfaces {
class IContext1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7e520
    IContext1();
    // XP2 declaration 0x2c7e540
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual Types::GUID GetDLLGUID() = 0;  // virtual slot 2
    // No separate body
    virtual const char * GetDLLVersion() = 0;  // virtual slot 3
    // No separate body
    virtual void GetSerializationVersion(uint *, uint *, const char **) const = 0;  // virtual slot 4
    // No separate body
    virtual void Initialize() = 0;  // virtual slot 5
    // No separate body
    virtual void Uninitialize() = 0;  // virtual slot 6
    // No separate body
    virtual bool IsInitialied() = 0;  // virtual slot 7
    // No separate body
    virtual void StartupGame() = 0;  // virtual slot 8
    // No separate body
    virtual void ShutdownGame() = 0;  // virtual slot 9
    // No separate body
    virtual bool InitializeDatabase(Database::IDatabaseConnection1 *) const = 0;  // virtual slot 10
    // No separate body
    virtual bool ValidateDatabase(Database::IDatabaseConnection1 *) const = 0;  // virtual slot 11
    // No separate body
    virtual void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 *) = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility() = 0;  // virtual slot 13
    // No separate body
    virtual int GetMaxPlayers() const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;  // virtual slot 15
    // No separate body
    virtual GameCore::PlayerTypes GetLocalObserver() const = 0;  // virtual slot 16
    // No separate body
    virtual GameCore::Interfaces::ContextUpdateResult Update(bool) = 0;  // virtual slot 17
    // No separate body
    virtual GameCore::Interfaces::IGame1 * GetGame() = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::Interfaces::IGameAsynch1 * GetGameAsynch() = 0;  // virtual slot 19
    // No separate body
    virtual const GameCore::Interfaces::IGame1 * GetCacheGame() const = 0;  // virtual slot 20
    // No separate body
    virtual GameCore::Interfaces::IMap1 * GetMap() = 0;  // virtual slot 21
    // No separate body
    virtual const GameCore::Interfaces::IMap1 * GetCacheMap() const = 0;  // virtual slot 22
    // No separate body
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) = 0;  // virtual slot 23
    // No separate body
    virtual const GameCore::Interfaces::IPlayer1 * GetCachePlayer(GameCore::PlayerTypes) const = 0;  // virtual slot 24
    // No separate body
    virtual GameCore::Interfaces::IPlayerVisibilityManager1 * GetPlayerVisibilityManager() = 0;  // virtual slot 25
    // No separate body
    virtual const GameCore::Interfaces::IPlayerVisibilityManager1 * GetCachePlayerVisibilityManager() const = 0;  // virtual slot 26
    // No separate body
    virtual GameCore::Interfaces::IUnitOperations1 * GetUnitOperations() = 0;  // virtual slot 27
    // No separate body
    virtual GameCore::Interfaces::IUnitCommands1 * GetUnitCommands() = 0;  // virtual slot 28
    // No separate body
    virtual GameCore::Interfaces::ICityOperations1 * GetCityOperations() = 0;  // virtual slot 29
    // No separate body
    virtual GameCore::Interfaces::ICityCommands1 * GetCityCommands() = 0;  // virtual slot 30
    // No separate body
    virtual GameCore::Interfaces::ICalendar1 * GetCalendar() = 0;  // virtual slot 31
    // No separate body
    virtual GameCore::Interfaces::IDefinitions1 * GetDefinitions() = 0;  // virtual slot 32
    // No separate body
    virtual GameCore::Interfaces::IDiplomacyManager1 * GetDiplomacyManager() = 0;  // virtual slot 33
    // No separate body
    virtual GameCore::Interfaces::IYieldManager1 * GetYieldManager() = 0;  // virtual slot 34
    // No separate body
    virtual GameCore::Interfaces::IGameCapabilities1 * GetGameCapabilities() = 0;  // virtual slot 35
    // No separate body
    virtual void SetConfiguration(const Data::TypedVariantMap &) = 0;  // virtual slot 36
    // No separate body
    virtual const Data::TypedVariantMap & GetConfiguration() const = 0;  // virtual slot 37
    // No separate body
    virtual bool InitializeNewGame(const Data::TypedVariantMap *, GameCore::Interfaces::IErrorResults1 *) = 0;  // virtual slot 38
    // No separate body
    virtual bool SetCivilizationDefaults(Data::TypedVariantMap *, GameCore::PlayerTypes) = 0;  // virtual slot 39
    // No separate body
    virtual bool ResolveScriptedValues(Data::TypedVariantMap *) = 0;  // virtual slot 40
    // No separate body
    virtual bool ResolveRandomValues(Data::TypedVariantMap *) = 0;  // virtual slot 41
    // No separate body
    virtual bool ResolveDependentValues(Data::TypedVariantMap *) = 0;  // virtual slot 42
    // No separate body
    virtual void InitializeSyncRandomSeed(int) = 0;  // virtual slot 43
    // No separate body
    virtual void PostInitialize(bool) = 0;  // virtual slot 44
    // No separate body
    virtual GameCore::Serializer::Result Save(Serialization::OStream &) = 0;  // virtual slot 45
    // No separate body
    virtual GameCore::Serializer::Result Load(Serialization::IStream &) = 0;  // virtual slot 46
    // No separate body
    virtual GameCore::Serializer::Result RestoreVisualState() = 0;  // virtual slot 47
    // No separate body
    virtual GameCore::Serializer::Result InitializeVisualState() = 0;  // virtual slot 48
    // No separate body
    virtual void OnSaveComplete(int, int, int, bool, Data::TypedVariantKeyedContainer *) = 0;  // virtual slot 49
    // No separate body
    virtual void UpdateCache(const GameCore::Events::CacheEventData &) = 0;  // virtual slot 50
    // No separate body
    virtual bool EnableCacheUpdates(bool) = 0;  // virtual slot 51
    // No separate body
    virtual void UpdateCache(const GameCore::Player::ComponentID &, bool) = 0;  // virtual slot 52
    // No separate body
    virtual void CachingEventPlaybackComplete() = 0;  // virtual slot 53
    // No separate body
    virtual bool IsWorldBuilderActive() = 0;  // virtual slot 54
    // No separate body
    virtual GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder() = 0;  // virtual slot 55
    // No separate body
    virtual void InitializeTuner() = 0;  // virtual slot 56
    // No separate body
    virtual bool IsTunerStateLoaded(const Types::IOPath *) = 0;  // virtual slot 57
    // No separate body
    virtual void LoadTunerState(const Types::IOPath *) = 0;  // virtual slot 58
    // No separate body
    virtual void UnloadTunerState(const Types::IOPath *) = 0;  // virtual slot 59
    // No separate body
    virtual void UnloadAllTunerStates(const Types::IOPath *) = 0;  // virtual slot 60
    // No separate body
    virtual void SetProfileParameter(uint, const Data::TypedVariant &) = 0;  // virtual slot 61
    // No separate body
    virtual void SetProfileParameters(uint, const GameCore::Interfaces::VariantParameters &) = 0;  // virtual slot 62
    // No separate body
    virtual void RequestAction(GameCore::ActionTypes, GameCore::PlayerTypes) = 0;  // virtual slot 63
    // No separate body
    virtual void RequestAction(GameCore::ActionTypes, GameCore::PlayerTypes, const GameCore::Interfaces::VariantParameters &) = 0;  // virtual slot 64
    // No separate body
    virtual void RequestUnitOperation(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const Data::TypedVariantMap &) = 0;  // virtual slot 65
    // No separate body
    virtual void RequestCityOperation(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const Data::TypedVariantMap &) = 0;  // virtual slot 66
    // No separate body
    virtual void RequestPlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, const GameCore::Interfaces::VariantParameters &) = 0;  // virtual slot 67
    // No separate body
    virtual bool CanStartPlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, const GameCore::Interfaces::VariantParameters &, const bool, Data::TypedVariantMap *) = 0;  // virtual slot 68
    // No separate body
    virtual void ReceiveMessage(int, Serialization::MemoryIStream &) = 0;  // virtual slot 69
    // No separate body
    virtual void QueueMessage(int, Serialization::MemoryIStream &) = 0;  // virtual slot 70
    // No separate body
    virtual void ProcessMessages() = 0;  // virtual slot 71
    // No separate body
    virtual bool HasPendingMessages() = 0;  // virtual slot 72
    // No separate body
    virtual bool SetMessageRecording(bool) = 0;  // virtual slot 73
    // No separate body
    virtual bool IsMessageRecording() = 0;  // virtual slot 74
    // No separate body
    virtual bool SetMessagePlayback(bool) = 0;  // virtual slot 75
    // No separate body
    virtual bool IsMessagePlayback() = 0;  // virtual slot 76
    // No separate body
    virtual bool HasMessagesToPlayback() = 0;  // virtual slot 77
    // No separate body
    virtual bool LoadMessageRecorderState(Serialization::IStream &) = 0;  // virtual slot 78
    // No separate body
    virtual void WriteHistoryLog() = 0;  // virtual slot 79
};
}
#endif // XP2 scaffold
