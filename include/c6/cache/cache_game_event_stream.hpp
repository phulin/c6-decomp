#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::EventStream::GameEntry
namespace GameCore::Cache::Game::EventStream {
class GameEntry {
public:
    // XP2 declaration 0x274fdf0
    GameEntry();
    // XP2 declaration 0x2751150
    ~GameEntry();
    GameCore::Cache::Game::Instance::Values m_kValues;  // offset 0x0
    Data::TypedVariantMap m_kProperties;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::EventStream::GamePauseEntry
namespace GameCore::Cache::Game::EventStream {
class GamePauseEntry {
public:
    bool m_bNewState;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::EventStream::Manager
namespace GameCore::Cache::Game::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274f4e0
    Manager();
    // XP2 declaration 0x274f100
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274f170
    static uint AddPause(const GameCore::Game::Instance * pkGame, bool bState, bool bChildObjects);
    // XP2 declaration 0x274f1a0
    static void Process(GameCore::Cache::Game::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x274f240
    static void Destroy(GameCore::Cache::Game::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x274f280
    static void Clear();
    // XP2 declaration 0x274ed50
    static void Initialize();
    // XP2 declaration 0x274efa0
    static void Uninitialize();
    // XP2 declaration 0x274efd0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x274efe0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x274edc0
    static void RegisterEvents();
    // XP2 declaration 0x274efc0
    static void UnregisterEvents();
    // XP2 declaration 0x274f2a0
    static void OnTurnChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f310
    static void OnGamePauseChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f380
    static void OnGamePropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f300
    static void OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
