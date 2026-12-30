#pragma once

namespace GameCore::Cache::Map::Terrain::EventStream {

enum class Command : int { ADD = 0, REMOVE = 1, UPDATE = 2, };

} // namespace GameCore::Cache::Map::Terrain::EventStream

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Map::Terrain::EventStream {

enum class Type : uint { COASTALLOWLAND = static_cast<uint>(-1936136707), };

} // namespace GameCore::Cache::Map::Terrain::EventStream

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

namespace GameCore::Cache::Map::Terrain::EventStream {

class CoastalLowLandEntry {
public:
    GameCore::Cache::Map::Terrain::EventStream::Command m_eCommand;
    GameCore::Map::Terrain::CoastalLowland m_kCoastalLowland;
};

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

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

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::Terrain::EventStream {
using EventCoastalLowLandEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>;
} // namespace GameCore::Cache::Map::Terrain::EventStream
