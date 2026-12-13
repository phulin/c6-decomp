#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameHeroesManager::EventStream::Entry
namespace GameCore::Cache::GameHeroesManager::EventStream {
struct Entry {
public:
    // XP2 declaration 0x275cca0
    Entry();
    // XP2 declaration 0x275d660
    ~Entry();
    GameCore::Cache::Game::HeroesManager::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHeroesManager::EventStream::Manager
namespace GameCore::Cache::GameHeroesManager::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275c700
    Manager();
    // XP2 declaration 0x275c480
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275c4c0
    static void Process(uint uiID);
    // XP2 declaration 0x275c520
    static void Destroy(uint uiID);
    // XP2 declaration 0x275c530
    static void Clear();
    // XP2 declaration 0x275c2a0
    static void Initialize();
    // XP2 declaration 0x275c3b0
    static void Uninitialize();
    // XP2 declaration 0x275c3d0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x275c3e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x275c2f0
    static void RegisterEvents();
    // XP2 declaration 0x275c3c0
    static void UnregisterEvents();
    // XP2 declaration 0x275c540
    static void OnHeroDiscovered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c5c0
    static void OnHeroUnitCreated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c620
    static void OnPlayerCanConstructChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c5a0
    static void OnGameHeroesManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
