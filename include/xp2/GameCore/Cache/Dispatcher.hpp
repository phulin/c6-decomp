#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache {

class Dispatcher {
public:
    // XP2 declaration 0x2722f80
    static void Initialize();
    // XP2 declaration 0x27230d0
    static void Uninitialize();
    // XP2 declaration 0x27231f0
    static void RegisterEntryType(unsigned int hType, const char * pszName);
    // XP2 declaration 0x27232f0
    static void RegisterEntryType(const char * pszName);
    // XP2 declaration 0x2723320
    static const char * GetEntryTypeName(unsigned int uiType);
    // XP2 declaration 0x27233a0
    static void Register(GameCore::Cache::System::EventStream::IComponentManager * pkComponentManager);
    // XP2 declaration 0x2723400
    // DWARF: static void Register(uint hEvent, GameCore::Cache::Dispatcher::SendEventHandler kSendEventHandler, GameCore::Cache::Dispatcher::CacheEventHandler kCacheEventHandler);
    static void Register(unsigned int hEvent, xp2::Type<"GameCore::Cache::Dispatcher::SendEventHandler"> kSendEventHandler, xp2::Type<"GameCore::Cache::Dispatcher::CacheEventHandler"> kCacheEventHandler);
    // XP2 declaration 0x2723550
    // DWARF: static void Send(uint hEvent, const Data::TypedVariantMap * pkEventVariantMap);
    static void Send(unsigned int hEvent, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2723640
    static bool AreUpdatesEnabled();
    // XP2 declaration 0x2723e40
    static void Receive(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2723ef0
    static bool EnableUpdates(bool bState);
    // XP2 declaration 0x2723f00
    static unsigned int GetMaxIdleReserveBytes();
    // XP2 declaration 0x2723f10
    static void SetMaxIdleReserveBytes(unsigned int uiSizeBytes);
    // XP2 declaration 0x2723f20
    static unsigned int GetMaxIdleReserveEntries(unsigned int uiEntrySize);
    // XP2 declaration 0x2723f40
    static void LogStatus();
    // XP2 declaration 0x2723fc0
    static GameCore::Interfaces::ILogFile1 * GetLogFile();
    // XP2 declaration 0x2723fe0
    static void DoProfile();
    // XP2 declaration 0x2723ff0
    static void CachingEventPlaybackComplete();
};

} // namespace xp2::GameCore::Cache
