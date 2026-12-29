#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::EventStream {

using EventPlotEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class VisibilityEntry; }

namespace GameCore::Cache::Map::EventStream {

using EventVisibilityEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }

namespace GameCore::Cache::Map::EventStream {

using EventPlotPropertiesEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }

namespace GameCore::Cache::Map::EventStream {

using EventPlotAppealEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }

namespace GameCore::Cache::Map::EventStream {

using PlotAppealEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }

namespace GameCore::Cache::Map::EventStream {

using PlotPropertiesEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class VisibilityEntry; }

namespace GameCore::Cache::Map::EventStream {

using VisibilityEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>;

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::EventStream { class PlotEntry; }

namespace GameCore::Cache::Map::EventStream {

using PlotEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>;

} // namespace GameCore::Cache::Map::EventStream

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/EventStream/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbdd0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Map_EventStream.cpp"),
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

// Linux XP2 RVA 0x27bcb40
void Manager::OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(1), pkEventData->kLocation);
    PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, GameCore::Cache::Context::GetLocalObserver(), static_cast<GameCore::VisibilityLayerTypes>(-780130161));
}

// Linux XP2 RVA 0x27bc750
uint Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, uint uiPlotIndex, uint hKey, ::Data::VariantContainer * pkProperties) {
    if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(-320260489)) {
        GameCore::Cache::Map::EventStream::PlotPropertiesEntry plotPropertiesEntry;
        plotPropertiesEntry.m_eCommand = eCommand;
        plotPropertiesEntry.m_hKey = hKey;
        plotPropertiesEntry.m_uiPlotIndex = uiPlotIndex;
        plotPropertiesEntry.m_pkProperties = pkProperties;
#ifdef _MSC_VER
        // The copy constructor only copies the key. Move the owned payload into the stream.
        return ms_aPlotPropertiesEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<PlotPropertiesEntry>(
            std::move(plotPropertiesEntry)));
#else
        return static_cast<uint>(ms_aPlotPropertiesEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>(plotPropertiesEntry)));
#endif
    }
    return 0xffffffff;
}

// Linux XP2 RVA 0x27bc890
uint Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::PlotAppealEntry && kEntry) {
    if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(-1160119847)) return static_cast<uint>(ms_aPlotAppealEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>(kEntry)));
    return 0xffffffff;
}

// Linux XP2 RVA 0x27bca90
void Manager::Destroy(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    if (eType <= static_cast<GameCore::Cache::Map::EventStream::Type>(-320260490)) {
        if (eType != static_cast<GameCore::Cache::Map::EventStream::Type>(-1511087680)) {
            if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(-1160119847)) {
                GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512> >(ms_aPlotAppealEventInstances, uiID);
                return;
            }
            return;
        }
        GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640> >(ms_aVisibilityEventInstances, uiID);
        return;
    }
    if (eType != static_cast<GameCore::Cache::Map::EventStream::Type>(-320260489)) {
        if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(2010226114)) {
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408> >(ms_aPlotEventInstances, uiID);
            return;
        }
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768> >(ms_aPlotPropertiesEventInstances, uiID);
}

// Linux XP2 RVA 0x27bc490
const char * Manager::GetName() const {
    return "Map";
}

// Linux XP2 RVA 0x27bc4a0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x77d19dc2;
    kList.back().m_uiAllocated = ms_aPlotEventInstances.size();
    kList.back().m_uiReserved = ms_aPlotEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlotEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlotEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xece93677;
    kList.back().m_uiAllocated = ms_aPlotPropertiesEventInstances.size();
    kList.back().m_uiReserved = ms_aPlotPropertiesEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlotPropertiesEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlotPropertiesEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xbad9f9d9;
    kList.back().m_uiAllocated = ms_aPlotAppealEventInstances.size();
    kList.back().m_uiReserved = ms_aPlotAppealEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlotAppealEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlotAppealEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xa5eea1c0;
    kList.back().m_uiAllocated = ms_aVisibilityEventInstances.size();
    kList.back().m_uiReserved = ms_aVisibilityEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aVisibilityEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aVisibilityEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27bcca0
void Manager::OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(-140290353));
    }
}

// Linux XP2 RVA 0x27bccf0
void Manager::OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(288690214));
    }
}

// Linux XP2 RVA 0x27bcb90
void Manager::OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto playerOrLocalObserver = GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(pkEventVariantMap);
        if (playerOrLocalObserver == GameCore::Cache::Context::GetLocalObserver()) PublishVisibilityCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::EventStream::Command>(3), pkEventData->kLocation, playerOrLocalObserver, static_cast<GameCore::VisibilityLayerTypes>(-780130161));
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
        } while (i2 != 6);
    }
}

