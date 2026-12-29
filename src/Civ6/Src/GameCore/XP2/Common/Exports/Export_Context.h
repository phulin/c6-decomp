#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }
namespace Data { class TypedVariantKeyedContainer; }
namespace Data { class TypedVariantMap; }
namespace Database { class IDatabaseConnection1; }
namespace GameCore::Context { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Interfaces { class ICalendar1; }
namespace GameCore::Interfaces { class ICityCommands1; }
namespace GameCore::Interfaces { class ICityOperations1; }
namespace GameCore::Interfaces { class IDefinitions1; }
namespace GameCore::Interfaces { class IDiplomacyManager1; }
namespace GameCore::Interfaces { class IEngineUtility1; }
namespace GameCore::Interfaces { class IErrorResults1; }
namespace GameCore::Interfaces { class IGame1; }
namespace GameCore::Interfaces { class IGameAsynch1; }
namespace GameCore::Interfaces { class IGameCapabilities1; }
namespace GameCore::Interfaces { class IMap1; }
namespace GameCore::Interfaces { class IPlayer1; }
namespace GameCore::Interfaces { class IPlayerVisibilityManager1; }
namespace GameCore::Interfaces { class IScriptSystemUtility1; }
namespace GameCore::Interfaces { class IUnitCommands1; }
namespace GameCore::Interfaces { class IUnitOperations1; }
namespace GameCore::Interfaces { class IWorldBuilder1; }
namespace GameCore::Interfaces { class IYieldManager1; }
namespace GameCore::Player { class ComponentID; }
namespace Serialization { class IStream; }
namespace Serialization { class MemoryIStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IContext.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Context : public GameCore::Interfaces::IContext1 {
protected:
    GameCore::Context::Instance * m_pkContext;
public:
    // XP2 declaration 0x2c7c760
    ~Context();
    // XP2 declaration 0x2c7c7c0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7c880
    static GameCore::Exports::Context * Create();
    // XP2 declaration 0x2c7c8d0
    static void Destroy(GameCore::Exports::Context * pkContext);
    // XP2 declaration 0x2c7c960
    static void DestroyAll();
    // XP2 declaration 0x2c7c9a0
    virtual void Initialize();
    // XP2 declaration 0x2c7c7a0
    virtual void Uninitialize();
    // XP2 declaration 0x2c7c9b0
    virtual bool IsInitialied();
    // XP2 declaration 0x2c7c9d0
    virtual bool InitializeDatabase(::Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7c9e0
    virtual bool ValidateDatabase(::Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x2c7e490
    virtual GameCore::Interfaces::ContextUpdateResult Update(bool bIsRunning);
    // XP2 declaration 0x2c7e3d0
    virtual void InitializeTuner();
    // XP2 declaration 0x2c7e3f0
    virtual bool IsTunerStateLoaded(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e410
    virtual void LoadTunerState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e430
    virtual void UnloadTunerState(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7e450
    virtual void UnloadAllTunerStates(const ::Types::IOPath * pszPath);
    // XP2 declaration 0x2c7c810
    virtual ::Types::GUID GetDLLGUID();
    // XP2 declaration 0x2c7c820
    virtual const char * GetDLLVersion();
    // XP2 declaration 0x2c7c830
    virtual void GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const;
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
    // XP2 declaration 0x2c7ced0
    virtual GameCore::Interfaces::ICityOperations1 * GetCityOperations();
    // XP2 declaration 0x2c7ce90
    virtual GameCore::Interfaces::ICityCommands1 * GetCityCommands();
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
    virtual void SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig);
    // XP2 declaration 0x2c7d090
    virtual const ::Data::TypedVariantMap & GetConfiguration() const;
    // XP2 declaration 0x2c7d0b0
    virtual bool InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors);
    // XP2 declaration 0x2c7d1c0
    virtual bool SetCivilizationDefaults(::Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c7d0d0
    virtual bool ResolveScriptedValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d120
    virtual bool ResolveRandomValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d170
    virtual bool ResolveDependentValues(::Data::TypedVariantMap * pkConfig);
    // XP2 declaration 0x2c7d220
    virtual void InitializeSyncRandomSeed(int iSeed);
    // XP2 declaration 0x2c7d230
    virtual GameCore::Serializer::Result Save(::Serialization::OStream & saveStream);
    // XP2 declaration 0x2c7d240
    virtual GameCore::Serializer::Result Load(::Serialization::IStream & loadStream);
    // XP2 declaration 0x2c7d2b0
    virtual GameCore::Serializer::Result RestoreVisualState();
    // XP2 declaration 0x2c7d2e0
    virtual GameCore::Serializer::Result InitializeVisualState();
    // XP2 declaration 0x2c7d290
    virtual void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, ::Data::TypedVariantKeyedContainer * pkValues);
    // XP2 declaration 0x2c7d0c0
    virtual void PostInitialize(bool bWasLoad);
    // XP2 declaration 0x2c7d2f0
    virtual void StartupGame();
    // XP2 declaration 0x2c7d300
    virtual void ShutdownGame();
    // XP2 declaration 0x2c7d3d0
    virtual void UpdateCache(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2c7d3e0
    virtual void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);
    // XP2 declaration 0x2c7d280
    virtual bool EnableCacheUpdates(bool bState);
    // XP2 declaration 0x2c7d410
    virtual void CachingEventPlaybackComplete();
    // XP2 declaration 0x2c7d420
    virtual bool IsWorldBuilderActive();
    // XP2 declaration 0x2c7d440
    virtual GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder();
    // XP2 declaration 0x2c7c9f0
    virtual void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x2c7ca00
    virtual GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility();
    // XP2 declaration 0x2c7d310
    virtual void ReceiveMessage(int sender, ::Serialization::MemoryIStream & kStream);
    // XP2 declaration 0x2c7d320
    virtual void QueueMessage(int sender, ::Serialization::MemoryIStream & kStream);
    // XP2 declaration 0x2c7d330
    virtual void ProcessMessages();
    // XP2 declaration 0x2c7d340
    virtual bool HasPendingMessages();
    // XP2 declaration 0x2c7d350
    virtual bool SetMessageRecording(bool bState);
    // XP2 declaration 0x2c7d370
    virtual bool IsMessageRecording();
    // XP2 declaration 0x2c7d380
    virtual bool SetMessagePlayback(bool bState);
    // XP2 declaration 0x2c7d3a0
    virtual bool IsMessagePlayback();
    // XP2 declaration 0x2c7d3b0
    virtual bool HasMessagesToPlayback();
    // XP2 declaration 0x2c7d3c0
    virtual bool LoadMessageRecorderState(::Serialization::IStream & loadStream);
    // XP2 declaration 0x2c7d490
    virtual void RequestAction(GameCore::ActionTypes eAction, GameCore::PlayerTypes eRequester);
    // XP2 declaration 0x2c7d4f0
    virtual void RequestAction(GameCore::ActionTypes eAction, GameCore::PlayerTypes eRequester, const GameCore::Interfaces::VariantParameters & kParameters);
    // XP2 declaration 0x2c7e2c0
    virtual void RequestUnitOperation(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2c7e2d0
    virtual void RequestCityOperation(const GameCore::Player::ComponentID & kCity, GameCore::City::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2c7e2f0
    virtual void RequestPlayerOperation(GameCore::PlayerTypes ePlayer, GameCore::Player::Operations::Types::TypeHash eOperation, const GameCore::Interfaces::VariantParameters & kParameters);
    // XP2 declaration 0x2c7e3b0
    virtual bool CanStartPlayerOperation(GameCore::PlayerTypes ePlayer, GameCore::Player::Operations::Types::TypeHash eOperation, const GameCore::Interfaces::VariantParameters & kParameters, const bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2c7e480
    virtual void WriteHistoryLog();
    // XP2 declaration 0x2c7e4a0
    virtual void SetProfileParameter(uint uiParameter, const ::Data::TypedVariant & kValue);
    // XP2 declaration 0x2c7e4e0
    virtual void SetProfileParameters(uint uiParameter, const GameCore::Interfaces::VariantParameters & kParameters);
    // XP2 declaration 0x2c7c6b0
    static void * Allocate(size_t bytes);
    // XP2 declaration 0x2c7c690
    static void Free(void * p);
protected:
    // XP2 declaration 0x2c7c6d0
    Context();
    // XP2 declaration 0x2c7c870
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7c680
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c6a0
    static void * operator new(size_t bytes);
};

inline void Context::Destroy() {

}
}
namespace GameCore::Exports {
inline bool Context::IsTunerStateLoaded(const ::Types::IOPath * pszPath) {
    return m_pkContext->GetTuner().IsStateLoaded(pszPath);
}
}
namespace GameCore::Exports {
inline void Context::LoadTunerState(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().LoadState(pszPath);
}
}
namespace GameCore::Exports {
inline void Context::UnloadAllTunerStates(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().Uninitialize();
    m_pkContext->GetTuner().Initialize();
}
}
namespace GameCore::Exports {
inline void Context::UnloadTunerState(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().UnloadState(pszPath);
}
}
