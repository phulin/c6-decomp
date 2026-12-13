#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::Manager
namespace GameCore::Cache::GameHistoryManager::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275fed0
    Manager();
    // XP2 declaration 0x275fbc0
    static uint Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275fc50
    static void Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x275fd00
    static void Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x275fd30
    static void Clear();
    // XP2 declaration 0x275f9b0
    static void Initialize();
    // XP2 declaration 0x275fa60
    static void Uninitialize();
    // XP2 declaration 0x275fa90
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x275faa0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x275fa10
    static void RegisterEvents();
    // XP2 declaration 0x275fa80
    static void UnregisterEvents();
    // No separate body
    static void OnGameEraChanged(uint, const GameCore::Events::EventData1 *, const Data::TypedVariantMap *);
    // XP2 declaration 0x275fd50
    static void OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // No separate body
    static void OnPlayerAgeChanged(uint, const GameCore::Events::EventData1 *, const Data::TypedVariantMap *);
    // No separate body
    static void OnPlayerDarkAgeChanged(uint, const GameCore::Events::EventData1 *, const Data::TypedVariantMap *);
    // XP2 declaration 0x275fdb0
    static void OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::MomentEntry
namespace GameCore::Cache::GameHistoryManager::EventStream {
class MomentEntry {
public:
    // XP2 declaration 0x2761000
    MomentEntry();
    // XP2 declaration 0x2761d70
    ~MomentEntry();
    GameCore::Cache::Game::History::Manager::Moment m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry
namespace GameCore::Cache::GameHistoryManager::EventStream {
class RebuildEntry {
public:
    // XP2 declaration 0x27607f0
    RebuildEntry();
    // XP2 declaration 0x2761b60
    ~RebuildEntry();
    GameCore::Cache::Game::History::Manager::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold
