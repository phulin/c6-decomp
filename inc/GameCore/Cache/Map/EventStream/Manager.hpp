#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Data { class VariantContainer; }
namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "GameCore/Cache/Map/EventStream/Type.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/VisibilityLayerTypes.hpp"
#include "uint.hpp"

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

} // namespace GameCore::Cache::Map::EventStream
