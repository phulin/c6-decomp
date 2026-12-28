#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/Map/EventStream/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "GameCore/VisibilityLayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "Data/TypedVariantMap.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Cache/Map/EventStream/PlotAppealEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"
#include "GameCore/Cache/Map/EventStream/VisibilityEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Map/EventStream/Manager.hpp"
#include "au/GameCore/Cache/Map/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbdd0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.cpp",
        103, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLOT");
    Dispatcher::RegisterEntryType("PLOT_PROPERTIES");
    Dispatcher::RegisterEntryType("PLOT_APPEAL");
    Dispatcher::RegisterEntryType("VISIBILITY");
    RegisterEvents();
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotEntry>, 1408> ms_aPlotEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<VisibilityEntry>, 640> ms_aVisibilityEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotPropertiesEntry>, 768> ms_aPlotPropertiesEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotAppealEntry>, 512> ms_aPlotAppealEventInstances;

// Linux XP2 RVA 0x27bc440
void Manager::Uninitialize() {
    ms_aPlotEventInstances.destroy();
    ms_aVisibilityEventInstances.destroy();
    ms_aPlotPropertiesEventInstances.destroy();
    ms_aPlotAppealEventInstances.destroy();
}

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bcc20
void Manager::OnImprovementRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(2), pkEventData->kLocation);
    PublishMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation, false);
    PublishAdjacentMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcbe0
void Manager::OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(2), pkEventData->kLocation);
    PublishMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation, false);
    PublishAdjacentMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcc60
void Manager::OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(2), pkEventData->kLocation);
    PublishMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation, false);
    PublishAdjacentMapPlotImprovementYieldCacheUpdate(hEvent, pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcb30
void Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Map::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x27bcda0
void Manager::OnPlotCliffsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(9), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcdb0
void Manager::OnPlotFeatureChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(10), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcd60
void Manager::OnPlotMarkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(5), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcd70
void Manager::OnPlotOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(6), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcdd0
void Manager::OnPlotPassabilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(11), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcdc0
void Manager::OnPlotPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheDynamicPropertyUpdate(hEvent, pkEventData->kLocation, pkEventData->iData1);
}

// Linux XP2 RVA 0x27bcd90
void Manager::OnPlotRiversChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(8), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcd40
void Manager::OnPlotStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(0), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcd50
void Manager::OnPlotTerrainChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(4), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcd80
void Manager::OnPlotWorkersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(7), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcb80
void Manager::OnResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(1), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcb20
void Manager::OnResourceAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(1), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcec0
void Manager::OnRouteChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->hSubType == 0xa5eea1c0) return;
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(15), pkEventData->kLocation);
}

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bcb40
void Manager::OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(1), pkEventData->kLocation);
    PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, GameCore::Cache::Context::GetLocalObserver(), static_cast<GameCore::VisibilityLayerTypes>(-780130161));
}

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bcca0
void Manager::OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) {
            PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(-140290353));
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x27bccf0
void Manager::OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) {
            PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(288690214));
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x27bcb90
void Manager::OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) {
            PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(-780130161));
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x27bceb0
void Manager::OnRouteRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(15), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bcea0
void Manager::OnRouteAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(15), pkEventData->kLocation);
}

// Linux XP2 RVA 0x27bd2c0
void Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::Map::EditInstance();
    if (instance.GetPlot(kLocation)) {
        int i2 = 0;
        do {
            auto adjacentPlotLocation = instance.GetAdjacentPlotLocation(kLocation, static_cast<GameCore::DirectionTypes>(i2));
            if (adjacentPlotLocation.IsValid()) {
                auto* plot = instance.GetPlot(adjacentPlotLocation);
                if (plot) {
                    if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) PublishMapPlotImprovementYieldCacheUpdate(hEvent, adjacentPlotLocation, true);
                }
            }
            ++i2;
        } while ((i2 + 1) != 6);
        return;
    }
}

} // namespace GameCore::Cache::Map::EventStream
