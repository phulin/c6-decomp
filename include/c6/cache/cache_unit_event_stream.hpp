#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::EventStream::Entry
namespace GameCore::Cache::Unit::EventStream {
class Entry {
public:
    // XP2 declaration 0x27ffae0
    Entry();
    // XP2 declaration 0x27ffb90
    ~Entry();
    // XP2 declaration 0x2800130
    Entry(GameCore::Cache::Unit::EventStream::Entry &&);
    // XP2 declaration 0x2800830
    Entry(const GameCore::Cache::Unit::EventStream::Entry &);
    GameCore::Cache::Unit::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Unit::Reflection::Constants1 m_kConstants;  // offset 0x4
    GameCore::Unit::Reflection::Variants1 m_kVariants;  // offset 0x10
    Data::TypedVariantMap m_kProperties;  // offset 0xc8
    uint m_uiMapLayer;  // offset 0x120
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::EventStream::Manager
namespace GameCore::Cache::Unit::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ffa70
    Manager();
    // XP2 declaration 0x27ff2d0
    static uint Add(GameCore::Cache::Unit::EventStream::Command eCommand, const GameCore::Unit::Instance * pkUnit, uint uiMapLayer, bool bChildObjects);
    // XP2 declaration 0x27ff3b0
    static void Process(uint uiID);
    // XP2 declaration 0x27ff410
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ff420
    static void Clear();
    // XP2 declaration 0x27fe7d0
    static void Initialize();
    // XP2 declaration 0x27ff200
    static void Uninitialize();
    // XP2 declaration 0x27ff8e0
    static void PublishCreate(uint hEvent, const GameCore::Player::ComponentID & kID, uint uiMapLayer);
    // XP2 declaration 0x27ff860
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27ff990
    static void PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27ff220
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27ff230
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27fe820
    static void RegisterEvents();
    // XP2 declaration 0x27ff210
    static void UnregisterEvents();
    // XP2 declaration 0x27ff460
    static void OnUnitCreateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff430
    static void OnUnitUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff470
    static void OnUnitDestroyEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff480
    static void OnFormationUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff590
    static void OnPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff650
    static void OnLocalPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff7d0
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff800
    static void OnBarbarianSpottedCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff730
    static void OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff760
    static void OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff790
    static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff7a0
    static void OnCivicCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff7b0
    static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff7c0
    static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff830
    static void OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ff440
    static void OnUnitCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
