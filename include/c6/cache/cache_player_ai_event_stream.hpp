#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerAi::EventStream::Entry
namespace GameCore::Cache::PlayerAi::EventStream {
class Entry {
public:
    // XP2 declaration 0x27c6be0
    Entry();
    // XP2 declaration 0x27c6d30
    ~Entry();
    // XP2 declaration 0x27c7690
    Entry(GameCore::Cache::PlayerAi::EventStream::Entry &&);
    // XP2 declaration 0x27c8140
    Entry(const GameCore::Cache::PlayerAi::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kStrategicValues;  // offset 0x8
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > m_kCityIds;  // offset 0x98
    Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1, 0> > m_kCityValues;  // offset 0xb0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerAi::EventStream::Manager
namespace GameCore::Cache::PlayerAi::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c6b70
    Manager();
    // XP2 declaration 0x27c67d0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27c6980
    static void Process(uint uiID);
    // XP2 declaration 0x27c6a30
    static void Destroy(uint uiID);
    // XP2 declaration 0x27c6a40
    static void Clear();
    // XP2 declaration 0x27c66a0
    static void Initialize();
    // XP2 declaration 0x27c6700
    static void Uninitialize();
    // XP2 declaration 0x27c6720
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27c6730
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
    // XP2 declaration 0x27c6a50
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27c66f0
    static void RegisterEvents();
    // XP2 declaration 0x27c6710
    static void UnregisterEvents();
    // XP2 declaration 0x27c6ac0
    static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27c6ad0
    static void OnAiAdvisorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
