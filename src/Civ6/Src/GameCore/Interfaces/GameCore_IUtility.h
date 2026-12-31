#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_OwnershipTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_LocalOptions.h"

class FAutoArchiveFactory;
class FGameSyncInterface;
namespace String { template<unsigned int> class BufferIOPath; }
namespace Types {
template<class, class> class Vector;
namespace LinearAlloc { template<unsigned int, unsigned int> struct Default; }
}
namespace Data { class TypedVariantMap; class TypedVariantVectorMap; }
namespace Serialization { class MemoryOStream; class OStream; }

namespace GameCore::Interfaces {

class IScriptSystem1;
class ILoggingManager1;
class IAchievements1;
class IHallofFame1;

// Civ6 EngineUtility address point 0x53a6c90 through GetCapabilityAllowance
// at +0x168 (0x32b5100). Message, event, configuration, path and manager
// result types are inferred from the host implementations and XP2 callers.
class IEngineUtility1 : public ICvUnknown {
public:
    // XP2 declaration 0x290bbc0
    static ::Types::GUID GetInterfaceId();
    virtual IScriptSystem1* GetScriptSystem() = 0;
    virtual ILoggingManager1* GetLoggingManager() = 0;
    virtual IAchievements1* GetAchievements() = 0;
    virtual IHallofFame1* GetHallofFame() = 0;
    virtual bool HasGameCoreLock() = 0;
    virtual void ReleaseGameCoreLock() = 0;
    virtual void GetGameCoreLock() = 0;
    virtual bool TryGameCoreLock() = 0;
    virtual bool IsGameCoreThread() = 0;
    virtual bool IsGameCoreExecuting() = 0;
    virtual bool IsAppThread() = 0;
    virtual bool RequestTurnUnready(PlayerTypes, Events::TurnRequest::RequestSubTypes) = 0;
    virtual int SendMessage(unsigned int) = 0;
    virtual int SendMessage(Serialization::MemoryOStream&) = 0;
    virtual int SendMessageToLocal(unsigned int) = 0;
    virtual int SendMessageToLocal(Serialization::MemoryOStream&) = 0;
    virtual void RegisterEvent(unsigned int) = 0;
    virtual void RegisterEventParameter(unsigned int, unsigned int, unsigned int) = 0;
    virtual int SendEvent(unsigned int, Serialization::OStream&) = 0;
    virtual int SendEvent(unsigned int, const Data::TypedVariantMap&) = 0;
    virtual int SendCacheUpdate(unsigned int, unsigned int, Events::CacheEventStreamID) = 0;
    virtual int SendCacheUpdate(unsigned int, Events::CacheEventStreamID) = 0;
    virtual int SendStatus(unsigned int, PlayerTypes, const Data::TypedVariantMap&) = 0;
    virtual int SendNotification(unsigned int, PlayerTypes, const Data::TypedVariantMap&) = 0;
    virtual PlayerTypes GetNetworkLocalPlayerID() = 0;
    virtual void GetPathList(const char*, ::Types::Vector<::String::BufferIOPath<260>, ::Types::LinearAlloc::Default<1, 0>>&) = 0;
    virtual bool GetFolder(const char*, ::String::BufferIOPath<260>&) const = 0;
    virtual void BeginReportingBlock(unsigned int) = 0;
    virtual void EndReportingBlock(unsigned int) = 0;
    virtual unsigned int GetTypeHash(PlayerColorTypes) = 0;
    virtual const char* GetTypeName(PlayerColorTypes) = 0;
    virtual FGameSyncInterface* GetGameSyncManager() const = 0;
    virtual FAutoArchiveFactory* GetAutoArchiveFactory() const = 0;
    virtual void ActionProcessed(ActionTypes) const = 0;
    virtual bool IsRequestingPlayerReactivation(PlayerTypes) const = 0;
    virtual void SetConfiguration(const Data::TypedVariantMap&) = 0;
    virtual int SendConfigurationEvent(unsigned int, const Data::TypedVariantVectorMap&, Data::TypedVariantMap*) = 0;
    virtual const char* GetGameplayDatabaseUri() const = 0;
    virtual const char* GetConfigurationDatabaseUri() const = 0;
    virtual bool IsModPath(const ::Types::IOPath*) const = 0;
    virtual bool ResolveModPath(const ::Types::IOPath*, ::String::BufferIOPath<260>&) const = 0;
    virtual const LocalOptions::MapType& GetLocalOptions() = 0;
    virtual const LocalOptions::MapType& GetLocalOptions(unsigned int) = 0;
    virtual AllowanceTypes GetCapabilityAllowance(PlayerTypes, unsigned int) const = 0;
};

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IEngineUtility1::GetInterfaceId() {
    static const ::Types::GUID id = {0x27ce99c2, 0x78a8, 0x41d5,
            {0x91, 0xa2, 0x56, 0x7c, 0x08, 0x3e, 0x47, 0xaf}};
    return id;
}
}
