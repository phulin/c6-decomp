#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameReligion::EventStream::Entry
namespace GameCore::Cache::GameReligion::EventStream {
class Entry {
public:
    // XP2 declaration 0x2768e20
    Entry();
    // XP2 declaration 0x27697e0
    ~Entry();
    GameCore::Cache::Game::Religion::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameReligion::EventStream::Manager
namespace GameCore::Cache::GameReligion::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2768880
    Manager();
    // XP2 declaration 0x27686c0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2768700
    static void Process(uint uiID);
    // XP2 declaration 0x2768760
    static void Destroy(uint uiID);
    // XP2 declaration 0x2768770
    static void Clear();
    // XP2 declaration 0x27684e0
    static void Initialize();
    // XP2 declaration 0x27685f0
    static void Uninitialize();
    // XP2 declaration 0x2768610
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2768620
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2768530
    static void RegisterEvents();
    // XP2 declaration 0x2768600
    static void UnregisterEvents();
    // XP2 declaration 0x2768780
    static void OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27687e0
    static void OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
