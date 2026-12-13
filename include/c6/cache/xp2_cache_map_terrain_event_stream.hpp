#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry
namespace GameCore::Cache::Map::Terrain::EventStream {
class CoastalLowLandEntry {
public:
    GameCore::Cache::Map::Terrain::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Map::Terrain::CoastalLowland m_kCoastalLowland;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Terrain::EventStream::Manager
namespace GameCore::Cache::Map::Terrain::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2815c10
    Manager();
    // XP2 declaration 0x2815910
    static uint Add(GameCore::Cache::Map::Terrain::EventStream::Type eType, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects);
    // XP2 declaration 0x2815990
    static void Process(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2815a40
    static void Destroy(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2815a60
    static void Clear();
    // XP2 declaration 0x2815770
    static void Initialize();
    // XP2 declaration 0x2815840
    static void Uninitialize();
    // XP2 declaration 0x2815b10
    static void PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2815860
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2815870
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x28157c0
    static void RegisterEvents();
    // XP2 declaration 0x2815850
    static void UnregisterEvents();
    // XP2 declaration 0x2815a70
    static void OnPlotTerrainSubTypeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2815b00
    static void OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2815af0
    static void OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