// Linux XP2 RVA 0x27bbe40
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x195088c7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnResourceAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x265857f7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnResourceRemovedFromMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8c087865, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnResourceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9aea8529, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnResourceVisibilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe5b20b82, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnImprovementAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb1a27578, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnImprovementRemovedFromMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x30ae2a3d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnImprovementChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf391d7b3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnImprovementVisibilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x827289e6, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotVisibilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x24a71ff8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotStateChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x13ae3a55, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotTerrainChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9aeed0e9, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotMarkerChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf4fe1b62, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotOwnershipChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x67001fe1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotWorkersChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2d1591e5, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotRiversChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x932ee748, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotRiversChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x1ee4173a, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotCliffsChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xbad6985f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotCliffsChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb39c906a, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotFeatureChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xda20b653, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotFeatureChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6195d70f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotPropertyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x73d763a3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotPassabilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x359703a2, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnPlotAppealChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x5d0f4014, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnRouteAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc197426a, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnRouteRemovedFromMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7b65ff2e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::EventStream::Manager::OnRouteChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate));
}

// Linux XP2 RVA 0x27bc8d0
void Manager::Process(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    if (eType <= static_cast<GameCore::Cache::Map::EventStream::Type>(-320260490)) {
        if (eType != static_cast<GameCore::Cache::Map::EventStream::Type>(-1511087680)) {
            if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(-1160119847) && ms_aPlotAppealEventInstances.is_element_valid(uiID)) {
                auto& value = ms_aPlotAppealEventInstances[uiID];
                auto& map = GameCore::Cache::Context::EditMap();
                if (value.data.m_uiPlotIndex != 0xffffffff) {
                    auto* plot = map.EditPlot(value.data.m_uiPlotIndex);
                    plot->Update(value.data.m_kAppeal, true);
                }
                Destroy(eType, uiID);
                return;
            }
            return;
        }
        if (ms_aVisibilityEventInstances.is_element_valid(uiID)) {
            auto& value2 = ms_aVisibilityEventInstances[uiID];
            auto& playerVisibility = GameCore::Cache::Context::EditPlayerVisibility(value2.data.m_ePlayer);
            auto* layer = playerVisibility.FindLayer(static_cast<unsigned int>(value2.data.m_eLayerType));
            if (layer) layer->SetCount(value2.data.m_uiPlotIndex, value2.data.m_iLayerValue);
            playerVisibility.SetRevealed(value2.data.m_uiPlotIndex, value2.data.m_bRevealed);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (eType != static_cast<GameCore::Cache::Map::EventStream::Type>(-320260489)) {
        if (eType == static_cast<GameCore::Cache::Map::EventStream::Type>(2010226114) && ms_aPlotEventInstances.is_element_valid(uiID)) {
            auto& value3 = ms_aPlotEventInstances[uiID];
            auto& map2 = GameCore::Cache::Context::EditMap();
            auto* plot2 = map2.EditPlot(value3.data.m_kConstants.m_iX, value3.data.m_kConstants.m_iY);
            plot2->Update(value3.data, true);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aPlotPropertiesEventInstances.is_element_valid(uiID)) {
        auto& value4 = ms_aPlotPropertiesEventInstances[uiID];
        auto& map3 = GameCore::Cache::Context::EditMap();
        auto* plot3 = map3.EditPlot(value4.data.m_uiPlotIndex);
        plot3->Update(value4.data, true);
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x27bcee0
void Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(kLocation);
    if (plot) {
        const auto add = Add(static_cast<GameCore::Cache::Map::EventStream::Type>(2010226114), eCommand, plot, C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x77d19dc2, add));
        }
    }
}

// Linux XP2 RVA 0x27bd370
void Manager::PublishVisibilityCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::VisibilityLayerTypes eLayer) {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
        if (GameCore::Context::Globals::GetMap()->GetPlot(kLocation)) {
            const auto add = Add(static_cast<GameCore::Cache::Map::EventStream::Type>(-1511087680), eCommand, ePlayer, &playerVisibility, GameCore::Cache::Context::GetMap().GetPlotIndex(kLocation), eLayer, C6_CACHE_FULL);
            if (add != 0xffffffff) {
                auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
                engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xa5eea1c0, add));
            }
        }
    }
}

// Linux XP2 RVA 0x27bcde0
void Manager::OnPlotAppealChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const GameCore::PlotCoord location(pkEventData->kLocation);
    const auto* plot = GameCore::Map::EditInstance().GetPlot(location);
    if (plot) {
        PlotAppealEntry entry;
        entry.m_eCommand = static_cast<Command>(14);
        entry.m_uiPlotIndex = plot->GetIndex();
        entry.m_kAppeal.Set(plot->GetCachedAppeal());
        const auto id = Add(static_cast<Type>(-1160119847), std::move(entry));
        if (id != 0xffffffff)
            GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xbad9f9d9, id));
    }
}

} // namespace GameCore::Cache::Map::EventStream

#ifdef _MSC_VER

