#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::CityBuildings::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x270e570
    static void Initialize();
protected:
    // XP2 declaration 0x270e5c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x270e730
    static void Uninitialize();
protected:
    // XP2 declaration 0x270e740
    static void UnregisterEvents();
public:
    // XP2 declaration 0x270e750
    virtual const char * GetName() const;
    // XP2 declaration 0x270e760
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x270e800
    static unsigned int Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x270e870
    static void Process(unsigned int uiID);
    // XP2 declaration 0x270e8d0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x270e8e0
    static void Clear();
protected:
    // XP2 declaration 0x270e8f0
    // DWARF: static void OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnBuildingChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x270e950
    static void OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x270e970
    // DWARF: static void OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnBuildingRemoved(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x270ea10
    // DWARF: static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGreatPersonActivated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x270eb30
    // DWARF: static void OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCityTransfered(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x270eb90
    // DWARF: static void OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPolicyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x270ed40
    Manager();
};

} // namespace xp2::GameCore::Cache::CityBuildings::EventStream
