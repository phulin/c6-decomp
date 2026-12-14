#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

extern KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 14336> ms_aEventInstances;

// Linux XP2 RVA 0x270c580 (implicit default constructor)
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x270c160
    static void Initialize();
protected:
    // XP2 declaration 0x270c1b0
    static void RegisterEvents();
public:
    // XP2 declaration 0x270c2b0
    static void Uninitialize();
protected:
    // XP2 declaration 0x270c2c0
    static void UnregisterEvents();
public:
    virtual const char * GetName() const;
    // XP2 declaration 0x270c2e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    static unsigned int Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x270c3f0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x270c450
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x270c460
    static void Clear();
protected:
    // XP2 declaration 0x270c470
    // DWARF: static void OnBuildQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnBuildQueueChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270c480
    static void OnCityBuildQueueCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
};

} // namespace GameCore::Cache::CityBuildQueue::EventStream
