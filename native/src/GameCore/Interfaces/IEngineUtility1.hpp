#pragma once

#include "GameCore/Interfaces/ICvUnknown.hpp"

#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ActionTypes.hpp"
#include "GameCore/PlayerColorTypes.hpp"

class FAutoArchiveFactory;
class FGameSyncInterface;
namespace String { template<unsigned int> class BufferIOPath; }
namespace Types {
template<class, class> class Vector;
namespace LinearAlloc { template<unsigned int, unsigned int> struct Default; }
}
namespace Data { class TypedVariantMap; }
namespace Serialization { class MemoryOStream; class OStream; }

namespace GameCore::Interfaces {

class IScriptSystem1;
class ILoggingManager1;
class IAchievements1;
class IHallofFame1;

// Civ6 EngineUtility address point 0x53a6c90 through IsRequestingPlayerReactivation
// at +0x120. Message, event, path list and manager result types are inferred.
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
    virtual void RequestTurnUnready(PlayerTypes, Events::TurnRequest::RequestSubTypes) = 0;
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
};

} // namespace GameCore::Interfaces
