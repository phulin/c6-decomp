#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }
namespace Data { class TypedVariantKeyedContainer; }
namespace Data { class TypedVariantMap; }
namespace Database { class IDatabaseConnection1; }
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IContext1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7e540
    static ::Types::GUID GetInterfaceId();
    virtual ::Types::GUID GetDLLGUID() = 0;
    virtual const char * GetDLLVersion() = 0;
    virtual void GetSerializationVersion(uint *, uint *, const char **) const = 0;
    virtual void Initialize() = 0;
    virtual void Uninitialize() = 0;
    virtual bool IsInitialied() = 0;
    virtual void StartupGame() = 0;
    virtual void ShutdownGame() = 0;
    virtual bool InitializeDatabase(::Database::IDatabaseConnection1 *) const = 0;
    virtual bool ValidateDatabase(::Database::IDatabaseConnection1 *) const = 0;
    virtual void SetEngineInterface(GameCore::Interfaces::IEngineUtility1 *) = 0;
    virtual GameCore::Interfaces::IScriptSystemUtility1 * GetScriptSystemUtility() = 0;
    virtual int GetMaxPlayers() const = 0;
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;
    virtual GameCore::PlayerTypes GetLocalObserver() const = 0;
    virtual GameCore::Interfaces::ContextUpdateResult Update(bool) = 0;
    virtual GameCore::Interfaces::IGame1 * GetGame() = 0;
    virtual GameCore::Interfaces::IGameAsynch1 * GetGameAsynch() = 0;
    virtual const GameCore::Interfaces::IGame1 * GetCacheGame() const = 0;
    virtual GameCore::Interfaces::IMap1 * GetMap() = 0;
    virtual const GameCore::Interfaces::IMap1 * GetCacheMap() const = 0;
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) = 0;
    virtual const GameCore::Interfaces::IPlayer1 * GetCachePlayer(GameCore::PlayerTypes) const = 0;
    virtual GameCore::Interfaces::IPlayerVisibilityManager1 * GetPlayerVisibilityManager() = 0;
    virtual const GameCore::Interfaces::IPlayerVisibilityManager1 * GetCachePlayerVisibilityManager() const = 0;
    virtual GameCore::Interfaces::IUnitOperations1 * GetUnitOperations() = 0;
    virtual GameCore::Interfaces::IUnitCommands1 * GetUnitCommands() = 0;
    virtual GameCore::Interfaces::ICityOperations1 * GetCityOperations() = 0;
    virtual GameCore::Interfaces::ICityCommands1 * GetCityCommands() = 0;
    virtual GameCore::Interfaces::ICalendar1 * GetCalendar() = 0;
    virtual GameCore::Interfaces::IDefinitions1 * GetDefinitions() = 0;
    virtual GameCore::Interfaces::IDiplomacyManager1 * GetDiplomacyManager() = 0;
    virtual GameCore::Interfaces::IYieldManager1 * GetYieldManager() = 0;
    virtual GameCore::Interfaces::IGameCapabilities1 * GetGameCapabilities() = 0;
    virtual void SetConfiguration(const ::Data::TypedVariantMap &) = 0;
    virtual const ::Data::TypedVariantMap & GetConfiguration() const = 0;
    virtual bool InitializeNewGame(const ::Data::TypedVariantMap *, GameCore::Interfaces::IErrorResults1 *) = 0;
    virtual bool SetCivilizationDefaults(::Data::TypedVariantMap *, GameCore::PlayerTypes) = 0;
    virtual bool ResolveScriptedValues(::Data::TypedVariantMap *) = 0;
    virtual bool ResolveRandomValues(::Data::TypedVariantMap *) = 0;
    virtual bool ResolveDependentValues(::Data::TypedVariantMap *) = 0;
    virtual void InitializeSyncRandomSeed(int) = 0;
    virtual void PostInitialize(bool) = 0;
    virtual GameCore::Serializer::Result Save(::Serialization::OStream &) = 0;
    virtual GameCore::Serializer::Result Load(::Serialization::IStream &) = 0;
    virtual GameCore::Serializer::Result RestoreVisualState() = 0;
    virtual GameCore::Serializer::Result InitializeVisualState() = 0;
    virtual void OnSaveComplete(int, int, int, bool, ::Data::TypedVariantKeyedContainer *) = 0;
    virtual void UpdateCache(const GameCore::Events::CacheEventData &) = 0;
    virtual bool EnableCacheUpdates(bool) = 0;
    virtual void UpdateCache(const GameCore::Player::ComponentID &, bool) = 0;
    virtual void CachingEventPlaybackComplete() = 0;
    virtual bool IsWorldBuilderActive() = 0;
    virtual GameCore::Interfaces::IWorldBuilder1 * GetWorldBuilder() = 0;
    virtual void InitializeTuner() = 0;
    virtual bool IsTunerStateLoaded(const ::Types::IOPath *) = 0;
    virtual void LoadTunerState(const ::Types::IOPath *) = 0;
    virtual void UnloadTunerState(const ::Types::IOPath *) = 0;
    virtual void UnloadAllTunerStates(const ::Types::IOPath *) = 0;
    virtual void SetProfileParameter(uint, const ::Data::TypedVariant &) = 0;
    virtual void SetProfileParameters(uint, const GameCore::Interfaces::VariantParameters &) = 0;
    virtual void RequestAction(GameCore::ActionTypes, GameCore::PlayerTypes) = 0;
    virtual void RequestAction(GameCore::ActionTypes, GameCore::PlayerTypes, const GameCore::Interfaces::VariantParameters &) = 0;
    virtual void RequestUnitOperation(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
    virtual void RequestCityOperation(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const ::Data::TypedVariantMap &) = 0;
    virtual void RequestPlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, const GameCore::Interfaces::VariantParameters &) = 0;
    virtual bool CanStartPlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, const GameCore::Interfaces::VariantParameters &, const bool, ::Data::TypedVariantMap *) = 0;
    virtual void ReceiveMessage(int, ::Serialization::MemoryIStream &) = 0;
    virtual void QueueMessage(int, ::Serialization::MemoryIStream &) = 0;
    virtual void ProcessMessages() = 0;
    virtual bool HasPendingMessages() = 0;
    virtual bool SetMessageRecording(bool) = 0;
    virtual bool IsMessageRecording() = 0;
    virtual bool SetMessagePlayback(bool) = 0;
    virtual bool IsMessagePlayback() = 0;
    virtual bool HasMessagesToPlayback() = 0;
    virtual bool LoadMessageRecorderState(::Serialization::IStream &) = 0;
    virtual void WriteHistoryLog() = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7e540
inline ::Types::GUID IContext1::GetInterfaceId() {
    static const ::Types::GUID id = {0x18f5e4e8, 0xef60, 0x4c8d, {0xbb, 0x1b, 0x38, 0x34, 0xcc, 0x57, 0x10, 0x31}};
    return id;
}

} // namespace GameCore::Interfaces
