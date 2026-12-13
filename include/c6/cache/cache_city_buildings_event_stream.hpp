#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildings::EventStream::Entry
namespace GameCore::Cache::CityBuildings::EventStream {
class Entry {
public:
    // XP2 declaration 0x270f2d0
    Entry();
    // XP2 declaration 0x270fc90
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_id;  // offset 0x4
    GameCore::Cache::City::Buildings::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::CityBuildings::EventStream::Manager
namespace GameCore::Cache::CityBuildings::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x270ed40
    Manager();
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
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x270e760
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x270e5c0
    static void RegisterEvents();
    // XP2 declaration 0x270e740
    static void UnregisterEvents();
    // XP2 declaration 0x270e8f0
    static void OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270e970
    static void OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270ea10
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270eb30
    static void OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270eb90
    static void OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x270e950
    static void OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
