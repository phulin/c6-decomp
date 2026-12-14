#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Map::Terrain::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2815770
    static void Initialize();
protected:
    // XP2 declaration 0x28157c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2815840
    static void Uninitialize();
protected:
    // XP2 declaration 0x2815850
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2815860
    virtual const char * GetName() const;
    // XP2 declaration 0x2815870
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2815910
    static unsigned int Add(GameCore::Cache::Map::Terrain::EventStream::Type eType, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects);
    // XP2 declaration 0x2815990
    static void Process(GameCore::Cache::Map::Terrain::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x2815a40
    static void Destroy(GameCore::Cache::Map::Terrain::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x2815a60
    static void Clear();
protected:
    // XP2 declaration 0x2815a70
    // DWARF: static void OnPlotTerrainSubTypeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlotTerrainSubTypeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2815af0
    static void OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2815b00
    // DWARF: static void OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlotTerrainStateChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x2815b10
    static void PublishMapPlotCacheUpdate(unsigned int hEvent, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2815c10
    Manager();
};

} // namespace xp2::GameCore::Cache::Map::Terrain::EventStream
