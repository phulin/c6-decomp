#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::EventStream::Entry
namespace GameCore::Cache::Game::Economic::EventStream {
struct Entry {
public:
    int m_iPlotID;  // offset 0x0
    GameCore::ImprovementTypes eImprovement;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::EventStream::Manager
namespace GameCore::Cache::Game::Economic::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2748c10
    Manager();
    // XP2 declaration 0x27489d0
    static uint Add(int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748a10
    static void Process(uint uiID);
    // XP2 declaration 0x2748a70
    static void Destroy(uint uiID);
    // XP2 declaration 0x2748a80
    static void Clear();
    // XP2 declaration 0x2748b40
    static void PublishUpdate(uint hEvent, int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748770
    static void Initialize();
    // XP2 declaration 0x2748900
    static void Uninitialize();
    // XP2 declaration 0x2748920
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2748930
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27487c0
    static void RegisterEvents();
    // XP2 declaration 0x2748910
    static void UnregisterEvents();
    // XP2 declaration 0x2748a90
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748ae0
    static void OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748b10
    static void OnCorporationNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748ac0
    static void OnEconomicManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
