#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::System::EventStream { class IComponentManager; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Interfaces { class ILogFile1; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

class EventStreamPolicy {
public:
    // XP2 declaration 0x2706ed0
    // XP2 declaration 0x270c6a0
    // XP2 declaration 0x270ee60
    // XP2 declaration 0x2710c90
    // XP2 declaration 0x2717980
    // XP2 declaration 0x27265c0
    // XP2 declaration 0x27292b0
    // XP2 declaration 0x2729300
    // XP2 declaration 0x273e4a0
    // XP2 declaration 0x273e4f0
    // XP2 declaration 0x273e540
    // XP2 declaration 0x273e590
    // XP2 declaration 0x273e5e0
    // XP2 declaration 0x273e630
    // XP2 declaration 0x2748d40
    // XP2 declaration 0x274d830
    // XP2 declaration 0x274f700
    // XP2 declaration 0x274f750
    // XP2 declaration 0x2753660
    // XP2 declaration 0x27536b0
    // XP2 declaration 0x2759590
    // XP2 declaration 0x275c830
    // XP2 declaration 0x2760100
    // XP2 declaration 0x2760150
    // XP2 declaration 0x27657c0
    // XP2 declaration 0x27689b0
    // XP2 declaration 0x276b740
    // XP2 declaration 0x27bdb50
    // XP2 declaration 0x27bdba0
    // XP2 declaration 0x27bdbf0
    // XP2 declaration 0x27bdc40
    // XP2 declaration 0x27c5140
    // XP2 declaration 0x27c6e10
    // XP2 declaration 0x27cc8f0
    // XP2 declaration 0x27cfc80
    // XP2 declaration 0x27d30f0
    // XP2 declaration 0x27d3140
    // XP2 declaration 0x27d3190
    // XP2 declaration 0x27d94e0
    // XP2 declaration 0x27db4b0
    // XP2 declaration 0x27dd030
    // XP2 declaration 0x27dee50
    // XP2 declaration 0x27e0a90
    // XP2 declaration 0x27e6670
    // XP2 declaration 0x27e8f50
    // XP2 declaration 0x27eaf80
    // XP2 declaration 0x27ed850
    // XP2 declaration 0x27ef590
    // XP2 declaration 0x27f1c20
    // XP2 declaration 0x27f6870
    // XP2 declaration 0x27fb740
    // XP2 declaration 0x27fd320
    // XP2 declaration 0x27ffc10
    // XP2 declaration 0x2801be0
    // XP2 declaration 0x28039f0
    // XP2 declaration 0x28086c0
    // XP2 declaration 0x280a190
    // XP2 declaration 0x2815d60
    template<class MethodT0>
    static void FreeNode(MethodT0 & kInstances, uint uiID);
};

// Linux XP2 template EventStreamPolicy.FreeNode
template<class Container>
void EventStreamPolicy::FreeNode(Container& instances, uint id) {
    if (!instances.is_element_valid(id)) return;
    instances.Free(id);
    if (!instances.size())
        instances.max_reserve(Dispatcher::GetMaxIdleReserveEntries(instances.entry_size()));
}

} // namespace GameCore::Cache
