#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Game::Economic::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2748770
    static void Initialize();
protected:
    // XP2 declaration 0x27487c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2748900
    static void Uninitialize();
protected:
    // XP2 declaration 0x2748910
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2748920
    virtual const char * GetName() const;
    // XP2 declaration 0x2748930
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27489d0
    static unsigned int Add(int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748a10
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2748a70
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2748a80
    static void Clear();
protected:
    // XP2 declaration 0x2748a90
    // DWARF: static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnImprovementChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2748ac0
    static void OnEconomicManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2748ae0
    // DWARF: static void OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnImprovementVisibilityChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2748b10
    // DWARF: static void OnCorporationNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCorporationNameChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x2748b40
    static void PublishUpdate(unsigned int hEvent, int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748c10
    Manager();
};

} // namespace xp2::GameCore::Cache::Game::Economic::EventStream
