#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerResources::EventStream::Entry
namespace GameCore::Cache::PlayerResources::EventStream {
class Entry {
public:
    // XP2 declaration 0x27e93c0
    Entry();
    // XP2 declaration 0x27e9d80
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::Resources::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerResources::EventStream::Manager
namespace GameCore::Cache::PlayerResources::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e8e30
    Manager();
    // XP2 declaration 0x27e8bd0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e8c30
    static void Process(uint uiID);
    // XP2 declaration 0x27e8c90
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e8ca0
    static void Clear();
    // XP2 declaration 0x27e8970
    static void Initialize();
    // XP2 declaration 0x27e8b00
    static void Uninitialize();
    // XP2 declaration 0x27e8d50
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e8b20
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27e8b30
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27e8cb0
    static void OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8ce0
    static void OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8d00
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8cc0
    static void OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27e89c0
    static void RegisterEvents();
    // XP2 declaration 0x27e8b10
    static void UnregisterEvents();
};
}
#endif // XP2 scaffold
