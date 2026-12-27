#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Cache/Map/Terrain/EventStream/Command.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/Type.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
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
    virtual const char * GetName() const;
    // XP2 declaration 0x2815870
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x28157c0
    static void RegisterEvents();
    // XP2 declaration 0x2815850
    static void UnregisterEvents();
    // XP2 declaration 0x2815a70
    static void OnPlotTerrainSubTypeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2815b00
    static void OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2815af0
    static void OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Map::Terrain::EventStream
