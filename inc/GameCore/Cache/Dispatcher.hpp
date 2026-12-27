#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::System::EventStream { class IComponentManager; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Interfaces { class ILogFile1; }

#include "fastdelegate/FastDelegate1.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "uint.hpp"

namespace GameCore::Cache {

class Dispatcher {
    enum LoggingType { CACHE_PERF_LOGGING = -1801659264, CACHE_DISPATCHER_LOGGING = -2124127870, };
public:
    using SendEventHandler = fastdelegate::FastDelegate3<unsigned int, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *, void>;
    using CacheEventHandler = fastdelegate::FastDelegate1<const GameCore::Events::CacheEventData &, void>;
    // XP2 declaration 0x2722f80
    static void Initialize();
    // XP2 declaration 0x27230d0
    static void Uninitialize();
    // XP2 declaration 0x27233a0
    static void Register(GameCore::Cache::System::EventStream::IComponentManager * pkComponentManager);
    // XP2 declaration 0x27231f0
    static void RegisterEntryType(uint hType, const char * pszName);
    // XP2 declaration 0x27232f0
    static void RegisterEntryType(const char * pszName);
    // XP2 declaration 0x2723320
    static const char * GetEntryTypeName(uint uiType);
    // XP2 declaration 0x2723400
    static void Register(uint hEvent, GameCore::Cache::Dispatcher::SendEventHandler kSendEventHandler, GameCore::Cache::Dispatcher::CacheEventHandler kCacheEventHandler);
    // XP2 declaration 0x2723550
    static void Send(uint hEvent, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2723e40
    static void Receive(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2723ef0
    static bool EnableUpdates(bool bState);
    // XP2 declaration 0x2723640
    static bool AreUpdatesEnabled();
    // XP2 declaration 0x2723ff0
    static void CachingEventPlaybackComplete();
    // XP2 declaration 0x2723f20
    static uint GetMaxIdleReserveEntries(uint uiEntrySize);
    // XP2 declaration 0x2723f00
    static uint GetMaxIdleReserveBytes();
    // XP2 declaration 0x2723f10
    static void SetMaxIdleReserveBytes(uint uiSizeBytes);
    // XP2 declaration 0x2723fe0
    static void DoProfile();
    // XP2 declaration 0x2723f40
    static void LogStatus();
    // XP2 declaration 0x2723fc0
    static GameCore::Interfaces::ILogFile1 * GetLogFile();
};

} // namespace GameCore::Cache
