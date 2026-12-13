#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::Manager
namespace GameCore::Cache::Player::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d2d30
    Manager();
    // XP2 declaration 0x27d2520
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d25e0
    static uint AddManager(bool bChildObjects);
    // XP2 declaration 0x27d2630
    static uint AddInitialization(GameCore::PlayerTypes ePlayer, bool bState, bool bChildObjects);
    // XP2 declaration 0x27d2670
    static void Process(GameCore::Cache::Player::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27d2770
    static void Destroy(GameCore::Cache::Player::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27d27b0
    static void Clear();
    // XP2 declaration 0x27d1e90
    static void Initialize();
    // XP2 declaration 0x27d2330
    static void Uninitialize();
    // XP2 declaration 0x27d2a90
    static void PublishCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d2b00
    static void PublishManagerCacheUpdate(uint hEvent);
    // XP2 declaration 0x27d2b50
    static void PublishInitializationCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer, bool bState);
    // XP2 declaration 0x27d2370
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27d2380
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27d1f00
    static void RegisterEvents();
    // XP2 declaration 0x27d2360
    static void UnregisterEvents();
    // XP2 declaration 0x27d27e0
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2850
    static void OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2870
    static void OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2890
    static void OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28a0
    static void OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28b0
    static void OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28d0
    static void OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28e0
    static void OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28f0
    static void OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2930
    static void OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2940
    static void OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2960
    static void OnPlayerAliveChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29b0
    static void OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29c0
    static void OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29d0
    static void OnPlayerPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2a00
    static void OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2a10
    static void OnTeamVictorious(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2840
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::PlayerEntry
namespace GameCore::Cache::Player::EventStream {
class PlayerEntry {
public:
    // XP2 declaration 0x27d2e40
    PlayerEntry();
    // XP2 declaration 0x27d2ef0
    ~PlayerEntry();
    // XP2 declaration 0x27d3c30
    PlayerEntry(GameCore::Cache::Player::EventStream::PlayerEntry &&);
    // XP2 declaration 0x27d4770
    PlayerEntry(const GameCore::Cache::Player::EventStream::PlayerEntry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Player::Reflection::Variants1 m_kVariants;  // offset 0x8
    Data::TypedVariantMap m_kProperties;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::PlayerInitializationEntry
namespace GameCore::Cache::Player::EventStream {
class PlayerInitializationEntry {
public:
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    bool m_bState;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::EventStream::PlayerManagerEntry
namespace GameCore::Cache::Player::EventStream {
class PlayerManagerEntry {
public:
    GameCore::PlayerTypes m_eLocalPlayer;  // offset 0x0
    GameCore::PlayerTypes m_eLocalObserver;  // offset 0x4
};
}
#endif // XP2 scaffold