namespace GameCore::Cache::Map::EventStream {

uint Manager::Add(Type type, Command command, const GameCore::Map::Plot::Instance* plot, bool) {
    if (type != Type::PLOT) return 0xffffffffu;
    PlotEntry entry;
    Plot::Instance::Fill(plot, &entry.m_kConstants);
    Plot::Instance::Fill(plot, &entry.m_kVariants, false);
    Plot::Instance::Fill(plot, &entry.m_kCacheVariants);
    Plot::Instance::Fill(plot, &entry.m_kCityAttributes, false);
    entry.m_eCommand = command;
    return ms_aPlotEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<PlotEntry>(entry));
}

uint Manager::Add(Type type, Command command, PlayerTypes player,
                  const GameCore::Map::Player::Visibility::Instance* visibility,
                  uint plot, VisibilityLayerTypes layer, bool) {
    if (type != Type::VISIBILITY) return 0xffffffffu;
    VisibilityEntry entry;
    entry.m_eCommand = command;
    entry.m_ePlayer = player;
    entry.m_uiPlotIndex = plot;
    entry.m_eLayerType = layer;
    entry.m_iLayerValue = visibility->GetVisibilityCount(plot, static_cast<uint>(layer));
    entry.m_bRevealed = visibility->IsRevealed(plot);
    return ms_aVisibilityEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<VisibilityEntry>(entry));
}

} // namespace GameCore::Cache::Map::EventStream
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_YieldManager.h"
namespace GameCore::Cache::Map::EventStream {

void Manager::PublishMapPlotCacheDynamicPropertyUpdate(uint event, const PlotCoord& location, uint key) {
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    if (!plot) return;
    const auto* value = plot->GetDynamicProperties().FindVariant(key);
    if (!value) return;
    auto* manager = plot->GetDynamicProperties().EditManager();
    auto* payload = static_cast<::Data::TypedVariantSingle*>(
        manager->CreateVariantContainer(::Data::VariantContainerTypes::TYPED_VARIANT_SINGLE));
    payload->SetVariant(*value);
    const auto id = Add(static_cast<Type>(0xece93677u), static_cast<Command>(12), plot->GetIndex(), key, payload);
    if (id != 0xffffffff)
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0xece93677u, id));
}

void Manager::PublishMapPlotImprovementYieldCacheUpdate(uint event, const PlotCoord& location, bool forceRemove) {
    auto& map = GameCore::Map::EditInstance();
    const auto* plot = map.GetPlot(location);
    if (!plot) return;
    const auto improvement = plot->GetImprovementType();
    const auto owner = plot->GetImprovementOwner();
    auto send = [&](::Data::VariantContainer* payload) {
        const auto id = Add(static_cast<Type>(0xece93677u), static_cast<Command>(12),
                            plot->GetIndex(), 0x544591fc, payload);
        if (id != 0xffffffff)
            GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0xece93677u, id));
    };
    if (static_cast<int>(owner) == -1) {
        send(nullptr);
        return;
    }
    if (static_cast<int>(improvement) == -1) return;
    ::Data::TypedVariantMap values;
    Exports::YieldManager yields(&map.GetImprovementYields());
    yields.GetPlayerYieldFrom(owner, improvement, static_cast<YieldTypes>(-1), plot->GetIndex(), &values);
    if (values.FindVariant(0x1b05a8d9)) {
        auto* copy = new ::Data::TypedVariantMap(values.GetManager());
        copy->Copy(values, nullptr, false);
        send(copy);
    } else if (forceRemove) {
        send(nullptr);
    }
}

} // namespace GameCore::Cache::Map::EventStream
#endif

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbdb0
void PlotPropertiesEntry::Clear() {
    delete m_pkProperties;
    m_pkProperties = nullptr;
}

} // namespace GameCore::Cache::Map::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

namespace GameCore::Cache::Map::EventStream {

PlotPropertiesEntry::~PlotPropertiesEntry() { Clear(); }

PlotPropertiesEntry::PlotPropertiesEntry() : m_pkProperties(nullptr) {}

PlotPropertiesEntry::PlotPropertiesEntry(const PlotPropertiesEntry& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey), m_pkProperties(nullptr) {}

PlotPropertiesEntry::PlotPropertiesEntry(PlotPropertiesEntry&& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey),
      m_pkProperties(rhs.m_pkProperties) {
    rhs.m_pkProperties = nullptr;
}

} // namespace GameCore::Cache::Map::EventStream

#ifdef _MSC_VER
namespace GameCore::Cache::Map::EventStream {

PlayerTypes GetPlayerOrLocalObserver(const ::Data::TypedVariantMap* values) {
    const auto* player = values ? values->FindVariant(0xf06a2af2) : nullptr;
    return player ? static_cast<PlayerTypes>(static_cast<int>(*player)) : Context::GetLocalObserver();
}

} // namespace GameCore::Cache::Map::EventStream
#endif
