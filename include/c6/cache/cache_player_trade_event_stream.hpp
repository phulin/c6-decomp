#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTrade::EventStream::Entry
namespace GameCore::Cache::PlayerTrade::EventStream {
class Entry {
public:
    // XP2 declaration 0x27ef460
    Entry();
    // XP2 declaration 0x27ef4e0
    ~Entry();
    // XP2 declaration 0x27ef9f0
    Entry(GameCore::Cache::PlayerTrade::EventStream::Entry &&);
    // XP2 declaration 0x27efff0
    Entry(const GameCore::Cache::PlayerTrade::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerTrade::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTrade::EventStream::Manager
namespace GameCore::Cache::PlayerTrade::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ef430
    Manager();
    // XP2 declaration 0x27ef150
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ef2a0
    static void Process(uint uiID);
    // XP2 declaration 0x27ef300
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ef310
    static void Clear();
    // XP2 declaration 0x27ef020
    static void Initialize();
    // XP2 declaration 0x27ef130
    static void Uninitialize();
    // XP2 declaration 0x27ef350
    static void PublishTradeCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ef1f0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27ef200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27ef070
    static void RegisterEvents();
    // XP2 declaration 0x27ef140
    static void UnregisterEvents();
    // XP2 declaration 0x27ef320
    static void OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ef330
    static void OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
