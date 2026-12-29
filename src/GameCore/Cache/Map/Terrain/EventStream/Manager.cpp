#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Map/Instance.inl"
#include "auto/GameCore/Cache/Map/Terrain/Manager.inl"
#include "GameCore/Cache/Map/Terrain/EventStream/Type.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/Command.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/Map/Functions.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/CoastalLowLandEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/Map/Terrain/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815770
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Map_Terrain_EventStream.cpp"),
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("COASTALLOWLAND");
    RegisterEvents();
}

// Linux XP2 RVA 0x2815860
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<CoastalLowLandEntry>, 896> ms_aPlotEventInstances;

// Linux XP2 RVA 0x2815840
void Manager::Uninitialize() {
    ms_aPlotEventInstances.destroy();
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815af0
void Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x2815b00
void Manager::OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(2), pkEventData->kLocation);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815870
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x8c98e5fd;
    kList.back().m_uiAllocated = ms_aPlotEventInstances.size();
    kList.back().m_uiReserved = ms_aPlotEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlotEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlotEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2815990
void Manager::Process(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    if (eType == static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707) && ms_aPlotEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aPlotEventInstances[uiID];
        if (value.data.m_eCommand != static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(0)) {
            if (value.data.m_eCommand != static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(1)) {
                if (value.data.m_eCommand == static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(2)) {
                    auto& coastalLowlands = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
                    coastalLowlands.Update(value.data.m_kCoastalLowland);
                }
            } else {
                auto& coastalLowlands2 = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
                coastalLowlands2.Remove(value.data.m_kCoastalLowland.m_iPlotIndex);
            }
        } else {
            auto& coastalLowlands3 = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
            coastalLowlands3.Add(value.data.m_kCoastalLowland);
        }
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x28157c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xb3269430, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainSubTypeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfc5eac6e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainStateChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate));
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815b10
void Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    auto* plot = GameCore::Map::GetInstance().GetPlot(kLocation);
    if (plot) {
        const auto add = Add(static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707), eCommand, plot, C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x8c98e5fd, add));
        }
    }
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815a40
void Manager::Destroy(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    if (eType == static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707)) GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896> >(ms_aPlotEventInstances, uiID);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

#ifdef _MSC_VER
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

uint Manager::Add(Type type, Command command, const GameCore::Map::Plot::Instance* plot, bool) {
    if (type != Type::COASTALLOWLAND) return 0xffffffffu;
    CoastalLowLandEntry entry;
    entry.m_eCommand = command;
    if (command == Command::REMOVE)
        entry.m_kCoastalLowland.m_iPlotIndex = plot->GetIndex();
    else if (!Terrain::Manager::Get().FillCacheFromSource(plot->GetIndex(), &entry.m_kCoastalLowland))
        return 0xffffffffu;
    return ms_aPlotEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<CoastalLowLandEntry>(entry));
}

void Manager::OnPlotTerrainSubTypeChanged(uint event, const Events::EventData1* data,
                                          const ::Data::TypedVariantMap* properties) {
    if (!properties) return;
    const auto* removed = properties->FindVariant(0xbcf3a3cbu);
    Command command = Command::REMOVE;
    if (!removed || !static_cast<bool>(*removed)) {
        const auto* added = properties->FindVariant(0x06e05ff7u);
        command = added && static_cast<bool>(*added) ? Command::ADD : Command::UPDATE;
    }
    PublishMapPlotCacheUpdate(event, command, data->kLocation);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream
#endif
