#pragma once

#include "xp2/types.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "Data/typed_variant.hpp"
#include <functional>

namespace GameCore::Cache {

void GetEventData(const Data::TypedVariantMap&, Events::EventData1&);

class Dispatcher {
public:
    using SendEventHandler = std::function<void(unsigned int, const Events::EventData1*, const Data::TypedVariantMap*)>;
    using CacheEventHandler = std::function<void(const Events::CacheEventData&)>;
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
    static void Register(unsigned int hEvent, Dispatcher::SendEventHandler kSendEventHandler, Dispatcher::CacheEventHandler kCacheEventHandler);
    static void Send(unsigned int hEvent, const ::Data::TypedVariantMap * pkEventVariantMap);
    static bool AreUpdatesEnabled();
    // XP2 declaration 0x2723e40
    static void Receive(const GameCore::Events::CacheEventData & kEvent);
    static bool EnableUpdates(bool bState);
    static unsigned int GetMaxIdleReserveBytes();
    static void SetMaxIdleReserveBytes(unsigned int uiSizeBytes);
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

} // namespace GameCore::Cache
