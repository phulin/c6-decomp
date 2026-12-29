#include "GameCore/Cache/GameHeroesManager/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameHeroesManager/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {





static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x275c3b0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream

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
#include "auto/GameCore/Cache/GameHeroesManager/EventStream/Manager.inl"
#include "GameCore/Game/HeroesManager.hpp"
#include "auto/GameCore/Cache/Game/HeroesManager.inl"
namespace GameCore::Cache::GameHeroesManager::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_HeroesManager_EventStream.cpp"),
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}

void Manager::RegisterEvents() {
    Dispatcher::Register(0xf133f3c8, Dispatcher::SendEventHandler(OnHeroDiscovered),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
    Dispatcher::Register(0x9b294d70, Dispatcher::SendEventHandler(OnHeroUnitCreated),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
    Dispatcher::Register(0xa8dbf775, Dispatcher::SendEventHandler(OnPlayerCanConstructChanged),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
}

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0xa1fce661;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::OnGameHeroesManagerCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == 0xa1fce661) Process(event.kStreamID.uiID);
}

void Manager::Process(uint id) {
    if (ms_aEventInstances.is_element_valid(id)) {
        const auto& entry = ms_aEventInstances[id].data;
        Context::EditGame().EditHeroesManager().Update(entry.m_kValues);
        Destroy(id);
    }
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode<decltype(ms_aEventInstances)>(ms_aEventInstances, id);
}

uint Manager::Add(const GameCore::Game::Instance*, bool) {
    const uint id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    Game::HeroesManager::Fill(&GameCore::Game::HeroesManager::Get(), entry.m_kValues);
    return id;
}

static void PublishHeroes(uint event) {
    uint id = Manager::Add(GameCore::Context::Globals::GetGame(), true);
    if (id != ~0u)
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0xa1fce661, id));
}

void Manager::OnHeroDiscovered(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

void Manager::OnHeroUnitCreated(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

void Manager::OnPlayerCanConstructChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream
#endif
