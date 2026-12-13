#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerStats::EventStream::Entry
namespace GameCore::Cache::PlayerStats::EventStream {
class Entry {
public:
    // XP2 declaration 0x27eae90
    Entry();
    // XP2 declaration 0x27eaf10
    ~Entry();
    // XP2 declaration 0x27eb430
    Entry(GameCore::Cache::PlayerStats::EventStream::Entry &&);
    // XP2 declaration 0x27ebaa0
    Entry(const GameCore::Cache::PlayerStats::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerStats::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerStats::EventStream::Manager
namespace GameCore::Cache::PlayerStats::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27eae20
    Manager();
    // XP2 declaration 0x27eab50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27eabf0
    static void Process(uint uiID);
    // XP2 declaration 0x27eac50
    static void Destroy(uint uiID);
    // XP2 declaration 0x27eac60
    static void Clear();
    // XP2 declaration 0x27ea8f0
    static void Initialize();
    // XP2 declaration 0x27eaa80
    static void Uninitialize();
    // XP2 declaration 0x27ead40
    static void PublishStatsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27eaaa0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27eaab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27ea940
    static void RegisterEvents();
    // XP2 declaration 0x27eaa90
    static void UnregisterEvents();
    // XP2 declaration 0x27eac70
    static void OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eacb0
    static void OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eacc0
    static void OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eace0
    static void OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eac90
    static void OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
