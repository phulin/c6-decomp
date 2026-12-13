#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameVictory::EventStream::Entry
namespace GameCore::Cache::GameVictory::EventStream {
class Entry {
public:
    // XP2 declaration 0x276bbb0
    Entry();
    // XP2 declaration 0x276c570
    ~Entry();
    GameCore::Cache::Game::VictoryManager::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameVictory::EventStream::Manager
namespace GameCore::Cache::GameVictory::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x276b610
    Manager();
    // XP2 declaration 0x276b440
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x276b490
    static void Process(uint uiID);
    // XP2 declaration 0x276b4f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x276b500
    static void Clear();
    // XP2 declaration 0x276b1f0
    static void Initialize();
    // XP2 declaration 0x276b370
    static void Uninitialize();
    // XP2 declaration 0x276b390
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x276b3a0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x276b240
    static void RegisterEvents();
    // XP2 declaration 0x276b380
    static void UnregisterEvents();
    // XP2 declaration 0x276b510
    static void OnPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x276b570
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
