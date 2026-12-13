#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerWMDs::EventStream::Entry
namespace GameCore::Cache::PlayerWMDs::EventStream {
class Entry {
public:
    // XP2 declaration 0x27f6780
    Entry();
    // XP2 declaration 0x27f6800
    ~Entry();
    // XP2 declaration 0x27f6d10
    Entry(GameCore::Cache::PlayerWMDs::EventStream::Entry &&);
    // XP2 declaration 0x27f7300
    Entry(const GameCore::Cache::PlayerWMDs::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::WMDs::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerWMDs::EventStream::Manager
namespace GameCore::Cache::PlayerWMDs::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f6710
    Manager();
    // XP2 declaration 0x27f64f0
    static uint Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6580
    static void Process(uint uiID);
    // XP2 declaration 0x27f65e0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27f65f0
    static void Clear();
    // XP2 declaration 0x27f6380
    static void Initialize();
    // XP2 declaration 0x27f6420
    static void Uninitialize();
    // XP2 declaration 0x27f6630
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f6440
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27f6450
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27f63d0
    static void RegisterEvents();
    // XP2 declaration 0x27f6430
    static void UnregisterEvents();
    // XP2 declaration 0x27f6600
    static void OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f6610
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
