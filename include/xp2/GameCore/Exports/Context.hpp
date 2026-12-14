#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IContext1.hpp"

namespace xp2::GameCore::Exports {

class Context : public GameCore::Interfaces::IContext1 {
public:
    // XP2 declaration 0x2c7c680
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c690
    static void Free(void * p);
    // XP2 declaration 0x2c7c6a0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7c6b0
    static void * Allocate(size_t bytes);
protected:
    // XP2 declaration 0x2c7c6d0
    Context();
public:
    // XP2 declaration 0x2c7c760
    ~Context();
    // XP2 declaration 0x2c7c7a0
    virtual void Uninitialize();
    // XP2 declaration 0x2c7c7c0
    virtual void * QueryInterface(Types::GUID guidInterface);
    // XP2 declaration 0x2c7c810
    virtual Types::GUID GetDLLGUID();
    // XP2 declaration 0x2c7c820
    virtual const char * GetDLLVersion();
    // XP2 declaration 0x2c7c830
    virtual void GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const;
protected:
    // XP2 declaration 0x2c7c870
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7c880
    static GameCore::Exports::Context * Create();
    // XP2 declaration 0x2c7c8d0
    static void Destroy(GameCore::Exports::Context * pkContext);
    // XP2 declaration 0x2c7c960
    static void DestroyAll();
    // XP2 declaration 0x2c7c9a0
    virtual void Initialize();
    // XP2 declaration 0x2c7c9b0
    virtual bool IsInitialied();
    // XP2 declaration 0x2c7c9d0
    virtual bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7c9e0
    virtual bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7c9f0
    virtual void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x2c7ca00
    virtual GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility();
    // XP2 declaration 0x2c7ca70
    virtual int GetMaxPlayers() const;
    // XP2 declaration 0x2c7ca80
    virtual GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2c7cab0
    virtual GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2c7cae0
    virtual GameCore::Interfaces::IGame1 * GetGame();
    // XP2 declaration 0x2c7cb40
    virtual GameCore::Interfaces::IGameAsynch1 * GetGameAsynch();
    // XP2 declaration 0x2c7cb90
    virtual const GameCore::Interfaces::IGame1 * GetCacheGame() const;
    // XP2 declaration 0x2c7cbd0
    virtual GameCore::Interfaces::IMap1 * GetMap();
    // XP2 declaration 0x2c7cc40
    virtual const GameCore::Interfaces::IMap1 * GetCacheMap() const;
    // XP2 declaration 0x2c7cc80
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c7cd00
    virtual const GameCore::Interfaces::IPlayer1 * GetCachePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c7cd50
    virtual GameCore::Interfaces::IPlayerVisibilityManager1 * GetPlayerVisibilityManager();
    // XP2 declaration 0x2c7cdc0
    virtual const GameCore::Interfaces::IPlayerVisibilityManager1 * GetCachePlayerVisibilityManager() const;
    // XP2 declaration 0x2c7ce10
    virtual GameCore::Interfaces::IUnitOperations1 * GetUnitOperations();
    // XP2 declaration 0x2c7ce50
    virtual GameCore::Interfaces::IUnitCommands1 * GetUnitCommands();
    // XP2 declaration 0x2c7ce90
    virtual GameCore::Interfaces::ICityCommands1 * GetCityCommands();
    // XP2 declaration 0x2c7ced0
    virtual GameCore::Interfaces::ICityOperations1 * GetCityOperations();
    // XP2 declaration 0x2c7cf10
    virtual GameCore::Interfaces::ICalendar1 * GetCalendar();
    // XP2 declaration 0x2c7cf50
    virtual GameCore::Interfaces::IDefinitions1 * GetDefinitions();
    // XP2 declaration 0x2c7cf90
    virtual GameCore::Interfaces::IDiplomacyManager1 * GetDiplomacyManager();
    // XP2 declaration 0x2c7cfd0
    virtual GameCore::Interfaces::IYieldManager1 * GetYieldManager();
    // XP2 declaration 0x2c7d030
    virtual GameCore::Interfaces::IGameCapabilities1 * GetGameCapabilities();
    // XP2 declaration 0x2c7d080
    // DWARF: virtual void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);
    virtual void SetConfiguration(const xp2::Type<"Data::TypedVariantMap"> & kSourceConfig);
    // XP2 declaration 0x2c7d090
    // DWARF: virtual const Data::TypedVariantMap & GetConfiguration() const;
    virtual const xp2::Type<"Data::TypedVariantMap"> & GetConfiguration() const;
    // XP2 declaration 0x2c7d0b0
    // DWARF: virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);
    virtual bool InitializeNewGame(const xp2::Type<"Data::TypedVariantMap"> * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);
    // XP2 declaration 0x2c7d0d0
    // DWARF: virtual bool ResolveScriptedValues(Data::TypedVariantMap * pkConfig);
    virtual bool ResolveScriptedValues(xp2::Type<"Data::TypedVariantMap"> * pkConfig);
    // XP2 declaration 0x2c7d120
    // DWARF: virtual bool ResolveRandomValues(Data::TypedVariantMap * pkConfig);
    virtual bool ResolveRandomValues(xp2::Type<"Data::TypedVariantMap"> * pkConfig);
    // XP2 declaration 0x2c7d170
    // DWARF: virtual bool ResolveDependentValues(Data::TypedVariantMap * pkConfig);
    virtual bool ResolveDependentValues(xp2::Type<"Data::TypedVariantMap"> * pkConfig);
    // XP2 declaration 0x2c7d1c0
    // DWARF: virtual bool SetCivilizationDefaults(Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer);
    virtual bool SetCivilizationDefaults(xp2::Type<"Data::TypedVariantMap"> * pkConfig, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c7d220
    virtual void InitializeSyncRandomSeed(int iSeed);
    // XP2 declaration 0x2c7d230
    virtual GameCore::Serializer::Result Save(Serialization::OStream & saveStream);
    // XP2 declaration 0x2c7d240
    virtual GameCore::Serializer::Result Load(Serialization::IStream & loadStream);
    // XP2 declaration 0x2c7d280
    virtual bool EnableCacheUpdates(bool bState);
    // XP2 declaration 0x2c7d290
    // DWARF: virtual void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, Data::TypedVariantKeyedContainer * pkValues);
    virtual void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, xp2::Type<"Data::TypedVariantKeyedContainer"> * pkValues);
    // XP2 declaration 0x2c7d2b0
    virtual GameCore::Serializer::Result RestoreVisualState();
    // XP2 declaration 0x2c7d2e0
    virtual GameCore::Serializer::Result InitializeVisualState();
    // XP2 declaration 0x2c7d2f0
    virtual void StartupGame();
    // XP2 declaration 0x2c7d300
    virtual void ShutdownGame();
    // XP2 declaration 0x2c7d3d0
    virtual void UpdateCache(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2c7d3e0
    virtual void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);
    // XP2 declaration 0x2c7d410
    virtual void CachingEventPlaybackComplete();
    // XP2 declaration 0x2c7d440
    virtual GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder();
    // XP2 declaration 0x2c7e3d0
    virtual void InitializeTuner();
    // XP2 declaration 0x2c7e3f0
    virtual bool IsTunerStateLoaded(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e410
    virtual void LoadTunerState(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e430
    virtual void UnloadTunerState(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e450
    virtual void UnloadAllTunerStates(const Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e480
    virtual void WriteHistoryLog();
    // XP2 declaration 0x2c7e4a0
    // DWARF: virtual void SetProfileParameter(uint uiParameter, const Data::TypedVariant & kValue);
    virtual void SetProfileParameter(unsigned int uiParameter, const xp2::Type<"Data::TypedVariant"> & kValue);
    // XP2 declaration 0x2c7e4e0
    virtual void SetProfileParameters(unsigned int uiParameter, const GameCore::Interfaces::VariantParameters & kParameters);
private:
    GameCore::Context::Instance * m_pkContext;  // 0x8
};

} // namespace xp2::GameCore::Exports
