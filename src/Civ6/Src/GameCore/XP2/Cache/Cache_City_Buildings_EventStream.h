#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::CityBuildings::EventStream {

enum class Type : uint { STREAM_TYPE = 1703881888, };

} // namespace GameCore::Cache::CityBuildings::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::CityBuildings::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::City::Buildings::Values m_kValues;
};

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::CityBuildings::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x270e800
    static uint Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x270e870
    static void Process(uint uiID);
    // XP2 declaration 0x270e8d0
    static void Destroy(uint uiID);
    // XP2 declaration 0x270e8e0
    static void Clear();
    // XP2 declaration 0x270e570
    static void Initialize();
    // XP2 declaration 0x270e730
    static void Uninitialize();
    // XP2 declaration 0x270e750
    virtual const char * GetName() const;
    // XP2 declaration 0x270e760
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x270e5c0
    static void RegisterEvents();
    // XP2 declaration 0x270e740
    static void UnregisterEvents();
    // XP2 declaration 0x270e8f0
    static void OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270e970
    static void OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270ea10
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270eb30
    static void OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270eb90
    static void OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270e950
    static void OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::CityBuildings::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::CityBuildings::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>;
} // namespace GameCore::Cache::CityBuildings::EventStream
