#pragma once

namespace GameCore::Cache::Map::EventStream {

enum class Command : int { UPDATE_PLOT_COMPLETE = 0, UPDATE_PLOT_RESOURCE = 1, UPDATE_PLOT_IMPROVEMENT = 2, UPDATE_PLOT_VISIBILITY_LAYER = 3, UPDATE_PLOT_TERRAIN = 4, UPDATE_PLOT_MARKER = 5, UPDATE_PLOT_OWNERSHIP = 6, UPDATE_PLOT_WORKERS = 7, UPDATE_PLOT_RIVERS = 8, UPDATE_PLOT_CLIFFS = 9, UPDATE_PLOT_FEATURE = 10, UPDATE_PLOT_PASSABILITY = 11, UPDATE_PLOT_CACHE_PROPERTIES = 12, UPDATE_PLOT_DYNAMIC_PROPERTIES = 13, UPDATE_PLOT_APPEAL = 14, UPDATE_PLOT_ROUTE = 15, };

} // namespace GameCore::Cache::Map::EventStream

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Map::EventStream {

enum class Type : uint { PLOT = 2010226114, PLOT_PROPERTIES = static_cast<uint>(-320260489), PLOT_APPEAL = static_cast<uint>(-1160119847), VISIBILITY = static_cast<uint>(-1511087680), };

} // namespace GameCore::Cache::Map::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

namespace GameCore::Cache::Map::EventStream {

class PlotEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;
    GameCore::Map::Plot::Reflection::CacheVariants1 m_kCacheVariants;
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kCityAttributes;
};

} // namespace GameCore::Cache::Map::EventStream

namespace Data { class VariantContainer; }

namespace GameCore::Cache::Map::EventStream {

class PlotPropertiesEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    uint m_uiPlotIndex;
    uint m_hKey;
    ::Data::VariantContainer * m_pkProperties;
    bool m_bSingleVariant;
    // XP2 declaration 0x27bbd40
    PlotPropertiesEntry();
    // XP2 declaration 0x27bbd50
    PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs);
    // XP2 declaration 0x27bbd70
    PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs);
    // XP2 declaration 0x27bbda0
    ~PlotPropertiesEntry();
    // XP2 declaration 0x27bbdb0
    void Clear();
};

} // namespace GameCore::Cache::Map::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map::EventStream {

class VisibilityEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiPlotIndex;
    GameCore::VisibilityLayerTypes m_eLayerType;
    int m_iLayerValue;
    bool m_bRevealed;
};

struct PlotAppealEntryValue {
    int m_iAppeal;
    // XP2 declaration 0x27be1d0
    PlotAppealEntryValue() : m_iAppeal(0) {}
    // XP2 declaration 0x27bde70
    void Set(int iAppeal) { m_iAppeal = iAppeal; }
};

class PlotAppealEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    uint m_uiPlotIndex;
    GameCore::Cache::Map::EventStream::PlotAppealEntryValue m_kAppeal;
};

} // namespace GameCore::Cache::Map::EventStream

namespace Data { class TypedVariantMap; }
namespace Data { class VariantContainer; }
namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Map::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27bc6c0
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects);
    // XP2 declaration 0x27bc800
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, GameCore::PlayerTypes ePlayer, const GameCore::Map::Player::Visibility::Instance * pkVisibility, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayerType, bool bChildObjects);
    // XP2 declaration 0x27bc750
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, uint uiPlotIndex, uint hKey, ::Data::VariantContainer * pkProperties);
    // XP2 declaration 0x27bc890
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::PlotAppealEntry && kEntry);
    // XP2 declaration 0x27bc8d0
    static void Process(GameCore::Cache::Map::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27bca90
    static void Destroy(GameCore::Cache::Map::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27bcaf0
    static void Clear();
    // XP2 declaration 0x27bbdd0
    static void Initialize();
    // XP2 declaration 0x27bc440
    static void Uninitialize();
    // XP2 declaration 0x27bcee0
    static void PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27bd370
    static void PublishVisibilityCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::VisibilityLayerTypes eLayer);
    // XP2 declaration 0x27bd050
    static void PublishMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, bool bForceRemove);
    // XP2 declaration 0x27bd2c0
    static void PublishAdjacentMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27bcf60
    static void PublishMapPlotCacheDynamicPropertyUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, uint uiKey);
    // XP2 declaration 0x27bc490
    virtual const char * GetName() const;
    // XP2 declaration 0x27bc4a0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27bbe40
    static void RegisterEvents();
    // XP2 declaration 0x27bc480
    static void UnregisterEvents();
    // XP2 declaration 0x27bcb20
    static void OnResourceAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb40
    static void OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb80
    static void OnResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb90
    static void OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcbe0
    static void OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcc20
    static void OnImprovementRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcc60
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcca0
    static void OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bccf0
    static void OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd50
    static void OnPlotTerrainChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd60
    static void OnPlotMarkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd70
    static void OnPlotOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd80
    static void OnPlotWorkersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd40
    static void OnPlotStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd90
    static void OnPlotRiversChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcda0
    static void OnPlotCliffsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdb0
    static void OnPlotFeatureChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdc0
    static void OnPlotPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdd0
    static void OnPlotPassabilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcde0
    static void OnPlotAppealChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcea0
    static void OnRouteAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bceb0
    static void OnRouteRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcec0
    static void OnRouteChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb30
    static void OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

}

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::EventStream {
using EventPlotEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>;
} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {
using EventVisibilityEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>;
} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {
using EventPlotPropertiesEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>;
} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {
using EventPlotAppealEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>;
} // namespace GameCore::Cache::Map::EventStream
