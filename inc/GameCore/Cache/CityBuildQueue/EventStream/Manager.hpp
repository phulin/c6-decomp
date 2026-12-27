#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x270c380
    static uint Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x270c3f0
    static void Process(uint uiID);
    // XP2 declaration 0x270c450
    static void Destroy(uint uiID);
    // XP2 declaration 0x270c460
    static void Clear();
    // XP2 declaration 0x270c4a0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x270c160
    static void Initialize();
    // XP2 declaration 0x270c2b0
    static void Uninitialize();
    // XP2 declaration 0x270c2d0
    virtual const char * GetName() const;
    // XP2 declaration 0x270c2e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x270c1b0
    static void RegisterEvents();
    // XP2 declaration 0x270c2c0
    static void UnregisterEvents();
    // XP2 declaration 0x270c470
    static void OnBuildQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270c480
    static void OnCityBuildQueueCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::CityBuildQueue::EventStream
