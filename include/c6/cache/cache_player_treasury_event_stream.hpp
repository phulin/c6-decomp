#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTreasury::EventStream::Entry
namespace GameCore::Cache::PlayerTreasury::EventStream {
class Entry {
public:
    // XP2 declaration 0x27f2090
    Entry();
    // XP2 declaration 0x27f2ae0
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerTreasury::Reflection::Variants1 m_kVariants;  // offset 0x4
    GameAttribute m_GoldYield;  // offset 0x20
    GameAttribute m_TotalMaintenance;  // offset 0x80
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTreasury::EventStream::Manager
namespace GameCore::Cache::PlayerTreasury::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f1b00
    Manager();
    // XP2 declaration 0x27f1780
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27f1850
    static void Process(uint uiID);
    // XP2 declaration 0x27f18b0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27f18c0
    static void Clear();
    // XP2 declaration 0x27f10e0
    static void Initialize();
    // XP2 declaration 0x27f16b0
    static void Uninitialize();
    // XP2 declaration 0x27f1a20
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f16d0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27f16e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27f1130
    static void RegisterEvents();
    // XP2 declaration 0x27f16c0
    static void UnregisterEvents();
    // XP2 declaration 0x27f18d0
    static void OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1910
    static void OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27f1930
    static void OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1980
    static void OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1970
    static void OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f19e0
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
};
}
#endif // XP2 scaffold
