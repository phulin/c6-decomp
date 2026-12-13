#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameGreatPeople::EventStream::Entry
namespace GameCore::Cache::GameGreatPeople::EventStream {
class Entry {
public:
    // XP2 declaration 0x2759a00
    Entry();
    // XP2 declaration 0x275a3c0
    ~Entry();
    GameCore::Cache::Game::GreatPeople::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameGreatPeople::EventStream::Manager
namespace GameCore::Cache::GameGreatPeople::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2759460
    Manager();
    // XP2 declaration 0x27592a0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x27592e0
    static void Process(uint uiID);
    // XP2 declaration 0x2759340
    static void Destroy(uint uiID);
    // XP2 declaration 0x2759350
    static void Clear();
    // XP2 declaration 0x2759130
    static void Initialize();
    // XP2 declaration 0x27591d0
    static void Uninitialize();
    // XP2 declaration 0x27591f0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2759200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2759180
    static void RegisterEvents();
    // XP2 declaration 0x27591e0
    static void UnregisterEvents();
    // XP2 declaration 0x2759360
    static void OnGreatPeopleTimelineChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27593c0
    static void OnGameGreatPeopleCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
