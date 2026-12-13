#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTechs::EventStream::Entry
namespace GameCore::Cache::PlayerTechs::EventStream {
class Entry {
public:
    // XP2 declaration 0x27edcc0
    Entry();
    // XP2 declaration 0x27ee6a0
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::Techs::Values m_kValues;  // offset 0x8
    std::__1::vector<int, std::__1::allocator<int> > m_TurnsLeftForTech;  // offset 0x100
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerTechs::EventStream::Manager
namespace GameCore::Cache::PlayerTechs::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ed730
    Manager();
    // XP2 declaration 0x27ed410
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ed4a0
    static void Process(uint uiID);
    // XP2 declaration 0x27ed500
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ed510
    static void Clear();
    // XP2 declaration 0x27ecd90
    static void Initialize();
    // XP2 declaration 0x27ed340
    static void Uninitialize();
    // XP2 declaration 0x27ed650
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ed360
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27ed370
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27ecde0
    static void RegisterEvents();
    // XP2 declaration 0x27ed350
    static void UnregisterEvents();
    // XP2 declaration 0x27ed520
    static void OnResearchYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed550
    static void OnResearchChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed560
    static void OnResearchQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed570
    static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed580
    static void OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed5c0
    static void OnResearchYieldChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed610
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed530
    static void OnPlayerTechCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
