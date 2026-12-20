#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"

class FGameSyncInterface;

namespace GameCore::Interfaces {

// Civ6 LoggingManager vtable 0x53a5fe0, address point 0x53a5ff0.
// Only the borrowed host operations used by the context are exposed.
struct ILoggingManager1 {
    virtual void SetLogFileName(unsigned int, const wchar_t*, unsigned int, const char*) = 0;
    virtual ILogFile1* GetLogFile(unsigned int) = 0;
};

class IEngineUtility1 {
public:
    // Civ6 EngineUtility address point 0x53a6c90, slot +0xa8 points to 0x32b4260.
    virtual int SendEvent(unsigned int, const ::Data::TypedVariantMap&);
    // Civ6 EngineUtility slot +0x130.
    virtual int SendConfigurationEvent(unsigned int, const ::Data::TypedVariantVectorMap&, ::Data::TypedVariantMap*);
    virtual bool HasGameCoreLock() = 0;
    virtual void ReleaseGameCoreLock() = 0;
    virtual void GetGameCoreLock() = 0;
    // Host operations at +0xb8, +0xe8 and +0xf0. The callers ignore the return values.
    virtual void SendCacheEvent(unsigned, Events::CacheEventStreamID) = 0;
    virtual void BeginEventBlock(unsigned) = 0;
    virtual void EndEventBlock(unsigned) = 0;
    // Borrowed host services at +0x108, +0x158 and +0x160.
    virtual FGameSyncInterface* GetGameSyncManager();
    virtual const LocalOptions::MapType& GetLocalOptions();
    virtual const LocalOptions::MapType& GetLocalOptions(unsigned int);
    // Civ6 EngineUtility slot +0xc0 points to 0x32b4dc0.
    virtual int SendStatus(unsigned int, PlayerTypes, const ::Data::TypedVariantMap&);
    // XP2 declaration 0x290bbc0
    static ::Types::GUID GetInterfaceId();
};
} // namespace GameCore::Interfaces
