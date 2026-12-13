#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameEras::EventStream::Entry
namespace GameCore::Cache::GameEras::EventStream {
struct Entry {
public:
    // XP2 declaration 0x274dca0
    Entry();
    // XP2 declaration 0x274e660
    ~Entry();
    GameCore::Cache::Game::Eras::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameEras::EventStream::Manager
namespace GameCore::Cache::GameEras::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274d700
    Manager();
    // XP2 declaration 0x274d360
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274d3a0
    static void Process(uint uiID);
    // XP2 declaration 0x274d400
    static void Destroy(uint uiID);
    // XP2 declaration 0x274d410
    static void Clear();
    // XP2 declaration 0x274d0d0
    static void Initialize();
    // XP2 declaration 0x274d290
    static void Uninitialize();
    // XP2 declaration 0x274d2b0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x274d2c0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x274d120
    static void RegisterEvents();
    // XP2 declaration 0x274d2a0
    static void UnregisterEvents();
    // XP2 declaration 0x274d420
    static void OnGameEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d4a0
    static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d620
    static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d500
    static void OnPlayerEraScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d560
    static void PlayerEraTransitionBegins(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d5c0
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d480
    static void OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
