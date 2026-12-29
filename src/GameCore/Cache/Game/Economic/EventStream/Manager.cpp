#include "GameCore/Cache/Game/Economic/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Economic/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/Game/Economic/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::Economic::EventStream {





static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 384> ms_aEventInstances;

// Linux XP2 RVA 0x2748900
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::Economic::EventStream

#ifdef _MSC_VER
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "auto/GameCore/Cache/Game/Economic/EventStream/Manager.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "auto/GameCore/Cache/Game/Economic/Manager.inl"
namespace GameCore::Cache::Game::Economic {
__declspec(noinline) void Manager::Update(const EventStream::Entry&) { Update(m_pkParent, false, false); }
}
namespace GameCore::Cache::Game::Economic::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_EconomicManager_EventStream.cpp"),
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}

void Manager::RegisterEvents() {
    Dispatcher::Register(0xe5b20b82, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xb1a27578, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xa625c726, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xf391d7b3, Dispatcher::SendEventHandler(OnImprovementVisibilityChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xd924d25e, Dispatcher::SendEventHandler(OnCorporationNameChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
}

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x0ad4a6c3;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::OnEconomicManagerCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == 0x0ad4a6c3) Process(event.kStreamID.uiID);
}

void Manager::Process(uint id) {
    if (ms_aEventInstances.is_element_valid(id)) {
        const auto& entry = ms_aEventInstances[id].data;
        Context::EditGame().EditEconomicManager().Update(entry);
        Destroy(id);
    }
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode<decltype(ms_aEventInstances)>(ms_aEventInstances, id);
}

uint Manager::Add(int plot, ImprovementTypes type) {
    const uint id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    entry.m_iPlotID = plot;
    entry.eImprovement = type;
    return id;
}

void Manager::PublishUpdate(uint event, int plot, ImprovementTypes type) {
    uint id = Add(plot, type);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0x0ad4a6c3, id));
}

void Manager::OnImprovementChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

void Manager::OnImprovementVisibilityChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

void Manager::OnCorporationNameChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

} // namespace GameCore::Cache::Game::Economic::EventStream
#endif
